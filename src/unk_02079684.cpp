// 0x02079684..0x02079b60 (.text), 0x020e07c0..0x020e09e0 (.data): one translation unit, Thumb.
//
// SpriteAnimBank, the objects of the table SpriteAnimTable (tag SpriteNames): a 2D sprite animation bank loaded by name
// from "graphics/2dsprites/<language>/<name>.nanr", or "graphics/2dsprites/common/<name>.nanr" when the first does
// not exist (unk_18 the file, unk_14 its unpacked bank), and its loader SpriteAnimTable::create. Its base is
// src/unk_02054d08.cpp's FileResource for this tag; this is the tag's first object, so it holds the bases'
// copies (as src/unk_02055e14.cpp for its tag). The object's functions come in the reverse of their order here,
// then the copies and the thunks.
// Names are placeholders: an address, a vtable slot or an offset, nothing about what a thing is for.
#include <nitro.h>
#include <string.h>

#include "unk_02046e5c.h"
#include "unk_020dd150.h"
#include "unk_020f5720.h"
#include "unk_020ffbe0.h"

extern "C" {
const char* textTableGetLanguageCode(TextTable* p);
void NNS_G2dGetUnpackedAnimBank(void* data, void** bank);
}

// EVIDENCE: load reads "graphics/2dsprites/<language>/<name>.nanr" (NNS_G2dGetUnpackedAnimBank). Was Unk_020e0878.
struct SpriteAnimBank : FileResource<SpriteNames> {
    void* unk_14;
    u8* unk_18;

    SpriteAnimBank() : unk_14(0), unk_18(0) {}
    virtual ~SpriteAnimBank();
    virtual void onFirstUser();
    virtual void onLastUser();
    virtual void onLoaded();
    virtual BOOL load(const char* name);
    virtual void freeFileData();
};

// The tables' objects' destructor (declared in src/unk_02046e5c.h).
template <class Tag>
inline Resource<Tag>::~Resource() {}

template <class Tag>
void FileResource<Tag>::vf0() {}

template <class Tag>
BOOL FileResource<Tag>::poll() { return TRUE; }

template <class Tag>
BOOL FileResource<Tag>::isLoading() { return loading; }

SpriteAnimBank::~SpriteAnimBank() { freeFileData(); }

BOOL SpriteAnimBank::load(const char* name) {
    char path[304];
    // REVISIT: through a pointer only so that strcpy stays a call (with the literal it is expanded inline), as in
    // src/unk_02055e14.cpp; the original may have had the directories elsewhere.
    const char* const dir = "graphics/2dsprites/";
    strcpy(path, dir);
    strcat(path, textTableGetLanguageCode(textTable));
    strcat(path, "/");
    strcat(path, name);
    strcat(path, ".nanr");
    if (!fileSystem->exists(path)) {
        const char* const common = "graphics/2dsprites/common/";
        strcpy(path, common);
        strcat(path, name);
        strcat(path, ".nanr");
    }
    FileStream* f = fileSystem->open(path, 1);
    if (f->isOpen()) {
        s32 size = f->getSize();
        unk_18 = new u8[size];
        f->read(unk_18, size);
        delete f;
        NNS_G2dGetUnpackedAnimBank(unk_18, &unk_14);
    } else {
        delete f;
        return FALSE;
    }
    return TRUE;
}

RefPtr<Resource<SpriteNames> > SpriteAnimTable::create(const NameId<SpriteNames>& k, BOOL) {
    RefPtr<SpriteAnimBank> p = new SpriteAnimBank();
    BOOL ok = p->load(const_cast<NameId<SpriteNames>&>(k).c_str());
    p->loading = 0;
    if (ok) {
        SpriteAnimBank* o = p.ptr;
        o->loaded = 1;
        o->onLoaded();
    }
    return p.ptr;
}

void SpriteAnimBank::freeFileData() {
    unk_14 = 0;
    if (unk_18 != 0) {
        delete[] unk_18;
        unk_18 = 0;
    }
}

void SpriteAnimBank::onLoaded() {}
void SpriteAnimBank::onLastUser() {}
void SpriteAnimBank::onFirstUser() {}
