// 0x020cb8b8..0x020cc8d8 (.text), 0x020e47ac..0x020e47cc (.data): one translation unit, Thumb except vf5 and the
// copies of the byte reader and writer (src/io/save_tables.h).
//
// ProfileProgress, the third of the save tables' objects (src/io/save_tables.h; SaveTables's constructor makes three):
// counters and best values by track and mode. vf2 clears them, vf3 reads them, vf4 writes them, vf5 gives 0x84; the
// setters mark the object changed (unk_04). The functions come in the reverse of their order here, after the copies
// of the destructor the vtable needs.
// Names are placeholders except where the code shows what a thing is.
#include <nitro/types.h>

#include "save_tables.h"

struct Progression;
extern "C" BOOL isCheatOn(Progression* self, int cheat);

// The mapping of a mode to 0..4 every function taking a mode starts with.
static inline int modeIndex(int mode) {
    if (mode == 1) {
        return 0;
    } else if (mode == 3) {
        return 0;
    } else if (mode == 7) {
        return 1;
    } else if (mode == 8) {
        return 2;
    } else if (mode == 2) {
        return 4;
    } else if (mode == 9) {
        return 3;
    }
    return 0;
}

// The index into the 90-entry tables.
static inline u32 index90(int environment, int difficulty, int challenge) {
    u32 n = difficulty * 15 + environment * 5 + challenge;
    if (n >= 90) {
        n = 0;
    }
    return n;
}

ProfileProgress::ProfileProgress() {
    reset();
}

void ProfileProgress::reset() {
    coppers = 0;
    raceCoppers = 0;
    platformCoppers = 0;
    puzzleCoppers = 0;
    networkCoppers = 0;
    memset(medalCounts, 0, sizeof(medalCounts));
    for (int i = 0; i < 5; i++) {
        playTime[i] = 0;
        challengeCount[i] = 0;
    }
    for (int i = 0; i < 3; i++) {
        resetCount[i] = 0;
        finishCount[i] = 0;
    }
    memset(raceBestTimes, 0, sizeof(raceBestTimes));
    memset(platformBestRetries, 0xff, sizeof(platformBestRetries));
    memset(puzzleBestTimes, 0, sizeof(puzzleBestTimes));
    memset(raceMedals, 0, sizeof(raceMedals));
    memset(platformMedals, 0, sizeof(platformMedals));
    memset(puzzleMedals, 0, sizeof(puzzleMedals));
    memset(raceFinishes, 0, sizeof(raceFinishes));
    memset(platformFinishes, 0, sizeof(platformFinishes));
    memset(puzzleFinishes, 0, sizeof(puzzleFinishes));
    memset(unk_3A8, 0, sizeof(unk_3A8));
    trackSaved = 0;
    memset(networkModeCounts, 0, sizeof(networkModeCounts));
    racesWon = 0;
    racesLost = 0;
}

// SaveReader's and SaveWriter's n bytes, 8 bits each: ARM code between vf2, vf3 and vf4 (the object at
// 0x020d0da0 calls them too).
// REVISIT: auto_inline off only so load and save call them, as the ROM does; how the original kept them out is not known.
#include <nitro/code32.h>
#pragma auto_inline off
void SaveReader::readBytes(u32 count, void* dst) {
    u8* q = (u8*)dst;
    for (u32 i = 0; i < count; i++) {
        q[i] = readBits(8);
    }
}
#pragma auto_inline reset
#include <nitro/codereset.h>

