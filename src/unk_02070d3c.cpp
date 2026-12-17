// 0x02070d3c..0x0207139c (.text), 0x020dfe40..0x020e005c (.data): one translation unit, Thumb.
//
// MapPalette (src/unk_020711d4.h), the objects of the table MapPaletteTable (tag MapNames): a palette loaded by
// name, and its loader MapPaletteTable::create. The graphics manager also makes one for the palette built into the
// program (func_02070f2c). Its base is src/unk_02054d08.cpp's FileResource for this tag; this is the first object
// of that tag, so the bases' copies come from here. The object's functions come in the reverse of their order here,
// then the copies (the bases' functions) and the thunks.
// Names are placeholders: an address, a vtable slot or an offset, nothing about what a thing is for.
// The header's add makes two -1 temporaries this object does not have (see src/unk_020069b8.h).
// REVISIT: what in the original kept them out of this object (src/unk_02055e14.cpp, the same shape, has none
// without the macro) is not known.
#define UNK_020069B8_NO_FUNC_02044DB4
#include <nitro.h>
#include <string.h>

#include "unk_02046e5c.h"
#include "unk_020dd150.h"
#include "unk_020f5720.h"
#include "unk_020ffbe0.h"

extern "C" BOOL NNS_G2dGetUnpackedPaletteData(void* file, Unk_0204701c_Data** data);
extern "C" BOOL NNS_G2dGetUnpackedPaletteCompressInfo(void* file, void** info);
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

MapPalette::MapPalette() : unk_11(0), unk_14(0), unk_18(0), unk_1C(0), unk_20(0) {}

MapPalette::~MapPalette() {
    freeFileData();
}

inline BOOL MapPalette::func_init() {
    unk_20 = 16;
    int i = 0xff;
    const u16* c = unk_18->unk_0C;
    while (unk_20 != 0) {
        int n = 0;
        for (int j = 0; j < 15; j++) {
            if (c[i] == 0) {
                n++;
            }
            i--;
        }
        i--;
        if (n != 15) {
            break;
        }
        unk_20--;
    }
    MI_CpuFillFast(unk_24, 0xffffffff, sizeof(unk_24));
    if (unk_18 != 0) {
        unk_11 = 1;
        NNS_G2dGetUnpackedPaletteCompressInfo(unk_14, &unk_1C);
        return TRUE;
    }
    return FALSE;
}

BOOL MapPalette::load(const char* name) {
    char path[300];
    // REVISIT: through pointers only so that strcpy stays a call (with the literal it is expanded inline), as in
    // src/unk_02055e14.cpp; the original may have had the directories elsewhere.
    const char* const dir = "graphics/2dmaps/";
    strcpy(path, dir);
    strcat(path, textTableGetLanguageCode(textTable));
    strcat(path, "/");
    strcat(path, name);
    strcat(path, ".nclr");
    if (!fileSystem->exists(path)) {
        const char* const common = "graphics/2dmaps/common/";
        strcpy(path, common);
        strcat(path, name);
        strcat(path, ".nclr");
    }
    FileStream* f = fileSystem->open(path, 1);
    if (f->isOpen()) {
        s32 size = f->getSize();
        unk_14 = new u8[size];
        f->read(unk_14, size);
        delete f;
        NNS_G2dGetUnpackedPaletteData(unk_14, &unk_18);
    } else {
        delete f;
        return FALSE;
    }
    return func_init();
}

BOOL MapPalette::loadFromMemory(u32 data) {
    unk_14 = (u8*)data;
    NNS_G2dGetUnpackedPaletteData(unk_14, &unk_18);
    return func_init();
}

RefPtr<Resource<MapNames> > MapPaletteTable::create(const NameId<MapNames>& k, BOOL) {
    RefPtr<MapPalette> p = new MapPalette();
    BOOL ok = p->load(const_cast<NameId<MapNames>&>(k).c_str());
    p->loading = 0;
    if (ok) {
        MapPalette* o = p.ptr;
        o->loaded = 1;
        o->onLoaded();
    }
    return p.ptr;
}

void MapPalette::freeFileData() {
    if (unk_14 != 0) {
        delete[] unk_14;
        unk_14 = 0;
        unk_18 = 0;
        unk_1C = 0;
    }
}

void MapPalette::onLoaded() {}
void MapPalette::onLastUser() {}
void MapPalette::onFirstUser() {}
