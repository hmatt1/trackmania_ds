// Overlay 2, 0x0211a91c..0x0211d9b0 (.text), 0x0212d5f4..0x0212d8b4 (.data), 0x0212c4fc..0x0212c550 (.init),
// 0x0212c72c..0x0212c730 (.ctor), 0x0212e5c0..0x0212e5dc (.bss): one translation unit, Thumb code then ARM code
// (0x0211a91c..0x0211bb78, after nitro/code32.h at the end of the file, so the __sinit is ARM too).
//
// RaceHud (raceHud, 0x710 bytes, made by src/core/in_game_mode.cpp): the race's HUD. Its parts are the
// main program's (the lap and speed sprites lapCounter/speedometer, the texts messages, the counters splitTime/splitDiff, the
// "Retries" texts retriesPanel, the hot seat panel hotSeatPanel, the network texts networkPanel); load (vf0) sets them up for the game
// mode (raceSetup->mode) with the bottom screen's background, the track name texts (0x0211bd68) and the
// two text layers topTree/bottomTree; unload (vf1) takes them down. The functions come in the reverse of their order here.
// Names are placeholders except where the code shows what a thing is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "application.h"
#include "network_game.h"
#include "save_tables.h"
#include "state_machine.h"
#include "graphics_manager.h"
#include "visual2d_map.h"
#include "visual2d_sprite.h"
#include "visual_particle.h"
#include "menus/string_helpers.h"
#include "menus/ui_nodes.h"
#include "car_recording.h"
#include "hud/retries_panel.h"
#include "menus/text_table.h"
#include "race_setup.h"
#include "player_manager.h"
#include "race_state.h"

// ---- what the unit uses from elsewhere (dsd's names) ----

// A counter of overlay 2's (84 bytes; as in src/hud/network_panel.cpp).
struct HudTimer {
    u8 unk_00[0x28];
    s32 time;  // See src/overlay2/ov002_hud_timer.cpp. Was unk_28.
    u8 unk_2C[0x54 - 0x2c];

    HudTimer();
    ~HudTimer();
    void setTime(s32 seconds);
    void setDashes(int dashes_);
    void update(s32 frames);
    void setShown(u8 show);
    void removeSprites();
    void createSprites(const FxVec2& pos, int screen, int unused, u8 dashes_, int resetTime_, u8 smallFont);
};

// The HUD's parts (src/hud/hud_parts.h, with the counter above).
struct Speedometer {
    u8 shown;
    u8 created;
    RefPtr<Visual2dSprite> digits[3];

    Speedometer();
    ~Speedometer();
    void setShown(u8 show);
    void reset();
    void destroy();
    void create(int mode);
};

struct LapCounter {
    u8 shown;
    u8 created;
    s32 lap;
    s32 lapCount;
    fx32 separatorX;
    RefPtr<Visual2dSprite> digits[5];

    LapCounter();
    ~LapCounter();
    void setLapCount(u32 lapCount_);
    void reset();
    void setShown(u8 show);
    void destroy();
    void create(int mode);
};

struct HudMessages {
    u8 shown;
    u8 created;
    s32 framesLeft;
    u8 unk_08;
    Ptr<TextNode> mainText;
    Ptr<TextNode> unk_10;
    Ptr<TextNode> unk_14;

    HudMessages();
    ~HudMessages();
    void setShown(u8 show);
    void reset();
    void destroy();
    void create(int mode);
};

struct TargetPanel {
    u8 shown;
    u8 created;
    Ptr<TextNode> targetLabel;
    HudTimer targetTime;
    Ptr<TextNode> bestLabel;
    HudTimer bestTime;

    TargetPanel();
    ~TargetPanel();
    void update(s32 frames);
    void setShown(u8 show);
    void reset();
    void destroy();
    void create(int mode);
};

// src/hud/countdown_display.cpp.
struct CountdownDisplay {
    u8 visible;
    u8 created;
    u8 shown;
    RefPtr<Visual2dSprite> sprite;
    s32 step;
    s32 goFrames;

    CountdownDisplay();
    ~CountdownDisplay();
    void create(BOOL screen);
    void destroy();
    void reset();
    void update(s32 frames);
    void setShown(u8 shown_);
};

// src/hud/split_time_display.cpp.
struct SplitTimeDisplay {
    RefPtr<Visual2dSprite> sprites[9];
    RefPtr<Visual> unk_24;
    RefPtr<Layer> currentLayer;
    fx32 timeValue;
    u8 countingDown;
    s32 digitFrame;
    s32 separatorFrame;
    s32 signFrame;
    u8 shown;
    u8 unk_41;
    s32 unk_44;
    s32 unk_48;
    s32 palette;
    u8 countDownOnReset;
    s32 resetTime;

    SplitTimeDisplay();
    ~SplitTimeDisplay();
    void removeSprites();
    void reset();
    void setShown(u8 v);
    static void getSize(FxVec2* pos);
    void setAhead();
    void setBehind();
    void setTime(fx32 timeValue_);
};

// The hot seat panel (src/hud/hot_seat_panel.cpp), 0x254 bytes.
struct HotSeatPanel {
    u32 unk_000[0x254 / 4];

    HotSeatPanel();
    ~HotSeatPanel();
    void hide();
    void show();
};

// The network race's texts (src/hud/network_panel.cpp), 0x204 bytes.
struct NetworkPanel {
    u32 unk_000[0x204 / 4];

    NetworkPanel();
    ~NetworkPanel();
    void hide();
    void show();
};

// The HUD's backing quads (src/graphics/hud_backing.cpp).
struct HudBacking : ParticleSystem {
    u8 showCountdown;  // See src/graphics/hud_backing.cpp. Was unk_14.
    u8 showLaps;  // See src/graphics/hud_backing.cpp. Was unk_15.
    u8 showSplit;  // See src/graphics/hud_backing.cpp. Was unk_16.
    u8 splitTimeOnly;  // See src/graphics/hud_backing.cpp. Was unk_17.
    s32 lapsX;  // See src/graphics/hud_backing.cpp. Was unk_18.

    HudBacking(const char* name);
    virtual ~HudBacking();
    virtual void update(u32 frame);
    virtual BOOL hasCustomDraw();
    virtual BOOL setupOwnMatrix();
    virtual void draw(VecFx32* right, VecFx32* up);
    void setSingleDigitLaps(BOOL single);
};

// RaceState (src/race/race_state.h) in place of a view; RaceState was Unk_ov002_0212e598_58 (a view) here.

// Overlay 2's race object (raceTrack); only what this file uses.

struct RaceTrack {
    u32 detailRangeSq;  // See src/overlay2/ov002_track_editor.cpp. Was unk_00.
    TrackInfo trackInfo;  // See src/overlay2/ov002_track_editor.cpp. Was unk_0004.
    RaceState* state;  // See src/overlay2/ov002_track_editor.cpp. Was unk_58.
    u8 unk_5C[0x24ac - 0x5c];
    s32 lapCount;  // the laps; see src/overlay2/ov002_track_editor.cpp. Was unk_24AC.
};

// The hot seat race (src/race/hot_seat_race.cpp); only the member called here.
struct HotSeatRace {
    CarRecording* bestOtherGhost();
};

