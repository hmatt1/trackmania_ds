// 0x02079684..0x02079b60 (.text), 0x020e07c0..0x020e09e0 (.data): one translation unit, Thumb.
//
// SpriteAnimBank, the objects of the table SpriteAnimTable (tag SpriteNames): a 2D sprite animation bank loaded by name
// from "graphics/2dsprites/<language>/<name>.nanr", or "graphics/2dsprites/common/<name>.nanr" when the first does
// not exist (fileData the file, animBank its unpacked bank), and its loader SpriteAnimTable::create. Its base is
// src/resources/model_resource.cpp's FileResource for this tag; this is the tag's first object, so it holds the bases'
// copies (as src/resources/animation.cpp for its tag). The object's functions come in the reverse of their order here,
// then the copies and the thunks.
// Names still in placeholder form (an address, a vtable slot or an offset) say nothing about what a thing is for.
#include <nitro.h>
#include <string.h>

#include "graphics_manager.h"
#include "file_stream.h"
#include "file_system.h"
#include "menus/text_table.h"

extern "C" {
const char* textTableGetLanguageCode(TextTable* self);
void NNS_G2dGetUnpackedAnimBank(void* data, void** bank);
}

// EVIDENCE: load reads "graphics/2dsprites/<language>/<name>.nanr" (NNS_G2dGetUnpackedAnimBank). Was Unk_020e0878.
struct SpriteAnimBank : FileResource<SpriteNames> {
    void* animBank;  // EVIDENCE: NNS_G2dGetUnpackedAnimBank(fileData, &animBank) sets it; freeFileData clears it. Was unk_14.
    u8* fileData;  // EVIDENCE: the .nanr file load reads; freeFileData delete[]s it. Was unk_18.

    SpriteAnimBank() : animBank(0), fileData(0) {}
    virtual ~SpriteAnimBank();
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

SpriteAnimBank::~SpriteAnimBank() { freeFileData(); }

BOOL SpriteAnimBank::load(const char* name_) {
    char path[304];
    // REVISIT: through a pointer only so that strcpy stays a call (with the literal it is expanded inline), as in
    // src/resources/animation.cpp; the original may have had the directories elsewhere.
    const char* const dir = "graphics/2dsprites/";
    strcpy(path, dir);
    strcat(path, textTableGetLanguageCode(textTable));
    strcat(path, "/");
    strcat(path, name_);
    strcat(path, ".nanr");
    if (!fileSystem->exists(path)) {
        const char* const common = "graphics/2dsprites/common/";
        strcpy(path, common);
        strcat(path, name_);
        strcat(path, ".nanr");
    }
    FileStream* file = fileSystem->open(path, 1);
    if (file->isOpen()) {
        s32 size = file->getSize();
        fileData = new u8[size];
        file->read(fileData, size);
        delete file;
        NNS_G2dGetUnpackedAnimBank(fileData, &animBank);
    } else {
        delete file;
        return FALSE;
    }
    return TRUE;
}

RefPtr<Resource<SpriteNames> > SpriteAnimTable::create(const NameId<SpriteNames>& name, BOOL) {
    RefPtr<SpriteAnimBank> p = new SpriteAnimBank();
    BOOL ok = p->load(const_cast<NameId<SpriteNames>&>(name).c_str());
    p->loading = 0;
    if (ok) {
        SpriteAnimBank* o = p.ptr;
        o->loaded = 1;
        o->onLoaded();
    }
    return p.ptr;
}

void SpriteAnimBank::freeFileData() {
    animBank = 0;
    if (fileData != 0) {
        delete[] fileData;
        fileData = 0;
    }
}

void SpriteAnimBank::onLoaded() {}
void SpriteAnimBank::onLastUser() {}
void SpriteAnimBank::onFirstUser() {}

