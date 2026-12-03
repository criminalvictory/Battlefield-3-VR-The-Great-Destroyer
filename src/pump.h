#pragma once

#include <algorithm>
#include <cmath>

// A pump action's fore-end worked by hand (the 870 MCS; docs\research\r870.md): where the fore-end is, and when its stroke is made. The counting is
// shotgunammo.h's (ammo.cpp runs it on the game's count: PumpBack, PumpHome); this is the hand, pure: no game calls and no logs (tools\pumptest.cpp runs
// it on scripted frames). Each frame hands.cpp gives a Frame and turns the Result into the count, the sounds, the buzz, the hull thrown out and the drawing
// (the fore-end's bone, and the glove on it, drawn `pump` back along the gun).
//   - The fore-end is the gun's front grip: the hand that holds the gun by its front (hands.cpp's front grip hold, either hand) works it, against the
//     hand on the pistol grip. Its place follows how much nearer that hand has come to the pistol grip (the two hands' distance, so the gun's turn,
//     the steer and the body's moves don't come into it): drawn back, pushed home. Held by its front alone, nothing to work it against: it stays.
//   - Home, it stays home till the hand pulls it off on purpose (the detent; the owner's first try, 2026-12-03: "it easily cocks back when I'm not
//     even trying to ... create a little resistance"; his log has a live shell thrown out by a stroke he didn't mean, 02:20:29). The hand's pull is
//     measured from its rest on the fore-end, which follows the hand (pushed past it, within about 0.1 s; behind it, while slower than a break, over
//     1 s): the action free (after a shot) it breaks off home at a pull of 3 cm coming at 0.1 m/s or more; locked (closed and cocked: the count's
//     ActionLocked, a real 870's action bar lock) at `unlock` (4.5 cm) coming at 0.25 m/s or more. A hand that takes it still coming onto it
//     settles on it (up to 0.25 s, or till it's still): nothing it does draws the fore-end back, but off home its way home is taken, so a grab that
//     pushes the open action home closes it (two of his unmeant strokes began within 0.25 s of a take); a hand already still when it takes it has
//     nothing to settle. Closed and cocked, the hand's place on the fore-end home (where it had it exactly home, or took it) is as far forward as
//     the rest ever goes: a hand gone on past it (pushed home and on, nothing stops it in VR) has its way back taken by the rest, the bounce and
//     on, till it has been still on its place a moment, and for 0.4 s after any push home (the stroke at 02:20:29 came 0.26 s after one: a live
//     shell thrown out). Broken off, the fore-end takes up the hand's whole way from its rest (a stroke as long as before)
//     and follows it till it's home again; a deliberate stroke draws it back as before. The pull that breaks the lock is the release lever's
//     stand-in (the mod has no control for it); its stroke throws a live shell out (the double pump).
//   - Drawn back to backAt (the bolt's face behind the carrier's shell: the gun's own mesh) the stroke is made: the count throws out what is chambered
//     and lets a shell onto the carrier (PumpBack); once a stroke. Pushed home after it (within `home`): home (PumpHome: the carrier's shell, or the
//     port's, chambered). Home again without reaching backAt: a short stroke, nothing done.
//   - Off home (beyond `home`): out of battery, the trigger fires nothing.
//   - Drawn past its stop the hand's extra goes nowhere: the fore-end follows the hand again from the first move forward. Pushed past home, the
//     extra is the detent's: the rest follows it slowly, so the hand settling back is no pull.
//   - Let go of, it stays where it is (a pump action has no spring); taken again it goes on from there.
//   - The game's own reload running (the hidden round out of its count, or shells of its own landing: ammo::TubeGameReloading, never X held on a
//     full gun alone): the hand works nothing; the count closing the action (its own empty reload) brings the fore-end home. The hand on it is still
//     told (Result::holder, apart; the steer slides its hold point by the hands' distance whatever the fore-end does: Slide, below).
//   - Either hand: whichever holds the front, the other on the pistol grip (gunHand); the lefty's right on the fore-end alike.
namespace pump {

// A gun's fore-end, on its frame (metres along -z from home).
struct Gun {
    float travel;      // its whole way back: its stop (the 870's: as far as the game's own animation ever draws it, its empty reload's open)
    float backAt;      // drawn this far back the stroke is made: the bolt's face behind the carrier's shell (the mesh)
    float home;        // pushed within this of home it is home (the mod's own: a finish, not a guess of the game's)
    float unlock;      // pulled this far (and quickly) against the locked action it opens (the mod's own stand-in for the release lever)
    float hullOut[3];  // on the frame: the base's middle of what the stroke throws out of the port (the bolt's face at backAt, on the bore: the mesh)
    float gamePump;    // s: the game's own pump after each shot (its data's BoltActionTime): it fires nothing till that's over (input.cpp waits it out)
    float hullFly[3];  // m/s on the frame (its -x the gun's right): what the stroke throws out leaves the port so, then falls (the game's own hull's flight)
};

// Its bolt's face on the frame's z with the fore-end drawn this far back: the bolt rides the fore-end, and its face is at hullOut with the fore-end at
// backAt, so home it is backAt further forward (the 870's: 0.4928, the mesh's). A shell laid into the ejection port lies in front of it: hands.cpp lays
// one there only with the face behind where it lies, and draws it pushed on by the face as the action closes, never in the bolt.
inline float BoltFace(const Gun& gun, float drawn) {
    return gun.hullOut[2] + gun.backAt - drawn;
}

// One hand as hands.cpp has it this frame.
struct HandIn {
    bool on = false;       // it holds the gun by its front (the fore-end)
    bool tracked = false;  // its controller this frame (a number not finite is taken as not)
    float palm[3] = {};    // its palm, the view's space
};

struct Frame {
    float dt = 0.0f;
    bool active = false;      // the pump gun in hand, its pump by hand on. Not: everything kept as it is (a gun put away keeps its fore-end where it was)
    const Gun* gun = nullptr;
    bool gripHeld = false;    // a hand on the pistol grip (gunHand): what the fore-end is worked against
    float gripAt[3] = {};     // ... its grip point, the view's space
    HandIn hand[2];           // [0] the left, [1] the right
    int gunHand = 1;          // the hand on the pistol grip: never the one working the fore-end
    // The gun as the count has it (shotgunammo.h).
    bool locked = false;      // closed and cocked: the action locked
    bool open = false;        // a stroke back made, not home yet
    bool gameReload = false;  // the game's own reload running (ammo::TubeGameReloading)
};

struct Result {
    bool active = false;
    float pump = 0.0f;           // m back from home, as drawn
    bool outOfBattery = false;   // off home: the trigger fires nothing
    int side = -1;               // the hand working it (-1 none)
    bool taken = false;          // a hand took it this frame
    bool letGo = false;          // ... let go of it
    bool started = false;        // it left home
    bool back = false;           // drawn to backAt: the stroke made (ammo::TubePumpBack)
    bool home = false;           // home after a stroke back (ammo::TubePumpHome)
    bool shortStroke = false;    // home again without reaching backAt: nothing done
    bool forced = false;         // the locked action pulled open (broken off home with it locked)
    bool againstLock = false;    // pulled against the locked action, short of opening it (the first frame of it: a knock)
    bool closedByCount = false;  // brought home because the count has the action closed (the game's own reload)
    float pulled = 0.0f;         // this stroke's furthest back so far (m)
    float place = 0.0f;          // m back from home as the hand has it (`pump` is as drawn: its last bit home eased)
    float apart = 0.0f;          // m: the hand on the fore-end (holder) from the pistol grip's this frame (0: none, or no hand on the pistol grip)
    bool jumped = false;         // the fore-end moved this frame without the hand (the count closing it, or met open)
    int holder = -1;             // the hand on the fore-end, working it or not (the game's own reload stands it aside: side -1, holder still that
                                 // hand)
    float pull = 0.0f;           // m of the hands' distance: the hand's pull against the detent, the fore-end held home (beyond a resting hand's fifth
                                 // of the break; 0 once it follows the hand) (for the log and tests)
    const char* state = "";
};

Result Update(const Frame& f);
// Nothing held, the fore-end home (a new life, the gun forgotten, the hands turned on or off).
void Clear();
// The fore-end as last drawn (m back from home).
float Drawn();
// The fore-end at this place, nothing held (a gun met again with its action as the count has it: home, or at backAt with it open).
void SetDrawn(float pump);

// The two hands' steer (steer.h; hands.cpp's LauncherSupport) with the hand on the fore-end: it slides along the gun with the fore-end, and steers the gun
// all the while, as a rifle's hand on its handguard does. The steer points the gun so that the hold point (where that hand's palm was on the gun when it
// took hold, as the pistol grip's hand alone held it: `model`, from the grip's anchor, the gun's own space) lies on the line from the pistol grip's hand
// to the real hand (`between` apart). Slide puts the hold point at the hand's distance along the gun's z, its offset across the gun kept as it was taken:
// so the hand coming nearer the grip along the gun (a stroke, a pull against the detent, a hand settling, the game's own reload's fore-end home without
// it) turns nothing, while the hand moving across the gun steers it as before. The hands' distance is the hand's way along the steered gun.
// Before, for the owner's first try (2026-12-03: "some kind of resistance to my aim with the shotgun"), the steer was kept as it was (steer.h's coast:
// the gun pointed by the right hand alone, the left hand's aim not followed) whenever the fore-end was off home, the hand pulled against the lock past
// 5 mm, or till the hand was back within 1.2 cm of where a stroke had begun: in 28 of the 53 seconds his left hand held the fore-end every frame was
// kept, and a hold taken on a fore-end left back kept the steer at its first frame's 28% for 5 s (02:20:24 to 02:20:29).
// At the take the hold point is where the palm is (`between` its length): nothing moves. A hand nearer the grip than its offset across the gun keeps the
// hold point kSlideLeast along it. A number not finite, a hold point not ahead of the grip, or the hands more than kSlideMost apart: nothing (the hold
// point fixed, as a rifle's).
constexpr float kSlideLeast = 0.02f, kSlideMost = 2.0f;  // m
inline void Slide(float* model, float between) {
    const float across = model[0] * model[0] + model[1] * model[1];
    if (!std::isfinite(across) || !std::isfinite(model[2]) || !(model[2] > 0.0f) || !(between > 0.0f) || !(between < kSlideMost))
        return;
    model[2] = std::sqrt(std::max(between * between - across, kSlideLeast * kSlideLeast));
}

}  // namespace pump
