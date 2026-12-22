// The progression's C functions (src/io/progression.cpp; Progression and its entries are src/io/save_tables.h's): what is
// locked, the medals and rewards, the shops' entries and the cheats. Light: the classes are only named here.
#ifndef PROGRESSION_H
#define PROGRESSION_H

#include <nitro/types.h>

struct Progression;
struct BlockShopEntry;
struct TrackShopEntry;
struct SkinShopEntry;

extern "C" {
// the gold, silver, bronze medals needed for a level (mode 8 platform, 1 race, 7 puzzle)
void getRequiredMedals(Progression* self, u32* gold, u32* silver, u32* bronze, s32 mode, s32 difficulty, s32 challenge, s32 environment);
void getPlatformMedalTargets(Progression* self, u32* gold, u32* silver, u32* bronze, s32 mode, s32 difficulty, s32 challenge);
void getPuzzleMedalTargets(Progression* self, s32* gold, s32* silver, s32* bronze, s32 mode, s32 difficulty, s32 challenge);
u16 getCopperReward(Progression* self, s32 mode, s32 difficulty, s32 challenge, s32 environment, s32 medal, s32 players);
BOOL isLocked(Progression* self, s32 mode, s32 difficulty, s32 challenge, s32 environment);
BOOL isDifficultyLocked(Progression* self, s32 mode, s32 difficulty);
BOOL isEnvironmentLocked(Progression* self, s32 unused, s32 difficulty, s32 environment);
BOOL isRaceLocked(Progression* self, s32 difficulty, s32 challenge, s32 environment);
BlockShopEntry* getBlockShopEntry(Progression* self, s32 environment, s32 blockIndex);
u8 isBlockLocked(Progression* self, s32 environment, u32 pieceId);
BOOL isPlatformModeOpen(Progression* self);
u8 isPuzzleModeOpen(Progression* self);
TrackShopEntry* getTrackShopEntry(Progression* self, s32 trackIndex);
SkinShopEntry* getSkinShopEntry(Progression* self, s32 skinIndex);
u8 isSkinLocked(Progression* self, s32 car, s32 skin);
BOOL isCheatOn(Progression* self, int cheat);
int findCheat(Progression* self, const char* code);
void setCheat(Progression* self, int cheat);
}

#endif
