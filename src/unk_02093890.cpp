// 0x02093890..0x02095320 (.text), 0x020e1490..0x020e1624 (.data), 0x020ffc58 (.bss): one translation unit, all ARM.
//
// RaceSetup (raceSetup, created by Application::start): a list of 16-byte entries built for a race, the
// tables of names its getters index (the strings name what they hold: "sta"/"stadium"/"stadiumGrass", the times
// of day, the difficulties, the medals), a shuffled order of the 90 tracks, and the reader of a track's "Track"
// table. The functions come in the reverse of their order here, then the copies of std::vector's templates.
// Names are placeholders except where the code shows what a thing is.
#include <nitro/types.h>
#include <stdio.h>
#include <string.h>

#include <vector>

#include "unk_020069b8.h"
#include "unk_02053a78.h"
#include "unk_02060598.h"
#include "unk_02060a0c.h"
#include "unk_0205d1ac.h"
#include "unk_02042600.h"
#include "unk_0203df5c.h"

#include <nitro/code32.h>

// ---- what the unit uses from elsewhere (dsd's names) ----

// The record of the current profile (SaveTables::tables[profile * 3].table); only what this file reads.
// It is Profile (src/unk_02042600.h, was Unk_020b00a4: SaveTables::tables[profile * 3]); read through a cast.
// EVIDENCE: a partial view of Profile (src/unk_02042600.h), the current profile's record. Was Unk_020942c0_Rec.
struct ProfileView {
    u8 unk_00[0xa4];
    u32 nextTimeOfDay;  // See src/unk_02042600.h (Profile). Was unk_A4.
};

extern "C" {
int isLocked(Progression* self, int mode, s32 difficulty, u8 challenge, s32 environment);
s32 profileGetCarSkin(ProfileView* self, s32 environment);
}

// ---- RaceSetup ----

// 16-byte entries: a type (0 or 1), the environment, a value, and -1 or a number.
// EVIDENCE: one player of the race: InGameMode::enter (src/unk_02091efc.cpp) walks the list and adds, by kind, a
//   local player (0), a ghost (1) or a network player (2) to the PlayerManager with the entry's car. Was
//   Unk_020ffc58_Entry.
struct RaceSetupPlayer {
    s32 kind;  // EVIDENCE: 0 local player, 1 ghost, 2 network player (InGameMode::enter's switch). Was unk_00.
    s32 environment;  // EVIDENCE: index of the car's name, raceSetupGetEnvironmentName ("stadium"..). Was unk_04.
    s32 carModel;  // EVIDENCE: the %d of "graphics/cars/%s/%d/lod1.nsbmd" (src/unk_02095904.cpp), setVehicle's 2nd arg. Was unk_08.
    s32 ghostIndex;  // EVIDENCE: given to the ghost's ghostIndex (-1: the last race's recording); 0..2 from raceSetupSetRace. Was unk_0C.
};