void ProfileProgress::load(SaveReader* reader) {
    coppers = reader->readBits(20);
    raceCoppers = reader->readBits(20);
    platformCoppers = reader->readBits(20);
    puzzleCoppers = reader->readBits(20);
    networkCoppers = reader->readBits(20);
    for (int i = 0; i < 3; i++) {
        medalCounts[i][2] = reader->readBits(10);
        medalCounts[i][1] = reader->readBits(10);
        medalCounts[i][0] = reader->readBits(10);
        medalCounts[i][3] = reader->readBits(10);
    }
    trackSaved = reader->readBits(1) ? 1 : 0;
    reader->readBytes(sizeof(playTime), playTime);
    for (int i = 0; i < 5; i++) {
        challengeCount[i] = reader->readBits(10);
    }
    for (int i = 0; i < 3; i++) {
        resetCount[i] = reader->readBits(10);
        finishCount[i] = reader->readBits(10);
    }
    for (int i = 0; i < 90; i++) {
        raceBestTimes[i] = reader->readBits(32);
        raceMedals[i] = reader->readBits(4);
        raceFinishes[i] = reader->readBits(11);
        unk_3A8[i] = reader->readBits(11);
    }
    for (int i = 0; i < 15; i++) {
        platformBestRetries[i] = reader->readBits(8);
        platformMedals[i] = reader->readBits(4);
        platformFinishes[i] = reader->readBits(11);
    }
    for (int i = 0; i < 15; i++) {
        puzzleBestTimes[i] = reader->readBits(32);
        puzzleMedals[i] = reader->readBits(4);
        puzzleFinishes[i] = reader->readBits(11);
    }
    for (int i = 0; i < 3; i++) {
        networkModeCounts[i] = reader->readBits(20);
    }
    racesWon = reader->readBits(20);
    racesLost = reader->readBits(20);
}

#include <nitro/code32.h>
#pragma auto_inline off
void SaveWriter::writeBytes(const void* src, u32 count) {
    const u8* q = (const u8*)src;
    for (u32 i = 0; i < count; i++) {
        writeByteBits(q[i], 8);
    }
}
#pragma auto_inline reset
#include <nitro/codereset.h>

void ProfileProgress::save(SaveWriter* writer) {
    writer->writeBits(coppers, 20);
    writer->writeBits(raceCoppers, 20);
    writer->writeBits(platformCoppers, 20);
    writer->writeBits(puzzleCoppers, 20);
    writer->writeBits(networkCoppers, 20);
    for (int i = 0; i < 3; i++) {
        writer->writeBits(medalCounts[i][2], 10);
        writer->writeBits(medalCounts[i][1], 10);
        writer->writeBits(medalCounts[i][0], 10);
        writer->writeBits(medalCounts[i][3], 10);
    }
    writer->writeByteBits(trackSaved, 1);
    writer->writeBytes(playTime, sizeof(playTime));
    for (int i = 0; i < 5; i++) {
        writer->writeBits(challengeCount[i], 10);
    }
    for (int i = 0; i < 3; i++) {
        writer->writeBits(resetCount[i], 10);
        writer->writeBits(finishCount[i], 10);
    }
    for (int i = 0; i < 90; i++) {
        writer->writeBits(raceBestTimes[i], 32);
        writer->writeByteBits(raceMedals[i], 4);
        writer->writeBits(raceFinishes[i], 11);
        writer->writeBits(unk_3A8[i], 11);
    }
    for (int i = 0; i < 15; i++) {
        writer->writeByteBits(platformBestRetries[i], 8);
        writer->writeByteBits(platformMedals[i], 4);
        writer->writeBits(platformFinishes[i], 11);
    }
    for (int i = 0; i < 15; i++) {
        writer->writeBits(puzzleBestTimes[i], 32);
        writer->writeByteBits(puzzleMedals[i], 4);
        writer->writeBits(puzzleFinishes[i], 11);
    }
    for (int i = 0; i < 3; i++) {
        writer->writeBits(networkModeCounts[i], 20);
    }
    writer->writeBits(racesWon, 20);
    writer->writeBits(racesLost, 20);
}

// EVIDENCE: getCoppers: coppers by kind (0 race, 1 puzzle, 2 platform, 3 all, 4 network), 99999 under the "Coppers"
//   cheat; the profile screens' "[%uc]" (3), the statistics pages' "StatisticsCoppers", the shop's price check. Was
//   func_020cc2a4.
u32 ProfileProgress::getCoppers(u32 kind) {
    if (isCheatOn(progression, 4)) {
        return 99999;
    }
    switch (kind) {
    case 0:
        return raceCoppers;
    case 1:
        return puzzleCoppers;
    case 2:
        return platformCoppers;
    case 4:
        return networkCoppers;
    case 3:
        return coppers;
    }
    return coppers;
}

