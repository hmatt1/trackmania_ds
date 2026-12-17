// Overlay 2, 0x0211a91c..0x0211d9b0 (.text), 0x0212d5f4..0x0212d8b4 (.data), 0x0212c4fc..0x0212c550 (.init),
// 0x0212c72c..0x0212c730 (.ctor), 0x0212e5c0..0x0212e5dc (.bss): one translation unit, Thumb code then ARM code
// (0x0211a91c..0x0211bb78, after nitro/code32.h at the end of the file, so the __sinit is ARM too).
//
// RaceHud (raceHud, 0x710 bytes, made by src/unk_02091efc.cpp): the race's HUD. Its parts are the
// main program's (the lap and position sprites lapCounter/unk_02C, the texts messages, the counters splitTime/splitDiff, the
// "Retries" texts retriesPanel, the hot seat panel hotSeatPanel, the network texts networkPanel); load (vf0) sets them up for the game
// mode (raceSetup->mode) with the bottom screen's background, the track name texts (0x0211bd68) and the
// two text layers topTree/bottomTree; unload (vf1) takes them down. The functions come in the reverse of their order here.
// Names are placeholders except where the code shows what a thing is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "unk_0203df5c.h"
#include "unk_0203ff90.h"
#include "unk_02042600.h"
#include "unk_02042aa4.h"
#include "unk_02046e5c.h"
#include "unk_02047bfc.h"
#include "unk_02070894.h"
#include "unk_02077390.h"
#include "unk_0208a344.h"
#include "unk_0208a960.h"
#include "unk_0209f3d8.h"
#include "unk_020b7f00.h"
#include "unk_020ffbe0.h"
#include "unk_020ffc58.h"
#include "unk_027e0bb4.h"

// ---- what the unit uses from elsewhere (dsd's names) ----

// A counter of overlay 2's (84 bytes; as in src/unk_020c6010.cpp).
struct HudTimer {
    u8 unk_00[0x28];
    s32 time;  // See src/unk_ov002_0210e5cc.cpp. Was unk_28.
    u8 unk_2C[0x54 - 0x2c];

    HudTimer();
    ~HudTimer();
    void setTime(s32 v);
    void setDashes(int v);
    void update(s32 v);
    void setShown(u8 show);
    void removeSprites();
    void createSprites(const Unk_Vec2& pos, int a, int b, u8 c, int d, u8 e);
};

// The HUD's parts (src/unk_020b1454.h, with the counter above).
struct Unk_020b1770 {
    u8 unk_00;
    u8 unk_01;
    Unk_0203fb84_T<Unk_02070894> unk_04[3];

    Unk_020b1770();
    ~Unk_020b1770();
    void func_020b1574(u8 show);
    void func_020b1594();
    void func_020b1598();
    void func_020b1628(int mode);
};

struct Unk_020b1de4 {
    u8 unk_00;
    u8 unk_01;
    s32 unk_04;
    s32 unk_08;
    fx32 unk_0C;
    Unk_0203fb84_T<Unk_02070894> unk_10[5];

    Unk_020b1de4();
    ~Unk_020b1de4();
    void func_020b179c(u32 n);
    void func_020b1adc();
    void func_020b1aec(u8 show);
    void func_020b1b38();
    void func_020b1bcc(int mode);
};

struct Unk_020b2228 {
    u8 unk_00;
    u8 unk_01;
    s32 unk_04;
    u8 unk_08;
    Unk_Ptr<Unk_0208fd8c> unk_0C;
    Unk_Ptr<Unk_0208fd8c> unk_10;
    Unk_Ptr<Unk_0208fd8c> unk_14;

    Unk_020b2228();
    ~Unk_020b2228();
    void func_020b1e8c(u8 show);
    void func_020b1efc();
    void func_020b1f00();
    void func_020b1f04(int mode);
};

struct Unk_020b2548 {
    u8 unk_00;
    u8 unk_01;
    Unk_Ptr<Unk_0208fd8c> unk_04;
    HudTimer unk_08;
    Unk_Ptr<Unk_0208fd8c> unk_5C;
    HudTimer unk_60;

    Unk_020b2548();
    ~Unk_020b2548();
    void func_020b223c(s32 v);
    void func_020b2258(u8 show);
    void func_020b2290();
    void func_020b2294();
    void func_020b22a8(int mode);
};

// src/unk_020cdb94.cpp.
struct Unk_020cde4c {
    u8 unk_00;
    u8 unk_01;
    u8 unk_02;
    Unk_0203fb84_T<Unk_02070894> unk_04;
    s32 unk_08;
    s32 unk_0C;

    Unk_020cde4c();
    ~Unk_020cde4c();
    void func_020cdd24(BOOL b);
    void func_020cdc9c();
    void func_020cdc98();
    void func_020cdbac(s32 t);
    void func_020cdb94(u8 v);
};

// src/unk_020cdfec.cpp.
struct Unk_020ce7e4 {
    Unk_0203fb84_T<Unk_02070894> unk_00[9];
    Unk_0203fb84_T<Unk_020578d4> unk_24;
    Unk_0203fb84_T<Layer> unk_28;
    fx32 unk_2C;
    u8 unk_30;
    s32 unk_34;
    s32 unk_38;
    s32 unk_3C;
    u8 unk_40;
    u8 unk_41;
    s32 unk_44;
    s32 unk_48;
    s32 unk_4C;
    u8 unk_50;
    s32 unk_54;

    Unk_020ce7e4();
    ~Unk_020ce7e4();
    void func_020ce434();
    void func_020ce338();
    void func_020ce2fc(u8 v);
    static void func_020ce2e8(Unk_Vec2* pos);
    void func_020ce2ac();
    void func_020ce270();
    void func_020ce248(fx32 t);
};

// The hot seat panel (src/unk_020b536c.cpp), 0x254 bytes.
struct Unk_020b7068 {
    u32 unk_000[0x254 / 4];

    Unk_020b7068();
    ~Unk_020b7068();
    void func_020b5a10();
    void func_020b5b00();
};

// The network race's texts (src/unk_020c6010.cpp), 0x204 bytes.
struct Unk_020c6ffc {
    u32 unk_000[0x204 / 4];

    Unk_020c6ffc();
    ~Unk_020c6ffc();
    void func_020c6168();
    void func_020c6260();
};

// The HUD's backing quads (src/unk_0209f724.cpp).
struct Unk_0209f7ec : Unk_02077374_Sys {
    u8 unk_14;
    u8 unk_15;
    u8 unk_16;
    u8 unk_17;
    s32 unk_18;

    Unk_0209f7ec(const char* name);
    virtual ~Unk_0209f7ec();
    virtual void vf0(u32 frame);
    virtual BOOL vf1();
    virtual BOOL vf2();
    virtual void vf3(VecFx32* right, VecFx32* up);
    void func_01ffeddc(BOOL b);
};

// Overlay 2's race object (raceTrack); only what this file uses.
struct Unk_ov002_0212e598_58 {
    u8 unk_00[0x1c];
    s32 unk_1C;
};

struct RaceTrack {
    u32 unk_00;
    TrackInfo unk_04;
    Unk_ov002_0212e598_58* state;  // See src/unk_ov002_021134b8.cpp. Was unk_58.
    u8 unk_5C[0x24ac - 0x5c];
    s32 lapCount;  // the laps; see src/unk_ov002_021134b8.cpp. Was unk_24AC.
};

// The hot seat race (src/unk_020b2570.cpp); only the member called here.
struct HotSeatRace {
    CarRecording* func_020b273c();
};