// EVIDENCE: what the next race is: the game mode, the environment, time of day, difficulty and track number its
//   getters turn into the file names of the track ("%s/%s/%d", "scenes/%s/%s/%d.dcsc"), and the list of its players
//   (raceSetupAddPlayer). Every race state and the race's loaders read it. Was Unk_020ffc58.
struct RaceSetup {
    u8 unk_00[4];
    std::vector<RaceSetupPlayer> players;  // EVIDENCE: see RaceSetupPlayer. Was unk_04.
    s32 mode;  // EVIDENCE: the game mode raceSetupSetRace is given (1 "%s/%s/%d" race, 7 "puz/", 8 "pla/", 6 the editor). Was unk_10.
    s32 unk_14;  // NOTE: 1 from the constructor and raceSetupReset; nothing in src/ reads it; no write in the R3 sessions; R4 did not record raceSetup's memory
    // EVIDENCE: the editor test drive's author time: TrackEditor copies TrackInfo::authorTime into it at a full run; the
    //   result screen (mode 6) keeps a better time in it and in the track's setAuthorTime; TrackEditor sets the track's
    //   authorTime from it after the drive; RaceHud's target panel shows it as the time to beat in mode 6. 0x1fe000 by
    //   default. Was unk_18.
    s32 authorTime;
    u8 unk_1C;
    u8 unk_1D;
    s32 environment;  // EVIDENCE: index into "sta"/"stadium"/"stadiumGrass"; the Lua "Environment" key. Was unk_20.
    s32 timeOfDay;  // EVIDENCE: index into "rise"/"day"/"set"; the Lua "TimeOfDay" key. Was unk_24.
    s32 difficulty;  // EVIDENCE: index into "practice".."custom" (the 2nd %s of a track's path). Was unk_28.
    s32 trackNumber;  // EVIDENCE: the %d of a track's path "%s/%s/%d". Was unk_2C.
    s32 timeLimit;  // EVIDENCE: the hot seat's time limit (menuStateGetTimeLimit, src/unk_ov003_02112aa8.cpp); HotSeatRace's timeLimit. Was unk_30.
    s32 tries;  // EVIDENCE: the hot seat's tries (menuStateGetTries); HotSeatRace's triesLimit. Was unk_34.
    s32 playerCount;  // EVIDENCE: the hot seat's players (menuStateGetPlayerCount); HotSeatRace makes a recording per player. Was unk_38.
    u8 trackOrder[90];  // EVIDENCE: 0..89 shuffled by raceSetupShuffleTracks (difficulty * 15 + environment * 5 + number), 0xff where taken. Was unk_3C.

    RaceSetup();
};

// EVIDENCE: the one RaceSetup. Was data_020ffc58.
extern "C" RaceSetup* raceSetup;
RaceSetup* raceSetup;

// REVISIT: a stand-in nothing uses (the link leaves it out): it puts the tables' strings in the string pool in the
// ROM's order, while the tables keep a definition order that gives the ROM's .data order (one of the 30 of 720 that
// the sort by size puts as 1490, 149c, 14a8, 14b4, 14c0, 14d4; found by compiling all of them).
static const char* s_strings_standin[24] = {
    "sta", "des", "ral", "stadium", "desert", "rally", "stadiumGrass", "desertSand", "rallyGrass", "rise", "day", "set",
    "practice", "easy", "medium", "hard", "extreme", "bonus", "custom", "none", "bronze", "silver", "gold", "author",
};

static const char* s_tbl_020e1490[3] = {"rise", "day", "set"};
static const char* s_tbl_020e149c[3] = {"stadiumGrass", "desertSand", "rallyGrass"};
static const char* s_tbl_020e14b4[3] = {"stadium", "desert", "rally"};
static const char* s_tbl_020e14a8[3] = {"sta", "des", "ral"};
static const char* s_tbl_020e14c0[5] = {"none", "bronze", "silver", "gold", "author"};
static const char* s_tbl_020e14d4[7] = {"practice", "easy", "medium", "hard", "extreme", "bonus", "custom"};

extern "C" {
void raceSetupShuffleTracks(RaceSetup* self);
void raceSetupReset(RaceSetup* self);
void raceSetupAddPlayer(RaceSetup* self, s32 kind, s32 environment, s32 carModel, s32 ghostIndex);
}

static inline ProfileView* rec() {
    SaveTables* saveTables_ = saveTables;
    return (ProfileView*)saveTables_->tables[saveTables_->profile * 3].table;
}

// EVIDENCE: see the class. Was Unk_020ffc58::Unk_020ffc58.
RaceSetup::RaceSetup() {
    mode = 0;
    unk_14 = 1;
    authorTime = 0x1fe000;
    unk_1C = 0;
    unk_1D = 1;
    environment = 0;
    timeOfDay = 2;
    difficulty = 0;
    trackNumber = 0;
    timeLimit = 0;
    tries = 0;
    playerCount = 0;
    players.reserve(8);
    raceSetupShuffleTracks(this);
}

// EVIDENCE: pushes a RaceSetupPlayer {kind, environment, carModel, ghostIndex} onto players. Was func_02094c78.
extern "C" void raceSetupAddPlayer(RaceSetup* self, s32 kind, s32 environment, s32 carModel, s32 ghostIndex) {
    RaceSetupPlayer player = {kind, environment, carModel, ghostIndex};
    self->players.push_back(player);
}