extern "C" {
extern RaceTrack* raceTrack;
extern Progression* progression;
extern UiFactory* uiFactory;

Ptr<Font> getFont(UiFactory* self, int fontIndex);
TextNode* makeText(UiFactory* self, const char* text, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);
MenuNode* makeEntryNode(UiFactory* self, u32 kind, const FxVec2& pos);
UiSpriteEntry* getSpriteEntry(UiFactory* self, u32 spriteIndex);
// NOTE: 0x0208f868 (toNodePtr): see the REVISIT at PtrFrom in src/menus/ui_nodes.h.
Ptr<MenuNode> toNodePtr(MenuNode* text);
u32 stringLength(const char* str);
void getPuzzleMedalTargets(Progression* self, s32* gold, s32* silver, s32* bronze, int mode, u32 difficulty, u32 challenge);
void getPlatformMedalTargets(Progression* self, s32* gold, s32* silver, s32* bronze, int mode, u32 difficulty, u32 challenge);
Ptr<Menu> raceHudGetTopTree(struct RaceHud* race);
FxVec2 hudTimerGetSize(int small);
void hudTimerStop(HudTimer* self);
void hudTimerStart(HudTimer* self);
void hudTimerSetCountDown(HudTimer* self);
void hudTimerSetCountUp(HudTimer* self);
void hudTimerBlink(HudTimer* self, int blinkFrames);
void hudTimerReset(HudTimer* self);
void visualParticleSetTexture(VisualParticle* self, NameId<GraphicsNames> key);

// REVISIT: these members take an argument in the ROM (the callers pass it in r1) though dsd's names (and the units
// that define them) have none: called by their symbol names with the argument.
void _ZN11Speedometer6updateEv(Speedometer* p, int a);
void _ZN10LapCounter6updateEv(LapCounter* p, int a);
void _ZN11HudMessages6updateEv(HudMessages* p, int a);
void _ZN12RetriesPanel6updateEv(RetriesPanel* p, int a);
void _ZN12HotSeatPanel6updateEv(HotSeatPanel* p, int a);
void _ZN12NetworkPanel6updateEv(NetworkPanel* p, int a);
void _ZN16SplitTimeDisplay13createSpritesERK6FxVec2iihih(SplitTimeDisplay* p, const FxVec2& pos, int a, int b, u8 c, int d,
                                                     u8 e);
}

void setMapPalette(Visual2dMap* self, const Visual2dMap::H& paletteName);

// ---- the unit ----

// EVIDENCE: the race's HUD: load creates the "HUD/Screen/..." backgrounds ("SoloHUDBottomScreen",
//   "HotSeatHUDBottomScreen", "MultiHUDBottomScreen", "BlankTextStrip"), the "HUD/Backing" quads and the HUD's
//   parts (laps, race clock, split times, "Retries" texts, hot seat and network panels); updateRace's caller
//   (src/race/update_race.cpp) runs raceHudUpdate each frame. Was Unk_0212e5c0.
struct RaceHud {
    LapCounter lapCounter;  // EVIDENCE: setLaps gives it raceTrack->lapCount (setLapCount). Was unk_004.
    u8 lapsShown;             // EVIDENCE: setLaps sets it when there is more than one lap. Was unk_028.
    Speedometer speedometer;  // EVIDENCE: the speed in km/h (src/hud/hud_parts.h). Was unk_02C.
    HudMessages messages;    // EVIDENCE: showMessage shows a text for a number of frames (src/network/network_game.cpp
                              //   passes one). Was unk_03C.
    u8 countdownShown;        // EVIDENCE: set with countdown shown (raceHudRestart). Was unk_054.
    CountdownDisplay countdown;   // EVIDENCE: its update picks frames 10..13 from the race clock
                              //   (src/hud/countdown_display.cpp), raceHudRestart shows it when counting down. Was unk_058.
    SplitTimeDisplay splitTime;   // EVIDENCE: shows the race clock at a checkpoint (raceHudShowSplitGhost). Was unk_068.
    SplitTimeDisplay splitDiff;   // EVIDENCE: shows the difference to the ghost's / hot seat time there. Was unk_0C0.
    s32 splitFrames;          // EVIDENCE: 120 frames the split times stay (raceHudUpdate). Was unk_118.
    u8 splitShown;            // EVIDENCE: set with the split times shown. Was unk_11C.
    RefPtr<HudBacking> backing;  // EVIDENCE: made with "HUD/Backing" (raceHudCreateBacking). Was unk_120.
    RefPtr<VisualParticle> backingVisual;  // EVIDENCE: draws backing (its system). Was unk_124.
    HudTimer raceClock;       // EVIDENCE: the race time (its time is read as the race clock by the race states,
                              //   the players' finish times and the result screens). Was unk_128.
    u8 clockShown;            // EVIDENCE: raceHudShowClock sets it, raceHudShowRetries clears it. Was unk_17C.
    Ptr<TextNode> trackNameText;  // EVIDENCE: getTrackNameAndAuthor's track name. Was unk_180.
    Ptr<TextNode> authorText;     // EVIDENCE: its author ("Firebrand" when none). Was unk_184.
    u8 showTrackName;         // EVIDENCE: load makes the two texts only when set. Was unk_188.
    RefPtr<Visual2dMap> topStrip;  // EVIDENCE: "HUD/Screen/BlankTextStrip" (or 2, or
                                            //   "Editor/Screen/PauseTopBG"); raceHudSetMenuOpen shows it. Was unk_18C.
    RefPtr<Visual2dMap> bottomBackground;  // EVIDENCE: "HUD/Screen/*HUDBottomScreen". Was unk_190.
    fx32 bottomScrollX;       // EVIDENCE: moved by 0x800 a frame into bottomBackground's scrollX. Was unk_194.
    fx32 bottomScrollY;       // EVIDENCE: the same into its scrollY. Was unk_198.
    u8 bottomScrolls;         // EVIDENCE: the scroll runs only when set. Was unk_19C.
    s32 topStripHideFrames;   // EVIDENCE: counts down, hides topStrip at 0 (raceHudUpdate). Was unk_1A0.
    u32 ghostChoice;  // compared unsigned (0x0211ae08). EVIDENCE: GhostSelectScreen's chosen item ("GhostAll",
                      //   "GhostGold", ...) through raceHudSetGhostChoice. Was unk_1A4.
    s32 targetGhost;          // EVIDENCE: the ghost whose time is the target (getNextTargetTime's index). Was unk_1A8.
    TargetPanel targetPanel; // EVIDENCE: the "TargetText" and "BestText" texts and counters (src/hud/hud_parts.h).
                              //   Was unk_1AC.
    u8 targetPanelShown;      // EVIDENCE: set with targetPanel shown. Was unk_260.
    RetriesPanel retriesPanel;  // EVIDENCE: the "Retries", "TargetText" and "BestTriesText" texts
                                //   (src/hud/retries_panel.h). Was unk_264.
    u8 retriesShown;          // EVIDENCE: raceHudShowRetries sets it. Was unk_294.
    HotSeatPanel hotSeatPanel;  // EVIDENCE: the hot seat panel (src/hud/hot_seat_panel.cpp). Was unk_298.
    NetworkPanel networkPanel;  // EVIDENCE: the network race's texts (src/hud/network_panel.cpp). Was unk_4EC.
    u8 topShown;              // EVIDENCE: raceHudShowTop sets it, raceHudHideTop clears it. Was unk_6F0.
    u8 bottomShown;           // EVIDENCE: raceHudShowBottom sets it (bottomBackground follows). Was unk_6F1.
    Ptr<Menu> topTree;     // EVIDENCE: the tree of layer 0, shown with topShown. Was unk_6F4.
    Ptr<Menu> bottomTree;  // EVIDENCE: the tree of layer 1, shown with bottomShown. Was unk_6F8.
    Ptr<MenuNode> netIcon;     // EVIDENCE: the network icon (kind 15 or 7) in mode 2. Was unk_6FC.
    s32 netIconFrame;         // EVIDENCE: the icon's first frame; raceHudUpdateNetIcon adds the link's. Was unk_700.
    // NOTE: letterboxOn turns on raceHudUpdateLetterbox, which moves viewHeight by 1.0 a frame towards
    //   viewHeightTarget and narrows layer 0's viewport to that many rows, centred; nothing in the ROM sets them
    //   (only the constructor's 0), so it never runs.
    u8 letterboxOn;           // EVIDENCE: update calls raceHudUpdateLetterbox while it is set. Was unk_704.
    fx32 viewHeight;          // EVIDENCE: layer 0's viewport height in rows (fx32); the camera aspect is 256 / it. Was unk_708.
    fx32 viewHeightTarget;    // EVIDENCE: what viewHeight moves towards. Was unk_70C.