extern "C" {
extern RaceTrack* raceTrack;
extern Progression* progression;
extern Unk_020ffc08* data_020ffc08;

Unk_Ptr<Unk_0208afe0> func_020910a4(Unk_020ffc08* m, int i);
Unk_0208fd8c* func_02090fa4(Unk_020ffc08* m, const char* s, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);
Unk_0208e034* func_02090e0c(Unk_020ffc08* m, u32 kind, const Unk_Vec2& pos);
Unk_02091090_Entry* func_02091090(Unk_020ffc08* m, u32 i);
// REVISIT: see src/unk_020c6010.cpp; 0x0208f868's real form is not known.
Unk_Ptr<Unk_0208e034> func_0208f868(Unk_0208e034* p);
u32 func_0208a390(const char* s);
void getPuzzleMedalTargets(Progression* p, s32* a, s32* b, s32* c, int mode, u32 d, u32 e);
void getPlatformMedalTargets(Progression* p, s32* a, s32* b, s32* c, int mode, u32 d, u32 e);
Unk_Ptr<Unk_02090a08> func_020b218c(struct RaceHud* p);
Unk_Vec2 func_ov002_0210eb0c(int a);
void hudTimerStop(HudTimer* p);
void hudTimerStart(HudTimer* p);
void hudTimerSetCountDown(HudTimer* p);
void hudTimerSetCountUp(HudTimer* p);
void hudTimerBlink(HudTimer* p, int v);
void hudTimerReset(HudTimer* p);
void func_ov002_0210af48(elVisualParticle* p, NameId<GraphicsNames> key);

// REVISIT: these members take an argument in the ROM (the callers pass it in r1) though dsd's names (and the units
// that define them) have none: called by their symbol names with the argument.
void _ZN12Unk_020b177013func_020b1454Ev(Unk_020b1770* p, int a);
void _ZN12Unk_020b1de413func_020b19b8Ev(Unk_020b1de4* p, int a);
void _ZN12Unk_020b222813func_020b1eb0Ev(Unk_020b2228* p, int a);
void _ZN12Unk_020b86ec13func_020b7ff8Ev(Unk_020b86ec* p, int a);
void _ZN12Unk_020b706813func_020b5fc4Ev(Unk_020b7068* p, int a);
void _ZN12Unk_020c6ffc13func_020c63b4Ev(Unk_020c6ffc* p, int a);
void _ZN12Unk_020ce7e413func_020ce538ERK8Unk_Vec2iihl(Unk_020ce7e4* p, const Unk_Vec2& pos, int a, int b, u8 c, s32 d,
                                                      int e);
}

void func_020baafc(Unk_02047bfc* e, const Unk_02047bfc::H& h);

// ---- the unit ----

typedef NameId<SpriteNames> Unk_0212e5c0_H;

// EVIDENCE: the race's HUD: load creates the "HUD/Screen/..." backgrounds ("SoloHUDBottomScreen",
//   "HotSeatHUDBottomScreen", "MultiHUDBottomScreen", "BlankTextStrip"), the "HUD/Backing" quads and the HUD's
//   parts (laps, race clock, split times, "Retries" texts, hot seat and network panels); updateRace's caller
//   (src/unk_01fffa74.cpp) runs raceHudUpdate each frame. Was Unk_0212e5c0.
struct RaceHud {
    Unk_020b1de4 lapCounter;  // EVIDENCE: setLaps gives it raceTrack->lapCount (func_020b179c). Was unk_004.
    u8 lapsShown;             // EVIDENCE: setLaps sets it when there is more than one lap. Was unk_028.
    // NOTE: three digit sprites (src/unk_020b1454.h); the position by this file's header comment, not shown here.
    Unk_020b1770 unk_02C;
    Unk_020b2228 messages;    // EVIDENCE: func_020b1e1c shows a text for a number of frames (src/unk_0203ff90.cpp
                              //   passes one). Was unk_03C.
    u8 countdownShown;        // EVIDENCE: set with countdown shown (raceHudRestart). Was unk_054.
    Unk_020cde4c countdown;   // EVIDENCE: its func_020cdbac picks frames 10..13 from the race clock
                              //   (src/unk_020cdb94.cpp), raceHudRestart shows it when counting down. Was unk_058.
    Unk_020ce7e4 splitTime;   // EVIDENCE: shows the race clock at a checkpoint (raceHudShowSplitGhost). Was unk_068.
    Unk_020ce7e4 splitDiff;   // EVIDENCE: shows the difference to the ghost's / hot seat time there. Was unk_0C0.
    s32 splitFrames;          // EVIDENCE: 120 frames the split times stay (raceHudUpdate). Was unk_118.
    u8 splitShown;            // EVIDENCE: set with the split times shown. Was unk_11C.
    Unk_0203fb84_T<Unk_0209f7ec> backing;  // EVIDENCE: made with "HUD/Backing" (raceHudCreateBacking). Was unk_120.
    Unk_0203fb84_T<elVisualParticle> backingVisual;  // EVIDENCE: draws backing (its unk_18). Was unk_124.
    HudTimer raceClock;       // EVIDENCE: the race time (its time is read as the race clock by the race states,
                              //   the players' finish times and the result screens). Was unk_128.
    u8 clockShown;            // EVIDENCE: raceHudShowClock sets it, raceHudShowRetries clears it. Was unk_17C.
    Unk_Ptr<Unk_0208fd8c> trackNameText;  // EVIDENCE: getTrackNameAndAuthor's track name. Was unk_180.
    Unk_Ptr<Unk_0208fd8c> authorText;     // EVIDENCE: its author ("Firebrand" when none). Was unk_184.
    u8 showTrackName;         // EVIDENCE: load makes the two texts only when set. Was unk_188.
    Unk_0203fb84_T<Unk_02047bfc> topStrip;  // EVIDENCE: "HUD/Screen/BlankTextStrip" (or 2, or
                                            //   "Editor/Screen/PauseTopBG"); raceHudSetMenuOpen shows it. Was unk_18C.
    Unk_0203fb84_T<Unk_02047bfc> bottomBackground;  // EVIDENCE: "HUD/Screen/*HUDBottomScreen". Was unk_190.
    fx32 bottomScrollX;       // EVIDENCE: moved by 0x800 a frame into bottomBackground's unk_2C. Was unk_194.
    fx32 bottomScrollY;       // EVIDENCE: the same into its unk_30. Was unk_198.
    u8 bottomScrolls;         // EVIDENCE: the scroll runs only when set. Was unk_19C.
    s32 topStripHideFrames;   // EVIDENCE: counts down, hides topStrip at 0 (raceHudUpdate). Was unk_1A0.
    u32 ghostChoice;  // compared unsigned (0x0211ae08). EVIDENCE: GhostSelectScreen's chosen item ("GhostAll",
                      //   "GhostGold", ...) through raceHudSetGhostChoice. Was unk_1A4.
    s32 targetGhost;          // EVIDENCE: the ghost whose time is the target (getNextTargetTime's index). Was unk_1A8.
    Unk_020b2548 targetPanel; // EVIDENCE: the "TargetText" and "BestText" texts and counters (src/unk_020b1454.h).
                              //   Was unk_1AC.
    u8 targetPanelShown;      // EVIDENCE: set with targetPanel shown. Was unk_260.
    Unk_020b86ec retriesPanel;  // EVIDENCE: the "Retries", "TargetText" and "BestTriesText" texts
                                //   (src/unk_020b7f00.h). Was unk_264.
    u8 retriesShown;          // EVIDENCE: raceHudShowRetries sets it. Was unk_294.
    Unk_020b7068 hotSeatPanel;  // EVIDENCE: the hot seat panel (src/unk_020b536c.cpp). Was unk_298.
    Unk_020c6ffc networkPanel;  // EVIDENCE: the network race's texts (src/unk_020c6010.cpp). Was unk_4EC.
    u8 topShown;              // EVIDENCE: raceHudShowTop sets it, raceHudHideTop clears it. Was unk_6F0.
    u8 bottomShown;           // EVIDENCE: raceHudShowBottom sets it (bottomBackground follows). Was unk_6F1.
    Unk_Ptr<Unk_02090a08> topTree;     // EVIDENCE: the tree of layer 0, shown with topShown. Was unk_6F4.
    Unk_Ptr<Unk_02090a08> bottomTree;  // EVIDENCE: the tree of layer 1, shown with bottomShown. Was unk_6F8.
    Unk_Ptr<Unk_0208e034> netIcon;     // EVIDENCE: the network icon (kind 15 or 7) in mode 2. Was unk_6FC.
    s32 netIconFrame;         // EVIDENCE: the icon's first frame; raceHudUpdateNetIcon adds the link's. Was unk_700.
    // NOTE: unk_704 turns on 0x0211b748, which moves unk_708 by 1.0 a frame towards unk_70C and sets layer 0's
    //   visible rows and scale from it (a vertical zoom of the top screen?); nothing in this file sets them.
    u8 unk_704;
    fx32 unk_708;
    fx32 unk_70C;

