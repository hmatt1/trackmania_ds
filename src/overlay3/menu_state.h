// The menu state (menuState, a MenuState in DTCM) and its accessors: src/overlay3/menu_state.cpp, which has the class and
// says what each field is. C functions: the units that call them declared them so.
#ifndef MENU_STATE_H
#define MENU_STATE_H

#include <nitro/types.h>

struct MenuState;

extern "C" {
extern MenuState* menuState;

void menuStateSetMainMenuItem(MenuState* self, s32 mainMenuItem);
s32 menuStateGetMainMenuItem(MenuState* self);
void menuStateSetRaceMode(MenuState* self, s32 raceMode);
s32 menuStateGetRaceMode(MenuState* self);
void menuStateSetEnvironment(MenuState* self, s32 environment);
s32 menuStateGetEnvironment(MenuState* self);
void menuStateSetDifficulty(MenuState* self, s32 difficulty);
s32 menuStateGetDifficulty(MenuState* self);
void menuStateSetTrack(MenuState* self, s32 track);
s32 menuStateGetTrack(MenuState* self);
void menuStateSetTimeLimit(MenuState* self, s32 timeLimit);  // fx32 seconds
s32 menuStateGetTimeLimit(MenuState* self);
void menuStateSetTries(MenuState* self, s32 tries);
s32 menuStateGetTries(MenuState* self);
s32 menuStateGetTrackCount(MenuState* self);
void menuStateSetTrackCount(MenuState* self, s32 trackCount);
s32 menuStateGetListTrack(MenuState* self, int trackIndex);
void menuStateSetListTrack(MenuState* self, int trackIndex, s32 track);
void menuStateSetPlayerCount(MenuState* self, s32 playerCount);
s32 menuStateGetPlayerCount(MenuState* self);
void menuStateSetTimeOfDay(MenuState* self, s32 timeOfDay);
s32 menuStateGetTimeOfDay(MenuState* self);
}

#endif
