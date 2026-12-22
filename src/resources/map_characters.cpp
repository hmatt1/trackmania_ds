// 0x0207185c..0x02071d9c (.text), 0x020e0194..0x020e02d0 (.data): one translation unit, Thumb.
//
// MapCharacters (src/resources/map_characters.h), the objects of the table MapCharTable (tag MapNames): characters loaded by
// name, and their loader MapCharTable::create. The graphics manager makes its font from the characters built into
// the program (func_0207197c) and keeps which character is in which slot (freeSlot, setCharSlot). Its base is
// src/resources/model_resource.cpp's FileResource for this tag, whose copies src/resources/map_palette.cpp has. The object's functions
// come in the reverse of their order here, then the thunks.
// Names still in placeholder form (an address, a vtable slot or an offset) say nothing about what a thing is for.
// The header's add makes two -1 temporaries this object does not have (see src/resources/name_table.h).
// REVISIT: as in src/resources/map_palette.cpp, what kept them out of this object is not known.
#define UNK_020069B8_NO_FUNC_02044DB4
#include <nitro.h>
#include <string.h>

#include "graphics_manager.h"
#include "file_stream.h"
#include "file_system.h"
#include "menus/text_table.h"

extern "C" BOOL NNS_G2dGetUnpackedBGCharacterData(void* file, CharacterDataView** data);
extern "C" BOOL NNS_G2dGetUnpackedCharacterPosInfo(void* file, void** info);
extern "C" const char* textTableGetLanguageCode(TextTable* self);

// The tables' objects' destructor (declared in src/graphics/graphics_manager.h).
template <class Tag>
inline Resource<Tag>::~Resource() {}

template <class Tag>
void FileResource<Tag>::vf0() {}

template <class Tag>
BOOL FileResource<Tag>::poll() { return TRUE; }

template <class Tag>
BOOL FileResource<Tag>::isLoading() { return loading; }

MapCharacters::MapCharacters() : unk_11(0), fileData(0), characterData(0), posInfo(0), charCount(0), charBytes(0) {
    charSlots[0] = 0;
    charSlots[1] = 0;
}

MapCharacters::~MapCharacters() {
    freeFileData();
}

BOOL MapCharacters::load(const char* name_) {
    char path[300];
    // REVISIT: through pointers only so that strcpy stays a call (with the literal it is expanded inline), as in
    // src/resources/map_palette.cpp; the original may have had the directories elsewhere.
    const char* const dir = "graphics/2dmaps/";
    strcpy(path, dir);
    strcat(path, textTableGetLanguageCode(textTable));
    strcat(path, "/");
    strcat(path, name_);
    strcat(path, ".ncgr");
    if (!fileSystem->exists(path)) {
        const char* const common = "graphics/2dmaps/common/";
        strcpy(path, common);
        strcat(path, name_);
        strcat(path, ".ncgr");
    }
    FileStream* file = fileSystem->open(path, 1);
    if (file->isOpen()) {
        s32 size = file->getSize();
        fileData = new u8[size];
        file->read(fileData, size);
        delete file;
        NNS_G2dGetUnpackedBGCharacterData(fileData, &characterData);
    } else {
        delete file;
        return FALSE;
    }
    u32 n = characterData->unk_02 * characterData->unk_00;
    u32 bytes = n * 2;
    if (bytes & 3) {
        n++;
        bytes += 2;
    }
    delete[] charSlots[0];
    delete[] charSlots[1];
    charSlots[0] = new u16[n];
    charSlots[1] = new u16[n];
    charCount = n;
    int bpc;
    switch (characterData->unk_04) {
    case 3:
        bpc = 0x20;
        break;
    case 4:
        bpc = 0x40;
        break;
    default:
        bpc = 0x20;
        break;
    }
    charBytes = bpc;
    MI_CpuFillFast(charSlots[0], 0xffffffff, bytes);
    MI_CpuFillFast(charSlots[1], 0xffffffff, bytes);
    MI_CpuFillFast(slotChars, 0xffffffff, sizeof(slotChars));
    if (characterData != 0) {
        unk_11 = 1;
        NNS_G2dGetUnpackedCharacterPosInfo(fileData, &posInfo);
        DC_FlushRange(characterData->unk_14, characterData->unk_02 * characterData->unk_00 * charBytes);
        return TRUE;
    }
    return FALSE;
}

BOOL MapCharacters::loadFromMemory(void* data) {
    if (fileData != 0) {
        return FALSE;
    }
    fileData = (u8*)data;
    NNS_G2dGetUnpackedBGCharacterData(fileData, &characterData);
    delete[] charSlots[0];
    delete[] charSlots[1];
    charSlots[0] = new u16[0x400];
    charSlots[1] = new u16[0x400];
    MI_CpuFillFast(charSlots[0], 0xffffffff, 0x800);
    MI_CpuFillFast(charSlots[1], 0xffffffff, 0x800);
    MI_CpuFillFast(slotChars, 0xffffffff, sizeof(slotChars));
    charSlots[0][0] = 0;
    charSlots[1][0] = 0;
    charCount = 0x400;
    int bpc;
    switch (characterData->unk_04) {
    case 3:
        bpc = 0x20;
        break;
    case 4:
        bpc = 0x40;
        break;
    default:
        bpc = 0x20;
        break;
    }
    charBytes = bpc;
    if (characterData != 0) {
        unk_11 = 1;
        NNS_G2dGetUnpackedCharacterPosInfo(fileData, &posInfo);
        DC_FlushRange(data, charBytes << 10);
        return TRUE;
    }
    return FALSE;
}

RefPtr<Resource<MapNames> > MapCharTable::create(const NameId<MapNames>& name, BOOL) {
    RefPtr<MapCharacters> p = new MapCharacters();
    BOOL ok = p->load(const_cast<NameId<MapNames>&>(name).c_str());
    p->loading = 0;
    if (ok) {
        MapCharacters* o = p.ptr;
        o->loaded = 1;
        o->onLoaded();
    }
    return p.ptr;
}

void MapCharacters::freeFileData() {
    if (fileData != 0) {
        delete[] fileData;
        delete[] charSlots[0];
        delete[] charSlots[1];
        charSlots[0] = 0;
        charSlots[1] = 0;
        fileData = 0;
        characterData = 0;
        posInfo = 0;
        charCount = 0;
    }
}

void MapCharacters::setCharSlot(int engine, int charIndex, int slot) {
    charSlots[engine][charIndex] = slot;
    slotChars[engine][slot] = charIndex;
}

void MapCharacters::freeSlot(int engine, int slot) {
    u16 slotChar = slotChars[engine][slot];
    if (slotChar != 0xffff) {
        charSlots[engine][slotChar] = 0xffff;
        slotChars[engine][slot] = 0xffff;
    }
}

void MapCharacters::onLoaded() {}
void MapCharacters::onLastUser() {}
void MapCharacters::onFirstUser() {}