    RaceHud();
    // EVIDENCE: load/unload: src/unk_02091efc.cpp calls load when the race is set up and unload before deleting
    //   raceHud; load makes the parts, unload removes them. Were vf0, vf1.
    virtual void load();
    virtual void unload();
    virtual ~RaceHud();

    // The laps: the lap sprites when there is more than one.
    void setLaps() {
        s32 n = raceTrack->lapCount;
        if (n > 1) {
            lapsShown = 1;
            lapCounter.func_020b179c(n);
            if (n > 9) {
                backing->func_01ffeddc(0);
            } else {
                backing->func_01ffeddc(1);
            }
        } else {
            lapsShown = 0;
        }
        backing->unk_15 = lapsShown;
        if (lapsShown) {
            lapCounter.func_020b1aec(1);
        }
    }
};

// REVISIT: two pointers nothing uses (the compiler drops them, their strings stay in the pool): they put
// "HUD/Screen/Background" and "HUD/screen/HUD_palette" at the pool's start. The three used pointers are declared in
// the reverse of their .data order (0x0212d5fc, 0x0212d5f8, 0x0212d5f4), which alone gives the other pool order.
static const char* Unk_0212e5c0_background = "HUD/Screen/Background";
static const char* Unk_0212e5c0_palette = "HUD/screen/HUD_palette";

extern "C" {
const char* data_ov002_0212d5fc = "HUD/cell/HUD_UI_palette";
const char* data_ov002_0212d5f8 = "HUD/Backing";
const char* data_ov002_0212d5f4 = "HUD/screen/HUD_palette";
}

static Unk_Vec2 data_ov002_0212e5cc(0, 0);
static Unk_Vec2 data_ov002_0212e5d4(FX32_CONST(128), FX32_CONST(35));
static Unk_Vec2 data_ov002_0212e5c4(FX32_CONST(60), FX32_CONST(36));

// Defined after the statics above: the order of the .bss items follows (0x0212e5c0 first).
extern "C" RaceHud* raceHud;
// EVIDENCE: the one RaceHud (src/unk_02091efc.cpp news and deletes it with the race). Was data_ov002_0212e5c0.
RaceHud* raceHud;

extern "C" {
void func_ov002_0211a91c(RaceHud* p, u8 v);
void getTrackName(char* buf, u32 size);
void getTrackNameAndAuthor(char* a, u32 aSize, char* b, u32 bSize);
void raceHudSetMenuOpen(RaceHud* p, int a, int b, int c);
void getNextTargetTime(s32 a, s32 b, s32 c, s32 v, s32* out, s32* idx);
void getGhostFinishTimes(s32* a, s32* b, s32* c);
void raceHudSetupTargets(RaceHud* p);
void raceHudSetGhostChoice(RaceHud* p, s32 v);
void raceHudHideBottom(RaceHud* p);
void raceHudShowBottom(RaceHud* p);
void raceHudHideTop(RaceHud* p);
void raceHudShowTop(RaceHud* p);
void func_ov002_0211b748(RaceHud* p);
void raceHudUpdateNetIcon(RaceHud* p);
void raceHudReset(RaceHud* p);
void raceHudUpdate(RaceHud* p, int arg);
void raceHudCreateBacking(RaceHud* p);
void raceHudUpdateTrackName(RaceHud* p);
void raceHudCreateTrackName(RaceHud* p, fx32 x, fx32 y);
void raceHudShowRetries(RaceHud* p);
void raceHudShowClock(RaceHud* p);
void raceHudUpdateBest(RaceHud* p);
void raceHudOnFinish(RaceHud* p);
void raceHudShowSplitHotSeat(RaceHud* p, u32 sel);
void raceHudShowSplitGhost(RaceHud* p, u32 sel);
void raceHudOnCheckpoint(RaceHud* p, u32 sel);
void raceHudRestart(RaceHud* p, u8 a);
void raceHudLoadPalette(RaceHud* p);
}

RaceHud::RaceHud()
    : lapsShown(0), countdownShown(1), splitFrames(0), splitShown(0), clockShown(1), showTrackName(1), bottomScrollX(0), bottomScrollY(0), topStripHideFrames(0),
      ghostChoice(0), targetGhost(0), targetPanelShown(0), retriesShown(0), topShown(0), bottomShown(0), netIconFrame(0), unk_704(0), unk_708(0),
      unk_70C(0) {}

RaceHud::~RaceHud() {}

// EVIDENCE: loads "HUD/cell/HUD_UI_palette" (data_ov002_0212d5fc) on both screens (vf72); src/unk_02091efc.cpp
//   calls it after RaceHud::load. Was func_ov002_0211d454.
void raceHudLoadPalette(RaceHud* p) {
    GraphicsManagerBase* g = graphicsManager;
    g->setSpritePalette(Unk_0212e5c0_H(data_ov002_0212d5fc), 1);
    g->setSpritePalette(Unk_0212e5c0_H(data_ov002_0212d5fc), 0);
}

// EVIDENCE: resets the race clock (to 3.0 counting down with the start countdown shown when `a`, else 0),
//   the targets, the split times, then starts the clock; raceTrack's reset (func_ov002_02115bac) calls it with
//   unk_24A4 == 0, RaceState's countdown with countdownRunning. Was func_ov002_0211d3ac.
void raceHudRestart(RaceHud* p, u8 a) {
    hudTimerReset(&p->raceClock);
    if (a) {
        p->raceClock.setTime(0x3000);
        hudTimerSetCountDown(&p->raceClock);
        p->countdownShown = 1;
        p->countdown.func_020cdb94(1);
    } else {
        p->raceClock.setTime(0);
        hudTimerSetCountUp(&p->raceClock);
        p->countdownShown = 0;
        p->countdown.func_020cdb94(0);
    }
    raceHudSetupTargets(p);
    p->splitFrames = 0;
    p->splitShown = 0;
    p->backing->unk_16 = p->splitShown;
    p->splitTime.func_020ce2fc(0);
    p->splitDiff.func_020ce2fc(0);
    hudTimerStart(&p->raceClock);
}

// REVISIT (both mode tests here and in 0x0211d078): `!(m != 5 && m != 4)` gives the ROM's two compares; `m == 5 || m == 4`
// gives a range test.
// EVIDENCE: raceTrackOnCheckpoint calls it with the checkpoint's number; shows the split times by game mode
//   (ghost in 1/3, hot seat in 4/5, the clock alone in 2). Was func_ov002_0211d328.
void raceHudOnCheckpoint(RaceHud* p, u32 sel) {
    RaceSetup* g = raceSetup;
    if (g->mode == 1 || g->mode == 3) {
        raceHudShowSplitGhost(p, sel);
    }
    if (!(g->mode != 5 && g->mode != 4)) {
        raceHudShowSplitHotSeat(p, sel);
    }
    if (g->mode == 2) {
        p->splitTime.func_020ce248(p->raceClock.time);
        p->splitTime.func_020ce2fc(1);
        p->splitDiff.func_020ce2fc(0);
        p->splitFrames = 120;
        p->splitShown = 1;
        p->backing->unk_16 = 1;
        p->backing->unk_17 = 1;
    }
}

