// The knife in the hand (src/knifehand.h, header only, as skin.cpp and hands.cpp run it; src/kniferows.h's hold row and slash path; src/handpose.cpp's
// mirror), without the game:
//   D1  the draws as Uprising's run measured them (2026-12-02: the knife 4380 from 0, its depth 6000 from 6300, the tags 1620 from 4380, their chain 300
//       from 6000) and kniferows.h's knife mesh; the machete's as Comrades' draw scan measured them (2026-12-09: 3990 from 0, its depth 3990 from 3990,
//       its frame bone 0), marked the machete's; DrawOf finds each and nothing else (the gloves, the M67, a base vertex)
//   D2  the gloves' numbers: the wrist 37 the left's 0 mirrored and the depth pass's entry 17; the palm 32 the left's 1, the hold's anchor; the palm's
//       middle skin.cpp's own; the knife's grip's middle the middle of kniferows.h's grip
//   M1  the matrices: compose, invert, refused singular and not finite; Rel back to the bone; only a rigid bone taken for the knife's frame (a part the
//       game hides, scaled to 1e-4, stays hidden: drawn as the game draws it)
//   M2  the right hand: a knife the game's hand holds (its palm P, the knife P * H) drawn at a glove: the knife at hand * H, every bone of a draw moved
//       as one (their distances kept), the hold whatever the game's arm does (a slash's sweep and turn leave it where the hand is)
//   M3  the left hand: a proper turn (determinant +1), the mirror image of the right hand's (the gloves' mirror S of the right's drawn with the knife's mesh
//       mirrored in its own flat plane, z), the tip the right's tip mirrored, the edge (+x) on the mirrored side, the faces as they were
//   M4  the hand's table (each of 23-44 on the palm, the palm's own the identity) and the knife: the palm's middle at the same place on the knife in the
//       game, the right glove and the left glove (handpose::RightToLeft: the left palm the identity too); the glove's palm at the glove's own place
//       whatever the game's wrist does (on the old wrist anchor it turned with the game's wrist)
//   M5  one place a frame (knifehand::Keep): a hold moving 3 mm and 2 degrees a frame, each frame drawn as the game does (each view's depth pass before
//       its colour pass, the colour pass pairing anew): every draw of a frame by the one pair of the frame before, the glove's fingers by that same
//       pair's hand; nothing before the first pair; a pair lasting 2 frames, then none
//   G1  the gate: on by default (knifehand::kDefault, the shipped row approved: the knife in the right hand) and off with "knifehand 0"; each refusal in
//       its order (not up, the machete's draws, "knifehand 1" unmeasured or not approved,
//       the hands off, a scripted moment, free hands with a gun, bare arms, the hand not seen, the game's hand not read); the test on without the hold;
//       the hand: the right by default, the hip's left, "test left" (the test only); the words said; the knife going away (the game's weapon another
//       already, its put-away still drawn): kept in last frame's hand, the right or the left, till a gun is drawn or the knife no longer pairs, frame by
//       frame through a switch
//   G2  free hands put to sleep for the knife (knifehand::TakesHands): never with "knifehand 0" nor for "knifehand 1" before its row is ready; by default
//       (the row ready) and with the test, only the knife up, its draws measured and pairing, no gun drawn in 2 frames, the hands on, no scripted moment,
//       gloves
//   G3  the knife's draws drawn nowhere (knifehand::Hide): coming (a gun still drawn, free hands holding one, its first pair) and going (its put-away
//       after a gun came, while it pairs); never with "knifehand 0", "knifehand 1" not ready, the hands off, a scripted moment, bare arms, a hand unseen,
//       or with the knife in the hand; the wait for a first pair limited (kFirstPairFrames: past it as the game draws it, WaitOver said), the going case
//       not
//   G4  a gun to the knife frame by frame (the second session's switch films): the old way left the game's knife at the view for the 30 frames free
//       hands stay awake after the gun's last draw; now not one frame at the view, the knife in the hand 3 frames after the gun's last draw
//   G5  the knife to a gun frame by frame: the knife in the hand through its put-away till the gun comes, then its last draws drawn nowhere; never both
//   G6  the wait for a first pair frame by frame (NoteShown, UnpairedFrames as skin.cpp and hands.cpp run them): paired from its first frame, in either
//       view or late, never at the view; never paired, hidden 11 frames then the game's own, said once, never hidden for as long as it's up; a few frames
//       unseen go on counting, put away and up again waits afresh
//   A1  the stand-in's left glove at the right one's mirror image across the head's middle (hands.cpp, the knife up with "knifehand" on): a proper pose,
//       the left palm the right palm mirrored
//   R1  kniferows.h's hold row and the gate agree in every state of the row ("knifehand 1" refuses it unmeasured, then unapproved), shipped approved by
//       the owner's look of 2026-12-02 (said who and when): the rows (the draws, the frame bone and the slash measured, the hand's row tied to the hold),
//       Missing() the hand's row while owed, then the swing's; the row's numbers: a proper turn, the palm's middle on the grip, palmOnKnife and tipInHand
//       as rel gives them, the slash its path's farthest
//   R2  kniferows.h's kSlashPath: 108 frames from the press, still for its first 5, the strike's two frames and the recovery's two near 12-15 cm, the
//       recovery's drift (the grip coming back, the turn growing to 24 degrees), back at rest by its last
//   R3  the second session's recording itself (build\survey\s2_knife_allrec14.bin from the working folder; SKIP, never passed, without it), frame-paired
//       by frame number: on the palm the idle within 0.1 mm, on the wrist bone 37 it sways (why the palm); the meter (Note) over it: the rest after 1 s,
//       kHold's within 0.5 mm and 0.2 degrees, the rest holding, the path seen and its farthest kHold's; the first slash's path kSlashPath's, frame for
//       frame; every frame drawn as the code draws it, right and left: the knife on each of the 22 fingers' bones as the game has it (the knife and the
//       fingers move together), the palm still at the glove
//   K1  the meter (weapon.txt "knifehold") on the palm: an idle hand at 72 Hz, the rest taken after 1 s with the hold's numbers; slashes whose knife moves
//       in the fingers as the game's does: the path measured, the rest holding; the run's pairing by milliseconds (the wrist of the frame before, 16% of
//       its pairs) through a slash: tens of centimetres apart; a knife the game hides (scaled to 1e-4 and moved 0.3 m), 1.3 s before the rest and 0.4 s
//       among the slashes: left out (counted), the rest the hold's, no hide's jump read as a move
//   S1  the wiring, read from src\skin.cpp, src\hands.cpp and src\input.cpp beside the build folder (the tree this was built from, else the working
//       folder's): the words and their defaults (on), the no-file reset; the knife's draws before the arms and held guns, the game's hand and palm read
//       from the gloves before they're moved, one place a frame on the palm (latched before the pairing, the fingers by the pair), drawn nowhere while
//       hidden or placeless, the knife's hand's gloves by DrawArms (never a gun's rig drawn lately), the player's own gun's draws drawn nowhere while the
//       knife is still in a hand (each guard after its check of the bones: another soldier's never), the wait for a first pair counted and fed to the
//       gate, SetHands' knifeHand and knifeHide; hands.cpp's free hands asleep for the knife, the stand-in's mirror, the gate after the
//       stand-in's left and before the right glove, last frame's hand into it, Hide, the right glove's knife branch, the bridge left out for the knife,
//       the gate's hold from kniferows.h, the left cuff unwidened on the knife's hand; input.cpp's first line naming the hold row and the mode
//   F1  the grip on the game's own meshes (the gloves' dump, the knife's from its files, the recording's idle hold; SKIP, never passed, without them:
//       each looked for in the working folder's build\, then in the build folder this program is in): the game's idle hold has the fingers' tips off
//       the handle (the thumb's 53 mm); made firmer (kniferows.h kGrip) every finger's middle and last segment on it within 1.5 mm, the first segments
//       no deeper than the game's own less 1 mm, the palm as it was; kGrip's before and after rows the numbers measured
//   F2  the firmer hand (knifehand::FirmHand): kGrip's turns as the fitting tool made them (tools/knifegrip.cpp), the palm, wrist and cuff as they
//       were, every bone rigid, the game's own table untouched (made afresh each frame), the bends modest
//   MA1 Dima's machete (Comrades, docs/research/knife.md section 9): kniferows.h's machete rows measured, approved by kMacheteApproval alone (the one
//       switch: no "machetehand" line follows it, 1 films it, 0 never), its rest a proper turn, the palm on its grip, its numbers as rel gives them, the
//       slash its path's farthest, the knife's own rest (the game's same animation)
//   MA2 kMacheteSlashPath: the knife's slash again, at rest by its last
//   MA3 the gate with the machete up: its switch off refused (in the knife's test too), nothing hidden, free hands never asleep for it; on: either hand,
//       free hands asleep, hidden while coming; going kept; the knife's gate as before; knifehand 0 neither
//   MA4 its hold as drawn: its draws at kMacheteHold's rest, its glove kMacheteHoldHand made firmer by kMacheteGrip as the fitting tool bends it, the
//       bends within the fit's bounds; the knife's glove as before
//   MA5 the machete's recording (build\survey\Machete_idle_slash.bin; SKIP without it): every machete frame paired; the rows its idle hold and its first
//       slash, frame for frame; drawn on the game's own palm within a few mm at idle, right and left (a proper turn, the mirror image)
//   MA6 the grip on Dima's own hand (build\gamemesh\arms1p_rus_mesh) and the machete's mesh (build\machete; SKIP without them): the game's thumb through
//       the pommel's end; made firmer every finger on the handle within 1.5 mm, the guard clear; kMacheteGrip's rows the numbers measured
//   MS  the machete's wiring: the word, its draws, the blade in hands.cpp, the rib's switch, input.cpp's line
//   N1  the knife never leaves the hand (the recording; SKIP without it): every one of its 1007 frames, two slashes among them, drawn held still (the
//       default): the knife at its rest in the glove and the fingers the same at every frame; the old way (the path) moved it up to 147 mm in the
//       fingers; kniferows.h kHoldHand the recording's idle hand
//   N2  held still: every draw at kHold's rest whatever the pair says, the glove with kHoldHand (its palm bones the identity, rigid); "knifehand path"
//       the pair's own
//   N3  the glove's hand (GloveHand): held still, firm by default or the game's own with "knifehand loose"; "knifehand path" the pair's own, never bent
//   T   the time: a draw's 60 bones placed, the gate, a meter's frame
// Usage: knifehandtest   (from the project folder or the worktree: S1 reads the sources beside its build folder first; R3 the recording from the
// working folder's build\survey)
// The exit code is the number of failed checks.

#include <windows.h>

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdarg>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <random>
#include <string>
#include <vector>

#include "../src/handpose.h"
#include "../src/knifehand.h"
#include "../src/kniferows.h"
#include "knifegripfit.h"