// EVIDENCE: sets player playerIndex's environment and carModel (src/unk_0203ff90.cpp: the network players' cars). Was
//   func_02094c5c.
extern "C" void raceSetupSetPlayerCar(RaceSetup* self, u32 playerIndex, s32 environment, s32 carModel) {
    self->players[playerIndex].environment = environment;
    self->players[playerIndex].carModel = carModel;
}

// EVIDENCE: clears players and puts timeOfDay, trackNumber, unk_14, authorTime back to their defaults. Was func_02094c14.
extern "C" void raceSetupReset(RaceSetup* self) {
    self->players.clear();
    self->unk_14 = 1;
    self->timeOfDay = 2;
    self->trackNumber = 0;
    self->authorTime = 0x1fe000;
}

// EVIDENCE: "sta"/"des"/"ral" by environment: the directory of "graphics/tracks/%s/texturebatch.nsbmd". Was func_02094c00.
extern "C" const char* raceSetupGetEnvironmentShortName(RaceSetup* self) {
    return s_tbl_020e14a8[self->environment];
}

// EVIDENCE: "stadiumGrass"/"desertSand"/"rallyGrass" by environment: the ground's "misc/%s/%s" (TrackScene). Was
//   func_02094bec.
extern "C" const char* raceSetupGetGroundName(RaceSetup* self) {
    return s_tbl_020e149c[self->environment];
}

// EVIDENCE: "stadium"/"desert"/"rally" for environment: the car's name in "graphics/cars/%s/...". Was func_02094bdc.
extern "C" const char* raceSetupGetEnvironmentName(RaceSetup* self, s32 environment) {
    return s_tbl_020e14b4[environment];
}

// EVIDENCE: "rise"/"day"/"set" by timeOfDay: "graphics/sky/%s/sky_%s.nsbmd". Was func_02094bc8.
extern "C" const char* raceSetupGetTimeOfDayName(RaceSetup* self) {
    return s_tbl_020e1490[self->timeOfDay];
}

// EVIDENCE: "practice".."custom" by difficulty: the 2nd %s of "scenes/%s/%s/%d.dcsc". Was func_02094bb4.
extern "C" const char* raceSetupGetDifficultyName(RaceSetup* self) {
    return s_tbl_020e14d4[self->difficulty];
}

// EVIDENCE: "practice".."custom" for difficulty. Was func_02094ba4.
extern "C" const char* raceSetupGetDifficultyNameOf(RaceSetup* self, s32 difficulty) {
    return s_tbl_020e14d4[difficulty];
}

// EVIDENCE: "none"/"bronze"/"silver"/"gold"/"author" for medal + 1: the ghost file "ghosts/%s/%s/%d/%s.bin". Was
//   func_02094b90.
extern "C" const char* raceSetupGetMedalName(RaceSetup* self, s32 medal) {
    // REVISIT: written as tbl[medal + 1] the compiler folds the + 1 into the table's address; the ROM adds it to medal.
    medal++;
    return s_tbl_020e14c0[medal];
}

// EVIDENCE: "sta"/"des"/"ral" for environment ("Tracks/%s/...", src/unk_020cf7e8.cpp). Was func_02094b80.
extern "C" const char* getEnvironmentShortNameOf(s32 environment) {
    return s_tbl_020e14a8[environment];
}

extern "C" void raceSetupReadTrackInfo(RaceSetup* self, const char* path, s32* env, s32* tod, s32* lap, s32* time);

