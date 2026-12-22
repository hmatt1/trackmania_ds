// 0x02079b60..0x02079e90 (.text), 0x020e09e0..0x020e0b20 (.data): one translation unit, Thumb.
//
// SpriteCellBank, the objects of the table SpriteCellTable (tag SpriteNames): a 2D cell bank loaded by name from
// "graphics/2dsprites/<language>/<name>.ncer", or "graphics/2dsprites/common/<name>.ncer" when the first does not
// exist, and its loader SpriteCellTable::create. Its base is src/resources/model_resource.cpp's FileResource for this tag (the bases'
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
void NNS_G2dGetUnpackedCellBank(void* data, void** bank);
}

// EVIDENCE: load reads "graphics/2dsprites/<language>/<name>.ncer" (NNS_G2dGetUnpackedCellBank). Was Unk_020e0a98.
struct SpriteCellBank : FileResource<SpriteNames> {
    u32 transferTiles;  // EVIDENCE: the bank's VRAM transfer data's szByteMax >> 5 (32-byte tiles; 0 without one): the sprite context's allocVram reserves that many (objVramAlloc). Was unk_14.
    void* cellBank;  // EVIDENCE: NNS_G2dGetUnpackedCellBank(fileData, &cellBank) sets it; freeFileData clears it. Was unk_18.
    u8* fileData;  // EVIDENCE: the .ncer file load reads; freeFileData delete[]s it. Was unk_1C.

    SpriteCellBank() : cellBank(0), fileData(0) {}
    virtual ~SpriteCellBank();
    virtual void onFirstUser();
    virtual void onLastUser();
    virtual void onLoaded();
    virtual BOOL load(const char* name_);
    virtual void freeFileData();
};

// REVISIT: the ROM materializes this test as 0/1 before it reads the size, as an inline BOOL function gives; probably
// a NitroSystem inline for the cell bank's VRAM transfer data (name not checked), written here from the code.
static inline BOOL cellBankHasVram(void* bank) { return ((u32**)bank)[3] != 0; }  // Was Unk_cellBankHasVram.

// The tables' objects' destructor (declared in src/graphics/graphics_manager.h).
template <class Tag>
inline Resource<Tag>::~Resource() {}

template <class Tag>
void FileResource<Tag>::vf0() {}

template <class Tag>
BOOL FileResource<Tag>::poll() { return TRUE; }

template <class Tag>
BOOL FileResource<Tag>::isLoading() { return loading; }

SpriteCellBank::~SpriteCellBank() { freeFileData(); }

BOOL SpriteCellBank::load(const char* name_) {
    char path[304];
    // REVISIT: through a pointer only so that strcpy stays a call (with the literal it is expanded inline), as in
    // src/resources/sprite_anim_bank.cpp; the original may have had the directories elsewhere.
    const char* const dir = "graphics/2dsprites/";
    strcpy(path, dir);
    strcat(path, textTableGetLanguageCode(textTable));
    strcat(path, "/");
    strcat(path, name_);
    strcat(path, ".ncer");
    if (!fileSystem->exists(path)) {
        const char* const common = "graphics/2dsprites/common/";
        strcpy(path, common);
        strcat(path, name_);
        strcat(path, ".ncer");
    }
    FileStream* file = fileSystem->open(path, 1);
    if (file->isOpen()) {
        s32 size = file->getSize();
        fileData = new u8[size];
        file->read(fileData, size);
        delete file;
        NNS_G2dGetUnpackedCellBank(fileData, &cellBank);
        transferTiles = (cellBankHasVram(cellBank) ? *((u32**)cellBank)[3] : 0) >> 5;
    } else {
        delete file;
        return FALSE;
    }
    return TRUE;
}

RefPtr<Resource<SpriteNames> > SpriteCellTable::create(const NameId<SpriteNames>& name, BOOL) {
    RefPtr<SpriteCellBank> p = new SpriteCellBank();
    BOOL ok = p->load(const_cast<NameId<SpriteNames>&>(name).c_str());
    p->loading = 0;
    if (ok) {
        SpriteCellBank* o = p.ptr;
        o->loaded = 1;
        o->onLoaded();
    }
    return p.ptr;
}

void SpriteCellBank::freeFileData() {
    cellBank = 0;
    if (fileData != 0) {
        delete[] fileData;
        fileData = 0;
    }
}

void SpriteCellBank::onLoaded() {}
void SpriteCellBank::onLastUser() {}
void SpriteCellBank::onFirstUser() {}

