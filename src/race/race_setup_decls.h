// The race setup's global and C functions (raceSetup*, src/race/race_setup.cpp). Light: the class is only named here
// (src/race/race_setup.h has RaceSetup, and includes this file; some units have their own partial RaceSetup).
#ifndef RACE_SETUP_DECLS_H
#define RACE_SETUP_DECLS_H

#include <nitro/types.h>
#include <nitro/fx/fx.h>

struct RaceSetup;

// EVIDENCE: the one RaceSetup (src/race/race_setup.cpp). Was data_020ffc58.
extern "C" RaceSetup* raceSetup;

// Its C functions (src/race/race_setup.cpp).
extern "C" {
void raceSetupAddPlayer(RaceSetup* self, s32 kind, s32 environment, s32 carModel, s32 ghostIndex);
void raceSetupSetPlayerCar(RaceSetup* self, u32 playerIndex, s32 environment, s32 carModel);
void raceSetupReset(RaceSetup* self);
const char* raceSetupGetEnvironmentShortName(RaceSetup* self);
const char* raceSetupGetGroundName(RaceSetup* self);
const char* raceSetupGetEnvironmentName(RaceSetup* self, s32 environment);
const char* raceSetupGetTimeOfDayName(RaceSetup* self);
const char* raceSetupGetDifficultyName(RaceSetup* self);
const char* raceSetupGetDifficultyNameOf(RaceSetup* self, s32 difficulty);
const char* raceSetupGetMedalName(RaceSetup* self, s32 medal);
const char* getEnvironmentShortNameOf(s32 environment);
void raceSetupReadTrackInfo(RaceSetup* self, const char* path, s32* env, s32* tod, s32* lap, s32* time);
void raceSetupSetRace(RaceSetup* self, s32 mode, s32 trackNumber, s32 difficulty, s32 environment, s32 timeOfDay);
void raceSetupNextShuffledTrack(RaceSetup* self);
void raceSetupShuffleTracks(RaceSetup* self);
BOOL raceSetupHasShuffledTrackLeft(RaceSetup* self);
}

#endif
