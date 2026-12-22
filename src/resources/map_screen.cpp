// 0x0207139c..0x0207185c (.text), 0x020e005c..0x020e0194 (.data): one translation unit, Thumb.
//
// MapScreen (src/resources/map_screen.h), the objects of the table MapScreenTable (tag MapNames): a screen loaded by
// name (the file's "SCRN" block, or its "ESCR" block when the screen has more than 0x400 tiles), and its loader
// MapScreenTable::create. The graphics manager makes an empty one (func_020714c8). Its base is src/resources/model_resource.cpp's
// FileResource for this tag, whose copies src/resources/map_palette.cpp has. The object's functions come in the reverse of
// their order here, then the thunks.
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

extern "C" const char* textTableGetLanguageCode(TextTable* self);

// A NitroSystem file's header and blocks, the parts used.
// EVIDENCE: a view of a NitroSystem file's header (headerSize, dataBlocks). Was Unk_0207139c_File.
struct NnsFileHeaderView {
    u32 unk_00;
    u16 unk_04;
    u16 unk_06;
    u32 unk_08;
    u16 headerSize;  // EVIDENCE: the header's size: the blocks start there (NitroSystem's headerSize). Was unk_0C.
    u16 dataBlocks;  // EVIDENCE: the number of blocks the search walks (NitroSystem's dataBlocks). Was unk_0E.
};

// EVIDENCE: the "SCRN"/"ESCR" block the search finds (kind, size, width/height in tiles, entries). Was Unk_0207139c_Blk.
struct ScreenBlock {
    u32 kind;  // EVIDENCE: compared with "SCRN" (0x4e524353) and "ESCR" (0x52435345). Was unk_00.
    u32 size;  // EVIDENCE: the step to the next block. Was unk_04.
    s32 widthTiles;  // EVIDENCE: the screen's width in tiles (screenData.width = it << 3). Was unk_08.
    s32 heightTiles;  // EVIDENCE: its height in tiles (screenData.height = it << 3). Was unk_0C.
    u32 unk_10[2];
    u8 entries[1];  // EVIDENCE: the screen entries (screenData.entries). Was unk_18.
};

// The tables' objects' destructor (declared in src/graphics/graphics_manager.h).
template <class Tag>
inline Resource<Tag>::~Resource() {}

template <class Tag>
void FileResource<Tag>::vf0() {}

template <class Tag>
BOOL FileResource<Tag>::poll() { return TRUE; }

template <class Tag>
BOOL FileResource<Tag>::isLoading() { return loading; }

MapScreen::MapScreen() : unk_11(0), fileData(0) {
    MI_CpuClear32(&screenData, sizeof(screenData));
}

MapScreen::~MapScreen() {
    freeFileData();
}

BOOL MapScreen::load(const char* name_) {
    char path[304];
    // REVISIT: through pointers only so that strcpy stays a call (with the literal it is expanded inline), as in
    // src/resources/map_palette.cpp; the original may have had the directories elsewhere.
    const char* const dir = "graphics/2dmaps/";
    strcpy(path, dir);
    strcat(path, textTableGetLanguageCode(textTable));
    strcat(path, "/");
    strcat(path, name_);
    strcat(path, ".nsc");
    if (!fileSystem->exists(path)) {
        const char* const common = "graphics/2dmaps/common/";
        strcpy(path, common);
        strcat(path, name_);
        strcat(path, ".nsc");
    }
    FileStream* stream = fileSystem->open(path, 1);
    if (stream->isOpen()) {
        s32 size = stream->getSize();
        fileData = new u8[size];
        stream->read(fileData, size);
        delete stream;
        NnsFileHeaderView* file = (NnsFileHeaderView*)fileData;
        ScreenBlock* block;
        u16 i = 0;
        BOOL scrn = FALSE;
        BOOL escr = FALSE;
        block = (ScreenBlock*)((u8*)file + file->headerSize);
        for (; i < file->dataBlocks; i++) {
            if (block->kind == 0x4e524353) {
                scrn = TRUE;
                break;
            }
            block = (ScreenBlock*)((u8*)block + block->size);
        }
        if (scrn) {
            s32 w = block->widthTiles;
            s32 h = block->heightTiles;
            screenData.byteSize = w * h * 2;
            screenData.width = w << 3;
            screenData.height = h << 3;
            screenData.wordEntries = 0;
            screenData.unk_10 = 0;
            screenData.unk_14 = 0;
            screenData.unk_18 = 0x3ff;
            screenData.entries = block->entries;
        }
        if ((u32)(screenData.width * screenData.height) >> 6 > 0x400) {
            i = 0;
            block = (ScreenBlock*)((u8*)file + file->headerSize);
            for (; i < file->dataBlocks; i++) {
                if (block->kind == 0x52435345) {
                    escr = TRUE;
                    break;
                }
                block = (ScreenBlock*)((u8*)block + block->size);
            }
            if (escr) {
                s32 w = block->widthTiles;
                s32 h = block->heightTiles;
                screenData.byteSize = w * h * 4;
                screenData.width = w << 3;
                screenData.height = h << 3;
                screenData.wordEntries = 1;
                screenData.unk_10 = 0;
                screenData.unk_14 = 0;
                screenData.unk_18 = 0x3ff;
                screenData.entries = block->entries;
            }
        }
        if (!scrn && !escr) {
            return FALSE;
        }
    } else {
        delete stream;
        return FALSE;
    }
    unk_11 = 1;
    return TRUE;
}

BOOL MapScreen::createBlank(int w, int h) {
    u32 size = w * h * 2;
    fileData = new u8[size];
    if (fileData != 0) {
        MI_CpuClearFast(fileData, size);
        screenData.byteSize = size;
        screenData.width = w << 3;
        screenData.height = h << 3;
        screenData.wordEntries = 0;
        screenData.unk_10 = 0;
        screenData.unk_14 = 0;
        screenData.unk_18 = 0x3ff;
        screenData.entries = fileData;
        unk_11 = 1;
        return TRUE;
    }
    return FALSE;
}

RefPtr<Resource<MapNames> > MapScreenTable::create(const NameId<MapNames>& name, BOOL) {
    RefPtr<MapScreen> p = new MapScreen();
    BOOL ok = p->load(const_cast<NameId<MapNames>&>(name).c_str());
    p->loading = 0;
    if (ok) {
        MapScreen* o = p.ptr;
        o->loaded = 1;
        o->onLoaded();
    }
    return p.ptr;
}

void MapScreen::freeFileData() {
    if (fileData != 0) {
        delete[] fileData;
        fileData = 0;
        MI_CpuClear32(&screenData, sizeof(screenData));
    }
}

void MapScreen::onLoaded() {}
void MapScreen::onLastUser() {}
void MapScreen::onFirstUser() {}