    RaceHud();
    // EVIDENCE: load/unload: src/core/in_game_mode.cpp calls load when the race is set up and unload before deleting
    //   raceHud; load makes the parts, unload removes them. Were vf0, vf1.
    virtual void load();
    virtual void unload();
    virtual ~RaceHud();

    // The laps: the lap sprites when there is more than one.
    void setLaps() {
        s32 n = raceTrack->lapCount;
        if (n > 1) {
            lapsShown = 1;
            lapCounter.setLapCount(n);
            if (n > 9) {
                backing->setSingleDigitLaps(0);
            } else {
                backing->setSingleDigitLaps(1);
            }
        } else {
            lapsShown = 0;
        }
        backing->showLaps = lapsShown;
        if (lapsShown) {
            lapCounter.setShown(1);
        }
    }
};

// REVISIT: two pointers nothing uses (the compiler drops them, their strings stay in the pool): they put
// "HUD/Screen/Background" and "HUD/screen/HUD_palette" at the pool's start. The three used pointers are declared in
// the reverse of their .data order (0x0212d5fc, 0x0212d5f8, 0x0212d5f4), which alone gives the other pool order.
static const char* hudBackground = "HUD/Screen/Background";  // Was Unk_0212e5c0_background.
static const char* hudPalette = "HUD/screen/HUD_palette";  // Was Unk_0212e5c0_palette.

extern "C" {
// EVIDENCE: "HUD/cell/HUD_UI_palette": RaceHud sets it as both screens' sprite palette. Was data_ov002_0212d5fc.
const char* raceHudSpritePaletteName = "HUD/cell/HUD_UI_palette";
// EVIDENCE: "HUD/Backing": raceHudCreateBacking's HudBacking and its visual's texture. Was data_ov002_0212d5f8.
const char* raceHudBackingName = "HUD/Backing";
// EVIDENCE: "HUD/screen/HUD_palette": RaceHud's bottom background's palette. Was data_ov002_0212d5f4.
const char* raceHudBottomPaletteName = "HUD/screen/HUD_palette";
}

// EVIDENCE: where RaceHud puts the network icon (mode 2). Was data_ov002_0212e5cc.
static FxVec2 raceHudNetIconPos(0, 0);
// EVIDENCE: RaceHud::load's place of the track name in modes 1, 3, 6, 7, 8. Was data_ov002_0212e5d4.
static FxVec2 raceHudSoloTrackNamePos(FX32_CONST(128), FX32_CONST(35));
// EVIDENCE: RaceHud::load's default place of the track name (raceHudCreateTrackName). Was data_ov002_0212e5c4.
static FxVec2 raceHudTrackNamePos(FX32_CONST(60), FX32_CONST(36));

// Defined after the statics above: the order of the .bss items follows (0x0212e5c0 first).
extern "C" RaceHud* raceHud;
// EVIDENCE: the one RaceHud (src/core/in_game_mode.cpp news and deletes it with the race). Was data_ov002_0212e5c0.
RaceHud* raceHud;

extern "C" {
void raceHudShowCountdownBacking(RaceHud* self, u8 showCountdown);
void getTrackName(char* buf, u32 size);
void getTrackNameAndAuthor(char* name, u32 nameSize, char* author, u32 authorSize);
void raceHudSetMenuOpen(RaceHud* race, int open, int hideNow, int showTop);
void getNextTargetTime(s32 bronze, s32 silver, s32 gold, s32 best, s32* out, s32* idx);
void getGhostFinishTimes(s32* bronze, s32* silver, s32* gold);
void raceHudSetupTargets(RaceHud* self);
void raceHudSetGhostChoice(RaceHud* self, s32 ghostChoice);
void raceHudHideBottom(RaceHud* self);
void raceHudShowBottom(RaceHud* self);
void raceHudHideTop(RaceHud* race);
void raceHudShowTop(RaceHud* self);
void raceHudUpdateLetterbox(RaceHud* self);
void raceHudUpdateNetIcon(RaceHud* self);
void raceHudReset(RaceHud* self);
void raceHudUpdate(RaceHud* self, int frames);
void raceHudCreateBacking(RaceHud* self);
void raceHudUpdateTrackName(RaceHud* self);
void raceHudCreateTrackName(RaceHud* self, fx32 x, fx32 y);
void raceHudShowRetries(RaceHud* self);
void raceHudShowClock(RaceHud* self);
void raceHudUpdateBest(RaceHud* self);
void raceHudOnFinish(RaceHud* self);
void raceHudShowSplitHotSeat(RaceHud* self, u32 sel);
void raceHudShowSplitGhost(RaceHud* self, u32 sel);
void raceHudOnCheckpoint(RaceHud* self, u32 checkpointNumber);
void raceHudRestart(RaceHud* self, u8 withCountdown);
void raceHudLoadPalette(RaceHud* self);
}

RaceHud::RaceHud()
    : lapsShown(0), countdownShown(1), splitFrames(0), splitShown(0), clockShown(1), showTrackName(1), bottomScrollX(0), bottomScrollY(0), topStripHideFrames(0),
      ghostChoice(0), targetGhost(0), targetPanelShown(0), retriesShown(0), topShown(0), bottomShown(0), netIconFrame(0), letterboxOn(0), viewHeight(0),
      viewHeightTarget(0) {}

RaceHud::~RaceHud() {}

// EVIDENCE: loads "HUD/cell/HUD_UI_palette" (raceHudSpritePaletteName) on both screens (vf72); src/core/in_game_mode.cpp
//   calls it after RaceHud::load. Was func_ov002_0211d454.
void raceHudLoadPalette(RaceHud* self) {
    GraphicsManagerBase* graphicsManager_ = graphicsManager;
    graphicsManager_->setSpritePalette(SpriteNameId(raceHudSpritePaletteName), 1);
    graphicsManager_->setSpritePalette(SpriteNameId(raceHudSpritePaletteName), 0);
}

// EVIDENCE: resets the race clock (to 3.0 counting down with the start countdown shown when `withCountdown`, else 0),
//   the targets, the split times, then starts the clock; raceTrack's reset (raceTrackResetWithHud) calls it with
//   replayMode == 0, RaceState's countdown with countdownRunning. Was func_ov002_0211d3ac.
void raceHudRestart(RaceHud* self, u8 withCountdown) {
    hudTimerReset(&self->raceClock);
    if (withCountdown) {
        self->raceClock.setTime(0x3000);
        hudTimerSetCountDown(&self->raceClock);
        self->countdownShown = 1;
        self->countdown.setShown(1);
    } else {
        self->raceClock.setTime(0);
        hudTimerSetCountUp(&self->raceClock);
        self->countdownShown = 0;
        self->countdown.setShown(0);
    }
    raceHudSetupTargets(self);
    self->splitFrames = 0;
    self->splitShown = 0;
    self->backing->showSplit = self->splitShown;
    self->splitTime.setShown(0);
    self->splitDiff.setShown(0);
    hudTimerStart(&self->raceClock);
}

