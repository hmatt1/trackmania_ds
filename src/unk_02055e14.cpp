// 0x02055e14..0x020562b4 (.text), 0x020dddd8..0x020ddfd4 (.data), 0x020f5720 (.bss, data_020f5720): one translation
// unit, Thumb.
//
// Unk_020dde84, the objects of the table Unk_020f56d0 (tag Unk_020f3604): an animation loaded by name from
// "graphics/<name>.nsbca" (unk_18 the file, unk_14 its first animation), and its loader Unk_020f56d0::create. Its
// base is src/unk_02054d08.cpp's Unk_020ddadc_T for this tag. The object's functions come in the reverse of their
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
// order allows, this one and src/unk_020562b4.cpp use it (their vf7 loaders), and this one comes first.
extern "C" {
Unk_020f5720* data_020f5720;
}

struct Unk_020dde84 : Unk_020ddadc_T<Unk_020f3604> {
    void* unk_14;
    u8* unk_18;

    Unk_020dde84() : unk_14(0), unk_18(0) {}
    virtual ~Unk_020dde84();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual BOOL vf7(const char* name);
    virtual void vf10();
};

// The tables' objects' destructor (declared in src/unk_02046e5c.h).
template <class Tag>
inline Unk_0204ce98_T<Tag>::~Unk_0204ce98_T() {}

template <class Tag>
void Unk_020ddadc_T<Tag>::vf0() {}

template <class Tag>
BOOL Unk_020ddadc_T<Tag>::vf1() { return TRUE; }

template <class Tag>
BOOL Unk_020ddadc_T<Tag>::vf6() { return unk_10; }

Unk_020dde84::~Unk_020dde84() {
    delete[] unk_18;
    unk_18 = 0;
}

Unk_0203fb84_T<Unk_0204ce98_T<Unk_020f3604> > Unk_020f56d0::create(const Unk_020069b8_T<Unk_020f3604>& k, BOOL) {
    Unk_0203fb84_T<Unk_020dde84> p = new Unk_020dde84();
    BOOL ok = p->vf7(const_cast<Unk_020069b8_T<Unk_020f3604>&>(k).func_020444e4());
    p->unk_10 = 0;
    if (ok) {
        Unk_020dde84* o = p.ptr;
        o->unk_08 = 1;
        o->vf4();
    }
    return p.ptr;
}

BOOL Unk_020dde84::vf7(const char* name) {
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

void Unk_020dde84::vf10() {}
void Unk_020dde84::vf4() {}
void Unk_020dde84::vf3() {}
void Unk_020dde84::vf2() {}
