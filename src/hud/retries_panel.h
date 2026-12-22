// RetriesPanel (src/hud/retries_panel.cpp): the "Retries", "TargetText" and "BestTriesText" texts and their numbers,
// raceHud's retriesPanel. No instruction-mode pragmas: the including file chooses.
#ifndef UNK_020B7F00_H
#define UNK_020B7F00_H

#include <nitro/types.h>

#include "menus/ui_ptr.h"

// Only pointed to here (src/menus/ui_nodes.h): this header stays light for src/overlay2/ov002_race_hud.h.
struct TextNode;

// EVIDENCE: the "Retries" texts of the platform tracks (raceHudShowRetries shows it instead of the clock and
//   TargetPanel): "Retries" over the respawn count (raceTrack's respawnCount, which updateRace counts up on each respawn
//   and passes to setRetries), "TargetText" over the medal's retries (getPlatformMedalTargets), "BestTriesText" over
//   the profile's record (getPlatformBestRetries); raceHudUpdateBest blinks a new best. The result screens read the count
//   (getRetries). RaceHud::retriesPanel. Was Unk_020b86ec.
struct RetriesPanel {
    u8 shown;                // EVIDENCE: set by setShown. Was unk_00.
    u8 created;              // EVIDENCE: set at the end of create. Was unk_01.
    s32 retries;             // EVIDENCE: setRetries's count, shown "%d" in retriesText. Was unk_04.
    s32 target;              // EVIDENCE: setTarget's value, shown in targetText ("--" for 0xff). Was unk_08.
    s32 best;                // EVIDENCE: setBest's value, shown in bestText ("--" for 0xff). Was unk_0C.
    s32 bestBlinkFrames;     // EVIDENCE: blinkBest; update blinks bestLabel/bestText every 10 frames. Was unk_10.
    s32 retriesBlinkFrames;  // EVIDENCE: blinkRetries; update blinks retriesText. Was unk_14.
    Ptr<TextNode> retriesLabel;  // EVIDENCE: "Retries". Was unk_18.
    Ptr<TextNode> retriesText;   // EVIDENCE: the count under it. Was unk_1C.
    Ptr<TextNode> targetText;    // EVIDENCE: the number under targetLabel. Was unk_20.
    Ptr<TextNode> targetLabel;   // EVIDENCE: "TargetText". Was unk_24.
    Ptr<TextNode> bestText;      // EVIDENCE: the number under bestLabel. Was unk_28.
    Ptr<TextNode> bestLabel;     // EVIDENCE: "BestTriesText". Was unk_2C.

    RetriesPanel();
    ~RetriesPanel();
    void setTarget(s32 target_);      // EVIDENCE: sets target and its text. Was func_020b7f00.
    void blinkBest(s32 bestBlinkFrames_);      // EVIDENCE: sets bestBlinkFrames (1000 from raceHudUpdateBest). Was func_020b7f3c.
    void setBest(s32 best_);        // EVIDENCE: sets best and its text. Was func_020b7f40.
    void blinkRetries(s32 retriesBlinkFrames_);   // EVIDENCE: sets retriesBlinkFrames (1000 from raceHudOnFinish). Was func_020b7f7c.
    s32 getRetries();           // EVIDENCE: returns retries. Was func_020b7f80.
    void setRetries(s32 retries_);     // EVIDENCE: sets retries and its text; updateRace passes the respawn count. Was func_020b7f84.
    void setShown(u8 shown_);        // EVIDENCE: raceHudShowRetries / raceHudShowClock. Was func_020b7fb0.
    void update(s32 frames);    // NOTE: frames (raceHudUpdate's, r1) is not read. EVIDENCE: raceHudUpdate; the blinking. Was func_020b7ff8.
    void reset();               // EVIDENCE: raceHudReset; stops the blinking. Was func_020b809c.
    void destroy();             // EVIDENCE: RaceHud::unload; lets go of the texts. Was func_020b80a4.
    void create(int mode);      // EVIDENCE: RaceHud::load; makes the six texts. Was func_020b81cc.
};

#endif