// EVIDENCE: addCoppers: adds a result's coppers to the total and the mode's share (RaceResultScreen, "%uc"). Was
//   func_020cc200.
u32 ProfileProgress::addCoppers(u32 amount, u32 mode) {
    coppers += amount;
    if (coppers > 0xfffff) {
        coppers = 0xfffff;
    }
    dirty = 1;
    switch (mode) {
    case 1:
    case 3:
        raceCoppers += amount;
        if (raceCoppers > 0xfffff) {
            raceCoppers = 0xfffff;
        }
        break;
    case 8:
        platformCoppers += amount;
        if (platformCoppers > 0xfffff) {
            platformCoppers = 0xfffff;
        }
        break;
    case 7:
        puzzleCoppers += amount;
        if (puzzleCoppers > 0xfffff) {
            puzzleCoppers = 0xfffff;
        }
        break;
    case 2:
        networkCoppers += amount;
        if (networkCoppers > 0xfffff) {
            networkCoppers = 0xfffff;
        }
        break;
    }
    if (isCheatOn(progression, 4)) {
        coppers = 99999;
    }
    return coppers;
}

// EVIDENCE: spendCoppers: takes a price from the total (the shop's purchase, src/overlay3/shop_purchase_confirm.cpp). Was
//   func_020cc1c0.
u32 ProfileProgress::spendCoppers(u32 amount) {
    if (!isCheatOn(progression, 4)) {
        coppers = (amount <= coppers) ? coppers - amount : 0;
    } else {
        return 99999;
    }
    dirty = 1;
    return coppers;
}

// EVIDENCE: getMedalCount: medalCounts of one medal for a mode (the three summed for modes 2, 9); the menus'
//   drawMedalCounts and the unlock conditions' requiredMedals. Was func_020cc164.
u32 ProfileProgress::getMedalCount(u32 medal, int mode) {
    int modeSlot = modeIndex(mode);
    if (modeSlot == 4 || modeSlot == 5) {
        modeSlot = 3;
    }
    if (modeSlot == 3) {
        u32 medalCount = medalCounts[0][medal];
        medalCount += medalCounts[1][medal];
        medalCount += medalCounts[2][medal];
        return medalCount;
    }
    return medalCounts[modeSlot][medal];
}

// EVIDENCE: awardMedal: counts a medal (0 gold, 1 silver, 2 bronze, 3 author) and sets its bit in the track's medals
//   (RaceResultScreen::saveMedal). Was func_020cc070.
u32 ProfileProgress::awardMedal(u32 medal, int mode, u32 environment, u32 difficulty, u8 challenge) {
    if (mode == 2) {
        return 0;
    }
    u32 modeSlot = modeIndex(mode);
    u32* medalCount = &medalCounts[modeSlot][medal];
    (*medalCount)++;
    if (*medalCount > 0x7ff) {
        *medalCount = 0x7ff;
    }
    u8 flag = 8;
    if (medal == 0) {
        flag = 2;
    } else if (medal == 1) {
        flag = 4;
    } else if (medal == 3) {
        flag = 1;
    }
    switch (modeSlot) {
    case 0:
        raceMedals[index90(environment, difficulty, challenge)] |= flag;
        break;
    case 1: {
        u32 n = challenge + difficulty * 3;
        puzzleMedals[n] |= flag;
        break;
    }
    case 2: {
        u32 n = challenge + difficulty * 3;
        platformMedals[n] |= flag;
        break;
    }
    }
    dirty = 1;
    return *medalCount;
}

