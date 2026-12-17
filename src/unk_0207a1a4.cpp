// 0x0207a1a4..0x0207a4c0 (.text), 0x020e0bcc..0x020e0c80 (.data): one translation unit, Thumb.
//
// SpritePalette, the objects of the table SpritePaletteTable (tag SpriteNames): a 2D palette loaded by name from
// "graphics/2dsprites/<language>/<name>.nclr", or "graphics/2dsprites/common/<name>.nclr" when the first does not
// exist, and its loader SpritePaletteTable::create. Its base is src/unk_02054d08.cpp's FileResource for this tag (the bases'
// copies the ROM keeps are src/unk_02079684.cpp's, the tag's first object). The object's functions come in the
// reverse of their order here, then the thunks.
// Names are placeholders: an address, a vtable slot or an offset, nothing about what a thing is for.
#include <nitro.h>
#include <string.h>

#include "unk_02046e5c.h"
#include "unk_020dd150.h"
#include "unk_020f5720.h"
#include "unk_020ffbe0.h"

extern "C" {
const char* textTableGetLanguageCode(TextTable* p);
void NNS_G2dGetUnpackedPaletteData(void* data, void** pltt);
}

// EVIDENCE: load reads "graphics/2dsprites/<language>/<name>.nclr" (NNS_G2dGetUnpackedPaletteData). Was Unk_020e0bf0.
struct SpritePalette : FileResource<SpriteNames> {
    void* unk_14;
    u8* unk_18;

    SpritePalette() : unk_14(0), unk_18(0) {}
    virtual ~SpritePalette();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual BOOL load(const char* name);
    virtual void vf10();
};

// The tables' objects' destructor (declared in src/unk_02046e5c.h).
template <class Tag>
inline Resource<Tag>::~Resource() {}

template <class Tag>
void FileResource<Tag>::vf0() {}

template <class Tag>
BOOL FileResource<Tag>::vf1() { return TRUE; }

template <class Tag>
BOOL FileResource<Tag>::vf6() { return unk_10; }

SpritePalette::~SpritePalette() { vf10(); }

BOOL SpritePalette::load(const char* name) {
    char path[304];
    // REVISIT: through a pointer only so that strcpy stays a call (with the literal it is expanded inline), as in
    // src/unk_02079684.cpp; the original may have had the directories elsewhere.
    const char* const dir = "graphics/2dsprites/";
    strcpy(path, dir);
    strcat(path, textTableGetLanguageCode(textTable));
    strcat(path, "/");
    strcat(path, name);
    strcat(path, ".nclr");
    if (!fileSystem->exists(path)) {
        const char* const common = "graphics/2dsprites/common/";
        strcpy(path, common);
        strcat(path, name);
        strcat(path, ".nclr");
    }
    FileStream* f = fileSystem->open(path, 1);
    if (f->isOpen()) {
        u32 size = f->getSize();
        unk_18 = new u8[size];
        f->read(unk_18, size);
        delete f;
        DC_FlushRange(unk_18, size);
        NNS_G2dGetUnpackedPaletteData(unk_18, &unk_14);
    } else {
        delete f;
        return FALSE;
    }
    return TRUE;
}

Unk_0203fb84_T<Resource<SpriteNames> > SpritePaletteTable::create(const NameId<SpriteNames>& k, BOOL) {
    Unk_0203fb84_T<SpritePalette> p = new SpritePalette();
    BOOL ok = p->load(const_cast<NameId<SpriteNames>&>(k).c_str());
    p->unk_10 = 0;
    if (ok) {
        SpritePalette* o = p.ptr;
        o->loaded = 1;
        o->vf4();
    }
    return p.ptr;
}

void SpritePalette::vf10() {
    unk_14 = 0;
    if (unk_18 != 0) {
        delete[] unk_18;
        unk_18 = 0;
    }
}

void SpritePalette::vf4() {}
void SpritePalette::vf3() {}
void SpritePalette::vf2() {}
