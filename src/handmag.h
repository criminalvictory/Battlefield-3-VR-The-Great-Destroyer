#pragma once

namespace handmag {

// The guns with no magazine button: a paddle behind the well (the AK family, the SVD, the SKS, the G3, the SG553, the AS Val...; the user,
// 2026-11-05: "any gun that doesn't have an eject button... needs to have the magazine of the gun removed by hand"). X does nothing to them. Two ways:
//   - Casual: "the player can grab the magazine in the gun and pull it out". A fresh squeeze of the left grip with the hand on the seated magazine takes it; it rocks forward about its
//     front hook as the hand pulls it down and comes free in the hand. Let go of, it falls, or goes back if let go at the shoulder.
//   - Afghan: "grabbing a magazine and flicking out the magazine that's inserted already into the gun". A fresh magazine taken over the left shoulder with the old one still in, its front corner
//     knocked into the old one's back as the hand sweeps forward: the old one flies off forward, tumbling (the AN-94's own reload, measured: docs/research), and the fresh one goes in. The magazines have to
//     touch and it takes force (the user, 2026-11-05: "I want those magazines to touch", "more force into it"): gently, the old one gives a little and the fresh one stops against it.
// A magazine with the well empty goes home by itself as soon as it's near, whichever way it comes, gun up at the eye or not (the user, 2026-11-05: "a lot more magnetic and snappier", and for reloading while
// aiming: "I clip through. So try to make that magnetic as well").
// The side lever (the user's video, 2026-11-05: "either like this or like this", a fist reaching over the top with the back of the hand showing, or from below with the fingers showing):
// the left trigger or grip near its knob closes the fist on it, with the wrist as the real hand has it, so either grip is simply how the hand comes in; or, for a lever that hardly stands off the gun, the hand as the game's
// own reload has it on the lever (leverHold). Back with the hand, let go, it springs home and chambers a round if the magazine has any.
// Everything here is taken and held by either the left grip or the left trigger (the user, 2026-11-05: "embed both").
// Either hand (the owner, 2026-11-19, the M249 held by its front with the left and the right on its lever: "that needs to be a basic mechanic where you can
// hold a gun by any barrel ... and still pull whatever lever with whichever hand"): the module serves one hand at a time, the hand at work (Frame::side,
// hands.cpp's: the hand not holding the gun, by its pistol grip or its front alone), the hand it has something of kept until it's done (BusySide). The
// right glove's bind space is the left's mirror image across x = 0, so the right's hand's middle, palm, fist and pinch are the left's x negated, and its
// holds the left's fitted tables mirrored about the part's own middle (a magazine's is the gun's; a box off it, its own); a lever off the gun's middle (the
// AK's, the M240's and M249's on its right, the G3's and UMP-45's on its left) is taken by the right as a fist with the real wrist (the left's tables reach
// it from the gun's other side), a handle on the middle (the M16's, the M4's, the Mk11's T) by the left's table mirrored; a box off the middle taken on
// the gun by the right is held as the hand took it. Side 0 with no palm given is the left exactly as before, bit for bit. (The review of fc010e2: a
// grip's squeeze is the front's by the hand's middle or by its palm, Frame::palm, either hand; the right's place on a belt fed gun's lid is over its
// handle, so there the lid yields to the handle as each is held, the fist on the knob; Claims gives the claiming part's distance, for the regrip's
// nearest-wins.)
// Pure: no game calls and no logs, as pouch.cpp. hands.cpp tells the game.

// A belt fed gun (the M240; the user, 2026-11-05: "Open up the flap, take out the box, and then insert a new box... I don't want a bullet rail. I need to drag that bullet rail into its position. And then when it's there, close the
// flap, and then bolt"): its lid up by the hand on its back end; its box out by the hand, with the lid up; a new box goes home by itself near its seat, its belt hanging out of it; the belt taken by the hand and
// brought to the feed, which takes it near there; the lid shut by the hand; then the lever. As the game's own reload has them (docs/research/other-guns.md).
struct BeltGun {
    float lidHinge[2];   // y, z on the frame: the lid turns about x through here
    float lidOpen;       // radians all the way up
    float lidGrab[3];    // where the hand takes it, with it shut
    const float* lidHold;  // the hand on it (tools/magfit.cpp), as a lever's
    const float (*lidFingers)[12];
    // The belt's five bones on the frame, hanging out of a new box and lying in the feed, as the game has them (src/magposes/m240_belt.h). In the hand, between the thumb and the pointer ("I want him actually holding the bullet rail"),
    // its end is where the hand has it and the rest a curve from there back to the box.
    const float (*hanging)[12];
    const float (*laid)[12];
    float pinch[3];        // what the hand holds, in the gloves' bind space
    const float (*pinchFingers)[12];
    float feed[3];         // the belt's end lying in the feed, on the frame
    float anchor[3];       // where it comes out of the box: the belt in the hand bows out to this side of the gun
    float pieces[5][4];    // each piece of it in its own bone's space: x, y of its end nearer the feed, x, y of its end nearer the box
    float pieceZ;          // the middle of its rounds along z, in those spaces
    // Where weapon.txt "heldtest 7"'s scripted hand pinches it, hanging out of a new box, on the frame (the M240's as filmed); none: its first piece's
    // free end as it hangs (HangingTip).
    float testTip[3] = {};
    // What rides its lid (lidride.h: a draw of its own the game skins to the lid's bone, a sight on the cover's rail) turned up with it as the hand lifts
    // it (skin.cpp DrawHeldPart): the M249's. Not the M240's yet: as it was approved, bit for bit, until a film shows its riders (its recordings have
    // draws with its lid's bone among theirs: tools/m249test.cpp w6).
    bool carries = false;
    // A sight on the cover's own mount, which rides it as its own bone does (lidride::OnMount, with carries): that bone's place in the cover's bone,
    // its axes the cover's (the bridge M249's ACOG, measured 2026-11-19: m249rows::kSightMount). None: only a draw skinned to the cover's very bone.
    const float* mount = nullptr;
    // Its belt's bones numbered from the box: bone 4 the piece in the feed, bone 0 the one into the box (the PKP's, fed from the gun's right). Every table
    // here is by the belt draw's bones as ever (hanging, laid, pieces); only which of them is the free end and which goes into the box turns round
    // (BeltOrder). None: bone 0 in the feed (the M240's and the M249's, bit for bit as before).
    bool reversed = false;
};
// The belt's piece counted from its free end (0: the one in the feed, the one the hand pinches; 4: the one into the box) that a bone of its draw is, and
// the bone a piece is (the same turn both ways).
inline int BeltOrder(const BeltGun& b, int index) {
    return b.reversed ? 4 - index : index;
}
// The belt's free end hanging out of a new box, on the frame: its free end's piece's end nearer the feed, as hanging has it.
inline void HangingTip(const BeltGun& b, float* out) {
    const int tip = BeltOrder(b, 0);
    const float p[3] = {b.pieces[tip][0], b.pieces[tip][1], b.pieceZ};
    const float* m = b.hanging[tip];
    for (int i = 0; i < 3; ++i)
        out[i] = m[i * 4] * p[0] + m[i * 4 + 1] * p[1] + m[i * 4 + 2] * p[2] + m[i * 4 + 3];
}

// A box that comes off and goes on the way its own reload moves it (the M249's pouch, the review of 2026-11-18: its own reload slides it 8 cm to the
// gun's left with under 1 cm of drop, then takes it left and down; a fresh one comes back in from the left at the seat's height, turned 5.5 degrees
// about the gun's length, and settles). The owner's rule: the game's own animation first. Rows (src/magposes/<gun>_way.h, tools/boxway.cpp from the
// gun's own empty reload): {how far along, then the box on the gun's frame from its seat (3x4)}.
//   off: from the seat (the first row), by metres its grab point has come along the way: the hand's pull is followed along it (the nearest point of the
//        way to how far the hand has come since it took the box, looked for from where the box is, the box going along it no faster than the hand moves:
//        never leaping to another part of it), the box drawn there, and free once it's come `free` along; the hand 8 cm off the way first (straight down,
//        or steeply down) leaves it in, whatever the pull. The rows go on past `free` as the game's own way goes on (left and down), never past the last.
//   on: from where a fresh one starts in (by its seat, at its height, turned as the game's comes in) to the seat (the last row), by seconds of the
//        game's own. The magnet takes a fresh one whose top comes near where it is in the first row, and brings it there, then home along the rest.
// None (the M240's, every other gun's): off straight down or rocked off a hook, home up into the well, as before.
struct BoxWay {
    const float (*off)[13];
    int offCount;
    float free;
    const float (*on)[13];
    int onCount;
};

// In the gun's frame bone's space (x left, y up, z to the muzzle), with its magazine seated.
struct Gun {
    float top[3];        // the seated magazine's top middle
    float grab[3];       // its middle: where the hand takes it
    float paddle[3];     // the release behind the well
    float hook[3];       // its front hook, the top's front corner: what it rocks about, and what touches an old one
    float mouth;         // the top's place along the well's line (y, from home) at the receiver's underside
    float lever[3];      // the side lever's knob
    float leverTravel;   // as far back as it goes
    float rockIn;        // radians it's turned, bottom forward, as it comes into the well
    float handOffset[3]; // the magazine's place from the M416's where the hand holds it (pouch.cpp's hold), for a gun not fitted yet
    // The hand fitted round this gun's own magazine (magposes.h, tools/magfit.cpp): the magazine in the glove, from the gun's frame with it seated to the gloves' bind space, and the glove's bones.
    const float* hold = nullptr;
    const float (*fingers)[12] = nullptr;
    // A magazine button (the M16, the M4, the KH2002...): X drops the magazine, as the M416's; the hand can take it too, straight down the well (the user, 2026-11-05: "let's also implement being able to take out the
    // magazine with our hand"); a fresh one can't knock it out. A fresh one still comes from over the left shoulder, and the lever is its charging handle.
    bool button = false;
    // Nothing a fresh one could knock out (the M240's box).
    bool noKnock = false;
    // The seated magazine's back edge, for a gun that can have it knocked out: {y, z} on the frame at its top, its middle, its bottom.
    float back[3][2] = {};
    // The hand on the side lever as the game's own reload has it (tools/magfit.cpp): from the gun's frame with the lever at rest to the gloves' bind space, and the glove's bones. Null: a fist with the real wrist.
    const float* leverHold = nullptr;
    const float (*leverFingers)[12] = nullptr;
    // A bolt that locks back on an empty magazine, as the M416's (the M16, the M4): the glove on the release on the receiver's left side, or the handle, sends it home (hands.cpp, reload.cpp's Slapped).
    bool boltCatch = false;
    float release[3] = {};
    // A handle that swings out to be drawn (the G3's, far forward on its left): this many radians about the gun's y, through this place (x, z on the frame), then back along the gun; the hand's table is on it swung out.
    float leverSwing = 0.0f;
    float leverPivot[2] = {};
    // A lever the game doesn't move as the gun fires (the RPK's: the user, 2026-11-05: "I didn't see the lever like open and close"): this far back and home with each shot.
    float kickLever = 0.0f;
    const BeltGun* belt = nullptr;
    // The hand on the lever from below, fitted (tools/magfit.cpp "under"), a fist round it with the palm up: the user, 2026-11-05: "let's have an under and over lever pull"; which, by which way the palm faces as it's taken. Null: leverHold whichever way; with no
    // leverHold either, a fist with the real wrist, which is both already.
    const float* leverUnderHold = nullptr;
    const float (*leverUnderFingers)[12] = nullptr;
    // A magazine with no button in a deep, straight well (the UMP-45's; its own reload draws it straight down 22 cm): the hand slides it down the well until its top is out of it (mouth), as a
    // button gun's goes by hand, not rocked off a hook. X still does nothing: there's no button to press.
    bool straight = false;
    // A handle that's turned up into a notch at the back of its travel and stays there, the bolt held open, until it's knocked down (the UMP-45's, the HK way: its own empty reload draws it back
    // 8.3 cm, turns it 52 degrees up and leaves it there while the magazine is changed, then knocks it down): this many radians about the gun's z, through this place (x, y on the frame); in the
    // notch it rests this far back. By hand: drawn back most of the way and the hand lifted, it goes into the notch and out of the hand; a hand coming down on it there, or taking it again, knocks
    // it out and the bolt goes home. Let go of without the lift it springs home, as any lever. 0: no notch.
    float leverNotch = 0.0f;
    float leverNotchAxis[2] = {};
    float leverNotchBack = 0.0f;
    // A box off and on along its own reload's way (BoxWay above). None: as every gun before it.
    const BoxWay* way = nullptr;
    // A wide box taken anywhere along it (the M249's pouch, 19 cm across the gun; the review of 2026-11-18: "a hand on the middle or right of the pouch
    // gets nothing"): the hand's middle measured from the nearest point of the line from grab, along the gun's x, to grabTo (its far end), not from grab
    // alone. Taken within kGrabReach of grab, the hand goes on the box as the table holds it there (the game's own place on it); further along, it's held
    // where the hand took it, as the hand is (the glove carried with it along its way, in the hand after as it was taken: the second review of 2026-11-18,
    // the glove had been drawn on the game's own place 20 to 30 cm from the real hand). The pull is the hand's own move from where it took it. By its far
    // end, under a side lever's knob, the nearer of the two is taken, the box only by a hand below its top whose palm isn't up as a hand going for the
    // lever from under it has it.
    bool wide = false;
    float grabTo = 0.0f;
    // The magazine standing on the palm by its floor plate (the owner, 2026-12-09 evening: "the bottom of the magazine is on his palm ... using the
    // palm of his hand as like a stabilizer"; a second grip beside hold): the plate on the palm's middle, the palm under it facing up the magazine's
    // axis, the thumb up its left side and the fingers up its right round its lower part, the forearm from behind and below (tools/magfit.cpp "base",
    // src/magposes/<gun>_base.h): from the gun's frame with it seated to the gloves' bind space, and the glove's bones. With the base grip on
    // (SetBaseGrip: weapon.txt "magbase 1"; off without the line again since 0.1.23, on by default in 0.1.22) a fresh one from the belly is held so, and the seated one
    // so when the hand closes on it turned as this grip has it (its palm's way and its heading, BaseShare) under its plate (BaseTakes). Null: none, hold
    // alone as before, whether the grip is on or off.
    const float* baseHold = nullptr;
    const float (*baseFingers)[12] = nullptr;
    // The floor plate's middle on the frame with the magazine seated (the fit's, k<Gun>BasePlate beside the tables). Null: the seated one is never
    // taken by its base (a fresh one still is).
    const float* basePlate = nullptr;
};
// A row with its base grip (skin.cpp's positional rows: the row as it was, these three added).
constexpr Gun WithBase(Gun gun, const float* hold, const float (*fingers)[12], const float* plate) {
    gun.baseHold = hold;
    gun.baseFingers = fingers;
    gun.basePlate = plate;
    return gun;
}

struct Frame {
    float dt = 0.0f;
    const Gun* gun = nullptr;  // such a gun in hand
    bool gunTracked = true;    // gunPose is this frame's
    float gunPose[12] = {};    // the gun's frame bone into the view's space
    // Whose hand everything below is (0 the left, as before; 1 the right): the hand at work. Fed the other side while the last one has something of the
    // gun's, that is let go of as when the gun leaves the hands (its events that hand's: Result::side), and the new one's grip and trigger count once
    // they've been under 0.4.
    int side = 0;
    bool left = false;         // that hand this frame (the name from when only the left was fed)
    float glove[12] = {};      // its glove as its controller holds it (that glove's bind space into the view's: the right's is the left's mirror image)
    float gripRoom[3] = {};    // its grip point in the room: the hand's speed
    float squeeze = 0.0f, trigger = 0.0f;  // its grip and trigger, 0-1: either takes hold
    float frontGrip[3] = {};   // where that hand holds this gun at its front, on its frame: a squeeze nearer that than the lever is the front grip's
    // That hand's palm as the front grip's own take measures it (hands.cpp's LauncherSupport: the glove's palm point, g_leftAnchor, the right's x negated;
    // the view's space). With it a grip's squeeze is the front's when the palm or the hand's middle is nearer the front's place (frontGrip: where the game's
    // own hand has its middle there) than the hand's middle is to the lever or the lid, however the hand came onto the front (the review of fc010e2: a
    // right hand on the UMP-45's front with its palm on the game's place had its middle 8.8 cm up the gun's left side, nearer the handle, which it took,
    // and the gun fell as the left let go). None: the hand's middle alone, as before. Also the point a seated magazine pulled out by its base eases into
    // the hand about, as the glove eases off it (the review of 46d93e4; none: g_leftAnchor as shipped, the right's x negated).
    bool havePalm = false;
    float palm[3] = {};
    bool shoulder = false;     // a fresh squeeze of that hand reached the ammunition's zone (pouch::Result::reached)
    bool atShoulder = false;   // the hand where a let go puts a magazine back
    bool wellEmpty = false;    // its magazine is out
    bool spare = false;        // rounds left for another
    bool handFree = true;      // not on the front grip, not lining the glove up
    // Free hands: the gun has left the hands (loose has it, or it flies into a hand from the ground): a magazine in the hand is let go of (it falls, or
    // goes back at the shoulder), never cancelled; the seated one, the lever, the lid and the belt stay on the gun as they are.
    bool dropHeld = false;
};

struct Result {
    int side = 0;               // whose hand the glove, fingers, fist, holding and events are (Frame::side; the last hand's on the frame it's let go of)
    bool mag = false;           // a magazine to draw: magPose, where the gun's frame would be with it seated
    float magPose[12] = {};
    bool hideSeated = false;    // the gun's own not drawn: the hand is rocking it out
    float glove[12] = {};       // that side's glove on the magazine or the lever ...
    float gloveBlend = 0.0f;    // ... blended in by this much from where the hand is
    bool holding = false;       // a magazine in the hand: busy
    bool fist = false;          // the fingers closed on the lever
    const float (*leverFingers)[12] = nullptr;  // ... these: the hand as the game has it on the lever (the left glove's layout, for either side)
    float leverBack = 0.0f;     // how far back the lever is drawn (m)
    float leverSwing = 0.0f;    // how far a handle that swings out is swung out (radians)
    bool spentSqueeze = false;  // this squeeze is used: not the front grip's as well
    bool oldRocked = false;     // the seated one gives a little under a fresh one: drawn at oldRock from its seat, in the gun's space
    float oldRock[12] = {};
    // Events this frame.
    bool took = false;        // a fresh magazine from over the shoulder
    bool grabbed = false;     // the seated one taken hold of
    bool toGrip = false;      // ... and the hand went on to the gun instead: the squeeze is the front grip's after all
    bool pulledOut = false;   // ... and pulled free: it's in the hand, the gun is told
    bool touched = false;     // a fresh one against the old one, too gently to knock it out: at hitSpeed
    bool flicked = false;     // knocked out by the fresh one, at hitSpeed: it flies at flickVelocity (the view's space)
    float hitSpeed = 0.0f;    // m/s along the gun
    float flickVelocity[3] = {};
    bool caught = false;      // near the well with it empty: on its way home by itself
    bool seated = false;      // home: the game is told
    bool letGo = false;       // let go of: it falls from where it was drawn last ...
    float dropVelocity[3] = {};  // ... at the hand's speed then (the room, m/s, at most 3)
    bool putBack = false;     // let go of at the shoulder
    bool cancelled = false;   // gone without a fall (the gun went, the hand was lost a second, another went in)
    bool leverTaken = false;  // the fist closed on the lever
    bool leverMoving = false; // ... it's come back far enough to be heard
    bool charged = false;     // ... drawn far enough and let go: a round chambered
    float leverPulled = 0.0f; // with leverLet: how far it was drawn
    bool leverLet = false;    // let go of
    // A handle with a notch (Gun::leverNotch).
    float leverNotch = 0.0f;  // how far it's turned up into it (radians)
    bool leverHeld = false;   // it rests in its notch: the bolt held open, nothing fires
    bool notched = false;     // it's gone into its notch (and out of the hand)
    bool knocked = false;     // it's been knocked down out of it: the bolt goes home, a round chambered if the magazine has any
    const char* note = "";    // why a squeeze took nothing
    // A fresh squeeze near the seated magazine left for the front grip: where the hand was from its middle, and how far up the palm faced (for tuning).
    bool leftForGrip = false;
    float squeezeFrom[3] = {};
    float palmUp = 0.0f;
    // A belt fed gun.
    float lid = 0.0f;           // how far up its lid is (radians)
    bool beltDrawn = false;     // its belt's not lying as the game has it: these, on the frame
    float beltBones[5][12] = {};
    bool beltReady = true;      // it can feed: the belt laid, the lid shut, a box in
    bool lidTaken = false;      // the hand on the lid
    bool lidUp = false;         // it's reached the top
    bool lidShut = false;       // it's come down
    bool beltTaken = false;     // the hand on the belt
    bool beltLaid = false;      // in the feed
    bool beltLet = false;       // let go of before it's in
    // The base grip (Gun::baseHold): the magazine in this hand is held by its base, from its take until it's home, let go of or gone (every took,
    // grabbed and holding frame of it; the fingers are Gun::baseFingers then). baseShare: at the take of the seated one, how near the hand was turned to
    // the base grip's turn (BaseShare: 1 its palm and its heading as the base grip's, 0 its palm as the middle grip's faces or its forearm from the
    // muzzle's side; with the hand under the plate the split chooses); -1 a fresh one from the belly, a gun with no base grip to measure, or one whose
    // seated magazine is never taken by its base (BaseOnPull false). The take's measures beside it, for the log (-1 where baseShare is): how far the
    // palm faced off the base grip's and the heading was off its (degrees), and how far the hand's middle was from where the base grip has it (metres).
    bool byBase = false;
    float baseShare = 0.0f;
    float basePalmOff = -1.0f;
    float baseHeadingOff = -1.0f;
    float baseApart = -1.0f;
};

Result Update(const Frame& f);

// The gun's own fitted fingers a hand is drawn with (hands.cpp's, the left's and the right's each its own; tools/leverfingerstest.cpp runs it): the
// table they're eased onto (the left glove's layout, as Result::leverFingers) and how far, 0 the hand's own fingers, 1 the table's.
struct FittedFingers {
    const float (*table)[12] = nullptr;
    float share = 0.0f;
};
// Each frame after Update, for each hand. r: this frame's Result; mine: it's this hand's (Result::side); magazine: the gun's fitted magazine table
// (Gun::fingers; null, none); other: another module's table this hand is on this frame (the left's on the Stinger's aerial, flap.h's; null, none). At once
// onto the magazine's as it's taken or the seated one grabbed (or the hand closing goes through it), eased onto it while it's held, and onto the
// lever's, the lid's or the belt's pinch while the hand is on them; eased out from the table it was on once it's let go of. The magazine's is the hand's
// table only while that hand has the magazine (the review of 84654d7: a lever let go of had its fingers eased out from the magazine's, a tip moving up
// to 12 cm in the let-go's one frame, 6 from the lever's own, for either hand on a lever it has a table for; the lid and the belt's pinch alike; and
// the other hand's magazine had taken this hand's table too).
inline void EaseFingers(FittedFingers& h, const Result& r, bool mine, const float (*magazine)[12], const float (*other)[12]) {
    if (mine && magazine && (r.took || r.grabbed || r.holding))
        h.table = magazine;
    if (mine && r.leverFingers)
        h.table = r.leverFingers;
    if (other)
        h.table = other;
    h.share = mine && magazine && (r.took || r.grabbed)
                  ? 1.0f
                  : h.share + (((mine && magazine && r.holding) || (mine && r.leverFingers) || other ? 1.0f : 0.0f) - h.share) * 0.35f;
}

// A fresh squeeze of this glove (side's) now would be this gun's (its seated magazine, its lever over or under, its lid, its belt), as Update would take
// it: the regrip leaves it alone (FreeHands' claim). The module at work with the other hand: none of this one's. Pure: nothing changes. palm: the caller's
// palm point on the glove (the front grip's measure, as Update's Frame::palm, when Update was last given one). apart (given): how far the part that claims
// it is from the hand, as Update measures it (the hand's middle from the lever's knob, the lid, the seated magazine, the handle in its notch; the belt's
// pinch from the belt; 0 for a hand the module already has something in), for the regrip's nearest-wins (grasp.h's HandIn::claimFrom: a hand nearer
// its own pistol grip than that regrips instead; the review of fc010e2).
bool Claims(const Gun& gun, const float* gunPose, const float* glove, const float* palm, int side = 0, float* apart = nullptr);
// A magazine is in the hand, on its way into the well, or being rocked out.
bool Holding();
// The hand the module has something of the gun's in (a magazine, the seated one, the lever, the lid, the belt): 0, 1; -1 none. hands.cpp feeds it that hand
// until it's done.
int BusySide();
// Gone without a fall.
void Clear();
// A belt fed gun as it's left by the game's own reload or at a new life: the belt laid, the lid shut. A handle in its notch likewise: home.
void BeltReset();
// The magazine in the left glove (pouch.cpp's, moved by the gun's handOffset): from the gun's frame with it seated to the gloves' bind space. Side 1: in the
// right glove, the left's mirrored about the magazine's own middle (MirrorHold). base: by its base (Gun::baseHold) where the gun has one.
void HoldFor(const Gun& gun, float* hold, int side = 0, bool base = false);
// Where that side's glove is to hold a magazine at magPose (tests).
void GloveFor(const Gun& gun, const float* magPose, float* glove, int side = 0, bool base = false);
// weapon.txt "magbase" (off without the line again since 0.1.23, the owner 2026-12-11: "it needs more work", for the polishing stage; on by default
// in 0.1.22 only; "magbase 1" on; skin.cpp's read sets it at the first frame, off here till then): a fresh magazine from the belly held standing on the palm by its floor plate,
// the seated one so when the hand closes on it turned as that grip has it, under its plate, and by its middle otherwise (split: BaseShare at or past
// which the turn is the base grip's; 0.5: the palm about 56 degrees off the base grip's, the heading about 81). Off: held only the old way, bit for bit.
// Only a gun with a base table (Gun::baseHold) is ever held so: every other one, on or off, as before. Read at a take; a magazine already in the hand
// keeps its grip.
void SetBaseGrip(bool on, float split = 0.5f);
bool BaseGripOn();
float BaseGripSplit();
// The magazine in the hand (or on its way home from it, or being drawn off the gun by it) is held by its base (tests, the scripted hand of heldtest).
bool BaseHeld();
// A fresh one from the belly would be held by its base now: the switch on and the gun with a base table (not a box: wide, with a way, or a belt).
bool BaseFromBelly(const Gun& gun);
// The seated one may be taken by its base on this gun now (the owner's rule, 2026-12-09: the grip as it was is kept; the review of int-1209):
// BaseFromBelly, a floor plate, and the two grips told apart by the hand's turn, a hand turned as the middle grip was fitted getting the middle grip
// (its share, BaseShare's measure of the left's fitted middle hold, under one half, the split as shipped). True on every gun with the grip as fitted
// (the middle grip's palm on the magazine's side, the base grip's under its plate: the share 0); false, the seated one taken by its middle wherever
// the hand closes, exactly as with magbase 0 (BaseShare -1, BaseTakes false), for a table fitted otherwise. The same for either hand. Pure.
bool BaseOnPull(const Gun& gun);
// How near a glove (side's) is turned to the base grip's turn on the seated magazine, for the split: the lesser of two shares, the way its palm faces
// against the way the base grip's palm faces (up the magazine's axis: 1 within 30 degrees of it, 0 at 75 or more off it, between by the cosine;
// handmag.cpp's kBaseTurnLeast and kBaseTurnMost), and its heading, its turn about the palm's normal (the way the forearm comes from) against the base
// grip's (1 within 60 degrees, 0 at 100 or more: kBaseHeadingLeast and kBaseHeadingMost; the review of 46d93e4, a palm up under the plate had been
// taken by its base at any heading, the forearm from the muzzle's side too). -1: nothing to measure (magbase off, no base tables or no plate) or never
// by its base on this gun (BaseOnPull false). Pure.
float BaseShare(const Gun& gun, const float* gunInverse, const float* glove, int side = 0);
// The base grip's take of the seated magazine (besides the middle grip's, OnMagazine, as before; and before it: a take this says yes to is by its
// base): only on a gun where BaseOnPull, the hand turned as the base grip has it (share, BaseShare, at or past the split, and above 0 whatever the
// split) and its middle (onGun, on the gun's frame) within 6 cm of where the base grip has it, under the floor plate (handmag.cpp's kBaseReach).
// apart: how far it is from there. Pure.
bool BaseTakes(const Gun& gun, const float* onGun, float share, int side, float* apart = nullptr);
// A hold of the left glove's (a part's frame to its bind space) as the right glove's mirror image, mirrored about the part's own middle, x = middle on the
// part's frame: S hold Mc (S = diag(-1, 1, 1), Mc the frame's mirror across x = middle); middle 0: S hold S, elements 1, 2, 3, 4 and 8 negated (pouch.cpp's).
void MirrorHold(const float* hold, float middle, float* out);
// The x on the gun's frame a part of it is mirrored about for the right hand: the seated magazine's (or box's) own middle (grab's, a wide box's half way to
// grabTo); and whether that's off the gun's middle (a box hung on its side: the M240's).
float PartMiddle(const Gun& gun);
bool OffMiddle(float middle);
// The side's own table on the lever (over, or from below when under and the gun has one), and its fingers: the left's as fitted; the right's the left's
// mirrored for a lever on the gun's middle; none (a fist with the real wrist) for the right on a lever off it. mirrored: room for the right's table.
const float* LeverHoldFor(const Gun& gun, int side, bool under, float* mirrored, const float (**fingers)[12]);
// The point a fist closes round, in that side's glove's bind space (a knob taken with no table goes there): the film rounds' places (freeplaces.cpp).
void FistPoint(int side, float* out);
// weapon.txt, to tune them with the user in the headset: how fast a fresh one has to hit the old one to knock it out (m/s along the gun), how near the well a magazine goes home by itself (m, its top from the well's
// mouth), how long it takes (s).
void SetKnockSpeed(float metresPerSecond);
void SetMagnetReach(float metres);
void SetFlyTime(float seconds);

}