// EVIDENCE: the race clock against the target ghost's (targetGhost) checkpoint time (getCheckpointTime) or, for
//   255, its finish time; shown for 120 frames. Was func_ov002_0211d21c.
void raceHudShowSplitGhost(RaceHud* p, u32 sel) {
    PlayerManager* pl = playerManager;
    RaceTrack* race = raceTrack;
    u32 t = race->lapCount - race->state->unk_1C;
    u32 best = 0;
    if (p->targetGhost < pl->unk_28 && playerManagerGetGhost(pl, p->targetGhost)->unk_D4) {
        if (sel == 255) {
            best = playerManagerGetGhost(pl, p->targetGhost)->unk_D4->unk_B0;
        } else {
            best = ((CarRecording*)playerManagerGetGhost(pl, p->targetGhost)->unk_D4)->getCheckpointTime(sel, t);
        }
    }
    s32 cur = p->raceClock.time;
    s32 d = cur - best;
    if (d > 0) {
        p->splitDiff.func_020ce270();
    } else {
        d *= -1;
        p->splitDiff.func_020ce2ac();
    }
    p->splitTime.func_020ce248(cur);
    p->splitDiff.func_020ce248(d);
    p->splitTime.func_020ce2fc(1);
    if (raceSetup->difficulty != 6) {
        p->backing->unk_17 = 0;
        p->splitDiff.func_020ce2fc(1);
    } else {
        p->backing->unk_17 = 1;
    }
    p->splitFrames = 120;
    p->splitShown = 1;
    p->backing->unk_16 = p->splitShown;
}

// EVIDENCE: the same against the hot seat race's (state 0x29) recording. Was func_ov002_0211d144.
void raceHudShowSplitHotSeat(RaceHud* p, u32 sel) {
    RaceTrack* race = raceTrack;
    u32 t = race->lapCount - race->state->unk_1C;
    u32 best = 0;
    GameState* o = stateMachine->getState(0x29);
    if (o != 0) {
        CarRecording* gh = ((HotSeatRace*)o)->func_020b273c();
        if (gh != 0) {
            if (sel == 255) {
                best = gh->finishTime;
            } else {
                best = gh->getCheckpointTime(sel, t);
            }
        }
    }
    s32 cur = p->raceClock.time;
    s32 d = cur - best;
    if (d > 0) {
        p->splitDiff.func_020ce270();
    } else {
        d *= -1;
        p->splitDiff.func_020ce2ac();
    }
    p->splitTime.func_020ce248(cur);
    p->splitDiff.func_020ce248(d);
    p->splitTime.func_020ce2fc(1);
    // REVISIT: u8 constants, so the result is not truncated again (as in src/unk_0208a960.h's func_0208c494).
    p->splitDiff.func_020ce2fc(best != 0 ? (u8)1 : (u8)0);
    p->splitFrames = 120;
    p->splitShown = 1;
    p->backing->unk_16 = p->splitShown;
    p->backing->unk_17 = best != 0 ? 0 : 1;
}

// EVIDENCE: the split times for 255 (the finish), stops the race clock (hudTimerStop), raceHudUpdateBest, and
//   blinks the clock; RaceState's onFinishLine path calls it (src/unk_020052cc.cpp). Was func_ov002_0211d078.
void raceHudOnFinish(RaceHud* p) {
    RaceSetup* g = raceSetup;
    if (g->mode == 1 || g->mode == 3) {
        raceHudShowSplitGhost(p, 255);
    }
    if (!(g->mode != 5 && g->mode != 4)) {
        raceHudShowSplitHotSeat(p, 255);
    }
    if (g->mode == 2) {
        p->splitTime.func_020ce248(p->raceClock.time);
        p->splitTime.func_020ce2fc(1);
        p->splitDiff.func_020ce2fc(0);
        p->splitFrames = 120;
        p->splitShown = 1;
        p->backing->unk_16 = 1;
        p->backing->unk_17 = 1;
    }
    hudTimerStop(&p->raceClock);
    raceHudUpdateBest(p);
    if (p->clockShown) {
        hudTimerBlink(&p->raceClock, 1000);
    }
    if (p->retriesShown) {
        p->retriesPanel.func_020b7f7c(1000);
    }
}

// EVIDENCE: puts the race clock (or the retries) into the best counter when it beats the saved record
//   (func_020cbf78 / func_020cbe50 / func_020cbed0 of the profile's record table) and blinks it.
//   Was func_ov002_0211cf38.
void raceHudUpdateBest(RaceHud* p) {
    RaceSetup* g = raceSetup;
    SaveTables* sv = saveTables;
    Unk_020cc8b0* rec = (Unk_020cc8b0*)sv->tables[sv->profile * 3 + 2].table;
    s32 mode = g->mode;
    if (mode == 2 || mode == 4 || mode == 5) {
        return;
    }
    if (mode == 6) {
        RaceTrack* race = raceTrack;
        if (race->unk_04.unk_01 == 0) {
            s32 t = p->raceClock.time;
            s32 lim = g->unk_18;
            if (t < lim || lim == 0) {
                p->targetPanel.unk_60.setDashes(0);
                p->targetPanel.unk_60.setTime(t);
                hudTimerBlink(&p->targetPanel.unk_60, 1000);
            }
            return;
        }
        s32 v = p->retriesPanel.func_020b7f80();
        if (v < race->unk_04.unk_02) {
            p->retriesPanel.func_020b7f40(v);
            p->retriesPanel.func_020b7f3c(1000);
        }
        return;
    }
    if (mode == 8) {
        s32 v = p->retriesPanel.func_020b7f80();
        if (v < rec->func_020cbed0(mode, g->difficulty, (u8)g->trackNumber)) {
            p->retriesPanel.func_020b7f40(v);
            p->retriesPanel.func_020b7f3c(1000);
        }
        return;
    }
    s32 t = p->raceClock.time;
    s32 best;
    if (mode == 3 || mode == 1) {
        best = rec->func_020cbf78(g->environment, g->difficulty, (u8)g->trackNumber);
    } else if (mode == 7) {
        best = rec->func_020cbe50(g->difficulty, (u8)g->trackNumber);
    }
    if (t < best || best == 0) {
        p->targetPanel.unk_60.setDashes(0);
        p->targetPanel.unk_60.setTime(t);
        hudTimerBlink(&p->targetPanel.unk_60, 1000);
    }
}

// EVIDENCE: shows the race clock and targetPanel, hides retriesPanel (modes 1, 3, 6, 7). Was func_ov002_0211cef0.
void raceHudShowClock(RaceHud* p) {
    p->clockShown = 1;
    p->raceClock.setShown(1);
    p->targetPanelShown = 1;
    p->targetPanel.func_020b2258(1);
    p->retriesShown = 0;
    p->retriesPanel.func_020b7fb0(0);
}

// EVIDENCE: hides the race clock and targetPanel, shows retriesPanel ("Retries"; platform mode 8 and
//   PuzzleTestDrive's platform tracks). Was func_ov002_0211cea8.
void raceHudShowRetries(RaceHud* p) {
    p->clockShown = 0;
    p->raceClock.setShown(0);
    p->targetPanelShown = 0;
    p->targetPanel.func_020b2258(0);
    p->retriesShown = 1;
    p->retriesPanel.func_020b7fb0(1);
}

