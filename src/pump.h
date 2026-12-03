#pragma once

// A pump action's fore-end worked by hand (the 870 MCS; docs\research\r870.md): where the fore-end is, and when its stroke is made. The counting is
// shotgunammo.h's (ammo.cpp runs it on the game's count: PumpBack, PumpHome); this is the hand, pure: no game calls and no logs (tools\pumptest.cpp runs
// it on scripted frames). Each frame hands.cpp gives a Frame and turns the Result into the count, the sounds, the buzz, the hull thrown out and the drawing
// (the fore-end's bone, and the glove on it, drawn `pump` back along the gun).
//   - The fore-end is the gun's front grip: the hand that holds the gun by its front (hands.cpp's front grip hold, either hand) works it, against the
//     hand on the pistol grip. Its place follows how much nearer that hand has come to the pistol grip since it took hold (the two hands' distance, so
//     the gun's turn and the steer don't come into it), from where the fore-end was then: drawn back, pushed home. Held by its front alone, nothing
//     to work it against: it stays.
//   - Drawn back to backAt (the bolt's face behind the carrier's shell: the gun's own mesh) the stroke is made: the count throws out what is chambered
//     and lets a shell onto the carrier (PumpBack); once a stroke. Pushed home after it (within `home`): home (PumpHome: the carrier's shell, or the
//     port's, chambered). Home again without reaching backAt: a short stroke, nothing done.
//   - Off home (beyond `home`): out of battery, the trigger fires nothing.
//   - Locked (closed and cocked: the count's ActionLocked, a real 870's action bar lock): the fore-end stays home whatever the hand does short of
//     `unlock`; pulled that far it opens (forgiving: a stand-in for the release lever behind the trigger guard, which the mod has no control for).
//     So a hand resting on it while aiming never puts the gun out of battery, and a deliberate pull still opens it (a second stroke throws a live
//     shell out: the double pump). Opened so and never drawn off home, it locks again once the hand is back within kKnockAgain of `unlock` of
//     where its pull began, or lets go of it at home (else a hand resting on it after such a pull put the gun out of battery by a 1.2 cm drift).
//   - Pushed past home or drawn past its stop the hand's extra goes nowhere: the fore-end follows the hand again from the first move back.
//   - Let go of, it stays where it is (a pump action has no spring); taken again it goes on from there.
//   - The game's own reload running (the hidden round out of its count, or shells of its own landing: ammo::TubeGameReloading, never X held on a
//     full gun alone): the hand works nothing; the count closing the action (its own empty reload) brings the fore-end home. The hand on it is still
//     told (Result::holder, apart): the steer's, which rides it through the reload (SteerFor).
//   - Either hand: whichever holds the front, the other on the pistol grip (gunHand); the lefty's right on the fore-end alike.
namespace pump {

// A gun's fore-end, on its frame (metres along -z from home).
struct Gun {
    float travel;      // its whole way back: its stop (the 870's: as far as the game's own animation ever draws it, its empty reload's open)
    float backAt;      // drawn this far back the stroke is made: the bolt's face behind the carrier's shell (the mesh)
    float home;        // pushed within this of home it is home (the mod's own: a finish, not a guess of the game's)
    float unlock;      // pulled this far against the locked action it opens (the mod's own stand-in for the release lever)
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
    bool forced = false;         // pulled past the lock: the action opened
    bool againstLock = false;    // pulled against the locked action (the first frame of it: a knock)
    bool closedByCount = false;  // brought home because the count has the action closed (the game's own reload)
    float pulled = 0.0f;         // this stroke's furthest back so far (m)
    float place = 0.0f;          // m back from home as the hand has it (`pump` is as drawn: its last bit home eased)
    float apart = 0.0f;          // m: the hand on the fore-end (holder) from the pistol grip's this frame (0: none, or no hand on the pistol grip)
    bool jumped = false;         // the fore-end moved this frame without the hand (the count closing it, or met open): SteerFor
    int holder = -1;             // the hand on the fore-end, working it or not (the game's own reload stands it aside: side -1, holder still that
                                 // hand): the steer's (SteerFor rides it through the reload)
    float pull = 0.0f;           // m of the hands' distance: the hand's pull behind the fore-end's place: against the locked action (the fore-end stays
                                 // home), and after that pull opened it, from where it began, till the fore-end is home again or it locks again
                                 // (SteerFor takes it with place: hands.cpp gives it place + pull)
    const char* state = "";
};

Result Update(const Frame& f);
// Nothing held, the fore-end home (a new life, the gun forgotten, the hands turned on or off).
void Clear();
// The fore-end as last drawn (m back from home).
float Drawn();
// The fore-end at this place, nothing held (a gun met again with its action as the count has it: home, or at backAt with it open).
void SetDrawn(float pump);

// The two hands' steer (steer.h; hands.cpp's LauncherSupport) with the hand that works the fore-end: its stroke slides the fore-end along the gun, it
// doesn't turn the gun. The steer points the gun so that the hold point (where that hand's palm was on the gun when it took hold) lies on the line from
// the pistol grip's hand to the real hand; so a hand drawn back along the gun, off the gun's line by a few centimetres as a hand on a controller is,
// turned the gun by its stroke: 24 degrees with the hands 16 cm apart and the palm 6.7 cm off the line, 2 with them 35 cm apart and 4.5 cm off; with
// this, 0.19 and none (pumptest H10).
// So, for that hand only (works: the pump active, this side the hand on the fore-end, the steer reading this hold; the game's own reload too, which
// stands the hand aside from the fore-end, not from the gun):
//   - while the fore-end is off home, or the hand pulls behind it (place: Result::place + Result::pull, the pull against the locked action and the
//     pull that opened it), the steer is kept as it was (coast: steer.h's, as for a controller lost for a moment): the right hand points the gun as it
//     held it, and the stroke turns nothing;
//   - the hold point rides the fore-end from where it was when the hold was taken (back: m along the gun's -z; negative, forward): a hold taken with
//     the action open and pushed home steers from where the hand is at home, not from where it took hold;
//   - home again (the fore-end is home within `home`, 1.2 cm, before the hand is back where the stroke began), the hold point rides the hand's last bit
//     home too, by the hands' distance, till the hand is back as far from the pistol grip as when the fore-end left home (Result::apart). With more than
//     `home` of the hand's way still to come (brought home without the hand: the count closing the action in the game's own empty reload; or the pull
//     that opened the locked action) the steer is kept as it was till the hand is within `home` of it, and only that last bit ridden: ridden all the way
//     by the hands' distance, which shortens less than an off-line hand's way along the gun, it turned the gun 6.6 degrees at 16 cm (pumptest H13).
//   - a stroke begun again before the hand was back keeps where the first began (the last bit home rides back to it, not to the second's start).
// taken: the hold point taken (or retaken, as the hold settles) this frame, whether or not this hand works the fore-end yet (it does from the next
// frame: the module hears of the hold a frame on); the place it stands for is kept through frames the steer doesn't read this hold (out of the arm's
// reach a moment) till it's taken again. jumped: Result::jumped: drawn back without the hand (met open) the hold point stays put; brought home without
// it (the count closing the action), the hold point stays with the hand and rides it home as above. Not works (any other gun, hand or frame):
// nothing, the steer as before, bit for bit.
struct SteerHold {
    bool on = false;     // this side worked the fore-end when last asked
    float at = 0.0f;     // the fore-end's place the hold point stands for (where it was when the hold was taken)
    float last = 0.0f;   // the fore-end's place when last asked
    float from = 0.0f;   // the hands' distance as the fore-end left home in this hold (0: not since it was taken, or the hand back there since)
};
struct SteerOut {
    float back = 0.0f;   // m: the hold point taken this far back along the gun's z
    bool coast = false;  // the steer kept as it was this frame
};
inline SteerOut SteerFor(SteerHold& s, bool works, float place, float apart, bool taken, bool jumped, float home) {
    SteerOut out;
    // (A number not finite, or out of any travel or reach: as before.)
    const bool sane = place >= 0.0f && place < 1.0f && apart >= 0.0f && apart < 10.0f;
    if (taken) {
        s.at = sane ? place : 0.0f;
        s.from = 0.0f;
    }
    if (!works || !sane) {
        s.on = false;
        s.from = 0.0f;
        s.last = sane ? place : 0.0f;
        return out;
    }
    if (!s.on) {
        s.from = 0.0f;  // (worked again: the hold point still stands for the place it was taken at)
    } else if (jumped && !taken && place > s.last) {
        s.at += place - s.last;  // (drawn back without the hand: the hold point where it was)
        s.from = 0.0f;
    } else if (jumped && !taken) {
        // (Brought home without the hand: the hand still where it was, its way home to come: from where the stroke began in this hold, else from where
        // the fore-end was.)
        if (!(s.from > 0.0f) && apart > 0.0f)
            s.from = apart + (s.last - place);
    } else if (place > 0.0f && !(s.last > 0.0f) && apart > 0.0f && !taken && !(s.from > 0.0f)) {
        s.from = apart + place;  // (left home just now, by this much nearer the grip)
    }
    s.on = true;
    s.last = place;
    out.back = place - s.at;
    out.coast = place > 0.0f;
    if (!out.coast && s.from > 0.0f) {
        const float finish = apart > 0.0f ? s.from - apart : 0.0f;
        if (finish > (home > 0.0f ? home : 0.0f))
            out.coast = true;
        else if (finish > 0.0f)
            out.back += finish;
        else
            s.from = 0.0f;
    }
    return out;
}

}  // namespace pump