// EVIDENCE: getMedals: a track's medal bits (RaceResultScreen::saveMedal, the track lists' icons). Was func_020cbfa8.
u8 ProfileProgress::getMedals(int mode, u32 environment, u32 difficulty, u8 challenge) {
    if (mode == 2) {
        return 0;
    }
    int modeSlot = modeIndex(mode);
    if (modeSlot == 5 || modeSlot == 3) {
        modeSlot = 0;
    }
    switch (modeSlot) {
    case 0:
        return raceMedals[index90(environment, difficulty, challenge)];
    case 1:
        u32 n = challenge + difficulty * 3;
        return puzzleMedals[n];
    case 2: {
        u32 n2 = challenge + difficulty * 3;
        return platformMedals[n2];
    }
    }
    return 0;
}

// EVIDENCE: getRaceBestTime: a race track's best time (0: none; the race HUD's best, the track list). Was
//   func_020cbf78.
s32 ProfileProgress::getRaceBestTime(u32 environment, u32 difficulty, u8 challenge) {
    if (difficulty != 6) {
        return raceBestTimes[index90(environment, difficulty, challenge)];
    }
    return 0;
}

// EVIDENCE: recordRaceTime: counts a finish of a race track and keeps the lower time; TRUE for a new best
//   (RaceResultScreen::saveRecord, modes 1 and 3). Was func_020cbf18.
BOOL ProfileProgress::recordRaceTime(u32 environment, u32 difficulty, u32 challenge, s32 time) {
    if (difficulty != 6) {
        u32 n = index90(environment, difficulty, challenge);
        raceFinishes[n]++;
        if (raceFinishes[n] > 0xfff) {
            raceFinishes[n] = 0xfff;
        }
        if (raceBestTimes[n] > time || raceBestTimes[n] == 0) {
            raceBestTimes[n] = time;
            dirty = 1;
            return TRUE;
        }
    }
    return FALSE;
}

// EVIDENCE: getPlatformBestRetries: a platform track's fewest retries (99 outside mode 8; a saved track's TrackInfo
//   for difficulty 6); the RetriesPanel's best. Was func_020cbed0.
u8 ProfileProgress::getPlatformBestRetries(int mode, u32 difficulty, u32 challenge) {
    if (difficulty != 6) {
        u32 n = difficulty * 3 + challenge;
        if (mode == 8) {
            return platformBestRetries[n];
        }
        return 99;
    }
    TrackInfo info;
    savedTracks->getInfo(challenge, &info);
    return info.authorRetries;
}

// EVIDENCE: recordPlatformRetries: counts a finish of a platform track and keeps the fewest retries
//   (RaceResultScreen::saveRecord, mode 8, RetriesPanel::getRetries). Was func_020cbe6c.
BOOL ProfileProgress::recordPlatformRetries(int mode, u32 difficulty, u32 challenge, u8 retries) {
    if (mode == 8 && difficulty != 6) {
        if (challenge > 2) {
            challenge = 0;
        }
        u32 n = difficulty * 3 + challenge;
        platformFinishes[n]++;
        if (platformFinishes[n] > 0xfff) {
            platformFinishes[n] = 0xfff;
        }
        if (platformBestRetries[n] > retries) {
            platformBestRetries[n] = retries;
            dirty = 1;
            return TRUE;
        }
    }
    return FALSE;
}

// EVIDENCE: getPuzzleBestTime: a puzzle track's best time. Was func_020cbe50.
s32 ProfileProgress::getPuzzleBestTime(u32 difficulty, u32 challenge) {
    if (challenge > 2) {
        challenge = 0;
    }
    return puzzleBestTimes[difficulty * 3 + challenge];
}

// EVIDENCE: recordPuzzleTime: counts a finish of a puzzle track and keeps the lower time
//   (RaceResultScreen::saveRecord, mode 7). Was func_020cbdf4.
BOOL ProfileProgress::recordPuzzleTime(u32 difficulty, u32 challenge, s32 time) {
    if (challenge > 2) {
        challenge = 0;
    }
    u32 n = difficulty * 3 + challenge;
    puzzleFinishes[n]++;
    if (puzzleFinishes[n] > 0xfff) {
        puzzleFinishes[n] = 0xfff;
    }
    if (puzzleBestTimes[n] > time || puzzleBestTimes[n] == 0) {
        puzzleBestTimes[n] = time;
        dirty = 1;
        return TRUE;
    }
    return FALSE;
}

