#pragma once
// The seat the player sits in, if any: which vehicle (its type by its vtable's name, its name as its data has it) and which of its entries (the mounted
// gun's design, docs/research/mounted_gun.md 4.1; src/mountgun.h tells the gun from it). Written as poseread.h is: pure, memory read through the caller's
// reader (input.cpp's guarded one through src/mountseat.cpp; a made-up image in tools/mountguntest.cpp), heap objects and the image only, every object
// checked by its vtable before its fields are read, nothing the game mapped from the graphics card (AMD-safe).
//
// From the local player (god.cpp's chain, read every frame for god mode and the stance: [[[bf3.exe+0x1F80B58]+0x30]+0xBC]): the controllable it is
// attached to, its entry index, the controllable's type and its data's name. MEASURED in Uprising's run of 2026-12-02 (R3: build\survey\up1202\R3_*.txt,
// build\handover\UPRISING_RUN_2026-12-02.md Part 4; the Humvee's gunner seat and Going Hunting's opening seat):
//   +0x3D0 the attached controllable: 0 on foot, the vehicle seated (a ClientVehicleEntity, vtable 0x02148040, the Humvee's and the jet's alike);
//   +0x3D4 the entry index: 0 on foot, 1 in the Humvee's gunner seat (and the jet's rear seat);
//   +0x3D8 the controlled controllable: the soldier on foot, but the VEHICLE in both seats R3 measured (the same pointer as +0x3D0): what god.cpp, the
//          stance reader and the look's search take for the soldier is the vehicle there (the plain fixes: src/mountseat.cpp's InVehicle, read by aim.cpp
//          and input.cpp, only where it is so and only in a seat weapon.txt "seatfix" covers: the Humvee's by default). A seat where the player keeps his own gun (Rock and a Hard Place's
//          ride: the look angles found there by walking +0x3D8 on 2026-10-31, the M416 held seated) has its soldier there still, though +0x3D0 may hold
//          the vehicle: the reader says so (Seat::controls false) and such a seat stays as on foot for the look and the stance (the review of
//          lane-mount50-1202, its first and sixth findings);
//   the vehicle's +0x14 its VehicleEntityData (vtable 0x021BDEA8); the data's Mesh +0x170 an asset whose name is at its +0x8 (a pointer to the
//          characters: "vehicles/f18_sp03/f16_sp_ride_Mesh" on the jet), its NameSid +0x1A0 a pointer to characters (null on the jet).
//   The game's getters bear the three places out: 8B 81 D0 03 00 00 C3 (mov eax, [ecx+3D0h]; ret) at 0x00812E00, 8B 81 D4 03 00 00 C3 at 0x00812D90
//          and 8B 81 D8 03 00 00 C3 at 0x00812D80 (ClientPlayer's own trio; checked again offline in build\bf3_mem.exe by tools/mountguntest.cpp g8).
// Prove refuses at the first unmeasured seat row before reading anything of the game, and a row not borne out by the game's own code turns the reader off
// for the run with one log line (src/mountseat.cpp): the seats are then as they were. The vehicle's name is read only once its rows are measured (they
// are: measured on the jet); a vehicle's seat whose name can't be read is still a vehicle's seat, never a gun's by its name.

#include <cstddef>
#include <cstdint>
#include <cstring>

#include "gamebuild.h"
#include "poseread.h"  // (its pattern match, word read and type name: the same proofs)

