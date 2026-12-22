// The tables' objects of MapCharTable (tag MapNames): MapCharacters, characters (tiles) loaded by name from
// "graphics/2dmaps/<region>/<name>.ncgr" (or ".../common/<name>.ncgr"); the graphics manager's font is one, made
// from the characters built into the program (func_0207197c). src/resources/map_characters.cpp has the functions. Included by
// src/graphics/graphics_manager.h, after src/resources/map_screen.h.
#ifndef UNK_02071CC4_H
#define UNK_02071CC4_H

#include <nitro/types.h>

// NitroSystem's NNSG2dCharacterData, the parts used: its height and width in characters, its pixel format (3: 16
// colours, 4: 256) and its characters (pRawData).
// EVIDENCE: a view of NitroSystem's NNSG2dCharacterData (height, width, format, pRawData). Was Unk_02071cc4_18.
//   Field names are NNSG2dCharacterData's (g2d_Character_data.h), at the same offsets.
struct CharacterDataView {
    u16 H;  // EVIDENCE: NNSG2dCharacterData::H at 0; load multiplies it by W for the character count. Was unk_00.
    u16 W;  // EVIDENCE: NNSG2dCharacterData::W at 2. Was unk_02.
    u32 pixelFmt;  // EVIDENCE: NNSG2dCharacterData::pixelFmt at 4; 3 (PLTT16) -> 0x20 bytes, 4 (PLTT256) -> 0x40. Was unk_04.
    u8 unk_08[0xc];
    u8* pRawData;  // EVIDENCE: NNSG2dCharacterData::pRawData at 0x14; load DC_FlushRange's it. Was unk_14.
};

// fileData the file, characterData its characters, posInfo their position info; charSlots[screen] the slot of each
// character (0xffff: none) and slotChars[screen] the character in each slot, charCount how many characters, charBytes
// the bytes of one.
// EVIDENCE: load reads "graphics/2dmaps/<region>/<name>.ncgr" (NNS_G2dGetUnpackedBGCharacterData);
//   MapCharTable's object. Was Unk_02071cc4.
struct MapCharacters : FileResource<MapNames> {
    u8 unk_11;  // NOTE: set once the character data is there; nothing reads it.
    u8* fileData;  // EVIDENCE: the .ncgr file load reads (or loadFromMemory's data); freeFileData delete[]s it. Was unk_14.
    CharacterDataView* characterData;  // EVIDENCE: NNS_G2dGetUnpackedBGCharacterData(fileData, &characterData). Was unk_18.
    void* posInfo;  // EVIDENCE: NNS_G2dGetUnpackedCharacterPosInfo(fileData, &posInfo). Was unk_1C.
    u16* charSlots[2];  // EVIDENCE: per screen, each character's VRAM slot (0xffff none): the tile map contexts put it in the entries and charAreaRelease it; setCharSlot sets it. Was unk_20.
    u16 slotChars[2][0x400];  // EVIDENCE: per screen, the character in each slot (setCharSlot sets it, freeSlot frees it). Was unk_28.
    s32 charCount;  // EVIDENCE: the characters (width * height of the data; 0x400 from memory), the size of charSlots. Was unk_1028.
    s32 charBytes;  // EVIDENCE: a character's bytes: 0x20 for pixel format 3 (16 colours), 0x40 for 4 (256); DC_FlushRange's size. Was unk_102C.

    MapCharacters();
    virtual ~MapCharacters();
    virtual void onFirstUser();
    virtual void onLastUser();
    virtual void onLoaded();
    virtual BOOL load(const char* name_);
    virtual void freeFileData();
    BOOL loadFromMemory(void* data);
    // EVIDENCE: on screen s, forgets slot g's character (both tables back to 0xffff); charAreaRelease and
    //   charAreaFlushReleases call it when a slot's last user goes. Was func_02071868.
    void freeSlot(int engine, int slot);
    // EVIDENCE: on screen s, character a is in slot b (charSlots[s][a] = b, slotChars[s][b] = a); charAreaAdd calls it
    //   after taking slot b for character a. Was func_02071898.
    void setCharSlot(int engine, int charIndex, int slot);
};

#endif
