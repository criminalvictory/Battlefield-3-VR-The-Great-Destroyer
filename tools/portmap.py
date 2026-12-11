#!/usr/bin/env python3
# portmap.py: maps every bf3.exe address the mod uses from the build it was written against (bf3.exe 1.6.0.0, header stamp 0x511C9356,
# build\bf3_mem.exe) to the Steam update of 2026-12-10 (buildid 27127625, header stamp 0x6B073CB0, build\bf3_mem_20261210_update.exe).
# Both images are memory dumps (tools\dumpimage.ps1): base 0x00400000, every section at its memory offset, so a VA is base + file offset.
#
# Run with the isolated interpreter, from anywhere:
#   python -I tools\portmap.py                      the whole inventory: build\port\map_1210.json and build\port\inventory.md
#   python -I tools\portmap.py --one 0x00854B50     one address, every method's answer, verbose
#   python -I tools\portmap.py --one 0x1D4BD40 --rva
#
# Methods (each answer carries the methods that gave it; two that agree make it HIGH):
#   a  rtti     MSVC RTTI (vtable[-1] -> complete object locator -> type descriptor's mangled name) where the image has it (33 library classes
#               only), and Frostbite's own reflection, which is this game's RTTI: a vtable's slot 0 is getType (mov eax, <TypeInfo>; ret), the
#               TypeInfo's +0 its TypeInfoData, whose +0 is the class name; ClassInfoData's +0x18 its field records (name, flags, offset, type).
#   b  string   strings by content (the whole NUL-terminated text, a unique hit at a string start).
#   c  sig      code by masked signatures: whole instructions from the old address (and before it when that is needed), with every absolute
#               operand inside the image (disp32, imm32, moffs) and every rel32 (E8, E9, 0F 8x) masked; a unique hit in the new code, the
#               window widened (forward, then backward) while there is more than one.
#   d  xref     data and functions through mapped code: every old instruction that names the address (an absolute operand, or a call's or
#               jump's target) is mapped by its own signature, and the new instruction's operand or target read; all of them must agree.
# Plus, for what is neither code nor named: imports by DLL and name, vtable slots and field records by their owner's mapping plus the same
# offset (the content checked), and values (class ids, FNV-1a hashes of functions, byte patterns) read again at the mapped place.

import argparse
import bisect
import json
import os
import re
import struct
import sys
import time

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
PROJECT = os.path.normpath(os.path.join(ROOT, '..', '..', '..')) if os.path.basename(os.path.dirname(ROOT)) == 'worktrees' else ROOT
OLD_PATH = os.path.join(PROJECT, 'build', 'bf3_mem.exe')
NEW_PATH = os.path.join(PROJECT, 'build', 'bf3_mem_20261210_update.exe')
BASE = 0x00400000

# ---------------------------------------------------------------------------------------------------------------------------------------------
# The images.


class Image:
    def __init__(self, path):
        self.path = path
        with open(path, 'rb') as f:
            self.data = f.read()
        d = self.data
        pe = struct.unpack_from('<I', d, 0x3C)[0]
        if d[pe:pe + 4] != b'PE\0\0':
            raise ValueError(path + ': not a PE image')
        self.stamp = struct.unpack_from('<I', d, pe + 8)[0]
        nsec = struct.unpack_from('<H', d, pe + 6)[0]
        optsz = struct.unpack_from('<H', d, pe + 20)[0]
        opt = pe + 24
        self.entry = struct.unpack_from('<I', d, opt + 16)[0] + BASE
        self.base = struct.unpack_from('<I', d, opt + 28)[0]
        self.size = struct.unpack_from('<I', d, opt + 56)[0]
        self.checksum = struct.unpack_from('<I', d, opt + 64)[0]
        self.dirs = [struct.unpack_from('<II', d, opt + 96 + 8 * i) for i in range(struct.unpack_from('<I', d, opt + 92)[0])]
        self.sections = []
        s = opt + optsz
        for _ in range(nsec):
            name = d[s:s + 8].rstrip(b'\0').decode('latin-1')
            vsz, va = struct.unpack_from('<II', d, s + 8)
            ch = struct.unpack_from('<I', d, s + 36)[0]
            self.sections.append((name, BASE + va, BASE + va + vsz, ch))
            s += 40
        self.code = [(a, b) for (n, a, b, ch) in self.sections if ch & 0x20000000]
        self.end = BASE + len(d)
        self._calls = None
        self._funcs = None

    def section(self, va):
        for (n, a, b, ch) in self.sections:
            if a <= va < b:
                return n
        return None

    def is_code(self, va):
        return any(a <= va < b for (a, b) in self.code)

    def inside(self, v):
        return BASE + 0x1000 <= v < self.end

    def u8(self, va):
        return self.data[va - BASE]

    def u16(self, va):
        return struct.unpack_from('<H', self.data, va - BASE)[0]

    def u32(self, va):
        return struct.unpack_from('<I', self.data, va - BASE)[0]

    def bytes(self, va, n):
        return self.data[va - BASE:va - BASE + n]

    def cstr(self, va, most=256):
        o = va - BASE
        if not (0 <= o < len(self.data)):
            return None
        e = self.data.find(b'\0', o, o + most)
        if e < 0:
            return None
        return self.data[o:e]

    def find_all(self, needle, ranges=None, most=100000):
        out = []
        for (a, b) in (ranges or [(BASE, self.end)]):
            o, end = a - BASE, b - BASE
            while len(out) < most:
                i = self.data.find(needle, o, end)
                if i < 0:
                    break
                out.append(BASE + i)
                o = i + 1
        return out

    # Every E8/E9 rel32 in the code whose target is in the code, by target (a byte scan; each site is borne out by decoding when used).
    def calls(self):
        if self._calls is None:
            calls = {}
            d = self.data
            for (a, b) in self.code:
                for op in (b'\xE8', b'\xE9'):
                    o, end = a - BASE, b - BASE - 5
                    while True:
                        i = d.find(op, o, end)
                        if i < 0:
                            break
                        t = (BASE + i + 5 + struct.unpack_from('<i', d, i + 1)[0]) & 0xFFFFFFFF
                        if a <= t < b or self.is_code(t):
                            calls.setdefault(t, []).append(BASE + i)
                        o = i + 1
            self._calls = calls
        return self._calls

    # Function starts, as well as a byte scan can tell: targets of two or more calls, or of one call when they follow int3 padding or a ret.
    def funcs(self):
        if self._funcs is None:
            starts = []
            for t, sites in self.calls().items():
                if len(sites) >= 2 or self.data[t - BASE - 1] in (0xCC, 0xC3, 0x90) or (t & 0xF) == 0:
                    starts.append(t)
            starts.sort()
            self._funcs = starts
        return self._funcs


# ---------------------------------------------------------------------------------------------------------------------------------------------
# An x86-32 decoder: lengths, and where each instruction's displacement, immediate, absolute address and relative target are.

ONE_MODRM = set(list(range(0x00, 0x04)) + list(range(0x08, 0x0C)) + list(range(0x10, 0x14)) + list(range(0x18, 0x1C)) +
                list(range(0x20, 0x24)) + list(range(0x28, 0x2C)) + list(range(0x30, 0x34)) + list(range(0x38, 0x3C)) +
                [0x62, 0x63, 0x69, 0x6B] + list(range(0x80, 0x90)) + [0xC0, 0xC1, 0xC4, 0xC5, 0xC6, 0xC7, 0xD0, 0xD1, 0xD2, 0xD3] +
                list(range(0xD8, 0xE0)) + [0xF6, 0xF7, 0xFE, 0xFF])
ONE_IMM8 = set([0x04, 0x0C, 0x14, 0x1C, 0x24, 0x2C, 0x34, 0x3C, 0x6A, 0x6B, 0x80, 0x82, 0x83, 0xA8, 0xC0, 0xC1, 0xC6, 0xCD, 0xD4, 0xD5,
                0xE4, 0xE5, 0xE6, 0xE7] + list(range(0xB0, 0xB8)))
ONE_IMMZ = set([0x05, 0x0D, 0x15, 0x1D, 0x25, 0x2D, 0x35, 0x3D, 0x68, 0x69, 0x81, 0xA9, 0xC7] + list(range(0xB8, 0xC0)))
ONE_REL8 = set(list(range(0x70, 0x80)) + [0xE0, 0xE1, 0xE2, 0xE3, 0xEB])
PREFIXES = set([0xF0, 0xF2, 0xF3, 0x2E, 0x36, 0x3E, 0x26, 0x64, 0x65, 0x66, 0x67])
TWO_NO_MODRM = set([0x05, 0x06, 0x07, 0x08, 0x09, 0x0B, 0x0E, 0x30, 0x31, 0x32, 0x33, 0x34, 0x35, 0x37, 0x77, 0xA0, 0xA1, 0xA2, 0xA8, 0xA9,
                    0xAA] + list(range(0x80, 0x90)) + list(range(0xC8, 0xD0)))
TWO_IMM8 = set([0x70, 0x71, 0x72, 0x73, 0xA4, 0xAC, 0xBA, 0xC2, 0xC4, 0xC5, 0xC6])


class Insn:
    __slots__ = ('at', 'len', 'op', 'fields', 'modrm', 'mod', 'reg', 'rm', 'flow', 'target', 'bad')

    def __init__(self):
        self.at = 0
        self.len = 0
        self.op = ()        # the opcode bytes (no prefixes)
        self.fields = []    # (offset in the instruction, size, kind): 'disp', 'adisp' (absolute [disp32]), 'imm', 'rel', 'moffs', 'far'
        self.modrm = None
        self.mod = self.reg = self.rm = None
        self.flow = None    # 'call', 'jmp', 'jcc', 'ret', 'calli', 'jmpi', None
        self.target = None  # for rel branches
        self.bad = False

    def field(self, kind):
        for f in self.fields:
            if f[2] == kind:
                return f
        return None


def _modrm(buf, i, addr16, fields, start):
    m = buf[i]
    mod, rm = m >> 6, m & 7
    n = 1
    if addr16:
        if mod == 0 and rm == 6:
            fields.append((i + 1 - start, 2, 'adisp'))
            n += 2
        elif mod == 1:
            fields.append((i + 1 - start, 1, 'disp'))
            n += 1
        elif mod == 2:
            fields.append((i + 1 - start, 2, 'disp'))
            n += 2
        return n
    if mod == 3:
        return 1
    if rm == 4:
        sib = buf[i + 1]
        n = 2
        if mod == 0 and (sib & 7) == 5:
            fields.append((i + 2 - start, 4, 'adisp'))  # [index*scale + disp32]: a table's address
            n += 4
    elif mod == 0 and rm == 5:
        fields.append((i + 1 - start, 4, 'adisp'))
        n += 4
    if mod == 1:
        fields.append((i + n - start, 1, 'disp'))
        n += 1
    elif mod == 2:
        fields.append((i + n - start, 4, 'disp'))
        n += 4
    return n


def decode(buf, o, va=None):
    """One instruction at buf[o]; va is its address (for branch targets). None past the buffer's end."""
    ins = Insn()
    ins.at = va if va is not None else o
    start = o
    try:
        opsize16 = addr16 = False
        rep = None
        while buf[o] in PREFIXES:
            if buf[o] == 0x66:
                opsize16 = True
            elif buf[o] == 0x67:
                addr16 = True
            elif buf[o] in (0xF2, 0xF3):
                rep = buf[o]
            o += 1
            if o - start > 14:
                ins.bad = True
                return ins
        b = buf[o]
        o += 1
        zsize = 2 if opsize16 else 4
        f = ins.fields
        if b == 0x0F:
            b2 = buf[o]
            o += 1
            ins.op = (0x0F, b2)
            if b2 == 0x38 or b2 == 0x3A:
                b3 = buf[o]
                o += 1
                ins.op = (0x0F, b2, b3)
                ins.modrm = buf[o]
                o += _modrm(buf, o, addr16, f, start)
                if b2 == 0x3A:
                    f.append((o - start, 1, 'imm'))
                    o += 1
            elif 0x80 <= b2 <= 0x8F:
                f.append((o - start, 4, 'rel'))
                rel = struct.unpack_from('<i', buf, o)[0]
                o += 4
                ins.flow = 'jcc'
                ins.target = (ins.at + (o - start) + rel) & 0xFFFFFFFF
            elif b2 in TWO_NO_MODRM:
                pass
            else:
                ins.modrm = buf[o]
                o += _modrm(buf, o, addr16, f, start)
                if b2 in TWO_IMM8 or b2 == 0x0F:
                    f.append((o - start, 1, 'imm'))
                    o += 1
        elif b in (0xC4, 0xC5) and (buf[o] >> 6) == 3:  # VEX
            if b == 0xC5:
                o += 1
                mmmmm = 1
            else:
                mmmmm = buf[o] & 0x1F
                o += 2
            op = buf[o]
            o += 1
            ins.op = (b, mmmmm, op)
            ins.modrm = buf[o]
            o += _modrm(buf, o, addr16, f, start)
            if mmmmm == 3 or (mmmmm == 1 and op in TWO_IMM8):
                f.append((o - start, 1, 'imm'))
                o += 1
        else:
            ins.op = (b,)
            if b in ONE_MODRM:
                ins.modrm = buf[o]
                o += _modrm(buf, o, addr16, f, start)
            if b in ONE_IMM8:
                f.append((o - start, 1, 'imm'))
                o += 1
            elif b in ONE_IMMZ:
                f.append((o - start, zsize, 'imm'))
                o += zsize
            elif b in ONE_REL8:
                rel = struct.unpack_from('<b', buf, o)[0]
                f.append((o - start, 1, 'rel'))
                o += 1
                ins.flow = 'jmp' if b == 0xEB else 'jcc'
                ins.target = (ins.at + (o - start) + rel) & 0xFFFFFFFF
            elif b in (0xE8, 0xE9):
                rel = struct.unpack_from('<i', buf, o)[0]
                f.append((o - start, 4, 'rel'))
                o += 4
                ins.flow = 'call' if b == 0xE8 else 'jmp'
                ins.target = (ins.at + (o - start) + rel) & 0xFFFFFFFF
            elif b in (0xC2, 0xCA):
                f.append((o - start, 2, 'imm'))
                o += 2
                ins.flow = 'ret'
            elif b in (0xC3, 0xCB):
                ins.flow = 'ret'
            elif b == 0xC8:
                f.append((o - start, 2, 'imm'))
                f.append((o + 2 - start, 1, 'imm'))
                o += 3
            elif b in (0x9A, 0xEA):
                f.append((o - start, zsize + 2, 'far'))
                o += zsize + 2
            elif 0xA0 <= b <= 0xA3:
                f.append((o - start, 2 if addr16 else 4, 'moffs'))
                o += 2 if addr16 else 4
            elif b in (0xF6, 0xF7) and ((ins.modrm >> 3) & 7) in (0, 1):
                n = 1 if b == 0xF6 else zsize
                f.append((o - start, n, 'imm'))
                o += n
            elif b == 0xFF:
                r = (ins.modrm >> 3) & 7
                if r == 2:
                    ins.flow = 'calli'
                elif r == 4:
                    ins.flow = 'jmpi'
            elif b == 0xCC:
                ins.flow = 'int3'
        if ins.modrm is not None:
            ins.mod, ins.reg, ins.rm = ins.modrm >> 6, (ins.modrm >> 3) & 7, ins.modrm & 7
        ins.len = o - start
        if o > len(buf):
            ins.bad = True
    except (IndexError, struct.error):
        ins.bad = True
    return ins


def value_of(buf, o, field):
    off, size, kind = field
    if size == 4:
        return struct.unpack_from('<I', buf, o + off)[0]
    if size == 2:
        return struct.unpack_from('<H', buf, o + off)[0]
    if size == 1:
        return buf[o + off]
    return None


def decode_run(img, va, until, most=100000):
    """Linear decode from va up to (not past) until."""
    out = []
    d = img.data
    o = va - BASE
    end = until - BASE
    while o < end and len(out) < most:
        ins = decode(d, o, BASE + o)
        if ins.bad or ins.len == 0:
            break
        out.append(ins)
        o += ins.len
    return out