// EVIDENCE: addPlayTime: adds a race's raceTime to the mode's playTime ("StatisticsPlayTime"). Was func_020cbd98.
void ProfileProgress::addPlayTime(int mode, s32 time) {
    int modeSlot = modeIndex(mode);
    if (modeSlot < 5) {
        if (playTime[modeSlot] < 0x0fffffff) {
            playTime[modeSlot] += time;
            dirty = 1;
        }
    }
}

// EVIDENCE: countReset: the restart key during a race (src/race/update_race.cpp); "StatisticsResetCount". Was
//   func_020cbd44.
void ProfileProgress::countReset(int mode) {
    u32 modeSlot = modeIndex(mode);
    if (modeSlot < 3) {
        if (resetCount[modeSlot] < 0x7fe) {
            resetCount[modeSlot]++;
            dirty = 1;
        }
    }
}

// EVIDENCE: countChallenge: at a race's start (src/race/race_state.cpp); "StatisticsNumChallenges". Was func_020cbcf0.
void ProfileProgress::countChallenge(int mode) {
    u32 modeSlot = modeIndex(mode);
    if (modeSlot < 5) {
        if (challengeCount[modeSlot] < 0x7fe) {
            challengeCount[modeSlot]++;
            dirty = 1;
        }
    }
}

// EVIDENCE: countFinish: RaceResultScreen::saveRecord; "StatisticsFinishCount". Was func_020cbc9c.
void ProfileProgress::countFinish(int mode) {
    u32 modeSlot = modeIndex(mode);
    if (modeSlot < 3) {
        if (finishCount[modeSlot] < 0x7fe) {
            finishCount[modeSlot]++;
            dirty = 1;
        }
    }
}

// EVIDENCE: hasRacedEveryEnvironment: TRUE when each environment's race tracks were finished at least once;
//   isPlatformModeOpen. Was func_020cbc14.
BOOL ProfileProgress::hasRacedEveryEnvironment() {
    u32 sum[3];
    sum[0] = 0;
    sum[1] = 0;
    sum[2] = 0;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 6; j++) {
            for (u8 k = 0; k < 5; k++) {
                sum[i] += raceFinishes[index90(i, j, k)];
            }
        }
    }
    if (sum[0] != 0 && sum[1] != 0 && sum[2] != 0) {
        return TRUE;
    }
    return FALSE;
}

// EVIDENCE: getFavouriteEnvironment: the environment with the most race finishes (3: none);
//   "StatisticsFavouriteEnvironment" ("TrackStadiumPrefix", ...). Was func_020cbb68.
u32 ProfileProgress::getFavouriteEnvironment() {
    u32 sum[3];
    sum[0] = 0;
    sum[1] = 0;
    sum[2] = 0;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 6; j++) {
            for (u8 k = 0; k < 5; k++) {
                sum[i] += raceFinishes[index90(i, j, k)];
            }
        }
    }
    if (sum[0] == 0 && sum[1] == 0 && sum[2] == 0) {
        return 3;
    }
    if (sum[0] >= sum[1] && sum[0] >= sum[2]) {
        return 0;
    }
    if (sum[1] >= sum[0] && sum[1] >= sum[2]) {
        return 1;
    }
    return 2;
}

