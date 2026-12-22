// SpriteAnimBank (a 2D animation bank, the objects of SpriteAnimTable): src/resources/sprite_anim_bank.cpp has its
// functions and says what it is. Other units read its unpacked data (animBank).
#ifndef SPRITE_ANIM_BANK_H
#define SPRITE_ANIM_BANK_H

#include <nitro/types.h>

#include "graphics_manager.h"

struct NNSG2dAnimBankData;

// EVIDENCE: load reads "graphics/2dsprites/<language>/<name>.nanr" (NNS_G2dGetUnpackedAnimBank). Was Unk_020e0878.
struct SpriteAnimBank : FileResource<SpriteNames> {
    NNSG2dAnimBankData* animBank;  // EVIDENCE: NNS_G2dGetUnpackedAnimBank(fileData, &animBank) sets it; freeFileData clears it. Was unk_14.
    u8* fileData;  // EVIDENCE: the .nanr file load reads; freeFileData delete[]s it. Was unk_18.

    SpriteAnimBank() : animBank(0), fileData(0) {}
    virtual ~SpriteAnimBank();
    virtual void onFirstUser();
    virtual void onLastUser();
    virtual void onLoaded();
    virtual BOOL load(const char* name_);
    virtual void freeFileData();
};

#endif