// EVIDENCE: sets the race up for a mode: trackNumber, difficulty, environment, timeOfDay (3: read from
//   the track's "Track" table), then the local player and, by mode, three ghosts. Callers: the solo menus
//   (src/unk_020bdbf0.cpp modes 1/7/8), the editor test drive (mode 6). Was func_020942c0.
extern "C" void raceSetupSetRace(RaceSetup* self, s32 mode, s32 trackNumber, s32 difficulty, s32 environment, s32 timeOfDay) {
    s32 x;
    s32 n;
    s32 j;
    BOOL ok;
    u32 pick;
    s32 lap;
    s32 time;
    s32 picked[3];
    char buf[200];
    SaveTables* tables;
    ProfileView* rp;

    raceSetupReset(self);
    self->mode = mode;
    self->difficulty = difficulty;
    self->trackNumber = trackNumber;
    if (timeOfDay == 3) {
        if (difficulty != 6) {
            self->environment = environment;
            if (mode == 1) {
                snprintf(buf, 200, "%s/%s/%d", s_tbl_020e14a8[self->environment], s_tbl_020e14d4[self->difficulty], self->trackNumber);
            } else if (mode == 7) {
                snprintf(buf, 200, "puz/%s/%d", s_tbl_020e14d4[self->difficulty], self->trackNumber);
            } else if (mode == 8) {
                snprintf(buf, 200, "pla/%s/%d", s_tbl_020e14d4[self->difficulty], self->trackNumber);
            }
            timeOfDay = 1;
            time = 0;
            raceSetupReadTrackInfo(self, buf, &environment, &timeOfDay, &lap, &time);
            tables = saveTables;
            timeOfDay = ((ProfileView*)tables->tables[tables->profile * 3].table)->nextTimeOfDay;
            rp = (ProfileView*)tables->tables[tables->profile * 3].table;
            rp->nextTimeOfDay++;
            if (rp->nextTimeOfDay > 2) {
                rp->nextTimeOfDay = 0;
            }
        } else if (trackNumber != -1) {
            TrackInfo saved;
            savedTracks->getInfo(trackNumber, &saved);
            timeOfDay = saved.timeOfDay;
            environment = saved.environment;
        }
    }
    self->environment = environment;
    self->timeOfDay = timeOfDay;
    x = profileGetCarSkin(rec(), environment);
    memset(picked, 0, sizeof(picked));
    for (n = 0; n < 3; n++) {
        ok = FALSE;
        do {
            pick = (u32)application->random.next() % 13;
            if (pick != x) {
                ok = TRUE;
                for (j = 0; j < n; j++) {
                    if (pick == picked[j]) {
                        ok = FALSE;
                    }
                }
            }
        } while (!ok);
        picked[n] = pick;
    }
    raceSetupAddPlayer(self, 0, environment, x, -1);
    if (mode == 1) {
        raceSetupAddPlayer(self, 1, environment, picked[0], 0);
        raceSetupAddPlayer(self, 1, environment, picked[1], 1);
        raceSetupAddPlayer(self, 1, environment, picked[2], 2);
    } else if (mode == 4 || mode == 5) {
        raceSetupAddPlayer(self, 1, environment, picked[0], 4);
        raceSetupAddPlayer(self, 1, environment, picked[1], 4);
        raceSetupAddPlayer(self, 1, environment, picked[2], 4);
    }
    if (mode != 6 && mode != 4 && mode != 5) {
        raceSetupAddPlayer(self, 1, environment, x, -1);
    }
}

