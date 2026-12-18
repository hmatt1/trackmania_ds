// The race object's HUD parts (raceHud + 0x2c, 0x04, 0x3c and 0x1ac): src/unk_020b1454.cpp,
// src/unk_020b179c.cpp, src/unk_020b1e1c.cpp and src/unk_020b223c.cpp. No instruction-mode pragmas: the including
// file chooses.
#ifndef UNK_020B1454_H
#define UNK_020B1454_H

#include <nitro/types.h>

#include "application.h"
#include "menus/ui_nodes.h"
#include "visual2d_sprite.h"

struct RaceHud;

// A counter of overlay 2's (84 bytes; as in src/unk_020c6010.cpp).
struct HudTimer {
    u8 unk_00[0x54];

    HudTimer();
    ~HudTimer();
    void update(s32 frames);
    void setShown(u8 show);
    void removeSprites();
    void createSprites(const Unk_Vec2& pos, int screen, int unused, u8 dashes_, int resetTime_, u8 smallFont);
};

// The HUD parts' common methods (EVIDENCE for each class below): create(mode) is called by RaceHud::load, destroy
// by RaceHud::unload, reset by raceHudReset, update by raceHudUpdate each frame, setShown by raceHudShowTop /
// raceHudHideTop (or the Bottom pair).

// Three digit sprites (race + 0x2c).
// EVIDENCE: update shows the followed player's speed (Player::speed, VEC_Mag of the velocity) times 3.6, i.e. km/h,
//   in up to three digits ("HUD/cell/HUD_Small"), leading zeros hidden. Was Unk_020b1770.
struct Speedometer {
    typedef Visual2dSprite::H H;

    u8 shown;     // EVIDENCE: set by setShown; update draws only while set. Was unk_00.
    u8 created;   // EVIDENCE: set at the end of create; setShown/update test it. Was unk_01.
    RefPtr<Visual2dSprite> digits[3];  // EVIDENCE: hundreds, tens, units (setCell(digit)). Was unk_04.

    Speedometer();
    ~Speedometer();
    void update();              // EVIDENCE: see above. Was func_020b1454.
    void setShown(u8 show);     // Was func_020b1574.
    void reset();               // empty. Was func_020b1594.
    void destroy();             // EVIDENCE: takes the sprites out of the layer. Was func_020b1598.
    void create(int mode);      // EVIDENCE: makes the three sprites. Was func_020b1628.
};

// Five digit sprites (race + 0x04): lap (-1 for none) of lapCount.
// EVIDENCE: "lap/laps": sprites [0],[1] the current lap, [2] cell 0xe (the separator), [3],[4] the lap count;
//   RaceHud::setLaps gives it raceTrack->lapCount (setLapCount), update computes the lap as lapCount + 1 minus
//   raceTrack's state->lapsLeft, at most lapCount.
//   Was Unk_020b1de4.
//   Workbench session 20261123-000950: update ran from raceHudUpdate every race frame (3279) but redrew the lap
//   digits only at f2718 and f2821 (after raceHudReset's reset); the first finish-line pass (RaceState::onFinishLine,
//   f6010) ended the race (raceHudOnFinish), so lapsLeft went 1 -> 0 and the lap shown never changed: a one-lap race.
//   Workbench session 20261217-133725 (StadiumB1, 3 laps): update redrew the lap at each lap change (lapsLeft 3 -> 2
//   f12373, -> 1 f13591; _s32_div_f/_dflt only then, f12372..), reading lapsLeft itself; setLapCount never ran during
//   the race, only from reset (raceHudReset after the finish f14991 and the restart f15226) and setLaps (inlined in
//   raceHudShowTop / raceHudSetMenuOpen, f15152..15225).
struct LapCounter {
    typedef Visual2dSprite::H H;

    u8 shown;           // EVIDENCE: set by setShown. Was unk_00.
    u8 created;         // EVIDENCE: set at the end of create. Was unk_01.
    s32 lap;            // EVIDENCE: the lap shown (update); -1 for none (reset). Was unk_04.
    s32 lapCount;       // EVIDENCE: setLapCount's n. Was unk_08.
    fx32 separatorX;    // EVIDENCE: the x of the separator sprite; the lap's digits go left of it. Was unk_0C.
    RefPtr<Visual2dSprite> digits[5];  // EVIDENCE: see the class. Was unk_10.