// The two counters' places (splitTime above splitDiff, centred). REVISIT: this and the next helper are inline
// functions for load's stack slots: their locals and temporaries come after load's own (the ROM's order).
static inline void Unk_0212e5c0_placeTimes(RaceHud* p) {
    Unk_Vec2 size;
    Unk_020ce7e4::func_020ce2e8(&size);
    fx32 x = FX32_CONST(128) - size.x / 2;
    _ZN12Unk_020ce7e413func_020ce538ERK8Unk_Vec2iihl(&p->splitTime, Unk_Vec2(x, FX32_CONST(12)), 0, 18, 0, 0, 1);
    _ZN12Unk_020ce7e413func_020ce538ERK8Unk_Vec2iihl(&p->splitDiff, Unk_Vec2(x, FX32_CONST(31)), 0, 18, 0, 0, 1);
    p->splitTime.func_020ce2fc(0);
    p->splitDiff.func_020ce2fc(0);
}

// The network icon (mode 2).
static inline void Unk_0212e5c0_netIcon(RaceHud* p, Unk_020ffc08* m) {
    Unk_020ffc5c* net = data_020ffc5c;
    if (net->func_02095484()) {
        u32 kind = net->unk_00 ? 15 : 7;
        p->netIcon = func_02090e0c(m, kind, data_ov002_0212e5cc);
        p->bottomTree->func_0209073c(p->netIcon);
        p->netIconFrame = func_02091090(m, kind)->unk_09;
    }
}

void RaceHud::load() {
    Unk_020ffc08* m;
    Unk_Vec2 namePos;
    Unk_0203fb84_T<Layer> layer = data_020f35e0->func_0203dc64(0);
    topTree = new Unk_02090a08(layer, 0);
    bottomTree = new Unk_02090a08(layer, 1);
    messages.func_020b1f04(0);
    countdown.func_020cdd24(0);
    lapCounter.func_020b1bcc(0);
    unk_02C.func_020b1628(0);
    Unk_0212e5c0_placeTimes(this);
    raceHudCreateBacking(this);
    setLaps();
    Unk_Vec2 pos(FX32_CONST(142), FX32_CONST(44));
    namePos = data_ov002_0212e5c4;
    s32 mode = raceSetup->mode;
    switch (mode) {
    case 1:
    case 3:
    case 6:
    case 7:
    case 8: {
        Unk_Vec2 v = func_ov002_0210eb0c(0);
        pos = Unk_Vec2(FX32_CONST(128) - v.x / 2, FX32_CONST(95));
        namePos = data_ov002_0212e5d4;
        break;
    }
    case 2:
        m = data_020ffc08;
        Unk_0212e5c0_netIcon(this, m);
        break;
    case 4:
    case 5:
        break;
    default:
        return;
    }
    targetPanel.func_020b22a8(1);
    retriesPanel.func_020b81cc(1);
    raceClock.createSprites(pos, 1, 17, 0, 0, 0);
    if (showTrackName) {
        raceHudCreateTrackName(this, namePos.x, namePos.y);
    }
    switch (mode) {
    case 1:
    case 3:
    case 6:
    case 7:
        raceHudShowClock(this);
        break;
    case 8:
        raceHudShowRetries(this);
        break;
    }
    if (mode == 7) {
        topStrip = new (data_020fbf2c) Unk_02047bfc(Unk_02047bfc::H("Editor/Screen/PauseTopBG"));
        topStrip->unk_34 = 6;
        func_020baafc(topStrip, Unk_02047bfc::H("Editor/Screen/Help_All"));
    } else if (mode == 6) {
        topStrip = new (data_020fbf2c) Unk_02047bfc(Unk_02047bfc::H("HUD/Screen/BlankTextStrip2"));
        topStrip->unk_34 = 2;
        func_020baafc(topStrip, Unk_02047bfc::H("HUD/Screen/hud_palette"));
    } else {
        topStrip = new (data_020fbf2c) Unk_02047bfc(Unk_02047bfc::H("HUD/Screen/BlankTextStrip"));
        topStrip->unk_34 = 2;
        func_020baafc(topStrip, Unk_02047bfc::H("HUD/Screen/hud_palette"));
    }
    topStrip->func_02070a04(0, 1);
    topStrip->unk_10 = 0;
    layer->func_02057ba4(topStrip);
    GraphicsManagerBase* g = graphicsManager;
    g->loadMap(Unk_02047bfc::H("HUD/Screen/BlankTextStrip"), 0);
    g->loadMap(Unk_02047bfc::H("HUD/Screen/BlankTextStrip2"), 0);
    g->loadMap(Unk_02047bfc::H("HUD/Screen/pausebottomscreen"), 0);
    g->loadSprite(Unk_0212e5c0_H("fonts/cell/font48"));
    g->loadSprite(Unk_0212e5c0_H("fonts/cell/font32"));
    g->loadSprite(Unk_0212e5c0_H("fonts/cell/font20"));
    g->loadSprite(Unk_0212e5c0_H("hud/cell/pausedividers"));
    g->loadSprite(Unk_0212e5c0_H("hud/cell/timericon"));
    g->loadSprite(Unk_0212e5c0_H("hud/cell/coppers"));
    g->loadSprite(Unk_0212e5c0_H("hud/cell/ab"));
    g->loadSprite(Unk_0212e5c0_H("fe/cell/arrows_cursor"));
    bottomScrolls = 0;
    switch (mode) {
    case 1:
    case 3:
    case 6:
    case 7:
    case 8:
        bottomBackground = new (data_020fbf2c) Unk_02047bfc(Unk_02047bfc::H("HUD/Screen/SoloHUDBottomScreen"));
        bottomBackground->unk_34 = 4;
        func_020baafc(bottomBackground, Unk_02047bfc::H(data_ov002_0212d5f4));
        bottomBackground->func_02070a04(0, 1);
        layer->func_02057ba4(bottomBackground);
        break;
    case 4:
    case 5:
        bottomBackground = new (data_020fbf2c) Unk_02047bfc(Unk_02047bfc::H("HUD/Screen/HotSeatHUDBottomScreen"));
        bottomBackground->unk_34 = 4;
        func_020baafc(bottomBackground, Unk_02047bfc::H(data_ov002_0212d5f4));
        bottomBackground->func_02070a04(0, 1);
        layer->func_02057ba4(bottomBackground);
        break;
    case 2:
        bottomBackground = new (data_020fbf2c) Unk_02047bfc(Unk_02047bfc::H("HUD/Screen/MultiHUDBottomScreen"));
        bottomBackground->unk_34 = 4;
        func_020baafc(bottomBackground, Unk_02047bfc::H(data_ov002_0212d5f4));
        bottomBackground->func_02070a04(0, 1);
        layer->func_02057ba4(bottomBackground);
        g->loadMap(Unk_02047bfc::H("HUD/Screen/singlemulticardendofracebottombg"), 0);
        break;
    }
    if (bottomBackground.ptr) {
        g->loadMap(Unk_02047bfc::H(bottomBackground->unk_38.c_str()), 0);
    }
    raceHudHideBottom(this);
    raceHudHideTop(this);
}

void RaceHud::unload() {
    Unk_0203fb84_T<Layer> layer = data_020f35e0->func_0203dc64(0);
    if (bottomBackground.ptr) {
        layer->func_02057a10(bottomBackground);
    }
    bottomBackground = 0;
    layer->func_02057a10(topStrip);
    topStrip = 0;
    layer->func_02057a10(backingVisual);
    backingVisual = 0;
    lapCounter.func_020b1b38();
    unk_02C.func_020b1598();
    countdown.func_020cdc9c();
    splitTime.func_020ce434();
    splitDiff.func_020ce434();
    raceClock.removeSprites();
    targetPanel.func_020b2294();
    retriesPanel.func_020b80a4();
    messages.func_020b1f00();
    backing = 0;
    topTree = 0;
    bottomTree = 0;
    trackNameText = 0;
    authorText = 0;
    netIcon = 0;
}

