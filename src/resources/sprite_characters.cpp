// 0x02079e90..0x0207a1a4 (.text), 0x020e0b20..0x020e0bcc (.data): one translation unit, Thumb.
//
// SpriteCharacters, the objects of the table SpriteCharTable (tag SpriteNames): 2D character data loaded by name from
// "graphics/2dsprites/<language>/<name>.ncgr", or "graphics/2dsprites/common/<name>.ncgr" when the first does not
// exist, and its loader SpriteCharTable::create. Its base is src/resources/model_resource.cpp's FileResource for this tag (the bases'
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
void NNS_G2dGetUnpackedBGCharacterData(void* data, void** chr);
}

// EVIDENCE: load reads "graphics/2dsprites/<language>/<name>.ncgr" (NNS_G2dGetUnpackedBGCharacterData).
//   Was Unk_020e0b44.
struct SpriteCharacters : FileResource<SpriteNames> {
    void* characterData;  // EVIDENCE: NNS_G2dGetUnpackedBGCharacterData(fileData, &characterData) sets it; freeFileData clears it. Was unk_14.
    u8* fileData;  // EVIDENCE: the .ncgr file load reads; freeFileData delete[]s it. Was unk_18.

    SpriteCharacters() : characterData(0), fileData(0) {}
    virtual ~SpriteCharacters();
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

SpriteCharacters::~SpriteCharacters() { freeFileData(); }

BOOL SpriteCharacters::load(const char* name_) {
    char path[304];
    // REVISIT: through a pointer only so that strcpy stays a call (with the literal it is expanded inline), as in
    // src/resources/sprite_anim_bank.cpp; the original may have had the directories elsewhere.
    const char* const dir = "graphics/2dsprites/";
    strcpy(path, dir);
    strcat(path, textTableGetLanguageCode(textTable));
    strcat(path, "/");
    strcat(path, name_);
    strcat(path, ".ncgr");
    if (!fileSystem->exists(path)) {
        const char* const common = "graphics/2dsprites/common/";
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
    return TRUE;
}

RefPtr<Resource<SpriteNames> > SpriteCharTable::create(const NameId<SpriteNames>& name, BOOL) {
    RefPtr<SpriteCharacters> p = new SpriteCharacters();
    BOOL ok = p->load(const_cast<NameId<SpriteNames>&>(name).c_str());
    p->loading = 0;
    if (ok) {
        SpriteCharacters* o = p.ptr;
        o->loaded = 1;
        o->onLoaded();
    }
    return p.ptr;
}

void SpriteCharacters::freeFileData() {
    characterData = 0;
    if (fileData != 0) {
        delete[] fileData;
        fileData = 0;
    }
}

void SpriteCharacters::onLoaded() {}
void SpriteCharacters::onLastUser() {}
void SpriteCharacters::onFirstUser() {}

