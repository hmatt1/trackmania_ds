// 0x0207185c..0x02071d9c (.text), 0x020e0194..0x020e02d0 (.data): one translation unit, Thumb.
//
// Unk_02071cc4 (src/unk_02071cc4.h), the objects of the table Unk_020f56e4 (tag Unk_020f3600): characters loaded by
// name, and their loader Unk_020f56e4::create. The graphics manager makes its font from the characters built into
// the program (func_0207197c) and keeps which character is in which slot (func_02071868, func_02071898). Its base is
// src/unk_02054d08.cpp's Unk_020ddadc_T for this tag, whose copies src/unk_02070d3c.cpp has. The object's functions
// come in the reverse of their order here, then the thunks.
// Names are placeholders: an address, a vtable slot or an offset, nothing about what a thing is for.
// The header's func_02044db4 makes two -1 temporaries this object does not have (see src/unk_020069b8.h).
// REVISIT: as in src/unk_02070d3c.cpp, what kept them out of this object is not known.
#define UNK_020069B8_NO_FUNC_02044DB4
#include <nitro.h>
#include <string.h>

#include "unk_02046e5c.h"
#include "unk_020dd150.h"
#include "unk_020f5720.h"
#include "unk_020ffbe0.h"

extern "C" BOOL NNS_G2dGetUnpackedBGCharacterData(void* file, Unk_02071cc4_18** data);
extern "C" BOOL NNS_G2dGetUnpackedCharacterPosInfo(void* file, void** info);
extern "C" const char* func_0208a684(Unk_020ffbe0* p);

// The tables' objects' destructor (declared in src/unk_02046e5c.h).
template <class Tag>
inline Unk_0204ce98_T<Tag>::~Unk_0204ce98_T() {}

template <class Tag>
void Unk_020ddadc_T<Tag>::vf0() {}

template <class Tag>
BOOL Unk_020ddadc_T<Tag>::vf1() { return TRUE; }

template <class Tag>
BOOL Unk_020ddadc_T<Tag>::vf6() { return unk_10; }

Unk_02071cc4::Unk_02071cc4() : unk_11(0), unk_14(0), unk_18(0), unk_1C(0), unk_1028(0), unk_102C(0) {
    unk_20[0] = 0;
    unk_20[1] = 0;
}

Unk_02071cc4::~Unk_02071cc4() {
    vf10();
}

BOOL Unk_02071cc4::vf7(const char* name) {
    char path[300];
    // REVISIT: through pointers only so that strcpy stays a call (with the literal it is expanded inline), as in
    // src/unk_02070d3c.cpp; the original may have had the directories elsewhere.
    const char* const dir = "graphics/2dmaps/";
    strcpy(path, dir);
    strcat(path, func_0208a684(data_020ffbe0));
    strcat(path, "/");
    strcat(path, name);
    strcat(path, ".ncgr");
    if (!data_020f5720->vf1(path)) {
        const char* const common = "graphics/2dmaps/common/";
        strcpy(path, common);
        strcat(path, name);
        strcat(path, ".ncgr");
    }
    Unk_020dd150* f = data_020f5720->vf0(path, 1);
    if (f->vf2()) {
        s32 size = f->vf6();
        unk_14 = new u8[size];
        f->vf3(unk_14, size);
        delete f;
        NNS_G2dGetUnpackedBGCharacterData(unk_14, &unk_18);
    } else {
        delete f;
        return FALSE;
    }
    u32 n = unk_18->unk_02 * unk_18->unk_00;
    u32 bytes = n * 2;
    if (bytes & 3) {
        n++;
        bytes += 2;
    }
    delete[] unk_20[0];
    delete[] unk_20[1];
    unk_20[0] = new u16[n];
    unk_20[1] = new u16[n];
    unk_1028 = n;
    int bpc;
    switch (unk_18->unk_04) {
    case 3:
        bpc = 0x20;
        break;
    case 4:
        bpc = 0x40;
        break;
    default:
        bpc = 0x20;
        break;
    }
    unk_102C = bpc;
    MI_CpuFillFast(unk_20[0], 0xffffffff, bytes);
    MI_CpuFillFast(unk_20[1], 0xffffffff, bytes);
    MI_CpuFillFast(unk_28, 0xffffffff, sizeof(unk_28));
    if (unk_18 != 0) {
        unk_11 = 1;
        NNS_G2dGetUnpackedCharacterPosInfo(unk_14, &unk_1C);
        DC_FlushRange(unk_18->unk_14, unk_18->unk_02 * unk_18->unk_00 * unk_102C);
        return TRUE;
    }
    return FALSE;
}

BOOL Unk_02071cc4::func_0207197c(void* data) {
    if (unk_14 != 0) {
        return FALSE;
    }
    unk_14 = (u8*)data;
    NNS_G2dGetUnpackedBGCharacterData(unk_14, &unk_18);
    delete[] unk_20[0];
    delete[] unk_20[1];
    unk_20[0] = new u16[0x400];
    unk_20[1] = new u16[0x400];
    MI_CpuFillFast(unk_20[0], 0xffffffff, 0x800);
    MI_CpuFillFast(unk_20[1], 0xffffffff, 0x800);
    MI_CpuFillFast(unk_28, 0xffffffff, sizeof(unk_28));
    unk_20[0][0] = 0;
    unk_20[1][0] = 0;
    unk_1028 = 0x400;
    int bpc;
    switch (unk_18->unk_04) {
    case 3:
        bpc = 0x20;
        break;
    case 4:
        bpc = 0x40;
        break;
    default:
        bpc = 0x20;
        break;
    }
    unk_102C = bpc;
    if (unk_18 != 0) {
        unk_11 = 1;
        NNS_G2dGetUnpackedCharacterPosInfo(unk_14, &unk_1C);
        DC_FlushRange(data, unk_102C << 10);
        return TRUE;
    }
    return FALSE;
}

Unk_0203fb84_T<Unk_0204ce98_T<Unk_020f3600> > Unk_020f56e4::create(const Unk_020069b8_T<Unk_020f3600>& k, BOOL) {
    Unk_0203fb84_T<Unk_02071cc4> p = new Unk_02071cc4();
    BOOL ok = p->vf7(const_cast<Unk_020069b8_T<Unk_020f3600>&>(k).func_020444e4());
    p->unk_10 = 0;
    if (ok) {
        Unk_02071cc4* o = p.ptr;
        o->unk_08 = 1;
        o->vf4();
    }
    return p.ptr;
}

void Unk_02071cc4::vf10() {
    if (unk_14 != 0) {
        delete[] unk_14;
        delete[] unk_20[0];
        delete[] unk_20[1];
        unk_20[0] = 0;
        unk_20[1] = 0;
        unk_14 = 0;
        unk_18 = 0;
        unk_1C = 0;
        unk_1028 = 0;
    }
}

void Unk_02071cc4::func_02071898(int s, int a, int b) {
    unk_20[s][a] = b;
    unk_28[s][b] = a;
}

void Unk_02071cc4::func_02071868(int s, int g) {
    u16 v = unk_28[s][g];
    if (v != 0xffff) {
        unk_20[s][v] = 0xffff;
        unk_28[s][g] = 0xffff;
    }
}

void Unk_02071cc4::vf4() {}
void Unk_02071cc4::vf3() {}
void Unk_02071cc4::vf2() {}
