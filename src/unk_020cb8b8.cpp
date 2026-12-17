// 0x020cb8b8..0x020cc8d8 (.text), 0x020e47ac..0x020e47cc (.data): one translation unit, Thumb except vf5 and the
// copies of the byte reader and writer (src/unk_02042600.h).
//
// ProfileProgress, the third of the save tables' objects (src/unk_02042600.h; SaveTables's constructor makes three):
// counters and best values by track and mode. vf2 clears them, vf3 reads them, vf4 writes them, vf5 gives 0x84; the
// setters mark the object changed (unk_04). The functions come in the reverse of their order here, after the copies
// of the destructor the vtable needs.
// Names are placeholders except where the code shows what a thing is.
#include <nitro/types.h>

#include "unk_02042600.h"

struct Progression;
extern "C" BOOL isCheatOn(Progression* self, int n);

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
static inline u32 index90(int a, int b, int c) {
    u32 n = b * 15 + a * 5 + c;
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
// REVISIT: auto_inline off only so vf3 and vf4 call them, as the ROM does; how the original kept them out is not known.
#include <nitro/code32.h>
#pragma auto_inline off
void SaveReader::readBytes(u32 count, void* p) {
    u8* q = (u8*)p;
    for (u32 i = 0; i < count; i++) {
        q[i] = readBits(8);
    }
}
#pragma auto_inline reset
#include <nitro/codereset.h>

void ProfileProgress::load(SaveReader* r) {
    coppers = r->readBits(20);
    raceCoppers = r->readBits(20);
    platformCoppers = r->readBits(20);
    puzzleCoppers = r->readBits(20);
    networkCoppers = r->readBits(20);
    for (int i = 0; i < 3; i++) {
        medalCounts[i][2] = r->readBits(10);
        medalCounts[i][1] = r->readBits(10);
        medalCounts[i][0] = r->readBits(10);
        medalCounts[i][3] = r->readBits(10);
    }
    trackSaved = r->readBits(1) ? 1 : 0;
    r->readBytes(sizeof(playTime), playTime);
    for (int i = 0; i < 5; i++) {
        challengeCount[i] = r->readBits(10);
    }
    for (int i = 0; i < 3; i++) {
        resetCount[i] = r->readBits(10);
        finishCount[i] = r->readBits(10);
    }
    for (int i = 0; i < 90; i++) {
        raceBestTimes[i] = r->readBits(32);
        raceMedals[i] = r->readBits(4);
        raceFinishes[i] = r->readBits(11);
        unk_3A8[i] = r->readBits(11);
    }
    for (int i = 0; i < 15; i++) {
        platformBestRetries[i] = r->readBits(8);
        platformMedals[i] = r->readBits(4);
        platformFinishes[i] = r->readBits(11);
    }
    for (int i = 0; i < 15; i++) {
        puzzleBestTimes[i] = r->readBits(32);
        puzzleMedals[i] = r->readBits(4);
        puzzleFinishes[i] = r->readBits(11);
    }
    for (int i = 0; i < 3; i++) {
        networkModeCounts[i] = r->readBits(20);
    }
    racesWon = r->readBits(20);
    racesLost = r->readBits(20);
}

#include <nitro/code32.h>
#pragma auto_inline off
void SaveWriter::writeBytes(const void* p, u32 count) {
    const u8* q = (const u8*)p;
    for (u32 i = 0; i < count; i++) {
        writeByteBits(q[i], 8);
    }
}
#pragma auto_inline reset
#include <nitro/codereset.h>

void ProfileProgress::save(SaveWriter* w) {
    w->writeBits(coppers, 20);
    w->writeBits(raceCoppers, 20);
    w->writeBits(platformCoppers, 20);
    w->writeBits(puzzleCoppers, 20);
    w->writeBits(networkCoppers, 20);
    for (int i = 0; i < 3; i++) {
        w->writeBits(medalCounts[i][2], 10);
        w->writeBits(medalCounts[i][1], 10);
        w->writeBits(medalCounts[i][0], 10);
        w->writeBits(medalCounts[i][3], 10);
    }
    w->writeByteBits(trackSaved, 1);
    w->writeBytes(playTime, sizeof(playTime));
    for (int i = 0; i < 5; i++) {
        w->writeBits(challengeCount[i], 10);
    }
    for (int i = 0; i < 3; i++) {
        w->writeBits(resetCount[i], 10);
        w->writeBits(finishCount[i], 10);
    }
    for (int i = 0; i < 90; i++) {
        w->writeBits(raceBestTimes[i], 32);
        w->writeByteBits(raceMedals[i], 4);
        w->writeBits(raceFinishes[i], 11);
        w->writeBits(unk_3A8[i], 11);
    }
    for (int i = 0; i < 15; i++) {
        w->writeByteBits(platformBestRetries[i], 8);
        w->writeByteBits(platformMedals[i], 4);
        w->writeBits(platformFinishes[i], 11);
    }
    for (int i = 0; i < 15; i++) {
        w->writeBits(puzzleBestTimes[i], 32);
        w->writeByteBits(puzzleMedals[i], 4);
        w->writeBits(puzzleFinishes[i], 11);
    }
    for (int i = 0; i < 3; i++) {
        w->writeBits(networkModeCounts[i], 20);
    }
    w->writeBits(racesWon, 20);
    w->writeBits(racesLost, 20);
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
u32 ProfileProgress::addCoppers(u32 v, u32 kind) {
    coppers += v;
    if (coppers > 0xfffff) {
        coppers = 0xfffff;
    }
    dirty = 1;
    switch (kind) {
    case 1:
    case 3:
        raceCoppers += v;
        if (raceCoppers > 0xfffff) {
            raceCoppers = 0xfffff;
        }
        break;
    case 8:
        platformCoppers += v;
        if (platformCoppers > 0xfffff) {
            platformCoppers = 0xfffff;
        }
        break;
    case 7:
        puzzleCoppers += v;
        if (puzzleCoppers > 0xfffff) {
            puzzleCoppers = 0xfffff;
        }
        break;
    case 2:
        networkCoppers += v;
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

// EVIDENCE: spendCoppers: takes a price from the total (the shop's purchase, src/unk_ov003_021196dc.cpp). Was
//   func_020cc1c0.
u32 ProfileProgress::spendCoppers(u32 v) {
    if (!isCheatOn(progression, 4)) {
        coppers = (v <= coppers) ? coppers - v : 0;
    } else {
        return 99999;
    }
    dirty = 1;
    return coppers;
}

// EVIDENCE: getMedalCount: medalCounts of one medal for a mode (the three summed for modes 2, 9); the menus'
//   drawMedalCounts and the unlock conditions' requiredMedals. Was func_020cc164.
u32 ProfileProgress::getMedalCount(u32 a, int mode) {
    int m = modeIndex(mode);
    if (m == 4 || m == 5) {
        m = 3;
    }
    if (m == 3) {
        u32 s = medalCounts[0][a];
        s += medalCounts[1][a];
        s += medalCounts[2][a];
        return s;
    }
    return medalCounts[m][a];
}

// EVIDENCE: awardMedal: counts a medal (0 gold, 1 silver, 2 bronze, 3 author) and sets its bit in the track's medals
//   (RaceResultScreen::saveMedal). Was func_020cc070.
u32 ProfileProgress::awardMedal(u32 a, int mode, u32 b, u32 c, u8 d) {
    if (mode == 2) {
        return 0;
    }
    u32 m = modeIndex(mode);
    u32* p = &medalCounts[m][a];
    (*p)++;
    if (*p > 0x7ff) {
        *p = 0x7ff;
    }
    u8 flag = 8;
    if (a == 0) {
        flag = 2;
    } else if (a == 1) {
        flag = 4;
    } else if (a == 3) {
        flag = 1;
    }
    switch (m) {
    case 0:
        raceMedals[index90(b, c, d)] |= flag;
        break;
    case 1: {
        u32 n = d + c * 3;
        puzzleMedals[n] |= flag;
        break;
    }
    case 2: {
        u32 n = d + c * 3;
        platformMedals[n] |= flag;
        break;
    }
    }
    dirty = 1;
    return *p;
}

// EVIDENCE: getMedals: a track's medal bits (RaceResultScreen::saveMedal, the track lists' icons). Was func_020cbfa8.
u8 ProfileProgress::getMedals(int mode, u32 a, u32 b, u8 c) {
    if (mode == 2) {
        return 0;
    }
    int m = modeIndex(mode);
    if (m == 5 || m == 3) {
        m = 0;
    }
    switch (m) {
    case 0:
        return raceMedals[index90(a, b, c)];
    case 1:
        u32 n = c + b * 3;
        return puzzleMedals[n];
    case 2: {
        u32 n2 = c + b * 3;
        return platformMedals[n2];
    }
    }
    return 0;
}

// EVIDENCE: getRaceBestTime: a race track's best time (0: none; the race HUD's best, the track list). Was
//   func_020cbf78.
s32 ProfileProgress::getRaceBestTime(u32 a, u32 b, u8 c) {
    if (b != 6) {
        return raceBestTimes[index90(a, b, c)];
    }
    return 0;
}

// EVIDENCE: recordRaceTime: counts a finish of a race track and keeps the lower time; TRUE for a new best
//   (RaceResultScreen::saveRecord, modes 1 and 3). Was func_020cbf18.
BOOL ProfileProgress::recordRaceTime(u32 a, u32 b, u32 c, s32 v) {
    if (b != 6) {
        u32 n = index90(a, b, c);
        raceFinishes[n]++;
        if (raceFinishes[n] > 0xfff) {
            raceFinishes[n] = 0xfff;
        }
        if (raceBestTimes[n] > v || raceBestTimes[n] == 0) {
            raceBestTimes[n] = v;
            dirty = 1;
            return TRUE;
        }
    }
    return FALSE;
}

// EVIDENCE: getPlatformBestRetries: a platform track's fewest retries (99 outside mode 8; a saved track's TrackInfo
//   for difficulty 6); the RetriesPanel's best. Was func_020cbed0.
u8 ProfileProgress::getPlatformBestRetries(int mode, u32 a, u32 b) {
    if (a != 6) {
        u32 n = a * 3 + b;
        if (mode == 8) {
            return platformBestRetries[n];
        }
        return 99;
    }
    TrackInfo r;
    savedTracks->getInfo(b, &r);
    return r.authorRetries;
}

// EVIDENCE: recordPlatformRetries: counts a finish of a platform track and keeps the fewest retries
//   (RaceResultScreen::saveRecord, mode 8, RetriesPanel::getRetries). Was func_020cbe6c.
BOOL ProfileProgress::recordPlatformRetries(int mode, u32 a, u32 b, u8 v) {
    if (mode == 8 && a != 6) {
        if (b > 2) {
            b = 0;
        }
        u32 n = a * 3 + b;
        platformFinishes[n]++;
        if (platformFinishes[n] > 0xfff) {
            platformFinishes[n] = 0xfff;
        }
        if (platformBestRetries[n] > v) {
            platformBestRetries[n] = v;
            dirty = 1;
            return TRUE;
        }
    }
    return FALSE;
}

// EVIDENCE: getPuzzleBestTime: a puzzle track's best time. Was func_020cbe50.
s32 ProfileProgress::getPuzzleBestTime(u32 a, u32 b) {
    if (b > 2) {
        b = 0;
    }
    return puzzleBestTimes[a * 3 + b];
}

// EVIDENCE: recordPuzzleTime: counts a finish of a puzzle track and keeps the lower time
//   (RaceResultScreen::saveRecord, mode 7). Was func_020cbdf4.
BOOL ProfileProgress::recordPuzzleTime(u32 a, u32 b, s32 v) {
    if (b > 2) {
        b = 0;
    }
    u32 n = a * 3 + b;
    puzzleFinishes[n]++;
    if (puzzleFinishes[n] > 0xfff) {
        puzzleFinishes[n] = 0xfff;
    }
    if (puzzleBestTimes[n] > v || puzzleBestTimes[n] == 0) {
        puzzleBestTimes[n] = v;
        dirty = 1;
        return TRUE;
    }
    return FALSE;
}

// EVIDENCE: addPlayTime: adds a race's raceTime to the mode's playTime ("StatisticsPlayTime"). Was func_020cbd98.
void ProfileProgress::addPlayTime(int mode, s32 v) {
    int m = modeIndex(mode);
    if (m < 5) {
        if (playTime[m] < 0x0fffffff) {
            playTime[m] += v;
            dirty = 1;
        }
    }
}

// EVIDENCE: countReset: the restart key during a race (src/unk_01fffa74.cpp); "StatisticsResetCount". Was
//   func_020cbd44.
void ProfileProgress::countReset(int mode) {
    u32 m = modeIndex(mode);
    if (m < 3) {
        if (resetCount[m] < 0x7fe) {
            resetCount[m]++;
            dirty = 1;
        }
    }
}

// EVIDENCE: countChallenge: at a race's start (src/unk_020052cc.cpp); "StatisticsNumChallenges". Was func_020cbcf0.
void ProfileProgress::countChallenge(int mode) {
    u32 m = modeIndex(mode);
    if (m < 5) {
        if (challengeCount[m] < 0x7fe) {
            challengeCount[m]++;
            dirty = 1;
        }
    }
}

// EVIDENCE: countFinish: RaceResultScreen::saveRecord; "StatisticsFinishCount". Was func_020cbc9c.
void ProfileProgress::countFinish(int mode) {
    u32 m = modeIndex(mode);
    if (m < 3) {
        if (finishCount[m] < 0x7fe) {
            finishCount[m]++;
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
BOOL ProfileProgress::getFavouriteChallenge(u32 kind, u32* p3, u32* p4, u8* p5) {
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
        splitChallengeIndex(kind, best, p3, p4, p5);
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
        splitChallengeIndex(kind, best, p3, p4, p5);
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
        splitChallengeIndex(kind, best, p3, p4, p5);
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
        splitChallengeIndex(kind, best, p3, p4, p5);
        return TRUE;
    }
    return FALSE;
}

// EVIDENCE: countNetworkMode: a network race's mode, at its start (src/unk_020a7a0c.cpp). Was func_020cba28.
void ProfileProgress::countNetworkMode(u32 i) {
    if (i < 3) {
        networkModeCounts[i]++;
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

// EVIDENCE: setTrackSaved: the editor's save of a track (src/unk_020986dc.cpp) sets trackSaved, which
//   isPuzzleModeOpen returns. Was func_020cb994.
void ProfileProgress::setTrackSaved() {
    if (trackSaved == 0) {
        trackSaved = 1;
        dirty = 1;
    }
}

// EVIDENCE: splitChallengeIndex: a table index back into difficulty, environment and track number (90-entry) or
//   difficulty and number (15-entry). Was func_020cb8f0.
void ProfileProgress::splitChallengeIndex(u32 kind, u32 n, u32* p3, u32* p4, u8* p5) {
    switch (kind) {
    case 0:
    case 4:
        if (n >= 90) {
            n = 0;
        }
        *p4 = n / 15;
        n %= 15;
        *p3 = n / 5;
        *p5 = n % 5;
        return;
    case 2:
        if (n >= 15) {
            n = 0;
        }
        *p4 = n / 3;
        *p5 = n % 3;
        return;
    case 1:
        if (n >= 15) {
            n = 0;
        }
        *p4 = n / 3;
        *p5 = n % 3;
        return;
    }
    *p3 = 0;
    *p4 = 0;
    *p5 = 0;
}

#include <nitro/code32.h>

u32 ProfileProgress::vf5() {
    return 0x84;
}

#include <nitro/codereset.h>