// EVIDENCE: makes trackNameText and authorText from getTrackNameAndAuthor, cut to fit. Was func_ov002_0211bd68.
void raceHudCreateTrackName(RaceHud* p, fx32 x, fx32 y) {
    char name[30];
    char car[11];
    getTrackNameAndAuthor(name, sizeof(name), car, sizeof(car));
    Unk_020ffc08* m = data_020ffc08;
    s32 w = func_0208a960(func_020910a4(m, 1).ptr, name);
    BOOL small;
    if (w < 0x64000) {
        small = TRUE;
    } else {
        small = FALSE;
    }
    if (!small) {
        BOOL big = func_0208a960(func_020910a4(data_020ffc08, 0).ptr, name) > 0x64000;
        if (big) {
            char t[64];
            func_0208a388(t, name);
            u32 n = func_0208a390(t);
            char* e = t + n;
            while (func_0208a960(func_020910a4(data_020ffc08, 0).ptr, t) > 0x64000) {
                if (n == 1) {
                    break;
                }
                e--;
                n--;
                *e = 0;
            }
            func_0208a388(name, t);
        }
    }
    p->trackNameText = func_02090fa4(m, name, x, y, small, 1, 0, 0xfc000);
    p->bottomTree->func_0209073c(func_0208f868(p->trackNameText.ptr));
    p->trackNameText->func_0208c4d8(0);
    w = func_0208a960(func_020910a4(data_020ffc08, 0).ptr, car);
    if (w > 0x64000) {
        char t[64];
        func_0208a388(t, car);
        u32 n = func_0208a390(t);
        char* e = t + n;
        while (func_0208a960(func_020910a4(data_020ffc08, 0).ptr, t) > 0x64000) {
            if (n == 1) {
                break;
            }
            e--;
            n--;
            *e = 0;
        }
        func_0208a388(car, t);
    }
    p->authorText = func_02090fa4(m, car, x, y + FX32_CONST(15), 0, 1, 0, 0xfc000);
    p->bottomTree->func_0209073c(func_0208f868(p->authorText.ptr));
    p->authorText->func_0208c4d8(0);
}

// EVIDENCE: sets the two texts again from getTrackNameAndAuthor. Was func_ov002_0211bd20.
void raceHudUpdateTrackName(RaceHud* p) {
    if (p->trackNameText.ptr && p->authorText.ptr) {
        char name[30];
        char car[11];
        getTrackNameAndAuthor(name, sizeof(name), car, sizeof(car));
        p->trackNameText->func_0208fbfc(name);
        p->authorText->func_0208fbfc(car);
    }
}

// EVIDENCE: makes backing ("HUD/Backing", data_ov002_0212d5f8) and its visual in layer 0. Was func_ov002_0211bb78.
void raceHudCreateBacking(RaceHud* p) {
    Unk_0203fb84_T<Layer> layer = data_020f35e0->func_0203dc64(0);
    p->backing = new Unk_0209f7ec(data_ov002_0212d5f8);
    p->backing->unk_15 = p->lapsShown;
    p->backing->unk_16 = 0;
    p->backingVisual = new elVisualParticle();
    // REVISIT: both pointers read into locals first (the ROM's order of the loads).
    Unk_0209f7ec* sys = p->backing.ptr;
    elVisualParticle* e = p->backingVisual.ptr;
    e->unk_18 = sys;
    func_ov002_0210af48(p->backingVisual, NameId<GraphicsNames>(data_ov002_0212d5f8));
    VEC_Set((VecFx32*)&p->backingVisual->unk_28, FX32_ONE, FX32_ONE, FX32_ONE);
    p->backingVisual->unk_10 = 0;
    p->backingVisual->unk_08 = 255;
    p->backing->unk_17 = 0;
    layer->func_02057ba4(p->backingVisual);
}

// ---- ARM ----

#include <nitro/code32.h>

// EVIDENCE: runs every part a frame (the clock's update, the split time's countdown, the panels);
//   src/unk_01fffa74.cpp calls it last in the race's frame. Was func_ov002_0211b924.
void raceHudUpdate(RaceHud* p, int arg) {
    if (p->bottomBackground.ptr && p->bottomScrolls) {
        p->bottomScrollX += 0x800;
        p->bottomScrollY += 0x800;
        Unk_02047bfc* bg = p->bottomBackground.ptr;
        bg->unk_2C = p->bottomScrollX;
        bg->unk_30 = p->bottomScrollY;
        bg->unk_6D_1 = 1;
    }
    if (data_020f3618->unk_B7 == 0) {
        arg = 1;
    }
    if (p->topShown) {
        _ZN12Unk_020b177013func_020b1454Ev(&p->unk_02C, arg);
        _ZN12Unk_020b1de413func_020b19b8Ev(&p->lapCounter, arg);
        _ZN12Unk_020b222813func_020b1eb0Ev(&p->messages, arg);
    }
    p->raceClock.update(arg);
    if (p->targetPanelShown) {
        p->targetPanel.func_020b223c(arg);
    }
    if (p->retriesShown) {
        _ZN12Unk_020b86ec13func_020b7ff8Ev(&p->retriesPanel, arg);
    }
    if (p->countdownShown) {
        p->countdown.func_020cdbac(arg);
    }
    if (p->splitShown) {
        p->splitFrames--;
        if (p->splitFrames <= 0) {
            p->splitTime.func_020ce2fc(0);
            p->splitDiff.func_020ce2fc(0);
            p->splitShown = 0;
            p->backing->unk_16 = p->splitShown;
        }
    }
    _ZN12Unk_020b706813func_020b5fc4Ev(&p->hotSeatPanel, arg);
    _ZN12Unk_020c6ffc13func_020c63b4Ev(&p->networkPanel, arg);
    raceHudUpdateNetIcon(p);
    if (p->unk_704) {
        func_ov002_0211b748(p);
    }
    if (p->topShown || p->unk_704) {
        p->topTree->func_020901f8();
    }
    if (p->bottomShown) {
        p->bottomTree->func_020901f8();
    }
    if (p->topStripHideFrames != 0) {
        p->topStripHideFrames--;
        if (p->topStripHideFrames == 0) {
            p->topStrip->unk_10 = 0;
        }
    }
}

// EVIDENCE: resets every part (their reset functions); raceTrack's restart (src/unk_ov002_021134b8.cpp) and
//   PuzzleTestDrive's start call it. Was func_ov002_0211b8d8.
void raceHudReset(RaceHud* p) {
    p->lapCounter.func_020b1adc();
    p->unk_02C.func_020b1594();
    p->splitTime.func_020ce338();
    p->splitDiff.func_020ce338();
    p->countdown.func_020cdc98();
    p->targetPanel.func_020b2290();
    p->retriesPanel.func_020b809c();
    p->messages.func_020b1efc();
}

// EVIDENCE: sets netIcon's frame to netIconFrame plus data_020ffc5c->func_02095370() and shows it while
//   func_02095484 (connected); the pause screen calls it each frame in a network race. Was func_ov002_0211b860.
void raceHudUpdateNetIcon(RaceHud* p) {
    if (p->netIcon.ptr) {
        u8 v = p->netIconFrame + data_020ffc5c->func_02095370();
        Unk_0208b3b8* c = &p->netIcon->unk_88[0];
        c->unk_11 = v;
        c->unk_12 = v;
        c->unk_13 = v;
        Unk_02070894* sp = c->unk_0C.ptr;
        if (sp != 0) {
            sp->unk_4E_6 = 0;
            sp->unk_46 = v;
            c->unk_0C.ptr->unk_10 = data_020ffc5c->func_02095484();
        }
    }
}