// REVISIT (both mode tests here and in 0x0211d078): `!(mode != 5 && mode != 4)` gives the ROM's two compares; `mode == 5 || mode == 4`
// gives a range test.
// EVIDENCE: raceTrackOnCheckpoint calls it with the checkpoint's number; shows the split times by game mode
//   (ghost in 1/3, hot seat in 4/5, the clock alone in 2). Was func_ov002_0211d328.
void raceHudOnCheckpoint(RaceHud* self, u32 checkpointNumber) {
    RaceSetup* raceSetup_ = raceSetup;
    if (raceSetup_->mode == 1 || raceSetup_->mode == 3) {
        raceHudShowSplitGhost(self, checkpointNumber);
    }
    if (!(raceSetup_->mode != 5 && raceSetup_->mode != 4)) {
        raceHudShowSplitHotSeat(self, checkpointNumber);
    }
    if (raceSetup_->mode == 2) {
        self->splitTime.setTime(self->raceClock.time);
        self->splitTime.setShown(1);
        self->splitDiff.setShown(0);
        self->splitFrames = 120;
        self->splitShown = 1;
        self->backing->showSplit = 1;
        self->backing->splitTimeOnly = 1;
    }
}

// EVIDENCE: the race clock against the target ghost's (targetGhost) checkpoint time (getCheckpointTime) or, for
//   255, its finish time; shown for 120 frames. Was func_ov002_0211d21c.
//   Workbench sessions 20261217-124502 / -124638 / -124749 (StadiumA1, recording R1): called from raceHudOnCheckpoint
//   (f11455, f8030, f8030/8316) and raceHudOnFinish (f8676); ahead of the bronze target it called setAhead (cyan "-"),
//   behind the gold target setBehind (red "+"): the difference is to the target ghost chosen before the race.
void raceHudShowSplitGhost(RaceHud* self, u32 sel) {
    PlayerManager* pl = playerManager;
    RaceTrack* race = raceTrack;
    u32 lap = race->lapCount - race->state->lapsLeft;
    u32 best = 0;
    if (self->targetGhost < pl->ghostCount && playerManagerGetGhost(pl, self->targetGhost)->recording) {
        if (sel == 255) {
            best = playerManagerGetGhost(pl, self->targetGhost)->recording->finishTime;
        } else {
            best = ((CarRecording*)playerManagerGetGhost(pl, self->targetGhost)->recording)->getCheckpointTime(sel, lap);
        }
    }
    s32 cur = self->raceClock.time;
    s32 diff = cur - best;
    if (diff > 0) {
        self->splitDiff.setBehind();
    } else {
        diff *= -1;
        self->splitDiff.setAhead();
    }
    self->splitTime.setTime(cur);
    self->splitDiff.setTime(diff);
    self->splitTime.setShown(1);
    if (raceSetup->difficulty != 6) {
        self->backing->splitTimeOnly = 0;
        self->splitDiff.setShown(1);
    } else {
        self->backing->splitTimeOnly = 1;
    }
    self->splitFrames = 120;
    self->splitShown = 1;
    self->backing->showSplit = self->splitShown;
}

// EVIDENCE: the same against the hot seat race's (state 0x29) recording. Was func_ov002_0211d144.
void raceHudShowSplitHotSeat(RaceHud* self, u32 sel) {
    RaceTrack* race = raceTrack;
    u32 lap = race->lapCount - race->state->lapsLeft;
    u32 best = 0;
    GameState* state = stateMachine->getState(0x29);
    if (state != 0) {
        CarRecording* gh = ((HotSeatRace*)state)->bestOtherGhost();
        if (gh != 0) {
            if (sel == 255) {
                best = gh->finishTime;
            } else {
                best = gh->getCheckpointTime(sel, lap);
            }
        }
    }
    s32 cur = self->raceClock.time;
    s32 diff = cur - best;
    if (diff > 0) {
        self->splitDiff.setBehind();
    } else {
        diff *= -1;
        self->splitDiff.setAhead();
    }
    self->splitTime.setTime(cur);
    self->splitDiff.setTime(diff);
    self->splitTime.setShown(1);
    // REVISIT: u8 constants, so the result is not truncated again (as in src/menus/ui_nodes.h's setPaletteOffset).
    self->splitDiff.setShown(best != 0 ? (u8)1 : (u8)0);
    self->splitFrames = 120;
    self->splitShown = 1;
    self->backing->showSplit = self->splitShown;
    self->backing->splitTimeOnly = best != 0 ? 0 : 1;
}

// EVIDENCE: the split times for 255 (the finish), stops the race clock (hudTimerStop), raceHudUpdateBest, and
//   blinks the clock; RaceState's onFinishLine path calls it (src/race/race_state.cpp). Was func_ov002_0211d078.
//   R2's sessions: only from RaceState::onFinishLine, once per race end: 20261217-133725 (3 laps) only on the last
//   lap (f14873, with raceHudShowSplitGhost(255): a ghost race), not on the two earlier crossings; the editor test
//   runs' finish (20261217-135014 f12152, -135433 f5184); each time hudTimerStop, raceHudUpdateBest, hudTimerBlink.
void raceHudOnFinish(RaceHud* self) {
    RaceSetup* raceSetup_ = raceSetup;
    if (raceSetup_->mode == 1 || raceSetup_->mode == 3) {
        raceHudShowSplitGhost(self, 255);
    }
    if (!(raceSetup_->mode != 5 && raceSetup_->mode != 4)) {
        raceHudShowSplitHotSeat(self, 255);
    }
    if (raceSetup_->mode == 2) {
        self->splitTime.setTime(self->raceClock.time);
        self->splitTime.setShown(1);
        self->splitDiff.setShown(0);
        self->splitFrames = 120;
        self->splitShown = 1;
        self->backing->showSplit = 1;
        self->backing->splitTimeOnly = 1;
    }
    hudTimerStop(&self->raceClock);
    raceHudUpdateBest(self);
    if (self->clockShown) {
        hudTimerBlink(&self->raceClock, 1000);
    }
    if (self->retriesShown) {
        self->retriesPanel.blinkRetries(1000);
    }
}

// EVIDENCE: puts the race clock (or the retries) into the best counter when it beats the saved record
//   (getRaceBestTime / getPuzzleBestTime / getPlatformBestRetries of the profile's record table) and blinks it.
//   Was func_ov002_0211cf38.
void raceHudUpdateBest(RaceHud* self) {
    RaceSetup* raceSetup_ = raceSetup;
    SaveTables* sv = saveTables;
    ProfileProgress* rec = (ProfileProgress*)sv->tables[sv->profile * 3 + 2].table;
    s32 mode = raceSetup_->mode;
    if (mode == 2 || mode == 4 || mode == 5) {
        return;
    }
    if (mode == 6) {
        RaceTrack* race = raceTrack;
        if (race->trackInfo.isPlatform == 0) {
            s32 time = self->raceClock.time;
            s32 lim = raceSetup_->authorTime;
            if (time < lim || lim == 0) {
                self->targetPanel.bestTime.setDashes(0);
                self->targetPanel.bestTime.setTime(time);
                hudTimerBlink(&self->targetPanel.bestTime, 1000);
            }
            return;
        }
        s32 retries = self->retriesPanel.getRetries();
        if (retries < race->trackInfo.authorRetries) {
            self->retriesPanel.setBest(retries);
            self->retriesPanel.blinkBest(1000);
        }
        return;
    }
    if (mode == 8) {
        s32 retries = self->retriesPanel.getRetries();
        if (retries < rec->getPlatformBestRetries(mode, raceSetup_->difficulty, (u8)raceSetup_->trackNumber)) {
            self->retriesPanel.setBest(retries);
            self->retriesPanel.blinkBest(1000);
        }
        return;
    }
    s32 time = self->raceClock.time;
    s32 best;
    if (mode == 3 || mode == 1) {
        best = rec->getRaceBestTime(raceSetup_->environment, raceSetup_->difficulty, (u8)raceSetup_->trackNumber);
    } else if (mode == 7) {
        best = rec->getPuzzleBestTime(raceSetup_->difficulty, (u8)raceSetup_->trackNumber);
    }
    if (time < best || best == 0) {
        self->targetPanel.bestTime.setDashes(0);
        self->targetPanel.bestTime.setTime(time);
        hudTimerBlink(&self->targetPanel.bestTime, 1000);
    }
}

