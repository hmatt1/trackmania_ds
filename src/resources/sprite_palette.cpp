// 0x0207a1a4..0x0207a4c0 (.text), 0x020e0bcc..0x020e0c80 (.data): one translation unit, Thumb.
//
// SpritePalette, the objects of the table SpritePaletteTable (tag SpriteNames): a 2D palette loaded by name from
// "graphics/2dsprites/<language>/<name>.nclr", or "graphics/2dsprites/common/<name>.nclr" when the first does not
// exist, and its loader SpritePaletteTable::create. Its base is src/resources/model_resource.cpp's FileResource for this tag (the bases'
// copies the ROM keeps are src/resources/sprite_anim_bank.cpp's, the tag's first object). The object's functions come in the
// reverse of their order here, then the thunks.
// Names still in placeholder form (an address, a vtable slot or an offset) say nothing about what a thing is for.
#include <nitro.h>
#include <string.h>

#include "graphics_manager.h"
#include "file_stream.h"
#include "file_system.h"
#include "menus/text_table.h"

extern "C" {
const char* textTableGetLanguageCode(TextTable* self);
void NNS_G2dGetUnpackedPaletteData(void* data, void** pltt);
}

// EVIDENCE: load reads "graphics/2dsprites/<language>/<name>.nclr" (NNS_G2dGetUnpackedPaletteData). Was Unk_020e0bf0.
struct SpritePalette : FileResource<SpriteNames> {
    void* paletteData;  // EVIDENCE: NNS_G2dGetUnpackedPaletteData's palette data out of fileData (load). Was unk_14.
    u8* fileData;  // EVIDENCE: the .nclr file read by load (new u8[size]); freeFileData deletes it. Was unk_18.

    SpritePalette() : paletteData(0), fileData(0) {}
    virtual ~SpritePalette();
    virtual void onFirstUser();
    virtual void onLastUser();
    virtual void onLoaded();
    virtual BOOL load(const char* name_);
    virtual void freeFileData();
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

SpritePalette::~SpritePalette() { freeFileData(); }

BOOL SpritePalette::load(const char* name_) {
    char path[304];
    // REVISIT: through a pointer only so that strcpy stays a call (with the literal it is expanded inline), as in
    // src/resources/sprite_anim_bank.cpp; the original may have had the directories elsewhere.
    const char* const dir = "graphics/2dsprites/";
    strcpy(path, dir);
    strcat(path, textTableGetLanguageCode(textTable));
    strcat(path, "/");
    strcat(path, name_);
    strcat(path, ".nclr");
    if (!fileSystem->exists(path)) {
        const char* const common = "graphics/2dsprites/common/";
        strcpy(path, common);
        strcat(path, name_);
        strcat(path, ".nclr");
    }
    FileStream* file = fileSystem->open(path, 1);
    if (file->isOpen()) {
        u32 size = file->getSize();
        fileData = new u8[size];
        file->read(fileData, size);
        delete file;
        DC_FlushRange(fileData, size);
        NNS_G2dGetUnpackedPaletteData(fileData, &paletteData);
    } else {
        delete file;
        return FALSE;
    }
    return TRUE;
}

RefPtr<Resource<SpriteNames> > SpritePaletteTable::create(const NameId<SpriteNames>& name, BOOL) {
    RefPtr<SpritePalette> p = new SpritePalette();
    BOOL ok = p->load(const_cast<NameId<SpriteNames>&>(name).c_str());
    p->loading = 0;
    if (ok) {
        SpritePalette* o = p.ptr;
        o->loaded = 1;
        o->onLoaded();
    }
    return p.ptr;
}

void SpritePalette::freeFileData() {
    paletteData = 0;
    if (fileData != 0) {
        delete[] fileData;
        fileData = 0;
    }
}

void SpritePalette::onLoaded() {}
void SpritePalette::onLastUser() {}
void SpritePalette::onFirstUser() {}

