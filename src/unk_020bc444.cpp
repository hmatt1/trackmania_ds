// 0x020bc444..0x020bd5f8 (.text), 0x020db574..0x020db5ac (.rodata), 0x020e324c..0x020e33d0 (.data), 0x020ffd2c
// (.bss): one translation unit, Thumb code.
//
// The progression and shop tables (Progression, src/unk_02042600.h; progression, made by src/unk_0203df5c.cpp):
// the constructor reads six scripts ("config/PlatformProgression", "RaceProgression", "PuzzleProgression",
// "BlockShop", "TrackShop", "SkinShop"), a record per entry; the other functions look records up and check them
// against the save tables (saveTables). findCheat gives the index of a ten-character code (0 none).
// The functions are in the reverse of their order here. Names are placeholders except where the code shows what a
// thing is.
#include <nitro/types.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "unk_02042600.h"
#include "unk_02053a78.h"
#include "unk_02060a0c.h"

// ---- the unit ----

// REVISIT: this order of definition gives the ROM's order of the two tables and of their strings in the pool.
// EVIDENCE: cheatCodes: the ten-character names findCheat matches; the name entry (src/unk_ov003_0211c938.cpp) shows
//   "CheatUnlockMsgTracks" / "Blocks" / "Skins" / "Coppers" for codes 1..4. Was data_020e3268.
//   The codes by index (findCheat's result, the bit setCheat sets in Progression::cheats, what the code then does):
//     1 "TR4KMAN14C"  tracks: bit 1 (2): isRaceLocked, isDifficultyLocked, isEnvironmentLocked and the platform and
//                     puzzle tests report nothing locked (cheats & 2);
//     2 "BL0CKR0K3R"  blocks: bit 2 (4): isBlockLocked reports none locked (cheats & 4);
//     3 "C4RM3K4N1C"  skins: bit 3 (8): isSkinLocked reports none locked (cheats & 8);
//     4 "M1LL10N41R"  coppers: bit 4 (0x10), ProfileProgress reports 99999 coppers (isCheatOn(.., 4));
//     5 "AK18319970", 6 "AM26041999": the name entry shows a developer's message instead (bits 5, 6 set, no unlock).
//   Index 0 "nonenoneno" is never matched (findCheat starts at 1). Workbench session 20261217-130435: the four codes
//   typed in this order on the profile name entry (NameEntryScreen::checkName -> findCheat -> setCheat) set
//   Progression::cheats (0x02223558 + 4) 0 -> 2 (setCheat f8035; read back f8095), -> 6 (f8913), -> 0xe (f9448), -> 0x1e (f9983); after
//   BL0CKR0K3R the message screen read "All Track Blocks have been unlocked. Saving has now been disabled." and
//   "Restart your Nintendo DS system to de-activate this cheat." (CheatUnlockMsgBlocks, CheatUnlockMsgReboot).
// EVIDENCE: difficultyNames: the names the scripts' difficulty column is matched against (first four characters).
//   Was data_020e324c.
static const char* cheatCodes[] = {"nonenoneno", "TR4KMAN14C", "BL0CKR0K3R", "C4RM3K4N1C",
                                   "M1LL10N41R", "AK18319970", "AM26041999"};
static const char* difficultyNames[] = {"practice", "easy", "medium", "hard", "extreme", "bonus", "custom"};
// EVIDENCE: progression: the one Progression (made by src/unk_0203df5c.cpp). Was data_020ffd2c.
Progression* progression;

static inline ShopLocks* Unk_020bc444_flags() {
    SaveTables* saveTables_ = saveTables;
    return (ShopLocks*)saveTables_->tables[saveTables_->profile * 3 + 1].table;
}

static inline ProfileProgress* Unk_020bc444_progress() {
    SaveTables* saveTables_ = saveTables;
    return (ProfileProgress*)saveTables_->tables[saveTables_->profile * 3 + 2].table;
}