// EVIDENCE: shows the race clock and targetPanel, hides retriesPanel (modes 1, 3, 6, 7). Was func_ov002_0211cef0.
void raceHudShowClock(RaceHud* self) {
    self->clockShown = 1;
    self->raceClock.setShown(1);
    self->targetPanelShown = 1;
    self->targetPanel.setShown(1);
    self->retriesShown = 0;
    self->retriesPanel.setShown(0);
}

// EVIDENCE: hides the race clock and targetPanel, shows retriesPanel ("Retries"; platform mode 8 and
//   EditorTestDrive's platform tracks). Was func_ov002_0211cea8.
void raceHudShowRetries(RaceHud* self) {
    self->clockShown = 0;
    self->raceClock.setShown(0);
    self->targetPanelShown = 0;
    self->targetPanel.setShown(0);
    self->retriesShown = 1;
    self->retriesPanel.setShown(1);
}

// The two counters' places (splitTime above splitDiff, centred). REVISIT: this and the next helper are inline
// functions for load's stack slots: their locals and temporaries come after load's own (the ROM's order).
static inline void createSplitTimes(RaceHud* self) {  // Was Unk_0212e5c0_placeTimes.
    FxVec2 size;
    SplitTimeDisplay::getSize(&size);
    fx32 x = FX32_CONST(128) - size.x / 2;
    _ZN16SplitTimeDisplay13createSpritesERK6FxVec2iihih(&self->splitTime, FxVec2(x, FX32_CONST(12)), 0, 18, 0, 0, 1);
    _ZN16SplitTimeDisplay13createSpritesERK6FxVec2iihih(&self->splitDiff, FxVec2(x, FX32_CONST(31)), 0, 18, 0, 0, 1);
    self->splitTime.setShown(0);
    self->splitDiff.setShown(0);
}

// The network icon (mode 2).
static inline void createNetIcon(RaceHud* self, UiFactory* factory) {  // Was Unk_0212e5c0_netIcon.
    NetworkLink* net = networkLink;
    if (net->isConnected()) {
        u32 kind = net->useWifi ? 15 : 7;
        self->netIcon = makeEntryNode(factory, kind, raceHudNetIconPos);
        self->bottomTree->addNode(self->netIcon);
        self->netIconFrame = getSpriteEntry(factory, kind)->selectedCell;
    }
}

void RaceHud::load() {
    UiFactory* factory;
    FxVec2 namePos;
    RefPtr<Layer> layer = application->getLayer(0);
    topTree = new Menu(layer, 0);
    bottomTree = new Menu(layer, 1);
    messages.create(0);
    countdown.create(0);
    lapCounter.create(0);
    speedometer.create(0);
    createSplitTimes(this);
    raceHudCreateBacking(this);
    setLaps();
    FxVec2 pos(FX32_CONST(142), FX32_CONST(44));
    namePos = raceHudTrackNamePos;
    s32 mode = raceSetup->mode;
    switch (mode) {
    case 1:
    case 3:
    case 6:
    case 7:
    case 8: {
        FxVec2 timerSize = hudTimerGetSize(0);
        pos = FxVec2(FX32_CONST(128) - timerSize.x / 2, FX32_CONST(95));
        namePos = raceHudSoloTrackNamePos;
        break;
    }
    case 2:
        factory = uiFactory;
        createNetIcon(this, factory);
        break;
    case 4:
    case 5:
        break;
    default:
        return;
    }
    targetPanel.create(1);
    retriesPanel.create(1);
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
        topStrip = new (mapPool) Visual2dMap(Visual2dMap::H("Editor/Screen/PauseTopBG"));
        topStrip->bgLayer = 6;
        setMapPalette(topStrip, Visual2dMap::H("Editor/Screen/Help_All"));
    } else if (mode == 6) {
        topStrip = new (mapPool) Visual2dMap(Visual2dMap::H("HUD/Screen/BlankTextStrip2"));
        topStrip->bgLayer = 2;
        setMapPalette(topStrip, Visual2dMap::H("HUD/Screen/hud_palette"));
    } else {
        topStrip = new (mapPool) Visual2dMap(Visual2dMap::H("HUD/Screen/BlankTextStrip"));
        topStrip->bgLayer = 2;
        setMapPalette(topStrip, Visual2dMap::H("HUD/Screen/hud_palette"));
    }
    topStrip->setBgPalette(0, 1);
    topStrip->visible = 0;
    layer->addVisual(topStrip);
    GraphicsManagerBase* gfx = graphicsManager;
    gfx->loadMap(Visual2dMap::H("HUD/Screen/BlankTextStrip"), 0);
    gfx->loadMap(Visual2dMap::H("HUD/Screen/BlankTextStrip2"), 0);
    gfx->loadMap(Visual2dMap::H("HUD/Screen/pausebottomscreen"), 0);
    gfx->loadSprite(SpriteNameId("fonts/cell/font48"));
    gfx->loadSprite(SpriteNameId("fonts/cell/font32"));
    gfx->loadSprite(SpriteNameId("fonts/cell/font20"));
    gfx->loadSprite(SpriteNameId("hud/cell/pausedividers"));
    gfx->loadSprite(SpriteNameId("hud/cell/timericon"));
    gfx->loadSprite(SpriteNameId("hud/cell/coppers"));
    gfx->loadSprite(SpriteNameId("hud/cell/ab"));
    gfx->loadSprite(SpriteNameId("fe/cell/arrows_cursor"));
    bottomScrolls = 0;
    switch (mode) {
    case 1:
    case 3:
    case 6:
    case 7:
    case 8:
        bottomBackground = new (mapPool) Visual2dMap(Visual2dMap::H("HUD/Screen/SoloHUDBottomScreen"));
        bottomBackground->bgLayer = 4;
        setMapPalette(bottomBackground, Visual2dMap::H(raceHudBottomPaletteName));
        bottomBackground->setBgPalette(0, 1);
        layer->addVisual(bottomBackground);
        break;
    case 4:
    case 5:
        bottomBackground = new (mapPool) Visual2dMap(Visual2dMap::H("HUD/Screen/HotSeatHUDBottomScreen"));
        bottomBackground->bgLayer = 4;
        setMapPalette(bottomBackground, Visual2dMap::H(raceHudBottomPaletteName));
        bottomBackground->setBgPalette(0, 1);
        layer->addVisual(bottomBackground);
        break;
    case 2:
        bottomBackground = new (mapPool) Visual2dMap(Visual2dMap::H("HUD/Screen/MultiHUDBottomScreen"));
        bottomBackground->bgLayer = 4;
        setMapPalette(bottomBackground, Visual2dMap::H(raceHudBottomPaletteName));
        bottomBackground->setBgPalette(0, 1);
        layer->addVisual(bottomBackground);
        gfx->loadMap(Visual2dMap::H("HUD/Screen/singlemulticardendofracebottombg"), 0);
        break;
    }
    if (bottomBackground.ptr) {
        gfx->loadMap(Visual2dMap::H(bottomBackground->screenName.c_str()), 0);
    }
    raceHudHideBottom(this);
    raceHudHideTop(this);
}

