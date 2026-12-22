// SpriteCharacters (2D characters, the objects of SpriteCharTable): src/resources/sprite_characters.cpp has its
// functions and says what it is. Other units read its unpacked data (characterData).
#ifndef SPRITE_CHARACTERS_H
#define SPRITE_CHARACTERS_H

#include <nitro/types.h>

#include "graphics_manager.h"

struct NNSG2dCharacterData;

// EVIDENCE: load reads "graphics/2dsprites/<language>/<name>.ncgr" (NNS_G2dGetUnpackedBGCharacterData).
//   Was Unk_020e0b44.
struct SpriteCharacters : FileResource<SpriteNames> {
    NNSG2dCharacterData* characterData;  // EVIDENCE: NNS_G2dGetUnpackedBGCharacterData(fileData, &characterData) sets it; freeFileData clears it. Was unk_14.
    u8* fileData;  // EVIDENCE: the .ncgr file load reads; freeFileData delete[]s it. Was unk_18.

    SpriteCharacters() : characterData(0), fileData(0) {}
    virtual ~SpriteCharacters();
    virtual void onFirstUser();
    virtual void onLastUser();
    virtual void onLoaded();
    virtual BOOL load(const char* name_);
    virtual void freeFileData();
};

#endif