// NOTE: see unk_704 (a vertical zoom of layer 0?); the meaning is not shown.
void func_ov002_0211b748(RaceHud* p) {
    if (p->unk_70C < p->unk_708) {
        p->unk_708 -= FX32_ONE;
        if (p->unk_708 < p->unk_70C) {
            p->unk_708 = p->unk_70C;
        }
    } else {
        p->unk_708 += FX32_ONE;
        if (p->unk_708 > p->unk_70C) {
            p->unk_708 = p->unk_70C;
        }
    }
    fx32 s = p->unk_708;
    fx32 h = (FX32_CONST(192) - s) / 2;
    Unk_0203fb84_T<Layer> layer = data_020f35e0->func_0203dc64(0);
    fx32 bottom = s + h - FX32_ONE;
    Layer* l = layer.ptr;
    l->viewportX1 = 0;
    l->viewportY1 = h >> 12;
    l->viewportX2 = 255;
    l->viewportY2 = bottom >> 12;
    fx32 r = 0;
    if (p->unk_708 != 0) {
        r = FX_Div(FX32_CONST(256), p->unk_708);
    }
    layer->camera->aspect = r;
}

// EVIDENCE: topShown = 1 and shows topTree, messages, countdown, laps and backing. Was func_ov002_0211b66c.
void raceHudShowTop(RaceHud* p) {
    p->topShown = 1;
    p->topTree->func_02090460(p->topShown);
    p->messages.func_020b1e8c(1);
    p->countdown.func_020cdb94(1);
    p->setLaps();
    p->unk_02C.func_020b1574(1);
    p->backingVisual->unk_10 = 1;
}

// EVIDENCE: topShown = 0 and hides the same (and the split times). Was func_ov002_0211b50c.
void raceHudHideTop(RaceHud* p) {
    p->topShown = 0;
    p->topTree->func_02090460(p->topShown);
    Unk_Ptr<Unk_0208e034> n = func_020b218c(p)->func_02090060(31337);
    if (n.ptr) {
        n->func_0208c4d8(1);
    }
    // The ROM hides the two counters twice (the first time only when they are shown).
    if (p->splitShown) {
        p->splitTime.func_020ce2fc(0);
        p->splitDiff.func_020ce2fc(0);
    }
    p->splitTime.func_020ce2fc(0);
    p->splitDiff.func_020ce2fc(0);
    p->splitShown = 0;
    p->backing->unk_16 = p->splitShown;
    p->backingVisual->unk_10 = 0;
    p->messages.func_020b1e8c(0);
    p->countdown.func_020cdb94(0);
    p->lapCounter.func_020b1aec(0);
    p->unk_02C.func_020b1574(0);
}

// EVIDENCE: bottomShown = 1 and shows bottomTree, bottomBackground, the clock or targets/retries, the track
//   name and the panels. Was func_ov002_0211b3b0.
void raceHudShowBottom(RaceHud* p) {
    raceHudLoadPalette(p);
    p->bottomShown = 1;
    p->bottomTree->func_02090460(p->bottomShown);
    if (p->bottomBackground.ptr) {
        p->bottomBackground->unk_10 = p->bottomShown;
    }
    if (p->clockShown) {
        p->raceClock.setShown(1);
    } else {
        p->raceClock.setShown(0);
    }
    if (p->targetPanelShown) {
        p->targetPanel.func_020b2258(1);
    } else {
        p->targetPanel.func_020b2258(0);
    }
    if (p->retriesShown) {
        p->retriesPanel.func_020b7fb0(1);
    } else {
        p->retriesPanel.func_020b7fb0(0);
    }
    if (p->showTrackName) {
        p->trackNameText->func_0208c4d8(1);
        p->authorText->func_0208c4d8(1);
    }
    p->hotSeatPanel.func_020b5b00();
    p->networkPanel.func_020c6260();
}

// EVIDENCE: bottomShown = 0 and hides the same. Was func_ov002_0211b320.
void raceHudHideBottom(RaceHud* p) {
    p->bottomShown = 0;
    p->bottomTree->func_02090460(p->bottomShown);
    if (p->bottomBackground.ptr) {
        p->bottomBackground->unk_10 = p->bottomShown;
    }
    p->raceClock.setShown(0);
    p->targetPanel.func_020b2258(0);
    p->retriesPanel.func_020b7fb0(0);
    if (p->showTrackName) {
        p->trackNameText->func_0208c4d8(0);
        p->authorText->func_0208c4d8(0);
    }
    p->hotSeatPanel.func_020b5a10();
    p->networkPanel.func_020c6168();
}

// EVIDENCE: GhostSelectScreen::leave passes its chosen item ("GhostAll" .. "GhostNone"); raceHudSetupTargets
//   picks the target from it. Was func_ov002_0211b318.
void raceHudSetGhostChoice(RaceHud* p, s32 v) {
    p->ghostChoice = v;
}

// EVIDENCE: sets targetPanel's best (the saved record) and target (the medal time of ghostChoice, or the next
//   one to beat) or retriesPanel's numbers, by game mode. Was func_ov002_0211ae08.
void raceHudSetupTargets(RaceHud* p) {
    SaveTables* sv = saveTables;
    RaceSetup* g = raceSetup;
    u8 track;
    u32 diff;
    s32 a, b;
    Unk_020cc8b0* rec;
    s32 mode;
    Progression* tracks;
    s32 env;
    tracks = progression;
    rec = (Unk_020cc8b0*)sv->tables[sv->profile * 3 + 2].table;
    track = g->trackNumber;
    mode = g->mode;
    env = g->environment;
    diff = g->difficulty;
    if (mode == 8) {
        p->retriesPanel.func_020b809c();
        p->retriesPanel.func_020b7f40(rec->func_020cbed0(mode, diff, track));
        s32 a, b, c;
        getPlatformMedalTargets(tracks, &a, &b, &c, mode, diff, track);
        p->retriesPanel.func_020b7f00(a);
        return;
    }
    if (mode == 7) {
        s32 t = rec->func_020cbe50(diff, track);
        hudTimerReset(&p->targetPanel.unk_60);
        p->targetPanel.unk_60.setTime(t);
        if (t == 0) {
            p->targetPanel.unk_60.setDashes(1);
        }
        s32 a, b, c;
        getPuzzleMedalTargets(tracks, &a, &b, &c, mode, diff, track);
        s32 v = a;
        if (p->ghostChoice == 2) {
            v = b;
        } else if (p->ghostChoice == 3) {
            v = c;
        }
        hudTimerReset(&p->targetPanel.unk_08);
        p->targetPanel.unk_08.setTime(v);
        return;
    }
    if (mode == 6) {
        TrackInfo* r = &raceTrack->unk_04;
        if (r->unk_01 == 0) {
            s32 t = g->unk_18;
            hudTimerReset(&p->targetPanel.unk_60);
            p->targetPanel.unk_60.setTime(t);
            if (t == 0) {
                p->targetPanel.unk_60.setDashes(1);
            }
            hudTimerReset(&p->targetPanel.unk_08);
            p->targetPanel.unk_08.setTime(t + 0x2000);
            return;
        }
        p->retriesPanel.func_020b809c();
        p->retriesPanel.func_020b7f40(r->unk_02);
        p->retriesPanel.func_020b7f00(r->unk_50);
        return;
    }
    if (mode != 1 && mode != 3) {
        return;
    }
    if (diff == 6) {
        TrackInfo r = raceTrack->unk_04;
        hudTimerReset(&p->targetPanel.unk_60);
        s32 t = r.authorTime;
        p->targetPanel.unk_60.setTime(t);
        hudTimerReset(&p->targetPanel.unk_08);
        s32 out = 0;
        if (p->ghostChoice == 4) {
            getNextTargetTime(r.bronzeTime, r.silverTime, r.goldTime, t, &out, &p->targetGhost);
            p->targetPanel.unk_08.setTime(out);
        } else if (p->ghostChoice <= 1) {
            p->targetPanel.unk_08.setTime(r.goldTime);
        } else if (p->ghostChoice == 2) {
            p->targetPanel.unk_08.setTime(r.silverTime);
        } else if (p->ghostChoice == 3) {
            p->targetPanel.unk_08.setTime(r.bronzeTime);
        }
        p->targetGhost = 3;
        return;
    }
    s32 t = rec->func_020cbf78(env, diff, track);
    hudTimerReset(&p->targetPanel.unk_60);
    p->targetPanel.unk_60.setTime(t);
    if (t == 0) {
        p->targetPanel.unk_60.setDashes(1);
    }
    s32 out = 0;
    s32 c = 0;
    getGhostFinishTimes(&a, &b, &c);
    getNextTargetTime(a, b, c, t, &out, &p->targetGhost);
    if (p->ghostChoice == 4) {
    } else if (p->ghostChoice <= 1) {
        p->targetGhost = 2;
        out = c;
    } else if (p->ghostChoice == 2) {
        p->targetGhost = 1;
        out = b;
    } else if (p->ghostChoice == 3) {
        p->targetGhost = 0;
        out = a;
    }
    p->targetPanel.unk_08.setTime(out);
}