def boundaries_before(img, va, back=256):
    """Instruction starts in [va - back, va] that a linear decode from several earlier points agrees on, ending at va; None if va isn't a start."""
    votes = {}
    tries = 0
    for s in sorted(set([back, back - 3, back - 7, back - 16, back - 31, back - 50, back - 77, back - 101, back - 128, back - 150])):
        if s <= 0:
            continue
        tries += 1
        path = []
        o = va - s
        while o < va:
            ins = decode(img.data, o - BASE, o)
            if ins.bad or ins.len == 0:
                break
            path.append(o)
            o += ins.len
        if o == va:
            key = tuple(p for p in path if p >= va - back // 2)
            votes[key] = votes.get(key, 0) + 1
    if not votes:
        return None
    best = max(votes.items(), key=lambda kv: kv[1])
    if best[1] * 2 < tries:  # most starting points must reach va: it is an instruction start
        return None
    return list(best[0])


# ---------------------------------------------------------------------------------------------------------------------------------------------
# Masked signatures (method c).


def masked(img, ins_list, absolute_too=True, all_disp=False):
    """Pattern bytes and mask for consecutive instructions: rel32 masked; absolute operands inside the image masked; with all_disp, every
    displacement and 32-bit immediate masked as well (to find code whose structure offsets changed)."""
    pat = bytearray()
    msk = bytearray()
    d = img.data
    for ins in ins_list:
        o = ins.at - BASE
        raw = d[o:o + ins.len]
        m = bytearray(b'\xFF' * ins.len)
        for (off, size, kind) in ins.fields:
            hide = False
            if kind == 'rel' and size == 4:
                hide = True
            elif kind in ('moffs', 'far'):
                hide = True
            elif size == 4 and kind in ('adisp', 'disp', 'imm'):
                v = struct.unpack_from('<I', raw, off)[0]
                if absolute_too and img.inside(v):
                    hide = True
                elif all_disp:
                    hide = True
            elif all_disp and kind in ('disp',) and size == 1:
                hide = True
            if hide:
                for k in range(off, off + size):
                    m[k] = 0
        pat += raw
        msk += m
    return bytes(pat), bytes(msk)


def _anchor(pat, msk):
    best, at, run, s = 0, 0, 0, 0
    for i, mm in enumerate(msk):
        if mm:
            if run == 0:
                s = i
            run += 1
            if run > best:
                best, at = run, s
        else:
            run = 0
    return at, best


def search(img, pat, msk, most=64, ranges=None):
    """Every place in the code where pat matches under msk (at most `most`)."""
    ranges = ranges or img.code
    a, n = _anchor(pat, msk)
    d = img.data
    hits = []
    plen = len(pat)
    if n < 3:
        rx = re.compile(b''.join(re.escape(bytes([p])) if m else b'.' for p, m in zip(pat, msk)), re.DOTALL)
        for (lo, hi) in ranges:
            for mt in rx.finditer(d, lo - BASE, hi - BASE):
                hits.append(BASE + mt.start())
                if len(hits) >= most:
                    return hits
        return hits
    anchor = pat[a:a + n]
    checks = [(i, p) for i, (p, m) in enumerate(zip(pat, msk)) if m and not (a <= i < a + n)]
    for (lo, hi) in ranges:
        o, end = lo - BASE, hi - BASE
        while True:
            i = d.find(anchor, o, end)
            if i < 0:
                break
            s = i - a
            o = i + 1
            if s < lo - BASE or s + plen > end:
                continue
            ok = True
            for (k, p) in checks:
                if d[s + k] != p:
                    ok = False
                    break
            if ok:
                hits.append(BASE + s)
                if len(hits) >= most:
                    return hits
    return hits


def stops_at_padding(img, ins_list):
    """Cut a run of instructions at the function's end: int3 padding, or the second of two rets/jmps in a row."""
    out = []
    for ins in ins_list:
        if ins.flow == 'int3':
            break
        out.append(ins)
    return out


def sig_map(old, new, va, back_ok=True, forward=(16, 32, 64, 128, 256, 512), backs=(0, 24, 64, 128), all_disp=False, cap=None):
    """Method c. Returns (new address, evidence) or (None, evidence). The window grows until one hit; zero hits at the smallest window means
    the code isn't there as it was."""
    o = va - BASE
    fwd_all = stops_at_padding(old, decode_run(old, va, va + max(forward) + 16, most=400))
    if cap:
        fwd_all = [i for i in fwd_all if i.at < cap]
    if not fwd_all:
        return None, 'no code at the old address'
    before = boundaries_before(old, va, 160) if back_ok else None
    back_ins = []
    if before:
        back_ins = decode_run(old, before[0], va) if before else []
        # (cut at padding, from the end backward)
        cut = []
        for ins in reversed(back_ins):
            if ins.flow == 'int3':
                break
            cut.append(ins)
        back_ins = list(reversed(cut))
    tried = []
    last_hits = None
    for bk in backs:
        bins = [i for i in back_ins if i.at >= va - bk] if bk else []
        for fw in forward:
            fins = [i for i in fwd_all if i.at < va + fw]
            if not fins:
                continue
            seq = bins + fins
            pat, msk = masked(old, seq, all_disp=all_disp)
            hits = search(new, pat, msk, most=8)
            lead = va - seq[0].at
            tried.append((bk, fw, len(hits)))
            if len(hits) == 1:
                fixed = sum(1 for m in msk if m) / max(1, len(msk))
                return hits[0] + lead, 'sig %d+%d bytes (%d%% fixed), unique' % (lead, len(pat) - lead, round(fixed * 100))
            if len(hits) == 0:
                last_hits = 0
                break  # wider won't help this back-window
            last_hits = len(hits)
            if seq[-1].at + seq[-1].len >= fwd_all[-1].at + fwd_all[-1].len and fins[-1] is fwd_all[-1]:
                break  # the whole function, still not unique
    if last_hits == 0 and all(t[2] == 0 for t in tried):
        return None, 'sig: no match (code changed)'
    return None, 'sig: %s' % ('ambiguous' if last_hits else 'no match') + ' ' + ','.join('%d/%d:%d' % t for t in tried[:6])


# ---------------------------------------------------------------------------------------------------------------------------------------------
# Frostbite's reflection (method a): TypeInfo +0 its TypeInfoData (+0 the name, +4 flags | size << 16, +0xD the field count, +0x18 the field
# records, 12 bytes each: name, flags | offset << 16, type), ClassInfo +0x14 its class id | last sub-class id << 16. getType: B8 <TypeInfo> C3.

IDENT = re.compile(rb'^[A-Za-z_][A-Za-z0-9_:<>,\. \-\*&\[\]]{0,120}$')


class Reflection:
    def __init__(self, img):
        self.img = img
        self.names = {}    # TypeInfo -> name
        self.by_name = {}  # name -> [TypeInfo]
        self.getters = {}  # TypeInfo -> [getType functions]
        self.getter_ti = {}  # getType -> TypeInfo
        self.datas = {}    # TypeInfoData -> TypeInfo
        d = img.data
        # getType functions: mov eax, imm32 / ret, the immediate a TypeInfo whose data names it.
        for (a, b) in img.code:
            o, end = a - BASE, b - BASE - 6
            while True:
                i = d.find(b'\xB8', o, end)
                if i < 0:
                    break
                o = i + 1
                if d[i + 5] != 0xC3:
                    continue
                ti = struct.unpack_from('<I', d, i + 1)[0]
                name = self.name_of(ti)
                if name is None:
                    continue
                self.getters.setdefault(ti, []).append(BASE + i)
                self.getter_ti[BASE + i] = ti
                self.names[ti] = name
        # Every TypeInfo in the type sections: [p] its data, [[p]] its name; the field records' types too.
        for (n, lo, hi, ch) in img.sections:
            if n not in ('typeinfo', '.data'):
                continue
            for p in range(lo, hi - 0x18, 4):
                if p in self.names:
                    continue
                name = self.name_of(p, strict=True)
                if name is not None:
                    self.names[p] = name
        for ti, name in self.names.items():
            self.by_name.setdefault(name, []).append(ti)
            self.datas[img.u32(ti)] = ti

    def name_of(self, ti, strict=False):
        img = self.img
        if not (img.inside(ti) and img.inside(ti + 0x18)):
            return None
        sec = img.section(ti)
        if sec not in ('typeinfo', '.data'):
            return None
        data = img.u32(ti)
        if not img.inside(data) or img.section(data) not in ('typeinfo', '.data'):
            return None
        text = img.u32(data)
        if not img.inside(text) or img.section(text) != '.rdata':
            return None
        s = img.cstr(text, 128)
        if not s or not IDENT.match(s):
            return None
        if strict:
            # A TypeInfo's +8 is its runtime id and flags; its data's +4 the flags (low 5 bits a kind) and size.
            nxt = img.u32(ti + 4)
            if nxt and not img.inside(nxt):
                return None
            if img.section(text) != '.rdata':
                return None
        return s.decode('latin-1')

    def records(self, data):
        """A TypeInfoData's field records and their count: +0x18 for a class (its +0x10 the super class, +0x14 its create function), +0x14 for
        a value type; the count the byte at +0xD."""
        img = self.img
        try:
            count = img.u8(data + 0xD)
            for at in (0x18, 0x14):
                recs = img.u32(data + at)
                if img.inside(recs) and img.section(recs) == 'fieldinf':
                    return recs, count
        except (IndexError, struct.error):
            pass
        return None, 0

    def fields(self, ti):
        img = self.img
        data = img.u32(ti)
        recs, count = self.records(data)
        if recs is None:
            return []
        out = []
        for i in range(count):
            r = recs + 12 * i
            name = img.cstr(img.u32(r), 128) if img.inside(img.u32(r)) else None
            word = img.u32(r + 4)
            out.append((r, (name or b'').decode('latin-1'), word & 0xFFFF, word >> 16, img.u32(r + 8)))
        return out

    def owner_of_field(self, rec):
        """The TypeInfo whose field records hold rec, and the record's index."""
        if not hasattr(self, '_ranges'):
            rs = []
            for ti in self.names:
                img = self.img
                recs, count = self.records(img.u32(ti))
                if count and recs is not None:
                    rs.append((recs, recs + 12 * count, ti))
            rs.sort()
            self._ranges = rs
            self._starts = [r[0] for r in rs]
        i = bisect.bisect_right(self._starts, rec) - 1
        while i >= 0:
            lo, hi, ti = self._ranges[i]
            if lo <= rec < hi:
                return ti, (rec - lo) // 12
            if hi < rec - 0x10000:
                break
            i -= 1
        return None, None


# ---------------------------------------------------------------------------------------------------------------------------------------------
# The original import table (.idata: the packer's own is elsewhere): slot -> (dll, name).


def imports(img):
    out = {}
    sec = [s for s in img.sections if s[0] == '.idata']
    if not sec:
        return out
    a, b = sec[0][1], sec[0][2]
    p = a
    while p < b - 20:
        oft, ts, fc, name, ft = struct.unpack_from('<5I', img.data, p - BASE)
        dll = img.cstr(BASE + name, 64) if 0x1000 < name < img.size else None
        if dll and dll.lower().endswith(b'.dll') and 0x1000 < ft < img.size:
            th = oft or ft
            for i in range(2000):
                v = img.u32(BASE + th + 4 * i)
                if v == 0:
                    break
                if v & 0x80000000:
                    fn = '#%d' % (v & 0xFFFF)
                else:
                    s = img.cstr(BASE + v + 2, 128) if 0 < v < img.size else None
                    fn = s.decode('latin-1') if s else hex(v)
                out[BASE + ft + 4 * i] = (dll.decode('latin-1').upper(), fn)
            p += 20
            continue
        p += 4
    return out


# ---------------------------------------------------------------------------------------------------------------------------------------------
# The mapper: every method, and their answers put together.


def fnv1a64(b):
    h = 0xCBF29CE484222325
    for x in b:
        h = ((h ^ x) * 0x100000001B3) & 0xFFFFFFFFFFFFFFFF
    return h


def func_extent(img, va, most=0x4000):
    """The bytes of a function from va to its end as a byte scan sees it: up to int3 padding, the next function's start (a call target), a ret
    or jmp that no earlier branch of the function jumps past, or `most`."""
    fs = img.funcs()
    i = bisect.bisect_right(fs, va)
    if i < len(fs) and fs[i] - va < most:
        most = fs[i] - va
    run = decode_run(img, va, va + most, most=5000)
    end = va
    reach = va
    for ins in run:
        if ins.flow == 'int3':
            break
        end = ins.at + ins.len
        if ins.flow in ('jcc', 'jmp') and ins.target is not None and va <= ins.target < va + most:
            reach = max(reach, ins.target)
        if ins.flow in ('ret', 'jmp') and end > reach:
            break
    return end - va


def same_code(old, new, a, b, n):
    """Whether old[a, a+n) and new[b, b+n) are the same instructions with the same displacements and immediates, only absolute operands
    inside the image and rel32 targets differing (and those consistently: a rel32 whose old target is in [a, a+n) must keep its offset)."""
    run = decode_run(old, a, a + n, most=20000)
    if not run or run[-1].at + run[-1].len != a + n:
        return False, 'old: no instruction boundary at the end'
    for ins in run:
        o = ins.at - BASE
        no = b + (ins.at - a) - BASE
        nins = decode(new.data, no, b + (ins.at - a))
        if nins.bad or nins.len != ins.len or nins.op != ins.op:
            return False, 'differs at old %08X / new %08X' % (ins.at, b + (ins.at - a))
        raw_o = old.data[o:o + ins.len]
        raw_n = new.data[no:no + ins.len]
        m = bytearray(b'\xFF' * ins.len)
        for (off, size, kind) in ins.fields:
            if kind == 'rel' and size == 4:
                t = ins.target
                if a <= t < a + n:
                    if nins.target != b + (t - a):
                        return False, 'a jump inside moved at old %08X' % ins.at
                for k in range(off, off + size):
                    m[k] = 0
            elif kind in ('moffs', 'far') or (size == 4 and kind in ('adisp', 'disp', 'imm') and old.inside(struct.unpack_from('<I', raw_o, off)[0])):
                for k in range(off, off + size):
                    m[k] = 0
        for k in range(ins.len):
            if m[k] and raw_o[k] != raw_n[k]:
                return False, 'byte %d of the instruction at old %08X: %02X -> %02X' % (k, ins.at, raw_o[k], raw_n[k])
    return True, 'same %d bytes' % n


def displacement_diffs(old, new, a, b, n):
    """Instruction by instruction over [a, a+n) / [b, b+n), the displacements and small immediates that differ (struct offsets)."""
    out = []
    for ins in decode_run(old, a, a + n, most=20000):
        nb = b + (ins.at - a)
        nins = decode(new.data, nb - BASE, nb)
        if nins.bad or nins.len != ins.len or nins.op != ins.op:
            out.append((ins.at, nb, 'structure', None, None))
            break
        for f in ins.fields:
            if f[2] in ('disp', 'imm') and not (f[1] == 4 and old.inside(value_of(old.data, ins.at - BASE, f))):
                ov = value_of(old.data, ins.at - BASE, f)
                nv = value_of(new.data, nb - BASE, f)
                if ov != nv:
                    out.append((ins.at, nb, f[2], ov, nv))
    return out


# The methods' families: an answer is HIGH when two families agree (content: the bytes; graph: who names it; name: what it is called; layout:
# where its neighbours went).
FAMILY = {'sig': 'content', 'whole': 'content', 'content': 'content', 'vtable-code': 'content',
          'xref': 'graph', 'table': 'graph', 'slots': 'graph', 'getType': 'graph',
          'rtti': 'name', 'rtti-msvc': 'name', 'string': 'name', 'import': 'name', 'rtti+offset': 'name',
          'neighbors': 'layout', 'layout': 'layout', 'hand': 'hand'}

# Answers worked out by hand with dumpbin on both images (each one's evidence written out); filled in below the Mapper.
HAND = {}


class Mapper:
    def __init__(self, old, new, log=None):
        self.old, self.new = old, new
        self.log = log or (lambda *a: None)
        self.rold = Reflection(old)
        self.rnew = Reflection(new)
        self.iold = imports(old)
        self.inew = imports(new)
        self.inew_by = {v: k for k, v in self.inew.items()}
        self.memo = {}
        self._busy = set()
        self.rdata_old = [(a, b) for (n, a, b, ch) in old.sections if n in ('.rdata',)]
        self.rdata_new = [(a, b) for (n, a, b, ch) in new.sections if n in ('.rdata',)]
        self.datas_new = [(a, b) for (n, a, b, ch) in new.sections if n in ('.rdata', '.data', 'typeinfo', 'fieldinf')]

    # ---- method c
    def sig(self, va, **kw):
        key = ('sig', va, tuple(sorted(kw.items())))
        if key not in self.memo:
            self.memo[key] = sig_map(self.old, self.new, va, **kw)
        return self.memo[key]

    # ---- references (method d's raw material)
    def refs(self, img, value, most=16):
        """Instructions in img's code with a 4-byte operand equal to value: [(start, field, insn)]."""
        out = []
        for p in img.find_all(struct.pack('<I', value), img.code, most=most * 6):
            for back in range(1, 12):
                s = p - back
                ins = decode(img.data, s - BASE, s)
                if ins.bad:
                    continue
                fl = [f for f in ins.fields if s + f[0] == p and f[1] == 4 and f[2] in ('imm', 'adisp', 'disp', 'moffs')]
                if not fl:
                    continue
                if boundaries_before(img, s, 128) is None:
                    continue
                out.append((s, fl[0], ins))
                break
            if len(out) >= most:
                break
        return out

    def site_via_function(self, s, n):
        """An old instruction at s (n bytes long) mapped through the function holding it: that function by its own signature, and its code the
        same from its start to the instruction's end. (new site, old function); new site None when that fails."""
        key = ('svf', s, n)
        if key in self.memo:
            return self.memo[key]
        f = self.containing_function(self.old, s)
        res = (None, f)
        if f is not None:
            nf, why = self.sig(f, back_ok=False)
            if nf is not None:
                ok, _ = same_code(self.old, self.new, f, nf, s - f + n)
                if ok:
                    res = (nf + (s - f), f)
        self.memo[key] = res
        return res

    def map_site(self, s, ins):
        """An old instruction's new place: by its own signature, and through its function; the two must not disagree. (new site, old function)"""
        ns, why = self.sig(s)
        ns2, f = self.site_via_function(s, ins.len)
        if ns is not None and ns2 is not None and ns != ns2:
            return None, f
        return (ns if ns is not None else ns2), f

    def via_refs(self, va, most=16):
        """Method d for data: each old instruction naming va mapped (its own signature or its function's), the new operand read.
        {new value: [(old site, new site, old function)]}"""
        key = ('vr', va, most)
        if key in self.memo:
            return self.memo[key]
        votes = {}
        for (s, fld, ins) in self.refs(self.old, va, most):
            ns, f = self.map_site(s, ins)
            if ns is None:
                continue
            nins = decode(self.new.data, ns - BASE, ns)
            if nins.bad or nins.op != ins.op or nins.len != ins.len:
                continue
            nf = [x for x in nins.fields if x[0] == fld[0] and x[1] == 4]
            if not nf:
                continue
            v = value_of(self.new.data, ns - BASE, nf[0])
            votes.setdefault(v, []).append((s, ns, f))
        self.memo[key] = votes
        return votes

    def via_callers(self, fn, most=24):
        """Method d for code: each old call or jump to fn mapped (its own signature or its function's), the new target read; absolute references to
        fn in code too (push offset fn). {new target: [(old site, new site, old function)]}"""
        votes = {}
        n = 0
        funcs = set()
        sites = self.old.calls().get(fn, [])
        if len(sites) > most:
            # the sites inside functions this run has mapped already first (their place is known), then the rest in order
            known = sorted(k[1] for k, r in self.memo.items() if k[0] == 'map' and r.get('new') is not None and r.get('kind') == 'function')
            inside = []
            for s in sites:
                i = bisect.bisect_right(known, s) - 1
                if i >= 0 and s - known[i] < 0x2000:
                    inside.append(s)
            sites = inside + [s for s in sites if s not in set(inside)]
        for s in sites[:most * 20]:
            ins = decode(self.old.data, s - BASE, s)
            if ins.bad or ins.target != fn or ins.flow not in ('call', 'jmp'):
                continue
            if boundaries_before(self.old, s, 128) is None:
                continue
            n += 1
            ns, f = self.map_site(s, ins)
            if ns is not None:
                nins = decode(self.new.data, ns - BASE, ns)
                if not nins.bad and nins.op == ins.op and nins.flow == ins.flow:
                    votes.setdefault(nins.target, []).append((s, ns, f))
                    funcs.add(f or s)
            if n >= most or len(funcs) >= 6:
                break
        for (s, fld, ins) in self.refs(self.old, fn, 6):
            ns, f = self.map_site(s, ins)
            if ns is None:
                continue
            nins = decode(self.new.data, ns - BASE, ns)
            nf = [x for x in nins.fields if x[0] == fld[0] and x[1] == 4]
            if nins.bad or nins.op != ins.op or not nf:
                continue
            votes.setdefault(value_of(self.new.data, ns - BASE, nf[0]), []).append((s, ns, f))
        return votes

    def containing_function(self, img, va, most=0x3000):
        """The start of the function va is in: the nearest call target or place after int3 padding from which a linear decode reaches va
        with no int3 on the way."""
        cands = set()
        fs = img.funcs()
        i = bisect.bisect_right(fs, va) - 1
        while i >= 0 and fs[i] >= va - most:
            cands.add(fs[i])
            i -= 1
        d = img.data
        o = va - BASE
        lo = max(0, o - most)
        j = o
        n = 0
        while j > lo and n < 400:
            j = d.rfind(b'\xCC', lo, j)
            if j < 0:
                break
            # (a start after int3 padding: 16-byte aligned, as every function of this image is, the padding after a ret or more padding)
            if d[j + 1] != 0xCC and j + 1 <= o and ((BASE + j + 1) & 0xF) == 0 and (d[j - 1] in (0xCC, 0xC3) or d[j - 3] == 0xC2):
                cands.add(BASE + j + 1)
            n += 1
        for f in sorted(cands, reverse=True):
            at = f
            while at < va:
                ins = decode(d, at - BASE, at)
                if ins.bad or ins.flow == 'int3':
                    break
                at += ins.len
            if at == va:
                return f
        return None

    def instruction_holding(self, img, va):
        """(start, delta) of the instruction va is inside of, when va isn't an instruction's start."""
        if boundaries_before(img, va, 128) is not None:
            return va, 0
        for dlt in range(1, 15):
            s = va - dlt
            if boundaries_before(img, s, 128) is None:
                continue
            ins = decode(img.data, s - BASE, s)
            if not ins.bad and ins.len > dlt:
                return s, dlt
        return None, None

    def map_function_quick(self, f):
        """A function by its signature, or, when it is a getType, by its TypeInfo's name (for the table method)."""
        nf, why = self.sig(f)
        if nf is not None:
            return nf
        ti = self.rold.getter_ti.get(f)
        if ti is not None:
            nti, why2 = self.typeinfo_by_name(ti)
            g = self.rnew.getters.get(nti, []) if nti else []
            if len(g) == 1:
                return g[0]
        return None

    def table_pos(self, p, back=48, ahead=16, start=None):
        """Where a table of function pointers (a vtable) that holds old position p is in the new build, by its other entries: each mapped
        on its own (signature, or getType by name), and the one new place that holds them at the same distances. (new position, why)"""
        old, new = self.old, self.new
        mapped = []
        # the run of code pointers around p: the table itself
        lo_k, hi_k = 0, 0
        # (a Frostbite vtable starts at its getType: the slots before it are another vtable's)
        st = start if start is not None else (p if old.u32(p) in self.rold.getter_ti else self.vtable_start(p))
        if st is not None:
            back = min(back, (p - st) // 4)
        while lo_k > -back and old.section(p + 4 * (lo_k - 1)) == '.rdata' and old.is_code(old.u32(p + 4 * (lo_k - 1))):
            lo_k -= 1
        while hi_k < ahead and old.section(p + 4 * (hi_k + 1)) == '.rdata' and old.is_code(old.u32(p + 4 * (hi_k + 1))) and \
                old.u32(p + 4 * (hi_k + 1)) not in self.rold.getter_ti:
            hi_k += 1
        for k in range(lo_k, hi_k + 1):
            if k == 0:
                continue
            nf = self.map_function_quick(old.u32(p + 4 * k))
            if nf is not None:
                mapped.append((k, nf))
        if len(mapped) < 2:
            return None, 'table: %d of its other entries mapped' % len(mapped)
        mapped.sort(key=lambda kf: abs(kf[0]))
        counts = {}
        for (k1, f1) in mapped[:6]:
            for h in new.find_all(struct.pack('<I', f1), self.rdata_new, most=4000):
                q = h - 4 * k1
                if q in counts:
                    continue
                counts[q] = sum(1 for (k, f) in mapped if new.u32(q + 4 * k) == f)
        if not counts:
            return None, 'table: none of its entries found'
        best = sorted(counts.items(), key=lambda kv: -kv[1])
        if best[0][1] >= 2 and best[0][1] >= (len(mapped) + 1) // 2 and (len(best) == 1 or best[1][1] < best[0][1]):
            return best[0][0], 'table: %d of %d mapped entries around it (%d to %d) in one new table' % (best[0][1], len(mapped), lo_k, hi_k)
        return None, 'table: not one new table (%s)' % ', '.join('%08X:%d' % kv for kv in best[:3])

    def via_tables(self, fn):
        """Method d through tables: each old vtable slot holding fn read again in the new build, its vtable placed by the vtable's own mapping
        (or, failing that, by its other entries). {new function: [(old slot, new slot, old vtable)]}"""
        votes = {}
        for p in self.old.find_all(struct.pack('<I', fn), self.rdata_old, most=8):
            st = self.vtable_head(p)
            q = None
            if st is not None and ('map', st, 'vtable') not in self._busy:
                self._busy.add(('map', st, 'vtable'))
                try:
                    r = self.map(st, 'vtable')
                finally:
                    self._busy.discard(('map', st, 'vtable'))
                if r['new'] is not None and r['confidence'] in ('HIGH', 'MEDIUM'):
                    q = r['new'] + (p - st)
            if q is None:
                q, why = self.table_pos(p, start=st)
            if q is not None:
                votes.setdefault(self.new.u32(q), []).append((p, q, st if st is not None else p))
        return votes

    def vtable_head(self, p):
        """The start of the vtable whose slot p is: the nearest place at or before p that code names (a constructor writes it into its
        objects) or that holds a getType, with code pointers all the way."""
        old = self.old
        q = p
        while q > p - 0x800:
            v = old.u32(q)
            if not old.is_code(v):
                return None
            if v in self.rold.getter_ti or self.refs(old, q, 1):
                return q
            q -= 4
        return None

    def vtable_start(self, p, most=0x600):
        """The start of the Frostbite vtable an rdata address p is inside of: its slot 0 a getType, every slot between a code pointer."""
        old = self.old
        q = p
        while q > p - most:
            v = old.u32(q)
            if not old.is_code(v):
                return None
            if v in self.rold.getter_ti:
                return q
            q -= 4
        return None

    def ref_targets(self, img, lo, hi):
        """Every address in [lo, hi] that an instruction of img's code names as an absolute operand: {address: count}."""
        key = ('rt', id(img), lo, hi)
        if key in self.memo:
            return self.memo[key]
        out = {}
        d = img.data
        for top in range(lo >> 16, (hi >> 16) + 1):
            a = max(lo, top << 16)
            b = min(hi, (top << 16) | 0xFFFF)
            rx = re.compile(b'(?s).[' + re.escape(bytes([(a >> 8) & 0xFF])) + b'-' + re.escape(bytes([(b >> 8) & 0xFF])) + b']' +
                            re.escape(struct.pack('<H', top)))
            for (cl, ch) in img.code:
                for m in rx.finditer(d, cl - BASE, ch - BASE):
                    v = struct.unpack_from('<I', d, m.start())[0]
                    if not (a <= v <= b):
                        continue
                    pp = BASE + m.start()
                    for back in range(1, 12):
                        s0 = pp - back
                        ins = decode(d, s0 - BASE, s0)
                        if ins.bad:
                            continue
                        if [f for f in ins.fields if s0 + f[0] == pp and f[1] == 4 and f[2] in ('imm', 'adisp', 'disp', 'moffs')]:
                            out[v] = out.get(v, 0) + 1
                            break
        self.memo[key] = out
        return out

    def agreed(self, votes, least=1):
        """The one new value a vote gives (every distinct function agreeing), and how many distinct functions gave it; (None, 0) on a split."""
        if not votes or len(votes) != 1:
            return None, 0
        v, lst = next(iter(votes.items()))
        n = len(set((f or s) for (s, ns, f) in lst))
        return (v, n) if n >= least else (None, 0)

    def via_layout(self, va, reaches=(0x80, 0x200, 0x800, 0x2000, 0x8000)):
        """Data by its neighbours: the nearest addresses below and above va that code names, each mapped by its own references (every reference
        agreeing); when both moved by the same amount, va moved by it too. (new, evidence, sides) with sides 2 when both agree, 1 when one side
        only, 0 when none; a split is said in the evidence."""
        old, new = self.old, self.new
        sec = old.section(va)
        below = above = None
        tried = set()
        for R in reaches:
            tg = self.ref_targets(old, va - R, va + R)
            if below is None:
                for v in sorted([x for x in tg if x <= va and old.section(x) == sec], reverse=True)[:6]:
                    if v in tried:
                        continue
                    tried.add(v)
                    nv, k = self.agreed(self.via_refs(v, 12))
                    if nv is not None:
                        below = (v, nv - v, k)
                        break
            if above is None:
                for v in sorted([x for x in tg if x > va and old.section(x) == sec])[:6]:
                    if v in tried:
                        continue
                    tried.add(v)
                    nv, k = self.agreed(self.via_refs(v, 12))
                    if nv is not None:
                        above = (v, nv - v, k)
                        break
            if below is not None and above is not None:
                break
        say = lambda s: '%08X%+X (%d fn)' % (s[0], s[1], s[2])
        if below and above:
            if below[1] == above[1]:
                return va + below[1], 'layout: the nearest named neighbours both moved %+X (below %s, above %s)' % (below[1], say(below), say(above)), 2
            return None, 'layout: the neighbours moved differently (below %s, above %s)' % (say(below), say(above)), (below, above)
        one = below or above
        if one:
            return va + one[1], 'layout: one side only, %s %s' % ('below' if below else 'above', say(one)), 1
        return None, 'layout: no named neighbour mapped', 0

    def func_starts_near(self, va, reach):
        old = self.old
        fs = old.funcs()
        i = bisect.bisect_left(fs, va - reach)
        out = set()
        while i < len(fs) and fs[i] < va + reach:
            out.add(fs[i])
            i += 1
        d = old.data
        for o in range(va - reach - BASE, va + reach - BASE):
            if d[o - 1] == 0xCC and d[o] != 0xCC:
                out.add(BASE + o)
        return out

    def via_neighbors(self, va, reach=0x400):
        """Code by its neighbours: the nearest functions before and after va that map on their own (a unique signature and the whole function
        the same there) give each a shift; the places va + shift where va's own code is found the same. (new, evidence, sides)"""
        old, new = self.old, self.new
        starts = self.func_starts_near(va, reach)

        def first_shift(lst):
            for f in lst:
                nf, why = self.sig(f, back_ok=False)
                if nf is None:
                    continue
                n = func_extent(old, f)
                ok, _ = same_code(old, new, f, nf, n)
                if ok:
                    return (f, nf - f)
            return None
        b = first_shift(sorted([f for f in starts if f < va], reverse=True)[:10])
        a = first_shift(sorted([f for f in starts if f > va])[:10])
        n = func_extent(old, va)
        cands = {}
        for side, nm in ((b, 'before'), (a, 'after')):
            if side is not None:
                cands.setdefault(va + side[1], []).append('%s %08X%+X' % (nm, side[0], side[1]))
        good = [(c, w) for c, w in cands.items() if same_code(old, new, va, c, n)[0]]
        if len(good) == 1:
            c, w = good[0]
            return c, 'neighbors: %s, its %d bytes the same there' % (', '.join(w), n), len(w)
        if not good:
            return None, 'neighbors: %s' % ('; '.join('%08X by %s' % (c, ', '.join(w)) for c, w in cands.items()) or 'none mapped') + ' (not its code)', 0
        return None, 'neighbors: two places (%s)' % ', '.join('%08X' % c for c, w in good), 0

    def copies(self, va):
        """How many places of each build's code hold the function at va (its whole body, absolute addresses and calls masked)."""
        key = ('copies', va)
        if key not in self.memo:
            n = func_extent(self.old, va)
            run = decode_run(self.old, va, va + n)
            pat, msk = masked(self.old, run)
            self.memo[key] = (len(search(self.old, pat, msk, most=40)), len(search(self.new, pat, msk, most=40)), n)
        return self.memo[key]

    def vtable_code(self, vt, nvt, most=400):
        """Two vtables slot by slot: whether each slot's function is the same code (only addresses differing). (same, slots, differing slots)"""
        old, new = self.old, self.new
        same, n, diff = 0, 0, []
        for k in range(most):
            of = old.u32(vt + 4 * k)
            if not old.is_code(of) or (k and of in self.rold.getter_ti):
                break
            nf = new.u32(nvt + 4 * k)
            n += 1
            if not new.is_code(nf):
                diff.append(k)
                continue
            ok, why = same_code(old, new, of, nf, func_extent(old, of, most=0x1000))
            if ok:
                same += 1
            else:
                diff.append(k)
        return same, n, diff

    # ---- method a
    def vtable_by_type(self, vt):
        old, new = self.old, self.new
        g = old.u32(vt)
        ti = self.rold.getter_ti.get(g)
        if ti is None:
            return None, 'rtti: slot 0 (%08X) is no getType' % g
        name = self.rold.names[ti]
        cands = self.rnew.by_name.get(name, [])
        if len(cands) != 1:
            return None, 'rtti: %d new TypeInfos named %s' % (len(cands), name)
        nti = cands[0]
        vts = []
        for ng in self.rnew.getters.get(nti, []):
            vts += new.find_all(struct.pack('<I', ng), self.rdata_new)
        ovts = []
        for og in self.rold.getters.get(ti, []):
            ovts += old.find_all(struct.pack('<I', og), self.rdata_old)
        if len(vts) == 1 and len(ovts) == 1:
            return vts[0], 'rtti: getType -> %s, the one vtable with its getType' % name
        if not vts:
            return None, 'rtti: %s has no new vtable with its getType' % name
        # More than one: the slots after slot 0 decide (each old slot's function mapped by its signature).
        scores = []
        for p in vts:
            sc = 0
            for k in range(1, 12):
                of = old.u32(vt + 4 * k)
                if not old.is_code(of):
                    break
                nf, _ = self.sig(of)
                if nf is not None and new.u32(p + 4 * k) == nf:
                    sc += 1
            scores.append((sc, p))
        scores.sort(reverse=True)
        if scores[0][0] > 0 and (len(scores) == 1 or scores[0][0] > scores[1][0]):
            return scores[0][1], 'rtti: getType -> %s; %d vtables with it, this one by %d more slots' % (name, len(vts), scores[0][0])
        return None, 'rtti: getType -> %s; %d vtables with it, none told apart' % (name, len(vts))

    def vtable_by_slots(self, vt, most=12):
        """A vtable by its slots: each old slot's function mapped by its signature, the new read-only data searched for a table holding them."""
        old, new = self.old, self.new
        mapped = []
        for k in range(0, most):
            of = old.u32(vt + 4 * k)
            if not old.is_code(of):
                break
            nf, why = self.sig(of)
            if nf is not None:
                mapped.append((k, nf))
        if len(mapped) < 2:
            return None, 'slots: %d of the first slots mapped' % len(mapped)
        k0, f0 = mapped[0]
        best = []
        for p in new.find_all(struct.pack('<I', f0), self.rdata_new, most=5000):
            t = p - 4 * k0
            sc = sum(1 for (k, f) in mapped if new.u32(t + 4 * k) == f)
            best.append((sc, t))
        best.sort(reverse=True)
        if best and best[0][0] >= 2 and best[0][0] >= len(mapped) - 1 and (len(best) == 1 or best[1][0] < best[0][0]):
            return best[0][1], 'slots: %d of %d mapped slots in one table' % (best[0][0], len(mapped))
        return None, 'slots: no one table (%s)' % ', '.join('%08X:%d' % (t, sc) for sc, t in best[:3])

    def msvc_rtti(self, vt):
        old, new = self.old, self.new
        col = old.u32(vt - 4)
        if not old.inside(col) or old.section(col) != '.rdata':
            return None, 'msvc rtti: no locator'
        sig, off, cd, td, chd = struct.unpack_from('<5I', old.data, col - BASE)
        if sig != 0 or not old.inside(td):
            return None, 'msvc rtti: no locator'
        name = old.cstr(td + 8)
        if not name or not name.startswith(b'.?A'):
            return None, 'msvc rtti: no type descriptor'
        tds = [h - 8 for h in new.find_all(name + b'\0', self.datas_new)]
        out = []
        for ntd in tds:
            for c in new.find_all(struct.pack('<I', ntd), self.rdata_new):
                ncol = c - 12
                if new.u32(ncol) == 0 and new.u32(ncol + 4) == off:
                    for v in new.find_all(struct.pack('<I', ncol), self.rdata_new):
                        out.append(v + 4)
        if len(out) == 1:
            return out[0], 'msvc rtti: %s' % name.decode('latin-1')
        return None, 'msvc rtti: %s, %d new vtables' % (name.decode('latin-1'), len(out))

    def typeinfo_by_name(self, ti):
        name = self.rold.names.get(ti) or self.rold.name_of(ti)
        if name is None:
            return None, 'rtti: no TypeInfo name at %08X' % ti
        cands = self.rnew.by_name.get(name, [])
        if len(cands) == 1:
            return cands[0], 'rtti: TypeInfo named %s' % name
        return None, 'rtti: %d new TypeInfos named %s' % (len(cands), name)

    def typeinfo_by_getter(self, ti):
        votes = {}
        for g in self.rold.getters.get(ti, []):
            ng, why = self.sig(g, back_ok=False)
            if ng is not None:
                nti = self.rnew.getter_ti.get(ng)
                if nti:
                    votes.setdefault(nti, []).append((g, ng, g))
        return votes

    def field_by_name(self, rec):
        """A field record (or a place inside one) by its class's and its own name."""
        start = rec - (rec - self._field_base(rec)) % 12 if self._field_base(rec) else rec
        ti, idx = self.rold.owner_of_field(start)
        if ti is None:
            return None, 'rtti: no class holds a field record at %08X' % rec, None
        cls = self.rold.names[ti]
        flds = self.rold.fields(ti)
        r, fname, flags, off, typ = flds[idx]
        cands = self.rnew.by_name.get(cls, [])
        if len(cands) != 1:
            return None, 'rtti: %d new classes named %s' % (len(cands), cls), None
        for (nr, nname, nflags, noff, ntyp) in self.rnew.fields(cands[0]):
            if nname == fname:
                return nr + (rec - r), 'rtti: %s.%s (old +0x%X flags %04X, new +0x%X flags %04X)' % (cls, fname, off, flags, noff, nflags), (off, noff)
        return None, 'rtti: %s has no field %s in the new build' % (cls, fname), None

    def _field_start(self, rec):
        b = self._field_base(rec)
        return None if b is None else rec - (rec - b) % 12

    def type_content(self, ti, nti):
        """Content checks of a TypeInfo mapped by name: the same size, flags and field count in its data, and the same field names."""
        old, new = self.old, self.new
        d, nd = old.u32(ti), new.u32(nti)
        try:
            same = old.u32(d + 4) == new.u32(nd + 4) and old.u8(d + 0xD) == new.u8(nd + 0xD)
        except (IndexError, struct.error):
            return None
        if not same:
            return None
        f0 = [f[1] for f in self.rold.fields(ti)]
        f1 = [f[1] for f in self.rnew.fields(nti)]
        if f0 != f1:
            return None
        return 'its size 0x%X, flags %04X and %d field names the same' % (old.u32(d + 4) >> 16, old.u32(d + 4) & 0xFFFF, len(f0))

    def _field_base(self, rec):
        ti, idx = self.rold.owner_of_field(rec)
        if ti is None:
            return None
        recs, count = self.rold.records(self.old.u32(ti))
        return recs

    # ---- method b
    def string(self, va):
        s = self.old.cstr(va, 4096)
        if s is None or len(s) < 2:
            return None, 'string: no text at %08X' % va
        prev = self.old.data[va - BASE - 1]
        hits = self.new.find_all(b'\0' + s + b'\0', self.datas_new)
        hits = [h + 1 for h in hits]
        if prev != 0:
            return None, 'string: %r is the tail of a longer one' % s[:40]
        if len(hits) == 1:
            return hits[0], 'string: %r, one place' % s[:48].decode('latin-1')
        return None, 'string: %r, %d places' % (s[:48].decode('latin-1'), len(hits))

    # ---- imports
    def import_slot(self, va):
        e = self.iold.get(va)
        if not e:
            return None, 'import: no slot at %08X' % va
        n = self.inew_by.get(e)
        if n:
            return n, 'import: %s!%s' % e
        return None, 'import: %s!%s not imported by the new build' % e

    # ---- putting them together
    def kind_of(self, va):
        old = self.old
        sec = old.section(va)
        if sec is None:
            return 'outside'
        if old.is_code(va):
            if old.calls().get(va) or old.data[va - BASE - 1] in (0xCC, 0xC3) or old.find_all(struct.pack('<I', va), self.rdata_old, most=1):
                return 'function'
            return 'code'
        if sec == '.rdata':
            if old.u32(va) in self.rold.getter_ti:
                return 'vtable'
            s = old.cstr(va, 512)
            if s and len(s) >= 3 and all(32 <= c < 127 or c in (9, 10, 13) for c in s) and old.data[va - BASE - 1] == 0:
                return 'string'
            if old.is_code(old.u32(va)) and old.is_code(old.u32(va + 4)):
                return 'vtable'
            return 'const'
        if sec in ('typeinfo', '.data'):
            if va in self.rold.names:
                return 'typeinfo'
            if va in self.rold.datas:
                return 'typedata'
            return 'global'
        if sec == 'fieldinf':
            return 'field'
        if sec == '.idata':
            return 'import'
        return sec

    def map(self, va, kind=None):
        key = ('map', va, kind)
        if key in self.memo:
            return self.memo[key]
        r = self._map(va, kind or self.kind_of(va))
        self.memo[key] = r
        return r

    def _map(self, va, kind):
        old, new = self.old, self.new
        answers = []  # (method, new, evidence, families)
        notes = []
        dup = None

        def add(method, v, ev, fams=None):
            answers.append((method, v, ev, tuple(fams) if fams else (FAMILY.get(method.split('-majority')[0], 'other'),)))

        def vote(method, votes, what):
            if not votes:
                notes.append('%s: none' % method)
                return None
            nfn = {k: len(set((f or s) for (s, ns, f) in v)) for k, v in votes.items()}
            if len(votes) == 1:
                v, lst = next(iter(votes.items()))
                add(method, v, '%s: %d %s in %d function%s agree (%s)' % (method, len(lst), what, nfn[v], '' if nfn[v] == 1 else 's',
                                                                          ', '.join('%08X->%08X' % (s, ns) for (s, ns, f) in lst[:3])))
                return v
            ranked = sorted(votes.items(), key=lambda kv: -nfn[kv[0]])
            notes.append('%s: split %s' % (method, ', '.join('%08X in %d fn (%s)' % (k, nfn[k], ','.join('%08X' % s for (s, ns, f) in v[:3]))
                                                              for k, v in ranked[:4])))
            best, second = ranked[0], ranked[1]
            if nfn[best[0]] >= 2 and nfn[best[0]] >= 3 * nfn[second[0]]:
                add(method + '-majority', best[0], '%s: %d of %d functions' % (method, nfn[best[0]], sum(nfn.values())))
            return None

        if kind == 'code':
            s0, dlt = self.instruction_holding(old, va)
            if s0 is not None and dlt:
                r = self.map(s0, 'code')
                res = dict(r)
                res.update(old=va, kind='code', new=(r['new'] + dlt) if r['new'] is not None else None,
                           evidence='inside the instruction at %08X (+%d): %s' % (s0, dlt, r['evidence']))
                return res
        if kind in ('function', 'code'):
            nv, why = self.sig(va, back_ok=(kind == 'code'))
            if nv is None and kind == 'function':
                nv, why = self.sig(va, back_ok=True)
            if nv is not None:
                if kind == 'function':
                    n = func_extent(old, va)
                    ok, why4 = same_code(old, new, va, nv, n)
                    if ok:
                        add('whole', nv, 'the whole function the same (%d bytes, only addresses differ)' % n)
                    else:
                        why += '; the whole function not the same there: ' + why4
                add('sig', nv, why)
            else:
                notes.append(why)
            if kind == 'function':
                cv = self.via_callers(va)
                vote('xref', cv, 'calls/refs')
                tv = self.via_tables(va)
                vote('table', tv, 'vtable slots')
                n = func_extent(old, va)
                for cand in set(list(cv) + list(tv)):
                    if cand != nv and same_code(old, new, va, cand, n)[0]:
                        add('whole', cand, 'the whole function the same at the callers\' target (%d bytes, only addresses differ)' % n)
                if va in self.rold.getter_ti:
                    ti = self.rold.getter_ti[va]
                    rt = self.map(ti, 'typeinfo')
                    if rt['new'] is not None:
                        g = self.rnew.getters.get(rt['new'], [])
                        if len(g) == 1:
                            add('rtti', g[0], 'a getType: its TypeInfo %08X (%s) -> %08X (%s, %s), whose one getType' %
                                (ti, self.rold.names.get(ti), rt['new'], rt['methods'], rt['confidence']))
                        else:
                            notes.append('rtti: the new TypeInfo %08X has %d getType functions' % (rt['new'], len(g)))
                            for cand in set(a[1] for a in answers):
                                if self.rnew.getter_ti.get(cand) == rt['new']:
                                    add('rtti', cand, 'a getType returning the mapped TypeInfo %08X (%s, %s; one of its %d getType functions)' %
                                        (rt['new'], self.rold.names.get(ti), rt['confidence'], len(g)))
                dup = self.copies(va)
                if not answers or len(set(a[1] for a in answers)) > 1 or dup[1] > 1 or \
                        all(FAMILY.get(a[0].split('-majority')[0]) == 'content' for a in answers):
                    nb, why5, sides = self.via_neighbors(va)
                    if nb is not None:
                        add('neighbors', nb, why5)
                    else:
                        notes.append(why5)
            else:
                f = self.containing_function(old, va)
                if f is not None:
                    fr = self.map(f, 'function')
                    if fr['new'] is not None:
                        ok, why3 = same_code(old, new, f, fr['new'], va - f)
                        if ok:
                            add('func+offset', fr['new'] + (va - f), 'in %08X (%s, %s) at +0x%X, %s' % (f, fr['methods'], fr['confidence'], va - f, why3),
                                fams=fr['families'] if fr['confidence'] in ('HIGH', 'MEDIUM') else ('content',))
                        else:
                            notes.append('func+offset: %s' % why3)
        elif kind == 'vtable':
            refs = self.via_refs(va)
            head = self.vtable_head(va)
            if head is not None and head != va:
                # a slot inside a vtable (nothing names it but as part of the table): the vtable mapped, the same offset
                r = self.map(head, 'vtable')
                if r['new'] is not None:
                    add('vtable+offset', r['new'] + (va - head), 'vtable %08X (%s, %s) +0x%X' % (head, r['methods'], r['confidence'], va - head),
                        fams=r['families'] if r['confidence'] in ('HIGH', 'MEDIUM') else ('graph',))
                q, why = self.table_pos(va, start=head)
                (add('table', q, why) if q is not None else notes.append(why))
                vote('xref', refs, 'code references')
            else:
                if old.u32(va) in self.rold.getter_ti:
                    nv, why = self.vtable_by_type(va)
                    (add('rtti', nv, why) if nv else notes.append(why))
                nv, why = self.vtable_by_slots(va)
                (add('slots', nv, why) if nv else notes.append(why))
                nv, why = self.msvc_rtti(va)
                (add('rtti-msvc', nv, why) if nv else None)
                vote('xref', refs, 'code references')
                q, why = self.table_pos(va, start=va)
                (add('table', q, why) if q is not None else notes.append(why))
                for cand in set(a[1] for a in answers):
                    same, n, diff = self.vtable_code(va, cand)
                    if n and same == n:
                        add('vtable-code', cand, 'all %d slots hold the same code at %08X' % (n, cand))
                    elif n:
                        notes.append('vtable-code at %08X: %d of %d slots the same code (differ: %s)' % (cand, same, n, ','.join(str(k) for k in diff[:10])))
        elif kind == 'typeinfo':
            nv, why = self.typeinfo_by_name(va)
            (add('rtti', nv, why) if nv else notes.append(why))
            if nv:
                c = self.type_content(va, nv)
                if c:
                    add('content', nv, c)
            vote('getType', self.typeinfo_by_getter(va), 'getType functions')
            vote('xref', self.via_refs(va), 'code references')
        elif kind == 'typedata':
            ti = self.rold.datas.get(va)
            if ti:
                r = self.map(ti, 'typeinfo')
                if r['new'] is not None:
                    add('rtti', new.u32(r['new']), 'the data of TypeInfo %08X -> %08X (%s)' % (ti, r['new'], r['confidence']))
                    c = self.type_content(ti, r['new'])
                    if c:
                        add('content', new.u32(r['new']), c)
            vote('xref', self.via_refs(va), 'code references')
        elif kind == 'field':
            nv, why, offs = self.field_by_name(va)
            (add('rtti', nv, why) if nv else notes.append(why))
            if nv and offs and offs[0] == offs[1]:
                r0 = self._field_start(va)
                if r0 is not None and old.u32(r0 + 4) == new.u32(nv - (va - r0) + 4):
                    add('content', nv, 'the record\'s flags and offset word the same (%08X)' % old.u32(r0 + 4))
            vote('xref', self.via_refs(va), 'code references')
        elif kind == 'string':
            nv, why = self.string(va)
            (add('string', nv, why) if nv else notes.append(why))
            vote('xref', self.via_refs(va), 'code references')
        elif kind == 'import':
            nv, why = self.import_slot(va)
            (add('import', nv, why) if nv else notes.append(why))
            vote('xref', self.via_refs(va), 'code references')
        elif kind in ('global', 'const'):
            xv = self.via_refs(va)
            vote('xref', xv, 'code references')
            lv, why, sides = self.via_layout(va)
            if lv is not None:
                add('layout', lv, why)
            else:
                notes.append(why)
            cands = set(a[1] for a in answers)
            if kind == 'const':
                for cand in cands:
                    if new.inside(cand) and new.u32(cand) == old.u32(va):
                        add('content', cand, 'the same value there (%08X)' % old.u32(va))
            else:
                for cand in cands:
                    if not new.inside(cand + 0x40):
                        continue
                    ow = [old.u32(va - 0x20 + 4 * i) for i in range(24)]
                    nw = [new.u32(cand - 0x20 + 4 * i) for i in range(24)]
                    eq = sum(1 for x, y in zip(ow, nw) if x == y and x not in (0, 0xFFFFFFFF))
                    if eq >= 6 and sum(1 for x, y in zip(ow, nw) if x == y) >= 18:
                        add('content', cand, '%d of the 24 words around it the same there (%d not 0 or -1)' %
                            (sum(1 for x, y in zip(ow, nw) if x == y), eq))
            # a TypeInfo's own field (its +0x14 class id): the TypeInfo mapped
            for back in (0x14, 0x16):
                own = va - back
                if own in self.rold.names and old.section(own) == 'typeinfo':
                    r = self.map(own, 'typeinfo')
                    if r['new'] is not None:
                        add('rtti+offset', r['new'] + back, 'TypeInfo %08X (%s) +0x%X' % (own, self.rold.names[own], back))
                    break
        else:
            notes.append('no method for %s' % kind)

        if va in HAND:
            add('hand', HAND[va][0], 'by hand: ' + HAND[va][1])
            answers.insert(0, answers.pop())
        cands = {}
        for (m, v, e, fams) in answers:
            cands.setdefault(v, []).append((m, e, fams))
        res = {'old': va, 'kind': kind, 'new': None, 'methods': '', 'confidence': 'unmapped', 'evidence': '', 'notes': notes,
               'answers': [(m, v, e) for (m, v, e, f) in answers], 'families': ()}
        if dup is not None:
            res['copies'] = dup

        def fams_of(ms):
            return set(f for (m, e, fs) in ms for f in fs)
        if not cands:
            res['evidence'] = '; '.join(notes)[:700]
            return res
        if len(cands) > 1:
            ranked = sorted(cands.items(), key=lambda kv: (-len(fams_of(kv[1])), -len(kv[1])))
            v, ms = ranked[0]
            text = ' | '.join('%08X by %s (%s)' % (k, '+'.join(m for m, e, f in vv), vv[0][1][:140]) for k, vv in ranked)
            if len(fams_of(ms)) > len(fams_of(ranked[1][1])):
                res.update(new=v, methods='+'.join(m for m, e, f in ms), confidence='LOW', evidence=('methods disagree: ' + text)[:900],
                           families=tuple(sorted(fams_of(ms))))
            else:
                res.update(evidence=('methods disagree: ' + text)[:900])
            return res
        v, ms = next(iter(cands.items()))
        fams = fams_of(ms)
        methods = sorted(set(m.split('-majority')[0] for m, e, f in ms))
        lead = ''
        if dup is not None and dup[1] > 1:
            fams.discard('content')
            lead = 'its code is found %d times in the new build (%d in the old), so only the other methods tell the copies apart: ' % (dup[1], dup[0])
        if len(fams) >= 2:
            conf = 'HIGH'
        elif not fams:
            conf = 'LOW'
        else:
            fam = next(iter(fams))
            single = [(m, e) for (m, e, f) in ms if fam in f]
            conf = 'MEDIUM'
            if all(m.endswith('majority') for m, e in single):
                conf = 'LOW'
            elif fam == 'name':
                if any(m == 'import' for m, e in single) or any(m == 'string' and re.search(r"string: '(.{8,})', one place", e) for m, e in single):
                    conf = 'HIGH'
            elif fam == 'graph':
                k = [int(x) for m, e in single for x in re.findall(r' in (\d+) functions agree', e)]
                if k and max(k) >= 3:
                    conf = 'HIGH'
            elif fam == 'content':
                if not any(m in ('whole', 'vtable-code', 'content') for m, e in single):
                    mt = re.search(r'sig (\d+)\+(\d+) bytes', ' '.join(e for m, e in single))
                    if mt and int(mt.group(1)) + int(mt.group(2)) < 12:
                        conf = 'LOW'
            elif fam == 'layout':
                if not any('both moved' in e or ', its ' in e and 'before' in e and 'after' in e for m, e in single):
                    conf = 'LOW'
        res.update(new=v, methods='+'.join(methods), confidence=conf, evidence=(lead + ' | '.join(e for m, e, f in ms))[:900],
                   families=tuple(sorted(fams_of(ms))))
        return res


# ---------------------------------------------------------------------------------------------------------------------------------------------
# Worked out by hand (dumpbin /disasm on both images, side by side), where the methods alone stay below HIGH: each answer still has to agree
# with a method's own (the mapper adds it as one more family, 'hand').

_SEAT_RUN = ('ClientPlayer\'s small getters and setters 00812D40-00812E2A stand in the same order, with the same displacements, at '
             '008F4BC0-008F4C9A (+3E4h, +3D8h, +3D4h, +3C8h, the +3C0h test, +470h/+478h, +49Eh, the +3D0h setter 00812DF4 -> 008F4C64 whose '
             '6 bytes are unique in both builds, +3D0h, +4B0h, +4B4h); the old getter 00812D60 (mov eax,[ecx+1F0h]) is not in the new run, so '
             'everything from 00812D70 on moved +E1E70. ')
HAND.update({
    0x00812E00: (0x008F4C70, _SEAT_RUN + 'This one: mov eax,[ecx+3D0h]; ret, right after the +3D0h setter in both.'),
    0x00812D90: (0x008F4C00, _SEAT_RUN + 'This one: mov eax,[ecx+3D4h]; ret, between the +3D8h and +3C8h getters in both.'),
    0x00812D80: (0x008F4BF0, _SEAT_RUN + 'This one: mov eax,[ecx+3D8h]; ret, between the +3E4h and +3D4h getters in both.'),
    0x007C2590: (0x008A1D60, 'its run of small functions 007C2560-007C2615 (lea eax,[ecx+2Ch]; mov eax,[ecx+128h]; mov al,[ecx+381h]; this '
                             'mov eax,[ecx+3D0h]; the +28h/+2Ch/+30h/+38h setters; the name setter at +40h; a getType) is the same, in the same '
                             'order, at 008A1D30-008A1DE5 (+DF7D0); 8B 81 D0 03 00 00 C3 has one other copy in each build (00812E00 / 008F4C70)'),
    0x00FDBCF0: (0x00CFADF0, 'its run 00FDBCA0-00FDBD27 (mov eax,[ecx+10h]; mov eax,[ecx+14h]; the two +41Ch bit setters; this mov eax,[ecx+3D4h]; '
                             'the 0BAADBAADh test of +3ECh; the +8 bit 11 test and set) is the same, in the same order, at 00CFADA0-00CFAE27 '
                             '(-2E0F00); 8B 81 D4 03 00 00 C3 has one other copy in each build (00812D90 / 008F4C00)'),
    0x008A6CF0: (0x00987CC0, 'its one caller, 008A9657 in 008A9440, lands at 0098A2B7 in 0098A0A0 (008A9440 -> 0098A0A0 HIGH: the whole 631 bytes '
                             'the same), which calls 00987CC0; its 64 bytes (to its ret 4 and the tail jump) are the same there; the other copy of '
                             'these 64 bytes (008A39D0 / 00984BB0) is called from nowhere in either build'),
    0x022B8EE4: (0x022C8D84, 'the inline buffer of a fixed_vector of 256 pointers, read from the image\'s own words side by side: old begin '
                             '[022B8ED0] = 022B8EE4, end and capacity [022B8ED4]/[022B8ED8] = 022B92E4 (+0x400), buffer [022B8EE0] = 022B8EE4; '
                             'new [022C8D70] = 022C8D84, [022C8D74]/[022C8D78] = 022C9184, [022C8D80] = 022C8D84 (+FEA0, like its neighbours)'),
    0x022B8EF4: (0x022C8D94, 'slot 4 of kServerEntities\' buffer 022B8EE4 -> 022C8D84 (by hand: the fixed_vector\'s own words name the buffer in '
                             'both builds)'),
    0x022E8D14: (0x022E8D94, 'inside the allocator state 022E8BE0 (+0x134) -> 022E8C60 (HIGH: 15 code references in 13 functions); the three '
                             'states keep their 0x520 spacing (022E81A0/022E86C0/022E8BE0 -> 022E8220/022E8740/022E8C60) and their first words '
                             '(counts 1, 0x10, 2) line up. The word there is the allocator\'s own runtime bookkeeping (a heap pointer when dumped), '
                             'so the chain after it is one run\'s chance, not a layout'),
    0x022E8404: (0x022E8484, 'inside the allocator state 022E81A0 (+0x264) -> 022E8220 (HIGH: 14 code references in 13 functions); the three '
                             'states keep their 0x520 spacing and their first words (counts 1, 0x10, 2) line up. The word there is the '
                             'allocator\'s own runtime bookkeeping, so the chain after it is one run\'s chance, not a layout'),
    0x022E847C: (0x022E84FC, 'inside the allocator state 022E81A0 (+0x2DC) -> 022E8220 (HIGH: 14 code references in 13 functions); the three '
                             'states keep their 0x520 spacing and their first words line up. The word there is the allocator\'s own runtime '
                             'bookkeeping, so the chain after it is one run\'s chance, not a layout'),
    0x0238ABE4: (0x0237E6F4, 'a heap pointer in the static object next to the game camera; it moved -C4F0 like the game camera 0238AADC -> '
                             '0237E5EC (HIGH, 15 code references) and the render view 0238B4F8 -> 0237F008, and the words around it line up: '
                             'the allocator pointer at -0x1C and -4 (022E8BE0 -> 022E8C60, that state moved +0x80), the count 2 at -8'),
    0x021402C0: (0x021749A0, 'slot 16 (+0x40) of the vtable 02140280 -> 02174960 (HIGH by slots+table+vtable-code+xref: all 17 slots the same '
                             'code), holding 00FCE6F0 -> 00CED680 (HIGH: the whole 135 bytes the same)'),
})


# ---------------------------------------------------------------------------------------------------------------------------------------------
# The inventory: every build-dependent value in src\.

SRC = os.path.join(ROOT, 'src')


def src_files(src=None):
    """The source files the inventory reads: src's .cpp, .h and .inc but the build tables (src/gamebuild*.h, gamebuild.cpp), which hold the keys
    again (gamebuild.h's sites) and the mapped builds' own values (gamebuildNNNN.h, this map's output through tools/gamebuildgen.py)."""
    return [fn for fn in sorted(os.listdir(src or SRC)) if fn.endswith(('.cpp', '.h', '.inc')) and not fn.startswith('gamebuild')]


HEXLIT = re.compile(r'(?<![0-9A-Za-z_])0[xX]([0-9A-Fa-f]+)([uUlL]*)(?![0-9A-Za-z_])')
LO_VA, HI_VA = 0x00401000, 0x02489000   # bf3.exe's image: its first page of code to its end (base + 0x208A000), and a little more
LO_RVA, HI_RVA = 0x00010000, 0x0208A000


def comment_start(line, in_block):
    """Where a line's comment starts (len(line) if none), outside string and character literals; and whether a /* block runs on."""
    i, n = 0, len(line)
    q = None
    if in_block:
        e = line.find('*/')
        if e < 0:
            return 0, True
        # (the rest after the block's end is code)
        i = e + 2
        pre = 0
    while i < n:
        c = line[i]
        if q:
            if c == '\\':
                i += 2
                continue
            if c == q:
                q = None
        elif c in '"\'':
            q = c
        elif line.startswith('//', i):
            return i, False
        elif line.startswith('/*', i):
            e = line.find('*/', i + 2)
            if e < 0:
                return i, True
            i = e + 2
            continue
        i += 1
    return n, False


def string_spans(line, upto):
    spans = []
    i, q, s = 0, None, 0
    while i < upto:
        c = line[i]
        if q:
            if c == '\\':
                i += 2
                continue
            if c == q:
                spans.append((s, i))
                q = None
        elif c == '"':
            q, s = c, i
        i += 1
    return spans


def scan_literals(src=None):
    src = src or SRC
    out = []
    for fn in src_files(src):
        with open(os.path.join(src, fn), encoding='utf-8', errors='replace') as f:
            lines = f.read().split('\n')
        in_block = False
        for no, line in enumerate(lines, 1):
            cs, in_block2 = comment_start(line, in_block)
            strs = string_spans(line, cs)
            for m in HEXLIT.finditer(line):
                v = int(m.group(1), 16)
                if not (LO_RVA <= v < HI_VA):
                    continue
                where = 'code'
                if m.start() >= cs or in_block:
                    where = 'comment'
                elif any(a < m.start() < b for a, b in strs):
                    where = 'string'
                out.append({'file': 'src/' + fn, 'line': no, 'col': m.start() + 1, 'literal': m.group(0), 'value': v, 'where': where,
                            'text': line.strip()})
            in_block = in_block2
    return out


# Which literals are offsets from the image base (bf3.exe's base taken off), by file: everything else in the image's range is a VA.
RVA_LITERALS = {
    'src/poseread.h': {0x1D4BD40, 0x1C7FBD8, 0x1C7E564, 0x192E47, 0x187450, 0x187440, 0x191D30, 0x191DAA, 0x191E6F, 0x1FF1F0, 0xC517F1, 0xDF886E,
                       0xCD9FD5, 0xDF705F, 0xDF713A, 0xDF7163, 0xDF7175},
    'src/qtefight.h': {0x1C7ACA0, 0x1C7A840, 0x1C7A640, 0x1C793A8, 0x1C77658, 0x1C77CF8, 0x1C773D4, 0x1C77DBC, 0x1F4F4EC, 0x1621D0, 0x168E4A,
                       0x171670, 0x171756, 0x161170, 0x1672CA, 0x1551E5, 0x151870, 0x153AE5, 0xBCCBB9, 0x1527C5},
    'src/qtelist.h': {0x1D40E18, 0x1D403A0, 0x1DBDD5C, 0xBD9F46, 0x1F84F7C, 0x1F80B58},
    'src/globalpad.h': {0x1EE39C4, 0x1EED35C, 0x9EB60, 0x1FF7F90, 0x1FF68F8, 0x2031450, 0x20316D8, 0x1DB9B78, 0x1FC2400, 0x1DBAB20, 0x1FBDECC,
                        0xBCE450, 0xBCE4C9, 0xBCE6F0, 0xBD93F1},
    'src/seatread.h': {0x1F80B58, 0x412E00, 0x412D90, 0x412D80},
    'src/god.cpp': {0x1F80B58, 0x1EB8EE4, 0x1CE1268, 0x1DB0CC8},
    'src/bodies.cpp': {0x1EB8EE4, 0x1CE1268, 0x1CC8A58, 0x1CB46C0},
    'src/ammo.cpp': {0x1DAD810, 0x1DACB04, 0x1DACAF4},
    'src/camera.cpp': {0x1F8B4F8},
    'src/config.cpp': {0x1F8AADC},
    'src/dllmain.cpp': {0x134E5F0, 0x134E6A0, 0xADF011, 0xADF023, 0xADF037, 0xADEFC4, 0x14843BE},
}

# Literals in the image's range (or that look like offsets into it) that are not addresses: (file or None for any, value or None for any in the
# file's lines named, line or None, the reason). First match wins.
NOT_ADDRESSES = [
    (None, 0x10000, None, 'a lower bound (the lowest pointer the mod reads, a scan\'s start, a Unicode plane), not a place in the game'),
    (None, 0x400000, None, 'bf3.exe\'s image base itself (the same in both builds: neither is relocated)'),
    (None, 0x00400000, None, 'bf3.exe\'s image base itself (the same in both builds: neither is relocated)'),
    (None, 0x40000, None, 'an entity\'s flag bit (+8, the indexed transform), not an address'),
    (None, 0x20000, None, 'MEM_PRIVATE (a VirtualQuery type), not an address'),
    (None, 0xFFFFFF, None, 'a 24-bit mask, not an address'),
    ('src/aimrules.h', None, None, 'a distance or size in heap memory (the look-angle search\'s reach and its logs), not a place in the image'),
    ('src/aim.cpp', 0x276BC0, None, 'a distance in heap memory (a log\'s), not a place in the image'),
    ('src/aimmemory.h', None, None, 'a stack size bound, not an address'),
    ('src/qtewatch.cpp', 0x208A000, None, 'SizeOfImage (the fallback image end when the headers can\'t be read): 0x208A000 in the new build too'),
    ('src/qtewatch.cpp', 0x1AF0000, None, 'the code section\'s end RVA (the fallback when the headers can\'t be read): the old .text ends at RVA 0x1AEFC50 (ctr starts 0x1AF0000); the new .text ends at 0x1AED260 and ctr starts at 0x1AEE000 (new value 0x1AEE000; only used if the PE headers can\'t be read)'),
    ('src/scopeview.cpp', 0x48880, None, 'the world renderer\'s object size (a struct size, step 4)'),
    ('src/scopeview.cpp', 0x1FDC0, None, 'the world renderer\'s view stride (a struct offset, step 4)'),
    ('src/scopeview.cpp', 0x1F2F0, None, 'a world renderer view\'s offset (a struct offset, step 4)'),
    ('src/scopeview.cpp', 0x1F2B0, None, 'a world renderer view\'s offset (a struct offset, step 4)'),
    ('src/scopeview.cpp', 0x1F2A0, None, 'a world renderer view\'s offset (a struct offset, step 4)'),
    ('src/scopeview.cpp', 0x1FC09, None, 'a world renderer view\'s offset (a struct offset, step 4)'),
    ('src/scopeview.cpp', 0x1E550, None, 'the size of the emitter system the scope view allocates (a struct size, step 4)'),
    ('src/pickparts.cpp', 0x01340048, None, 'a field record\'s flags and offset word (SoldierWeaponData.Sockets at +0x134, flags 0x48): a value read again below'),
    ('src/pickparts.cpp', 0x00600048, None, 'a field record\'s flags and offset word (SoldierWeaponData.WeaponStates at +0x60): a value'),
    ('src/pickparts.cpp', 0x00440048, None, 'a field record\'s flags and offset word (WeaponStateData.Mesh3pTransforms at +0x44): a value'),
    ('src/pickparts.cpp', 0x00480048, None, 'a field record\'s flags and offset word (WeaponStateData.Mesh3pRigidMeshSocketObjectTransforms at +0x48): a value'),
    ('src/pickparts.cpp', 0x009C0048, None, 'a field record\'s flags and offset word (SocketData.AvailableObjects at +0x9C): a value'),
    ('src/pickparts.cpp', 0x00900000, None, 'a field record\'s flags and offset word (SocketData.UnlockAsset at +0x90): a value'),
    ('src/pickparts.cpp', 0x00980000, None, 'a field record\'s flags and offset word (SocketData.BoneName at +0x98): a value'),
    ('src/pickparts.cpp', 0x00A80000, None, 'a field record\'s flags and offset word (SocketData.UsesDefaultObject at +0xA8): a value'),
    ('src/pickparts.cpp', 0x00A90000, None, 'a field record\'s flags and offset word (SocketData.Excluded at +0xA9): a value'),
    ('src/pickparts.cpp', 0x00140000, None, 'a field record\'s flags and offset word: a value'),
    ('src/pickparts.cpp', 0x00200000, None, 'a field record\'s flags and offset word: a value'),
    # (The game numbers its classes anew in each build: these two are the kWords rows' expected words, read at ClientEventSyncEntity's and
    # ClientAnimationSignalEntity's TypeInfo +0x14 in the new image by hand, as the word entries of the same rows have them. 2026-12-11: the
    # verifiers of the map found them given as unchanged.)
    ('src/vanknockrun.cpp', 0x01E001E0, None, 'a ClassInfo\'s class id and last sub-class id (0x1E0, 0x1E0), the kWords row\'s expected word: '
     'ClientEventSyncEntity\'s TypeInfo (0x023E97C8 -> 0x023F7650) holds 0x01FF01FF at +0x14 in the new image (new value 0x01FF01FF, read by hand)'),
    ('src/vanknockrun.cpp', 0x01CD01CD, None, 'a ClassInfo\'s class id and last sub-class id (0x1CD, 0x1CD), the kWords row\'s expected word: '
     'ClientAnimationSignalEntity\'s TypeInfo (0x023EB0F0 -> 0x023F8F78) holds 0x01EC01EC at +0x14 in the new image (new value 0x01EC01EC, read by hand)'),
]

# How each file's comments and code name things, for the use column: a constant's name, a table row's text, the comment around a literal.


def _use_of(lit, lines):
    t = lit['text']
    i = t.find(lit['literal'])
    if lit['where'] == 'code':
        m = re.search(r'(\b[A-Za-z_]\w*)\s*(?:\[\d*\])?\s*=\s*\{?[^=;]*$', t[:i])
        name = m.group(1) if m else None
        q = re.search(r'"([^"]{3,})"', t)
        c = t.find('//')
        com = t[c + 2:].strip() if c >= 0 else ''
        if q and t.lstrip().startswith('{'):
            return q.group(1)
        if name:
            return name + (': ' + com if com else '')
        return (com or t)[:200]
    # comment or string: the words around it
    a = max(0, i - 90)
    return ('...' if a else '') + t[a:i + len(lit['literal']) + 60].replace('//', '').strip()


def classify_literal(lit):
    """base ('va', 'rva' or None), the old VA, and the reason when it isn't an address."""
    f, v = lit['file'], lit['value']
    for (ff, vv, ll, why) in NOT_ADDRESSES:
        if (ff is None or ff == f) and (vv is None or vv == v) and (ll is None or ll == lit['line']):
            return None, None, why
    if v in RVA_LITERALS.get(f, ()):
        # (a comment in these files names VAs as 0x0...: only the bare offsets count; "bf3.exe+0x..." in a comment is an offset too)
        if lit['where'] == 'code' or 'bf3.exe+' in lit['text'][max(0, lit['col'] - 12):lit['col']] or v < LO_VA:
            return 'rva', BASE + v, None
    if LO_VA <= v < HI_VA:
        return 'va', v, None
    if v < LO_VA and ('bf3.exe+' in lit['text'] or 'bf3.exe +' in lit['text']):
        return 'rva', BASE + v, None
    return None, None, 'below the image (a size, distance or offset, not an address)'


# ---------------------------------------------------------------------------------------------------------------------------------------------
# The mod's checks of the game's code and data: byte patterns, FNV-1a 64 hashes of functions, words (vtable slots, class ids, field records).


def _read(fn):
    with open(os.path.join(ROOT, fn), encoding='utf-8', errors='replace') as f:
        return f.read()


def _line_of(text, pos):
    return text.count('\n', 0, pos) + 1


def _symbols(text):
    """A file's constants: kName = 0x... (or decimal), and byte arrays' lengths for sizeof()."""
    sym = {}
    for m in re.finditer(r'\b(k\w+)\s*(?:\[\])?\s*=\s*(0[xX][0-9A-Fa-f]+|\d+)\b', text):
        sym.setdefault(m.group(1), int(m.group(2), 0))
    for m in re.finditer(r'\b(k\w+)\s*\[\d*\]\s*=\s*\{\s*(0[xX][0-9A-Fa-f]+)\s*,\s*(0[xX][0-9A-Fa-f]+)', text):
        sym[m.group(1) + '[0]'] = int(m.group(2), 16)
        sym[m.group(1) + '[1]'] = int(m.group(3), 16)
    for name, (b, msk, line) in _arrays(text).items():
        sym['sizeof(' + name + ')'] = len(b)
    return sym


def _eval(expr, sym):
    e = expr.strip()
    # (The source as gamebuild.h has it: a gamebuild::Va's key is its .old, and casts of it to a number change nothing here.)
    e = re.sub(r'\bstatic_cast<\s*\w+\s*>\s*\(', '(', e)
    e = re.sub(r'\.old\b', '', e)
    for k in sorted(sym, key=len, reverse=True):
        if k in e:
            e = e.replace(k, str(sym[k]))
    e = re.sub(r'\b(0[xX][0-9A-Fa-f]+)[uU]?\b', lambda m: str(int(m.group(1), 16)), e)
    if not re.match(r'^[\d\s\+\-\*\(\)]+$', e):
        raise ValueError('cannot evaluate %r (%r)' % (expr, e))
    return int(eval(e, {'__builtins__': {}}, {}))


def _arrays(text):
    """Byte arrays: name -> (bytes, mask (all set), line)."""
    out = {}
    for m in re.finditer(r'\b(?:uint8_t|unsigned char)\s+(k\w+)\s*\[\]\s*=\s*\{([^}]*)\}', text):
        vals = [int(x, 16) for x in re.findall(r'0[xX]([0-9A-Fa-f]{1,2})\b', m.group(2))]
        out[m.group(1)] = (bytes(vals), b'\xFF' * len(vals), _line_of(text, m.start()))
    m = re.search(r'\bkBorrowedStart\s*\[2\]\s*\[12\]\s*=\s*\{\s*\{([^}]*)\}\s*,\s*\{([^}]*)\}', text)
    if m:
        for k in (1, 2):
            vals = [int(x, 16) for x in re.findall(r'0[xX]([0-9A-Fa-f]{1,2})\b', m.group(k))]
            out['kBorrowedStart[%d]' % (k - 1)] = (bytes(vals), b'\xFF' * len(vals), _line_of(text, m.start()))
    return out


def _pattern(s):
    """'8B 54 ?? 04' -> bytes, mask."""
    b, mk = bytearray(), bytearray()
    for tok in s.split():
        if tok == '??':
            b.append(0)
            mk.append(0)
        else:
            b.append(int(tok, 16))
            mk.append(0xFF)
    return bytes(b), bytes(mk)


def _strings(text):
    """Pattern strings: name -> (bytes, mask, line), for constexpr const char* kName = "8B .." "..";"""
    out = {}
    for m in re.finditer(r'\bconst char\s*\*\s*(k\w+Bytes)\s*=\s*((?:\s*"[^"]*")+)\s*;', text):
        s = ''.join(re.findall(r'"([^"]*)"', m.group(2)))
        b, mk = _pattern(s)
        out[m.group(1)] = (b, mk, _line_of(text, m.start()))
    return out


def byte_checks():
    """Every byte pattern the mod compares the game's code or data with: (file, line, name, old VA, bytes, mask, what, base)."""
    out = []

    def add(fn, line, name, va, b, mk, what, base='va'):
        out.append({'file': fn, 'line': line, 'name': name, 'old': va, 'bytes': b, 'mask': mk, 'what': what, 'base': base})

    # Tables of {address, kArray, sizeof(kArray), "what"}.
    for fn in ('src/pickparts.cpp', 'src/pickups.cpp', 'src/vanknockrun.cpp', 'src/ground.cpp'):
        t = _read(fn)
        arr = _arrays(t)
        sym = _symbols(t)
        for m in re.finditer(r'\{\s*([^,{}]+?)\s*,\s*(k\w+)\s*,\s*sizeof\(\2\)\s*,\s*"([^"]*)"\s*\}', t):
            b, mk, _ = arr[m.group(2)]
            add(fn, _line_of(t, m.start()), m.group(2), _eval(m.group(1), sym), b, mk, m.group(3))
    # Named arrays at named addresses.
    named = [
        ('src/dllmain.cpp', 'kPartsWalk', 'kPartsWalks[0]', 'rva', 'the mesh parts\' walk (the torn-list guard), first copy'),
        ('src/dllmain.cpp', 'kPartsWalk', 'kPartsWalks[1]', 'rva', 'the mesh parts\' walk (the torn-list guard), its twin'),
        ('src/dllmain.cpp', 'kNodeCalls', 'kNodeCallsAt', 'rva', 'the two node calls (the freed-node guard)'),
        ('src/dllmain.cpp', 'kNoNodePath', 'kNoNodeAt', 'rva', 'the function\'s own no-node path (the freed-node guard)'),
        ('src/dllmain.cpp', 'kEmitterTransform', 'kEmitterTransformAt', 'rva', 'the emitter transform read (the missing-page guard)'),
        ('src/footsteps.cpp', 'kTagStart', 'kTagAt', 'va', 'the animation-event entity\'s tag entered'),
        ('src/footsteps.cpp', 'kEventStart', 'kEventAt', 'va', 'a sound entity\'s event handler'),
        ('src/footsteps.cpp', 'kPushStart', 'kPushOnAt', 'va', 'the animation manager\'s switch-on push'),
        ('src/footsteps.cpp', 'kPushStart', 'kPushOffAt', 'va', 'the animation manager\'s switch-off push'),
        ('src/pad.cpp', 'kPadCallbackStart', 'kPadCallback', 'va', 'DirectInput\'s controller callback'),
        ('src/pad.cpp', 'kIsXInputStart', 'kIsXInput', 'va', 'the XInput device check'),
        ('src/markermath.h', 'kIconUpdateStart', 'kIconUpdate', 'va', 'the 3D icons\' update'),
        ('src/markermath.h', 'kHeadingStart', 'kHeading', 'va', 'the heading helper'),
        ('src/views.cpp', 'kBuildViewsStart', 'kBuildViews', 'va', 'the view builder'),
        ('src/scopeview.cpp', 'kDispatchStart', 'kDispatchAt', 'va', 'the world renderer\'s dispatch'),
        ('src/scopeview.cpp', 'kFrameStart', 'kFrameAt', 'va', 'the world renderer\'s frame passes'),
        ('src/scopeview.cpp', 'kRenderStart', 'kRenderAt', 'va', 'the world renderer\'s render'),
        ('src/scopeview.cpp', 'kPostStart', 'kPostAt', 'va', 'the post pass'),
        ('src/scopeview.cpp', 'kLightsStart', 'kLightsAt', 'va', 'the lights pass'),
        ('src/scopeview.cpp', 'kViewSetupStart', 'kViewSetupAt', 'va', 'the view setup'),
        ('src/scopeview.cpp', 'kDestroyStart', 'kDestroyAt', 'va', 'the world renderer\'s destructor'),
        ('src/scopeview.cpp', 'kFactoryStart', 'kFactory', 'va', 'the world renderer\'s factory'),
        ('src/scopeview.cpp', 'kBorrowedStart[0]', 'kBorrowedAt[0]', 'va', 'the terrain renderer\'s dispatch'),
        ('src/scopeview.cpp', 'kBorrowedStart[1]', 'kBorrowedAt[1]', 'va', 'the particles renderer\'s dispatch'),
        ('src/ground.cpp', 'kInterfaceStart', 'kCasterFirst', 'va', 'the caster\'s own copy of the cast'),
    ]
    for (fn, arrname, at, base, what) in named:
        t = _read(fn)
        arr = _arrays(t)
        sym = _symbols(t)
        b, mk, line = arr[arrname]
        v = _eval(at, sym)
        add(fn, line, arrname + ' @ ' + at, BASE + v if base == 'rva' else v, b, mk, what, base)
    # framemem.cpp: {address, n, {bytes}, "what"}
    t = _read('src/framemem.cpp')
    for m in re.finditer(r'\{\s*(0x[0-9A-Fa-f]+)\s*,\s*(\d+)\s*,\s*\{([^}]*)\}\s*,\s*"([^"]*)"\s*\}', t):
        vals = [int(x, 16) for x in re.findall(r'0x([0-9A-Fa-f]{2})\b', m.group(3))]
        add('src/framemem.cpp', _line_of(t, m.start()), 'kCode row', int(m.group(1), 16), bytes(vals), b'\xFF' * len(vals), m.group(4))
    # fpbatchrules.h: {address, "hex" "hex", "what"}
    t = _read('src/fpbatchrules.h')
    for m in re.finditer(r'\{\s*(0x[0-9A-Fa-f]+)\s*,\s*((?:\s*"[0-9A-F ?]*")+)\s*,\s*"((?:[^"\\]|\\.)*)"\s*\}', t):
        b, mk = _pattern(''.join(re.findall(r'"([^"]*)"', m.group(2))))
        add('src/fpbatchrules.h', _line_of(t, m.start()), 'kCode row', int(m.group(1), 16), b, mk, m.group(3).replace('\\"', '"'))
    # globalpad.h kSite: {rva, "pattern", ...}
    t = _read('src/globalpad.h')
    for m in re.finditer(r'\{\s*(0x[0-9A-Fa-f]+)\s*,\s*"([0-9A-F ?]+)"', t):
        b, mk = _pattern(m.group(2))
        add('src/globalpad.h', _line_of(t, m.start()), 'kSite row', BASE + int(m.group(1), 16), b, mk, 'a place that reads UseGlobalGamePadInput', 'rva')
    # seatread.h code rows: ..., true, rva, "pattern"}
    t = _read('src/seatread.h')
    for m in re.finditer(r'true,\s*(0x[0-9A-Fa-f]+)\s*,\s*"([0-9A-F ?]+)"', t):
        b, mk = _pattern(m.group(2))
        add('src/seatread.h', _line_of(t, m.start()), 'kLayout code row', BASE + int(m.group(1), 16), b, mk, 'ClientPlayer\'s getter', 'rva')
    # poseread.h and qtefight.h: kX (an offset) and kXBytes.
    for fn in ('src/poseread.h', 'src/qtefight.h'):
        t = _read(fn)
        sym = _symbols(t)
        for name, (b, mk, line) in _strings(t).items():
            base_name = name[:-5]
            if base_name == 'kRegistry':
                base_name = 'kRegistryCode'
            if base_name not in sym:
                raise ValueError('%s: no offset for %s' % (fn, name))
            add(fn, line, name + ' @ ' + base_name, BASE + sym[base_name], b, mk, base_name, 'rva')
    # qtelist.h: the manager's signature where it was found.
    t = _read('src/qtelist.h')
    b, mk = _pattern('8B 0D ?? ?? ?? ?? 85 C9 75 41 57 6A 10 6A 4C B9')
    add('src/qtelist.h', _line_of(t, t.find('kTail[]')), 'SignatureAt @ kSignatureAt', BASE + _symbols(t)['kSignatureAt'], b, mk,
        'the code that reads the input trigger manager\'s global (also searched for in the whole code)', 'rva')
    return out


def hash_rows():
    """Every {address, size, FNV-1a 64, "what"} row: the function's bytes as the mod expects them."""
    out = []
    for fn in ('src/pickparts.cpp', 'src/pickups.cpp', 'src/vanknockrun.cpp', 'src/ground.cpp'):
        t = _read(fn)
        sym = _symbols(t)
        for m in re.finditer(r'\{\s*([^,{}]+?)\s*,\s*(\d+)\s*,\s*0[xX]([0-9A-Fa-f]{16})ull\s*,\s*"([^"]*)"\s*\}', t):
            out.append({'file': fn, 'line': _line_of(t, m.start()), 'old': _eval(m.group(1), sym), 'size': int(m.group(2)),
                        'fnv': int(m.group(3), 16), 'what': m.group(4)})
    return out


def word_rows():
    """Every {address, value, [size,] "what"} row of the Word tables: a word the mod expects at a place (vtable slots, class ids, field records,
    constants)."""
    out = []
    for fn in ('src/pickparts.cpp', 'src/pickups.cpp', 'src/vanknockrun.cpp'):
        t = _read(fn)
        sym = _symbols(t)
        for tm in re.finditer(r'constexpr Word (k\w+)\[\] = \{(.*?)\n\};', t, re.S):
            body_at = tm.start(2)
            for m in re.finditer(r'\{\s*([^,{}"]+?)\s*,\s*([^,{}"]+?)\s*,\s*(?:(\d)\s*,\s*)?"([^"]*)"\s*\}', tm.group(2)):
                out.append({'file': fn, 'line': _line_of(t, body_at + m.start()), 'table': tm.group(1), 'at_expr': m.group(1).strip(),
                            'at': _eval(m.group(1), sym), 'value': _eval(m.group(2), sym), 'size': int(m.group(3) or 4), 'what': m.group(4)})
    return out


# ---------------------------------------------------------------------------------------------------------------------------------------------
# The shipped settings: bf3vr.ini's pointer bases are offsets in bf3.exe too ([camera] base, [aim] game_camera_base, yaw_base, shoot_base...).


def ini_pointers():
    out = []
    for fn in ('release/settings/bf3vr.ini',):
        t = _read(fn)
        section = None
        for no, line in enumerate(t.split('\n'), 1):
            s = line.strip()
            m = re.match(r'^\[(\w+)\]', s)
            if m:
                section = m.group(1)
                continue
            m = re.match(r'^(\w*base\d*)\s*=\s*([0-9A-Fa-f]+)\s*$', s)
            if m:
                key = m.group(1)
                okey = key.replace('base', 'offsets')
                mo = re.search(r'^\s*' + okey + r'\s*=\s*([0-9A-Fa-f, ]*)$', t, re.M)
                offs = [int(x, 16) for x in mo.group(1).split(',') if x.strip()] if mo else []
                out.append({'file': fn, 'line': no, 'section': section, 'key': key, 'rva': int(m.group(2), 16), 'offsets': offs})
    # config.cpp's own defaults (the ini it writes when there is none, and the fallback in code)
    t = _read('src/config.cpp')
    for m in re.finditer(r'"(\w*base\d*)=([0-9A-Fa-f]+)\\n"', t):
        key = m.group(1)
        mo = re.search(r'"' + key.replace('base', 'offsets') + r'=([0-9A-Fa-f,]*)\\n"', t)
        offs = [int(x, 16) for x in mo.group(1).split(',') if x.strip()] if mo else []
        out.append({'file': 'src/config.cpp', 'line': _line_of(t, m.start()), 'section': 'default text', 'key': key, 'rva': int(m.group(2), 16),
                    'offsets': offs})
    return out


# ---------------------------------------------------------------------------------------------------------------------------------------------
# The run.


def hexs(v, w=8):
    return None if v is None else '0x%0*X' % (w, v)


def pattern_text(b, mk):
    return ' '.join(('%02X' % x) if m else '??' for x, m in zip(b, mk))


def address_fields(img, at, n):
    """The bytes of [at, at+n) that belong to an absolute operand inside the image or a rel32, by the instructions that cover them (decoded from
    the instruction at or before at): {offset from at: (instruction start, field)}."""
    out = {}
    start = at
    if boundaries_before(img, at, 128) is None:
        for dlt in range(1, 15):
            s = at - dlt
            if boundaries_before(img, s, 128) is None:
                continue
            ins = decode(img.data, s - BASE, s)
            if not ins.bad and ins.len > dlt:
                start = s
                break
    for ins in decode_run(img, start, at + n, most=400):
        raw = img.data[ins.at - BASE:ins.at - BASE + ins.len]
        for f in ins.fields:
            off, size, kind = f
            is_addr = (kind == 'rel' and size == 4) or kind in ('moffs', 'far') or \
                      (size == 4 and kind in ('adisp', 'disp', 'imm') and img.inside(struct.unpack_from('<I', raw, off)[0]))
            if is_addr:
                for k in range(off, off + size):
                    p = ins.at + k - at
                    if 0 <= p < n:
                        out[p] = (ins.at, f)
    return out


def check_moved_operands(M, old_at, new_at, n):
    """For the instructions over [old_at, old_at+n) and the same place in the new build: each absolute operand's and rel32 target's new value
    against the mapping of its old value. Returns (agree, disagree, unknown) lists of text."""
    old, new = M.old, M.new
    agree, disagree, unknown = [], [], []
    seen = set()
    for p, (s, f) in sorted(address_fields(old, old_at, n).items()):
        if (s, f) in seen:
            continue
        seen.add((s, f))
        ns = new_at + (s - old_at)
        ins = decode(old.data, s - BASE, s)
        nins = decode(new.data, ns - BASE, ns)
        if nins.bad or nins.len != ins.len or nins.op != ins.op:
            unknown.append('%08X: the new instruction differs' % s)
            continue
        if f[2] == 'rel':
            ov, nvv = ins.target, nins.target
        else:
            ov, nvv = value_of(old.data, s - BASE, f), value_of(new.data, ns - BASE, f)
        r = M.map(ov)
        if r['new'] is None:
            unknown.append('%08X -> %08X (not mapped on its own)' % (ov, nvv))
        elif r['new'] == nvv:
            agree.append('%08X -> %08X' % (ov, nvv))
        else:
            disagree.append('%08X -> %08X, its own mapping %08X (%s)' % (ov, nvv, r['new'], r['confidence']))
    return agree, disagree, unknown


def run_bytes(M, c):
    old, new = M.old, M.new
    r = M.map(c['old'])
    n = len(c['bytes'])
    e = {'kind': 'bytes', 'file': c['file'], 'line': c['line'], 'use': '%s: %s' % (c['name'], c['what']), 'base': c['base'],
         'old': c['old'], 'new': r['new'], 'old_bytes': pattern_text(c['bytes'], c['mask']), 'methods': r['methods'], 'confidence': r['confidence'],
         'map_evidence': r['evidence']}
    if r['new'] is None:
        e.update(status='unmapped', evidence='the place not mapped: ' + r['evidence'][:300], new_bytes=None, same_bytes=None)
        return e
    nb = new.bytes(r['new'], n)
    e['new_bytes'] = pattern_text(nb, c['mask'])
    diffs = [i for i in range(n) if c['mask'][i] and nb[i] != c['bytes'][i]]
    if not diffs:
        e.update(status='mapped', same_bytes=True, evidence='the same %d bytes at the new place' % n)
        return e
    fields = address_fields(old, c['old'], n)
    other = [i for i in diffs if i not in fields]
    agree, disagree, unknown = check_moved_operands(M, c['old'], r['new'], n)
    if other:
        e.update(status='unmapped', same_bytes=False,
                 evidence='bytes differ outside address operands at +%s (old %s / new %s)' % (','.join(str(i) for i in other[:8]),
                                                                                            ' '.join('%02X' % c['bytes'][i] for i in other[:8]),
                                                                                            ' '.join('%02X' % nb[i] for i in other[:8])))
        e['confidence'] = 'LOW' if r['new'] is not None else 'unmapped'
        return e
    ev = 'differs only in moved addresses (%d agree with their own mapping%s%s)' % (
        len(agree), ('; DISAGREE: ' + '; '.join(disagree)) if disagree else '', ('; not mapped alone: ' + '; '.join(unknown)) if unknown else '')
    e.update(status='mapped', same_bytes=False, evidence=ev, moved=agree + disagree + unknown)
    if disagree:
        e['confidence'] = 'LOW'
    return e


def run_hash(M, h):
    old, new = M.old, M.new
    r = M.map(h['old'])
    e = {'kind': 'fnv-hash', 'file': h['file'], 'line': h['line'], 'use': h['what'], 'base': 'va', 'old': h['old'], 'new': r['new'],
         'size': h['size'], 'old_fnv': '0x%016X' % h['fnv'], 'methods': r['methods'], 'confidence': r['confidence'], 'map_evidence': r['evidence']}
    if r['new'] is None:
        e.update(status='unmapped', new_fnv=None, evidence='the function not mapped: ' + r['evidence'][:300])
        return e
    nh = fnv1a64(new.bytes(r['new'], h['size']))
    e['new_fnv'] = '0x%016X' % nh
    ob, nb = old.bytes(h['old'], h['size']), new.bytes(r['new'], h['size'])
    if ob == nb:
        e.update(status='mapped', evidence='the same %d bytes: the same hash' % h['size'])
        return e
    run = decode_run(old, h['old'], h['old'] + h['size'], most=5000)
    whole = run and run[-1].at + run[-1].len == h['old'] + h['size']
    if whole:
        ok, why = same_code(old, new, h['old'], r['new'], h['size'])
    else:
        # the hashed bytes end inside an instruction (or the run is data): compare byte by byte, address fields masked
        fl = address_fields(old, h['old'], h['size'])
        bad = [i for i in range(h['size']) if i not in fl and ob[i] != nb[i]]
        ok, why = (not bad), ('differs at +%s' % ','.join(str(i) for i in bad[:6]) if bad else 'same but for addresses')
    agree, disagree, unknown = check_moved_operands(M, h['old'], r['new'], h['size'])
    if ok:
        e.update(status='mapped', evidence='the same code but for moved addresses (%d agree with their own mapping%s%s): a new hash' % (
            len(agree), ('; DISAGREE: ' + '; '.join(disagree)) if disagree else '', ('; %d not mapped alone' % len(unknown)) if unknown else ''))
        if disagree:
            e['confidence'] = 'LOW'
    else:
        e.update(status='unmapped', evidence='the code differs: ' + why)
        e['confidence'] = 'LOW'
    return e


def word_is_address(M, w):
    """Whether a Word row's value is an address (a vtable slot's function, a pointer) rather than a value (a field record's flags and offset, a
    class id, a float or a byte)."""
    old = M.old
    at, v = w['at'], w['value']
    if w['size'] != 4 or not old.inside(v):
        return False
    if old.section(at) == 'fieldinf':
        return False
    if any((at - k) in M.rold.names for k in (0x14, 0x16)):
        return False
    return old.is_code(v) or old.section(v) in ('.rdata', '.data', 'typeinfo', 'fieldinf')


def run_word(M, w):
    old, new = M.old, M.new
    r = M.map(w['at'])
    e = {'kind': 'word', 'file': w['file'], 'line': w['line'], 'use': '%s: %s' % (w['table'], w['what']), 'base': 'va', 'old': w['at'],
         'new': r['new'], 'size': w['size'], 'old_value': hexs(w['value'], 2 * w['size']), 'methods': r['methods'], 'confidence': r['confidence'],
         'map_evidence': r['evidence'], 'at_expr': w['at_expr']}
    addr = word_is_address(M, w)
    e['value_kind'] = 'address' if addr else 'value'
    expect, vmap = w['value'], None
    if addr:
        vmap = M.map(w['value'])
        expect = vmap['new']
        e['value_mapped'] = hexs(expect)
        e['value_confidence'] = vmap['confidence']
    if r['new'] is None:
        e.update(status='unmapped', new_value=None, evidence='the place not mapped: ' + r['evidence'][:300])
        return e
    nv = int.from_bytes(new.bytes(r['new'], w['size']), 'little')
    e['new_value'] = hexs(nv, 2 * w['size'])
    if addr:
        if expect is not None and nv == expect:
            e.update(status='mapped', evidence='the new word is the mapped value (%s, %s): both ends agree' % (hexs(expect), vmap['confidence']))
            if vmap['confidence'] in ('HIGH', 'MEDIUM') and r['confidence'] != 'HIGH':
                e['confidence'] = vmap['confidence'] if r['confidence'] in ('MEDIUM', 'LOW', 'unmapped') else e['confidence']
                e['methods'] = (e['methods'] + '+word').strip('+')
        elif expect is None:
            e.update(status='mapped', evidence='the value %s not mapped on its own; the new word there is %s' % (hexs(w['value']), hexs(nv)))
            e['confidence'] = 'LOW'
        else:
            e.update(status='unmapped', evidence='the new word %s is not the mapped value %s' % (hexs(nv), hexs(expect)))
            e['confidence'] = 'LOW'
        return e
    if nv == w['value']:
        e.update(status='mapped', evidence='the same value in the new build')
        return e
    what = 'value'
    if any((w['at'] - k) in M.rold.names for k in (0x14, 0x16)):
        what = 'class id (the game numbers its classes anew in each build)'
    elif old.section(w['at']) == 'fieldinf':
        what = 'field record word (flags | offset << 16)'
    e.update(status='changed-offset', evidence='the %s changed: %s -> %s' % (what, hexs(w['value'], 2 * w['size']), hexs(nv, 2 * w['size'])))
    return e


# ---------------------------------------------------------------------------------------------------------------------------------------------
# Struct offsets (step 4): the places inside the game's objects that the mod reads and writes. Each is checked where the game's own code uses
# it (the same instruction in each mapped function: its displacement, or its immediate for a size), and where a reflected type names it, in
# the type records (all 4003 reflected types have the same size and field offsets in both builds).

CONST_DEF = re.compile(r'\b(k[A-Z]\w*)\s*(\[[^\]=]*\])?\s*=\s*\{?\s*(0[xX][0-9A-Fa-f]{1,5})\b')
DECL = re.compile(r'^\s*(?:static\s+|alignas\(\d+\)\s+|const\s+|constexpr\s+|inline\s+)*(?:unsigned\s+)?(?!return\b|else\b|case\b|delete\b|throw\b)'
                  r'[A-Za-z_][\w:<>]*\s+\**[A-Za-z_]\w*\s*\[0[xX]')
INLINE = re.compile(r'(?:([\w\)\]])\s*([+\-])\s*|(\w)\[)(0[xX][0-9A-Fa-f]{1,5})\b(\s*/\s*4\b)?')

# Named constants that aren't places in the game's objects, by name: (pattern, kind, why).
CONST_KINDS = [
    (r'^kScan', 'value', 'a keyboard scan code (DirectInput DIK_*): the keyboard\'s, not the game\'s'),
    (r'^kVk$', 'value', 'Windows virtual-key codes'),
    (r'^kMachine', 'value', 'a PE machine type (the OpenXR runtime DLL check)'),
    (r'^(kPage\w*|kMem\w*|kRead|kNever)$', 'value', 'a Windows memory protection or allocation flag'),
    (r'^kLogQte', 'value', 'the mod\'s own name for a key (0x100 | its scan code)'),
    (r'^kPadLauncher$', 'value', 'an XInput button bit (the D-pad\'s left)'),
    (r'^(kLeftBit|kRightBit|kOurBits)$', 'value', 'the eyes\' private D3D11 stencil bits (the mod\'s)'),
    (r'^(kNoHandle|kNoLight)$', 'value', 'the game\'s "no handle" value 0xFFFF, not a place'),
    (r'^(kWindow|kReachPieceWords|kBefore|kAfter|kMaxOffset|kRouteWeaponBytes|kRouteInnerBytes|kHolderBack|kDataBack)$', 'mod-own',
     'the mod\'s own scan window or step (how far it looks), not a place in the game\'s objects'),
    (r'^(kPartsWalkOut|kEmitterNone)$', 'code-offset', 'an offset inside a byte-checked piece of the game\'s code (the guard resumes there)'),
    (r'^(kReachRings|kLow|kHigh)$', 'mod-own', 'the mod\'s own search rings and pointer bounds (how far it looks, the lowest and highest '
     'address it takes as a pointer), not a place in the game\'s objects'),
]
GAME_ENUM = {'kThrottle': ['EIAThrottle'], 'kFire': ['EIAFire'], 'kMeleeAttack': ['EIAMeleeAttack'], 'kClutch': ['EIAClutch'],
             'kTriggerActions': ['EIAQuicktimeBlock', 'EIAQuicktimeFastMelee', 'EIAQuicktimeInteractDrag', 'EIAQuicktimeFire',
                                 'EIAQuicktimeJumpClimb', 'EIAQuicktimeCrouchDuck']}
RAY_FLAGS = ('kPathFlags', 'kEyeFlags', 'kDefaultFlags', 'kCoarseFlags', 'kFlags')
SIZE_NAME = re.compile(r'(Size|Bytes|Align|Count|Stride|SlotStep)$')

# Inline offsets that aren't places in the game's objects: (file, line pattern, why). Table rows {kXVt + 0x.., ...} are the Word rows.
INLINE_NOT = [
    (None, r'kImageBase\s*\+\s*0x3C|data\s*\+\s*0x3C', 'value', 'the PE header\'s e_lfanew (+0x3C): the file format\'s, not the game\'s'),
    ('src/aimrules.h', r'UINTPTR_MAX', 'mod-own', 'a bounds check of the mod\'s own'),
    ('src/javelin.h', r'dWord - holder', 'mod-own', 'the mod\'s own watch window (bytes past the word)'),
    ('src/qtewatch.cpp', r'g_base \+ 0x1000', 'pe', 'the code section\'s RVA (0x1000)'),
]
INLINE_SKIP_FILES = ('keybind.h', 'xrcheck.h')


def _comment_block(lines, i):
    """The comment on line i (0-based) and the comment lines right above it (up to four)."""
    out = []
    t = lines[i]
    c, _ = comment_start(t, False)
    own = t[c:].lstrip('/ ').strip() if c < len(t) else ''
    if own:
        out.append(own)
    if (not own or own.startswith('...')) and i > 0 and not lines[i - 1].strip().startswith('//'):
        # no comment of its own, or one that goes on from the line above's: that line's trailing comment too
        pc, _ = comment_start(lines[i - 1], False)
        if pc < len(lines[i - 1]):
            out.insert(0, lines[i - 1][pc:].lstrip('/ ').strip())
    j = i - 1
    while j >= 0 and i - j <= 4 and lines[j].strip().startswith('//'):
        out.insert(0, lines[j].strip()[2:].strip())
        j -= 1
    return ' '.join(x for x in out if x)


def _context_above(lines, i, n=3):
    """The comments (whole-line or trailing) of the n lines above line i: what "in it" or "its" there refers to."""
    out = []
    for j in range(max(0, i - n), i):
        t = lines[j]
        c, _ = comment_start(t, False)
        if c < len(t):
            out.append(t[c:].lstrip('/ ').strip())
    return ' '.join(out)


def offset_constants():
    """Every named constant kName = 0x... below the image (a scalar, or an array's first value) in src: an offset, size or value."""
    out = []
    for fn in src_files():
        rel = 'src/' + fn
        lines = _read(rel).split('\n')
        in_block = False
        for i, line in enumerate(lines):
            c, nb = comment_start(line, in_block)
            code = line[:c] if not in_block else ''
            in_block = nb
            if 'constexpr' not in code and not re.search(r'\bconst\b', code):
                continue
            for m in CONST_DEF.finditer(code):
                v = int(m.group(3), 16)
                if v >= BASE:
                    continue
                mt = re.findall(r'\b(unsigned char|uint8_t|UINT8|BYTE|char|uint16_t|WORD|uint32_t|DWORD|uintptr_t|size_t|int|float)\b',
                                code[:m.start()])
                out.append({'file': rel, 'line': i + 1, 'name': m.group(1), 'value': v, 'array': m.group(2) is not None,
                            'elem': mt[-1] if mt else '', 'comment': _comment_block(lines, i), 'text': line.strip(),
                            'context': _context_above(lines, i)})
    return out


def inline_offsets():
    """Every hex offset written into the code itself (x + 0x.., x - 0x.., p[0x..], p[0x.. / 4]) in src, one per file and value: {key: entry}."""
    out = {}
    for fn in src_files():
        if fn in INLINE_SKIP_FILES:
            continue
        rel = 'src/' + fn
        lines = _read(rel).split('\n')
        in_block = False
        for i, line in enumerate(lines):
            c, nb = comment_start(line, in_block)
            code = line[:c] if not in_block else ''
            in_block = nb
            if not code.strip() or 'constexpr' in code or DECL.search(code):
                continue
            code = re.sub(r'"(?:[^"\\]|\\.)*"', '""', code)
            if re.search(r'\{\s*(0[xX][0-9A-Fa-f]{6,8}|k\w+Vt(?:\.old)?)\s*\+', code):
                continue  # a Word table row: the word rows check it
            for m in INLINE.finditer(code):
                v = int(m.group(4), 16)
                if v >= BASE:
                    continue
                kind, why = 'struct-offset', None
                for (ff, pat, k, w) in INLINE_NOT:
                    if (ff is None or ff == rel) and re.search(pat, code):
                        kind, why = k, w
                if kind in ('value',) and why and 'e_lfanew' in why and v != 0x3C:
                    kind, why = 'struct-offset', None
                key = (rel, v, kind)
                e = out.get(key)
                # its name: the operand and the offset ("data + 0x8", "own[0x19A]"), or the expression back to its opening bracket or comma
                lead = code[:m.start()]
                cut = max(lead.rfind('('), lead.rfind(','), lead.rfind('='), m.start() - 40)
                whole = code[cut + 1:m.end()].strip()
                if m.group(1):
                    idm = re.search(r'(?<![0-9A-Za-z_])([A-Za-z_]\w*)\W*$', code[:m.start(1) + 1])
                    expr = ('%s %s 0x%X' % (idm.group(1), m.group(2), v)) if idm else whole
                else:
                    idm = re.search(r'([A-Za-z_]\w*)$', code[:m.start(3) + 1])
                    expr = ('%s[0x%X%s]' % (idm.group(1), v, ' / 4' if m.group(5) else '')) if idm else whole
                if e is None:
                    out[key] = {'file': rel, 'line': i + 1, 'name': expr, 'value': v, 'array': False, 'elem': '', 'kind0': kind, 'why0': why,
                                'comment': _comment_block(lines, i), 'text': line.strip(), 'lines': [i + 1],
                                'context': _context_above(lines, i)}
                elif i + 1 not in e['lines']:
                    e['lines'].append(i + 1)
    return out


def struct_kind(c):
    """(kind, why) of a named constant: struct-offset, struct-size, byte-pattern, code-offset, enum, ray-flags, value or mod-own."""
    if c.get('kind0'):
        return c['kind0'], c.get('why0')
    n = c['name']
    if c['array'] and c['elem'] in ('unsigned char', 'uint8_t', 'UINT8', 'BYTE', 'char'):
        return 'byte-pattern', 'the first byte of a byte pattern (%s[]): the pattern is checked whole against the new build in its byte-check entry' % n
    if n in GAME_ENUM:
        return 'enum', None
    if n in RAY_FLAGS:
        return 'ray-flags', None
    for (pat, k, why) in CONST_KINDS:
        if re.search(pat, n):
            return k, why
    if SIZE_NAME.search(n):
        return 'struct-size', None
    return 'struct-offset', None


def _camel(n):
    n = re.sub(r'^k', '', n)
    return re.findall(r'[A-Z][a-z0-9]*|[a-z0-9]+', n)


class TypeLayout:
    """Every reflected type's size and fields (with its super class's), old and new: the reflection check of step 4."""

    def __init__(self, M):
        self.M = M
        self.types = {}
        for side, img, r in (('old', M.old, M.rold), ('new', M.new, M.rnew)):
            t = {}
            for ti, name in r.names.items():
                if img.section(ti) != 'typeinfo' or img.section(img.u32(ti)) != 'typeinfo':
                    continue
                t[name] = ti
            self.types[side] = t
        common = set(self.types['old']) & set(self.types['new'])
        self.same = sum(1 for n in common if self.sig('old', n) == self.sig('new', n))
        self.count = len(common)

    def sig(self, side, name):
        img = self.M.old if side == 'old' else self.M.new
        r = self.M.rold if side == 'old' else self.M.rnew
        ti = self.types[side][name]
        d = img.u32(ti)
        return (img.u32(d + 4), img.u8(d + 0xD), tuple((f[1], f[2], f[3]) for f in r.fields(ti)))

    def size(self, side, name):
        img = self.M.old if side == 'old' else self.M.new
        return img.u32(img.u32(self.types[side][name]) + 4) >> 16

    def fields(self, side, name, depth=0):
        """[(field name, offset, field type name)], the super classes' first."""
        if not hasattr(self, '_fields'):
            self._fields = {}
        key = (side, name)
        if key not in self._fields:
            self._fields[key] = self._fields_of(side, name, depth)
        return self._fields[key]

    def _fields_of(self, side, name, depth=0):
        img = self.M.old if side == 'old' else self.M.new
        r = self.M.rold if side == 'old' else self.M.rnew
        ti = self.types[side].get(name)
        if ti is None:
            return []
        d = img.u32(ti)
        out = []
        if depth < 12 and img.inside(img.u32(d + 0x18)) and img.section(img.u32(d + 0x18)) == 'fieldinf':
            sup = img.u32(d + 0x10)
            if sup in r.names and r.names[sup] != name:
                out += self.fields(side, r.names[sup], depth + 1)
        for f in r.fields(ti):
            out.append((f[1], f[3], r.names.get(f[4])))
        return out

    def file_types(self, fn):
        """The reflected type names a src file and the other files of its stem name anywhere."""
        st = _stem(fn)
        if not hasattr(self, '_ft'):
            self._ft = {}
        if st not in self._ft:
            words = set()
            for f in os.listdir(SRC):
                if f.endswith(('.cpp', '.h', '.inc')) and _stem('src/' + f) == st:
                    words |= set(re.findall(r'[A-Za-z_][A-Za-z0-9_]{3,}', _read('src/' + f)))
            self._ft[st] = set(w for w in words if w in self.types['old'])
        return self._ft[st]

    def is_value(self, side, name):
        """A value type (its field records at +0x14, held inside its owner), not a class (held by pointer)."""
        img = self.M.old if side == 'old' else self.M.new
        ti = self.types[side].get(name)
        if ti is None:
            return False
        d = img.u32(ti)
        p = img.u32(d + 0x14)
        return img.inside(p) and img.section(p) == 'fieldinf'

    def paths_at(self, side, name, v, depth=3):
        """Dotted field paths of type name that start exactly at offset v (into value types, depth levels)."""
        out = []
        for (fn, off, tn) in self.fields(side, name):
            if off == v:
                out.append(fn)
            if depth > 1 and tn and tn != name and self.is_value(side, tn) and off <= v < off + max(1, self.size(side, tn)):
                for p in self.paths_at(side, tn, v - off, depth - 1):
                    out.append(fn + '.' + p)
        return out

    def size_evidence(self, c, v):
        """A size: a reflected type named in the constant's comment or the lines above it that is v bytes long in both builds, or None."""
        words = set(re.findall(r'[A-Za-z_][A-Za-z0-9_]{3,}', c['comment'] + ' ' + c['text'] + ' ' + c.get('context', '')))
        hits = sorted(w for w in words if w in self.types['old'] and self.size('old', w) == v)
        if not hits:
            return None
        both = all(w in self.types['new'] and self.size('new', w) == v for w in hits)
        return '%s: reflected as 0x%X bytes long in %s' % (', '.join(hits[:3]), v, 'both builds' if both else 'the old build only')

    def evidence(self, c, v):
        """A reflected field at v that the constant's name or comment names, in both builds: (text, same in both) or (None, None)."""
        words = set(re.findall(r'[A-Za-z_][A-Za-z0-9_]{2,}', c['comment'] + ' ' + c['text']))
        named = [w for w in words if w in self.types['old'] and len(w) > 3]
        toks = _camel(c['name']) if re.match(r'^k[A-Z]', c['name']) else []
        found = []
        for tn in sorted(named):
            for p in self.paths_at('old', tn, v):
                leaf = p.split('.')[-1].lower()
                hint = any(leaf == t.lower() or (len(t) > 3 and t.lower() in leaf) for t in toks if len(t) > 2) or any(
                    w.lower() == leaf for w in words)
                if hint:
                    found.append((0, tn, p))
        if not found and c.get('context'):
            # "in it: its ShotConfigData, RateOfFire, ReloadTime" under a line naming FiringFunctionData: a type named in the lines above, its
            # field at v named by a word of the constant's own comment, or by its name's words
            cwords = set(w.lower() for w in re.findall(r'[A-Za-z_][A-Za-z0-9_]{2,}', c['comment']))
            above = set(w for w in re.findall(r'[A-Za-z_][A-Za-z0-9_]{3,}', c['context']) if w in self.types['old']) - set(named)
            for tn in sorted(above):
                for pth in self.paths_at('old', tn, v):
                    leaf = pth.split('.')[-1].lower()
                    if leaf in cwords or any(leaf == t.lower() or (len(t) > 3 and t.lower() in leaf) for t in toks if len(t) > 2):
                        found.append((0, tn, pth))
            if len(set(f[1] for f in found)) > 3:
                found = []
        dotted = re.findall(r'\b([A-Z][A-Za-z0-9]*(?:\.[A-Z][A-Za-z0-9]*)+)', c['comment'])
        if not found and dotted:
            # a dotted field path in the comment ("Shot.SpawnDelay", "FireLogic.HoldAndRelease: MaxHoldTime, ..."): a reflected path at v that
            # ends with it, or runs through its first part to a field the constant's name names
            for tn in self.types['old']:
                for pth in self.paths_at('old', tn, v):
                    segs = [tn] + pth.split('.')
                    leaf = segs[-1].lower()
                    for d in dotted:
                        ds = d.split('.')
                        if segs[-len(ds):] == ds or (ds[0] in segs[:-1] and any(
                                leaf == t.lower() or (len(t) > 3 and t.lower() in leaf) for t in toks if len(t) > 2)):
                            found.append((0, tn, pth))
                            break
            if len(set(f[1] for f in found)) > 3:
                ft = self.file_types(c['file'])
                found = [f for f in found if f[1] in ft]
                if len(set(f[1] for f in found)) > 3:
                    found = []
        if not found and named:
            # a field at v whose type the comment names (kShotAt, "its ShotConfigData": FiringFunctionData.Shot), in any type
            for tn in self.types['old']:
                for (fn, off, ftn) in self.fields('old', tn):
                    if off == v and ftn in named and ftn != tn:
                        found.append((1, tn, fn))
                if len(found) > 6:
                    break
            if len(found) > 3:
                found = []
        if not found and toks:
            # no type named: a field at v whose name is the constant's (kTimeToLive: TimeToLive), or holds the rest of it in a type named by
            # its first word (kDataSockets: SoldierWeaponData.Sockets, kStateTransforms: WeaponStateData.Mesh3pTransforms), in any type
            full = ''.join(toks).lower()
            rest = ''.join(toks[1:]).lower() if len(toks) > 1 else None
            for tn in self.types['old']:
                for (fn, off, ftn) in self.fields('old', tn):
                    low = fn.lower()
                    if off == v and len(fn) > 3 and (low == full or (rest and toks[0].lower() in tn.lower() and (
                            low == rest or (len(rest) >= 5 and rest in low)))):
                        found.append((2, tn, fn))
            if len(found) > 3:
                # too many: keep those whose type the file (or its other half) names somewhere
                ft = self.file_types(c['file'])
                found = [f for f in found if f[1] in ft]
                if len(found) > 3:
                    found = []
        if not found:
            return None, None
        found.sort()
        best = [f for f in found if f[0] == found[0][0]][:3]
        both = all(p in self.paths_at('new', tn, v) for (_, tn, p) in best)
        text = 'reflected: ' + ', '.join('%s.%s at +0x%X' % (tn, p, v) for (_, tn, p) in best) + (
            ' in both builds' if both else ' in the old build only')
        if found[0][0] == 2:
            text += ' (by the field\'s name)'
        elif found[0][0] == 1:
            text += ' (by the field\'s type)'
        return text, both


def _home_functions(M):
    """For each src file, the game functions it names (the address inventory's functions and code, mapped HIGH or MEDIUM): {file: set((old, new))}."""
    if getattr(M, '_homes', None) is not None:
        return M._homes
    homes = {}

    def add(fn, va):
        r = M.map(va)
        if r['new'] is None or r['confidence'] not in ('HIGH', 'MEDIUM'):
            return
        if r['kind'] == 'function':
            homes.setdefault(fn, set()).add((va, r['new']))
        elif r['kind'] == 'code':
            f = M.containing_function(M.old, va)
            if f is not None:
                homes.setdefault(fn, set()).add((f, r['new'] - (va - f)))
    for l in scan_literals():
        base, va, why = classify_literal(l)
        if base is not None:
            add(l['file'], va)
    for c in byte_checks():
        add(c['file'], c['old'])
    # a header and its .cpp, and a file's rules or run half, are one piece of the mod: their game functions are each other's
    by_stem = {}
    for f, fs in homes.items():
        by_stem.setdefault(_stem(f), set()).update(fs)
    M._homes = by_stem
    return by_stem


def _stem(f):
    return re.sub(r'(rules|run|memory)?\.(h|cpp|inc)$', '', f.split('/')[-1])


def _fn_info(M, f, nf):
    key = ('fninfo', f, nf)
    if key in M.memo:
        return M.memo[key]
    old, new = M.old, M.new
    n = func_extent(old, f)
    run = decode_run(old, f, f + n, most=20000)
    same, why = same_code(old, new, f, nf, n)
    diffs, stop = {}, None
    if not same:
        for (a, b, k, ov, nv) in displacement_diffs(old, new, f, nf, n):
            if k == 'structure':
                stop = a
            else:
                diffs[a] = (k, ov, nv)
    vals = []
    for ins in run:
        for fl in ins.fields:
            if fl[2] in ('disp', 'imm'):
                vals.append((ins.at, fl, value_of(old.data, ins.at - BASE, fl)))
    info = {'n': n, 'same': same, 'diffs': diffs, 'stop': stop, 'vals': vals}
    M.memo[key] = info
    return info


def _sites_in(M, f, nf, v, kinds):
    """The instructions of old function f that use v (as a displacement, or an immediate), each with the new value at the same instruction of
    nf: [(old at, new at, new value or None when not compared)]."""
    info = _fn_info(M, f, nf)
    out = []
    for (at, fl, val) in info['vals']:
        if val != v or fl[2] not in kinds or (fl[1] == 4 and M.old.inside(val)):
            continue
        nat = nf + (at - f)
        if info['same']:
            out.append((at, nat, v))
        elif info['stop'] is not None and at >= info['stop']:
            out.append((at, None, None))
        elif at in info['diffs']:
            out.append((at, nat, info['diffs'][at][2]))
        else:
            out.append((at, nat, v))
    return out


def _global_sites(M, v, kinds, most=24, enough=6):
    """Places anywhere in the old code with v as a 4-byte displacement (or immediate), each in its mapped function: [(at, new at, new value,
    function)], up to `most` sites or `enough` compared in 3 functions."""
    key = ('gsites', v, kinds)
    if key in M.memo:
        return M.memo[key]
    old = M.old
    d = old.data
    pat = struct.pack('<I', v)
    res, fns, compared = [], set(), 0
    for (a, b) in old.code:
        o = a - BASE
        while len(res) < most and not (compared >= enough and len(fns) >= 3):
            i = d.find(pat, o, b - BASE)
            if i < 0:
                break
            o = i + 1
            for back in range(1, 8):
                s = BASE + i - back
                ins = decode(d, s - BASE, s)
                if ins.bad or not any(fl[0] == back and fl[1] == 4 and fl[2] in kinds for fl in ins.fields):
                    continue
                if boundaries_before(old, s, 64) is None:
                    continue
                f = M.containing_function(old, s)
                nf = M.map_function_quick(f) if f is not None else None
                if nf is None:
                    res.append((s, None, None, f))
                    break
                hit = [x for x in _sites_in(M, f, nf, v, kinds) if x[0] == s]
                if hit:
                    res.append((s, hit[0][1], hit[0][2], f))
                    if hit[0][2] is not None:
                        compared += 1
                        fns.add(f)
                break
    M.memo[key] = res
    return res


def _enum_values(M, side, enum='EntryInputActionEnum'):
    img = M.old if side == 'old' else M.new
    r = M.rold if side == 'old' else M.rnew
    ti = [t for t in r.by_name.get(enum, []) if img.section(t) == 'typeinfo'][0]
    d = img.u32(ti)
    recs = img.u32(d + 0x10)
    out = {}
    for i in range(img.u8(d + 0xD)):
        rr = recs + 12 * i
        out[img.cstr(img.u32(rr), 64).decode('latin-1')] = img.u32(rr + 8)
    return out


# Pointer chains the mod follows (object + P -> pointer, pointer + C -> what it wants), each pair found in the game's own code as a load of
# [x + P] into a register and a read of [that register + C] (an index * scale allowed) in the same straight run of code: (P, C, what, files).
_AMMO = ('src/ammo.cpp', 'src/pickups.cpp', 'src/pickparts.cpp', 'src/pickpartsrules.h')
_FIRE = ('src/ammo.cpp', 'src/recoilrun.cpp', 'src/at4shot.h', 'src/swayown.h', 'src/grenade.h', 'src/bulletspeed.h')
# The pointer chains the mod follows, each pair (P, C): the game loads [x + P] and reads [that + C]. Each names the constants it is about,
# 'file:name' (a constant's name, or an inline offset as "operand + 0x..") for P and for C; the chain's evidence is given to those only.
_SOLDIER_WEAPONS = ('src/ammo.cpp:kWeaponHandler', 'src/pickups.cpp:kSoldierWeapons')
_SLOTS = ('src/ammo.cpp:kWeaponSlots', 'src/pickups.cpp:kWeaponSlots')
_FIRING = ('src/ammo.cpp:kWeaponFiring', 'src/pickups.cpp:kWeaponFiring')
_FIRING_DATA = ('src/ammo.cpp:kFiringData', 'src/at4shot.h:kStateData', 'src/grenade.h:kStateData', 'src/recoilrun.cpp:kFiringData',
                'src/swayown.h:kStateData')
_PRIMARY = ('src/ammo.cpp:data + 0x8', 'src/at4shot.h:kPrimaryFire', 'src/grenade.h:kPrimaryFire', 'src/recoilrun.cpp:kPrimaryFire',
            'src/swayown.h:kPrimaryFire')
_MANAGER = ('src/god.cpp:context + 0x30', 'src/seatread.h:kPlayerManager', 'src/qtelist.h:kContextPlayers')
_LOCAL = ('src/god.cpp:players + 0xBC', 'src/seatread.h:kLocalPlayer', 'src/qtelist.h:kPlayersLocal')
CHAIN_PAIRS = [
    (0x4EC, 0x40, 'the soldier\'s weapon handler, then its weapon slots', _SOLDIER_WEAPONS, _SLOTS),
    (0x40, 0x128, 'a weapon out of the handler\'s slots, then its firing state', _SLOTS, _FIRING),
    (0x4EC, 0x68, 'the soldier\'s weapon handler, then its switching state', _SOLDIER_WEAPONS, ('src/ammo.cpp:kSwitching',)),
    (0x128, 0x94, 'a weapon\'s firing state, then its WeaponFiringData', _FIRING, _FIRING_DATA),
    (0x128, 0xF4, 'a weapon\'s firing state, then its rounds loaded', _FIRING,
     ('src/ammo.cpp:kLoaded', 'src/pickups.cpp:kFiringLoaded', 'src/grenade.h:kCountLoaded')),
    (0x128, 0xF8, 'a weapon\'s firing state, then its rounds spare', _FIRING,
     ('src/ammo.cpp:kSpare', 'src/pickups.cpp:kFiringSpare', 'src/grenade.h:kCountSpare')),
    (0x14, 0x13C, 'a weapon\'s data, then its blueprint', ('src/ammo.cpp:kWeaponData', 'src/pickups.cpp:kWeaponData'),
     ('src/ammo.cpp:kWeaponBlueprint', 'src/pickups.cpp:kWeaponBlueprint')),
    (0x94, 0x08, 'the WeaponFiringData, then its PrimaryFire (FiringFunctionData)', _FIRING_DATA, _PRIMARY),
    (0x94, 0x20, 'the WeaponFiringData, then its WeaponSway', _FIRING_DATA, ('src/recoilrun.cpp:kWeaponSway', 'src/swayown.h:kWeaponSway')),
    (0x30, 0xBC, 'the game context\'s player manager, then its local player', _MANAGER, _LOCAL),
    (0xBC, 0x3D8, 'the local player, then its soldier', _LOCAL, ('src/god.cpp:player + 0x3D8', 'src/seatread.h:kPlayerSoldier')),
    (0xBC, 0x3E0, 'the local player, then its input', _LOCAL, ('src/qtelist.h:kPlayerInput',)),
    (0x3E0, 0x10, 'the player\'s input, then its analog values', ('src/qtelist.h:kPlayerInput',), ('src/qtelist.h:kInputAnalog',)),
    (0x3E0, 0x1E0, 'the player\'s input, then its digital actions', ('src/qtelist.h:kPlayerInput',), ('src/qtelist.h:kInputDigital',)),
    (0x14, 0xEC, 'the soldier\'s data, then its maximum health', ('src/god.cpp:kSoldierData',), ('src/god.cpp:kMaxHealth',)),
    (0x14, 0xE8, 'the soldier\'s data, then its health module', ('src/bodies.cpp:kSoldierData',), ('src/bodies.cpp:kHealthModule',)),
    (0xE8, 0x08, 'the health module\'s data, then its time for a corpse', ('src/bodies.cpp:kHealthModule',), ('src/bodies.cpp:kTimeForCorpse',)),
    (0x164, 0x7C, 'the soldier\'s character physics, then its current pose', ('src/poseread.h:kSoldierPhysics',), ('src/poseread.h:kCurrent',)),
    (0x164, 0x80, 'the soldier\'s character physics, then its target pose', ('src/poseread.h:kSoldierPhysics',), ('src/poseread.h:kTarget',)),
    (0x164, 0x84, 'the soldier\'s character physics, then its pose timer', ('src/poseread.h:kSoldierPhysics',), ('src/poseread.h:kTimer',)),
    (0x164, 0x90, 'the soldier\'s character physics, then its allowed poses', ('src/poseread.h:kSoldierPhysics',), ('src/poseread.h:kAllowed',)),
    (0x164, 0xB4, 'the soldier\'s character physics, then its data', ('src/poseread.h:kSoldierPhysics',), ('src/poseread.h:kData',)),
    (0xB4, 0x4C, 'the character physics data, then AllowPoseChangeDuringTransition', ('src/poseread.h:kData',),
     ('src/poseread.h:kDataChangeInTransition',)),
    (0x840, 0x04, 'the client world\'s ray caster, then its lists', ('src/ground.cpp:kCasterAt',), ()),
    (0x14, 0x170, 'a vehicle entity\'s data, then its mesh', ('src/skin.cpp:target + 0x14',), ('src/skin.cpp:data + 0x170',)),
    (0x170, 0x08, 'the vehicle data\'s mesh, then its name', ('src/skin.cpp:data + 0x170',), ('src/skin.cpp:mesh + 0x8',)),
]

_DEST_REG = {(0x8B,), (0x8D,), (0x03,), (0x0B,), (0x13,), (0x1B,), (0x23,), (0x2B,), (0x33,), (0x69,), (0x6B,), (0x0F, 0xB6), (0x0F, 0xB7),
             (0x0F, 0xBE), (0x0F, 0xBF), (0x0F, 0xAF)}
_DEST_RM = {0x01, 0x09, 0x11, 0x19, 0x21, 0x29, 0x31, 0x81, 0x83, 0xC1, 0xD1, 0xD3, 0x89, 0x87, 0xC7}


def _mem_operand(img, ins):
    """(base, index, displacement) of an instruction's [base + index * scale + displacement] operand (mod 1 or 2), or None."""
    if ins.modrm is None or ins.mod not in (1, 2):
        return None
    fl = next((f for f in ins.fields if f[2] == 'disp'), None)
    if fl is None:
        return None
    v = value_of(img.data, ins.at - BASE, fl)
    if ins.rm == 4:
        sib = img.data[ins.at - BASE + fl[0] - 1]
        idx = (sib >> 3) & 7
        return (sib & 7, None if idx == 4 else idx, v)
    return (ins.rm, None, v)


def _writes(ins, r):
    """Whether an instruction may change register r, or ends the straight run (a conditional branch doesn't: its fall-through goes on)."""
    if ins.flow in ('jmp', 'ret', 'jmpi'):
        return True
    if ins.flow in ('call', 'calli'):
        return r in (0, 1, 2)
    b = ins.op[0] if ins.op else None
    if b is None:
        return True
    if 0xB8 <= b <= 0xBF or 0x58 <= b <= 0x5F or 0x40 <= b <= 0x4F or 0x91 <= b <= 0x97:
        return (b & 7) == r
    if ins.modrm is not None:
        if tuple(ins.op[:2] if ins.op[0] == 0x0F else ins.op[:1]) in _DEST_REG and ins.reg == r:
            return True
        if ins.mod == 3 and ins.rm == r and b in _DEST_RM | {0xF7, 0xFF}:
            return True
    return False


def _raw_sites(M, v, most=600):
    """Every instruction start in the old code with v as a 4-byte displacement (up to `most`)."""
    key = ('rawsites', v)
    if key in M.memo:
        return M.memo[key]
    old = M.old
    d = old.data
    pat = struct.pack('<I', v)
    out = []
    for (a, b) in old.code:
        o = a - BASE
        while len(out) < most:
            i = d.find(pat, o, b - BASE)
            if i < 0:
                break
            o = i + 1
            for back in range(1, 8):
                s = BASE + i - back
                ins = decode(d, s - BASE, s)
                if not ins.bad and any(fl[0] == back and fl[1] == 4 and fl[2] == 'disp' for fl in ins.fields):
                    out.append(s)
                    break
    M.memo[key] = out
    return out


def chain_sites(M, p, c, most=8):
    """Places where the old code loads [x + p] and reads [that + c]: [(load at, read at)], searched from the larger offset's instructions."""
    key = ('chain', p, c)
    if key in M.memo:
        return M.memo[key]
    old = M.old
    out = []
    if p >= 0x80:
        for s in _raw_sites(M, p):
            ins = decode(old.data, s - BASE, s)
            mo = _mem_operand(old, ins)
            if ins.op != (0x8B,) or mo is None or mo[2] != p or boundaries_before(old, s, 64) is None:
                continue
            r = ins.reg
            at = s + ins.len
            for _ in range(20):
                n = decode(old.data, at - BASE, at)
                if n.bad:
                    break
                mn = _mem_operand(old, n)
                if mn is not None and r in (mn[0], mn[1]) and mn[2] == c:
                    out.append((s, at))
                    break
                if _writes(n, r):
                    break
                at += n.len
            if len(out) >= most:
                break
    elif c >= 0x80:
        for s in _raw_sites(M, c):
            ins = decode(old.data, s - BASE, s)
            mo = _mem_operand(old, ins)
            if mo is None or mo[2] != c:
                continue
            starts = boundaries_before(old, s, 128)
            if not starts:
                continue
            for r in set(x for x in (mo[0], mo[1]) if x is not None):
                for q in reversed([x for x in starts if x < s][-16:]):
                    n = decode(old.data, q - BASE, q)
                    mn = _mem_operand(old, n)
                    if n.op == (0x8B,) and n.reg == r and mn is not None and mn[2] == p:
                        out.append((q, s))
                        break
                    if _writes(n, r):
                        break
            if len(out) >= most:
                break
    M.memo[key] = out
    return out


def _same_object(c, x):
    """Whether two offsets the mod declares are of one object: inline ones on one operand (own[0x19A], own[0x1A6]) within 2 lines; named ones
    within 2 lines sharing their first word (kWorldLists, kWorldListsEnd), or on one line whose comment names one reflected-looking type only."""
    if abs(x['line'] - c['line']) > 2:
        return False
    op = lambda n: re.match(r'([A-Za-z_]\w*)\s*(\+|\[)', n)
    if not re.match(r'k\w*$', c['name']) or not re.match(r'k\w*$', x['name']):
        a, b = op(c['name']), op(x['name'])
        return bool(a and b and a.group(1) == b.group(1))
    ta, tb = _camel(c['name']), _camel(x['name'])
    if ta and tb and ta[0] == tb[0] and len(ta[0]) > 2:
        return True
    if x['line'] == c['line']:
        cm = re.sub(r'^.*?//', '', c['text']) if '//' in c['text'] else ''
        types = set(re.findall(r'\b[A-Z][A-Za-z0-9]*(?:Data|Entity|Settings)\b', cm))
        return len(types) == 1 and not re.search(r'->|, then|\bthen\b', cm)
    return False


def pair_sites(M, v, w, most=6, near=0x80):
    """Places where the old code reads [r + v] (v a 4-byte displacement) and, within `near` bytes either way, [r + w] on the same base and
    index registers: [(at v, at w)]."""
    key = ('pairs', v, w)
    if key in M.memo:
        return M.memo[key]
    old = M.old
    out = []
    for s in _raw_sites(M, v):
        ins = decode(old.data, s - BASE, s)
        mo = _mem_operand(old, ins)
        if mo is None or mo[2] != v:
            continue
        starts = boundaries_before(old, s, near * 2)
        if not starts:
            continue
        around = [x for x in starts if x >= s - near and x != s]
        at = s + ins.len
        for _ in range(24):
            n = decode(old.data, at - BASE, at)
            if n.bad or at > s + near:
                break
            around.append(at)
            at += n.len
        for t in around:
            n = decode(old.data, t - BASE, t)
            mn = _mem_operand(old, n)
            if mn is not None and mn[2] == w and mn[0] == mo[0] and mn[1] == mo[1]:
                out.append((s, t))
                break
        if len(out) >= most:
            break
    M.memo[key] = out
    return out


def pair_check(M, v, w):
    """The pair's places, each compared at the same instructions of its mapped function: (same [(old v, old w, new v, new w)], differ, uncompared)."""
    same, differ, unc = [], [], 0
    for (a, b) in pair_sites(M, v, w):
        f = M.containing_function(M.old, a)
        if f is None or M.containing_function(M.old, b) != f:
            unc += 1
            continue
        nf = M.map_function_quick(f)
        if nf is None:
            unc += 1
            continue
        ha = [x for x in _sites_in(M, f, nf, v, ('disp',)) if x[0] == a]
        hb = [x for x in _sites_in(M, f, nf, w, ('disp',)) if x[0] == b]
        if not ha or not hb or ha[0][2] is None or hb[0][2] is None:
            unc += 1
        elif ha[0][2] == v and hb[0][2] == w:
            same.append((a, b, ha[0][1], hb[0][1]))
        else:
            differ.append((a, b))
    return same, differ, unc


def getters_of(M, c):
    """The old code's small getters of [ecx + c]: mov eax,[ecx+c] / ret at a 16-byte aligned start."""
    key = ('getters', c)
    if key in M.memo:
        return M.memo[key]
    old = M.old
    pat = (b'\x8B\x41' + bytes([c]) + b'\xC3') if c < 0x80 else (b'\x8B\x81' + struct.pack('<I', c) + b'\xC3')
    out = [g for g in old.find_all(pat, old.code, most=64) if (g & 0xF) == 0]
    M.memo[key] = out
    return out


def getter_chain_sites(M, p, c, most=8):
    """The pair through a getter: ecx loaded as [x + p], then a call of a getter of [ecx + c]: [(load at, getter)]."""
    key = ('gchain', p, c)
    if key in M.memo:
        return M.memo[key]
    old = M.old
    out = []
    calls = old.calls()
    for g in getters_of(M, c):
        for cs in calls.get(g, [])[:200]:
            if old.u8(cs) != 0xE8:
                continue
            starts = boundaries_before(old, cs, 64)
            if not starts:
                continue
            for q in reversed([x for x in starts if x < cs][-8:]):
                n = decode(old.data, q - BASE, q)
                mn = _mem_operand(old, n)
                if n.op == (0x8B,) and n.reg == 1 and mn is not None and mn[2] == p:
                    out.append((q, g))
                    break
                if _writes(n, 1):
                    break
            if len(out) >= most:
                break
        if len(out) >= most:
            break
    M.memo[key] = out
    return out


def getter_first_sites(M, p, c, most=8):
    """The pair with its first link through a getter: a call of a getter of [ecx + p], then a read of [result + c] (the result followed
    through register copies) or a call of a getter of [ecx + c] on it: [(call at, read or call at, 'read' or 'getter')]."""
    key = ('gfirst', p, c)
    if key in M.memo:
        return M.memo[key]
    old = M.old
    out = []
    calls = old.calls()
    second = set(getters_of(M, c))
    for g in getters_of(M, p):
        for cs in calls.get(g, [])[:300]:
            if old.u8(cs) != 0xE8 or boundaries_before(old, cs, 64) is None:
                continue
            held = {0}
            at = cs + 5
            for _ in range(16):
                n = decode(old.data, at - BASE, at)
                if n.bad:
                    break
                mn = _mem_operand(old, n)
                if mn is not None and mn[2] == c and (mn[0] in held or mn[1] in held):
                    out.append((cs, at, 'read'))
                    break
                if n.flow == 'call' and n.target in second and 1 in held:
                    out.append((cs, at, 'getter'))
                    break
                if n.op == (0x8B,) and n.mod == 3 and n.rm in held:
                    held.add(n.reg)
                elif n.op == (0x89,) and n.mod == 3 and n.reg in held:
                    held.add(n.rm)
                else:
                    for r in list(held):
                        if _writes(n, r):
                            held.discard(r)
                if not held or n.flow in ('jmp', 'ret', 'jmpi'):
                    break
                at += n.len
            if len(out) >= most:
                break
        if len(out) >= most:
            break
    M.memo[key] = out
    return out


def _new_call_target(M, f, nf, at):
    """The target of the new build's call at old `at`'s place in nf (the function compared the same up to there), or None."""
    info = _fn_info(M, f, nf)
    if not info['same'] and (info['stop'] is not None and at >= info['stop']):
        return None
    nat = nf + (at - f)
    if M.new.u8(nat) != 0xE8:
        return None
    return (nat + 5 + struct.unpack('<i', M.new.bytes(nat + 1, 4))[0]) & 0xFFFFFFFF


def _getter_same(M, g):
    """A getter's new place, if it maps and is the same code there (mov eax,[ecx + offset] / ret); else None."""
    rg = M.map(g, 'function')
    if rg['new'] is None or rg['confidence'] not in ('HIGH', 'MEDIUM'):
        return None
    n = 4 if M.old.u8(g + 1) == 0x41 else 7
    return rg['new'] if M.new.bytes(rg['new'], n) == M.old.bytes(g, n) else False


def chain_check(M, p, c):
    """The chain's places, each instruction pair compared at the same places of its mapped function: (same [(old, new)], differ, uncompared)."""
    same, differ, unc = [], [], 0
    for (a, b) in chain_sites(M, p, c):
        f = M.containing_function(M.old, a)
        nf = M.map_function_quick(f) if f is not None else None
        if nf is None:
            unc += 1
            continue
        ok = True
        news = []
        for (s, v) in ((a, p), (b, c)):
            hit = [x for x in _sites_in(M, f, nf, v, ('disp',)) if x[0] == s]
            if not hit or hit[0][2] is None:
                ok = None
                break
            news.append(hit[0][1])
            if hit[0][2] != v:
                ok = False
        if ok is None:
            unc += 1
        elif ok:
            same.append((a, b, news[0], news[1]))
        else:
            differ.append((a, b))
    if not same and not differ:
        # through a getter: the load of [x + p] the same at its mapped place, the getter the same code at its own
        for (a, g) in getter_chain_sites(M, p, c):
            f = M.containing_function(M.old, a)
            nf = M.map_function_quick(f) if f is not None else None
            rg = M.map(g, 'function')
            if nf is None or rg['new'] is None or rg['confidence'] not in ('HIGH', 'MEDIUM'):
                unc += 1
                continue
            hit = [x for x in _sites_in(M, f, nf, p, ('disp',)) if x[0] == a]
            gsame = M.new.bytes(rg['new'], 3 if c < 0x80 else 6) == M.old.bytes(g, 3 if c < 0x80 else 6)
            if not hit or hit[0][2] is None:
                unc += 1
            elif hit[0][2] == p and gsame:
                same.append((a, g, hit[0][1], rg['new']))
            else:
                differ.append((a, g))
    if not same and not differ:
        # the first link through a getter: the call the same (to the getter's new place, the same code), then the read or the second getter
        for (cs, at, how) in getter_first_sites(M, p, c):
            f = M.containing_function(M.old, cs)
            nf = M.map_function_quick(f) if f is not None else None
            g = (cs + 5 + struct.unpack('<i', M.old.bytes(cs + 1, 4))[0]) & 0xFFFFFFFF
            ng = _getter_same(M, g) if nf is not None else None
            if nf is None or ng is None or M.containing_function(M.old, at) != f:
                unc += 1
                continue
            ncs = _new_call_target(M, f, nf, cs)
            if how == 'read':
                hit = [x for x in _sites_in(M, f, nf, c, ('disp',)) if x[0] == at]
                second_ok = None if (not hit or hit[0][2] is None) else (hit[0][2] == c)
                nat = hit[0][1] if hit else None
            else:
                g2 = (at + 5 + struct.unpack('<i', M.old.bytes(at + 1, 4))[0]) & 0xFFFFFFFF
                ng2 = _getter_same(M, g2)
                t2 = _new_call_target(M, f, nf, at)
                second_ok = None if (ng2 is None or t2 is None) else (bool(ng2) and t2 == ng2)
                nat = nf + (at - f)
            if ncs is None or second_ok is None:
                unc += 1
            elif ng and ncs == ng and second_ok:
                same.append((cs, at, nf + (cs - f), nat))
            else:
                differ.append((cs, at))
    return same, differ, unc


# Offsets inside the game's reflection records, which this tool reads the same way in both builds (the 4003 types compared above).
REFLECTION_LAYOUT = {('src/globalpad.h', 'data + 0x18'): 'a class\'s TypeInfoData: its field records\' pointer at +0x18',
                     ('src/globalpad.h', 'data + 0xD'): 'a TypeInfoData: its field count, the byte at +0xD'}


def _check_offset(M, layout, c, kind, homes, sibs=()):
    """One struct offset or size: its entry (new value, confidence, evidence, status)."""
    v = c['value']
    if (c['file'], c['name']) in REFLECTION_LAYOUT:
        return v, 'HIGH', ['%s, read so by this tool in both builds for all %d reflected types (Reflection.records)' % (
            REFLECTION_LAYOUT[(c['file'], c['name'])], layout.count)], 'mapped'
    kinds = ('disp', 'imm') if kind == 'struct-size' or v >= 0x1000 else ('disp',)
    ev, conf, new_v = [], None, v
    rtext, rboth = layout.evidence(c, v)
    if kind == 'struct-size' and not rtext:
        st = layout.size_evidence(c, v)
        if st:
            rtext, rboth = 'reflected size: ' + st, st.endswith('both builds')
    if rtext:
        ev.append(rtext)
    # the file's own game functions
    own, own_changed, own_fns = [], [], set()
    for (f, nf) in sorted(homes.get(_stem(c['file']), ())):
        for (at, nat, nv) in _sites_in(M, f, nf, v, kinds):
            if nv is None:
                continue
            (own if nv == v else own_changed).append((at, nat, nv, f))
            own_fns.add(f)
    if own:
        ev.append('the same at %d place%s in %d of the game functions %s* names (%s)' % (
            len(own), 's' if len(own) > 1 else '', len(set(x[3] for x in own)), _stem(c['file']),
            ', '.join('%08X->%08X' % (a, b) for (a, b, nv, f) in own[:3])))
    if own_changed:
        ev.append('CHANGED at %s' % ', '.join('%08X->%08X: 0x%X' % (a, b, nv) for (a, b, nv, f) in own_changed[:4]))
    chained, chain_diff = 0, 0
    me = '%s:%s' % (c['file'], c['name'])
    for (cp, cc, what, p_names, c_names) in CHAIN_PAIRS:
        if not ((v == cp and me in p_names) or (v == cc and me in c_names)):
            continue
        same, differ, unc = chain_check(M, cp, cc)
        chained += len(same)
        chain_diff += len(differ)
        if same or differ:
            ev.append('chain %s (+0x%X then +0x%X): the game\'s own %d place%s the same in the new build (%s)%s' % (
                what, cp, cc, len(same), 's' if len(same) != 1 else '', ', '.join('%08X/%08X -> %08X/%08X' % x for x in same[:2]),
                '; %d differ' % len(differ) if differ else ''))
    paired, pair_diff = 0, 0
    if v >= 0x80 and not own and not chained and not (rtext and rboth):
        # its neighbours: offsets declared with it (the same object), used with it on one base register in the game's code
        for (sname, w) in sibs:
            same, differ, unc = pair_check(M, v, w)
            if same or differ:
                paired += len(same)
                pair_diff += len(differ)
                ev.append('with %s (+0x%X) on the same base register at %d place%s, the same in the new build (%s)%s' % (
                    sname, w, len(same), 's' if len(same) != 1 else '', ', '.join('%08X/%08X -> %08X/%08X' % x for x in same[:2]),
                    '; %d differ' % len(differ) if differ else ''))
            if paired >= 3:
                break
    glob = []
    if v >= 0x80 and not own and not own_changed and not chained and not paired:
        glob = _global_sites(M, v, kinds)
        gs = [x for x in glob if x[2] is not None]
        gsame = [x for x in gs if x[2] == v]
        gdiff = [x for x in gs if x[2] != v]
        if gs:
            ev.append('as a %s anywhere in the code: %d of %d compared places the same, in %d functions (%s)%s' % (
                'displacement or immediate' if kind == 'struct-size' else 'displacement', len(gsame), len(gs), len(set(x[3] for x in gs)),
                ', '.join('%08X->%08X' % (x[0], x[1]) for x in gsame[:3]),
                '; differs at ' + ', '.join('%08X->%08X: 0x%X' % (x[0], x[1], x[2]) for x in gdiff[:3]) if gdiff else ''))
        elif glob:
            ev.append('%d places in the code use it, none in a function mapped on its own' % len(glob))
    if own_changed and not own:
        nvs = set(x[2] for x in own_changed)
        if len(nvs) == 1:
            new_v = nvs.pop()
            return new_v, 'HIGH' if len(own_changed) > 1 else 'MEDIUM', ev, 'changed-offset'
        return None, 'LOW', ev, 'unmapped'
    if own_changed or chain_diff or pair_diff:
        return v, 'LOW', ev, 'mapped'
    if rtext and rboth:
        return v, 'HIGH', ev, 'mapped'
    if chained or paired:
        return v, 'HIGH', ev, 'mapped'
    if own:
        return v, 'HIGH', ev, 'mapped'
    if glob:
        gs = [x for x in glob if x[2] is not None]
        gsame = [x for x in gs if x[2] == v]
        if gs and len(gsame) == len(gs):
            # the same displacement in other functions: of any object, so the code at large's word, not this object's
            return v, 'MEDIUM', ev, 'mapped'
        if gs and len(gsame) * 2 > len(gs):
            return v, 'MEDIUM', ev, 'mapped'
        if gs:
            return v, 'LOW', ev, 'mapped'
    ev.append('no game code of its own to compare: %s' % ('a small displacement, used by every kind of object' if v < 0x80 else
                                                          'no instruction found with it'))
    ev.append('only the code at large speaks for it: 7871 of the 7883 sampled functions that map on their own are the same code, no field '
              'offset moved in the rest (inventory.md, how sure)')
    return v, 'MEDIUM' if v < 0x80 else 'LOW', ev, 'mapped'


# The whole-code comparison behind the struct offsets: tools\portmap.py --sample 12000 (seed 2, of the 55485 call targets in .text), each
# difference then read by hand in dumpbin.
CODE_SAMPLE = ('of 12000 functions sampled at random, 7883 map on their own signature; 7871 of them are the same code but for moved addresses, '
               '1 differs in one immediate (5A4h -> 100B4h), and 11 otherwise: 5 store one new byte into a struct where there was padding '
               '(00825040 an object\'s +44Ah beside its +448h; 00A17C80, 00AC8C40, 00AC95D0, 00AE3710 a stack struct\'s), 1 calls and tests something '
               'new (009134C0), 2 differ in instruction or block order (008178D0, 0075A860), 3 are data read as code; no field offset moves in any')


def struct_entries(M):
    layout = TypeLayout(M)
    homes = _home_functions(M)
    addr_lits = set((l['file'], l['line'], l['value']) for l in scan_literals() if classify_literal(l)[0] is not None)
    consts = [c for c in offset_constants() if (c['file'], c['line'], c['value']) not in addr_lits]
    inl = [c for c in inline_offsets().values() if (c['file'], c['line'], c['value']) not in addr_lits]
    out = []
    enums = {'old': _enum_values(M, 'old'), 'new': _enum_values(M, 'new')}
    by_file = {}
    for c in consts + inl:
        by_file.setdefault(c['file'], []).append(c)
    for c in consts + inl:
        kind, why = struct_kind(c)
        v = c['value']
        e = {'kind': kind, 'file': c['file'], 'line': c['line'], 'where': 'code', 'use': (c['name'] + ' = 0x%X' % v) if re.match(r'k\w*$', c['name'])
             else c['name'], 'base': None, 'old': v, 'new': v, 'methods': '', 'confidence': 'HIGH', 'evidence': '', 'status': 'mapped'}
        if c.get('lines') and len(c['lines']) > 1:
            e['uses'] = ['%s:%d' % (c['file'], n) for n in c['lines']]
        if c['comment']:
            e['comment'] = c['comment'][:200]
        if not re.match(r'k\w*$', c['name']):
            e['code'] = c['text'][:160]
        if kind in ('value', 'mod-own', 'byte-pattern'):
            e.update(status='not-an-address', methods='by hand', evidence=why)
        elif kind == 'code-offset':
            e.update(methods='bytes', evidence=why + '; that piece\'s byte-check entry finds the same bytes in the new build')
        elif kind == 'pe':
            e.update(methods='headers', evidence=why + ': the new build\'s .text starts at RVA 0x1000 too')
        elif kind == 'enum':
            names = GAME_ENUM[c['name']]
            ov = [enums['old'].get(n) for n in names]
            nv = [enums['new'].get(n) for n in names]
            ok = ov == nv and ov[0] == v
            e.update(methods='reflection', evidence='EntryInputActionEnum: %s in the old build, %s in the new (all %d values the same: %s)' % (
                ', '.join('%s 0x%X' % (n, x) for n, x in zip(names, ov) if x is not None),
                ', '.join('%s 0x%X' % (n, x) for n, x in zip(names, nv) if x is not None), len(enums['old']),
                'yes' if enums['old'] == enums['new'] else 'no'), confidence='HIGH' if ok else 'LOW')
        elif kind == 'ray-flags':
            e.update(methods='code', evidence='flag bits handed to the game\'s ray cast (ground.cpp\'s cast: its byte checks and whole function '
                                              'the same in the new build), which tests them as before')
        else:
            sibs = sorted(set((x['name'], x['value']) for x in by_file[c['file']] if x is not c and _same_object(c, x) and
                              0x8 <= x['value'] < 0x100000 and x['value'] != c['value'] and struct_kind(x)[0] == 'struct-offset'),
                          key=lambda t: -t[1]) if kind == 'struct-offset' else []
            new_v, conf, ev, status = _check_offset(M, layout, c, kind, homes, sibs)
            meths = []
            if any(x.startswith('reflected') or 'Reflection.records' in x for x in ev):
                meths.append('reflection')
            if any(x.startswith('the same at') or x.startswith('CHANGED') for x in ev):
                meths.append('code')
            if any(x.startswith('chain ') for x in ev):
                meths.append('chain')
            if any(x.startswith('with ') for x in ev):
                meths.append('neighbour')
            if any(x.startswith('as a ') for x in ev):
                meths.append('code-anywhere')
            e.update(new=new_v, confidence=conf, evidence=' | '.join(ev)[:900], status=status, methods='+'.join(meths) or 'none')
        out.append(e)
    out.sort(key=lambda e: (e['file'], e['line']))
    M.struct_note = 'reflected types: %d of %d the same size and field offsets in both builds' % (layout.same, layout.count)
    return out


# ---------------------------------------------------------------------------------------------------------------------------------------------
# The readable list (build\port\inventory.md) and the whole-code sample behind the struct offsets.


def pe_info(img):
    """The PE header fields that tell the builds apart, read from the image itself."""
    pe = img.u32(BASE + 0x3C)
    at = BASE + pe
    opt = at + 24
    info = {'e_lfanew': pe, 'stamp': img.u32(at + 8), 'entry': img.u32(opt + 0x10), 'image_size': img.u32(opt + 0x38),
            'checksum': img.u32(opt + 0x40), 'sections': {}}
    nsec = img.u16(at + 6)
    table = opt + img.u16(at + 20)
    for i in range(nsec):
        name = img.bytes(table + 40 * i, 8).rstrip(b'\0').decode('latin-1')
        info['sections'][name] = (img.u32(table + 40 * i + 12), img.u32(table + 40 * i + 8))
    return info


def sample_functions(M, n=12000, seed=2):
    """The whole-code comparison: n call targets of the old .text at random (seed), each mapped by its own signature, its whole body compared."""
    import random
    old, new = M.old, M.new
    fs = [f for f in old.funcs() if old.section(f) == '.text']
    random.seed(seed)
    stats = {'functions': len(fs), 'sampled': n, 'ambiguous': 0, 'no match': 0, 'none': 0, 'same': 0, 'displacements only': 0, 'other': 0}
    disp, other = [], []
    for f in sorted(random.sample(fs, n)):
        nf, why = sig_map(old, new, f, back_ok=False)
        if nf is None:
            stats['ambiguous' if 'ambiguous' in why else 'no match' if 'no match' in why else 'none'] += 1
            continue
        k = func_extent(old, f)
        ok, w = same_code(old, new, f, nf, k)
        if ok:
            stats['same'] += 1
            continue
        diffs = displacement_diffs(old, new, f, nf, k)
        if diffs and all(d[2] != 'structure' for d in diffs):
            stats['displacements only'] += 1
            disp.append('%08X -> %08X: %s' % (f, nf, ', '.join('%08X %s 0x%X -> 0x%X' % (a, kk, ov, nv) for (a, b, kk, ov, nv) in diffs[:4])))
        else:
            stats['other'] += 1
            other.append('%08X -> %08X: %s' % (f, nf, w))
    return stats, disp, other


def _md(s, most=None):
    s = '' if s is None else str(s)
    s = s.replace('\\', '\\\\').replace('|', '\\|').replace('\n', ' ')
    if most and len(s) > most:
        s = s[:most - 3] + '...'
    return s


def _word_value(e, side):
    m = re.search(r'changed: (0x[0-9A-F]+) -> (0x[0-9A-F]+)', e['evidence'])
    return m.group(1 if side == 'old' else 2) if m else e.get(side + '_value', e[side])


def inventory_md(M, js):
    oi, ni = pe_info(M.old), pe_info(M.new)
    L = []
    w = L.append
    w('# bf3.exe of 2026-12-10 (Steam build 27127625): every build-dependent value in src, old -> new')
    w('')
    w('Made by `python -I tools\\portmap.py` (in this worktree) from the two memory images, with no game running. '
      '`build\\port\\map_1210.json` holds the same entries for programs: one per address, check or offset, `index` the # here.')
    w('')
    w('| | old: build\\bf3_mem.exe | new: build\\bf3_mem_20261210_update.exe |')
    w('|---|---|---|')
    w('| FileHeader.TimeDateStamp | 0x%08X | 0x%08X |' % (oi['stamp'], ni['stamp']))
    w('| OptionalHeader.CheckSum | 0x%08X | 0x%08X |' % (oi['checksum'], ni['checksum']))
    w('| e_lfanew | 0x%X | 0x%X |' % (oi['e_lfanew'], ni['e_lfanew']))
    w('| SizeOfImage, entry RVA | 0x%X, 0x%X | 0x%X, 0x%X |' % (oi['image_size'], oi['entry'], ni['image_size'], ni['entry']))
    for sec in oi['sections']:
        if sec in ni['sections']:
            w('| section %s (RVA, virtual size) | 0x%X, 0x%X | 0x%X, 0x%X |' % (sec or '(no name)', oi['sections'][sec][0], oi['sections'][sec][1],
                                                                           ni['sections'][sec][0], ni['sections'][sec][1]))
    w('')
    w('Both images are loaded at 0x00400000 (bf3.exe is not relocated), so a VA in one is an RVA + 0x400000 in the other.')
    w('')
    w('## Telling the builds apart at run time')
    w('')
    w('Read the running image\'s own PE header: `nt = base + *(uint32_t*)(base + 0x3C)`; `*(uint32_t*)(nt + 8)` (FileHeader.TimeDateStamp) is '
      '**0x%08X in the old build and 0x%08X in the new**. As a second check, OptionalHeader.CheckSum `*(uint32_t*)(nt + 0x58)` is 0x%08X / 0x%08X, '
      'and the .text section\'s VirtualSize 0x%X / 0x%X (the section table pickups.cpp already walks). Anything else: neither build, '
      'switch the game-reading features off.' % (oi['stamp'], ni['stamp'], oi['checksum'], ni['checksum'], oi['sections']['.text'][1],
                                                  ni['sections']['.text'][1]))
    w('')
    w('## Counts')
    w('')
    kinds = sorted(set(e['kind'] for e in js))
    confs = ['HIGH', 'MEDIUM', 'LOW', 'unmapped']
    stats = ['mapped', 'changed-offset', 'unmapped', 'not-an-address']
    w('| kind | entries | ' + ' | '.join('conf. ' + c for c in confs) + ' | ' + ' | '.join('status ' + x for x in stats) + ' |')
    w('|---|---|' + '---|' * (len(confs) + len(stats)))
    for k in kinds + ['all']:
        es = [e for e in js if k == 'all' or e['kind'] == k]
        w('| %s | %d | ' % (k, len(es)) + ' | '.join(str(sum(1 for e in es if e['confidence'] == c)) for c in confs) + ' | ' +
          ' | '.join(str(sum(1 for e in es if e['status'] == s)) for s in stats) + ' |')
    w('')
    w('## How each answer was found, and how sure it is')
    w('')
    w('Each address is mapped by every method that applies, in four families: **content** (`sig`: a masked signature, absolute operands and '
      'rel32 masked, unique in the new code, widened until it is; `whole`: the whole function the same but for moved addresses; `content`: the '
      'words around a global; `vtable-code`: every slot of a vtable the same code), **graph** (`xref`: the instructions that name it, each mapped '
      'on its own through its function, counted by distinct functions; `table`/`slots`: a vtable\'s other entries; `getType`), **name** (`rtti`: '
      'the game\'s reflection, TypeInfo by name and getType; `rtti-msvc`; `string`; `import`) and **layout** (`layout`: the nearest named '
      'neighbours in .data on both sides; `neighbors`: the nearest uniquely mapped functions before and after). `hand`: worked out with '
      'dumpbin on both images (each one\'s evidence written out), always with a method\'s own answer beside it. `func+offset`, '
      '`vtable+offset`: inside something mapped.')
    w('')
    w('HIGH: two families agree, or one strong one (an import; a string of 8+ characters found once; code references from 3+ functions). '
      'MEDIUM: one family. LOW: the methods disagree, or a weak single answer. unmapped: no answer, or a tie. When the same code is found '
      'more than once in the new build (template copies), the content family is not counted. Struct offsets: HIGH when the reflected type '
      'names the field in both builds, or the same instruction of a game function the file names has it in both, or the pointer chain the mod '
      'follows (a load of [x + P], then a read of [that + C], straight or through a getter) is in the game\'s code the same, or it is used with '
      'an offset declared beside it on one base register in the game\'s code, the same in the new build (offsets of 0x80 and up); MEDIUM when '
      'none of that was found: then only the code at large speaks for it (and, for 0x80 and up, the same displacement in other functions, '
      'of whatever object).')
    w('')
    w('%s. The whole code: %s.' % (getattr(M, 'struct_note', ''), CODE_SAMPLE))
    w('')
    moved = [e for e in js if e['kind'] in ('function', 'code', 'vtable', 'global', 'const', 'field', 'typeinfo', 'typedata', 'string', 'import')]
    w('## What changed, in short')
    w('')
    w('- %d of the %d addresses moved (%d stayed where they were); every one is mapped, %d HIGH.' % (
        sum(1 for e in moved if e['old'] != e['new']), len(moved), sum(1 for e in moved if e['old'] == e['new']),
        sum(1 for e in moved if e['confidence'] == 'HIGH')))
    by = [e for e in js if e['kind'] == 'bytes']
    hs = [e for e in js if e['kind'] == 'fnv-hash']
    w('- The game bytes the mod checks before it writes or calls: %d byte checks, %d the same bytes at the new place and %d that differ only in '
      'moved addresses (the json has their new bytes); %d FNV-1a hashes of whole functions, %d the same and %d new (the code the same but '
      'for moved addresses; the json has each new hash, worked out from the new image).' % (
          len(by), sum(1 for e in by if e.get('same_bytes')), sum(1 for e in by if not e.get('same_bytes')), len(hs),
          sum(1 for e in hs if e.get('old_fnv') == e.get('new_fnv')), sum(1 for e in hs if e.get('old_fnv') != e.get('new_fnv'))))
    ch = [e for e in js if e['status'] == 'changed-offset']
    w('- Values that changed (not addresses): ' + '; '.join('%s:%s %s: %s -> %s' % (
        e['file'], e['line'], _md(e['use'], 60), e.get('old_value', e['old']) if e['kind'] != 'word' else _word_value(e, 'old'),
        e.get('new_value', e['new']) if e['kind'] != 'word' else _word_value(e, 'new')) for e in ch) +
      '. The class ids because the game numbers its classes anew in each build; the code end because .text is 0x29F0 bytes shorter.')
    so = [e for e in js if e['kind'] in ('struct-offset', 'struct-size')]
    w('- Struct offsets and sizes: %d checked, %d changed. %s.' % (len(so), sum(1 for e in so if e['status'] == 'changed-offset'),
                                                                   getattr(M, 'struct_note', '')))
    w('')
    w('## Read first: everything below HIGH, unmapped or changed')
    w('')
    flag = [e for e in js if e['confidence'] != 'HIGH' or e['status'] in ('unmapped', 'changed-offset')]
    if not flag:
        w('Nothing.')
    for e in flag:
        w('- #%d %s:%s %s `%s` -> `%s` **%s, %s** (%s): %s. %s' % (e['index'], e['file'], e['line'], e['kind'], e['old'], e['new'],
                                                                  e['confidence'], e['status'], e.get('methods', ''), _md(e.get('use'), 160),
                                                                  _md(e.get('evidence'), 600)))
    w('')
    sections = [
        ('1. Addresses (VAs, and offsets from the image base: old_rva -> new_rva)', ('function', 'code', 'vtable', 'global', 'const', 'field',
                                                                                   'typeinfo', 'typedata', 'string', 'import')),
        ('2. Byte patterns the mod checks at a place', ('bytes',)),
        ('3. Function hashes (FNV-1a 64 of the bytes the mod expects)', ('fnv-hash',)),
        ('4. Words the mod expects at a place (vtable slots, class ids, field records)', ('word',)),
        ('5. bf3vr.ini\'s pointer bases (offsets from the image base, then a pointer chain)', ('ini-pointer',)),
        ('6. Struct offsets, sizes and game values', ('struct-offset', 'struct-size', 'enum', 'ray-flags', 'code-offset', 'pe')),
        ('7. Not addresses: literals in the address range, and constants that are no place in the game', ('literal', 'value', 'mod-own',
                                                                                                         'byte-pattern')),
    ]
    for title, ks in sections:
        es = [e for e in js if e['kind'] in ks]
        w('## %s: %d' % (title, len(es)))
        w('')
        if ks[0] in ('function',):
            w('| # | old | new | rva old -> new | kind | conf | methods | src | use | evidence |')
            w('|---|---|---|---|---|---|---|---|---|---|')
            for e in es:
                rva = '%s -> %s' % (e['old_rva'], e['new_rva']) if e.get('old_rva') else ''
                w('| %d | %s | %s | %s | %s | %s | %s | %s | %s | %s |' % (e['index'], e['old'], e['new'], rva, e['kind'], e['confidence'],
                                                                         e['methods'], _md(', '.join(e.get('uses', [])), 300),
                                                                         _md(e['use'], 140), _md(e['evidence'], 300)))
        elif ks[0] in ('bytes', 'fnv-hash', 'word'):
            w('| # | src | what | old | new | conf | status | check |')
            w('|---|---|---|---|---|---|---|---|')
            for e in es:
                if e['kind'] == 'bytes':
                    chk = '%s -> %s' % (e.get('old_bytes'), e.get('new_bytes') if not e.get('same_bytes') else 'the same')
                elif e['kind'] == 'fnv-hash':
                    chk = '%d bytes %s -> %s' % (e.get('size', 0), e.get('old_fnv'), e.get('new_fnv'))
                else:
                    chk = '%s -> %s' % (e.get('old_value'), e.get('new_value'))
                w('| %d | %s:%s | %s | %s | %s | %s | %s | %s. %s |' % (e['index'], e['file'], e['line'], _md(e['use'], 120), e['old'],
                                                                      e['new'], e['confidence'], e['status'], _md(chk, 120),
                                                                      _md(e['evidence'], 200)))
        elif ks[0] == 'ini-pointer':
            w('| # | ini line | key and chain | old base | new base | conf | what the mod does with it | evidence |')
            w('|---|---|---|---|---|---|---|---|')
            for e in es:
                w('| %d | %s:%s | %s | %s (bf3.exe+%s) | %s (bf3.exe+%s) | %s | %s | %s |' % (
                    e['index'], e['file'], e['line'], _md(e['use']), e['old'], e['old_rva'], e['new'], e['new_rva'], e['confidence'],
                    _md(e.get('read')), _md(e['evidence'], 400)))
        elif ks[0] == 'struct-offset':
            w('| # | src | name or expression | old | new | kind | conf | status | evidence |')
            w('|---|---|---|---|---|---|---|---|---|')
            for e in es:
                w('| %d | %s | %s | %s | %s | %s | %s | %s | %s |' % (
                    e['index'], _md(', '.join(e['uses']) if e.get('uses') else '%s:%s' % (e['file'], e['line']), 160), _md(e['use'], 70),
                    e['old'], e['new'], e['kind'], e['confidence'], e['status'], _md(e['evidence'], 360)))
        else:
            w('| # | src | value | kind | why it is no place in the game |')
            w('|---|---|---|---|---|')
            for e in es:
                w('| %d | %s | %s | %s | %s |' % (e['index'], _md(', '.join(e['uses']) if e.get('uses') else '%s:%s' % (e['file'], e['line']), 200),
                                              e['old'], e['kind'], _md(e['evidence'], 300)))
        w('')
    return '\n'.join(L) + '\n'


# What the verifiers of map_1210.json (2026-12-11, four of them, a quarter each) could not bear out from the images, settled by hand with dumpbin
# of both: written into the entries as 'settled' (the value stays as mapped). Keyed by (file, line, kind).
_CAMERA_BASE = ('Settled 2026-12-11 by hand (dumpbin of both images): the base is dlmalloc\'s state 0x022E8BE0 -> 0x022E8C60 (+0x80) plus 0x134, '
                'one of its small bins\' heads (from +0xB4 on the state holds fd/bk pairs, which point back at themselves when a bin is empty, in '
                'both dumps); it is the state the game\'s allocator calls take in ecx (0x004137F7: mov ecx,22E8BE0h / call 00418290 in the old '
                'image, mov ecx,22E8C60h / call 00418290 in the new; 1169 references to it in each). The chain after it starts at whatever free '
                'chunk the bin held at that moment (F61BFEE0 in the old dump, E68A2D98 in the new): heap state in both builds, no layout of the '
                'game\'s code, and the old build\'s own runs did not resolve it either (bf3vr.prev.log of 2026-12-09: "Camera watch: watching '
                '00000000 00000000 00000000 00000000"). Kept: the base mapped, the chain the same chance it was; the camera watch writes only to '
                'a matrix that passes its LooksValid.')
_AIM_BASE = ('Settled 2026-12-11 by hand: the base is the word 0x108 past the game camera\'s static object (0x0238AADC -> 0x0237E5EC, 113 code '
             'references in each build, e.g. the function at 0x00762AF0 -> 0x00842570 begins mov ecx,[0238AADCh] -> mov ecx,[0237E5ECh]); the '
             'words beside it are the same kinds in both dumps (dlmalloc\'s state 0x022E8BE0 -> 0x022E8C60 at -0x1C and -4, the count 2 at -8, '
             'a heap pointer at +0), and no code names the word itself in either. The chain after it is heap objects\', unseen in the images. '
             'Harmless either way: config.cpp reads these keys only into its Config line\'s "aim=set" and the F3 finder saves them; aim.cpp '
             'finds and proves its own look angles and never writes through these.')
_SHOOT_BASE = ('Settled 2026-12-11: the base moves with its static neighbours as mapped, and config.cpp asks for no shoot_* key, so nothing reads '
               'it in either build.')
_AIM_ROW = ('Settled 2026-12-11 as unchanged, by all the images can say: the look-angle row is a heap object the mod finds at run time '
            '(aim.cpp\'s search, the 2026-11-04 memory scan), and no instruction of either build names its layout: the 19 places in the old '
            'code that touch floats at +0xCC and +0xD8 of one register (the ini chain\'s yaw and pitch) are constructors zeroing runs of '
            'fields (e.g. 0x011F951B-0x011F956B, 0x00F4AF16-0x00F4AF46), and the verifiers\' search for 0x40-stride loops over +0xC/+0x18 '
            'found none. Safe on any build all the same: aim.cpp writes a candidate only once its slot test (aimrules.h SlotWords: a '
            'pointer\'s shape, two zeros, the yaw, two zeros, the pitch) and its nudge proof (the game\'s own view moves with it) have passed; '
            'a layout the update had changed would bear nothing out and nothing would be written there.')
SETTLED = {
    ('release/settings/bf3vr.ini', 26, 'ini-pointer'): _CAMERA_BASE,
    ('release/settings/bf3vr.ini', 28, 'ini-pointer'): _CAMERA_BASE,
    ('release/settings/bf3vr.ini', 34, 'ini-pointer'): _CAMERA_BASE,
    ('release/settings/bf3vr.ini', 39, 'ini-pointer'): _AIM_BASE,
    ('release/settings/bf3vr.ini', 41, 'ini-pointer'): _AIM_BASE,
    ('release/settings/bf3vr.ini', 47, 'ini-pointer'): _SHOOT_BASE,
    ('release/settings/bf3vr.ini', 49, 'ini-pointer'): _SHOOT_BASE,
    ('release/settings/bf3vr.ini', 51, 'ini-pointer'): _SHOOT_BASE,
    ('release/settings/bf3vr.ini', 53, 'ini-pointer'): _SHOOT_BASE,
    ('src/aim.cpp', 524, 'struct-offset'): _AIM_ROW,
    ('src/aimrules.h', 96, 'struct-size'): _AIM_ROW,
    ('src/aimrules.h', 437, 'struct-offset'): _AIM_ROW,
}


def settle(entries):
    """The by-hand settlements above, into the entries they name."""
    for e in entries:
        why = SETTLED.get((e.get('file'), e.get('line'), e.get('kind')))
        if why:
            e['settled'] = why
    return entries


def main(argv=None):
    ap = argparse.ArgumentParser()
    ap.add_argument('--one', help='map one address (VA, or an offset with --rva) and print every method\'s answer')
    ap.add_argument('--rva', action='store_true')
    ap.add_argument('--out', default=os.path.join(ROOT, 'build', 'port'))
    ap.add_argument('--sample', type=int, help='compare N functions at random, whole (the struct offsets\' evidence), and stop')
    args = ap.parse_args(argv)
    t0 = time.time()
    old, new = Image(OLD_PATH), Image(NEW_PATH)
    M = Mapper(old, new, log=lambda *a: print(*a, file=sys.stderr))
    if args.sample:
        st, disp, other = sample_functions(M, args.sample)
        print(st)
        for x in disp + other:
            print('  ' + x)
        return 0
    if args.one:
        va = int(args.one, 16) + (BASE if args.rva else 0)
        r = M.map(va)
        print('%08X %s -> %s %s by %s' % (va, r['kind'], hexs(r['new']), r['confidence'], r['methods']))
        print('evidence: ' + r['evidence'])
        for (m, v, e) in r['answers']:
            print('  answer %-14s %s  %s' % (m, hexs(v), e))
        for n in r['notes']:
            print('  note ' + n)
        return 0
    entries = settle(run_all(M))
    os.makedirs(args.out, exist_ok=True)
    write_outputs(M, entries, args.out)
    print('done in %.0f s: %d entries' % (time.time() - t0, len(entries)), file=sys.stderr)
    return 0


def address_entries(M):
    """One entry for each address named in src (a VA, or an offset from the image base), every place it is named in its uses. Two passes: the
    second maps again what the first left below HIGH, with every function the first pass placed known (their calls placed through them)."""
    lits = scan_literals()
    by_va, not_addr = {}, {}
    for l in lits:
        base, va, why = classify_literal(l)
        if base is None:
            not_addr.setdefault((l['value'], why), []).append(l)
            continue
        by_va.setdefault(va, []).append((base, l))
    for va in sorted(by_va):
        M.map(va)
    for va in sorted(by_va):
        if M.map(va)['confidence'] != 'HIGH':
            for k in [k for k in M.memo if k[0] == 'map' and k[1] == va]:
                del M.memo[k]
    out = []
    for va in sorted(by_va):
        uses = by_va[va]
        rank = {'code': 0, 'string': 1, 'comment': 2}
        uses.sort(key=lambda u: (rank[u[1]['where']], u[1]['file'], u[1]['line']))
        base, l0 = uses[0]
        r = M.map(va)
        kind = r['kind']
        bases = sorted(set(b for b, l in uses))
        e = {'kind': kind, 'file': l0['file'], 'line': l0['line'], 'where': l0['where'], 'use': _use_of(l0, None),
             'base': '+'.join(bases), 'old': va, 'new': r['new'], 'methods': r['methods'], 'confidence': r['confidence'],
             'evidence': r['evidence'], 'status': 'mapped' if r['new'] is not None else 'unmapped',
             'uses': ['%s:%d (%s%s)' % (l['file'], l['line'], l['where'], ', offset %s' % l['literal'] if b == 'rva' else '') for b, l in uses]}
        if 'rva' in bases:
            e['old_rva'] = hexs(va - BASE)
            e['new_rva'] = hexs(r['new'] - BASE) if r['new'] is not None else None
        if r['notes'] and r['new'] is not None:
            e['notes'] = '; '.join(r['notes'])[:400]
        out.append(e)
    na = []
    for (v, why), ls in sorted(not_addr.items(), key=lambda kv: (kv[1][0]['file'], kv[1][0]['line'])):
        l0 = ls[0]
        e = {'kind': 'literal', 'file': l0['file'], 'line': l0['line'], 'where': l0['where'], 'use': _use_of(l0, None), 'base': None,
             'old': v, 'new': v, 'methods': 'by hand', 'confidence': 'HIGH', 'evidence': why, 'status': 'not-an-address',
             'uses': ['%s:%d (%s)' % (l['file'], l['line'], l['where']) for l in ls]}
        mv = re.search(r'\(new value (0x[0-9A-Fa-f]+)', why)
        if mv:
            # a value of the image's layout that the new build changes (the section table, read by hand)
            e.update(new=int(mv.group(1), 16), methods='by hand' if 'by hand' in why else 'headers', status='changed-offset')
        na.append(e)
    return out, na


# What the mod does with each bf3vr.ini pointer key (config.cpp's ReadPointer calls).
INI_READ = [
    (r'^shoot_base', 'never read: config.cpp asks for no shoot_* key (left in the shipped ini from an old build)'),
    (r'^(base\d*|cull_base)$', 'read at start (config.cpp:395, 424) into the camera pointers; the chain runs through what the allocator\'s word '
                              'held in one run, so the mod\'s finder has to find it again in the new build'),
    (r'^(yaw|pitch)_base$', 'read at start (config.cpp:404-405); the F3 angle finder (finder.cpp) finds and saves these again in any build'),
    (r'^game_camera_base$', 'read at start (config.cpp:401; the same value is the default text and aim.gameCamera\'s fallback in config.cpp)'),
]


def ini_entries(M):
    out = []
    for p in ini_pointers():
        va = BASE + p['rva']
        r = M.map(va)
        read = next((w for (pat, w) in INI_READ if re.search(pat, p['key'])), None)
        out.append({'kind': 'ini-pointer', 'file': p['file'], 'line': p['line'], 'where': 'settings',
                    'use': '[%s] %s (then +%s)' % (p['section'], p['key'], ', +'.join('0x%X' % o for o in p['offsets'])), 'base': 'rva',
                    'old': va, 'new': r['new'], 'old_rva': hexs(p['rva']), 'new_rva': hexs(r['new'] - BASE) if r['new'] is not None else None,
                    'offsets': ['0x%X' % o for o in p['offsets']], 'methods': r['methods'], 'confidence': r['confidence'], 'evidence': r['evidence'],
                    'status': 'mapped' if r['new'] is not None else 'unmapped', 'read': read})
    return out


def run_all(M, struct_fn=None):
    t = time.time()
    addrs, na = address_entries(M)
    print('addresses: %d (%.0f s)' % (len(addrs), time.time() - t), file=sys.stderr)
    checks = [run_bytes(M, c) for c in byte_checks()]
    print('byte checks: %d (%.0f s)' % (len(checks), time.time() - t), file=sys.stderr)
    hashes = [run_hash(M, h) for h in hash_rows()]
    print('hash rows: %d (%.0f s)' % (len(hashes), time.time() - t), file=sys.stderr)
    words = [run_word(M, w) for w in word_rows()]
    print('word rows: %d (%.0f s)' % (len(words), time.time() - t), file=sys.stderr)
    inis = ini_entries(M)
    structs = (struct_fn or struct_entries)(M)
    print('struct offsets: %d (%.0f s)' % (len(structs), time.time() - t), file=sys.stderr)
    entries = addrs + checks + hashes + words + inis + structs + na
    for i, e in enumerate(entries):
        e['index'] = i
    return entries


STRUCT_KINDS = ('struct-offset', 'struct-size', 'byte-pattern', 'code-offset', 'enum', 'ray-flags', 'value', 'mod-own', 'pe')
ORDER = ['index', 'file', 'line', 'where', 'use', 'kind', 'base', 'old', 'new', 'old_rva', 'new_rva', 'methods', 'confidence', 'evidence', 'status']


def to_json(e):
    o = {}
    for k in ORDER:
        if k in e:
            v = e[k]
            if k in ('old', 'new') and isinstance(v, int) and e.get('kind') not in ('literal',) + STRUCT_KINDS:
                v = hexs(v)
            elif k in ('old', 'new') and isinstance(v, int):
                v = '0x%X' % v
            o[k] = v
    for k, v in e.items():
        if k not in o and k not in ('map',):
            o[k] = v
    return o


def write_outputs(M, entries, out):
    js = [to_json(e) for e in entries]
    with open(os.path.join(out, 'map_1210.json'), 'w', encoding='utf-8', newline='\n') as f:
        json.dump(js, f, indent=1)
        f.write('\n')
    with open(os.path.join(out, 'inventory.md'), 'w', encoding='utf-8', newline='\n') as f:
        f.write(inventory_md(M, js))


if __name__ == "__main__":
    sys.exit(main())