namespace seatread {

// The local player, as god.cpp reads it (measured long ago: god mode and the stance read it every frame).
constexpr gamebuild::Rva kClientGameContext = 0x1F80B58;  // bf3.exe's image base taken off (the build the mod was made for's: gamebuild.h)
constexpr uint32_t kPlayerManager = 0x30, kLocalPlayer = 0xBC, kPlayerSoldier = 0x3D8;

// One place in the game's memory the reader needs: measured or not, and where it must come from.
struct Offset {
    const char* name;
    const char* from;
    bool measured;
    uint32_t value;
};
// One piece of the game's code that bears a place out (its bytes at its address, the image base taken off: both as the build the mod was made for
// has them, the running build's own by gamebuild.h when it's proved).
struct Code {
    const char* name;
    const char* from;
    bool measured;
    uint32_t at;
    const char* bytes;  // poseread::Matches' pattern
};
struct Text {
    const char* name;
    const char* from;
    bool measured;
    const char* value;
};

constexpr int kCodeMost = 4;
struct Layout {
    Offset attached;     // ClientPlayer: the controllable it is attached to (a vehicle while seated; 0 on foot)
    Offset entry;        // ClientPlayer: its entry index in that controllable (an int)
    Offset controlled;   // ClientPlayer: the controllable it controls (the soldier on foot; the vehicle in the seats R3 measured; the soldier still in a
                         // seat where the player keeps his own gun)
    Text vehicleType;    // the attached controllable's type name when it's a vehicle (its vtable's getType)
    Offset data;         // the vehicle: its data
    Text dataType;       // the data's type name
    Offset nameVia;      // the data: the asset whose name is read (0 and unmeasured: the name at the data itself)
    Offset name;         // ... its name (a pointer to the characters if nameIsPointer, else the characters there)
    bool nameIsPointer;
    Offset sid;          // the data: its NameSid (a pointer to the characters, or null), read for the log beside the name
    Code code[kCodeMost];
    int codeCount;
};

// The game's layout, as Uprising's run measured it (R3, 2026-12-02; above).
inline constexpr Layout kLayout = {
    {"the player's attached controllable (ClientPlayer +0x3D0)",
     "R3 (2026-12-02): 0 on foot, the vehicle in the Humvee's gunner seat and the jet's (R3_onfoot_0831.txt, R3_seated_0836.txt, R3_jetseat_0903.txt)", true,
     0x3D0},
    {"the player's entry index in it (ClientPlayer +0x3D4)", "R3 (2026-12-02): 0 on foot, 1 in the Humvee's gunner seat and the jet's rear seat", true, 0x3D4},
    {"the player's controlled controllable (ClientPlayer +0x3D8)",
     "R3 (2026-12-02): the soldier on foot (god.cpp's pointer), the vehicle in the Humvee's gunner seat and the jet's (R3_seated_0836.txt, R3_jetseat_0903.txt)",
     true, 0x3D8},
    {"the vehicle's type name", "R3 (2026-12-02): the vtable 0x02148040's getType, the Humvee's and the jet's (R3_jet_types_0903.txt)", true,
     "ClientVehicleEntity"},
    {"the vehicle's data (+0x14)", "R3 (2026-12-02): fields.ps1 on the vehicle (R3_vehicle_DE90B4C0.txt, R3_jet_types_0903.txt)", true, 0x14},
    {"the vehicle data's type name", "R3 (2026-12-02): the vtable 0x021BDEA8's getType", true, "VehicleEntityData"},
    {"the vehicle data's mesh (+0x170)", "R3 (2026-12-02): VehicleEntityData's reflection fields (fields.ps1 -Address 02434AF8): Mesh +0x170", true, 0x170},
    {"the mesh's name (+0x8)", "R3 (2026-12-02): \"vehicles/f18_sp03/f16_sp_ride_Mesh\" on the jet (strptrs.ps1)", true, 0x8},
    true,
    {"the vehicle data's NameSid (+0x1A0)", "R3 (2026-12-02): VehicleEntityData's reflection fields: NameSid +0x1A0 (null on the jet)", true, 0x1A0},
    {{"the code that reads the attached controllable", "R3 (2026-12-02): findcode.ps1 on build\\bf3_mem.exe: 8B 81 D0 03 00 00 C3 at 0x00812E00 (and 0x007C2590)",
      true, 0x412E00, "8B 81 D0 03 00 00 C3"},
     {"the code that reads the entry index", "R3 (2026-12-02): 8B 81 D4 03 00 00 C3 at 0x00812D90 (and 0x00FDBCF0)", true, 0x412D90,
      "8B 81 D4 03 00 00 C3"},
     {"the code that reads the controlled controllable", "R3 (2026-12-02): 8B 81 D8 03 00 00 C3 at 0x00812D80, beside the two (mountguntest g8)", true,
      0x412D80, "8B 81 D8 03 00 00 C3"}},
    3,
};

// The first of the seat's own rows not measured (its name and where it must come from); nullptr: all measured. The name's rows aren't among them: a
// layout without them reads seats with no names (NameRows).
inline const char* FirstUnmeasured(const Layout& l, const char** from = nullptr) {
    const auto said = [&](const char* name, const char* where) {
        if (from)
            *from = where;
        return name;
    };
    if (!l.attached.measured)
        return said(l.attached.name, l.attached.from);
    if (!l.entry.measured)
        return said(l.entry.name, l.entry.from);
    if (!l.controlled.measured)
        return said(l.controlled.name, l.controlled.from);
    if (!l.vehicleType.measured || !l.vehicleType.value)
        return said(l.vehicleType.name, l.vehicleType.from);
    if (l.codeCount < 1)
        return said("the code that bears the places out", "R3: findcode.ps1");
    for (int i = 0; i < l.codeCount && i < kCodeMost; ++i)
        if (!l.code[i].measured || !l.code[i].bytes)
            return said(l.code[i].name, l.code[i].from);
    return nullptr;
}
// Whether the vehicle's name is read: its data, the data's type, and the name (through the asset when nameVia is measured) all measured.
inline bool NameRows(const Layout& l) {
    return l.data.measured && l.dataType.measured && l.dataType.value && l.name.measured;
}

// ------------------------------------------------------------------ the proofs ------------------------------------------------------------------

struct Proofs {
    bool ok = false;
    const char* failed = nullptr;  // the first row not measured, or not borne out
    const char* from = nullptr;    // ... where it must come from
    uint32_t at = 0;               // ... where its code was looked for (a code row)
    bool unmeasured = false;       // ... it isn't measured yet (as against measured and not borne out)
};

// Every seat row measured, then each code row's bytes where it says (one not as the layout has it: another bf3.exe, the reader off for the run).
template <class Reader>
Proofs Prove(const Reader& read, uint32_t base, const Layout& l) {
    Proofs p;
    if (const char* missing = FirstUnmeasured(l, &p.from)) {
        p.failed = missing;
        p.unmeasured = true;
        return p;
    }
    for (int i = 0; i < l.codeCount && i < kCodeMost; ++i) {
        // (At the running build's own place, with its own bytes: none in a build the mod has no table for.)
        const uint32_t at = base + gamebuild::MapRva(gamebuild::Current(), l.code[i].at);
        const char* bytes = gamebuild::Pattern(l.code[i].at + gamebuild::kImageBase, l.code[i].bytes);
        if (!bytes || !poseread::Matches(read, at, bytes)) {
            p.failed = l.code[i].name;
            p.from = l.code[i].from;
            p.at = at;
            return p;
        }
    }
    p.ok = true;
    return p;
}

// ------------------------------------------------------------------ a frame's read ------------------------------------------------------------------

enum class Miss : uint8_t {
    kNone,
    kNoPlayer,    // no local player (a menu, a load)
    kEntry,       // in a vehicle, its entry index not one (0 to 15): a vehicle's seat, no entry
    kNotVehicle,  // attached to something not readable
    kData,        // the vehicle's data isn't of the layout's type, or not readable: a vehicle's seat, no name
    kName,        // its name not readable or not a name: a vehicle's seat, no name
};
inline const char* MissName(Miss m) {
    switch (m) {
    case Miss::kNone: return "read";
    case Miss::kNoPlayer: return "no local player";
    case Miss::kEntry: return "the entry index isn't one";
    case Miss::kNotVehicle: return "the attached controllable not readable";
    case Miss::kData: return "the vehicle's data isn't of the layout's type";
    case Miss::kName: return "the vehicle's name isn't readable";
    }
    return "?";
}

// The type names already looked up, by vtable (a few reads a frame instead of a dozen): what a vtable was found to be named, yes or no.
struct TypeCache {
    static constexpr int kMost = 8;
    uint32_t vtable[kMost] = {};
    bool named[kMost] = {};
    const char* want[kMost] = {};
    int next = 0;
};
template <class Reader>
bool Named(const Reader& read, TypeCache& cache, uint32_t vtable, const char* want) {
    for (int i = 0; i < TypeCache::kMost; ++i)
        if (cache.vtable[i] == vtable && cache.want[i] == want && vtable)
            return cache.named[i];
    const bool named = poseread::TypeNamed(read, vtable, want);
    const int i = cache.next;
    cache.vtable[i] = vtable, cache.named[i] = named, cache.want[i] = want;
    cache.next = (cache.next + 1) % TypeCache::kMost;
    return named;
}

struct Seat {
    bool ok = false;      // read: vehicle says whether the player sits in one
    Miss miss = Miss::kNoPlayer;  // why not read, or (read) what of the seat wasn't: its entry, its name
    bool vehicle = false;
    // In a vehicle's seat: the controllable the player controls (+0x3D8) is that vehicle, as in both seats R3 measured (the Humvee's gunner seat, the
    // jet's): what the game's code and the mod read as "the soldier" is the vehicle there. False: the player still controls his own soldier (a ride with
    // his own gun), or +0x3D8 not read.
    bool controls = false;
    bool named = false;   // the vehicle's name read (name)
    uint32_t player = 0, controllable = 0, controlled = 0, data = 0;
    int entry = -1;       // -1: not one
    char name[64] = {};
    char sid[64] = {};    // its NameSid, if it has one (for the log)
};

// Characters at an address: printable, ended within the room (a shorter read near the end of a mapped piece). False: not a name.
template <class Reader>
bool ReadName(const Reader& read, uint32_t text, char (&out)[64]) {
    char name[sizeof(out)] = {};
    if (!text || (!read(text, name, sizeof(name) - 1) && !read(text, name, 16)))
        return false;
    size_t n = 0;
    while (n < sizeof(name) - 1 && name[n] >= 0x20 && name[n] < 0x7F)
        ++n;
    if (n == 0 || (n < sizeof(name) - 1 && name[n] != 0))
        return false;
    std::memcpy(out, name, n);
    out[n] = 0;
    return true;
}

// One frame's read (with the layout's every seat row measured and proved: Prove first). On foot (attached to nothing, or to something not of the
// vehicle's type) is a read: ok, vehicle false. A vehicle's seat is a read, vehicle true, whatever of its entry and name could be read (entry -1: none;
// named false: none, miss saying why).
template <class Reader>
Seat Read(const Reader& read, uint32_t base, const Layout& l, TypeCache& cache) {
    Seat s;
    bool got = false;
    const uint32_t context = poseread::Word(read, base + kClientGameContext, &got);
    const uint32_t manager = got && context ? poseread::Word(read, context + kPlayerManager, &got) : 0;
    const uint32_t player = got && manager ? poseread::Word(read, manager + kLocalPlayer, &got) : 0;
    if (!got || !player)
        return s;
    s.player = player;
    const uint32_t attached = poseread::Word(read, player + l.attached.value, &got);
    if (!got) {
        s.miss = Miss::kNoPlayer;
        return s;
    }
    const uint32_t entry = poseread::Word(read, player + l.entry.value, &got);
    const bool entryRead = got;
    const uint32_t controlled = poseread::Word(read, player + l.controlled.value, &got);
    s.controlled = got ? controlled : 0;
    const bool controlledRead = got;
    if (!attached) {
        s.ok = true;
        s.miss = Miss::kNone;
        return s;
    }
    const uint32_t vtable = poseread::Word(read, attached, &got);
    if (!got) {
        s.miss = Miss::kNotVehicle;
        return s;
    }
    if (!Named(read, cache, vtable, l.vehicleType.value)) {
        // (attached to the soldier itself, or anything else: no vehicle's seat)
        s.ok = true;
        s.miss = Miss::kNone;
        return s;
    }
    s.ok = true;
    s.vehicle = true;
    s.controllable = attached;
    s.controls = controlledRead && controlled == attached;
    s.miss = Miss::kNone;
    if (!entryRead || entry > 15) {
        s.miss = Miss::kEntry;
        return s;
    }
    s.entry = static_cast<int>(entry);
    if (!NameRows(l))
        return s;
    const uint32_t data = poseread::Word(read, attached + l.data.value, &got);
    if (!got || !data || !Named(read, cache, poseread::Word(read, data), l.dataType.value)) {
        s.miss = Miss::kData;
        return s;
    }
    s.data = data;
    // Its NameSid beside it, for the log (null on the jet: none).
    if (l.sid.measured)
        if (const uint32_t sid = poseread::Word(read, data + l.sid.value, &got); got && sid)
            if (!ReadName(read, sid, s.sid))
                s.sid[0] = 0;
    uint32_t holder = data;
    if (l.nameVia.measured && l.nameVia.value) {
        holder = poseread::Word(read, data + l.nameVia.value, &got);
        if (!got || !holder) {
            s.miss = Miss::kName;
            return s;
        }
    }
    uint32_t text = holder + l.name.value;
    if (l.nameIsPointer) {
        text = poseread::Word(read, holder + l.name.value, &got);
        if (!got || !text) {
            s.miss = Miss::kName;
            return s;
        }
    }
    if (!ReadName(read, text, s.name)) {
        s.name[0] = 0;
        s.miss = Miss::kName;
        return s;
    }
    s.named = true;
    return s;
}

// The player sits in a vehicle's seat and controls that vehicle (his +0x3D8, the soldier's place, is the vehicle: R3's measured seats) as a frame's read
// has it: the plain fixes' one question (no look search's nudges there, the stance never read from the vehicle at the soldier's place). A seat where he
// still controls his own soldier is no such seat: the look and the stance are read there as on foot, as before.
inline bool InVehicle(const Seat& s) { return s.ok && s.vehicle && s.controls; }

}  // namespace seatread
