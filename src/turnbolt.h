// A turn bolt worked by hand (the M98B, the M40A5, the SV-98: src/turnbolts.h; docs/research/m98b.md): the game's way, as its own reloads and its bolt
// cycle after each shot work it (their waves: lifted, back, forward, down). The hand at work closes on the bolt's handle at its knob (its grip or its
// trigger, either hand), turns it up about the bore's line (the lugs unlocked), draws the bolt straight back along the gun, pushes it forward and turns
// it down. Drawn back far enough, what is chambered flies out of the port (a fired case past the case's length, a live round past the whole round's);
// brought back past the magazine's top round, the next round rises in front of the bolt and goes into the chamber as the bolt goes home. Nothing fires
// till the bolt is home and turned down on a live round. Let go of anywhere, the bolt stays where it is (a turn bolt has no spring): taken again, it
// goes on from there.
//
// Pure: no game calls and no logs, as pump.cpp and handmag.cpp. NOT WIRED INTO PLAY: hands.cpp doesn't call it yet. Its numbers for the M98B are
// DERIVED from the mesh (src/m98brows.h: the lift's angle, the travel, where a case is thrown), refused in play by m98brows::kBoltMeasured until a
// recording of the game's own bolt cycle measures them (docs/research/m98b.md, the runbook). tools/m98btest.cpp runs it.

#pragma once

namespace turnbolt {

// A gun's bolt, on its frame bone (x to its left, y up, z to the muzzle, metres).
struct Gun {
    float axis[2];     // the bore's line (x, y): the bolt turns about it, along z
    float knob[3];     // the handle's knob with the bolt home and turned down
    float lift;        // radians the handle turns up, unlocked
    float travel;      // metres the bolt comes back, all the way
    float caseOut;     // metres back a fired case is out of the chamber and thrown (the case's length)
    float roundOut;    // ... a live round (the whole round's length)
    float feedFrom;    // metres back the bolt's face is behind the magazine's top round: it rises then, and goes in going forward
    float reach;       // how near the knob the hand's middle has to be to take it (m)
};

enum class Chamber { kEmpty, kLive, kFired };

struct Frame {
    float dt = 0.0f;
    const Gun* gun = nullptr;  // the gun in hand (none: everything let go of, the bolt kept as it is)
    bool gunTracked = true;    // gunPose is this frame's
    float gunPose[12] = {};    // the gun's frame bone into the view's space (3x4, rows)
    int side = 0;              // the hand at work: 0 the left, 1 the right
    float hand[3] = {};        // its fist's middle (where it closes on a knob), in the view's space
    float squeeze = 0.0f, trigger = 0.0f;  // its grip and trigger, 0 to 1: either takes hold
    int magazine = 0;          // rounds in the seated magazine; -1 none seated
};

struct Result {
    int side = 0;           // whose hand
    bool held = false;      // the hand has the knob
    float lift = 0.0f;      // radians the bolt is turned up now
    float back = 0.0f;      // metres it's drawn back now
    float knob[3] = {};     // the knob now, on the frame
    Chamber chamber = Chamber::kEmpty;
    bool roundUp = false;   // a round off the magazine in front of the bolt, going in as it goes home
    bool locked = true;     // home and turned down
    bool canFire = false;   // locked on a live round
    // This frame.
    bool taken = false;     // the hand closed on the knob
    bool letGo = false;     // ... and let go of it
    bool unlocked = false;  // turned up all the way: free to come back
    bool thrown = false;    // what was chambered flew out of the port: thrownWhat
    Chamber thrownWhat = Chamber::kEmpty;
    bool fed = false;       // the magazine's top round rose in front of the bolt (magazine one less)
    bool home = false;      // the bolt came home
    bool chambered = false; // ... with a round going in: chambered
    bool turnedDown = false;  // turned down: locked
    bool blocked = false;   // the hand pulled back on a bolt still turned down, or pushed it down off home: it doesn't go
};

// One frame of the hand at work on the bolt.
Result Update(const Frame& f);
// A shot as the game fires it: the live round in the chamber becomes a fired case (true), only if it was locked on one.
bool Fire();
// What's chambered, as the game's count has it at a new life or a checkpoint (a round in the chamber, the bolt home and locked).
void Reset(Chamber chamber);
// Everything let go of (the gun left the hands): the bolt stays where it is.
void LetGo();
// The state now, without a frame.
Result Now();

// Pure geometry, for the drawing and the tests.
// The knob on the frame with the bolt turned up by lift and drawn back by back.
void KnobAt(const Gun& gun, float lift, float back, float* out);
// The bolt's bone moved from its rest to lift and back: a turn about the bore's line, then back along z (3x4, rows, on the frame): a vertex of the
// bolt at rest p goes to move * p.
void BoltMove(const Gun& gun, float lift, float back, float* move);
// The lift a point on the frame (the hand's) stands at about the bore's line, from the knob's rest (radians, up positive).
float LiftOf(const Gun& gun, const float* onFrame);

}  // namespace turnbolt