    LapCounter();
    ~LapCounter();
    // EVIDENCE: RaceHud::setLaps passes raceTrack->lapCount; it stores lapCount and lays out the count's digits and
    //   the separator (redrawing the lap if one is shown). Was func_020b179c. Session 20261217-133725: only on
    //   reset/restart and the HUD's show, never per lap.
    void setLapCount(u32 lapCount_);
    void update();              // Was func_020b19b8.
    void reset();               // EVIDENCE: lap = -1, redraws. Was func_020b1adc.
    void setShown(u8 show);     // Was func_020b1aec.
    void destroy();             // Was func_020b1b38.
    void create(int mode);      // Was func_020b1bcc.
};

// Three texts (race + 0x3c); showMessage shows a text for framesLeft frames.
// EVIDENCE: showMessage(text, flag, frames) sets the first text and clears the others; update counts the frames down
//   and clears all three at 0; src/unk_0203ff90.cpp shows "NetErrorLeft" with it for 0xb4 frames. Was Unk_020b2228.
struct HudMessages {
    u8 shown;           // EVIDENCE: set by setShown. Was unk_00.
    u8 created;         // EVIDENCE: set at the end of create. Was unk_01.
    s32 framesLeft;     // EVIDENCE: showMessage's frames; update clears the texts when it reaches 0. Was unk_04.
    u8 unk_08;          // NOTE: showMessage's flag; nothing here reads it.
    Unk_Ptr<TextNode> mainText;  // EVIDENCE: the text showMessage sets. Was unk_0C.
    // NOTE: two more texts in font 3, the second 2 pixels right and down at depth 1 (a shadow?); only cleared here.
    Unk_Ptr<TextNode> unk_10;
    Unk_Ptr<TextNode> unk_14;

    HudMessages();
    ~HudMessages();
    void showMessage(const char* text, u8 flag, s32 frames);  // EVIDENCE: see the class. Was func_020b1e1c.
    void setShown(u8 show);     // Was func_020b1e8c.
    void update();              // Was func_020b1eb0.
    void reset();               // empty. Was func_020b1efc.
    void destroy();             // empty. Was func_020b1f00.
    void create(int mode);      // Was func_020b1f04.
};

// The texts "TargetText" and "BestText" and two counters (race + 0x1ac).
// EVIDENCE: "TargetText" over the target time and "BestText" over the best time; raceHudSetupTargets sets the best
//   from the profile's record and the target from the medal / ghost times, raceHudUpdateBest blinks a new best.
//   Was Unk_020b2548.
struct TargetPanel {
    u8 shown;           // EVIDENCE: set by setShown. Was unk_00.
    u8 created;         // EVIDENCE: set at the end of create. Was unk_01.
    Unk_Ptr<TextNode> targetLabel;  // EVIDENCE: "TargetText". Was unk_04.
    HudTimer targetTime;            // EVIDENCE: under targetLabel; the medal / ghost time to beat. Was unk_08.
    Unk_Ptr<TextNode> bestLabel;    // EVIDENCE: "BestText". Was unk_5C.
    HudTimer bestTime;              // EVIDENCE: under bestLabel; the saved record (getRaceBestTime ...). Was unk_60.

    TargetPanel();
    ~TargetPanel();
    void update(s32 frames);         // Was func_020b223c.
    void setShown(u8 show);     // Was func_020b2258.
    void reset();               // empty. Was func_020b2290.
    void destroy();             // Was func_020b2294.
    void create(int mode);      // Was func_020b22a8.
};

// The race object's two layers (unk_6F4, unk_6F8).
// EVIDENCE: they return RaceHud's topTree (0x6f4) and bottomTree (0x6f8); the parts' create(mode) adds their texts
//   to the bottom one for mode 1. Were func_020b218c, func_020b21ac.
extern "C" {
Unk_Ptr<Menu> raceHudGetTopTree(RaceHud* race);
Unk_Ptr<Menu> raceHudGetBottomTree(RaceHud* race);
}

#endif

