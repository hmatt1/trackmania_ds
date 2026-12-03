// 0x02079684..0x02079b60 (.text), 0x020e07c0..0x020e09e0 (.data): one translation unit, Thumb.
//
// Unk_020e0878, the objects of the table Unk_020f56c8 (tag Unk_020f3610): a 2D sprite animation bank loaded by name
// from "graphics/2dsprites/<language>/<name>.nanr", or "graphics/2dsprites/common/<name>.nanr" when the first does
// not exist (unk_18 the file, unk_14 its unpacked bank), and its loader Unk_020f56c8::create. Its base is
// src/unk_02054d08.cpp's Unk_020ddadc_T for this tag; this is the tag's first object, so it holds the bases'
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
const char* func_0208a684(Unk_020ffbe0* p);
void NNS_G2dGetUnpackedAnimBank(void* data, void** bank);
}

struct Unk_020e0878 : Unk_020ddadc_T<Unk_020f3610> {
    void* unk_14;
    u8* unk_18;

    Unk_020e0878() : unk_14(0), unk_18(0) {}
    virtual ~Unk_020e0878();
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

Unk_020e0878::~Unk_020e0878() { vf10(); }

BOOL Unk_020e0878::vf7(const char* name) {
    char path[304];
    // REVISIT: through a pointer only so that strcpy stays a call (with the literal it is expanded inline), as in
    // src/unk_02055e14.cpp; the original may have had the directories elsewhere.
    const char* const dir = "graphics/2dsprites/";
    strcpy(path, dir);
    strcat(path, func_0208a684(data_020ffbe0));
    strcat(path, "/");
    strcat(path, name);
    strcat(path, ".nanr");
    if (!data_020f5720->vf1(path)) {
        const char* const common = "graphics/2dsprites/common/";
        strcpy(path, common);
        strcat(path, name);
        strcat(path, ".nanr");
    }
    Unk_020dd150* f = data_020f5720->vf0(path, 1);
    if (f->vf2()) {
        s32 size = f->vf6();
        unk_18 = new u8[size];
        f->vf3(unk_18, size);
        delete f;
        NNS_G2dGetUnpackedAnimBank(unk_18, &unk_14);
    } else {
        delete f;
        return FALSE;
    }
    return TRUE;
}

Unk_0203fb84_T<Unk_0204ce98_T<Unk_020f3610> > Unk_020f56c8::create(const Unk_020069b8_T<Unk_020f3610>& k, BOOL) {
    Unk_0203fb84_T<Unk_020e0878> p = new Unk_020e0878();
    BOOL ok = p->vf7(const_cast<Unk_020069b8_T<Unk_020f3610>&>(k).func_020444e4());
    p->unk_10 = 0;
    if (ok) {
        Unk_020e0878* o = p.ptr;
        o->unk_08 = 1;
        o->vf4();
    }
    return p.ptr;
}

void Unk_020e0878::vf10() {
    unk_14 = 0;
    if (unk_18 != 0) {
        delete[] unk_18;
        unk_18 = 0;
    }
}

void Unk_020e0878::vf4() {}
void Unk_020e0878::vf3() {}
void Unk_020e0878::vf2() {}