// REVISIT: a helper for the three players' times: `i < unk_28` with a constant i keeps the ROM's unsigned compare
// (`cmp; bls`) where `unk_28 > 0` becomes `beq`.
static inline void Unk_0212e5c0_best(PlayerManager* pl, u32 i, s32* out) {
    if (i < pl->unk_28 && playerManagerGetGhost(pl, i)->unk_D4) {
        *out = playerManagerGetGhost(pl, i)->unk_D4->unk_B0;
    }
}

// EVIDENCE: the finish times (recording unk_B0) of ghosts 0, 1, 2 (bronze, silver, gold: see
//   RaceResultScreen::getRaceMedal). Was func_ov002_0211ad24.
void getGhostFinishTimes(s32* a, s32* b, s32* c) {
    PlayerManager* pl = playerManager;
    Unk_0212e5c0_best(pl, 0, a);
    Unk_0212e5c0_best(pl, 1, b);
    Unk_0212e5c0_best(pl, 2, c);
}

// EVIDENCE: given the three medal times (bronze a, silver b, gold c) and a best time v, the first one v does not
//   beat and its index (v itself once gold is beaten). Was func_ov002_0211aca8.
void getNextTargetTime(s32 a, s32 b, s32 c, s32 v, s32* out, s32* idx) {
    if (v == 0) {
        *out = a;
        *idx = 0;
        return;
    }
    if (v > a) {
        *out = a;
        *idx = 0;
        return;
    }
    if (v > b) {
        *out = b;
        *idx = 1;
        return;
    }
    if (v > c) {
        *out = c;
        *idx = 2;
        return;
    }
    *out = v;
    *idx = 2;
}

// EVIDENCE: the pause, result and ghost select screens call it on entering (1, 0, 1) and leaving (0, b, c): with
//   `a` it shows topStrip and hides the top HUD; else it hides the strip (now with b, after 2 frames without) and
//   shows the top HUD again with c. Was func_ov002_0211ab18.
void raceHudSetMenuOpen(RaceHud* p, int a, int b, int c) {
    if (p->topStrip.ptr) {
        p->topStripHideFrames = 0;
        if (a == 0) {
            if (b == 0) {
                p->topStripHideFrames = 2;
            } else {
                p->topStrip->unk_10 = 0;
            }
        } else {
            p->topStrip->unk_10 = 1;
        }
    }
    if (a) {
        raceHudHideTop(p);
    } else if (c) {
        raceHudShowTop(p);
    }
    if (a == 0) {
        if (p->countdownShown && c) {
            p->countdown.func_020cdb94(1);
        }
    } else {
        p->countdown.func_020cdb94(0);
    }
    if (a) {
        p->messages.func_020b1e8c(0);
    }
}

// REVISIT: see func_ov002_0211a91c_time; the replay's text.
extern "C" const char* func_ov002_0211a9fc_replay() {
    Unk_020ffbe0* t = data_020ffbe0;
    return func_0208a4a4(t, func_0208a4c8(t, "ReplayText"));
}

// EVIDENCE: a: the track's name (getTrackName, or the record's unk_14 for an editor track), b: the record's
//   unk_20 or "Firebrand" (the developer, so the author). Was func_ov002_0211a9fc.
void getTrackNameAndAuthor(char* a, u32 aSize, char* b, u32 bSize) {
    RaceSetup* g = raceSetup;
    if (g->mode == 6) {
        func_0208a388(a, raceTrack->unk_04.trackName);
        func_0208a388(b, raceTrack->unk_04.authorName);
        return;
    }
    if (g->difficulty != 6) {
        getTrackName(a, aSize);
        if (*(u8*)raceTrack->unk_04.authorName) {
            func_0208a388(b, raceTrack->unk_04.authorName);
        } else {
            func_0208a388(b, "Firebrand");
        }
        return;
    }
    Unk_02042720* m = data_020ffdc8;
    TrackInfo r;
    if (data_020f3618->unk_B7) {
        data_020ffdc8->func_020d0ec8(data_020f3618->unk_D8, &r);
    } else {
        m->func_020d199c(g->trackNumber, &r);
    }
    func_0208a388(a, r.trackName);
    func_0208a388(b, r.authorName);
}

// EVIDENCE: "%s%c%d" of the environment's or mode's text ("StadiumEnvironment", "PuzzleMode", ...), the
//   difficulty's letter and the track's number. Was func_ov002_0211a92c.
void getTrackName(char* buf, u32 size) {
    RaceSetup* g = raceSetup;
    const char* name;
    if (g->mode == 7) {
        name = "PuzzleMode";
    } else if (g->mode == 8) {
        name = "PlatformMode";
    } else if (g->environment == 0) {
        name = "StadiumEnvironment";
    } else if (g->environment == 1) {
        name = "DesertEnvironment";
    } else if (g->environment == 2) {
        name = "RallyEnvironment";
    }
    // REVISIT: declared in this order for the ROM's registers.
    Unk_020ffbe0* t = data_020ffbe0;
    s32 n = g->trackNumber;
    s32 track = g->difficulty;
    const char* s = func_0208a4a4(t, func_0208a4c8(t, name));
    func_0208a344(buf, size, "%s%c%d", s, (s8)track + 'A', n + 1);
}

// NOTE: sets backing's unk_14; src/unk_020c6010.cpp (the network texts) calls it with 0 and 1.
void func_ov002_0211a91c(RaceHud* p, u8 v) {
    if (p->backing.ptr) {
        p->backing->unk_14 = v;
    }
}

// REVISIT: functions nothing in the ROM calls (the link drops them); their strings are in the ROM's pool where the
// file's compile order puts them: a time as text (compiled first, as the last function of the file).
extern "C" void func_ov002_0211a91c_time(char* buf, u32 size, s32 t, BOOL none) {
    if (none) {
        func_0208a388(buf, "--:--:--");
        return;
    }
    if (t < 0) {
        t = -t;
        func_0208a344(buf, size, "-%.2d:%.2d:%.2d", t / 60000, t / 1000 % 60, t / 10 % 100);
    } else {
        func_0208a344(buf, size, "%.2d:%.2d:%.2d", t / 60000, t / 1000 % 60, t / 10 % 100);
    }
}