// EVIDENCE: getFavouriteChallenge: the track with the most finishes of a mode index, split by splitChallengeIndex;
//   "StatisticsFavouriteChallenge". Was func_020cba44.
BOOL ProfileProgress::getFavouriteChallenge(u32 kind, u32* environment, u32* difficulty, u8* challenge) {
    u8 best = 0;
    u16 max = 0;
    switch (kind) {
    case 0:
        for (u8 i = 0; i < 90; i++) {
            if (raceFinishes[i] > max) {
                max = raceFinishes[i];
                best = i;
            }
        }
        if (max == 0) {
            return FALSE;
        }
        splitChallengeIndex(kind, best, environment, difficulty, challenge);
        return TRUE;
    case 2:
        for (u8 i = 0; i < 15; i++) {
            if (platformFinishes[i] > max) {
                max = platformFinishes[i];
                best = i;
            }
        }
        if (max == 0) {
            return FALSE;
        }
        splitChallengeIndex(kind, best, environment, difficulty, challenge);
        return TRUE;
    case 1:
        for (u8 i = 0; i < 15; i++) {
            if (puzzleFinishes[i] > max) {
                max = puzzleFinishes[i];
                best = i;
            }
        }
        if (max == 0) {
            return FALSE;
        }
        splitChallengeIndex(kind, best, environment, difficulty, challenge);
        return TRUE;
    case 4:
        for (u8 i = 0; i < 90; i++) {
            if (unk_3A8[i] > max) {
                max = unk_3A8[i];
                best = i;
            }
        }
        if (max == 0) {
            return FALSE;
        }
        splitChallengeIndex(kind, best, environment, difficulty, challenge);
        return TRUE;
    }
    return FALSE;
}

// EVIDENCE: countNetworkMode: a network race's mode, at its start (src/network/network_race.cpp). Was func_020cba28.
void ProfileProgress::countNetworkMode(u32 networkMode) {
    if (networkMode < 3) {
        networkModeCounts[networkMode]++;
        dirty = 1;
    }
}

// EVIDENCE: getFavouriteNetworkMode: the most counted network mode (0xffff: none); "StatisticsFavouriteMode"
//   ("NetRoundMode", "HotseatGameModeTimeAttack", "NetChampMode"). Was func_020cb9d4.
u32 ProfileProgress::getFavouriteNetworkMode() {
    if (networkModeCounts[0] == 0 && networkModeCounts[1] == 0 && networkModeCounts[2] == 0) {
        return 0xffff;
    }
    if (networkModeCounts[0] > networkModeCounts[1] && networkModeCounts[0] > networkModeCounts[2]) {
        return 0;
    }
    if (networkModeCounts[1] > networkModeCounts[0] && networkModeCounts[1] > networkModeCounts[2]) {
        return 1;
    }
    return 2;
}

// EVIDENCE: countRaceWon: the network result when the local player won; "StatisticsRacesWon". Was func_020cb9c0.
void ProfileProgress::countRaceWon() {
    racesWon++;
    dirty = 1;
}

// EVIDENCE: countRaceLost: the network result otherwise; "StatisticsRacesLost". Was func_020cb9ac.
void ProfileProgress::countRaceLost() {
    racesLost++;
    dirty = 1;
}

// EVIDENCE: setTrackSaved: the editor's save of a track (src/editor/track_editor.cpp) sets trackSaved, which
//   isPuzzleModeOpen returns. Was func_020cb994.
void ProfileProgress::setTrackSaved() {
    if (trackSaved == 0) {
        trackSaved = 1;
        dirty = 1;
    }
}

// EVIDENCE: splitChallengeIndex: a table index back into difficulty, environment and track number (90-entry) or
//   difficulty and number (15-entry). Was func_020cb8f0.
void ProfileProgress::splitChallengeIndex(u32 kind, u32 index, u32* environment, u32* difficulty, u8* challenge) {
    switch (kind) {
    case 0:
    case 4:
        if (index >= 90) {
            index = 0;
        }
        *difficulty = index / 15;
        index %= 15;
        *environment = index / 5;
        *challenge = index % 5;
        return;
    case 2:
        if (index >= 15) {
            index = 0;
        }
        *difficulty = index / 3;
        *challenge = index % 3;
        return;
    case 1:
        if (index >= 15) {
            index = 0;
        }
        *difficulty = index / 3;
        *challenge = index % 3;
        return;
    }
    *environment = 0;
    *difficulty = 0;
    *challenge = 0;
}

#include <nitro/code32.h>

u32 ProfileProgress::vf5() {
    return 0x84;
}

#include <nitro/codereset.h>
