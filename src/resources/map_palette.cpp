// 0x02070d3c..0x0207139c (.text), 0x020dfe40..0x020e005c (.data): one translation unit, Thumb.
//
// MapPalette (src/resources/map_palette.h), the objects of the table MapPaletteTable (tag MapNames): a palette loaded by
// name, and its loader MapPaletteTable::create. The graphics manager also makes one for the palette built into the
// program (func_02070f2c). Its base is src/resources/model_resource.cpp's FileResource for this tag; this is the first object
// of that tag, so the bases' copies come from here. The object's functions come in the reverse of their order here,
// then the copies (the bases' functions) and the thunks.
// Names still in placeholder form (an address, a vtable slot or an offset) say nothing about what a thing is for.
// The header's add makes two -1 temporaries this object does not have (see src/resources/name_table.h).
// REVISIT: what in the original kept them out of this object (src/resources/animation.cpp, the same shape, has none
// without the macro) is not known.
#define UNK_020069B8_NO_FUNC_02044DB4
#include <nitro.h>
#include <string.h>

#include "graphics_manager.h"
#include "file_stream.h"
#include "file_system.h"
#include "menus/text_table.h"

extern "C" BOOL NNS_G2dGetUnpackedPaletteData(void* file, PaletteDataView** data);
extern "C" BOOL NNS_G2dGetUnpackedPaletteCompressInfo(void* file, void** info);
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

MapPalette::MapPalette() : unk_11(0), fileData(0), paletteData(0), compressInfo(0), usedPalettes(0) {}

MapPalette::~MapPalette() {
    freeFileData();
}

inline BOOL MapPalette::func_init() {
    usedPalettes = 16;
    int i = 0xff;
    const u16* colors = paletteData->pRawData;
    while (usedPalettes != 0) {
        int n = 0;
        for (int j = 0; j < 15; j++) {
            if (colors[i] == 0) {
                n++;
            }
            i--;
        }
        i--;
        if (n != 15) {
            break;
        }
        usedPalettes--;
    }
    MI_CpuFillFast(paletteSlots, 0xffffffff, sizeof(paletteSlots));
    if (paletteData != 0) {
        unk_11 = 1;
        NNS_G2dGetUnpackedPaletteCompressInfo(fileData, &compressInfo);
        return TRUE;
    }
    return FALSE;
}

BOOL MapPalette::load(const char* name_) {
    char path[300];
    // REVISIT: through pointers only so that strcpy stays a call (with the literal it is expanded inline), as in
    // src/resources/animation.cpp; the original may have had the directories elsewhere.
    const char* const dir = "graphics/2dmaps/";
    strcpy(path, dir);
    strcat(path, textTableGetLanguageCode(textTable));
    strcat(path, "/");
    strcat(path, name_);
    strcat(path, ".nclr");
    if (!fileSystem->exists(path)) {
        const char* const common = "graphics/2dmaps/common/";
        strcpy(path, common);
        strcat(path, name_);
        strcat(path, ".nclr");
    }
    FileStream* file = fileSystem->open(path, 1);
    if (file->isOpen()) {
        s32 size = file->getSize();
        fileData = new u8[size];
        file->read(fileData, size);
        delete file;
        NNS_G2dGetUnpackedPaletteData(fileData, &paletteData);
    } else {
        delete file;
        return FALSE;
    }
    return func_init();
}

BOOL MapPalette::loadFromMemory(u32 data) {
    fileData = (u8*)data;
    NNS_G2dGetUnpackedPaletteData(fileData, &paletteData);
    return func_init();
}

RefPtr<Resource<MapNames> > MapPaletteTable::create(const NameId<MapNames>& name, BOOL) {
    RefPtr<MapPalette> p = new MapPalette();
    BOOL ok = p->load(const_cast<NameId<MapNames>&>(name).c_str());
    p->loading = 0;
    if (ok) {
        MapPalette* o = p.ptr;
        o->loaded = 1;
        o->onLoaded();
    }
    return p.ptr;
}

void MapPalette::freeFileData() {
    if (fileData != 0) {
        delete[] fileData;
        fileData = 0;
        paletteData = 0;
        compressInfo = 0;
    }
}

void MapPalette::onLoaded() {}
void MapPalette::onLastUser() {}
void MapPalette::onFirstUser() {}