// The index of a difficulty's name (its first four characters), 7 if none.
static inline int Unk_020bc444_difficulty(const char* name) {
    for (int i = 0; i < 7; i++) {
        if (strncmp(name, difficultyNames[i], 4) == 0) {
            return i;
        }
    }
    return 7;
}

// REVISIT: an unused function (the link drops it) standing in for whatever used the last three strings of the
// unit's pool ("%s/%s/%d", "pla/%s/%d", "puz/%s/%d"; nothing in the ROM refers to them).
static void Unk_020bc444_unused(char* buf, const char* envName, const char* diffName, int track) {
    sprintf(buf, "%s/%s/%d", envName, diffName, track);
    sprintf(buf, "pla/%s/%d", diffName, track);
    sprintf(buf, "puz/%s/%d", diffName, track);
}

extern "C" {
BOOL isRaceLocked(Progression* self, s32 difficulty, s32 challenge, s32 environment);
void loadPlatformProgression(Progression* self);
void loadRaceProgression(Progression* self);
void loadPuzzleProgression(Progression* self);
void loadBlockShop(Progression* self);
void loadTrackShop(Progression* self);
void loadSkinShop(Progression* self);
}

Progression::Progression() {
    unk_00 = 0;
    cheats = 0;
    memset(platforms, 0, sizeof(platforms));
    memset(races, 0, sizeof(races));
    memset(puzzles, 0, sizeof(puzzles));
    blockCounts[0] = 0;
    blockCounts[1] = 0;
    blockCounts[2] = 0;
    trackCount = 0;
    skinCount = 0;
    loadPlatformProgression(this);
    loadRaceProgression(this);
    loadPuzzleProgression(this);
    loadBlockShop(this);
    loadTrackShop(this);
    loadSkinShop(this);
}

