// SpriteCellBank (a 2D cell bank, the objects of SpriteCellTable): src/resources/sprite_cell_bank.cpp has its
// functions and says what it is. Other units read its unpacked data (cellBank).
#ifndef SPRITE_CELL_BANK_H
#define SPRITE_CELL_BANK_H

#include <nitro/types.h>

#include "graphics_manager.h"

struct NNSG2dCellDataBank;

// EVIDENCE: load reads "graphics/2dsprites/<language>/<name>.ncer" (NNS_G2dGetUnpackedCellBank). Was Unk_020e0a98.
struct SpriteCellBank : FileResource<SpriteNames> {
    u32 transferTiles;  // EVIDENCE: the bank's VRAM transfer data's szByteMax >> 5 (32-byte tiles; 0 without one): the sprite context's allocVram reserves that many (objVramAlloc). Was unk_14.
    NNSG2dCellDataBank* cellBank;  // EVIDENCE: NNS_G2dGetUnpackedCellBank(fileData, &cellBank) sets it; freeFileData clears it. Was unk_18.
    u8* fileData;  // EVIDENCE: the .ncer file load reads; freeFileData delete[]s it. Was unk_1C.

    SpriteCellBank() : cellBank(0), fileData(0) {}
    virtual ~SpriteCellBank();
    virtual void onFirstUser();
    virtual void onLastUser();
    virtual void onLoaded();
    virtual BOOL load(const char* name_);
    virtual void freeFileData();
};

#endif
