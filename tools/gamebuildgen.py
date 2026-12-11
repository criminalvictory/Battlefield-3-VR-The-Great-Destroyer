#!/usr/bin/env python3
# gamebuildgen.py: writes a bf3.exe build's table for src/gamebuild.h from tools\portmap.py's map of it (build\port\map_<date>.json).
#
# Every value of the game's the mod's source names is written as bf3.exe 1.6.0.0 had it when it was read (build\bf3_mem.exe, the PE stamp
# 0x511C9356), and stays so: it is the key. A later build's table says, for each key, what that build has instead: its addresses, the bytes its
# code has where the mod checks bytes, its functions' FNV-1a 64 hashes, the words the mod checks, bf3vr.ini's pointer bases. Only what
# tools\portmap.py found and the checks bore out goes in (status mapped or changed-offset, confidence HIGH or MEDIUM); anything else is left
# out, so the mod's own check of that place fails on that build and its feature stays off there (src/gamebuild.h).
#
#   python -I tools\gamebuildgen.py                                         build\port\map_1210.json -> src\gamebuild1210.h (namespace u1210)
#   python -I tools\gamebuildgen.py --map build\port\map_X.json --out src\gamebuildX.h --ns uX --title "..."
#
# The struct offsets in the map aren't written: none changed in the 2026-12-10 update (build\port\PORT_NOTES.md says what to do if one ever
# does).

import argparse
import json
import os
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))

ADDRESS_KINDS = {'function', 'code', 'vtable', 'global', 'typeinfo', 'typedata', 'field', 'const', 'string', 'import', 'bytes', 'fnv-hash', 'word'}
TAKEN = {'mapped', 'changed-offset'}
SURE = {'HIGH', 'MEDIUM'}


def shown(path):
    """A path as the worktree names it (as given when it's on another drive)."""
    try:
        return os.path.relpath(path, ROOT)
    except ValueError:
        return path


def hx(v, width=8):
    return '0x%0*X' % (width, v)


def text_bytes(text):
    """'8B 46 ?? 08' -> the tokens, upper case; ValueError on anything else."""
    tokens = text.split()
    for t in tokens:
        if t != '??' and (len(t) != 2 or any(c not in '0123456789ABCDEFabcdef' for c in t)):
            raise ValueError('not a byte: %r in %r' % (t, text))
    return [t.upper() for t in tokens]