extern "C" {

// EVIDENCE: getRequiredMedals: the gold, silver, bronze medals needed for a level (mode 8 platform, 1 race, 7 puzzle);
//   the difficulty menu prints them in "LockedRequirementBronzeSilverGold" (src/unk_ov003_021037c0.cpp vf29).
//   Was func_020bd4dc.
void getRequiredMedals(Progression* self, u32* gold, u32* silver, u32* bronze, s32 mode, s32 difficulty, s32 challenge, s32 environment) {
    if (difficulty == 6) {
        *gold = 0;
        *silver = 0;
        *bronze = 0;
        return;
    }
    switch (mode) {
    case 8: {
        PlatformProgressionEntry* entry = self->platforms[challenge + difficulty * 3];
        *gold = entry->medals[0];
        *silver = entry->medals[1];
        *bronze = entry->medals[2];
        return;
    }
    case 1: {
        RaceProgressionEntry* entry = self->races[challenge + (difficulty * 15 + environment * 5)];
        *gold = entry->requiredMedals[0];
        *silver = entry->requiredMedals[1];
        *bronze = entry->requiredMedals[2];
        return;
    }
    case 7: {
        PuzzleProgressionEntry* entry = self->puzzles[challenge + difficulty * 3];
        *gold = entry->requiredMedals[0];
        *silver = entry->requiredMedals[1];
        *bronze = entry->requiredMedals[2];
        return;
    }
    }
    *gold = 0;
    *silver = 0;
    *bronze = 0;
}

// EVIDENCE: getPlatformMedalTargets: the result screen calls its outputs gold, silver, bronze and grades the run against
//   them (src/unk_020bdbf0.cpp 0x020c0664). Was func_020bd480.
void getPlatformMedalTargets(Progression* self, u32* gold, u32* silver, u32* bronze, s32 mode, s32 difficulty, s32 challenge) {
    if (mode == 8) {
        if (difficulty != 6) {
            PlatformProgressionEntry* platform = self->platforms[challenge + difficulty * 3];
            *gold = platform->medals[3];
            *silver = platform->medals[4];
            *bronze = platform->medals[5];
        } else {
            TrackInfo rec;
            savedTracks->getInfo(challenge, &rec);
            *gold = rec.goldRetries;
            *silver = rec.silverRetries;
            *bronze = rec.bronzeRetries;
        }
    }
}

// EVIDENCE: getPuzzleMedalTargets: as getPlatformMedalTargets, for puzzles (0x020c0604). Was func_020bd440.
void getPuzzleMedalTargets(Progression* self, s32* gold, s32* silver, s32* bronze, s32 mode, s32 difficulty, s32 challenge) {
    if (mode == 7) {
        PuzzleProgressionEntry* puzzle = self->puzzles[challenge + difficulty * 3];
        *gold = puzzle->goldTarget;
        *silver = puzzle->silverTarget;
        *bronze = puzzle->bronzeTarget;
    } else {
        *gold = 0;
        *silver = 0;
        *bronze = 0;
    }
}

// EVIDENCE: getCopperReward: the result screen adds its value (cut for lesser medals) to the profile's coppers
//   (ProfileProgress::addCoppers, the count the shop prices "%dc" are compared with). Was func_020bd368.
u16 getCopperReward(Progression* self, s32 mode, s32 difficulty, s32 challenge, s32 environment, s32 medal, s32 players) {
    if (difficulty == 6 && mode != 2) {
        return 0;
    }
    switch (mode) {
    case 1:
    case 3:
        return self->races[challenge + (difficulty * 15 + environment * 5)]->coppers;
    case 8:
        return self->platforms[challenge + difficulty * 3]->coppers;
    case 7:
        return self->puzzles[challenge + difficulty * 3]->coppers;
    case 2: {
        u16 rewards[7][4] = {{5, 15, 20, 25},      {10, 25, 40, 50},     {20, 50, 80, 100}, {30, 75, 120, 150},
                       {40, 100, 160, 200}, {50, 125, 200, 250}, {10, 25, 50, 100}};
        s32 i = medal;
        if (players == 3) {
            i -= 1;
        } else if (players == 2) {
            i -= 2;
        }
        if (i < 0) {
            return 0;
        }
        return rewards[difficulty][i];
    }
    case 4:
    case 5:
        return 0;
    default:
        return 0;
    }
}

static inline BOOL Unk_020bc444_platform(Progression* self, s32 difficulty, s32 challenge) {
    if (difficulty == 6) {
        return TRUE;
    }
    if (self->cheats & 2) {
        return FALSE;
    }
    PlatformProgressionEntry* platform = self->platforms[(u32)(challenge + difficulty * 3)];
    ProfileProgress* progress = Unk_020bc444_progress();
    if (platform->medals[0] <= progress->getMedalCount(0, 8) && platform->medals[1] <= progress->getMedalCount(1, 8) &&
        platform->medals[2] <= progress->getMedalCount(2, 8)) {
        return FALSE;
    }
    return TRUE;
}

static inline BOOL Unk_020bc444_puzzle(Progression* self, s32 difficulty, s32 challenge) {
    if (difficulty == 6) {
        return TRUE;
    }
    if (self->cheats & 2) {
        return FALSE;
    }
    PuzzleProgressionEntry* puzzle = self->puzzles[(u32)(challenge + difficulty * 3)];
    ProfileProgress* progress = Unk_020bc444_progress();
    if (puzzle->requiredMedals[0] <= progress->getMedalCount(0, 7) && puzzle->requiredMedals[1] <= progress->getMedalCount(1, 7) &&
        puzzle->requiredMedals[2] <= progress->getMedalCount(2, 7)) {
        return FALSE;
    }
    return TRUE;
}

// EVIDENCE: isLocked: TRUE while the profile's medal counts are below the entry's requiredMedals (FALSE with the tracks
//   cheat); menus lead a locked item to 0x95 / "Locked*Message" (src/unk_ov003_021013f8.cpp, _021037c0.cpp).
//   Was func_020bd234.
BOOL isLocked(Progression* self, s32 mode, s32 difficulty, s32 challenge, s32 environment) {
    switch (mode) {
    case 8:
        return Unk_020bc444_platform(self, difficulty, challenge);
    case 1:
        return isRaceLocked(self, difficulty, challenge, environment);
    case 7:
        return Unk_020bc444_puzzle(self, difficulty, challenge);
    case 6:
        return TRUE;
    default:
        return TRUE;
    }
}

static inline BOOL Unk_020bc444_races(Progression* self, s32 difficulty, s32 environment) {
    if (difficulty == 6) {
        return savedTracks->savedCount() == 0;
    }
    if (self->cheats & 2) {
        return FALSE;
    }
    for (int i = 0; i < 5; i++) {
        if (!isRaceLocked(self, difficulty, i, environment)) {
            return FALSE;
        }
    }
    return TRUE;
}

// EVIDENCE: isDifficultyLocked: every level of the mode's difficulty is locked; the difficulty menu (src/unk_ov003_021037c0.cpp)
//   leads such a difficulty to 0x95. Was func_020bcfc4.
BOOL isDifficultyLocked(Progression* self, s32 mode, s32 difficulty) {
    switch (mode) {
    case 8:
        if (difficulty == 6) {
            return TRUE;
        }
        if (self->cheats & 2) {
            return FALSE;
        }
        for (int i = 0; i < 3; i++) {
            if (!Unk_020bc444_platform(self, difficulty, i)) {
                return FALSE;
            }
        }
        return TRUE;
    case 1:
        if (Unk_020bc444_races(self, difficulty, 0) && Unk_020bc444_races(self, difficulty, 1)) {
            return Unk_020bc444_races(self, difficulty, 2);
        }
        return FALSE;
    case 7:
        if (difficulty == 6) {
            return TRUE;
        }
        if (self->cheats & 2) {
            return FALSE;
        }
        for (int i = 0; i < 3; i++) {
            if (!Unk_020bc444_puzzle(self, difficulty, i)) {
                return FALSE;
            }
        }
        return TRUE;
    }
    return FALSE;
}

// EVIDENCE: isEnvironmentLocked: all five races of the difficulty in the environment are locked; the environment menu
//   (src/unk_ov003_02100c3c.cpp) leads it to 0x95. Was func_020bcf84.
BOOL isEnvironmentLocked(Progression* self, s32 unused, s32 difficulty, s32 environment) {
    if (self->cheats & 2) {
        return FALSE;
    }
    for (int i = 0; i < 5; i++) {
        if (!isRaceLocked(self, difficulty, i, environment)) {
            return FALSE;
        }
    }
    return TRUE;
}

// REVISIT: kept out of line only because the ROM's callers call it; how the original did so is not known.
#pragma auto_inline off
// EVIDENCE: isRaceLocked: isLocked for a race (difficulty, race challenge, environment); the fifth race of a difficulty is
//   locked while its TrackShop flag is (ShopLocks::getTrackLock). Was func_020bced8.
BOOL isRaceLocked(Progression* self, s32 difficulty, s32 challenge, s32 environment) {
    if (difficulty == 6) {
        return TRUE;
    }
    if (self->cheats & 2) {
        return FALSE;
    }
    if (challenge == 4 && difficulty != 5) {
        return Unk_020bc444_flags()->getTrackLock(difficulty + environment * 5);
    }
    RaceProgressionEntry* race = self->races[challenge + (difficulty * 15 + environment * 5)];
    ProfileProgress* progress = Unk_020bc444_progress();
    if (race->requiredMedals[0] <= progress->getMedalCount(0, 1) && race->requiredMedals[1] <= progress->getMedalCount(1, 1) &&
        race->requiredMedals[2] <= progress->getMedalCount(2, 1)) {
        return FALSE;
    }
    return TRUE;
}

#pragma auto_inline reset

// EVIDENCE: getBlockShopEntry: the entry (environment, blockIndex) with owned refreshed from ShopLocks. Was func_020bce94.
BlockShopEntry* getBlockShopEntry(Progression* self, s32 environment, s32 blockIndex) {
    BlockShopEntry** block = &self->blocks[environment][blockIndex];
    (*block)->owned = Unk_020bc444_flags()->getBlockLock(environment, blockIndex) == 0 ? 1 : 0;
    return *block;
}

// EVIDENCE: isBlockLocked: the ShopLocks flag of the block with that pieceId; the editor's caller calls it locked
//   (src/unk_ov002_02101cd0.cpp); 0 with the blocks cheat. Was func_020bce30.
u8 isBlockLocked(Progression* self, s32 environment, u32 pieceId) {
    if (self->cheats & 4) {
        return 0;
    }
    for (u32 i = 0; i < self->blockCounts[environment]; i++) {
        if (pieceId == self->blocks[environment][i]->pieceId) {
            return Unk_020bc444_flags()->getBlockLock(environment, i);
        }
    }
    return 0;
}

// EVIDENCE: isPlatformModeOpen: the solo menu's "PlatformButton" leads to the platform menu (0x5f) when it is TRUE, else
//   to 0x95 (src/unk_ov003_02103f74.cpp). Was func_020bce00.
BOOL isPlatformModeOpen(Progression* self) {
    if (self->unk_00 != 0) {
        return TRUE;
    }
    return Unk_020bc444_progress()->hasRacedEveryEnvironment();
}

// EVIDENCE: isPuzzleModeOpen: the same for "PuzzleButton" (0x5e). Was func_020bcdd4.
u8 isPuzzleModeOpen(Progression* self) {
    if (self->unk_00 != 0) {
        return 1;
    }
    return Unk_020bc444_progress()->trackSaved;
}

// EVIDENCE: getTrackShopEntry: TrackShop entry trackIndex with owned refreshed from ShopLocks. Was func_020bcd98.
TrackShopEntry* getTrackShopEntry(Progression* self, s32 trackIndex) {
    TrackShopEntry** track = &self->tracks[trackIndex];
    (*track)->owned = Unk_020bc444_flags()->getTrackLock(trackIndex) == 0 ? 1 : 0;
    return *track;
}

// EVIDENCE: getSkinShopEntry: SkinShop entry skinIndex with owned refreshed from ShopLocks. Was func_020bcd48.
SkinShopEntry* getSkinShopEntry(Progression* self, s32 skinIndex) {
    BOOL open = TRUE;
    if (self->skins[skinIndex]->notInShop == 0 && Unk_020bc444_flags()->getSkinLock(skinIndex) == 0) {
        open = FALSE;
    }
    self->skins[skinIndex]->owned = open == 0 ? 1 : 0;
    return self->skins[skinIndex];
}

// EVIDENCE: isSkinLocked: the ShopLocks flag of skin + car * 16 (0 with the skins cheat or a notInShop skin); the colour
//   choice skips colours it calls locked (src/unk_ov003_0210e5d0.cpp). Was func_020bcd00.
u8 isSkinLocked(Progression* self, s32 car, s32 skin) {
    if (self->cheats & 8) {
        return 0;
    }
    u32 i = skin + car * 16;
    if (self->skins[i]->notInShop != 0) {
        return 0;
    }
    return Unk_020bc444_flags()->getSkinLock(i);
}

// EVIDENCE: loadPlatformProgression .. loadSkinShop: each reads the script "config/<Name>" and its global table <Name>
//   (PlatformProgression, RaceProgression, PuzzleProgression, BlockShop, TrackShop, SkinShop) into a record per
//   entry. (Each one's old name is on it.)
void loadPlatformProgression(Progression* self) {  // Was func_020bcb94.
    char path[256];
    snprintf(path, sizeof(path), "config/PlatformProgression");
    LuaScriptPtr obj = ScriptLoader::getInstance()->load(ScriptName(path));
    LuaRef table = obj->getGlobal("PlatformProgression");
    for (LuaRef key = table.first(); key.type != 0; key = table.next(key)) {
        LuaRef row = table.get(key);
        PlatformProgressionEntry* entry = new PlatformProgressionEntry;
        entry->difficulty = Unk_020bc444_difficulty(row.getString(0));
        entry->index = row.getNumber(1) >> 12;
        entry->index--;
        entry->medals[0] = row.getNumber(2) >> 12;
        entry->medals[1] = row.getNumber(3) >> 12;
        entry->medals[2] = row.getNumber(4) >> 12;
        entry->medals[3] = row.getNumber(5) >> 12;
        entry->medals[4] = row.getNumber(6) >> 12;
        entry->medals[5] = row.getNumber(7) >> 12;
        entry->coppers = row.getNumber(8) >> 12;
        self->platforms[entry->index] = entry;
    }
}

void loadRaceProgression(Progression* self) {  // Was func_020bca40.
    char path[256];
    snprintf(path, sizeof(path), "config/RaceProgression");
    LuaScriptPtr obj = ScriptLoader::getInstance()->load(ScriptName(path));
    LuaRef table = obj->getGlobal("RaceProgression");
    for (LuaRef key = table.first(); key.type != 0; key = table.next(key)) {
        LuaRef row = table.get(key);
        RaceProgressionEntry* entry = new RaceProgressionEntry;
        entry->difficulty = Unk_020bc444_difficulty(row.getString(0));
        entry->unk_02 = row.getNumber(1) >> 12;
        entry->index = row.getNumber(2) >> 12;
        entry->index--;
        entry->requiredMedals[0] = row.getNumber(3) >> 12;
        entry->requiredMedals[1] = row.getNumber(4) >> 12;
        entry->requiredMedals[2] = row.getNumber(5) >> 12;
        entry->coppers = row.getNumber(6) >> 12;
        self->races[entry->index] = entry;
    }
}

void loadPuzzleProgression(Progression* self) {  // Was func_020bc8d4.
    char path[256];
    snprintf(path, sizeof(path), "config/PuzzleProgression");
    LuaScriptPtr obj = ScriptLoader::getInstance()->load(ScriptName(path));
    LuaRef table = obj->getGlobal("PuzzleProgression");
    for (LuaRef key = table.first(); key.type != 0; key = table.next(key)) {
        LuaRef row = table.get(key);
        PuzzleProgressionEntry* entry = new PuzzleProgressionEntry;
        entry->difficulty = Unk_020bc444_difficulty(row.getString(0));
        entry->index = row.getNumber(1) >> 12;
        entry->index--;
        entry->requiredMedals[0] = row.getNumber(2) >> 12;
        entry->requiredMedals[1] = row.getNumber(3) >> 12;
        entry->requiredMedals[2] = row.getNumber(4) >> 12;
        entry->goldTarget = row.getNumber(5);
        entry->silverTarget = row.getNumber(6);
        entry->bronzeTarget = row.getNumber(7);
        entry->coppers = row.getNumber(8) >> 12;
        self->puzzles[entry->index] = entry;
    }
}

void loadBlockShop(Progression* self) {  // Was func_020bc744.
    char path[256];
    snprintf(path, sizeof(path), "config/BlockShop");
    LuaScriptPtr obj = ScriptLoader::getInstance()->load(ScriptName(path));
    LuaRef table = obj->getGlobal("BlockShop");
    for (LuaRef key = table.first(); key.type != 0; key = table.next(key)) {
        LuaRef row = table.get(key);
        BlockShopEntry* entry = new BlockShopEntry;
        entry->pieceId = (int)strtod(row.getString(0), NULL);
        entry->price = row.getNumber(1) >> 12;
        s32 list = row.getNumber(2);
        entry->unk_02 = row.getNumber(3) >> 12;
        const char* text = row.getString(4);
        u32 n = strlen(text);
        char* name = new char[n + 1];
        strncpy(name, text, n);
        name[n] = 0;
        entry->name = name;
        entry->owned = 1;
        entry->modelScale = row.getNumber(5) >> 12;
        entry->offsetZ = row.getNumber(6) >> 12;
        entry->offsetY = row.getNumber(7) >> 12;
        entry->offsetX = row.getNumber(8) >> 12;
        list >>= 12;
        self->blocks[list][self->blockCounts[list]] = entry;
        self->blockCounts[list]++;
    }
}

void loadTrackShop(Progression* self) {  // Was func_020bc5ec.
    char path[256];
    snprintf(path, sizeof(path), "config/TrackShop");
    LuaScriptPtr obj = ScriptLoader::getInstance()->load(ScriptName(path));
    LuaRef table = obj->getGlobal("TrackShop");
    for (LuaRef key = table.first(); key.type != 0; key = table.next(key)) {
        LuaRef row = table.get(key);
        TrackShopEntry* entry = new TrackShopEntry;
        entry->unk_00 = row.getNumber(0) >> 12;
        entry->price = row.getNumber(1) >> 12;
        entry->environment = row.getNumber(2) >> 12;
        entry->unk_0C = row.getNumber(3) >> 12;
        entry->unk_08 = row.getNumber(4) >> 12;
        const char* text = row.getString(5);
        u32 n = strlen(text);
        char* name = new char[n + 1];
        strncpy(name, text, n);
        name[n] = 0;
        entry->name = name;
        entry->owned = 1;
        self->tracks[self->trackCount] = entry;
        self->trackCount++;
    }
}

void loadSkinShop(Progression* self) {  // Was func_020bc498.
    char path[256];
    snprintf(path, sizeof(path), "config/SkinShop");
    LuaScriptPtr obj = ScriptLoader::getInstance()->load(ScriptName(path));
    LuaRef table = obj->getGlobal("SkinShop");
    for (LuaRef key = table.first(); key.type != 0; key = table.next(key)) {
        LuaRef row = table.get(key);
        SkinShopEntry* entry = new SkinShopEntry;
        entry->unk_00 = row.getNumber(0) >> 12;
        entry->price = row.getNumber(1) >> 12;
        entry->car = row.getNumber(2) >> 12;
        entry->notInShop = row.getNumber(3) >> 12;
        const char* text = row.getString(4);
        u32 n = strlen(text);
        char* name = new char[n + 1];
        strncpy(name, text, n);
        name[n] = 0;
        entry->name = name;
        entry->owned = entry->notInShop == 0 ? 1 : 0;
        self->skins[self->skinCount] = entry;
        self->skinCount++;
    }
}

// EVIDENCE: isCheatOn: tests Progression::cheats bit cheat; ProfileProgress reports 99999 coppers while cheat 4 ("Coppers") is
//   on. Was func_020bc484.
BOOL isCheatOn(Progression* self, int cheat) {
    if (self->cheats & (1 << cheat)) {
        return TRUE;
    }
    return FALSE;
}

// The index of a code (1..6), 0 if it is none of them.
// EVIDENCE: findCheat: the index of a name in cheatCodes; the name entry calls it on the typed name and passes the result to
//   setCheat. Was func_020bc450.
//   Session 20261217-130435: called only by NameEntryScreen::checkName, 4 times (f8035..9983), once per code typed.
int findCheat(Progression* self, const char* code) {
    for (int i = 1; i < 7; i++) {
        if (strncmp(cheatCodes[i], code, 10) == 0) {
            return i;
        }
    }
    return 0;
}

// EVIDENCE: setCheat: sets Progression::cheats bit cheat (the name entry, after findCheat). Was func_020bc444.
//   Session 20261217-130435: called only by NameEntryScreen::checkName (f8035, f8913, f9448, f9983, codes 1..4); its
//   store (pc 0x020bc44c) made cheats 2 -> 6 -> 0xe -> 0x1e.
void setCheat(Progression* self, int cheat) {
    self->cheats |= 1 << cheat;
}

}
