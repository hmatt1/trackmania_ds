// 0x0205ae14..0x0205be40 (.text), 0x020de4f0..0x020de574 (.data), 0x020f5728 (.bss, data_020f5728): one
// translation unit, Thumb.
//
// Unk_020f5728 (data_020f5728, src/unk_020f5728.h): its constructor, emptying it, and adding entries to its four
// lists. The object's functions come in the reverse of their order here; the copies of the inline functions come
// after the function that first needs them (func_0205b018 and unk_1C's and unk_34's push_back, which are not
// inlined), then the vectors' code.
// Names are placeholders: an address, a vtable slot or an offset, nothing about what a thing is for.
#include <nitro.h>
#include <vector>

#include "unk_020f5728.h"

// Made on first use by Unk_020f35e0 and the graphics manager.
Unk_020f5728* data_020f5728;

Unk_020f5728::Unk_020f5728() { func_0205b1e0(); }

void Unk_020f5728::func_0205b1e0() {
    unk_00 = Unk_020f5728_Col();
    unk_10.clear();
    unk_1C.clear();
    unk_28.clear();
    unk_34.clear();
}

void Unk_020f5728::func_0205b12c(const VecFx32* a, const VecFx32* b) {
    if (unk_00.unk_0C != 0) {
        Unk_020f5728_10 e;
        e.unk_00 = unk_00;
        e.unk_10 = *a;
        e.unk_1C = *b;
        unk_10.push_back(e);
    }
}

// REVISIT: func_0205afc0 calls this three times and the ROM keeps the calls; the pragma stands for what kept it from
// being inlined in the original (as in src/unk_0203df5c.cpp).
#pragma auto_inline off
void Unk_020f5728::func_0205b018(const VecFx32* a, const VecFx32* b, const VecFx32* c) {
    Unk_020f5728_1C e;
    e.unk_00 = unk_00;
    // REVISIT: b, c, then a only for the ROM's order of the copies.
    e.unk_1C = *b;
    e.unk_28 = *c;
    e.unk_10 = *a;
    unk_1C.push_back(e);
}
#pragma auto_inline reset

void Unk_020f5728::func_0205afc0(const VecFx32* p, fx32 s) {
    VecFx32 x;
    VecFx32 y;
    y.x = s;
    y.y = 0;
    y.z = 0;
    x.x = 0;
    x.y = s;
    x.z = 0;
    func_0205b018(p, &x, &y);
    VecFx32 x2;
    VecFx32 y2;
    y2.x = 0;
    y2.y = 0;
    y2.z = s;
    x2.x = 0;
    x2.y = s;
    x2.z = 0;
    func_0205b018(p, &x2, &y2);
    VecFx32 x3;
    VecFx32 y3;
    y3.x = 0;
    y3.y = 0;
    y3.z = s;
    x3.x = s;
    x3.y = 0;
    x3.z = 0;
    func_0205b018(p, &x3, &y3);
}

void Unk_020f5728::func_0205af28(const MtxFx43* m) {
    Unk_020f5728_28 e;
    e.unk_00 = unk_00;
    e.unk_10 = *m;
    unk_28.push_back(e);
}

void Unk_020f5728::func_0205ae14(const VecFx32* a, const VecFx32* b, const VecFx32* c) {
    Unk_020f5728_34 e;
    e.unk_00 = unk_00;
    e.unk_10 = *a;
    e.unk_1C = *b;
    e.unk_28 = *c;
    unk_34.push_back(e);
}