void RaceHud::unload() {
    RefPtr<Layer> layer = application->getLayer(0);
    if (bottomBackground.ptr) {
        layer->removeVisual(bottomBackground);
    }
    bottomBackground = 0;
    layer->removeVisual(topStrip);
    topStrip = 0;
    layer->removeVisual(backingVisual);
    backingVisual = 0;
    lapCounter.destroy();
    speedometer.destroy();
    countdown.destroy();
    splitTime.removeSprites();
    splitDiff.removeSprites();
    raceClock.removeSprites();
    targetPanel.destroy();
    retriesPanel.destroy();
    messages.destroy();
    backing = 0;
    topTree = 0;
    bottomTree = 0;
    trackNameText = 0;
    authorText = 0;
    netIcon = 0;
}

// EVIDENCE: makes trackNameText and authorText from getTrackNameAndAuthor, cut to fit. Was func_ov002_0211bd68.
void raceHudCreateTrackName(RaceHud* self, fx32 x, fx32 y) {
    char name[30];
    char car[11];
    getTrackNameAndAuthor(name, sizeof(name), car, sizeof(car));
    UiFactory* uiFactory_ = uiFactory;
    s32 w = getTextWidth(getFont(uiFactory_, 1).ptr, name);
    BOOL small;
    if (w < 0x64000) {
        small = TRUE;
    } else {
        small = FALSE;
    }
    if (!small) {
        BOOL big = getTextWidth(getFont(uiFactory, 0).ptr, name) > 0x64000;
        if (big) {
            char text[64];
            copyString(text, name);
            u32 n = stringLength(text);
            char* end = text + n;
            while (getTextWidth(getFont(uiFactory, 0).ptr, text) > 0x64000) {
                if (n == 1) {
                    break;
                }
                end--;
                n--;
                *end = 0;
            }
            copyString(name, text);
        }
    }
    self->trackNameText = makeText(uiFactory_, name, x, y, small, 1, 0, 0xfc000);
    self->bottomTree->addNode(toNodePtr(self->trackNameText.ptr));
    self->trackNameText->setVisible(0);
    w = getTextWidth(getFont(uiFactory, 0).ptr, car);
    if (w > 0x64000) {
        char text[64];
        copyString(text, car);
        u32 n = stringLength(text);
        char* end = text + n;
        while (getTextWidth(getFont(uiFactory, 0).ptr, text) > 0x64000) {
            if (n == 1) {
                break;
            }
            end--;
            n--;
            *end = 0;
        }
        copyString(car, text);
    }
    self->authorText = makeText(uiFactory_, car, x, y + FX32_CONST(15), 0, 1, 0, 0xfc000);
    self->bottomTree->addNode(toNodePtr(self->authorText.ptr));
    self->authorText->setVisible(0);
}

// EVIDENCE: sets the two texts again from getTrackNameAndAuthor. Was func_ov002_0211bd20.
void raceHudUpdateTrackName(RaceHud* self) {
    if (self->trackNameText.ptr && self->authorText.ptr) {
        char name[30];
        char car[11];
        getTrackNameAndAuthor(name, sizeof(name), car, sizeof(car));
        self->trackNameText->setText(name);
        self->authorText->setText(car);
    }
}

// EVIDENCE: makes backing ("HUD/Backing", raceHudBackingName) and its visual in layer 0. Was func_ov002_0211bb78.
void raceHudCreateBacking(RaceHud* self) {
    RefPtr<Layer> layer = application->getLayer(0);
    self->backing = new HudBacking(raceHudBackingName);
    self->backing->showLaps = self->lapsShown;
    self->backing->showSplit = 0;
    self->backingVisual = new VisualParticle();
    // REVISIT: both pointers read into locals first (the ROM's order of the loads).
    HudBacking* sys = self->backing.ptr;
    VisualParticle* visual = self->backingVisual.ptr;
    visual->system = sys;
    visualParticleSetTexture(self->backingVisual, NameId<GraphicsNames>(raceHudBackingName));
    VEC_Set((VecFx32*)&self->backingVisual->scaleX, FX32_ONE, FX32_ONE, FX32_ONE);
    self->backingVisual->visible = 0;
    self->backingVisual->drawOrder = 255;
    self->backing->splitTimeOnly = 0;
    layer->addVisual(self->backingVisual);
}

// ---- ARM ----

#include <nitro/code32.h>

// EVIDENCE: runs every part a frame (the clock's update, the split time's countdown, the panels);
//   src/race/update_race.cpp calls it last in the race's frame. Was func_ov002_0211b924.
void raceHudUpdate(RaceHud* self, int frames) {
    if (self->bottomBackground.ptr && self->bottomScrolls) {
        self->bottomScrollX += 0x800;
        self->bottomScrollY += 0x800;
        Visual2dMap* bg = self->bottomBackground.ptr;
        bg->scrollX = self->bottomScrollX;
        bg->scrollY = self->bottomScrollY;
        bg->fullScreen = 1;
    }
    if (networkGame->inNetworkGame == 0) {
        frames = 1;
    }
    if (self->topShown) {
        _ZN11Speedometer6updateEv(&self->speedometer, frames);
        _ZN10LapCounter6updateEv(&self->lapCounter, frames);
        _ZN11HudMessages6updateEv(&self->messages, frames);
    }
    self->raceClock.update(frames);
    if (self->targetPanelShown) {
        self->targetPanel.update(frames);
    }
    if (self->retriesShown) {
        _ZN12RetriesPanel6updateEv(&self->retriesPanel, frames);
    }
    if (self->countdownShown) {
        self->countdown.update(frames);
    }
    if (self->splitShown) {
        self->splitFrames--;
        if (self->splitFrames <= 0) {
            self->splitTime.setShown(0);
            self->splitDiff.setShown(0);
            self->splitShown = 0;
            self->backing->showSplit = self->splitShown;
        }
    }
    _ZN12HotSeatPanel6updateEv(&self->hotSeatPanel, frames);
    _ZN12NetworkPanel6updateEv(&self->networkPanel, frames);
    raceHudUpdateNetIcon(self);
    if (self->letterboxOn) {
        raceHudUpdateLetterbox(self);
    }
    if (self->topShown || self->letterboxOn) {
        self->topTree->update();
    }
    if (self->bottomShown) {
        self->bottomTree->update();
    }
    if (self->topStripHideFrames != 0) {
        self->topStripHideFrames--;
        if (self->topStripHideFrames == 0) {
            self->topStrip->visible = 0;
        }
    }
}

// EVIDENCE: resets every part (their reset functions); raceTrack's restart (src/overlay2/ov002_track_editor.cpp) and
//   EditorTestDrive's start call it. Was func_ov002_0211b8d8.
void raceHudReset(RaceHud* self) {
    self->lapCounter.reset();
    self->speedometer.reset();
    self->splitTime.reset();
    self->splitDiff.reset();
    self->countdown.reset();
    self->targetPanel.reset();
    self->retriesPanel.reset();
    self->messages.reset();
}

// EVIDENCE: sets netIcon's frame to netIconFrame plus networkLink->getLinkLevel() and shows it while
//   NetworkLink::isConnected (connected); the pause screen calls it each frame in a network race. Was func_ov002_0211b860.
void raceHudUpdateNetIcon(RaceHud* self) {
    if (self->netIcon.ptr) {
        u8 cell = self->netIconFrame + networkLink->getLinkLevel();
        NodeSprite* sprite = &self->netIcon->sprites[0];
        sprite->idleCell = cell;
        sprite->selectedCell = cell;
        sprite->pressedCell = cell;
        Visual2dSprite* sp = sprite->sprite.ptr;
        if (sp != 0) {
            sp->animated = 0;
            sp->cell = cell;
            sprite->sprite.ptr->visible = networkLink->isConnected();
        }
    }
}