def cstr(s):
    return '"' + s.replace('\\', '\\\\').replace('"', '\\"') + '"'


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--map', default=os.path.join(ROOT, 'build', 'port', 'map_1210.json'))
    ap.add_argument('--out', default=os.path.join(ROOT, 'src', 'gamebuild1210.h'))
    ap.add_argument('--ns', default='u1210')
    ap.add_argument('--title', default='the 2026-12-10 update (Steam build 27127625, PE stamp 0x6B073CB0, build\\bf3_mem_20261210_update.exe)')
    args = ap.parse_args()

    with open(args.map, encoding='utf-8') as f:
        entries = json.load(f)

    vas = {}        # old VA -> (new VA, kind, first use)
    bytes_rows = {}  # (old, old text) -> (new, new text, use)
    fnv_rows = {}   # (old, size, old fnv) -> (new, new fnv, use)
    word_rows = {}  # (old, old value) -> (new, size, new value, use)
    ini_rows = {}   # old rva -> new rva
    left_out = []
    for e in entries:
        kind, status, conf = e['kind'], e['status'], e['confidence']
        where = '%s:%d' % (e['file'], e['line'])
        if kind == 'ini-pointer':
            if status in TAKEN and conf in SURE:
                o, n = int(e['old_rva'], 16), int(e['new_rva'], 16)
                if ini_rows.setdefault(o, n) != n:
                    sys.exit('ini base %s maps two ways' % hx(o))
            else:
                left_out.append(e)
            continue
        if kind not in ADDRESS_KINDS:
            continue
        if status not in TAKEN or conf not in SURE:
            left_out.append(e)
            continue
        o, n = int(e['old'], 16), int(e['new'], 16)
        was = vas.get(o)
        if was and was[0] != n:
            sys.exit('%s maps to %s (%s) and %s (%s)' % (hx(o), hx(was[0]), was[2], hx(n), where))
        if not was:
            vas[o] = (n, kind, '%s %s' % (where, e['use'][:70]))
        if kind == 'bytes':
            ob, nb = text_bytes(e['old_bytes']), text_bytes(e['new_bytes'])
            if len(ob) != len(nb):
                sys.exit('%s: the old and new bytes differ in length' % where)
            key = (o, ' '.join(ob))
            row = (n, ' '.join(nb), where)
            if bytes_rows.setdefault(key, row)[:2] != row[:2]:
                sys.exit('%s: bytes at %s map two ways' % (where, hx(o)))
        elif kind == 'fnv-hash':
            key = (o, int(e['size']), int(e['old_fnv'], 16))
            row = (n, int(e['new_fnv'], 16), where)
            if fnv_rows.setdefault(key, row)[:2] != row[:2]:
                sys.exit('%s: the hash at %s maps two ways' % (where, hx(o)))
        elif kind == 'word':
            key = (o, int(e['old_value'], 16))
            row = (n, int(e['size']), int(e['new_value'], 16), where)
            if word_rows.setdefault(key, row)[:3] != row[:3]:
                sys.exit('%s: the word at %s maps two ways' % (where, hx(o)))

    out = []
    w = out.append
    w('// %s\'s values of everything src/gamebuild.h keys by the original build\'s (bf3.exe 1.6.0.0 as first read, the PE stamp 0x511C9356).' % args.title)
    w('// Generated by tools\\gamebuildgen.py from %s (tools\\portmap.py\'s map; build\\port\\PORT_NOTES.md says how it was made).' %
      shown(args.map).replace('/', '\\'))
    w('// Do not edit by hand: change the map and run the generator again. Included by src/gamebuild.h only.')
    w('#pragma once')
    w('')
    w('namespace gamebuild::%s {' % args.ns)
    w('')
    w('// Addresses (VAs; the image is loaded at 0x00400000 in both builds and never relocated), sorted by the original build\'s: %d.' % len(vas))
    w('inline constexpr VaRow kVa[] = {')
    for o in sorted(vas):
        n, kind, use = vas[o]
        w('    {%s, %s},  // %s %s' % (hx(o), hx(n), kind, use.replace('\n', ' ')))
    w('};')
    w('')
    w('// The bytes of the code (and data) the mod checks before it hooks, calls or reads: the original build\'s at its address, this build\'s at')
    w('// its own ("??" any byte). %d rows.' % len(bytes_rows))
    w('inline constexpr BytesRow kBytes[] = {')
    for (o, ob) in sorted(bytes_rows):
        n, nb, where = bytes_rows[(o, ob)]
        w('    {%s, %s, %s,' % (hx(o), hx(n), cstr(ob)))
        w('     %s},  // %s' % (cstr(nb), where))
    w('};')
    w('')
    w('// FNV-1a 64 of whole functions (size bytes from the address), as the original build\'s and as this build\'s. %d rows.' % len(fnv_rows))
    w('inline constexpr FnvRow kFnv[] = {')
    for (o, size, of) in sorted(fnv_rows):
        n, nf, where = fnv_rows[(o, size, of)]
        w('    {%s, %s, %d, 0x%016XULL, 0x%016XULL},  // %s' % (hx(o), hx(n), size, of, nf, where))
    w('};')
    w('')
    w('// Words the mod checks (vtable slots, class ids, field records, constants): at the original build\'s address with its value, at this')
    w('// build\'s with its own. %d rows.' % len(word_rows))
    w('inline constexpr WordRow kWords[] = {')
    for (o, ov) in sorted(word_rows):
        n, size, nv, where = word_rows[(o, ov)]
        w('    {%s, %s, %d, %s, %s},  // %s' % (hx(o), hx(n), size, hx(ov), hx(nv), where))
    w('};')
    w('')
    w('// bf3vr.ini\'s pointer bases (offsets from the image base) as shipped for the original build, and where this build has the same place.')
    w('// What follows each base (the chain of offsets through the game\'s heap) is the same game code\'s in both builds, but only the game can')
    w('// bear it out: build\\port\\PORT_NOTES.md.')
    w('inline constexpr IniRow kIni[] = {')
    for o in sorted(ini_rows):
        w('    {%s, %s},' % (hx(o), hx(ini_rows[o])))
    w('};')
    w('')
    w('}  // namespace gamebuild::%s' % args.ns)
    w('')
    text = '\n'.join(out)
    with open(args.out, 'w', encoding='utf-8', newline='\n') as f:
        f.write(text)
    print('%s: %d addresses, %d byte rows, %d hashes, %d words, %d ini bases; %d entries left out (below MEDIUM or not mapped)' %
          (shown(args.out), len(vas), len(bytes_rows), len(fnv_rows), len(word_rows), len(ini_rows), len(left_out)))
    for e in left_out:
        print('  left out: #%d %s:%d %s %s %s' % (e['index'], e['file'], e['line'], e['kind'], e['status'], e['confidence']))


if __name__ == '__main__':
    main()