// EVIDENCE: takes the next unlocked track of trackOrder (isLocked == 0, marks it 0xff), reads its "Track" table
//   and sets the race and its players up (mode 3, src/unk_02091efc.cpp). Was func_02093d14.
extern "C" void raceSetupNextShuffledTrack(RaceSetup* self) {
    s32 diff;
    s32 env;
    u8 num;
    s32 i;
    Progression* progression_;
    s32 playerSkin;
    s32 n;
    s32 j;
    BOOL ok;
    u32 skin;
    s32 trackEnvironment;
    s32 tod;
    s32 lap;
    s32 time;
    s32 picked[3];
    char buf[200];

    progression_ = progression;
    for (i = 0; i < 90; i++) {
        u8 order = self->trackOrder[i];
        if (order != 0xff) {
            diff = order / 15;
            env = (order - diff * 15) / 5;
            num = order - (diff * 15 + env * 5);
            if (isLocked(progression_, 1, diff, num, env) == 0) {
                self->trackOrder[i] = 0xff;
                break;
            }
        }
    }
    self->difficulty = diff;
    self->environment = env;
    self->trackNumber = num;
    snprintf(buf, 200, "%s/%s/%d", s_tbl_020e14a8[self->environment], s_tbl_020e14d4[self->difficulty], self->trackNumber);
    trackEnvironment = env;
    tod = 1;
    time = 0;
    raceSetupReadTrackInfo(self, buf, &trackEnvironment, &tod, &lap, &time);
    self->timeOfDay = tod;
    playerSkin = profileGetCarSkin(rec(), env);
    memset(picked, 0, sizeof(picked));
    for (n = 0; n < 3; n++) {
        ok = FALSE;
        do {
            skin = (u32)application->random.next() % 13;
            if (skin != playerSkin) {
                ok = TRUE;
                for (j = 0; j < n; j++) {
                    if (skin == picked[j]) {
                        ok = FALSE;
                    }
                }
            }
        } while (!ok);
        picked[n] = skin;
    }
    raceSetupAddPlayer(self, 0, env, playerSkin, -1);
    raceSetupAddPlayer(self, 1, env, picked[0], 0);
    raceSetupAddPlayer(self, 1, env, picked[1], 1);
    raceSetupAddPlayer(self, 1, env, picked[2], 2);
    raceSetupAddPlayer(self, 1, env, playerSkin, -1);
}

// EVIDENCE: fills trackOrder with 0..89 in a random order. Was func_02093c44.
extern "C" void raceSetupShuffleTracks(RaceSetup* self) {
    u8 remaining[90];
    u8 i;
    u8 k;
    u8 pick;
    u8 j;
    u8 n;

    for (n = 0; n < 90; n++) {
        remaining[n] = n;
    }
    MersenneTwister rng(application->updateCount);
    for (i = 0; i < 90; i++) {
        pick = rng.nextInRange(0, 89 - i);
        j = 0;
        for (k = 0; k < 90; k++) {
            if (remaining[k] != 0xff) {
                if (j == pick) {
                    break;
                }
                j++;
            }
        }
        self->trackOrder[i] = remaining[k];
        remaining[k] = 0xff;
    }
}

// EVIDENCE: TRUE while trackOrder has a track not taken and not locked (asked by the pause screen and the result\n//   screens). Was
//   func_02093b8c.
extern "C" BOOL raceSetupHasShuffledTrackLeft(RaceSetup* self) {
    s32 i;
    Progression* progression_ = progression;
    for (i = 0; i < 90; i++) {
        u8 order = self->trackOrder[i];
        if (order != 0xff) {
            s32 diff = order / 15;
            s32 env = (order - diff * 15) / 5;
            if (isLocked(progression_, 1, diff, order - (diff * 15 + env * 5), env) == 0) {
                return TRUE;
            }
        }
    }
    return FALSE;
}

// EVIDENCE: reads a track script's "Track" table: "Environment", "TimeOfDay", "LapCount", "AuthorTime". Was
//   func_02093890.
extern "C" void raceSetupReadTrackInfo(RaceSetup* self, const char* path, s32* env, s32* tod, s32* lap, s32* time) {
    LuaScriptPtr obj = ScriptLoader::getInstance()->load(ScriptName(path));
    LuaRef table = obj.ptr->getGlobal("Track");
    for (LuaRef key = table.first(); key.type != 0; key = table.next(key)) {
        LuaRef row = table.get(key);
        const char* name = row.getString(0);
        if (strncmp(name, "TrackPiece", 10) == 0) {
        } else if (strncmp(name, "Environment", 10) == 0) {
            *env = row.getNumber(1) >> 12;
        } else if (strncmp(name, "TimeOfDay", 8) == 0) {
            *tod = row.getNumber(1) >> 12;
        } else if (strncmp(name, "LapCount", 8) == 0) {
            *lap = (u8)(row.getNumber(1) >> 12);
        } else if (strncmp(name, "AuthorTime", 8) == 0) {
            *time = row.getNumber(1);
        } else if (strncmp(name, "AuthorName", 8) == 0) {
        } else if (strncmp(name, "TrackPiece", 10) == 0) {
            return;
        }
    }
}