// EVIDENCE: steps viewHeight 1.0 towards viewHeightTarget, sets layer 0's viewport to rows (192 - h) / 2 ..
//   (192 + h) / 2 - 1 of the full width and its camera's aspect to 256 / h: bars above and below the 3D view.
//   Was func_ov002_0211b748.
void raceHudUpdateLetterbox(RaceHud* self) {
    if (self->viewHeightTarget < self->viewHeight) {
        self->viewHeight -= FX32_ONE;
        if (self->viewHeight < self->viewHeightTarget) {
            self->viewHeight = self->viewHeightTarget;
        }
    } else {
        self->viewHeight += FX32_ONE;
        if (self->viewHeight > self->viewHeightTarget) {
            self->viewHeight = self->viewHeightTarget;
        }
    }
    fx32 viewHeight = self->viewHeight;
    fx32 barHeight = (FX32_CONST(192) - viewHeight) / 2;
    RefPtr<Layer> layer = application->getLayer(0);
    fx32 bottom = viewHeight + barHeight - FX32_ONE;
    Layer* l = layer.ptr;
    l->viewportX1 = 0;
    l->viewportY1 = barHeight >> 12;
    l->viewportX2 = 255;
    l->viewportY2 = bottom >> 12;
    fx32 aspect = 0;
    if (self->viewHeight != 0) {
        aspect = FX_Div(FX32_CONST(256), self->viewHeight);
    }
    layer->camera->aspect = aspect;
}

// EVIDENCE: topShown = 1 and shows topTree, messages, countdown, laps and backing. Was func_ov002_0211b66c.
void raceHudShowTop(RaceHud* self) {
    self->topShown = 1;
    self->topTree->setNodesVisible(self->topShown);
    self->messages.setShown(1);
    self->countdown.setShown(1);
    self->setLaps();
    self->speedometer.setShown(1);
    self->backingVisual->visible = 1;
}

// EVIDENCE: topShown = 0 and hides the same (and the split times). Was func_ov002_0211b50c.
void raceHudHideTop(RaceHud* race) {
    race->topShown = 0;
    race->topTree->setNodesVisible(race->topShown);
    Ptr<MenuNode> n = raceHudGetTopTree(race)->findNode(31337);
    if (n.ptr) {
        n->setVisible(1);
    }
    // The ROM hides the two counters twice (the first time only when they are shown).
    if (race->splitShown) {
        race->splitTime.setShown(0);
        race->splitDiff.setShown(0);
    }
    race->splitTime.setShown(0);
    race->splitDiff.setShown(0);
    race->splitShown = 0;
    race->backing->showSplit = race->splitShown;
    race->backingVisual->visible = 0;
    race->messages.setShown(0);
    race->countdown.setShown(0);
    race->lapCounter.setShown(0);
    race->speedometer.setShown(0);
}

// EVIDENCE: bottomShown = 1 and shows bottomTree, bottomBackground, the clock or targets/retries, the track
//   name and the panels. Was func_ov002_0211b3b0.
void raceHudShowBottom(RaceHud* self) {
    raceHudLoadPalette(self);
    self->bottomShown = 1;
    self->bottomTree->setNodesVisible(self->bottomShown);
    if (self->bottomBackground.ptr) {
        self->bottomBackground->visible = self->bottomShown;
    }
    if (self->clockShown) {
        self->raceClock.setShown(1);
    } else {
        self->raceClock.setShown(0);
    }
    if (self->targetPanelShown) {
        self->targetPanel.setShown(1);
    } else {
        self->targetPanel.setShown(0);
    }
    if (self->retriesShown) {
        self->retriesPanel.setShown(1);
    } else {
        self->retriesPanel.setShown(0);
    }
    if (self->showTrackName) {
        self->trackNameText->setVisible(1);
        self->authorText->setVisible(1);
    }
    self->hotSeatPanel.show();
    self->networkPanel.show();
}

// EVIDENCE: bottomShown = 0 and hides the same. Was func_ov002_0211b320.
void raceHudHideBottom(RaceHud* self) {
    self->bottomShown = 0;
    self->bottomTree->setNodesVisible(self->bottomShown);
    if (self->bottomBackground.ptr) {
        self->bottomBackground->visible = self->bottomShown;
    }
    self->raceClock.setShown(0);
    self->targetPanel.setShown(0);
    self->retriesPanel.setShown(0);
    if (self->showTrackName) {
        self->trackNameText->setVisible(0);
        self->authorText->setVisible(0);
    }
    self->hotSeatPanel.hide();
    self->networkPanel.hide();
}

// EVIDENCE: GhostSelectScreen::leave passes its chosen item ("GhostAll" .. "GhostNone"); raceHudSetupTargets
//   picks the target from it. Was func_ov002_0211b318.
void raceHudSetGhostChoice(RaceHud* self, s32 ghostChoice) {
    self->ghostChoice = ghostChoice;
}

// EVIDENCE: sets targetPanel's best (the saved record) and target (the medal time of ghostChoice, or the next
//   one to beat) or retriesPanel's numbers, by game mode. Was func_ov002_0211ae08.
void raceHudSetupTargets(RaceHud* self) {
    SaveTables* sv = saveTables;
    RaceSetup* setup = raceSetup;
    u8 track;
    u32 diff;
    s32 bronze, silver;
    ProfileProgress* rec;
    s32 mode;
    Progression* progression_;
    s32 env;
    progression_ = progression;
    rec = (ProfileProgress*)sv->tables[sv->profile * 3 + 2].table;
    track = setup->trackNumber;
    mode = setup->mode;
    env = setup->environment;
    diff = setup->difficulty;
    if (mode == 8) {
        self->retriesPanel.reset();
        self->retriesPanel.setBest(rec->getPlatformBestRetries(mode, diff, track));
        s32 gold, silver, bronze;
        getPlatformMedalTargets(progression_, &gold, &silver, &bronze, mode, diff, track);
        self->retriesPanel.setTarget(gold);
        return;
    }
    if (mode == 7) {
        s32 time = rec->getPuzzleBestTime(diff, track);
        hudTimerReset(&self->targetPanel.bestTime);
        self->targetPanel.bestTime.setTime(time);
        if (time == 0) {
            self->targetPanel.bestTime.setDashes(1);
        }
        s32 gold, silver, bronze;
        getPuzzleMedalTargets(progression_, &gold, &silver, &bronze, mode, diff, track);
        s32 target = gold;
        if (self->ghostChoice == 2) {
            target = silver;
        } else if (self->ghostChoice == 3) {
            target = bronze;
        }
        hudTimerReset(&self->targetPanel.targetTime);
        self->targetPanel.targetTime.setTime(target);
        return;
    }
    if (mode == 6) {
        TrackInfo* info = &raceTrack->trackInfo;
        if (info->isPlatform == 0) {
            s32 time = setup->authorTime;
            hudTimerReset(&self->targetPanel.bestTime);
            self->targetPanel.bestTime.setTime(time);
            if (time == 0) {
                self->targetPanel.bestTime.setDashes(1);
            }
            hudTimerReset(&self->targetPanel.targetTime);
            self->targetPanel.targetTime.setTime(time + 0x2000);
            return;
        }
        self->retriesPanel.reset();
        self->retriesPanel.setBest(info->authorRetries);
        self->retriesPanel.setTarget(info->goldRetries);
        return;
    }
    if (mode != 1 && mode != 3) {
        return;
    }
    if (diff == 6) {
        TrackInfo info = raceTrack->trackInfo;
        hudTimerReset(&self->targetPanel.bestTime);
        s32 time = info.authorTime;
        self->targetPanel.bestTime.setTime(time);
        hudTimerReset(&self->targetPanel.targetTime);
        s32 out = 0;
        if (self->ghostChoice == 4) {
            getNextTargetTime(info.bronzeTime, info.silverTime, info.goldTime, time, &out, &self->targetGhost);
            self->targetPanel.targetTime.setTime(out);
        } else if (self->ghostChoice <= 1) {
            self->targetPanel.targetTime.setTime(info.goldTime);
        } else if (self->ghostChoice == 2) {
            self->targetPanel.targetTime.setTime(info.silverTime);
        } else if (self->ghostChoice == 3) {
            self->targetPanel.targetTime.setTime(info.bronzeTime);
        }
        self->targetGhost = 3;
        return;
    }
    s32 time = rec->getRaceBestTime(env, diff, track);
    hudTimerReset(&self->targetPanel.bestTime);
    self->targetPanel.bestTime.setTime(time);
    if (time == 0) {
        self->targetPanel.bestTime.setDashes(1);
    }
    s32 out = 0;
    s32 gold = 0;
    getGhostFinishTimes(&bronze, &silver, &gold);
    getNextTargetTime(bronze, silver, gold, time, &out, &self->targetGhost);
    if (self->ghostChoice == 4) {
    } else if (self->ghostChoice <= 1) {
        self->targetGhost = 2;
        out = gold;
    } else if (self->ghostChoice == 2) {
        self->targetGhost = 1;
        out = silver;
    } else if (self->ghostChoice == 3) {
        self->targetGhost = 0;
        out = bronze;
    }
    self->targetPanel.targetTime.setTime(out);
}

