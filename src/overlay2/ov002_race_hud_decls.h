// The race HUD's global and C functions (raceHud*, src/overlay2/ov002_race_hud.cpp). Light: the class is only named here
// (src/overlay2/ov002_race_hud.h has RaceHud, and includes this file; the owner has its own RaceHud and includes only this).
#ifndef OV002_RACE_HUD_DECLS_H
#define OV002_RACE_HUD_DECLS_H

#include <nitro/types.h>
#include <nitro/fx/fx.h>

struct RaceHud;

extern "C" RaceHud* raceHud;

// Its C functions (src/overlay2/ov002_race_hud.cpp).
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

#endif
