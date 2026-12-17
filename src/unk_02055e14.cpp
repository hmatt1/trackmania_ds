// 0x02055e14..0x020562b4 (.text), 0x020dddd8..0x020ddfd4 (.data), 0x020f5720 (.bss, data_020f5720): one translation
// unit, Thumb.
//
// Animation, the objects of the table AnimTable (tag AnimNames): an animation loaded by name from
// "graphics/<name>.nsbca" (unk_18 the file, unk_14 its first animation), and its loader AnimTable::create. Its
// base is src/unk_02054d08.cpp's FileResource for this tag. The object's functions come in the reverse of their
// order here, then the copies (the bases' functions) and the thunks.
// Names are placeholders: an address, a vtable slot or an offset, nothing about what a thing is for.
#include <nitro.h>
#include <string.h>

#include "unk_02046e5c.h"
#include "unk_020dd150.h"
#include "unk_020f5720.h"

extern "C" void* NNS_G3dGetAnmByIdx(const void* pRes, u32 idx);

// The file system (src/unk_020f5720.h), made by Unk_020f5720::func_02076560 (src/unk_02075508.cpp).
// REVISIT: owner picked, not shown: it has to come before src/unk_02058368.cpp's data_020f5724; of the units the link
// order allows, this one and src/unk_020562b4.cpp use it (their load slots), and this one comes first.
extern "C" {
Unk_020f5720* data_020f5720;
}

// EVIDENCE: load reads "graphics/<name>.nsbca" (NitroSystem character animation) and keeps its first
//   animation (NNS_G3dGetAnmByIdx). Was Unk_020dde84.
struct Animation : FileResource<AnimNames> {
    void* unk_14;
    u8* unk_18;

    Animation() : unk_14(0), unk_18(0) {}
    virtual ~Animation();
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

Animation::~Animation() {
    delete[] unk_18;
    unk_18 = 0;
}

Unk_0203fb84_T<Resource<AnimNames> > AnimTable::create(const NameId<AnimNames>& k, BOOL) {
    Unk_0203fb84_T<Animation> p = new Animation();
    BOOL ok = p->load(const_cast<NameId<AnimNames>&>(k).c_str());
    p->unk_10 = 0;
    if (ok) {
        Animation* o = p.ptr;
        o->loaded = 1;
        o->vf4();
    }
    return p.ptr;
}

BOOL Animation::load(const char* name) {
    char path[304];
    // REVISIT: through a pointer only so that strcpy stays a call (with the literal it is expanded inline), as in
    // src/unk_02046e5c.cpp's vf31 and src/unk_02054d08.cpp; the original may have had the directory elsewhere.
    const char* const dir = "graphics/";
    strcpy(path, dir);
    strcat(path, name);
    strcat(path, ".nsbca");
    Unk_020dd150* f = data_020f5720->vf0(path, 1);
    if (f->vf2()) {
        s32 size = f->vf6();
        if (size != 0) {
            delete[] unk_18;
            unk_18 = new u8[size];
            if (unk_18 != 0 && f->vf3(unk_18, size)) {
                f->vf5();
                delete f;
                unk_14 = NNS_G3dGetAnmByIdx(unk_18, 0);
                return TRUE;
            }
        }
    }
    delete f;
    delete[] unk_18;
    unk_18 = 0;
    return FALSE;
}

void Animation::vf10() {}
void Animation::vf4() {}
void Animation::vf3() {}
void Animation::vf2() {}