namespace {

int g_failed = 0, g_counted = 0;

void Report(const char* id, const char* what, bool pass, const char* format, ...) {
    char numbers[1536];
    va_list args;
    va_start(args, format);
    std::vsnprintf(numbers, sizeof(numbers), format, args);
    va_end(args);
    std::printf("%-4s %-5s %s | %s\n", id, pass ? "PASS" : "FAIL", what, numbers);
    ++g_counted;
    g_failed += !pass;
}

using knifehand::Compose;
using knifehand::Invert;
using knifehand::Transform;

// ---- helpers ----
void Identity(float* m) {
    const float id[12] = {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0};
    std::memcpy(m, id, sizeof(id));
}
// A rigid move: turned about an axis (unit) by an angle (radians), then moved.
void Rigid(const float* axis, float angle, const float* at, float* m) {
    const float c = std::cos(angle), s = std::sin(angle), t = 1.0f - c;
    const float x = axis[0], y = axis[1], z = axis[2];
    const float r[12] = {t * x * x + c,     t * x * y - s * z, t * x * z + s * y, at[0], t * x * y + s * z, t * y * y + c,     t * y * z - s * x, at[1],
                         t * x * z - s * y, t * y * z + s * x, t * z * z + c,     at[2]};
    std::memcpy(m, r, sizeof(r));
}
void RandomRigid(std::mt19937& rng, float* m, float reach = 1.5f) {
    std::uniform_real_distribution<float> u(-1.0f, 1.0f);
    float axis[3] = {u(rng), u(rng), u(rng)};
    float n = std::sqrt(axis[0] * axis[0] + axis[1] * axis[1] + axis[2] * axis[2]);
    if (n < 1e-3f)
        axis[0] = 1.0f, axis[1] = axis[2] = 0.0f, n = 1.0f;
    for (float& a : axis)
        a /= n;
    const float at[3] = {u(rng) * reach, u(rng) * reach, u(rng) * reach};
    Rigid(axis, u(rng) * 3.1f, at, m);
}
float MaxDiff(const float* a, const float* b, int n = 12) {
    float d = 0.0f;
    for (int i = 0; i < n; ++i)
        d = std::max(d, std::fabs(a[i] - b[i]));
    return d;
}
float Dist(const float* a, const float* b) {
    return std::sqrt((a[0] - b[0]) * (a[0] - b[0]) + (a[1] - b[1]) * (a[1] - b[1]) + (a[2] - b[2]) * (a[2] - b[2]));
}
float TurnDeg(const float* a, const float* b) {
    float mm = 0.0f, deg = 0.0f;
    knifehand::Apart(a, b, &mm, &deg);
    return deg;
}

bool SlurpFile(const std::string& path, std::string& out) {
    FILE* f = nullptr;
    if (fopen_s(&f, path.c_str(), "rb") || !f)
        return false;
    out.clear();
    char buffer[65536];
    for (size_t n; (n = std::fread(buffer, 1, sizeof(buffer), f)) > 0;)
        out.append(buffer, n);
    std::fclose(f);
    std::string clean;
    clean.reserve(out.size());
    for (char c : out)
        if (c != '\r')
            clean += c;
    out.swap(clean);
    return true;
}
// The source tree this program was built from (its build folder's parent), else the working folder's.
bool SlurpSource(const char* relative, std::string& out) {
    char self[MAX_PATH] = {};
    const DWORD n = GetModuleFileNameA(nullptr, self, MAX_PATH);
    if (n > 0 && n < MAX_PATH) {
        std::string dir(self, n);
        const size_t exe = dir.find_last_of("\\/");
        if (exe != std::string::npos) {
            dir.resize(exe);
            const size_t up = dir.find_last_of("\\/");
            if (up != std::string::npos && SlurpFile(dir.substr(0, up + 1) + relative, out))
                return true;
        }
    }
    return SlurpFile(relative, out);
}
// The body of the function whose head is `head`, to its closing brace at the start of a line ("" not found).
std::string BodyOf(const std::string& code, const char* head) {
    const size_t at = code.find(head);
    if (at == std::string::npos)
        return {};
    const size_t end = code.find("\n}\n", at);
    return end == std::string::npos ? std::string() : code.substr(at, end - at);
}
bool Has(const std::string& text, const char* what) {
    return text.find(what) != std::string::npos;
}
// a before b, both found.
bool Before(const std::string& text, const char* a, const char* b) {
    const size_t i = text.find(a), j = text.find(b);
    return i != std::string::npos && j != std::string::npos && i < j;
}

// ---- D: the draws ----
void RowsDraws() {
    using knifehand::DrawOf;
    using knifehand::kDraws;
    const bool knife = kDraws[0].count == 4380 && kDraws[0].start == 0 && kDraws[0].frame && kDraws[0].measured;
    const bool depth = kDraws[1].count == 6000 && kDraws[1].start == 6300 && kDraws[1].frame && kDraws[1].measured;
    const bool tags = kDraws[2].count == 1620 && kDraws[2].start == 4380 && !kDraws[2].frame && kDraws[2].measured;
    const bool chain = kDraws[3].count == 300 && kDraws[3].start == 6000 && !kDraws[3].frame && kDraws[3].measured;
    const bool mesh = kniferows::kKnife.colourCount == 4380 && kniferows::kKnife.colourStart == 0 && kniferows::kKnife.depthCount == 6000 &&
                      kniferows::kKnife.depthStart == 6300;
    bool knifeOnly = true;
    for (int i = 0; i < 4; ++i)
        knifeOnly = knifeOnly && !kDraws[i].machete;
    const bool machete = kDraws[4].count == kniferows::kMachete.colourCount && kDraws[4].start == kniferows::kMachete.colourStart && kDraws[4].measured &&
                         kDraws[4].frame && kDraws[4].machete && kDraws[5].count == kniferows::kMachete.depthCount &&
                         kDraws[5].start == kniferows::kMachete.depthStart && kDraws[5].measured && kDraws[5].frame && kDraws[5].machete && knifeOnly;
    Report("D1", "the knife's draws as Uprising's run measured them and as its mesh has them; the machete's as Comrades' draw scan measured them, "
                 "marked the machete's", knife && depth && tags && chain && mesh && machete,
           "knife %d depth %d tags %d chain %d, the mesh's %d, the machete %d", knife, depth, tags, chain, mesh, machete);
    bool each = true;
    for (int i = 0; i < knifehand::kDrawCount; ++i)
        each = each && DrawOf(kDraws[i].count, kDraws[i].start, 0) == i && DrawOf(kDraws[i].count, kDraws[i].start, 4) == -1;
    const bool others = DrawOf(13755, 15051, 0) == -1 && DrawOf(7617, 49995, 0) == -1 && DrawOf(7065, 0, 0) == -1 && DrawOf(4380, 6300, 0) == -1 &&
                        DrawOf(17991, 0, 0) == -1;
    Report("D1", "DrawOf: each draw by its own key, a base vertex not 0 none; the gloves, the M67, the AKS-74u, a mixed key none", each && others,
           "each %d, others none %d", each, others);
    std::string skin;
    const bool read = SlurpSource("src\\skin.cpp", skin);
    const bool palm = read && Has(skin, "constexpr float kRightPalm[3] = {-0.505f, 1.129f, 0.150f};") && knifehand::kRightPalm[0] == -0.505f &&
                      knifehand::kRightPalm[1] == 1.129f && knifehand::kRightPalm[2] == 0.150f;
    const bool wrist = handpose::kRightOfLeft[0] == knifehand::kWrist && handpose::kGloveDepthRight[knifehand::kDepthWrist] == knifehand::kWrist &&
                       handpose::kRightOfLeft[1] == knifehand::kPalm && knifehand::kAnchor == knifehand::kPalm && knifehand::kFirst == handpose::kRightFirst &&
                       knifehand::kBones == handpose::kRightBones;
    const bool gloves = read && Has(skin, "constexpr DrawKey kGloves{13755, 15051, 0};") && knifehand::kGlovesCount == 13755 && knifehand::kGlovesStart == 15051;
    const float gripMiddle = (kniferows::kKnife.grip[0] + kniferows::kKnife.grip[1]) * 0.5f;
    const bool grip = std::fabs(knifehand::kGripMiddle[1] - gripMiddle) < 1e-4f && knifehand::kGripMiddle[0] == 0.0f && knifehand::kGripMiddle[2] == 0.0f &&
                      knifehand::kTip[1] == kniferows::kKnife.lo[1] && knifehand::kPommel[1] == kniferows::kKnife.hi[1];
    Report("D2", "the gloves' numbers: the wrist 37 (the left's 0 mirrored, the depth pass's entry 17), the palm 32 (the left's 1) the hold's anchor, the "
                 "right hand 23-44; the palm's middle and the gloves' draw skin.cpp's own; the knife's tip, pommel and grip's middle its mesh's",
           wrist && palm && gloves && grip, "wrist and palm %d, palm's middle %d, gloves %d, the knife's points %d (grip's middle %.4f m); skin.cpp %s", wrist,
           palm, gloves, grip, gripMiddle, read ? "read" : "NOT FOUND");
}

// ---- M: the matrices and the placing ----
void RowsMath() {
    std::mt19937 rng(20261202);
    float worst = 0.0f, worstRel = 0.0f;
    for (int i = 0; i < 200; ++i) {
        float m[12], inv[12], back[12], id[12], one[12];
        RandomRigid(rng, m);
        const bool ok = Invert(m, inv);
        Compose(m, inv, one);
        Identity(id);
        Invert(inv, back);
        worst = std::max({worst, ok ? MaxDiff(one, id) : 1.0f, MaxDiff(back, m)});
        float w[12], rel[12], again[12];
        RandomRigid(rng, w);
        knifehand::Rel(w, m, rel);
        Compose(w, rel, again);
        worstRel = std::max(worstRel, MaxDiff(again, m));
    }
    // A part the game hides (scaled to 1e-4), a mirrored one, a stretched one: never taken for the knife's frame (drawn as the game draws it, hidden).
    const float hidden[12] = {1e-4f, 0, 0, 0.3f, 0, 1e-4f, 0, 0.2f, 0, 0, 1e-4f, 0.1f};
    const float mirrored[12] = {-1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0};
    const float stretched[12] = {1.2f, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0};
    float rigid[12];
    RandomRigid(rng, rigid);
    const bool rigidOnly = knifehand::IsRigid(rigid) && !knifehand::IsRigid(hidden) && !knifehand::IsRigid(mirrored) && !knifehand::IsRigid(stretched);
    const float zero[12] = {};
    float nan[12];
    Identity(nan);
    nan[5] = std::nanf("");
    float out[12];
    const bool refused = !Invert(zero, out) && !Invert(nan, out) && !knifehand::Rel(zero, nan, out) && !knifehand::Rel(nan, zero, out) && !knifehand::IsRigid(nan);
    Report("M1", "compose and invert (200 rigid moves), Rel back to the bone; singular and not finite refused; only a rigid bone a knife's frame (a hidden "
                 "part's 1e-4 scale, a mirror, a stretch never)",
           worst < 2e-5f && worstRel < 2e-5f && rigidOnly && refused, "worst %.2g, Rel's %.2g; rigid only %d; refused %d", worst, worstRel, rigidOnly, refused);

    // M2: the right hand. The game's palm P, the knife P * H (its hold), the tags B (riding it); the glove at G.
    float hold[12];
    const float holdAxis[3] = {0.0f, 0.6f, 0.8f}, holdAt[3] = {-0.48f, 1.05f, 0.21f};
    Rigid(holdAxis, 1.2f, holdAt, hold);
    float worstKnife = 0.0f, worstKeep = 0.0f;
    for (int i = 0; i < 50; ++i) {
        float p[12], knife[12], tags[12], glove[12];
        RandomRigid(rng, p);
        Compose(p, hold, knife);
        float ride[12];
        RandomRigid(rng, ride, 0.2f);
        Compose(knife, ride, tags);
        RandomRigid(rng, glove);
        // As DrawKnifePart: rel from the knife's colour draw and the palm of its frame; every bone through rel * inverse(the knife now).
        float rel[12], inverse[12], onPalm[12], placedKnife[12], placedTags[12], r[12];
        knifehand::Rel(p, knife, rel);
        Invert(knife, inverse);
        Compose(rel, inverse, onPalm);
        Compose(onPalm, knife, r);
        knifehand::Place(1, glove, r, placedKnife);
        Compose(onPalm, tags, r);
        knifehand::Place(1, glove, r, placedTags);
        float want[12];
        Compose(glove, hold, want);
        worstKnife = std::max(worstKnife, MaxDiff(placedKnife, want));
        // The tags' place on the knife kept (as drawn: the same ride).
        float inv[12], rideNow[12];
        Invert(placedKnife, inv);
        Compose(inv, placedTags, rideNow);
        worstKeep = std::max(worstKeep, MaxDiff(rideNow, ride));
    }
    Report("M2", "the right hand: the knife the game's hand holds drawn at the glove by that very hold (50 arms, 50 gloves), the tags riding it as the game "
                 "has them",
           worstKnife < 2e-5f && worstKeep < 2e-5f, "the knife off its hold by %.2g, the tags off their ride by %.2g", worstKnife, worstKeep);
    {
        // A slash: the game's arm sweeps the knife 0.6 m across and turns it 60 degrees; the glove stays. The knife stays in the glove.
        float glove[12], p0[12], p1[12], k0[12], k1[12], d0[12], d1[12];
        const float gAxis[3] = {0, 1, 0}, gAt[3] = {0.2f, 1.1f, -0.4f};
        Rigid(gAxis, 0.3f, gAt, glove);
        const float a0[3] = {0.7071f, 0.7071f, 0.0f}, at0[3] = {0.9f, 2.0f, 0.8f}, at1[3] = {0.3f, 1.9f, 0.6f};
        Rigid(a0, 0.1f, at0, p0);
        Rigid(a0, 1.15f, at1, p1);
        Compose(p0, hold, k0);
        Compose(p1, hold, k1);
        for (int f = 0; f < 2; ++f) {
            float rel[12], inverse[12], onPalm[12], r[12];
            knifehand::Rel(f ? p1 : p0, f ? k1 : k0, rel);
            Invert(f ? k1 : k0, inverse);
            Compose(rel, inverse, onPalm);
            Compose(onPalm, f ? k1 : k0, r);
            knifehand::Place(1, glove, r, f ? d1 : d0);
        }
        float tip0[3], tip1[3], gk0[3], gk1[3];
        Transform(d0, knifehand::kTip, tip0);
        Transform(d1, knifehand::kTip, tip1);
        Transform(k0, knifehand::kTip, gk0);
        Transform(k1, knifehand::kTip, gk1);
        Report("M2", "a slash's sweep (0.6 m, 60 degrees in the game's arm) leaves the knife's tip where the hand holds it", Dist(tip0, tip1) < 1e-4f &&
                                                                                                                              Dist(gk0, gk1) > 0.5f,
               "the game's tip moved %.2f m, the drawn tip %.2g m", Dist(gk0, gk1), Dist(tip0, tip1));
    }

    // M3: the left hand: hand * S * rel * Z.
    {
        float worstMirror = 0.0f, worstDet = 0.0f;
        for (int i = 0; i < 50; ++i) {
            float rel[12], placedL[12], placedR[12], id[12];
            RandomRigid(rng, rel, 0.5f);
            Identity(id);
            knifehand::Place(0, id, rel, placedL);
            knifehand::Place(1, id, rel, placedR);
            worstDet = std::max(worstDet, std::fabs(knifehand::Det(placedL) - 1.0f));
            // Each point v: the left's p_L(v) is the mirror (S) of the right's p_R(Z v).
            std::uniform_real_distribution<float> u(-0.25f, 0.25f);
            for (int j = 0; j < 10; ++j) {
                const float v[3] = {u(rng), u(rng), u(rng)}, zv[3] = {v[0], v[1], -v[2]};
                float pl[3], pr[3];
                Transform(placedL, v, pl);
                Transform(placedR, zv, pr);
                pr[0] = -pr[0];
                worstMirror = std::max(worstMirror, Dist(pl, pr));
            }
        }
        // The tip (on the knife's own z = 0) is the right's tip mirrored; the edge's side (+x) mirrored with it.
        float id[12], pl[12], pr[12], tl[3], tr[3], el[3], er[3];
        Identity(id);
        knifehand::Place(0, id, hold, pl);
        knifehand::Place(1, id, hold, pr);
        const float edge[3] = {0.02f, -0.15f, 0.0f};
        Transform(pl, knifehand::kTip, tl);
        Transform(pr, knifehand::kTip, tr);
        Transform(pl, edge, el);
        Transform(pr, edge, er);
        const bool tip = std::fabs(tl[0] + tr[0]) < 1e-5f && std::fabs(tl[1] - tr[1]) < 1e-5f && std::fabs(tl[2] - tr[2]) < 1e-5f;
        const bool edgeSide = std::fabs(el[0] + er[0]) < 1e-5f && std::fabs(el[1] - er[1]) < 1e-5f && std::fabs(el[2] - er[2]) < 1e-5f;
        Report("M3", "the left hand: a proper turn, every point the right hand's mirrored (the knife's mesh mirrored in its own flat plane), the tip and the "
                     "edge's side mirrored",
               worstDet < 1e-4f && worstMirror < 2e-5f && tip && edgeSide, "determinant off 1 by %.2g; a point off its mirror by %.2g; tip %d, edge %d",
               worstDet, worstMirror, tip, edgeSide);
    }

    // M4: the hand's table on the palm, and the knife in it, right and left.
    {
        // A game hand: the palm P, each of 23-44 at P * F_r (F_r its pose on the palm, the palm's own the identity, the wrist's bent 30 degrees), the knife
        // at P * H.
        float palette[45][12] = {};
        float p[12];
        const float pAxis[3] = {0.0f, 0.0f, 1.0f}, pAt[3] = {0.9f, 2.0f, 0.8f};
        Rigid(pAxis, 0.4f, pAt, p);
        float fingers[22][12];
        for (int r = 0; r < 22; ++r) {
            if (r + 23 == knifehand::kPalm) {
                Identity(fingers[r]);
            } else if (r + 23 == knifehand::kWrist) {
                const float bendAxis[3] = {1.0f, 0.0f, 0.0f}, at[3] = {0.0f, 0.0f, 0.0f};
                Rigid(bendAxis, 0.5236f, at, fingers[r]);  // (the game's wrist bent 30 degrees against its palm, about the bind space's origin)
            } else {
                RandomRigid(rng, fingers[r], 0.05f);
            }
            Compose(p, fingers[r], palette[23 + r]);
        }
        float table[22][12];
        const bool made = knifehand::HandTable(&palette[0][0], table);
        float worstTable = 0.0f, id[12];
        Identity(id);
        for (int r = 0; r < 22; ++r)
            worstTable = std::max(worstTable, MaxDiff(table[r], fingers[r]));
        const bool palmIdentity = MaxDiff(table[knifehand::kPalm - 23], id) < 1e-6f;
        // The palm's middle (through the palm bone 32: as a glove's vertex there) against the knife's grip point, in the game, the right glove, the left
        // glove (its table mirrored, the knife by Place(0)).
        float knife[12];
        Compose(p, hold, knife);
        const float* grip = knifehand::kGripMiddle;
        float palmGame[3], gripGame[3];
        Transform(p, knifehand::kRightPalm, palmGame);
        Transform(knife, grip, gripGame);
        const float game = Dist(palmGame, gripGame);
        float gloveR[12], gloveL[12];
        const float gAxis[3] = {1, 0, 0}, gAt[3] = {0.3f, 1.0f, -0.3f}, lAt[3] = {-0.3f, 1.0f, -0.3f};
        Rigid(gAxis, 0.5f, gAt, gloveR);
        Rigid(gAxis, -0.2f, lAt, gloveL);
        float rel[12], knifeR[12], knifeL[12], boneR[12], palmR[3], gripR[3];
        knifehand::Rel(p, knife, rel);
        knifehand::Place(1, gloveR, rel, knifeR);
        Compose(gloveR, table[knifehand::kPalm - 23], boneR);
        Transform(boneR, knifehand::kRightPalm, palmR);
        Transform(knifeR, grip, gripR);
        // The left: leftFingers = RightToLeft(table); the left palm (bone 1) the identity too, the left palm's middle the right's mirrored (x negated).
        float left[handpose::kBones][12];
        handpose::RightToLeft(table, left);
        knifehand::Place(0, gloveL, rel, knifeL);
        const float leftPalmPoint[3] = {-knifehand::kRightPalm[0], knifehand::kRightPalm[1], knifehand::kRightPalm[2]};
        const float gripMirror[3] = {grip[0], grip[1], -grip[2]};  // (the knife's own mesh mirrored in its flat plane: its grip point's twin)
        float boneL[12], palmL[3], gripL[3];
        Compose(gloveL, left[1], boneL);
        Transform(boneL, leftPalmPoint, palmL);
        Transform(knifeL, gripMirror, gripL);
        const float right = Dist(palmR, gripR), leftD = Dist(palmL, gripL);
        const bool leftIdentity = MaxDiff(left[1], id) < 1e-6f;
        Report("M4", "the hand's table (each of 23-44 on the palm, the palm's own the identity, the left's palm too) and the knife in it: the palm's middle as "
                     "far from the knife's grip in the game, the right glove and the left glove (its table the right's mirrored)",
               made && worstTable < 2e-5f && palmIdentity && leftIdentity && std::fabs(game - right) < 1e-5f && std::fabs(game - leftD) < 1e-5f,
               "table off by %.2g, the palm's own entry the identity %d (the left's %d); palm to grip: the game %.4f m, the right %.4f, the left %.4f",
               worstTable, palmIdentity, leftIdentity, game, right, leftD);
        // The drawn palm at the glove's own place whatever the game's wrist does; on the old wrist anchor (the hand's table on bone 37) it turned with it.
        float wristTable[22][12];
        const bool wristMade = knifehand::HandTableOf(palette[knifehand::kWrist], reinterpret_cast<const float(*)[12]>(&palette[23][0]), wristTable);
        float onPalmAnchor[12], onWristAnchor[12];
        Compose(gloveR, table[knifehand::kPalm - 23], onPalmAnchor);
        Compose(gloveR, wristTable[knifehand::kPalm - 23], onWristAnchor);
        const float nowTurn = TurnDeg(onPalmAnchor, gloveR), oldTurn = TurnDeg(onWristAnchor, gloveR);
        Report("M4", "the knife's glove's palm drawn at the glove's own place (as the free glove's), the game's wrist bent 30 degrees against its palm: on the "
                     "old wrist anchor the palm turned with it, away from the controller",
               wristMade && nowTurn < 0.01f && oldTurn > 29.0f && oldTurn < 31.0f, "the palm off the glove's place by %.3f degrees (on the wrist anchor %.1f)",
               nowTurn, oldTurn);
    }
}

// ---- G: the gate ----
knifehand::In Ready(knifehand::Mode mode) {
    knifehand::In in;
    in.mode = mode;
    in.measured = in.approved = true;
    in.knifeUp = in.drawsMeasured = true;
    in.hand = 1;
    in.handsOn = true;
    in.seen[0] = in.seen[1] = true;
    in.gameHand = true;
    in.gloves = true;
    return in;
}
void RowsGate() {
    using knifehand::Mode;
    using knifehand::Step;
    using knifehand::Why;
    {
        // weapon.txt without a "knifehand" line: knifehand::kDefault, on since the owner's look of 2026-12-02 (~17:30): with the shipped hold row
        // (measured, its path recorded, approved) the knife in the right hand; "knifehand 0" off, said why. (The struct's own zero state stays off:
        // skin.cpp always sets the mode, kDefault with no line.)
        knifehand::In none;
        knifehand::In off = Ready(Mode::kOff);
        knifehand::In byDefault = Ready(knifehand::kDefault);
        byDefault.measured = kniferows::kHold.measured && kniferows::kHold.path;
        byDefault.approved = kniferows::kHold.approved;
        const knifehand::Gate d = Step(byDefault);
        Report("G1", "on by default (no knifehand line: the knife in the right hand, the shipped hold row approved) and off with \"knifehand 0\", said why",
               knifehand::kDefault == Mode::kOn && d.on() && d.hand == 1 && Step(none).why == Why::kOff && Step(off).why == Why::kOff && !Step(off).on() &&
                   Step(off).hand == -1 && kniferows::HoldReady(),
               "default mode %d (on %d, hand %d, why %d), knifehand 0 %d, the struct's zero state %d, HoldReady %d", static_cast<int>(knifehand::kDefault),
               d.on(), d.hand, static_cast<int>(d.why), static_cast<int>(Step(off).why), static_cast<int>(Step(none).why), kniferows::HoldReady());
    }
    struct Case {
        const char* what;
        void (*change)(knifehand::In&);
        Why why;
    };
    const Case cases[] = {
        {"the knife not up", [](knifehand::In& i) { i.knifeUp = false; }, Why::kNotUp},
        {"the machete (its draws unmeasured)", [](knifehand::In& i) { i.drawsMeasured = false; }, Why::kUnmeasuredDraws},
        {"knifehand 1, the hold unmeasured", [](knifehand::In& i) { i.measured = false; }, Why::kUnmeasured},
        {"knifehand 1, its pictures not approved", [](knifehand::In& i) { i.approved = false; }, Why::kUnapproved},
        {"the mod's hands off", [](knifehand::In& i) { i.handsOn = false; }, Why::kHandsOff},
        {"a scripted moment", [](knifehand::In& i) { i.scripted = true; }, Why::kScripted},
        {"free hands holding a gun (a switch)", [](knifehand::In& i) { i.freeHands = true; }, Why::kFreeHands},
        {"bare arms", [](knifehand::In& i) { i.bareArms = true; }, Why::kBareArms},
        {"the right hand not seen", [](knifehand::In& i) { i.seen[1] = false; }, Why::kHandUnseen},
        {"the game's hand not read", [](knifehand::In& i) { i.gameHand = false; }, Why::kNoGameHand},
    };
    int right = 0;
    char failed[256] = "";
    for (const Case& c : cases) {
        knifehand::In in = Ready(Mode::kOn);
        c.change(in);
        const knifehand::Gate g = Step(in);
        const bool ok = g.why == c.why && !g.on() && g.hand == -1 && knifehand::WhyWords(g.why)[0] != 0;
        right += ok;
        if (!ok && !failed[0])
            std::snprintf(failed, sizeof(failed), "%s gave %d", c.what, static_cast<int>(g.why));
    }
    Report("G1", "each refusal with \"knifehand 1\" (not up, the machete, unmeasured, not approved, hands off, scripted, free hands, bare arms, unseen, no "
                 "game hand), each said",
           right == static_cast<int>(std::size(cases)), "%d of %zu; %s", right, std::size(cases), failed[0] ? failed : "all");
    {
        // The test: on without the hold measured or approved, the right by default.
        knifehand::In test = Ready(Mode::kTest);
        test.measured = test.approved = false;
        const knifehand::Gate g = Step(test);
        knifehand::In on = Ready(Mode::kOn);
        const knifehand::Gate g1 = Step(on);
        // The hip's left hand; "test left" (the test only); the left not seen with "test left".
        knifehand::In hip = Ready(Mode::kOn);
        hip.hand = 0;
        knifehand::In forced = Ready(Mode::kTest);
        forced.forceLeft = true;
        knifehand::In forcedOn = Ready(Mode::kOn);
        forcedOn.forceLeft = true;
        knifehand::In unseen = Ready(Mode::kTest);
        unseen.forceLeft = true;
        unseen.seen[0] = false;
        const bool ok = g.on() && g.hand == 1 && g1.on() && g1.hand == 1 && Step(hip).hand == 0 && Step(forced).hand == 0 && Step(forcedOn).hand == 1 &&
                        Step(unseen).why == Why::kHandUnseen;
        Report("G1", "\"knifehand test\" on without the hold (the measuring session's); the right by default, the hip's left, \"test left\" (the test only), its "
                     "left unseen refused",
               ok, "test %d (hand %d), on %d, hip's %d, test left %d, test left with knifehand 1 %d, unseen %d", g.on(), g.hand, g1.on(), Step(hip).hand,
               Step(forced).hand, Step(forcedOn).hand, static_cast<int>(Step(unseen).why));
    }
    {
        // The knife going away (the review of 2026-12-02): the game's weapon another already (the switch's key: its slot the next gun's, the hip's hand
        // none), the knife still drawn as the game lowers it (paired in the last two frames: gameHand). Kept in the hand it was drawn in last frame, the
        // right or the left; ended by a gun drawn (free hands), by the knife no longer paired, by "knifehand 0", by its hand unseen; never begun by a frame
        // the knife wasn't in a hand.
        knifehand::In going = Ready(Mode::kTest);
        going.knifeUp = false;
        going.drawsMeasured = false;  // (the game's slot is the next gun's)
        going.hand = -1;              // (the hip's hand: none, the knife not the game's weapon)
        going.lastHand = 1;
        knifehand::In goingLeft = going;
        goingLeft.lastHand = 0;
        knifehand::In gun = going;
        gun.freeHands = true;
        knifehand::In gone = going;
        gone.gameHand = false;
        knifehand::In off = going;
        off.mode = Mode::kOff;
        knifehand::In never = going;
        never.lastHand = -1;
        knifehand::In unseen = goingLeft;
        unseen.seen[0] = false;
        knifehand::In onRow = Ready(Mode::kOn);  // (knifehand 1 with the hold ready: the same)
        onRow.knifeUp = onRow.drawsMeasured = false;
        onRow.hand = -1;
        onRow.lastHand = 1;
        const bool each = Step(going).on() && Step(going).hand == 1 && Step(goingLeft).on() && Step(goingLeft).hand == 0 && Step(gun).why == Why::kFreeHands &&
                          Step(gone).why == Why::kNotUp && Step(off).why == Why::kOff && Step(never).why == Why::kNotUp &&
                          Step(unseen).why == Why::kHandUnseen && Step(onRow).on() && Step(onRow).hand == 1;
        // Frame by frame through a switch: the knife up in the right hand 10 frames; the key (the game's weapon the gun's) at frame 10; the knife lowered
        // and drawn to frame 39, its last pair lasting 2 frames more; the gun drawn from frame 45. Each frame's gate fed last frame's hand.
        int lastHand = -1, offDrawn = 0, onGun = 0, onAfter = 0;
        for (int f = 0; f < 60; ++f) {
            knifehand::In in = Ready(Mode::kTest);
            in.knifeUp = in.drawsMeasured = f < 10;
            in.hand = f < 10 ? 1 : -1;
            const bool drawn = f < 40;
            in.gameHand = f < 42;
            in.freeHands = f >= 45;
            in.lastHand = lastHand;
            const knifehand::Gate g = Step(in);
            offDrawn += drawn && !g.on();
            onGun += f >= 45 && g.on();
            onAfter += f >= 42 && g.on();
            lastHand = g.on() ? g.hand : -1;
        }
        Report("G1", "the knife going away (its switch's key past, its put-away still drawn): kept in last frame's hand (right, left, knifehand 1 too) till a "
                     "gun is drawn, it no longer pairs, knifehand 0 or its hand unseen; never begun anew; through a switch frame by frame no drawn frame of it "
                     "left to the game",
               each && offDrawn == 0 && onGun == 0 && onAfter == 0, "each %d; through the switch: %d drawn frames left to the game, %d with the gun drawn, %d "
                                                                    "after its last pair",
               each, offDrawn, onGun, onAfter);
    }
}

// ---- G2-G5: the switches (the second session's films) ----
knifehand::TakeIn Takes(knifehand::Mode mode) {
    knifehand::TakeIn in;
    in.mode = mode;
    in.ready = true;
    in.knifeUp = in.drawsMeasured = in.paired = true;
    in.gunAgo = -1;
    in.handsOn = true;
    return in;
}
void RowsSwitches() {
    using knifehand::Mode;
    using knifehand::TakesHands;
    using knifehand::Why;
    {
        knifehand::TakeIn none;  // (the struct's zero state: off)
        knifehand::TakeIn onUnready = Takes(Mode::kOn);
        onUnready.ready = false;
        // (No "knifehand" line: knifehand::kDefault, with the shipped row ready.)
        knifehand::TakeIn byDefault = Takes(knifehand::kDefault);
        byDefault.ready = kniferows::HoldReady();
        const bool never = !TakesHands(none) && !TakesHands(Takes(Mode::kOff)) && !TakesHands(onUnready);
        const bool test = TakesHands(Takes(Mode::kTest)) && TakesHands(Takes(Mode::kOn)) && TakesHands(byDefault);
        // Each condition alone stopping it.
        int each = 0;
        const auto off = [&](void (*change)(knifehand::TakeIn&)) {
            knifehand::TakeIn in = Takes(Mode::kTest);
            change(in);
            each += !TakesHands(in);
        };
        off([](knifehand::TakeIn& i) { i.knifeUp = false; });
        off([](knifehand::TakeIn& i) { i.drawsMeasured = false; });
        off([](knifehand::TakeIn& i) { i.paired = false; });
        off([](knifehand::TakeIn& i) { i.gunAgo = 0; });
        off([](knifehand::TakeIn& i) { i.gunAgo = 2; });
        off([](knifehand::TakeIn& i) { i.handsOn = false; });
        off([](knifehand::TakeIn& i) { i.scripted = true; });
        off([](knifehand::TakeIn& i) { i.bareArms = true; });
        knifehand::TakeIn three = Takes(Mode::kTest);
        three.gunAgo = 3;
        Report("G2", "free hands put to sleep for the knife: never with knifehand 0 or knifehand 1 before its row is ready; by default (the row ready), with "
                     "knifehand 1 and the test only the knife up, measured and pairing, no gun drawn in 2 frames, the hands on, no scripted moment, gloves",
               never && test && each == 8 && TakesHands(three), "never %d, on %d, each condition stops it %d of 8, a gun 3 frames ago %d", never, test, each,
               TakesHands(three));
    }
    {
        // Hide: each case.
        const auto hide = [](knifehand::In in, bool hadHand) { return knifehand::Hide(in, knifehand::Step(in), hadHand); };
        knifehand::In gunDrawn = Ready(Mode::kTest);
        gunDrawn.freeHands = true;
        knifehand::In firstPair = Ready(Mode::kTest);
        firstPair.gameHand = false;
        knifehand::In unseen = Ready(Mode::kTest);
        unseen.seen[1] = false;
        knifehand::In going = Ready(Mode::kTest);
        going.knifeUp = going.drawsMeasured = false, going.hand = -1, going.freeHands = true;
        knifehand::In goneDraws = going;
        goneDraws.gameHand = false;
        const bool hides = hide(gunDrawn, false) && hide(firstPair, false) && hide(going, true);
        const bool shown = !hide(unseen, false) && !hide(going, false) && !hide(goneDraws, true) && !hide(Ready(Mode::kTest), true);
        // Never: knifehand 0, knifehand 1 not ready, hands off, scripted, bare arms.
        knifehand::In off = gunDrawn;
        off.mode = Mode::kOff;
        knifehand::In onUnready = gunDrawn;
        onUnready.mode = Mode::kOn, onUnready.approved = false;
        knifehand::In handsOff = gunDrawn;
        handsOff.handsOn = false;
        knifehand::In scripted = gunDrawn;
        scripted.scripted = true;
        knifehand::In bare = gunDrawn;
        bare.bareArms = true;
        knifehand::In onReady = gunDrawn;
        onReady.mode = Mode::kOn;
        // Another level's arms (Dima's: no Marines' gloves read, no pair ever): the knife the game's, as before, never waiting for a pair.
        knifehand::In otherArms = firstPair;
        otherArms.gloves = false;
        knifehand::In otherArmsGun = gunDrawn;
        otherArmsGun.gloves = false;
        const bool never = !hide(off, true) && !hide(onUnready, true) && !hide(handsOff, true) && !hide(scripted, true) && !hide(bare, true) &&
                           !hide(otherArms, false) && !hide(otherArmsGun, false);
        Report("G3", "the knife's draws drawn nowhere while it waits for a hand: a gun still drawn, its first pair, its put-away after a gun came; shown "
                     "(as before) with its hand unseen, never in a hand, its draws gone; never with knifehand 0, knifehand 1 not ready, hands off, a scripted "
                     "moment, bare arms, another level's arms (no Marines' gloves: no pair ever)",
               hides && shown && never && hide(onReady, false), "hides %d, shown %d, never %d, knifehand 1 ready %d", hides, shown, never, hide(onReady, false));
        // The wait's limit (the review of fd7d996): coming, hidden while shown with no pair kFirstPairFrames frames at most, then as the game draws it
        // (WaitOver says so, once); the going case by its own pairing, never limited; WaitOver never with knifehand 0 or with the knife hidden or held.
        const auto waited = [](knifehand::In in, int unpaired) {
            in.unpaired = unpaired;
            return in;
        };
        const auto over = [](const knifehand::In& in, bool hadHand) { return knifehand::WaitOver(in, knifehand::Step(in), hadHand); };
        const int most = knifehand::kFirstPairFrames;
        const bool limit = hide(waited(firstPair, most), false) && !hide(waited(firstPair, most + 1), false) && hide(waited(gunDrawn, most), false) &&
                           !hide(waited(gunDrawn, most + 1), false) && hide(waited(going, most + 1), true);
        knifehand::In offWaited = waited(firstPair, most + 1);
        offWaited.mode = knifehand::Mode::kOff;
        const bool said = !over(waited(firstPair, most), false) && over(waited(firstPair, most + 1), false) && over(waited(gunDrawn, most + 1), false) &&
                          !over(offWaited, false) && !over(waited(Ready(knifehand::Mode::kTest), most + 1), false) && !over(waited(otherArms, most + 1), false);
        Report("G3", "the wait for a first pair limited: coming, hidden while shown with no pair 10 frames at most, then as the game draws it (said once); "
                     "never at its limit; the going case unlimited (its own pairing ends it); said never with knifehand 0, in the hand, or another level's arms",
               limit && said, "limit %d (kFirstPairFrames %d), said %d", limit, most, said);
    }
    {
        // G4: a gun to the knife, frame by frame (the second session's R and L gun2knife films): the key at frame 0 (the game's weapon the knife's); the
        // game lowers the gun, drawn to frame 14; the knife's own draws from frame 10 (its first pair taken that frame, standing from frame 11); free hands
        // awake while the gun is drawn and, the old way, kGoneFrames (30) frames after its last draw. Each frame: the gate as hands.cpp feeds it, the knife's
        // draws in the hand, drawn nowhere, or at the view as the game draws them.
        const auto run = [](bool newWay, int& atView, int& firstInHand, int& bothDrawn) {
            atView = 0, firstInHand = -1, bothDrawn = 0;
            int lastHand = -1;
            bool hadHand = false;
            for (int f = 0; f < 70; ++f) {
                const bool gunDrawnNow = f <= 14, knifeDrawn = f >= 10;
                const int gunAgo = f <= 14 ? 0 : f - 14;
                knifehand::TakeIn take = Takes(knifehand::Mode::kTest);
                take.paired = f >= 11;
                take.gunAgo = gunAgo;
                const bool takes = newWay && knifehand::TakesHands(take);
                const bool freeOn = (gunDrawnNow || gunAgo <= 30) && !takes;  // (awake while the gun is drawn lately: kGoneFrames)
                knifehand::In in = Ready(knifehand::Mode::kTest);
                in.freeHands = freeOn || gunAgo <= knifehand::kGunFrames;
                in.gameHand = f >= 11;
                in.lastHand = lastHand;
                const knifehand::Gate g = knifehand::Step(in);
                const bool hide = newWay && knifehand::Hide(in, g, hadHand);
                if (knifeDrawn && !g.on() && !hide)
                    ++atView;
                if (g.on() && firstInHand < 0)
                    firstInHand = f;
                bothDrawn += g.on() && gunDrawnNow;
                lastHand = g.on() ? g.hand : -1;
                hadHand = hadHand || g.on();
            }
        };
        int oldView = 0, oldFirst = 0, oldBoth = 0, newView = 0, newFirst = 0, newBoth = 0;
        run(false, oldView, oldFirst, oldBoth);
        run(true, newView, newFirst, newBoth);
        Report("G4", "a gun to the knife frame by frame (the gun drawn to frame 14, the knife's draws from frame 10): the old way the game's knife at the view "
                     "for free hands' 30 frames after the gun; now none at the view, drawn nowhere till the gun is 3 frames gone, then in the hand; never with "
                     "the gun",
               oldView > 30 && newView == 0 && newFirst == 14 + knifehand::kGunFrames + 1 && newBoth == 0 && oldBoth == 0,
               "the old way %d frames at the view, in the hand from frame %d; now %d at the view, in the hand from frame %d (%d with the gun drawn)", oldView,
               oldFirst, newView, newFirst, newBoth);
    }
    {
        // G5: the knife to a gun: in the right hand frames 0-9; the key at 10; its put-away drawn to frame 39, pairing to 41; the gun drawn from frame 35
        // (the two overlapping 5 frames). The gun's own draws while the targets (the frame before's) still have the knife in a hand are drawn nowhere
        // (skin.cpp's KnifeInAHand: S1 reads it); the knife's after the gun came, drawn nowhere too (Hide).
        int lastHand = -1, atView = 0, inHandWithGun = 0, gunFramesWithKnifeTargets = 0;
        bool hadHand = false, targetsKnife = false;
        for (int f = 0; f < 60; ++f) {
            knifehand::In in = Ready(knifehand::Mode::kTest);
            in.knifeUp = in.drawsMeasured = f < 10;
            in.hand = f < 10 ? 1 : -1;
            const bool knifeDrawn = f < 40, gunDrawnNow = f >= 35;
            in.gameHand = f < 42;
            in.freeHands = gunDrawnNow;  // (the gun's first frame stamps it drawn: the next Update's gate sees it)
            in.lastHand = lastHand;
            // (The gun's draws of a frame whose targets, the Update before's, still have the knife in a hand: skin.cpp draws them nowhere, KnifeInAHand.)
            gunFramesWithKnifeTargets += gunDrawnNow && targetsKnife;
            const knifehand::Gate g = knifehand::Step(in);
            const bool hide = knifehand::Hide(in, g, hadHand);
            atView += knifeDrawn && !g.on() && !hide && f >= 10;
            inHandWithGun += g.on() && gunDrawnNow;
            lastHand = g.on() ? g.hand : -1;
            hadHand = g.on() || (hadHand && in.gameHand);
            targetsKnife = g.on();
        }
        Report("G5", "the knife to a gun frame by frame (its put-away drawn to frame 39, the gun from 35): kept in the hand till the gun came, then its last "
                     "draws drawn nowhere; never at the view, never in the hand with the gun drawn (the gun's one frame with the knife's targets drawn "
                     "nowhere by skin.cpp: S1)",
               atView == 0 && inHandWithGun == 0 && gunFramesWithKnifeTargets == 1, "%d frames of the knife at the view, %d in the hand with the gun drawn, "
                                                                                   "%d gun frame with the knife's targets",
               atView, inHandWithGun, gunFramesWithKnifeTargets);
    }
    {
        // G6: the wait for a first pair frame by frame (the review of fd7d996), the counter as skin.cpp keeps it (each view's colour draw of a knife the
        // game shows, after its own pairing: NoteShown) and hands.cpp reads it between frames (UnpairedFrames with the frame about to be drawn), the gate
        // and Hide fed as KnifeInHandStep feeds them (the knife up, no gun: its hand by its pair). Each run: the knife shown from frame 10 (two views a
        // frame); pairFrom its first pairing frame (0 never); secondView: it pairs only in the second view (the gloves' draw after the knife's in each);
        // a stretch not shown [gapFrom, gapTo).
        struct Run {
            const char* what;
            int pairFrom;
            bool secondView;
            int gapFrom, gapTo;
        };
        struct Seen {
            int atView = 0, hidden = 0, firstInHand = -1, longestHidden = 0, saidAt = -1;
        };
        const auto run = [](const Run& r) {
            Seen s;
            knifehand::Pair pair;
            knifehand::Unpaired u;
            int hiddenRun = 0;
            bool hadHand = false;
            for (int f = 1; f < 80; ++f) {
                // Between frames (hands.cpp's Update for frame f).
                knifehand::In in = Ready(knifehand::Mode::kTest);
                in.gameHand = knifehand::Paired(pair, static_cast<uint32_t>(f));
                in.unpaired = knifehand::UnpairedFrames(u, pair, static_cast<uint32_t>(f));
                const knifehand::Gate g = knifehand::Step(in);
                const bool hide = knifehand::Hide(in, g, hadHand);
                if (knifehand::WaitOver(in, g, hadHand) && s.saidAt < 0)
                    s.saidAt = f;
                hadHand = hadHand || g.on();
                // The frame's draws.
                const bool shown = f >= 10 && !(f >= r.gapFrom && f < r.gapTo);
                if (!shown) {
                    hiddenRun = 0;
                    continue;
                }
                for (int view = 0; view < 2; ++view) {
                    if (r.pairFrom > 0 && f >= r.pairFrom && (!r.secondView || view == 1))
                        pair.have = true, pair.frame = static_cast<uint32_t>(f);
                    knifehand::NoteShown(u, pair, static_cast<uint32_t>(f));
                }
                s.atView += !g.on() && !hide;
                s.hidden += !g.on() && hide;
                hiddenRun = !g.on() && hide ? hiddenRun + 1 : 0;
                s.longestHidden = std::max(s.longestHidden, hiddenRun);
                if (g.on() && s.firstInHand < 0)
                    s.firstInHand = f;
            }
            return s;
        };
        const int most = knifehand::kFirstPairFrames;
        const Seen uprising = run({"Uprising: paired from its first frame", 10, false, 0, 0});
        const Seen second = run({"paired in each frame's second view", 10, true, 0, 0});
        const Seen late = run({"paired from frame 15", 15, false, 0, 0});
        const Seen never = run({"never paired", 0, false, 0, 0});
        const Seen gap = run({"never paired, not shown frames 14-19", 0, false, 14, 20});
        const Seen away = run({"never paired, not shown frames 14-49 (put away and up again)", 0, false, 14, 50});
        const bool paired = uprising.atView == 0 && uprising.firstInHand == 11 && uprising.saidAt < 0 && second.atView == 0 && second.firstInHand == 11 &&
                            second.saidAt < 0 && late.atView == 0 && late.firstInHand == 16 && late.saidAt < 0;
        // Never paired: hidden its first kFirstPairFrames + 1 shown frames (the frame shown first, then 10 with no pair), then the game's own from the
        // frame after (as before: frames 10-79 shown, 70), said once; never hidden for as long as it's up. A short stretch unseen (the game hiding it) goes
        // on counting (hidden frames 10-13 and 20 only); one longer than kUnpairedGapFrames (put away and up again) waits afresh.
        const bool fallback = never.hidden == most + 1 && never.longestHidden == most + 1 && never.atView == 70 - (most + 1) && never.saidAt == 10 + most + 1 &&
                              never.firstInHand < 0 && gap.hidden == 5 && gap.saidAt == 10 + most + 1 && gap.firstInHand < 0 && away.hidden == 4 + most + 1 &&
                              away.longestHidden == most + 1 && away.firstInHand < 0;
        Report("G6", "the wait for a first pair frame by frame: paired from its first shown frame (in either view) or 5 frames late, never at the view and in "
                     "the hand the frame after its pair; never paired, hidden 11 frames (0.15 s) then as the game draws it, said once, never hidden for as "
                     "long as it's up; a few frames unseen go on counting, put away and up again waits afresh",
               paired && fallback, "paired: in the hand from frames %d, %d, %d, at the view %d %d %d; never paired: hidden %d (longest %d), at the view %d, said "
                                   "at frame %d; unseen 6 frames: hidden %d, said at %d; put away 36 frames: hidden %d (longest %d)",
               uprising.firstInHand, second.firstInHand, late.firstInHand, uprising.atView, second.atView, late.atView, never.hidden, never.longestHidden,
               never.atView, never.saidAt, gap.hidden, gap.saidAt, away.hidden, away.longestHidden);
    }
}

// ---- A1: the stand-in's left glove at the right one's mirror image (hands.cpp, the knife up with "knifehand" on) ----
void RowMirror() {
    std::mt19937 rng(42);
    const float leftAnchor[3] = {0.502f, 1.146f, 0.144f};  // (hands.cpp's g_leftAnchor: the left palm's middle; the right's, x negated)
    const float rightAnchor[3] = {-leftAnchor[0], leftAnchor[1], leftAnchor[2]};
    float worstDet = 0.0f, worstPalm = 0.0f, worstPoint = 0.0f;
    for (int i = 0; i < 50; ++i) {
        float right[12], left[12];
        RandomRigid(rng, right, 0.6f);
        knifehand::Mirror(right, left);
        worstDet = std::max(worstDet, std::fabs(knifehand::Det(left) - 1.0f));
        float r[3], l[3];
        Transform(right, rightAnchor, r);
        Transform(left, leftAnchor, l);
        worstPalm = std::max({worstPalm, std::fabs(l[0] + r[0]), std::fabs(l[1] - r[1]), std::fabs(l[2] - r[2])});
        // Every left point p (the left bind space) where the right one's twin (x negated) is, mirrored across the view's x = 0.
        std::uniform_real_distribution<float> u(-1.2f, 1.2f);
        const float p[3] = {u(rng), u(rng), u(rng)}, twin[3] = {-p[0], p[1], p[2]};
        float lp[3], rp[3];
        Transform(left, p, lp);
        Transform(right, twin, rp);
        worstPoint = std::max({worstPoint, std::fabs(lp[0] + rp[0]), std::fabs(lp[1] - rp[1]), std::fabs(lp[2] - rp[2])});
    }
    Report("A1", "the stand-in's left glove at the right glove's mirror image across the head's middle: a proper pose, its palm the right palm mirrored, "
                 "every point the right's twin mirrored",
           worstDet < 1e-4f && worstPalm < 1e-5f && worstPoint < 1e-5f, "determinant off 1 by %.2g; the palm off by %.2g m, a point by %.2g m", worstDet,
           worstPalm, worstPoint);
}

// ---- R: kniferows.h ----
// Every check here holds whatever state the row is shipped in (the review of 2026-12-02 found the first R1 pinned the row empty, so a session's own
// rebuild would have failed it). Shipped since 2026-12-02 evening: measured, its path recorded, approved by the owner's look (kHold.approval).
float PathFarthest(int field) {
    float most = 0.0f;
    for (const kniferows::PathPoint& p : kniferows::kSlashPath)
        most = std::max(most, field == 0 ? p.gripMm : field == 1 ? p.tipMm : p.deg);
    return most;
}
void RowsRows() {
    using knifehand::Why;
    const kniferows::Hold& h = kniferows::kHold;
    const bool ready = kniferows::HoldReady() == (h.measured && h.path && h.approved) && (!h.approved || (h.measured && h.path)) &&
                       (!h.path || h.measured) && h.where && h.where[0] && (!h.approved || (h.approval && std::strstr(h.approval, "owner") != nullptr));
    // The gate as hands.cpp feeds it the row (S1 reads those lines): "knifehand 1" refused while the hold isn't measured with its path, then while its
    // pictures aren't approved, and on once HoldReady.
    knifehand::In shipped = Ready(knifehand::Mode::kOn);
    shipped.measured = h.measured && h.path;
    shipped.approved = h.approved;
    const Why why = knifehand::Step(shipped).why;
    const Why want = !(h.measured && h.path) ? Why::kUnmeasured : !h.approved ? Why::kUnapproved : Why::kNone;
    // ... each state of the row, whatever this build ships.
    bool states = true;
    for (int m = 0; m < 2; ++m)
        for (int a = 0; a < 2; ++a) {
            knifehand::In in = Ready(knifehand::Mode::kOn);
            in.measured = m != 0;
            in.approved = a != 0;
            const Why w = knifehand::Step(in).why;
            states = states && w == (!in.measured ? Why::kUnmeasured : !in.approved ? Why::kUnapproved : Why::kNone);
        }
    Report("R1", "kniferows.h's hold row and the gate agree in every state of the row: \"knifehand 1\" refused unmeasured (its rest and its path), "
                 "then unapproved, drawn only with HoldReady; shipped approved by the owner's look (2026-12-02), said who and when",
           ready && why == want && states && h.approved && why == Why::kNone,
           "measured %d path %d approved %d (%s), ready %d; knifehand 1 gives %d (%s), wanted %d; every state %d", h.measured, h.path, h.approved,
           h.approval ? h.approval : "no approval", kniferows::HoldReady(), static_cast<int>(why), knifehand::WhyWords(why), static_cast<int>(want), states);
    using kniferows::kOwed;
    const bool measured = kOwed[0].measured && kOwed[1].measured && kOwed[3].measured && kOwed[kniferows::kOwedPlace].measured;
    const bool handRow = kOwed[kniferows::kOwedHand].measured == (h.measured && h.path) && std::strstr(kOwed[kniferows::kOwedHand].from, "knifehold") != nullptr &&
                         std::strstr(kOwed[0].from, "4380") != nullptr && std::strstr(kOwed[kniferows::kOwedSwing].what, "swing") != nullptr;
    // Missing(): the hand's row while it's owed, else the swing's while that is, else none (Ready).
    const kniferows::Owed* first = !kOwed[kniferows::kOwedHand].measured ? &kOwed[kniferows::kOwedHand]
                                   : !kOwed[kniferows::kOwedSwing].measured ? &kOwed[kniferows::kOwedSwing]
                                                                            : nullptr;
    const bool missing = kniferows::Missing() == first && kniferows::Ready() == (first == nullptr);
    Report("R1", "the rows: the draws, the frame bone and the slash measured (2026-12-02), the body's place decided; the game's hand's row tied to the hold "
                 "(measured once kHold's rest is measured and its path recorded); Missing() the hand's row while owed, then the swing's",
           measured && handRow && missing, "measured %d, the hand's row %d (owed %d); Missing: %s", measured, handRow, !kOwed[kniferows::kOwedHand].measured,
           kniferows::Missing() ? kniferows::Missing()->what : "none");
    // The numbers: unmeasured, the identity and a placeholder; measured, a proper turn, the palm's middle on the grip's span, palmOnKnife and tipInHand
    // what rel gives (inverse(rel) * the palm's middle; rel * the tip: copied right), the tip within half a metre of the palm, the slash its path's
    // farthest (the turn the path's, the frame's place within a centimetre of the grip's: the farthest frame is the second slash's).
    const bool turn = std::fabs(knifehand::Det(h.rel) - 1.0f) < 1e-3f && knifehand::IsRigid(h.rel);
    bool numbers = false;
    char how[260] = "";
    if (!h.measured) {
        float id[12];
        Identity(id);
        numbers = turn && MaxDiff(h.rel, id) == 0.0f && std::strstr(h.where, "not measured yet") != nullptr && h.slashMm == 0.0f && h.slashDeg == 0.0f;
        std::snprintf(how, sizeof(how), "unmeasured: the identity and the placeholder %d", numbers);
    } else {
        float inverse[12], palm[3], tip[3];
        const bool inv = Invert(h.rel, inverse);
        Transform(inverse, knifehand::kRightPalm, palm);
        Transform(h.rel, knifehand::kTip, tip);
        const float palmOff = Dist(palm, h.palmOnKnife), tipOff = Dist(tip, h.tipInHand), reach = Dist(h.tipInHand, knifehand::kRightPalm);
        const bool grip = h.palmOnKnife[1] >= kniferows::kKnife.grip[0] && h.palmOnKnife[1] <= kniferows::kKnife.grip[1];
        const bool slash = !h.path || (std::fabs(h.slashDeg - PathFarthest(2)) < 0.05f && std::fabs(h.slashMm - PathFarthest(0)) < 10.0f);
        numbers = turn && inv && grip && palmOff < 0.002f && tipOff < 0.002f && reach < 0.5f && slash && std::strstr(h.where, "not measured yet") == nullptr;
        std::snprintf(how, sizeof(how), "measured: turn %d, the palm's y %.4f m (on the grip %d, %.2f mm off rel's), the tip %.2f mm off rel's and %.2f m from "
                                         "the palm, the slash %.1f mm %.1f degrees (the path's farthest grip %.1f mm, turn %.2f degrees)",
                      turn, h.palmOnKnife[1], grip, palmOff * 1000.0f, tipOff * 1000.0f, reach, h.slashMm, h.slashDeg, PathFarthest(0), PathFarthest(2));
    }
    std::string skin;
    const bool read = SlurpSource("src\\skin.cpp", skin);
    const bool printed = read && Has(skin, "kniferows.h kHold's numbers: rel {") && Has(skin, "palmOnKnife {") && Has(skin, "tipInHand {");
    Report("R1", "the hold's numbers as \"knifehold\"'s rest line prints them for the table (rel, palmOnKnife, tipInHand, on the palm): a proper turn, the "
                 "palm on the grip, the numbers rel gives, the slash its recorded path's farthest",
           numbers && printed, "%s; skin.cpp prints them %d", how, printed);
}

// R2: the recorded slash path's shape, as kniferows.h's comment tells it.
void RowPath() {
    using kniferows::kSlashPath;
    const int n = kniferows::kSlashPathFrames;
    bool finite = n == 108;
    for (const kniferows::PathPoint& p : kSlashPath)
        finite = finite && std::isfinite(p.gripMm) && std::isfinite(p.tipMm) && std::isfinite(p.deg) && p.gripMm >= 0.0f && p.tipMm >= 0.0f && p.deg >= 0.0f;
    bool still = true;
    for (int k = 0; k < 5 && k < n; ++k)
        still = still && kSlashPath[k].gripMm < 0.5f && kSlashPath[k].deg < 0.1f;
    const bool strike = n > 35 && kSlashPath[5].gripMm > 100.0f && kSlashPath[6].gripMm > 100.0f && kSlashPath[34].gripMm > 100.0f && kSlashPath[35].deg > 15.0f;
    bool between = true;  // (the strike's frames after its jump: 1-22 mm, under a degree)
    for (int k = 7; k < 34 && k < n; ++k)
        between = between && kSlashPath[k].gripMm < 25.0f && kSlashPath[k].deg < 1.0f;
    bool drift = n > 76;  // (the recovery: the grip coming back from about 7 cm, the turn growing to about 24 degrees)
    for (int k = 37; k < 72 && k < n; ++k)
        drift = drift && kSlashPath[k].gripMm < kSlashPath[k - 1].gripMm && kSlashPath[k].deg > kSlashPath[k - 1].deg;
    drift = drift && kSlashPath[36].gripMm > 65.0f && kSlashPath[36].gripMm < 75.0f && kSlashPath[71].deg > 23.0f && kSlashPath[71].deg < 25.0f;
    bool back = true;
    for (int k = n - 10; k < n; ++k)
        back = back && kSlashPath[k].gripMm < 2.0f && kSlashPath[k].deg < 0.5f;
    Report("R2", "kniferows.h's kSlashPath: 108 frames from the press; still its first 5; the strike's two frames and the recovery's two 10-15 cm off the "
                 "palm; between them 1-22 mm; the recovery's drift (the grip back from 7 cm, the turn up to 24 degrees); back at rest by its last 10",
           finite && still && strike && between && drift && back, "frames %d finite %d; still %d, the jumps %d, between %d, the drift %d, back %d; farthest: "
                                                                   "grip %.1f mm, tip %.1f mm, turn %.2f degrees",
           n, finite, still, strike, between, drift, back, PathFarthest(0), PathFarthest(1), PathFarthest(2));
}

// ---- R3: the recording itself ----
struct RecFrame {
    uint32_t frame = 0;
    int ms = 0;
    float knife[12] = {};
    float gloves[45][12] = {};  // (bones 0-44 of the gloves' colour draw; 23-44 the right hand)
};
// build\survey\s2_knife_allrec14.bin (the reload recorder's records: eight 32-bit words, kind = the draw's index count, its frame, eye, pass = its start
// index, loaded, spare, ms, bones; then the bones' 3x4s), frame-paired: each frame's first knife colour draw (4380 from 0) and gloves' colour draw (13755
// from 15051).
bool LoadRecording(const char* path, std::vector<RecFrame>& out) {
    FILE* f = nullptr;
    if (fopen_s(&f, path, "rb") || !f)
        return false;
    struct Knife {
        uint32_t frame;
        int ms;
        float m[12];
    };
    std::vector<Knife> knives;
    std::vector<std::pair<uint32_t, std::vector<float>>> gloves;
    std::vector<uint8_t> body;
    int32_t head[8];
    uint32_t lastKnife = 0xffffffffu, lastGloves = 0xffffffffu;
    while (std::fread(head, sizeof(head), 1, f) == 1) {
        const int32_t kind = head[0], pass = head[3], ms = head[6], bones = head[7];
        const uint32_t frame = static_cast<uint32_t>(head[1]);
        if (bones < 0 || bones > 256)
            break;
        body.resize(static_cast<size_t>(bones) * 48);
        if (bones && std::fread(body.data(), body.size(), 1, f) != 1)
            break;
        if (kind == 4380 && pass == 0 && bones >= 1 && frame != lastKnife) {
            Knife k;
            k.frame = frame, k.ms = ms;
            std::memcpy(k.m, body.data(), sizeof(k.m));
            knives.push_back(k);
            lastKnife = frame;
        } else if (kind == 13755 && pass == 15051 && bones >= 45 && frame != lastGloves) {
            std::vector<float> g(45 * 12);
            std::memcpy(g.data(), body.data(), g.size() * sizeof(float));
            gloves.emplace_back(frame, std::move(g));
            lastGloves = frame;
        }
    }
    std::fclose(f);
    size_t j = 0;
    for (const Knife& k : knives) {
        while (j < gloves.size() && gloves[j].first < k.frame)
            ++j;
        if (j < gloves.size() && gloves[j].first == k.frame) {
            RecFrame r;
            r.frame = k.frame, r.ms = k.ms;
            std::memcpy(r.knife, k.m, sizeof(r.knife));
            std::memcpy(r.gloves, gloves[j].second.data(), sizeof(r.gloves));
            out.push_back(r);
        }
    }
    return !out.empty();
}
// The mean of rigid 3x4s, its rows made orthonormal again (Gram-Schmidt), its place kept.
void MeanRigid(const std::vector<std::vector<float>>& ms, float* out) {
    double sum[12] = {};
    for (const auto& m : ms)
        for (int k = 0; k < 12; ++k)
            sum[k] += m[k];
    double m[12];
    for (int k = 0; k < 12; ++k)
        m[k] = sum[k] / static_cast<double>(ms.size());
    double r0[3] = {m[0], m[1], m[2]}, r1[3] = {m[4], m[5], m[6]};
    const double l0 = std::sqrt(r0[0] * r0[0] + r0[1] * r0[1] + r0[2] * r0[2]);
    for (double& v : r0)
        v /= l0;
    const double d = r1[0] * r0[0] + r1[1] * r0[1] + r1[2] * r0[2];
    for (int i = 0; i < 3; ++i)
        r1[i] -= d * r0[i];
    const double l1 = std::sqrt(r1[0] * r1[0] + r1[1] * r1[1] + r1[2] * r1[2]);
    for (double& v : r1)
        v /= l1;
    const double r2[3] = {r0[1] * r1[2] - r0[2] * r1[1], r0[2] * r1[0] - r0[0] * r1[2], r0[0] * r1[1] - r0[1] * r1[0]};
    const float o[12] = {static_cast<float>(r0[0]), static_cast<float>(r0[1]), static_cast<float>(r0[2]), static_cast<float>(m[3]),
                         static_cast<float>(r1[0]), static_cast<float>(r1[1]), static_cast<float>(r1[2]), static_cast<float>(m[7]),
                         static_cast<float>(r2[0]), static_cast<float>(r2[1]), static_cast<float>(r2[2]), static_cast<float>(m[11])};
    std::memcpy(out, o, sizeof(o));
}
void RowsRecording() {
    const char* path = "build\\survey\\s2_knife_allrec14.bin";
    std::vector<RecFrame> rec;
    if (!LoadRecording(path, rec)) {
        std::printf("R3   SKIP the second session's recording | %s not in the working folder (run from the project folder)\n", path);
        return;
    }
    // (a) The idle (before the first press, less 100 ms), on the palm and on the wrist.
    std::vector<std::vector<float>> onPalm, onWrist;
    for (const RecFrame& r : rec) {
        if (r.ms >= kniferows::kSlashPressMs - 100)
            continue;
        float p[12], w[12];
        knifehand::Rel(r.gloves[knifehand::kAnchor], r.knife, p);
        knifehand::Rel(r.gloves[knifehand::kWrist], r.knife, w);
        onPalm.emplace_back(p, p + 12);
        onWrist.emplace_back(w, w + 12);
    }
    float restPalm[12], restWrist[12];
    MeanRigid(onPalm, restPalm);
    MeanRigid(onWrist, restWrist);
    float palmMm = 0.0f, palmDeg = 0.0f, wristDeg = 0.0f, wristMm = 0.0f;
    for (size_t i = 0; i < onPalm.size(); ++i) {
        float mm, deg;
        knifehand::Apart(onPalm[i].data(), restPalm, &mm, &deg);
        palmMm = std::max(palmMm, mm * 1000.0f), palmDeg = std::max(palmDeg, deg);
        for (size_t j = i + 1; j < onWrist.size(); j += 7) {
            knifehand::Apart(onWrist[i].data(), onWrist[j].data(), &mm, &deg);
            wristMm = std::max(wristMm, mm * 1000.0f), wristDeg = std::max(wristDeg, deg);
        }
    }
    float restMm = 0.0f, restDeg = 0.0f;
    knifehand::Apart(restPalm, kniferows::kHold.rel, &restMm, &restDeg);
    Report("R3", "the second session's recording, frame-paired: at idle the knife on the palm within 0.1 mm (and the float's 0.05 degrees) of its rest, kHold's rest "
                 "(within 0.1 mm); on the wrist bone 37 two idle frames up to 2-3 mm and 2.2 degrees apart (why the palm)",
           rec.size() == 1007 && onPalm.size() == 185 && palmMm < 0.1f && palmDeg < 0.05f && restMm * 1000.0f < 0.1f && restDeg < 0.05f && wristDeg > 2.0f,
           "%zu frames, %zu idle; on the palm within %.3f mm and %.4f degrees, %.3f mm and %.4f degrees from kHold's; on the wrist up to %.1f mm and %.2f "
           "degrees apart",
           rec.size(), onPalm.size(), palmMm, palmDeg, restMm * 1000.0f, restDeg, wristMm, wristDeg);
    // (b) The meter over it, as "knifehold" runs it live.
    knifehand::Meter m;
    for (const RecFrame& r : rec) {
        knifehand::Sample s;
        knifehand::Note(m, r.gloves[knifehand::kAnchor], r.knife, static_cast<uint64_t>(r.ms), s);
    }
    float meterMm = 0.0f, meterDeg = 0.0f;
    knifehand::Apart(m.rest, kniferows::kHold.rel, &meterMm, &meterDeg);
    const bool meter = m.rested && m.refused == 0 && meterMm * 1000.0f < 0.5f && meterDeg < 0.2f && knifehand::RestHolds(m) && knifehand::PathSeen(m) &&
                       std::fabs(m.moveMm - kniferows::kHold.slashMm) < 1.5f && std::fabs(m.moveDeg - kniferows::kHold.slashDeg) < 0.3f;
    Report("R3", "the meter (knifehold) over the recording: the rest on the palm taken, kHold's within 0.5 mm and 0.2 degrees, holding at idle; the slashes' "
                 "path seen, its farthest kHold's slashMm and slashDeg",
           meter, "rest %d (%.2f mm, %.3f degrees from kHold's), %u left out; idle within %.1f mm and %.2f degrees (holds %d); the path up to %.1f mm and %.2f "
                  "degrees (grip %.1f mm, tip %.1f mm) over %.2f m; kHold %.1f mm, %.1f degrees",
           m.rested, meterMm * 1000.0f, meterDeg, m.refused, m.idleMm, m.idleDeg, knifehand::RestHolds(m), m.moveMm, m.moveDeg, m.moveGripMm, m.moveTipMm,
           m.knifeTravel, kniferows::kHold.slashMm, kniferows::kHold.slashDeg);
    // (c) The first slash's path, frame for frame, against kSlashPath.
    size_t press = 0;
    while (press < rec.size() && rec[press].frame != static_cast<uint32_t>(kniferows::kSlashPressFrame))
        ++press;
    float pathGrip = 0.0f, pathTip = 0.0f, pathDeg = 0.0f;
    bool consecutive = press + kniferows::kSlashPathFrames <= rec.size();
    for (int k = 0; consecutive && k < kniferows::kSlashPathFrames; ++k) {
        const RecFrame& r = rec[press + k];
        consecutive = r.frame == static_cast<uint32_t>(kniferows::kSlashPressFrame + k);
        float rel[12], grip = 0.0f, tip = 0.0f, mm = 0.0f, deg = 0.0f;
        knifehand::Rel(r.gloves[knifehand::kAnchor], r.knife, rel);
        knifehand::GripTipApart(rel, restPalm, &grip, &tip);
        knifehand::Apart(rel, restPalm, &mm, &deg);
        pathGrip = std::max(pathGrip, std::fabs(grip - kniferows::kSlashPath[k].gripMm));
        pathTip = std::max(pathTip, std::fabs(tip - kniferows::kSlashPath[k].tipMm));
        pathDeg = std::max(pathDeg, std::fabs(deg - kniferows::kSlashPath[k].deg));
    }
    Report("R3", "the first slash's path on the palm, frame for frame from its press (frame 62480): kniferows.h's kSlashPath, within its rounding (0.1 mm; the "
                 "float's 0.05 degrees on the smallest turns)",
           consecutive && pathGrip < 0.12f && pathTip < 0.12f && pathDeg < 0.05f, "frames found in a row %d; off the table by up to %.3f mm (grip), %.3f mm "
                                                                                    "(tip), %.4f degrees",
           consecutive, pathGrip, pathTip, pathDeg);
    // (d) Every frame drawn as the code draws it: the hand's table on the palm and the knife's place on it, a glove anywhere; the knife on each of the 22
    // fingers' bones as the game has it (right; the left its mirror: S * the game's * Z), the palm still at the glove; on the old wrist anchor the palm
    // turned with the game's wrist.
    std::mt19937 rng(62480);
    float glove[12];
    RandomRigid(rng, glove);
    float worstRight = 0.0f, worstLeft = 0.0f, worstPalm = 0.0f, oldPalmTurn = 0.0f;
    bool made = true;
    for (const RecFrame& r : rec) {
        float table[22][12], rel[12], drawnKnife[12], drawnLeftKnife[12];
        made = made && knifehand::HandTable(&r.gloves[0][0], table) && knifehand::Rel(r.gloves[knifehand::kAnchor], r.knife, rel);
        knifehand::Place(1, glove, rel, drawnKnife);
        knifehand::Place(0, glove, rel, drawnLeftKnife);
        float left[handpose::kBones][12];
        handpose::RightToLeft(table, left);
        for (int b = 0; b < knifehand::kBones; ++b) {
            float drawnBone[12], onDrawn[12], onGame[12];
            Compose(glove, table[b], drawnBone);
            knifehand::Rel(drawnBone, drawnKnife, onDrawn);
            knifehand::Rel(r.gloves[23 + b], r.knife, onGame);
            worstRight = std::max(worstRight, MaxDiff(onDrawn, onGame));
        }
        for (int g = 0; g < handpose::kBones; ++g) {
            float drawnBone[12], onDrawn[12], onGame[12], want[12], id[12];
            Compose(glove, left[g], drawnBone);
            knifehand::Rel(drawnBone, drawnLeftKnife, onDrawn);
            knifehand::Rel(r.gloves[handpose::kRightOfLeft[g]], r.knife, onGame);
            Identity(id);
            knifehand::Place(0, id, onGame, want);
            worstLeft = std::max(worstLeft, MaxDiff(onDrawn, want));
        }
        float palmDrawn[12];
        Compose(glove, table[knifehand::kPalm - 23], palmDrawn);
        worstPalm = std::max(worstPalm, MaxDiff(palmDrawn, glove));
        float wristTable[22][12], oldPalm[12];
        if (knifehand::HandTableOf(r.gloves[knifehand::kWrist], reinterpret_cast<const float(*)[12]>(&r.gloves[23][0]), wristTable)) {
            Compose(glove, wristTable[knifehand::kPalm - 23], oldPalm);
            oldPalmTurn = std::max(oldPalmTurn, TurnDeg(oldPalm, glove));
        }
    }
    Report("R3", "all 1007 recorded frames drawn as the code draws them: the knife on each of the 22 fingers' bones as the game has it, right and left (the "
                 "knife and the fingers move together, the slash's own moves and all), the palm still at the glove; on the old wrist anchor the palm "
                 "turned with the game's wrist",
           made && worstRight < 2e-4f && worstLeft < 2e-4f && worstPalm < 1e-4f && oldPalmTurn > 40.0f,
           "made %d; off the game's by %.2g (right), %.2g (left); the palm off the glove by %.2g; the old anchor's palm turned up to %.1f degrees", made,
           worstRight, worstLeft, worstPalm, oldPalmTurn);
}

// ---- K: the meter ----
void RowsMeter() {
    float hold[12];
    const float holdAxis[3] = {0.0f, 0.6f, 0.8f}, holdAt[3] = {-0.48f, 1.05f, 0.21f};
    Rigid(holdAxis, 1.2f, holdAt, hold);
    const auto arm = [](float t, bool slash, float* w) {
        // The game's arm: at rest swaying 2.5 mm; a slash from 0.5 s to 0.8 s sweeping 0.6 m and turning 60 degrees, back by 1.4 s.
        const float axis[3] = {0.7071f, 0.7071f, 0.0f};
        float s = 0.0f;
        if (slash && t > 0.5f)
            s = t < 0.8f ? (t - 0.5f) / 0.3f : t < 1.4f ? 1.0f - (t - 0.8f) / 0.6f : 0.0f;
        const float at[3] = {0.9f - 0.6f * s + 0.0025f * std::sin(t * 3.0f), 2.0f, 0.8f};
        Rigid(axis, 0.1f + 1.05f * s, at, w);
    };
    // The knife in the fingers through a slash, as the game's moves it: 7 cm along its blade and turned up to 24 degrees about its grip's middle (the
    // recovery's drift, kSlashPath), s from 0 to 1 and back.
    const auto inFingers = [&](float s, float* h) {
        float turn[12];
        const float axis[3] = {0.0f, 0.0f, 1.0f}, zero[3] = {0.0f, 0.0f, 0.0f};
        Rigid(axis, 0.4189f * s, zero, turn);  // (24 degrees at s = 1)
        float g[3];
        Transform(turn, knifehand::kGripMiddle, g);  // (about the grip's middle, then 7 cm along y)
        turn[3] = knifehand::kGripMiddle[0] - g[0], turn[7] = knifehand::kGripMiddle[1] - g[1] + 0.07f * s, turn[11] = knifehand::kGripMiddle[2] - g[2];
        Compose(hold, turn, h);
    };
    // Idle 1.5 s, then three slashes, the knife moving in the fingers through each.
    knifehand::Meter m;
    bool rested = false;
    float restAt = 0.0f, restNumbers[12] = {};
    uint64_t ms = 0;
    for (int f = 0; f < 72 * 6; ++f, ms += 14) {
        const float t = static_cast<float>(f) / 72.0f;
        float p[12], knife[12], h[12];
        const bool slash = t > 1.5f;
        const float tt = slash ? std::fmod(t - 1.5f, 1.5f) : t;
        arm(tt, slash, p);
        const float s = slash && tt > 0.5f && tt < 1.4f ? (tt < 0.95f ? (tt - 0.5f) / 0.45f : 1.0f - (tt - 0.95f) / 0.45f) : 0.0f;
        inFingers(s, h);
        Compose(p, h, knife);
        knifehand::Sample sm;
        knifehand::Note(m, p, knife, ms, sm);
        if (sm.rested && !rested) {
            rested = true;
            restAt = t;
            std::memcpy(restNumbers, sm.rel, sizeof(restNumbers));
        }
    }
    Report("K1", "an idle hand at 72 Hz: the rest taken after 1 s with the hold's numbers; slashes whose knife drifts 7 cm and turns 24 degrees in the fingers: "
                 "its path measured on the palm (the grip's middle, the turn), the rest holding at idle",
           rested && restAt > 0.99f && restAt < 1.1f && MaxDiff(restNumbers, hold) < 1e-4f && knifehand::PathSeen(m) && knifehand::RestHolds(m) &&
               std::fabs(m.moveGripMm - 70.0f) < 2.0f && std::fabs(m.moveDeg - 24.0f) < 0.6f,
           "rest at %.2f s (off the hold by %.2g); the path up to %.1f mm at the grip and %.2f degrees over %.2f m; idle within %.2f mm and %.2f degrees "
           "(holds %d)",
           restAt, MaxDiff(restNumbers, hold), m.moveGripMm, m.moveDeg, m.knifeTravel, m.idleMm, m.idleDeg, knifehand::RestHolds(m));
    {
        // The knife rigid in the hand through the slashes: its path none; no slash at all: no path seen (nothing proven).
        knifehand::Meter still, idle;
        ms = 0;
        for (int f = 0; f < 72 * 6; ++f, ms += 14) {
            const float t = static_cast<float>(f) / 72.0f;
            float p[12], knife[12];
            const bool slash = t > 1.5f;
            arm(slash ? std::fmod(t - 1.5f, 1.5f) : t, slash, p);
            Compose(p, hold, knife);
            knifehand::Sample sm;
            knifehand::Note(still, p, knife, ms, sm);
            float pi[12], ki[12];
            arm(t, false, pi);
            Compose(pi, hold, ki);
            knifehand::Note(idle, pi, ki, ms, sm);
        }
        Report("K1", "a knife rigid in the hand through the slashes: its path within 0.5 mm and 0.5 degree; no slash seen: no path",
               knifehand::PathSeen(still) && still.moveMm < 0.5f && still.moveDeg < 0.5f && !knifehand::PathSeen(idle) && idle.rested,
               "rigid: the path up to %.2f mm and %.2f degrees; idle: travel %.3f m, path seen %d", still.moveMm, still.moveDeg, idle.knifeTravel,
               knifehand::PathSeen(idle));
    }
    {
        // The run's pairing by milliseconds: the knife's frame with the palm of the frame before (16% of its pairs) through a slash: the knife seems to
        // move tens of centimetres on the hand, though the game's hand holds it rigidly (the run's "no glove bone moves with the knife").
        float worstMm = 0.0f, worstTranslation = 0.0f;
        float pPrev[12];
        bool havePrev = false;
        for (int f = 0; f < 72 * 2; ++f) {
            const float t = static_cast<float>(f) / 72.0f;
            float p[12], knife[12];
            arm(t, true, p);
            Compose(p, hold, knife);
            if (havePrev) {
                float rel[12], mm = 0.0f, deg = 0.0f;
                knifehand::Rel(pPrev, knife, rel);
                knifehand::Apart(rel, hold, &mm, &deg);
                worstMm = std::max(worstMm, mm * 1000.0f);
                // (The skinning matrices' places themselves: a bone 1.2 m from its joint, as the gloves' are, turned a frame's worth.)
                const float bind[3] = {0.0f, -1.2f, 0.0f};
                float a[3], b[3];
                Transform(p, bind, a);
                Transform(pPrev, bind, b);
                worstTranslation = std::max(worstTranslation, Dist(a, b));
            }
            std::memcpy(pPrev, p, sizeof(pPrev));
            havePrev = true;
        }
        Report("K1", "the run's pairing by milliseconds (the palm a frame off) through a slash: the knife seems to move centimetres on a hand that holds it "
                     "rigidly, a skinning matrix's place 1.2 m off its joint moving more",
               worstMm > 20.0f && worstTranslation > worstMm / 1000.0f, "the knife off its hold by up to %.0f mm; a 1.2 m skinning place moved %.0f mm in "
                                                                        "a frame",
               worstMm, worstTranslation * 1000.0f);
    }
    {
        // A knife the game hides (its frame scaled to 1e-4 and moved 0.3 m: the way the game hides a part), 1.3 s of the idle before any rest and 0.4 s
        // among the slashes: left out, counted, as DrawKnifePart pairs none of it (the review of 2026-12-02: the rest was taken from such a stretch, rows
        // 1e-4 long, and a hide's jump read as the knife moving on the hand). Idle 3 s, then slashes 1.5 s apart, the knife rigid in the hand.
        knifehand::Meter mh;
        bool rested = false;
        float restNumbers[12] = {};
        uint32_t hiddenFrames = 0;
        ms = 0;
        for (int f = 0; f < 72 * 9; ++f, ms += 14) {
            const float t = static_cast<float>(f) / 72.0f;
            float p[12], knife[12];
            const bool slash = t >= 3.0f;
            arm(slash ? std::fmod(t - 3.0f, 1.5f) : t, slash, p);
            Compose(p, hold, knife);
            if ((t >= 0.2f && t < 1.5f) || (t >= 6.0f && t < 6.4f)) {
                for (int i = 0; i < 3; ++i)
                    for (int j = 0; j < 3; ++j)
                        knife[i * 4 + j] *= 1e-4f;
                knife[3] += 0.3f;
                ++hiddenFrames;
            }
            knifehand::Sample s;
            knifehand::Note(mh, p, knife, ms, s);
            if (s.rested && !rested) {
                rested = true;
                std::memcpy(restNumbers, s.rel, sizeof(restNumbers));
            }
        }
        Report("K1", "a knife the game hides (scaled to 1e-4, moved 0.3 m), 1.3 s before the rest and 0.4 s among the slashes: left out and counted; the rest "
                     "the hold's, holding; no hide's jump read as a move",
               mh.refused == hiddenFrames && rested && MaxDiff(restNumbers, hold) < 1e-4f && knifehand::RestHolds(mh) && knifehand::PathSeen(mh) &&
                   mh.moveMm < 0.5f && mh.idleMm < 0.5f,
               "%u of %u hidden frames left out; rest %d (off the hold by %.2g); moving within %.2f mm, idle within %.2f mm over %.2f m; holds %d", mh.refused,
               hiddenFrames, rested, MaxDiff(restNumbers, hold), mh.moveMm, mh.idleMm, mh.knifeTravel, knifehand::RestHolds(mh));
    }
}

// ---- M5: one place a frame (knifehand::Keep, skin.cpp's DrawKnifePart and KnifeGameHand) ----
void RowsFrame() {
    std::mt19937 rng(1202);
    // Each frame f the game's palm P_f, its hand (each of 23-44 at P_f * F_r) and the knife at P_f * H_f, the hold H_f moving 3 mm and 2 degrees a frame
    // (the game's slash moves it more). As the game draws a frame: view 1's depth pass, its colour pass (paired anew with this frame's gloves), view 2's
    // alike; the glove's fingers read between frames (PairHand). Frames 1-20 drawn; 21-23 none of the knife's colour draws pair.
    knifehand::Keep k;
    float fingers[22][12];
    for (int r = 0; r < 22; ++r)
        RandomRigid(rng, fingers[r], 0.05f);
    float relOf[24][12], anchorOf[24][12];
    float handOf[24][22][12];
    const float axis[3] = {0.0f, 0.6f, 0.8f};
    for (int f = 0; f < 24; ++f) {
        const float at[3] = {-0.48f + 0.003f * static_cast<float>(f), 1.05f, 0.21f};
        Rigid(axis, 1.2f + 0.0349f * static_cast<float>(f), at, relOf[f]);
        RandomRigid(rng, anchorOf[f]);
        for (int r = 0; r < 22; ++r)
            Compose(anchorOf[f], fingers[r], handOf[f][r]);
    }
    float worstWithin = 0.0f, worstPrev = 0.0f, worstFingers = 0.0f, oldWay = 0.0f;
    bool firstNone = true, fingersEach = true, lasts = true;
    for (int f = 1; f < 24; ++f) {
        // Between frames: the glove's fingers for frame f (hands.cpp's Update).
        float table[22][12];
        const bool haveTable = knifehand::PairHand(k.pair, static_cast<uint32_t>(f), table);
        float placed[4][12];
        int n = 0;
        for (int view = 0; view < 2; ++view)
            for (int pass = 0; pass < 2; ++pass) {  // depth, then colour
                knifehand::BeginDraw(k, static_cast<uint32_t>(f));
                if (pass == 1 && f <= 20)
                    knifehand::Take(k, static_cast<uint32_t>(f), relOf[f], anchorOf[f], handOf[f]);
                float r[12];
                if (knifehand::DrawRel(k, static_cast<uint32_t>(f), r))
                    std::memcpy(placed[n++], r, sizeof(r));
            }
        if (f == 1) {
            firstNone = n == 0 && !haveTable;  // (no pair before the first frame's colour draw: drawn nowhere with knifehand on, Hide)
            continue;
        }
        // Frames 2-22 have the pair of the frame before (21 and 22: frame 20's, lasting 2 frames); 23 none.
        const int pairFrame = f <= 21 ? f - 1 : 20;
        if (f == 23) {
            lasts = lasts && n == 0 && !haveTable && !knifehand::Paired(k.pair, static_cast<uint32_t>(f));
            continue;
        }
        lasts = lasts && n == 4 && haveTable && knifehand::Paired(k.pair, static_cast<uint32_t>(f));
        for (int i = 0; i < n; ++i) {
            worstWithin = std::max(worstWithin, MaxDiff(placed[i], placed[0]));
            worstPrev = std::max(worstPrev, MaxDiff(placed[i], relOf[pairFrame]));
        }
        // The fingers drawn this frame: that same pair's hand on its palm (each of 23-44 back to F_r).
        if (haveTable)
            for (int r = 0; r < 22; ++r)
                worstFingers = std::max(worstFingers, MaxDiff(table[r], fingers[r]));
        else
            fingersEach = false;
        // (The first way: the colour pass by its own fresh pairing, the depth pass by the frame before's.)
        if (f <= 20)
            oldWay = std::max(oldWay, MaxDiff(relOf[f], relOf[f - 1]));
    }
    Report("M5", "one place a frame: a hold moving 3 mm and 2 degrees a frame, each view's depth pass before its colour pass: every draw of a frame by the "
                 "frame before's one pair, the glove's fingers that pair's hand; nothing before the first pair; a pair lasting 2 frames, then none",
           firstNone && lasts && fingersEach && worstWithin == 0.0f && worstPrev < 1e-6f && worstFingers < 2e-5f && oldWay > 0.002f,
           "first frame none %d; lasting %d; within a frame %.2g apart, off the frame before's pair %.2g, the fingers %.2g (each %d); the first way's passes "
           "apart by %.4f",
           firstNone, lasts, worstWithin, worstPrev, worstFingers, fingersEach, oldWay);
}

// ---- S: the wiring ----
void RowsSource() {
    std::string skin, hands;
    const bool readSkin = SlurpSource("src\\skin.cpp", skin), readHands = SlurpSource("src\\hands.cpp", hands);
    if (!readSkin || !readHands) {
        Report("S1", "src\\skin.cpp and src\\hands.cpp read", false, "skin %d hands %d (beside the build folder, nor in the working folder)", readSkin,
               readHands);
        return;
    }
    // The words: knifehand by WordAt, test / test left / a number; the default (on: knifehand::kDefault) when the line goes and with no file, and at the
    // start; knifehold alike, off.
    const std::string read = BodyOf(skin, "void ReadWeaponSelection() {");
    const bool words = Has(read, "weaponwords::WordAt(line, \"knifehand\")") && Has(read, "weaponwords::WordAt(rest, \"test\")") &&
                       Has(read, "weaponwords::WordAt(rest, \"left\")") && Has(read, "weaponwords::WordAt(line, \"knifehold\")") &&
                       Has(read, "if (!sawKnifeHand)\n        SetKnifeHand(static_cast<int>(knifehand::kDefault), false);") &&
                       Has(read, "if (!sawKnifeHold)\n        StartKnifeHold(0.0f);") &&
                       Has(read, "int mode = static_cast<int>(knifehand::kDefault);") && Has(read, "weaponwords::WordAt(rest, \"path\") != nullptr") &&
                       Has(read, "weaponwords::WordAt(rest, \"loose\") != nullptr") && Has(skin, "std::atomic<bool> g_knifeHandLoose{false};") &&
                       Has(BodyOf(skin, "bool KnifeHandLoose() {"), "return g_knifeHandLoose.load(std::memory_order_relaxed);") &&
                       Has(skin, "std::atomic<bool> g_knifeHandPath{knifehand::kHoldDefault == knifehand::Hold::kPath};") &&
                       Has(BodyOf(skin, "bool DrawKnifePart(int which, ID3D11DeviceContext* ctx, UINT count, UINT start, INT base, int d) {"),
                           "    if (haveRel)\n        knifehand::HeldRel(g_knifeHandPath.load(std::memory_order_relaxed) ? knifehand::Hold::kPath : knifehand::Hold::kSteady, rel, rel, draw.machete);") &&
                       Before(read, "if (!GetFileAttributesExW(path, GetFileExInfoStandard, &info)) {", "SetKnifeHand(static_cast<int>(knifehand::kDefault), false);  // (the knife in the hand as with no line") &&
                       Has(skin, "std::atomic<int> g_knifeHandMode{static_cast<int>(knifehand::kDefault)};") && Has(skin, "std::atomic<bool> g_knifeHideNow{false};") &&
                       knifehand::kDefault == knifehand::Mode::kOn;
    // (knifehold's line read again with weapon.txt written for a picture: the measurement goes on, never restarted by it.)
    const std::string hold = BodyOf(skin, "void StartKnifeHold(float seconds) {");
    const bool once = Has(hold, "if (n == s_line)\n        return;") && Has(hold, "g_knifeMeter = knifehand::Meter{};");
    // (The mode said once at the first read whatever it is: with no line the default would otherwise never be said, and the runbook looks for it.)
    const std::string setHand = BodyOf(skin, "void SetKnifeHand(int mode, bool left, bool path = knifehand::kHoldDefault == knifehand::Hold::kPath, bool loose = false) {");
    const bool saidOnce = Has(setHand, "static bool s_said = false;\n    if (was == mode && leftWas == left && s_said)\n        return;\n    s_said = true;");
    Report("S1", "skin.cpp's words: \"knifehand 0/1/test [left] [path] [loose]\" and \"knifehold N\" (WordAt), every knife draw held still unless path, "
                 "the knife in the hand on by default (no line, the line taken out, no file, at the start; the hide off at the start), its mode said at the "
                 "first read; knifehold's same line read again (weapon.txt written for a picture) never restarting its measurement",
           words && once && saidOnce, "words %d, knifehold once %d, the mode said at the first read %d", words, once, saidOnce);
    // The draws: the knife's before the arms and held guns, the game's hand read from the gloves before anything moves them, DrawLauncherRig left out with
    // the knife in a hand, DrawArms let in by it, SetHands' knifeHand, knifeHide and its frame.
    const std::string draw = BodyOf(skin, "void DrawIndexed(int which, ID3D11DeviceContext* ctx, UINT count, UINT start, INT base) {");
    const bool order = Before(draw, "knifehand::DrawOf(count, start, base); kd >= 0 && DrawKnifePart(", "const ArmDraw* arms = FindArmDraw(key);") &&
                       Before(draw, "NoteKnifeGameHand(key);", "rig = g_knifeHandsNow.load(std::memory_order_relaxed) < 0 && DrawLauncherRig(") &&
                       Before(draw, "rig = g_knifeHandsNow.load(std::memory_order_relaxed) < 0 && DrawLauncherRig(", "else if (DrawHeldPart(which, ctx, count, start, base))") &&
                       Has(draw, "if (arms == &kArmDraws[0])\n                NoteKnifeGameHand(key);");
    const std::string note = BodyOf(skin, "void NoteKnifeGameHand(const DrawKey& key) {");
    const bool palmRead = Has(note, "std::memcpy(h.palm, b + knifehand::kAnchor * 12, sizeof(h.palm));") && Has(note, "std::memcpy(h.wrist, b + knifehand::kWrist * 12, sizeof(h.wrist));");
    const std::string arms = BodyOf(skin, "bool DrawArms(int which, ID3D11DeviceContext* ctx, UINT count, UINT start, INT base, const ArmDraw& draw) {");
    const bool gate = Has(arms, "!DrawnLately(g_rifleDrawn, g_rifleFrame) && g_knifeHandsNow.load(std::memory_order_relaxed) < 0 &&") &&
                      Has(arms, "const bool leftFolds = t.gunLying || t.stowed || t.knifeHand >= 0 || throwHold || t.emptyHands;") && Has(arms, "} else if (leftFolds) {") &&
                      Has(arms, "else if (t.left || leftFolds)") && Has(arms, "if (draw.roles[0] == 'G' && KnifeInAHand())\n        return true;");
    const std::string set = BodyOf(skin, "void SetHands(const HandTargets* targets) {");
    const bool hands0 = Has(set, "g_knifeHandsNow.store(targets && (targets->knifeHand == 0 || targets->knifeHand == 1) ? targets->knifeHand : -1") &&
                        Has(set, "g_knifeHideNow.store(targets && targets->knifeHide, std::memory_order_relaxed);") &&
                        Has(set, "g_knifeHandsFrame.store(g_frameSerial.load(std::memory_order_relaxed), std::memory_order_relaxed);");
    const std::string part = BodyOf(skin, "bool DrawKnifePart(int which, ID3D11DeviceContext* ctx, UINT count, UINT start, INT base, int d) {");
    const bool placed = Has(part, "if (draw.machete && !(skin::MacheteInHand() && skin::DimaArmsLately()))\n        return MacheteOnDima(ctx, draw);") &&
                        Has(part, "if (!draw.measured)\n        return false;") && Has(part, "if (stencil != kFirstPersonStencil)") && Has(part, "knifehand::Place(side, hand, r, bones + b * 12);") &&
                        Has(part, "if (t.rightGlove != skin::kRightOwn)\n                return true;") &&
                        Has(part, "if (side < 0)\n        return g_knifeHideNow.load(std::memory_order_relaxed);") &&
                        Has(part, "if (!haveKnife || !haveRel || !knifehand::IsRigid(knife))\n        return true;") &&
                        Has(part, "if (knifehand::IsRigid(game) && knifehand::Rel(h.palm, game, r) && knifehand::IsRigid(r))\n                knifehand::Take(k.keep, frame, r, h.palm, h.bones);");
    // One place a frame: latched at the frame's first knife draw before its own pairing, every draw by it; the fingers by the same pair.
    const std::string gameHand = BodyOf(skin, "bool KnifeGameHand(float (*table)[12]) {");
    const bool oneFrame = Before(part, "knifehand::BeginDraw(k.keep, frame);", "knifehand::Take(k.keep, frame, r, h.palm, h.bones);") &&
                          Has(part, "haveRel = knifehand::DrawRel(k.keep, frame, rel);") &&
                          Has(gameHand, "knifehand::PairHand(pair, g_frameSerial.load(std::memory_order_relaxed), out)") && Has(gameHand, "pair = g_knifeKept.keep.pair;");
    Report("S1", "skin.cpp's draws: the knife's before the arms and held guns (measured draws only, the first-person stencil, the knife's hand's glove), the "
                 "game's right hand and palm read before the gloves move, one place a frame on the palm (latched before the pairing, the fingers by the same "
                 "pair), drawn nowhere while hidden or placeless, no gun's rig with the knife in a hand, DrawArms let in (the left folded away unseen), "
                 "SetHands' hand, hide and frame",
           order && palmRead && gate && hands0 && placed && oneFrame, "order %d, palm read %d, DrawArms %d, SetHands %d, DrawKnifePart %d, one place a frame %d",
           order, palmRead, gate, hands0, placed, oneFrame);
    // A gun's own draws while the knife is still in a hand (a switch's first frame of it): drawn nowhere, after their stamps (the next frame's gate sees
    // the gun drawn), in DrawGun, DrawLauncher and DrawHeldPart; KnifeInAHand by fresh targets only.
    const std::string gun = BodyOf(skin, "bool DrawGun(int which, ID3D11DeviceContext* ctx, UINT count, UINT start, INT base, size_t pass) {");
    const std::string launcher = BodyOf(skin, "bool DrawLauncher(int which, ID3D11DeviceContext* ctx, UINT count, UINT start, INT base, const DrawKey& key) {");
    const std::string held = BodyOf(skin, "bool DrawHeldPart(int which, ID3D11DeviceContext* ctx, UINT count, UINT start, INT base) {");
    const std::string inHand = BodyOf(skin, "bool KnifeInAHand() {");
    const char* guard = "if (KnifeInAHand())\n        return true;";
    const bool guns = Before(gun, "g_rifleFrame = g_frameSerial.load(std::memory_order_relaxed);", guard) &&
                      Before(gun, "g_rifleBodySeen.store(true, std::memory_order_relaxed);", guard) &&
                      Before(launcher, "g_launcherFrame = g_frameSerial.load(std::memory_order_relaxed);", guard) &&
                      Before(held, "g_heldFrame = frameNow;", guard) && Has(inHand, "g_knifeHandsNow.load(std::memory_order_relaxed) >= 0 &&") &&
                      Has(inHand, "- g_knifeHandsFrame.load(std::memory_order_relaxed) <= 2;");
    // ... and only the player's own: each guard after its own check of the bones (PlayersOwn), so another soldier's sight or launcher tube, or any other
    // draw with one of the rifle's parts' keys (the reticle's 12 indices from 0), is drawn as the game draws it while the knife is held (the review of
    // fd7d996: DrawArms' guard came before its check).
    const char* own = "!PlayersOwn(u.bytes)";
    const bool owns = Before(arms, "if (!u.resource || u.bytes.size() != kGloveUploadSize || !PlayersOwn(u.bytes)) {",
                             "if (draw.roles[0] == 'G' && KnifeInAHand())\n        return true;") &&
                      Before(gun, own, guard) && Before(launcher, own, guard) && Before(held, own, guard);
    Report("S1", "skin.cpp: the player's own gun's draws (the rifle and its parts, a launcher, a held gun) drawn nowhere while the fresh targets still have "
                 "the knife in a hand, after the stamps that say it's drawn (never the gun in the knife's hand: the second session's R_knife2gun film), and "
                 "each only after its check that the bones are the player's own (another soldier's sight never hidden by it)",
           guns && owns, "guards %d, after the player's own check %d", guns, owns);
    // The wait for a first pair (Hide's limit): skin.cpp counts the knife shown with no pair standing at its colour draw, after its own pairing, and gives
    // it to hands.cpp (KnifeUnpairedFrames), which feeds the gate's In before Hide and says once when the wait is given up.
    const std::string unpairedBody = BodyOf(skin, "int KnifeUnpairedFrames() {");
    const std::string stepWait = BodyOf(hands, "void KnifeInHandStep(skin::HandTargets& t) {");
    const bool wait = Before(part, "knifehand::Take(k.keep, frame, r, h.palm, h.bones);", "knifehand::NoteShown(k.unpaired, k.keep.pair, frame);") &&
                      Has(part, "if (draw.frame && start == 0 && knifehand::IsRigid(game))\n            knifehand::NoteShown(k.unpaired, k.keep.pair, frame);") &&
                      Before(part, "knifehand::NoteShown(k.unpaired, k.keep.pair, frame);", "if (side < 0)\n        return g_knifeHideNow.load(std::memory_order_relaxed);") &&
                      Has(unpairedBody, "knifehand::UnpairedFrames(g_knifeKept.unpaired, g_knifeKept.keep.pair, g_frameSerial.load(std::memory_order_relaxed));") &&
                      Before(stepWait, "in.unpaired = in.mode != knifehand::Mode::kOff ? skin::KnifeUnpairedFrames() : 0;", "const knifehand::Gate gate = knifehand::Step(in);") &&
                      Before(stepWait, "t.knifeHide = knifehand::Hide(in, gate, s_hadHand);", "const bool waitOver = knifehand::WaitOver(in, gate, s_hadHand);") &&
                      Before(stepWait, "const bool waitOver = knifehand::WaitOver(in, gate, s_hadHand);", "s_hadHand = true;") &&
                      Has(stepWait, "if (waitOver && !s_waitOverWas)");
    Report("S1", "the wait for a first pair wired: skin.cpp counts the knife shown with no pair (its colour draw, after its own pairing, before the hide), "
                 "hands.cpp feeds the count to the gate's In before Hide (its own hadHand) and says once when the wait is given up",
           wait, "wired %d", wait);
    // hands.cpp: free hands asleep for the knife; the stand-in's mirror; the gate after the stand-in's left, before the right glove; the right glove's
    // knife branch while asleep; the bridge left out for it; the hold from kniferows.h; Hide.
    const std::string update = BodyOf(hands, "void Update(const XrPosef& head) {");
    const bool step = Before(update, "input::StandInLeftPose(standIn)", "KnifeInHandStep(t);") && Before(update, "KnifeInHandStep(t);", "RightGlove(t, fromHead, toView, work);") &&
                      Before(update, "RightGlove(t, fromHead, toView, work);", "PlaceForearms(t, fromHead, toView,") &&
                      Has(update, "if (g_bridgeOk && nowMs - g_noneSince <= most && !KnifeBridgeOff())") &&
                      Before(update, "const bool knifeMirror = skin::KnifeHandMode() != 0 &&", "KnifeInHandStep(t);") &&
                      Before(update, "knifehand::Mirror(g_rightFree, t.leftPose);", "KnifeInHandStep(t);") &&
                      Has(update, "if (knifeMirror)\n            knifehand::Mirror(g_rightFree, t.leftPose);\n        static bool s_mirrorWas = false;");
    const std::string free = BodyOf(hands, "void FreeHands(skin::HandTargets& t, const float* fromHead, const float* toView, float dt) {");
    const std::string takes = BodyOf(hands, "bool KnifeTakesHands() {");
    const bool asleep = Before(free, "const bool knifeTakes = KnifeTakesHands();", "skin::LatestSeenFrom(seenFrom, seenOrigin) && !knifeTakes;") &&
                        Before(free, "skin::LatestSeenFrom(seenFrom, seenOrigin) && !knifeTakes;", "g_freeOn = enabled;") &&
                        Has(takes, "return knifehand::TakesHands(in);") && Has(takes, "in.paired = skin::KnifePaired();") &&
                        Has(takes, "if (in.mode == knifehand::Mode::kOff)\n        return false;");
    const std::string right = BodyOf(hands, "void RightGlove(skin::HandTargets& t, const float* fromHead, const float* toView, const RightWork& work) {");
    const bool branch = Before(right, "if (!g_freeOn && g_knifeInHand >= 0) {", "if (!g_freeOn) {") && Has(right, "KnifeRightGlove(t);") &&
                        Has(right, "t.rightGlove = skin::kRightHidden;  // (the knife in the left hand, the right not seen");
    const std::string stepBody = BodyOf(hands, "void KnifeInHandStep(skin::HandTargets& t) {");
    const bool holdRow = Has(stepBody, "const kniferows::Hold& row = kniferows::HoldOf(in.machete);") && Has(stepBody, "in.measured = row.measured && row.path;") &&
                         Has(stepBody, "in.approved = in.machete ? in.macheteOn : row.approved;") &&
                         Has(stepBody, "handpose::RightToLeft(g_knifeFirm, t.leftFingers);") && Has(stepBody, "t.knifeHand = g_knifeInHand;") &&
                         Before(stepBody, "g_knifeInHand = gate.on() ? gate.hand : -1;", "knifehand::GloveHand(") &&
                         Before(stepBody, "knifehand::GloveHand(", "handpose::RightToLeft(g_knifeFirm, t.leftFingers);") &&
                         Has(stepBody, "knifehand::GloveHand(skin::KnifeHandPath() ? knifehand::Hold::kPath : knifehand::Hold::kSteady, !skin::KnifeHandLoose(), g_knifeTable, g_knifeFirm,\n                             in.machete);") &&
                         !Has(hands, "knifehand::FirmHand(g_knifeTable, g_knifeTable)") && !Has(stepBody, "knifehand::FirmHand(") &&
                         Has(stepBody, "t.knifeHide = knifehand::Hide(in, gate, s_hadHand);") &&
                         Has(stepBody, "in.gloves = in.mode != knifehand::Mode::kOff && skin::KnifeGlovesSeen();") &&
                         Has(stepBody, "in.freeHands = g_freeOn || (gunAgo >= 0 && gunAgo <= knifehand::kGunFrames);");
    // The knife going away: last frame's hand into the gate (before g_knifeInHand is set again), the game's hand read for it too.
    const bool going = Before(stepBody, "in.lastHand = g_knifeInHand;", "const knifehand::Gate gate = knifehand::Step(in);") &&
                       Before(stepBody, "const knifehand::Gate gate = knifehand::Step(in);", "g_knifeInHand = gate.on() ? gate.hand : -1;") &&
                       Has(stepBody, "in.gameHand = in.mode != knifehand::Mode::kOff && (in.knifeUp || in.lastHand >= 0 || s_hadHand) && skin::KnifeGameHand(g_knifeTable);");
    const std::string knifeRight = BodyOf(hands, "void KnifeRightGlove(skin::HandTargets& t) {");
    const bool glove = Has(knifeRight, "std::memcpy(t.rightGlovePose, g_rightFree, sizeof(t.rightGlovePose));") &&
                       Has(knifeRight, "std::memcpy(t.rightFingers, g_knifeFirm, sizeof(t.rightFingers));") && Has(knifeRight, "t.rightGlove = skin::kRightOwn;");
    // The left forearm's cuff: not widened on the knife's left hand (its glove the game's own hand mirrored, at width 1), as on the game's own left.
    // (LeftWidth(): grip.txt's leftwidth with weapon.txt "leftlikeright 0", the glove's own 1 by default; 2026-12-09.)
    const std::string forearms = BodyOf(hands, "void PlaceForearms(skin::HandTargets& t, const float* fromHead, const float* toView, bool standIn,");
    const bool cuff = Has(forearms, "handpose::CuffWiden(rig || t.knifeHand == 0 ? 1.0f : 1.0f + (LeftWidth() - 1.0f) * (1.0f - g_gripBlend), cuff);");
    Report("S1", "hands.cpp: free hands asleep for the knife (KnifeTakesHands, before they decide); the stand-in's left mirrored while the knife is up; the "
                 "gate after the stand-in's left and before the right glove and the arms, last frame's hand into it, Hide; the right glove's knife branch "
                 "while asleep, hidden unseen; the bridge left out for it; the hold row from kniferows.h (measured, its path); the knife's glove drawn with "
                 "the game's hand made firmer (GloveHand afresh from the game's own each frame, right and left; \"knifehand loose\" and \"path\" the "
                 "game's own); the left cuff unwidened",
           step && asleep && branch && holdRow && going && glove && cuff, "order and mirror %d, asleep %d, branch %d, hold %d, going %d, glove %d, cuff %d",
           step, asleep, branch, holdRow, going, glove, cuff);
    // input.cpp's line as the knife first comes up: the knife in the hand's own state (the mode, the hold row and HoldReady), never Missing()'s first row
    // (once the hold is filled in that's the swing's speed, which doesn't gate the hand).
    std::string input;
    const bool readInput = SlurpSource("src\\input.cpp", input);
    const std::string say = BodyOf(input, "void KnifeSay(const knifeprompt::Out& o, const knifeprompt::In& in) {");
    const bool line = readInput && Has(say, "const int mode = skin::KnifeHandMode();") && Has(say, "kniferows::kOwed[kniferows::kOwedHand]") &&
                      Has(say, "kniferows::HoldReady()") && Has(say, "kniferows::kHold.path") && Has(say, "in.melee == knifeprompt::Melee::kMachete") &&
                      !Has(say, "kniferows::Missing()");
    Report("S1", "input.cpp's line as the knife first comes up: the mode and the hold row (measured, its path, approved) that gate the knife in the hand, the "
                 "machete's draws, never Missing()'s first row",
           line, "input.cpp %s, the line %d", readInput ? "read" : "NOT FOUND", line);
}

// ---- F: the grip made firmer (kniferows.h kGrip, knifehand::FirmHand) ----
// A file of the game's (a dump, the recording) from the working folder's build\, else from the build folder this program is in (its own dumps:
// gamesounds --mesh writes the knife's there).
std::string FindData(const char* underBuild) {
    const std::string here = std::string("build\\") + underBuild;
    if (GetFileAttributesA(here.c_str()) != INVALID_FILE_ATTRIBUTES)
        return here;
    char self[MAX_PATH] = {};
    const DWORD n = GetModuleFileNameA(nullptr, self, MAX_PATH);
    if (n > 0 && n < MAX_PATH) {
        std::string dir(self, n);
        const size_t exe = dir.find_last_of("\\/");
        if (exe != std::string::npos) {
            const std::string there = dir.substr(0, exe + 1) + underBuild;
            if (GetFileAttributesA(there.c_str()) != INVALID_FILE_ATTRIBUTES)
                return there;
        }
    }
    return {};
}
std::string FolderOf(const std::string& file) {
    const size_t at = file.find_last_of("\\/");
    return at == std::string::npos ? std::string(".") : file.substr(0, at);
}
void RowsGrip() {
    // F2 (pure): FirmHand turns each finger at its joints by kGrip as the fitting tool did (knifegrip::Bent), from the game's table into another; the
    // palm, the wrist and the cuff as they were; every bone rigid; the game's own table untouched (made afresh each frame, never closed twice); the
    // bends modest (the knuckles 4 degrees at most, the others within the tool's -30 to 60, the thumb's base the game's).
    {
        std::mt19937 rng(2026);
        float game[knifehand::kBones][12], firm[knifehand::kBones][12], tool[knifehand::kBones][12], keep[knifehand::kBones][12];
        for (auto& b : game)
            RandomRigid(rng, b);
        std::memcpy(keep, game, sizeof(keep));
        knifehand::FirmHand(game, firm);
        knifegrip::Bent(game, kniferows::kGrip.bend, tool);
        float same = 0.0f, still = 0.0f, rigid = 0.0f, moved = 0.0f;
        for (int b = 0; b < knifehand::kBones; ++b) {
            same = std::max(same, MaxDiff(firm[b], tool[b]));
            rigid = std::max(rigid, std::fabs(knifehand::Det(firm[b]) - 1.0f));
            moved = std::max(moved, MaxDiff(firm[b], game[b]));
        }
        for (const int b : {knifehand::kPalm, knifehand::kWrist, 44})
            still = std::max(still, MaxDiff(firm[b - 23], game[b - 23]));
        const bool untouched = std::memcmp(keep, game, sizeof(keep)) == 0;
        bool modest = kniferows::kGrip.bend[0][0] == 0.0f;
        for (int f = 0; f < 5; ++f)
            for (int j = 0; j < 3; ++j) {
                const float a = kniferows::kGrip.bend[f][j];
                modest = modest && std::isfinite(a) && (j == 0 ? std::fabs(a) <= 4.0f : a >= -30.0f && a <= 60.0f);
            }
        Report("F2", "the firmer hand (knifehand::FirmHand): kGrip's turns at each finger's joints as the fitting tool made them, the palm, wrist and cuff "
                     "as the game's, every bone rigid, the game's own table untouched; the bends modest (knuckles 4 degrees at most, the thumb's base none)",
               same < 1e-6f && still == 0.0f && rigid < 1e-4f && untouched && moved > 1e-3f && modest && kniferows::GripHolds(),
               "off the tool's %.2g; palm, wrist, cuff moved %.2g; determinant off 1 by %.2g; the game's table untouched %d; fingers moved up to %.3f; modest %d",
               same, still, rigid, untouched, moved, modest);
    }
    // F1 (the game's meshes; SKIP, never passed, without them): the game's own idle hold on the knife (the recording's 185 idle frames) and the same made
    // firmer, each finger's skin measured against the knife's own mesh: the game's has the rest of each finger 2-12 mm off the handle and the thumb's
    // tip 53 mm off; made firmer every finger's middle and last segment on it (within 1.5 mm off or into it), the first segments never deeper than the
    // game's own less 1 mm, the palm as it was; kGrip's before and after rows the numbers measured (within 0.15 mm).
    const std::string rec = FindData("survey\\s2_knife_allrec14.bin"), gloves = FindData("mesh_13755_15051_vb0.bin"),
                      knife = FindData("knife\\mesh_4380_0_vb0.bin");
    knifegrip::Idle idle;
    std::vector<knifegrip::Vertex> glove;
    std::vector<int> tris;
    knifegrip::Knife k;
    if (rec.empty() || gloves.empty() || knife.empty() || !knifegrip::LoadIdle(rec.c_str(), idle) || !knifegrip::LoadRightGlove(FolderOf(gloves), glove, tris) ||
        !knifegrip::LoadKnife(FolderOf(knife), k)) {
        std::printf("F1   SKIP the grip on the game's meshes | the recording %s, the gloves' dump %s, the knife's %s (gamesounds --mesh "
                    "weapons/knife/knife_1p_mesh --out build\\knife)\n",
                    rec.empty() ? "NOT FOUND" : "found", gloves.empty() ? "NOT FOUND" : "found", knife.empty() ? "NOT FOUND" : "found");
        return;
    }
    float firm[knifehand::kBones][12];
    knifehand::FirmHand(idle.hand, firm);
    const knifegrip::Gaps before = knifegrip::Measure(glove, idle.hand, idle.rel, k), after = knifegrip::Measure(glove, firm, idle.rel, k);
    bool onHandle = true, notDeeper = true, rows = true;
    float worstOff = -1e9f, worstIn = 1e9f, rowOff = 0.0f;
    for (int f = 0; f < 5; ++f) {
        for (int s = 0; s < 3; ++s) {
            const float a = after.seg[f][s] * 1000.0f, b = before.seg[f][s] * 1000.0f;
            rowOff = std::max({rowOff, std::fabs(a - kniferows::kGrip.after[f][s]), std::fabs(b - kniferows::kGrip.before[f][s])});
            if (s >= 1) {
                onHandle = onHandle && a <= 1.5f && a >= -1.5f;
                worstOff = std::max(worstOff, a), worstIn = std::min(worstIn, a);
            }
        }
        notDeeper = notDeeper && after.seg[f][0] >= before.seg[f][0] - 0.001f;
    }
    rows = rowOff <= 0.15f;
    const bool gameOff = before.seg[0][2] > 0.04f && before.seg[2][2] > 0.004f && before.seg[4][2] > 0.01f;  // (what the owner saw: the tips off)
    // (The palm's skin as it was: its vertices weighted partly to a finger's first bone move a hair with a knuckle's turn.)
    const bool palm = std::fabs(after.palm - before.palm) < 0.0005f;
    Report("F1", "the grip on the game's own meshes: the game's idle hold has the fingers' tips off the knife's handle (the thumb's 53 mm); made firmer every "
                 "finger's middle and last segment on the handle (within 1.5 mm off or into it), the first segments no deeper than the game's own less "
                 "1 mm, the palm as it was (within 0.5 mm); kniferows.h kGrip's rows the numbers measured",
           idle.frames == 185 && gameOff && onHandle && notDeeper && palm && rows,
           "%d idle frames; the game's tips off: thumb %.1f, middle %.1f, little %.1f mm; made firmer the middle and last segments from %.2f into to %.2f mm off; "
           "first segments no deeper %d; the palm %.2f mm into it (the game's %.2f); kGrip's rows within %.2f mm",
           idle.frames, before.seg[0][2] * 1000.0f, before.seg[2][2] * 1000.0f, before.seg[4][2] * 1000.0f, worstIn, worstOff, notDeeper, -after.palm * 1000.0f,
           -before.palm * 1000.0f, rowOff);
}

// ---- N: the knife never leaves the hand (knifehand.h's Hold) ----
void RowsHeld() {
    // N2 (pure): held still (the default) every draw's place is kHold's rest whatever the pair says, the glove drawn with kHoldHand; "knifehand path"
    // the pair's own; kHoldHand the game's palm bones the identity, every bone rigid; the words: "path" read, the default steady.
    {
        std::mt19937 rng(17);
        float pairRel[12], rel[12], same[12];
        RandomRigid(rng, pairRel);
        knifehand::HeldRel(knifehand::Hold::kSteady, pairRel, rel);
        const bool steady = std::memcmp(rel, kniferows::kHold.rel, sizeof(rel)) == 0;
        knifehand::HeldRel(knifehand::Hold::kPath, pairRel, rel);
        std::memcpy(same, pairRel, sizeof(same));
        knifehand::HeldRel(knifehand::Hold::kPath, same, same);  // (in place, as skin.cpp calls it)
        const bool path = std::memcmp(rel, pairRel, sizeof(rel)) == 0 && std::memcmp(same, pairRel, sizeof(same)) == 0;
        float pairHand[knifehand::kBones][12];
        for (auto& b : pairHand)
            RandomRigid(rng, b);
        const bool hands = knifehand::HeldHand(knifehand::Hold::kSteady, pairHand) == kniferows::kHoldHand &&
                           knifehand::HeldHand(knifehand::Hold::kPath, pairHand) == pairHand;
        float rigid = 0.0f, palm = 0.0f;
        for (int b = 0; b < knifehand::kBones; ++b)
            rigid = std::max(rigid, std::fabs(knifehand::Det(kniferows::kHoldHand[b]) - 1.0f));
        float identity[12];
        Identity(identity);
        for (const int b : {23, 24, 28, 30, 32, 35})  // (the bones that ride the palm in the game's hold: its own and the fingers' in the palm)
            palm = std::max(palm, MaxDiff(kniferows::kHoldHand[b - 23], identity));
        Report("N2", "held still by default: every draw of the knife at kHold's rest on the palm whatever the game's pair says, its glove drawn with the "
                     "game's idle hand (kHoldHand: the palm's bones the identity, every bone rigid); \"knifehand path\" the pair's own, in place too",
               knifehand::kHoldDefault == knifehand::Hold::kSteady && steady && path && hands && rigid < 1e-4f && palm < 1e-5f,
               "default steady %d; steady %d, path %d, hands %d; kHoldHand off rigid %.2g, its palm bones off the identity %.2g",
               knifehand::kHoldDefault == knifehand::Hold::kSteady, steady, path, hands, rigid, palm);
    }
    // N3 (pure; the settle after the reviews of 1c43a51): the glove's hand (GloveHand): held still and firm (the default) the idle hand made firmer, as
    // FirmHand makes it; "knifehand loose" the idle hand as the game has it (the comparison picture, the way back if a finger looks wrong); "knifehand
    // path" the pair's own as the game has it, never bent (kGrip was fitted on the idle hold alone, never on the slash's frames, whose knife moves 12-14 cm
    // in the fingers), loose or not; the pair's own table never touched.
    {
        std::mt19937 rng(31);
        float pairHand[knifehand::kBones][12], keep[knifehand::kBones][12], out[knifehand::kBones][12], firmIdle[knifehand::kBones][12];
        for (auto& b : pairHand)
            RandomRigid(rng, b);
        std::memcpy(keep, pairHand, sizeof(keep));
        knifehand::FirmHand(kniferows::kHoldHand, firmIdle);
        knifehand::GloveHand(knifehand::Hold::kSteady, true, pairHand, out);
        const bool firm = std::memcmp(out, firmIdle, sizeof(out)) == 0;
        knifehand::GloveHand(knifehand::Hold::kSteady, false, pairHand, out);
        const bool loose = std::memcmp(out, kniferows::kHoldHand, sizeof(out)) == 0;
        knifehand::GloveHand(knifehand::Hold::kPath, true, pairHand, out);
        const bool pathFirm = std::memcmp(out, pairHand, sizeof(out)) == 0;
        knifehand::GloveHand(knifehand::Hold::kPath, false, pairHand, out);
        const bool pathLoose = std::memcmp(out, pairHand, sizeof(out)) == 0;
        const bool untouched = std::memcmp(keep, pairHand, sizeof(keep)) == 0;
        const bool differs = std::memcmp(firmIdle, kniferows::kHoldHand, sizeof(firmIdle)) != 0;  // (firm is a change: loose is the game's own)
        Report("N3", "the glove's hand: held still the game's idle hand made firm (the default) or, with \"knifehand loose\", as the game has it; with "
                     "\"knifehand path\" the pair's own as the game has it, never bent (kGrip fitted on the idle hold alone); the pair's table untouched",
               firm && loose && pathFirm && pathLoose && untouched && differs, "firm %d, loose %d, path %d (loose %d), untouched %d, firm differs %d", firm,
               loose, pathFirm, pathLoose, untouched, differs);
    }
    // N1 (the recording; SKIP without it): every one of its 1007 frames, two slashes among them, drawn as the code draws it held still: the knife's place
    // in the glove the same at every frame (0 mm, 0 degrees from its rest), the fingers too; the old way (the path) moved it up to 147 mm and 25 degrees in
    // the fingers; kHoldHand the recording's idle hand (within 0.1 mm and 0.05 degrees a bone).
    const std::string rec = FindData("survey\\s2_knife_allrec14.bin");
    knifegrip::Idle idle;
    std::vector<RecFrame> frames;
    if (rec.empty() || !LoadRecording(rec.c_str(), frames) || !knifegrip::LoadIdle(rec.c_str(), idle)) {
        std::printf("N1   SKIP the knife held through the recorded slashes | build\\survey\\s2_knife_allrec14.bin not found (the working folder's build, "
                    "nor beside this program)\n");
        return;
    }
    std::mt19937 rng(62480);
    float glove[12];
    RandomRigid(rng, glove);
    float restDrawn[12];
    knifehand::Place(1, glove, kniferows::kHold.rel, restDrawn);
    float heldMm = 0.0f, heldDeg = 0.0f, pathMm = 0.0f, pathDeg = 0.0f, fingers = 0.0f;
    float firmRest[knifehand::kBones][12];
    knifehand::FirmHand(kniferows::kHoldHand, firmRest);
    for (const RecFrame& r : frames) {
        float pairRel[12], rel[12], drawn[12], mm = 0.0f, deg = 0.0f, table[knifehand::kBones][12], firm[knifehand::kBones][12];
        if (!knifehand::Rel(r.gloves[knifehand::kAnchor], r.knife, pairRel) || !knifehand::HandTable(&r.gloves[0][0], table))
            continue;
        knifehand::HeldRel(knifehand::Hold::kSteady, pairRel, rel);
        knifehand::Place(1, glove, rel, drawn);
        knifehand::Apart(drawn, restDrawn, &mm, &deg);
        heldMm = std::max(heldMm, mm * 1000.0f), heldDeg = std::max(heldDeg, deg);
        knifehand::FirmHand(knifehand::HeldHand(knifehand::Hold::kSteady, table), firm);
        for (int b = 0; b < knifehand::kBones; ++b)
            fingers = std::max(fingers, MaxDiff(firm[b], firmRest[b]));
        knifehand::HeldRel(knifehand::Hold::kPath, pairRel, rel);
        knifehand::Place(1, glove, rel, drawn);
        knifehand::Apart(drawn, restDrawn, &mm, &deg);
        pathMm = std::max(pathMm, mm * 1000.0f), pathDeg = std::max(pathDeg, deg);
    }
    float handMm = 0.0f, handDeg = 0.0f;
    for (int b = 0; b < knifehand::kBones; ++b) {
        float mm = 0.0f, deg = 0.0f;
        knifehand::Apart(idle.hand[b], kniferows::kHoldHand[b], &mm, &deg);
        handMm = std::max(handMm, mm * 1000.0f), handDeg = std::max(handDeg, deg);
    }
    Report("N1", "the knife never leaves the hand: every recorded frame (two slashes) drawn held still, the knife at its rest in the glove and the fingers "
                 "the same at every frame; the old way moved it in the fingers; kHoldHand the recording's idle hand",
           frames.size() == 1007 && heldMm < 1e-3f && heldDeg < 1e-3f && fingers == 0.0f && pathMm > 140.0f && pathDeg > 25.0f && handMm < 0.1f &&
               handDeg < 0.05f,
           "%zu frames; held: the knife off its rest by %.4f mm and %.4f degrees, the fingers by %.2g; the path: up to %.1f mm and %.1f degrees; kHoldHand "
           "off the recording's idle by %.3f mm and %.4f degrees",
           frames.size(), heldMm, heldDeg, fingers, pathMm, pathDeg, handMm, handDeg);
}

// ---- MA: Dima's machete in the hand (Comrades: kniferows.h's machete rows, knifehand.h's MacheteOn; docs/research/knife.md section 9) ----
void RowsMachete() {
    using knifehand::Why;
    const kniferows::Hold& h = kniferows::kMacheteHold;
    // MA1 (pure): the rows and the one switch, whatever this build ships (approved or not: kMacheteApproval alone says).
    {
        float inverse[12], palmOn[3], tip[3], rows = 0.0f;
        const bool inv = knifehand::Invert(h.rel, inverse);
        knifehand::Transform(inverse, knifehand::kRightPalm, palmOn);
        knifehand::Transform(h.rel, kniferows::kMacheteTip, tip);
        for (int i = 0; i < 3; ++i)
            rows = std::max(rows, std::fabs(std::sqrt(h.rel[i * 4] * h.rel[i * 4] + h.rel[i * 4 + 1] * h.rel[i * 4 + 1] + h.rel[i * 4 + 2] * h.rel[i * 4 + 2]) - 1.0f));
        const bool proper = inv && rows < 2e-3f && std::fabs(knifehand::Det(h.rel) - 1.0f) < 5e-3f;
        const float palmOff = Dist(palmOn, h.palmOnKnife), tipOff = Dist(tip, h.tipInHand);
        const bool onGrip = h.palmOnKnife[1] > kniferows::kMachete.grip[0] && h.palmOnKnife[1] < kniferows::kMachete.grip[1];
        float farMm = 0.0f, farDeg = 0.0f;
        for (const kniferows::PathPoint& p : kniferows::kMacheteSlashPath)
            farMm = std::max(farMm, p.gripMm), farDeg = std::max(farDeg, p.deg);
        const bool slash = std::fabs(h.slashDeg - farDeg) < 0.05f && std::fabs(h.slashMm - farMm) < 10.0f;
        float knifeMm = 0.0f, knifeDeg = 0.0f;
        knifehand::Apart(h.rel, kniferows::kHold.rel, &knifeMm, &knifeDeg);
        const bool sameAnimation = knifeMm < 0.0005f && knifeDeg < 0.1f;  // (the game's knife animation on the machete: 0.062 mm, 0.000 degrees)
        const bool says = h.approved == (kniferows::kMacheteApproval != nullptr) && h.approval == kniferows::kMacheteApproval && h.measured && h.path &&
                          h.where && std::strstr(h.where, "Comrades") != nullptr;
        const bool word = knifehand::MacheteOn(knifehand::kMacheteFollow) == kniferows::MacheteHoldReady() && knifehand::MacheteOn(1) &&
                          !knifehand::MacheteOn(0) && kniferows::MacheteHoldReady() == (h.measured && h.path && h.approved) &&
                          &kniferows::HoldOf(true) == &kniferows::kMacheteHold && &kniferows::HoldOf(false) == &kniferows::kHold &&
                          kniferows::HandOf(true) == kniferows::kMacheteHoldHand && &kniferows::GripOf(true) == &kniferows::kMacheteGrip;
        Report("MA1", "kniferows.h's machete rows: measured and its slash recorded (Comrades, 2026-12-09), approved by kMacheteApproval alone (the one "
                      "switch: no machetehand line follows it, 1 films it, 0 never); its rest a proper turn, the palm's middle on its grip, palmOnKnife "
                      "and tipInHand as rel gives them, the slash its path's farthest; the knife's own rest (the game's same animation)",
               proper && palmOff < 0.0005f && tipOff < 0.0005f && onGrip && slash && sameAnimation && says && word && kniferows::MacheteGripHolds(),
               "proper %d; palmOnKnife %.2f mm, tipInHand %.2f mm off; the palm on the grip %d (y %.4f); slash %.1f mm %.2f degrees, the path's %.1f %.2f; "
               "the knife's rest %.3f mm %.3f degrees away; %s (%s); with no line: %s",
               proper, palmOff * 1000.0f, tipOff * 1000.0f, onGrip, h.palmOnKnife[1], h.slashMm, h.slashDeg, farMm, farDeg, knifeMm * 1000.0f, knifeDeg,
               h.approved ? "APPROVED" : "not approved", h.approval ? h.approval : "kMacheteApproval null: the owner's look owed",
               knifehand::MacheteOn(knifehand::kMacheteFollow) ? "in the hand" : "the game's own ways, as before");
    }
    // MA2 (pure): kMacheteSlashPath, the knife's slash again: frames 0-1 the strike's jump, 2-27 within 25 mm and 1 degree, 29 the recovery's jump,
    // 32-66 the drift (the grip coming back, the turn growing), within 2 degrees by frame 79, at its rest by its last.
    {
        const kniferows::PathPoint* p = kniferows::kMacheteSlashPath;
        const int n = kniferows::kMacheteSlashPathFrames;
        const bool strike = n == 102 && p[0].gripMm > 100.0f && p[1].gripMm > 100.0f && p[0].deg < 12.0f;
        bool between = n == 102;
        for (int k = 2; between && k <= 27; ++k)
            between = p[k].gripMm < 25.0f && p[k].deg < 1.0f;
        const bool recovery = n == 102 && p[29].gripMm > 140.0f && p[29].deg > 25.0f && p[30].gripMm > 60.0f;
        bool drift = n == 102;
        for (int k = 32; drift && k <= 66; ++k)
            drift = p[k].gripMm < p[k - 1].gripMm && p[k].deg > p[k - 1].deg;
        const bool back = n == 102 && p[79].deg < 2.0f && p[n - 1].gripMm < 0.2f && p[n - 1].deg < 0.05f;
        Report("MA2", "kMacheteSlashPath: 102 frames from the first move, the knife's slash again (the strike's jump, the strike within 25 mm, the "
                      "recovery's jump, the drift turning to 24 degrees, within 2 degrees by frame 79, at rest by its last)",
               strike && between && recovery && drift && back, "frames %d; strike %d, between %d, recovery %d, drift %d, back %d (the last %.1f mm %.2f "
               "degrees)", n, strike, between, recovery, drift, back, p[n - 1].gripMm, p[n - 1].deg);
    }
    // MA3 (pure): the gate with Dima's machete up, as hands.cpp feeds it (its row's measured, approved = its switch): its switch off refused (said why),
    // in the knife's test too, nothing hidden nor waited for, free hands never put to sleep for it; on: in the right hand, the hip's left, free hands
    // asleep, hidden while coming; going: kept; the knife's own gate as before; "knifehand 0": neither.
    {
        knifehand::In in = Ready(knifehand::Mode::kOn);
        in.machete = true;
        in.measured = h.measured && h.path;
        knifehand::In off = in;
        off.macheteOn = off.approved = false;
        const knifehand::Gate gOff = knifehand::Step(off);
        knifehand::In test = off;
        test.mode = knifehand::Mode::kTest;
        const knifehand::Gate gTest = knifehand::Step(test);
        knifehand::In comingOff = off;
        comingOff.freeHands = true;
        const knifehand::Gate gComingOff = knifehand::Step(comingOff);
        const bool offQuiet = !knifehand::Hide(comingOff, gComingOff, false) && !knifehand::WaitOver(comingOff, gComingOff, false) &&
                              !knifehand::Hide(off, gOff, true);
        knifehand::TakeIn take;
        take.mode = knifehand::Mode::kOn;
        take.knifeUp = take.drawsMeasured = take.paired = take.handsOn = true;
        take.machete = true;
        take.macheteOn = take.ready = false;
        const bool takesOff = knifehand::TakesHands(take);
        knifehand::TakeIn takeTest = take;
        takeTest.mode = knifehand::Mode::kTest;
        const bool takesTestOff = knifehand::TakesHands(takeTest);
        knifehand::In on = in;
        on.macheteOn = on.approved = true;
        const knifehand::Gate gOn = knifehand::Step(on);
        knifehand::In onLeft = on;
        onLeft.hand = 0;
        const knifehand::Gate gLeft = knifehand::Step(onLeft);
        take.macheteOn = take.ready = true;
        const bool takesOn = knifehand::TakesHands(take);
        knifehand::In comingOn = on;
        comingOn.freeHands = true;
        const bool hides = knifehand::Hide(comingOn, knifehand::Step(comingOn), false);
        knifehand::In going = on;
        going.knifeUp = going.drawsMeasured = false;
        going.lastHand = 1;
        const knifehand::Gate gGoing = knifehand::Step(going);
        knifehand::In knife = Ready(knifehand::Mode::kOn);
        knife.measured = kniferows::kHold.measured && kniferows::kHold.path;
        knife.approved = kniferows::kHold.approved;
        const knifehand::Gate gKnife = knifehand::Step(knife);
        knifehand::In none = on;
        none.mode = knifehand::Mode::kOff;
        const knifehand::Gate gNone = knifehand::Step(none);
        Report("MA3", "the gate with Dima's machete up: its switch off refused (\"the machete in the hand is off\"), in the knife's test too, nothing hidden "
                      "nor waited for, free hands never asleep for it; on: in the right hand, the hip's left, free hands asleep, hidden while coming; "
                      "going: kept in last frame's hand; the knife's gate as before; knifehand 0: neither",
               gOff.why == Why::kMacheteOff && gTest.why == Why::kMacheteOff && gComingOff.why == Why::kMacheteOff && offQuiet && !takesOff && !takesTestOff &&
                   gOn.on() && gOn.hand == 1 && gLeft.on() && gLeft.hand == 0 && takesOn && hides && gGoing.on() && gGoing.hand == 1 && gKnife.on() &&
                   gNone.why == Why::kOff && std::strstr(knifehand::WhyWords(Why::kMacheteOff), "machetehand 1") != nullptr,
               "off: %s; the test %d; quiet %d; free hands asleep off %d (test %d), on %d; on: hand %d, the hip's left %d; hides coming %d; going %d; the "
               "knife %d; knifehand 0 %d",
               knifehand::WhyWords(gOff.why), static_cast<int>(gTest.why), offQuiet, takesOff, takesTestOff, takesOn, gOn.hand, gLeft.hand, hides, gGoing.hand,
               gKnife.on(), static_cast<int>(gNone.why));
    }
    // MA4 (pure): the hold drawn by it: HeldRel at kMacheteHold's rest for the machete's draws (the knife's at kHold's), the pair's own on the path; the
    // glove with kMacheteHoldHand made firmer by kMacheteGrip (FirmHand: the tool's own bend, knifegrip::Bent; the palm, wrist and cuff as they were,
    // every bone rigid; the bends within the fit's bounds: the knuckles -10 to 15 degrees, the thumb's base 40 at most, the rest -30 to 60), "loose" the
    // game's own; the knife's glove as before.
    {
        float pair[12], relM[12], relK[12], relP[12];
        std::mt19937 rng(1209);
        RandomRigid(rng, pair, 0.3f);
        knifehand::HeldRel(knifehand::Hold::kSteady, pair, relM, true);
        knifehand::HeldRel(knifehand::Hold::kSteady, pair, relK, false);
        knifehand::HeldRel(knifehand::Hold::kPath, pair, relP, true);
        const bool rels = std::memcmp(relM, h.rel, sizeof(relM)) == 0 && std::memcmp(relK, kniferows::kHold.rel, sizeof(relK)) == 0 &&
                          std::memcmp(relP, pair, sizeof(relP)) == 0;
        float game[knifehand::kBones][12], firm[knifehand::kBones][12], tool[knifehand::kBones][12], loose[knifehand::kBones][12], knifeGlove[knifehand::kBones][12],
            knifeFirm[knifehand::kBones][12];
        for (auto& b : game)
            RandomRigid(rng, b);
        knifehand::GloveHand(knifehand::Hold::kSteady, true, game, firm, true);
        knifegrip::Bent(kniferows::kMacheteHoldHand, kniferows::kMacheteGrip.bend, tool);
        knifehand::GloveHand(knifehand::Hold::kSteady, false, game, loose, true);
        knifehand::GloveHand(knifehand::Hold::kSteady, true, game, knifeGlove, false);
        knifehand::FirmHand(kniferows::kHoldHand, knifeFirm);
        float same = 0.0f, still = 0.0f, rigid = 0.0f;
        for (int b = 0; b < knifehand::kBones; ++b) {
            same = std::max(same, MaxDiff(firm[b], tool[b]));
            rigid = std::max(rigid, std::fabs(knifehand::Det(firm[b]) - 1.0f));
        }
        for (const int b : {knifehand::kPalm, knifehand::kWrist, 44})
            still = std::max(still, MaxDiff(firm[b - 23], kniferows::kMacheteHoldHand[b - 23]));
        const bool looseOwn = std::memcmp(loose, kniferows::kMacheteHoldHand, sizeof(loose)) == 0;
        const bool knifeAsBefore = std::memcmp(knifeGlove, knifeFirm, sizeof(knifeGlove)) == 0;
        bool bounds = true;
        for (int f = 0; f < 5; ++f)
            for (int j = 0; j < 3; ++j) {
                const float a = kniferows::kMacheteGrip.bend[f][j];
                bounds = bounds && std::isfinite(a) &&
                         (f == 0 && j == 0 ? std::fabs(a) <= 40.0f : j == 0 ? a >= -10.0f && a <= 15.0f : a >= -30.0f && a <= 60.0f);
            }
        Report("MA4", "the machete's hold as drawn: its draws at kMacheteHold's rest (the knife's at kHold's, the path the pair's own); its glove "
                      "kMacheteHoldHand made firmer by kMacheteGrip as the fitting tool bends it (the palm, wrist and cuff as they were, every bone rigid, "
                      "the bends within the fit's bounds), loose the game's own; the knife's glove as before",
               rels && same < 1e-6f && still == 0.0f && rigid < 1e-4f && looseOwn && knifeAsBefore && bounds,
               "rests %d; off the tool's %.2g; palm, wrist, cuff moved %.2g; determinant off 1 by %.2g; loose the game's %d; the knife's as before %d; bounds %d",
               rels, same, still, rigid, looseOwn, knifeAsBefore, bounds);
    }
    // MA5 (the recording, build\survey\Machete_idle_slash.bin; SKIP, never passed, without it): frame-paired as DrawKnifePart pairs (Dima's hands' row
    // read before the machete's colour draw of its frame): every machete frame paired; the idle hold kMacheteHold's rest and kMacheteHoldHand; the first
    // slash's path kMacheteSlashPath's frame for frame; and every frame drawn as the code draws it on the game's own palm (the steady hold): at idle the
    // drawn machete on the game's own within a few mm (its tip, grip and pommel), right and left (the left a proper turn, the right's mirror image).
    const std::string rec = FindData("survey\\Machete_idle_slash.bin");
    std::vector<knifegrip::MachetePair> pairs;
    knifegrip::MacheteRead read;
    if (rec.empty() || !knifegrip::LoadMachetePairs(rec.c_str(), pairs, read)) {
        std::printf("MA5  SKIP the machete's recording | %s (Comrades, 2026-12-09: build\\survey\\Machete_idle_slash.bin)\n",
                    rec.empty() ? "NOT FOUND" : "not read");
    } else {
        const int start = knifegrip::SlashStart(pairs);
        knifegrip::Idle idle;
        const bool haveIdle = start > 0 && knifegrip::MacheteIdle(pairs, pairs[static_cast<size_t>(start)].ms, idle);
        float restMm = 0.0f, restDeg = 0.0f, handMm = 0.0f, handDeg = 0.0f;
        knifehand::Apart(idle.rel, h.rel, &restMm, &restDeg);
        for (int b = 0; b < knifehand::kBones; ++b) {
            float mm = 0.0f, deg = 0.0f;
            knifehand::Apart(idle.hand[b], kniferows::kMacheteHoldHand[b], &mm, &deg);
            handMm = std::max(handMm, mm), handDeg = std::max(handDeg, deg);
        }
        float pathGrip = 0.0f, pathTip = 0.0f, pathDeg = 0.0f;
        int pathFrames = 0;
        float idleOff = 0.0f, slashOff = 0.0f, mirrorOff = 0.0f, detLeft = 2.0f;
        const uint32_t first = start >= 0 ? pairs[static_cast<size_t>(start)].frame : 0;
        const int idleBefore = start >= 0 ? pairs[static_cast<size_t>(start)].ms - knifegrip::kIdleMarginMs : 0;
        for (const knifegrip::MachetePair& p : pairs) {
            const int k = static_cast<int>(p.frame - first);
            if (start >= 0 && p.frame >= first && k < kniferows::kMacheteSlashPathFrames) {
                float grip = 0.0f, tip = 0.0f, deg = 0.0f;
                knifegrip::MacheteApart(p.rel, idle.rel, &grip, &tip, &deg);
                const kniferows::PathPoint& q = kniferows::kMacheteSlashPath[k];
                pathGrip = std::max(pathGrip, std::fabs(grip - q.gripMm)), pathTip = std::max(pathTip, std::fabs(tip - q.tipMm));
                pathDeg = std::max(pathDeg, std::fabs(deg - q.deg));
                ++pathFrames;
            }
            float inverse[12], palm[12], rel[12], right[12], mirrored[12], left[12];
            if (!knifehand::Invert(p.rel, inverse))
                continue;
            knifehand::Compose(p.machete, inverse, palm);  // (the game's own palm that frame: the machete * inverse(its rel))
            knifehand::HeldRel(knifehand::Hold::kSteady, p.rel, rel, true);
            knifehand::Place(1, palm, rel, right);
            knifehand::Mirror(palm, mirrored);
            knifehand::Place(0, mirrored, rel, left);
            detLeft = std::min(detLeft, knifehand::Det(left));
            float off = 0.0f;
            for (const float* point : {kniferows::kMacheteTip, kniferows::kMacheteGripMiddle, kniferows::kMachetePommel}) {
                float a[3], b[3], c[3];
                const float z[3] = {point[0], point[1], -point[2]};
                knifehand::Transform(right, point, a);
                knifehand::Transform(p.machete, point, b);
                off = std::max(off, Dist(a, b));
                knifehand::Transform(left, z, c);
                a[0] = -a[0];
                mirrorOff = std::max(mirrorOff, Dist(a, c));
            }
            if (p.ms < idleBefore)
                idleOff = std::max(idleOff, off);
            else
                slashOff = std::max(slashOff, off);
        }
        const bool paired = read.paired == read.macheteFrames && read.macheteFrames >= 800 && read.rowsStale == 0;
        const bool rest = haveIdle && idle.frames >= 300 && restMm < 0.0001f && restDeg < 0.05f && handMm < 0.0001f && handDeg < 0.1f;
        const bool path = pathFrames == kniferows::kMacheteSlashPathFrames && pathGrip < 0.06f && pathTip < 0.06f && pathDeg < 0.006f;
        const bool placed = idleOff < 0.003f && std::fabs(detLeft - 1.0f) < 5e-3f && mirrorOff < 0.0001f;
        Report("MA5", "the machete's recording (Comrades, 2026-12-09), frame-paired as DrawKnifePart pairs: every machete frame paired; its idle hold "
                      "kMacheteHold's rest and kMacheteHoldHand; its first slash kMacheteSlashPath's frame for frame; drawn as the code draws it on the "
                      "game's own palm (held still): at idle within a few mm of the game's own machete, the left a proper turn and the right's mirror image",
               paired && rest && path && placed,
               "%d of %d machete frames paired (his hands' rows: %d fresh, %d stale); %d idle frames: the rest %.3f mm %.3f degrees, the hand %.3f mm %.3f "
               "degrees from the rows; the slash %d frames within %.3f mm (grip), %.3f mm (tip), %.4f degrees; drawn at idle within %.2f mm of the game's "
               "(held still through the slash: up to %.0f mm off the game's own path); the left's determinant %.4f, off the mirror %.2g m",
               read.paired, read.macheteFrames, read.rowsFresh, read.rowsStale, idle.frames, restMm * 1000.0f, restDeg, handMm * 1000.0f, handDeg, pathFrames,
               pathGrip, pathTip, pathDeg, idleOff * 1000.0f, slashOff * 1000.0f, detLeft, mirrorOff);
    }
    // MA6 (the game's meshes; SKIP, never passed, without them): the grip on Dima's own right hand (build\gamemesh\arms1p_rus_mesh: his gloves' and
    // fingers' draws, at their own width, the fingers whole) and the machete's mesh (build\machete): the game's own idle hold (kMacheteHoldHand on
    // kMacheteHold's rest) has the thumb through the pommel's end; made firmer (kMacheteGrip) every finger's middle and last segment on the handle
    // within 1.5 mm, the first segments no deeper than the game's own less 1 mm, the palm no deeper (within 1 mm); the guard clear (no vertex of the hand
    // in it, the nearest skin over 15 mm from it); kMacheteGrip's before and after rows the numbers measured (within 0.15 mm).
    const std::string handDump = FindData("gamemesh\\arms1p_rus_mesh\\mesh_9684_6759_vb0.bin"), bladeDump = FindData("machete\\mesh_3990_0_vb0.bin");
    std::vector<knifegrip::Vertex> hand;
    std::vector<int> tris;
    knifegrip::Knife blade, guard;
    const float gLo = kniferows::kMachete.guard[0] - 0.001f, gHi = kniferows::kMachete.guard[1] + 0.001f;
    if (handDump.empty() || bladeDump.empty() || !knifegrip::LoadDimaRightHand(FolderOf(handDump), hand, tris) ||
        !knifegrip::LoadKnife(FolderOf(bladeDump), blade, kniferows::kMachete) || !knifegrip::LoadKnife(FolderOf(bladeDump), guard, kniferows::kMachete, gLo, gHi)) {
        std::printf("MA6  SKIP the machete's grip on Dima's hand | his arms' dump %s (gamesounds --mesh characters/arms/arms1p_ru/arms1p_rus_mesh --out "
                    "build\\gamemesh\\arms1p_rus_mesh), the machete's %s (gamesounds --mesh weapons/machete/machete_1p_mesh --out build\\machete)\n",
                    handDump.empty() ? "NOT FOUND" : "found", bladeDump.empty() ? "NOT FOUND" : "found");
        return;
    }
    float firm[knifehand::kBones][12];
    knifehand::FirmHand(kniferows::kMacheteHoldHand, firm, true);
    const knifegrip::Gaps before = knifegrip::Measure(hand, kniferows::kMacheteHoldHand, h.rel, blade),
                          after = knifegrip::Measure(hand, firm, h.rel, blade);
    bool onHandle = true, notDeeper = true;
    float worstOff = -1e9f, worstIn = 1e9f, rowOff = 0.0f;
    for (int f = 0; f < 5; ++f) {
        for (int s = 0; s < 3; ++s) {
            const float a = after.seg[f][s] * 1000.0f, b = before.seg[f][s] * 1000.0f;
            rowOff = std::max({rowOff, std::fabs(a - kniferows::kMacheteGrip.after[f][s]), std::fabs(b - kniferows::kMacheteGrip.before[f][s])});
            if (s >= 1) {
                onHandle = onHandle && a <= 1.5f && a >= -1.5f;
                worstOff = std::max(worstOff, a), worstIn = std::min(worstIn, a);
            }
        }
        notDeeper = notDeeper && after.seg[f][0] >= before.seg[f][0] - 0.001f;
    }
    const knifegrip::Near guardBefore = knifegrip::NearPart(hand, kniferows::kMacheteHoldHand, h.rel, guard, blade, gLo, gHi),
                         guardAfter = knifegrip::NearPart(hand, firm, h.rel, guard, blade, gLo, gHi);
    const bool thumbThrough = before.seg[0][1] < -0.008f;  // (the game's own: 11 mm through the pommel's end)
    // (The palm no deeper, within 1 mm of the game's own: the thumb's base turned 36 degrees moves the skin at its root, weighted partly to the thumb's
    // first bone, half a millimetre out of the handle.)
    const bool palm = after.palm >= before.palm - 0.0001f && std::fabs(after.palm - before.palm) < 0.001f;
    const bool guardClear = guardBefore.inside == 0 && guardAfter.inside == 0 && guardBefore.metres > 0.015f && guardAfter.metres > 0.015f;
    Report("MA6", "the machete's grip on Dima's own hand and the machete's mesh: the game's idle hold has the thumb through the pommel's end; made firmer "
                  "every finger's middle and last segment on the handle (within 1.5 mm), the first segments no deeper than the game's own less 1 mm, the "
                  "palm no deeper (within 1 mm), the guard clear (no vertex in it, the skin over 15 mm away); kMacheteGrip's rows the numbers measured",
           hand.size() > 3000 && thumbThrough && onHandle && notDeeper && palm && guardClear && rowOff <= 0.15f,
           "his hand %zu vertices; the game's thumb %.1f mm into the machete; made firmer the middle and last segments from %.2f into to %.2f mm off; first "
           "segments no deeper %d; the palm %.2f mm into it (the game's %.2f); the guard: %.1f mm and %.1f mm from the skin, %d and %d vertices in it; "
           "kMacheteGrip's rows within %.2f mm",
           hand.size(), -before.seg[0][1] * 1000.0f, worstIn, worstOff, notDeeper, -after.palm * 1000.0f, -before.palm * 1000.0f, guardBefore.metres * 1000.0f,
           guardAfter.metres * 1000.0f, guardBefore.inside, guardAfter.inside, rowOff);
}

// MS: the machete's wiring, read from src\skin.cpp, src\hands.cpp, src\input.cpp and src\knifehip.h beside the build folder (else the working folder's):
// the word "machetehand" (0/1; no line, no file and at the start: kMacheteFollow, kniferows.h kMacheteApproval decides) and MacheteInHand ("knifehand"
// not 0); DrawKnifePart: the machete's draws the knife's way only with it on, on Dima's levels, else MacheteOnDima as before, at its own rest; their
// frame noted on his levels only; hands.cpp: the blade (the game's weapon while up, the last one's going), its row's measured and its switch the gate's
// approval, its glove by its own hand and grip, free hands asleep for it only with it on, the rib's In::machete, the switch's bridge left out for it as
// for the knife whatever its switch (as before it was made: with it off his own empty hands take its frames straight), the strike's blade its own;
// input.cpp's first line by its switch.
void RowsMacheteSource() {
    std::string skin, hands, input;
    const bool readAll = SlurpSource("src\\skin.cpp", skin) && SlurpSource("src\\hands.cpp", hands) && SlurpSource("src\\input.cpp", input);
    if (!readAll) {
        Report("MS", "src\\skin.cpp, src\\hands.cpp and src\\input.cpp read", false, "not found beside the build folder, nor in the working folder");
        return;
    }
    const std::string read = BodyOf(skin, "void ReadWeaponSelection() {");
    const std::string inHand = BodyOf(skin, "bool MacheteInHand() {");
    const bool words = Has(read, "weaponwords::WordAt(line, \"machetehand\")") && Has(read, "SetMacheteHand(word ? 1 : 0);") &&
                       Has(read, "if (!sawMacheteHand)\n        SetMacheteHand(knifehand::kMacheteFollow);") &&
                       Before(read, "if (!GetFileAttributesExW(path, GetFileExInfoStandard, &info)) {", "SetMacheteHand(knifehand::kMacheteFollow);  // (Dima's machete as with no line") &&
                       Has(skin, "std::atomic<int> g_macheteHandWord{knifehand::kMacheteFollow};") &&
                       Has(inHand, "g_knifeHandMode.load(std::memory_order_relaxed) != static_cast<int>(knifehand::Mode::kOff) &&") &&
                       Has(inHand, "knifehand::MacheteOn(g_macheteHandWord.load(std::memory_order_relaxed));");
    const std::string part = BodyOf(skin, "bool DrawKnifePart(int which, ID3D11DeviceContext* ctx, UINT count, UINT start, INT base, int d) {");
    const std::string note = BodyOf(skin, "void NoteKnifeDrawn(ID3D11DeviceContext* ctx, int d) {");
    const bool draws = Before(part, "if (draw.machete && !(skin::MacheteInHand() && skin::DimaArmsLately()))\n        return MacheteOnDima(ctx, draw);",
                              "knifehand::BeginDraw(k.keep, frame);") &&
                       Has(part, "knifehand::Hold::kSteady, rel, rel, draw.machete);") &&
                       Has(note, "(draw.machete && !skin::DimaArmsLately())");
    const std::string step = BodyOf(hands, "void KnifeInHandStep(skin::HandTargets& t) {");
    const std::string takes = BodyOf(hands, "bool KnifeTakesHands() {");
    const std::string hip = BodyOf(hands, "void KnifeHipStep(const holster::Frame& hf, const grasp::Frame& f, bool enabled, bool seatedNow) {");
    const std::string bridge = BodyOf(hands, "bool KnifeBridgeOff() {");
    const bool blade = Has(step, "if (in.knifeUp && slotkeys::Melee(kind))\n        g_knifeMachete = kind == slotkeys::Kind::kMachete;") &&
                       Has(step, "in.machete = g_knifeMachete;") && Has(step, "in.macheteOn = skin::MacheteInHand();") &&
                       Before(step, "in.approved = in.machete ? in.macheteOn : row.approved;", "const knifehand::Gate gate = knifehand::Step(in);") &&
                       Has(step, "g_knifeTable, g_knifeFirm,\n                             in.machete);") &&
                       Has(takes, "in.macheteOn = skin::MacheteInHand();") && Has(takes, "in.ready = in.machete ? in.macheteOn : kniferows::HoldReady();") &&
                       Before(hip, "in.machete = skin::MacheteInHand();", "const knifehip::Out o = knifehip::Step(g_knifeHip, in);") &&
                       Has(bridge, "return g_knifeHandNow.load(std::memory_order_relaxed) >= 0 &&") && !Has(bridge, "Machete");
    const std::string say = BodyOf(input, "void KnifeSay(const knifeprompt::Out& o, const knifeprompt::In& in) {");
    const bool line = Has(say, "if (in.melee == knifeprompt::Melee::kMachete) {\n            // (Dima's machete") && Has(say, "if (skin::MacheteInHand())");
    Report("MS", "the machete's wiring: weapon.txt \"machetehand 0/1\" (no line, no file, at the start: kniferows.h kMacheteApproval decides), on only "
                 "with knifehand not 0; its draws the knife's way only with it on and on Dima's levels (else MacheteOnDima, as before), at its own rest; "
                 "hands.cpp's blade, its gate (its row, its switch the approval), its glove's own hand and grip, free hands, the rib's switch, the "
                 "switch's bridge as the knife's whatever its switch (as before); input.cpp's first line by its switch",
           words && draws && blade && line, "words %d, draws %d, hands.cpp %d, input.cpp %d", words, draws, blade, line);
}
// ---- T: the time ----
void RowTime() {
    std::mt19937 rng(7);
    float palette[60][12], hand[12], onPalm[12];
    for (auto& b : palette)
        RandomRigid(rng, b);
    RandomRigid(rng, hand);
    RandomRigid(rng, onPalm);
    constexpr int kRuns = 20000;
    float sink = 0.0f;
    const auto t0 = std::chrono::steady_clock::now();
    for (int i = 0; i < kRuns; ++i) {
        float out[12];
        for (int b = 0; b < 60; ++b) {
            float r[12];
            Compose(onPalm, palette[b], r);
            knifehand::Place(i & 1, hand, r, out);
            sink += out[3];
        }
    }
    const auto t1 = std::chrono::steady_clock::now();
    knifehand::In in = Ready(knifehand::Mode::kOn);
    for (int i = 0; i < kRuns; ++i) {
        in.seen[1] = (i & 7) != 0;
        const knifehand::Gate g = knifehand::Step(in);
        sink += static_cast<float>(g.hand) + (knifehand::Hide(in, g, (i & 3) != 0) ? 1.0f : 0.0f);
    }
    const auto t2 = std::chrono::steady_clock::now();
    knifehand::Meter m;
    float w[12], k[12];
    RandomRigid(rng, w);
    RandomRigid(rng, k);
    for (int i = 0; i < kRuns; ++i) {
        knifehand::Sample s;
        knifehand::Note(m, w, k, static_cast<uint64_t>(i) * 14, s);
        sink += s.stepMm;
    }
    const auto t3 = std::chrono::steady_clock::now();
    const double place = std::chrono::duration<double, std::micro>(t1 - t0).count() / kRuns;
    const double gate = std::chrono::duration<double, std::micro>(t2 - t1).count() / kRuns;
    const double meter = std::chrono::duration<double, std::micro>(t3 - t2).count() / kRuns;
    Report("T", "the time: a draw's 60 bones placed under 20 us, the gate and its hide under 1 us, a meter's frame under 5 us", place < 20.0 && gate < 1.0 &&
                                                                                                                                 meter < 5.0,
           "%.2f us, %.3f us, %.2f us (%.0f)", place, gate, meter, static_cast<double>(sink) * 0.0);
}

}  // namespace

int main() {
    RowsDraws();
    RowsMath();
    RowsFrame();
    RowsGate();
    RowsSwitches();
    RowMirror();
    RowsRows();
    RowPath();
    RowsRecording();
    RowsMeter();
    RowsGrip();
    RowsHeld();
    RowsMachete();
    RowsSource();
    RowsMacheteSource();
    RowTime();
    std::printf("\nknifehandtest: %d checks, %d failed\n", g_counted, g_failed);
    return g_failed;
}
