// 0x0207185c..0x02071d9c (.text), 0x020e0194..0x020e02d0 (.data): one translation unit, Thumb.
//
// MapCharacters (src/unk_02071cc4.h), the objects of the table MapCharTable (tag MapNames): characters loaded by
// name, and their loader MapCharTable::create. The graphics manager makes its font from the characters built into
// the program (func_0207197c) and keeps which character is in which slot (func_02071868, func_02071898). Its base is
// src/unk_02054d08.cpp's FileResource for this tag, whose copies src/unk_02070d3c.cpp has. The object's functions
// come in the reverse of their order here, then the thunks.
// Names are placeholders: an address, a vtable slot or an offset, nothing about what a thing is for.
// The header's add makes two -1 temporaries this object does not have (see src/unk_020069b8.h).
// REVISIT: as in src/unk_02070d3c.cpp, what kept them out of this object is not known.
#define UNK_020069B8_NO_FUNC_02044DB4
#include <nitro.h>
#include <string.h>

#include "unk_02046e5c.h"
#include "unk_020dd150.h"
#include "unk_020f5720.h"
#include "unk_020ffbe0.h"

extern "C" BOOL NNS_G2dGetUnpackedBGCharacterData(void* file, Unk_02071cc4_18** data);
extern "C" BOOL NNS_G2dGetUnpackedCharacterPosInfo(void* file, void** info);
extern "C" const char* textTableGetLanguageCode(TextTable* p);

// The tables' objects' destructor (declared in src/unk_02046e5c.h).
template <class Tag>
inline Resource<Tag>::~Resource() {}

template <class Tag>
void FileResource<Tag>::vf0() {}

template <class Tag>
BOOL FileResource<Tag>::poll() { return TRUE; }

template <class Tag>
BOOL FileResource<Tag>::isLoading() { return loading; }

MapCharacters::MapCharacters() : unk_11(0), unk_14(0), unk_18(0), unk_1C(0), unk_1028(0), unk_102C(0) {
    unk_20[0] = 0;
    unk_20[1] = 0;
}

MapCharacters::~MapCharacters() {
    freeFileData();
}

BOOL MapCharacters::load(const char* name) {
    char path[300];
    // REVISIT: through pointers only so that strcpy stays a call (with the literal it is expanded inline), as in
    // src/unk_02070d3c.cpp; the original may have had the directories elsewhere.
    const char* const dir = "graphics/2dmaps/";
    strcpy(path, dir);
    strcat(path, textTableGetLanguageCode(textTable));
    strcat(path, "/");
    strcat(path, name);
    strcat(path, ".ncgr");
    if (!fileSystem->exists(path)) {
        const char* const common = "graphics/2dmaps/common/";
        strcpy(path, common);
        strcat(path, name);
        strcat(path, ".ncgr");
    }
    FileStream* f = fileSystem->open(path, 1);
    if (f->isOpen()) {
        s32 size = f->getSize();
        unk_14 = new u8[size];
        f->read(unk_14, size);
        delete f;
        NNS_G2dGetUnpackedBGCharacterData(unk_14, &unk_18);
    } else {
        delete f;
        return FALSE;
    }
    u32 n = unk_18->unk_02 * unk_18->unk_00;
    u32 bytes = n * 2;
    if (bytes & 3) {
        n++;
        bytes += 2;
    }
    delete[] unk_20[0];
    delete[] unk_20[1];
    unk_20[0] = new u16[n];
    unk_20[1] = new u16[n];
    unk_1028 = n;
    int bpc;
    switch (unk_18->unk_04) {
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
    unk_102C = bpc;
    MI_CpuFillFast(unk_20[0], 0xffffffff, bytes);
    MI_CpuFillFast(unk_20[1], 0xffffffff, bytes);
    MI_CpuFillFast(unk_28, 0xffffffff, sizeof(unk_28));
    if (unk_18 != 0) {
        unk_11 = 1;
        NNS_G2dGetUnpackedCharacterPosInfo(unk_14, &unk_1C);
        DC_FlushRange(unk_18->unk_14, unk_18->unk_02 * unk_18->unk_00 * unk_102C);
        return TRUE;
    }
    return FALSE;
}

BOOL MapCharacters::loadFromMemory(void* data) {
    if (unk_14 != 0) {
        return FALSE;
    }
    unk_14 = (u8*)data;
    NNS_G2dGetUnpackedBGCharacterData(unk_14, &unk_18);
    delete[] unk_20[0];
    delete[] unk_20[1];
    unk_20[0] = new u16[0x400];
    unk_20[1] = new u16[0x400];
    MI_CpuFillFast(unk_20[0], 0xffffffff, 0x800);
    MI_CpuFillFast(unk_20[1], 0xffffffff, 0x800);
    MI_CpuFillFast(unk_28, 0xffffffff, sizeof(unk_28));
    unk_20[0][0] = 0;
    unk_20[1][0] = 0;
    unk_1028 = 0x400;
    int bpc;
    switch (unk_18->unk_04) {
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
    unk_102C = bpc;
    if (unk_18 != 0) {
        unk_11 = 1;
        NNS_G2dGetUnpackedCharacterPosInfo(unk_14, &unk_1C);
        DC_FlushRange(data, unk_102C << 10);
        return TRUE;
    }
    return FALSE;
}

RefPtr<Resource<MapNames> > MapCharTable::create(const NameId<MapNames>& k, BOOL) {
    RefPtr<MapCharacters> p = new MapCharacters();
    BOOL ok = p->load(const_cast<NameId<MapNames>&>(k).c_str());
    p->loading = 0;
    if (ok) {
        MapCharacters* o = p.ptr;
        o->loaded = 1;
        o->onLoaded();
    }
    return p.ptr;
}

void MapCharacters::freeFileData() {
    if (unk_14 != 0) {
        delete[] unk_14;
        delete[] unk_20[0];
        delete[] unk_20[1];
        unk_20[0] = 0;
        unk_20[1] = 0;
        unk_14 = 0;
        unk_18 = 0;
        unk_1C = 0;
        unk_1028 = 0;
    }
}

void MapCharacters::func_02071898(int s, int a, int b) {
    unk_20[s][a] = b;
    unk_28[s][b] = a;
}

void MapCharacters::func_02071868(int s, int g) {
    u16 v = unk_28[s][g];
    if (v != 0xffff) {
        unk_20[s][v] = 0xffff;
        unk_28[s][g] = 0xffff;
    }
}

void MapCharacters::onLoaded() {}
void MapCharacters::onLastUser() {}
void MapCharacters::onFirstUser() {}
