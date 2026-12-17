// 0x0207789c..0x02078244 (.text), .data 0x020e0740..0x020e0774: one translation unit, Thumb.
//
// Unk_02077d68, the graphics manager's character areas (src/unk_02077d68.h): a character of an MapCharacters is
// copied into a free slot of the area the first time it is asked for and shared by count after that; a slot whose
// count reaches 0 is given back to its characters object and freed. The functions come in the reverse of their
// order here, then the copies of the vector of counted pointers.
// Names are placeholders: an address, a vtable slot or an offset, nothing about what a thing is for.
#define UNK_020069B8_NO_FUNC_02044DB4
#include <nitro.h>

#include "unk_02046e5c.h"
#include "unk_02077d68.h"

Unk_02077d68::Unk_02077d68()
    : unk_00(0), unk_04(0), unk_14(0), unk_18(0), unk_1C(0), unk_20(0), unk_24(0), unk_28(0x20), unk_2C(-1) {}

Unk_02077d68::~Unk_02077d68() { func_02077d18(this); }

extern "C" {

void func_02077d18(Unk_02077d68* p) {
    delete[] p->unk_00;
    delete[] p->unk_04;
    delete[] p->unk_14;
    p->unk_00 = 0;
    p->unk_04 = 0;
    p->unk_14 = 0;
    p->unk_08.resize(0);
}

void func_02077b94(Unk_02077d68* p, int engine, void* vram, u32 size, u32 slot, int first) {
    if (size == 0) {
        p->unk_1C = 0;
        return;
    }
    p->unk_28 = slot;
    MI_CpuClear16(vram, slot);
    p->unk_20 = (u8*)vram;
    p->unk_1C = size / p->unk_28;
    if (p->unk_1C > 0x400) {
        p->unk_1C = 0x400;
    }
    p->unk_00 = new u16[p->unk_1C];
    p->unk_04 = new u32[p->unk_1C];
    p->unk_08.resize(p->unk_1C);
    p->unk_14 = new u16[p->unk_1C];
    for (int i = 0; i < p->unk_1C; i++) {
        p->unk_00[i] = i + 1;
        p->unk_04[i] = 0;
        p->unk_08[i] = 0;
        p->unk_14[i] = 0;
    }
    p->unk_00[p->unk_1C - 1] = 0xffff;
    p->unk_18 = first;
    p->unk_2C = engine;
    p->unk_24 = 0;
}

u16 func_02077ae0(Unk_02077d68* p, MapCharacters* q, u16 n) {
    if (p->unk_1C == 0) {
        return 0xffff;
    }
    u16 i = p->unk_18;
    if (i == 0xffff) {
        return i;
    }
    p->unk_18 = p->unk_00[i];
    p->unk_04[i] = 1;
    p->unk_08.at(i) = q;
    q->func_02071898(p->unk_2C, n, i);
    u32 size = p->unk_28;
    MI_DmaCopy16(3, q->unk_18->unk_14 + n * size, p->unk_20 + i * size, size);
    p->unk_24++;
    return i;
}

void func_02077a34(Unk_02077d68* p, u16 i, BOOL later) {
    if (i == 0xffff) {
        return;
    }
    if (later) {
        p->unk_14[i]++;
        return;
    }
    if (p->unk_04[i] != 0) {
        if (--p->unk_04[i] == 0) {
            Unk_0203fb84_T<MapCharacters>& r = p->unk_08.at(i);
            r->func_02071868(p->unk_2C, i);
            r = 0;
            p->unk_00[i] = p->unk_18;
            p->unk_18 = i;
            p->unk_24--;
            if (i != 0) {
                MI_CpuClear16(p->unk_20, p->unk_28);
            }
        }
    }
}

static inline void Unk_02077d68_free(Unk_02077d68* p, u16 i) {
    p->unk_08.at(i)->func_02071868(p->unk_2C, i);
    p->unk_08.at(i) = 0;
    p->unk_00[i] = p->unk_18;
    p->unk_18 = i;
    p->unk_24--;
    if (i != 0) {
        MI_CpuClear16(p->unk_20, p->unk_28);
    }
}

void func_02077968(Unk_02077d68* p) {
    u16* q = p->unk_14;
    for (u32 i = 0; i < p->unk_1C; q++, i++) {
        if (*q != 0) {
            p->unk_04[i] -= *q;
            if (p->unk_04[i] == 0) {
                p->unk_08.at(i)->func_02071868(p->unk_2C, (u16)i);
                p->unk_08.at(i) = 0;
                p->unk_00[i] = p->unk_18;
                p->unk_18 = i;
                p->unk_24--;
                if (i != 0) {
                    MI_CpuClear16(p->unk_20, p->unk_28);
                }
            }
            *q = 0;
        }
    }
}

void func_02077944(Unk_02077d68* p) {
    for (u32 i = 0; i < p->unk_1C; i++) {
        func_0207789c(p, i);
    }
}

// REVISIT: func_02077944 is the only caller and a function called once is always inlined; the pragma stands for
// whatever kept it out of line in the original.
#pragma auto_inline off
void func_0207789c(Unk_02077d68* p, u16 i) {
    if (i != 0 && i != 0xffff && p->unk_04 != 0 && p->unk_04[i] != 0) {
        p->unk_04[i] = 0;
        Unk_02077d68_free(p, i);
    }
}
#pragma auto_inline reset

}
