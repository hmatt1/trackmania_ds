// 0x02079b60..0x02079e90 (.text), 0x020e09e0..0x020e0b20 (.data): one translation unit, Thumb.
//
// Unk_020e0a98, the objects of the table Unk_020f56c4 (tag Unk_020f3610): a 2D cell bank loaded by name from
// "graphics/2dsprites/<language>/<name>.ncer", or "graphics/2dsprites/common/<name>.ncer" when the first does not
// exist, and its loader Unk_020f56c4::create. Its base is src/unk_02054d08.cpp's Unk_020ddadc_T for this tag (the bases'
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
const char* func_0208a684(Unk_020ffbe0* p);
void NNS_G2dGetUnpackedCellBank(void* data, void** bank);
}

struct Unk_020e0a98 : Unk_020ddadc_T<Unk_020f3610> {
    u32 unk_14;
    void* unk_18;
    u8* unk_1C;

    Unk_020e0a98() : unk_18(0), unk_1C(0) {}
    virtual ~Unk_020e0a98();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual BOOL vf7(const char* name);
    virtual void vf10();
};

// REVISIT: the ROM materializes this test as 0/1 before it reads the size, as an inline BOOL function gives; probably
// a NitroSystem inline for the cell bank's VRAM transfer data (name not checked), written here from the code.
static inline BOOL Unk_cellBankHasVram(void* b) { return ((u32**)b)[3] != 0; }

// The tables' objects' destructor (declared in src/unk_02046e5c.h).
template <class Tag>
inline Unk_0204ce98_T<Tag>::~Unk_0204ce98_T() {}

template <class Tag>
void Unk_020ddadc_T<Tag>::vf0() {}

template <class Tag>
BOOL Unk_020ddadc_T<Tag>::vf1() { return TRUE; }

template <class Tag>
BOOL Unk_020ddadc_T<Tag>::vf6() { return unk_10; }

Unk_020e0a98::~Unk_020e0a98() { vf10(); }

BOOL Unk_020e0a98::vf7(const char* name) {
    char path[304];
    // REVISIT: through a pointer only so that strcpy stays a call (with the literal it is expanded inline), as in
    // src/unk_02079684.cpp; the original may have had the directories elsewhere.
    const char* const dir = "graphics/2dsprites/";
    strcpy(path, dir);
    strcat(path, func_0208a684(data_020ffbe0));
    strcat(path, "/");
    strcat(path, name);
    strcat(path, ".ncer");
    if (!data_020f5720->vf1(path)) {
        const char* const common = "graphics/2dsprites/common/";
        strcpy(path, common);
        strcat(path, name);
        strcat(path, ".ncer");
    }
    Unk_020dd150* f = data_020f5720->vf0(path, 1);
    if (f->vf2()) {
        s32 size = f->vf6();
        unk_1C = new u8[size];
        f->vf3(unk_1C, size);
        delete f;
        NNS_G2dGetUnpackedCellBank(unk_1C, &unk_18);
        unk_14 = (Unk_cellBankHasVram(unk_18) ? *((u32**)unk_18)[3] : 0) >> 5;
    } else {
        delete f;
        return FALSE;
    }
    return TRUE;
}

Unk_0203fb84_T<Unk_0204ce98_T<Unk_020f3610> > Unk_020f56c4::create(const Unk_020069b8_T<Unk_020f3610>& k, BOOL) {
    Unk_0203fb84_T<Unk_020e0a98> p = new Unk_020e0a98();
    BOOL ok = p->vf7(const_cast<Unk_020069b8_T<Unk_020f3610>&>(k).func_020444e4());
    p->unk_10 = 0;
    if (ok) {
        Unk_020e0a98* o = p.ptr;
        o->unk_08 = 1;
        o->vf4();
    }
    return p.ptr;
}

void Unk_020e0a98::vf10() {
    unk_18 = 0;
    if (unk_1C != 0) {
        delete[] unk_1C;
        unk_1C = 0;
    }
}

void Unk_020e0a98::vf4() {}
void Unk_020e0a98::vf3() {}
void Unk_020e0a98::vf2() {}