// REVISIT: a helper for the three players' times: `ghostIndex < unk_28` with a constant ghostIndex keeps the ROM's unsigned compare
// (`cmp; bls`) where `unk_28 > 0` becomes `beq`.
static inline void ghostFinishTime(PlayerManager* pl, u32 ghostIndex, s32* out) {  // Was Unk_0212e5c0_best.
    if (ghostIndex < pl->ghostCount && playerManagerGetGhost(pl, ghostIndex)->recording) {
        *out = playerManagerGetGhost(pl, ghostIndex)->recording->finishTime;
    }
}

// EVIDENCE: the finish times (recording unk_B0) of ghosts 0, 1, 2 (bronze, silver, gold: see
//   RaceResultScreen::getRaceMedal). Was func_ov002_0211ad24.
void getGhostFinishTimes(s32* bronze, s32* silver, s32* gold) {
    PlayerManager* pl = playerManager;
    ghostFinishTime(pl, 0, bronze);
    ghostFinishTime(pl, 1, silver);
    ghostFinishTime(pl, 2, gold);
}

// EVIDENCE: given the three medal times (bronze, silver, gold) and a best time, the first one best does not
//   beat and its index (best itself once gold is beaten). Was func_ov002_0211aca8.
void getNextTargetTime(s32 bronze, s32 silver, s32 gold, s32 best, s32* out, s32* idx) {
    if (best == 0) {
        *out = bronze;
        *idx = 0;
        return;
    }
    if (best > bronze) {
        *out = bronze;
        *idx = 0;
        return;
    }
    if (best > silver) {
        *out = silver;
        *idx = 1;
        return;
    }
    if (best > gold) {
        *out = gold;
        *idx = 2;
        return;
    }
    *out = best;
    *idx = 2;
}

// EVIDENCE: the pause, result and ghost select screens call it on entering (1, 0, 1) and leaving (0, hideNow,
//   showTop): with `open` it shows topStrip and hides the top HUD; else it hides the strip (now with hideNow, after 2
//   frames without) and shows the top HUD again with showTop. Was func_ov002_0211ab18.
void raceHudSetMenuOpen(RaceHud* race, int open, int hideNow, int showTop) {
    if (race->topStrip.ptr) {
        race->topStripHideFrames = 0;
        if (open == 0) {
            if (hideNow == 0) {
                race->topStripHideFrames = 2;
            } else {
                race->topStrip->visible = 0;
            }
        } else {
            race->topStrip->visible = 1;
        }
    }
    if (open) {
        raceHudHideTop(race);
    } else if (showTop) {
        raceHudShowTop(race);
    }
    if (open == 0) {
        if (race->countdownShown && showTop) {
            race->countdown.setShown(1);
        }
    } else {
        race->countdown.setShown(0);
    }
    if (open) {
        race->messages.setShown(0);
    }
}

// REVISIT: see func_ov002_0211a91c_time; the replay's text.
extern "C" const char* func_ov002_0211a9fc_replay() {
    TextTable* textTable_ = textTable;
    return textTableGetText(textTable_, textTableFindId(textTable_, "ReplayText"));
}

// EVIDENCE: name: the track's name (getTrackName, or the saved track's TrackInfo trackName for an editor track),
//   author: the track's authorName, or "Firebrand" (the developer, so the author) when a built-in track has none.
//   Was func_ov002_0211a9fc.
void getTrackNameAndAuthor(char* name, u32 nameSize, char* author, u32 authorSize) {
    RaceSetup* raceSetup_ = raceSetup;
    if (raceSetup_->mode == 6) {
        copyString(name, raceTrack->trackInfo.trackName);
        copyString(author, raceTrack->trackInfo.authorName);
        return;
    }
    if (raceSetup_->difficulty != 6) {
        getTrackName(name, nameSize);
        if (*(u8*)raceTrack->trackInfo.authorName) {
            copyString(author, raceTrack->trackInfo.authorName);
        } else {
            copyString(author, "Firebrand");
        }
        return;
    }
    SavedTracks* savedTracks_ = savedTracks;
    TrackInfo info;
    if (networkGame->inNetworkGame) {
        savedTracks->parseInfo(networkGame->trackData, &info);
    } else {
        savedTracks_->getInfo(raceSetup_->trackNumber, &info);
    }
    copyString(name, info.trackName);
    copyString(author, info.authorName);
}

// EVIDENCE: "%s%c%d" of the environment's or mode's text ("StadiumEnvironment", "PuzzleMode", ...), the
//   difficulty's letter and the track's number. Was func_ov002_0211a92c.
void getTrackName(char* buf, u32 size) {
    RaceSetup* raceSetup_ = raceSetup;
    const char* name;
    if (raceSetup_->mode == 7) {
        name = "PuzzleMode";
    } else if (raceSetup_->mode == 8) {
        name = "PlatformMode";
    } else if (raceSetup_->environment == 0) {
        name = "StadiumEnvironment";
    } else if (raceSetup_->environment == 1) {
        name = "DesertEnvironment";
    } else if (raceSetup_->environment == 2) {
        name = "RallyEnvironment";
    }
    // REVISIT: declared in this order for the ROM's registers.
    TextTable* textTable_ = textTable;
    s32 trackNumber = raceSetup_->trackNumber;
    s32 difficulty = raceSetup_->difficulty;
    const char* text = textTableGetText(textTable_, textTableFindId(textTable_, name));
    formatString(buf, size, "%s%c%d", text, (s8)difficulty + 'A', trackNumber + 1);
}

// EVIDENCE: sets backing's showCountdown; NetworkPanel (src/hud/network_panel.cpp) calls it with 1 when it shows its
//   countdown digits and 0 when it hides them. Was func_ov002_0211a91c.
void raceHudShowCountdownBacking(RaceHud* self, u8 showCountdown) {
    if (self->backing.ptr) {
        self->backing->showCountdown = showCountdown;
    }
}

// REVISIT: functions nothing in the ROM calls (the link drops them); their strings are in the ROM's pool where the
// file's compile order puts them: a time as text (compiled first, as the last function of the file).
extern "C" void func_ov002_0211a91c_time(char* buf, u32 size, s32 time, BOOL none) {
    if (none) {
        copyString(buf, "--:--:--");
        return;
    }
    if (time < 0) {
        time = -time;
        formatString(buf, size, "-%.2d:%.2d:%.2d", time / 60000, time / 1000 % 60, time / 10 % 100);
    } else {
        formatString(buf, size, "%.2d:%.2d:%.2d", time / 60000, time / 1000 % 60, time / 10 % 100);
    }
}
