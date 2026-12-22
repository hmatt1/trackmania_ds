// SpritePalette (a 2D palette, the objects of SpritePaletteTable): src/resources/sprite_palette.cpp has its functions
// and says what it is. Other units read its unpacked data (paletteData).
#ifndef SPRITE_PALETTE_H
#define SPRITE_PALETTE_H

#include <nitro/types.h>

#include "graphics_manager.h"

struct NNSG2dPaletteData;

// EVIDENCE: load reads "graphics/2dsprites/<language>/<name>.nclr" (NNS_G2dGetUnpackedPaletteData). Was Unk_020e0bf0.
struct SpritePalette : FileResource<SpriteNames> {
    NNSG2dPaletteData* paletteData;  // EVIDENCE: NNS_G2dGetUnpackedPaletteData's palette data out of fileData (load). Was unk_14.
    u8* fileData;  // EVIDENCE: the .nclr file read by load (new u8[size]); freeFileData deletes it. Was unk_18.

    SpritePalette() : paletteData(0), fileData(0) {}
    virtual ~SpritePalette();
    virtual void onFirstUser();
    virtual void onLastUser();
    virtual void onLoaded();
    virtual BOOL load(const char* name_);
    virtual void freeFileData();
};

#endif
