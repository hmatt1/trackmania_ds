// data_020f5728: an object (0x40 bytes) made on first use by Unk_020f35e0 and the graphics manager. It holds a
// colour (four fx32, all FX32_ONE after func_0205b1e0) and four lists of entries, each stamped with the colour when
// it is added: two points (unk_10), three points (unk_1C and unk_34) and a matrix (unk_28). func_0205b1e0 empties
// them. src/unk_0205ae14.cpp has the functions.
#ifndef UNK_020F5728_H
#define UNK_020F5728_H

#include <nitro/types.h>
#include <nitro/fx/fx.h>
#include <nitro/fx/fx_const.h>
#include <nitro/mi/memory.h>
#include <vector>

// REVISIT: the colour, point and matrix classes are shaped by the code, not known: user copy constructors make the
// entries' copies member by member (as in the ROM) and make the 0x34-byte entries' push_back too big to inline (the
// ROM calls it, 0x0205ae68 and 0x0205b06c) while the 0x28-byte entries' is inlined. The colour's default
// constructor (FX32_ONE) shows in each local entry; the points take a VecFx32 by assignment.
struct Unk_020f5728_Col {
    fx32 unk_00;
    fx32 unk_04;
    fx32 unk_08;
    fx32 unk_0C;

    Unk_020f5728_Col() : unk_00(FX32_ONE), unk_04(FX32_ONE), unk_08(FX32_ONE), unk_0C(FX32_ONE) {}
    // src/unk_0206daa8.cpp's colours.
    Unk_020f5728_Col(fx32 a, fx32 b, fx32 c, fx32 d) : unk_00(a), unk_04(b), unk_08(c), unk_0C(d) {}
    Unk_020f5728_Col(const Unk_020f5728_Col& o) : unk_00(o.unk_00), unk_04(o.unk_04), unk_08(o.unk_08), unk_0C(o.unk_0C) {}
};

// A point in an entry.
struct Unk_020f5728_Vec {
    fx32 x;
    fx32 y;
    fx32 z;

    Unk_020f5728_Vec() {}
    Unk_020f5728_Vec(const Unk_020f5728_Vec& o) : x(o.x), y(o.y), z(o.z) {}
    Unk_020f5728_Vec& operator=(const VecFx32& v) {
        x = v.x;
        y = v.y;
        z = v.z;
        return *this;
    }
};

// unk_10's entries (0x28 bytes).
struct Unk_020f5728_10 {
    Unk_020f5728_Col unk_00;
    Unk_020f5728_Vec unk_10;
    Unk_020f5728_Vec unk_1C;
};

// unk_1C's entries (0x34 bytes).
struct Unk_020f5728_1C {
    Unk_020f5728_Col unk_00;
    Unk_020f5728_Vec unk_10;
    Unk_020f5728_Vec unk_1C;
    Unk_020f5728_Vec unk_28;
};

// A matrix copied with MI_CpuCopyFast.
struct Unk_020f5728_Mtx {
    MtxFx43 unk_00;

    Unk_020f5728_Mtx() {}
    Unk_020f5728_Mtx(const Unk_020f5728_Mtx& o) { MI_CpuCopyFast(&o.unk_00, &unk_00, sizeof(MtxFx43)); }
    Unk_020f5728_Mtx& operator=(const MtxFx43& m) {
        MI_CpuCopyFast(&m, &unk_00, sizeof(MtxFx43));
        return *this;
    }
};

// unk_28's entries (0x40 bytes).
struct Unk_020f5728_28 {
    Unk_020f5728_Col unk_00;
    Unk_020f5728_Mtx unk_10;
};

// unk_34's entries (0x34 bytes).
struct Unk_020f5728_34 {
    Unk_020f5728_Col unk_00;
    Unk_020f5728_Vec unk_10;
    Unk_020f5728_Vec unk_1C;
    Unk_020f5728_Vec unk_28;
};

struct Unk_020f5728 {
    Unk_020f5728_Col unk_00;
    std::vector<Unk_020f5728_10> unk_10;
    std::vector<Unk_020f5728_1C> unk_1C;
    std::vector<Unk_020f5728_28> unk_28;
    std::vector<Unk_020f5728_34> unk_34;

    Unk_020f5728();
    void func_0205b1e0();
    void func_0205b12c(const VecFx32* a, const VecFx32* b);
    void func_0205afc0(const VecFx32* p, fx32 s);
    void func_0205af28(const MtxFx43* m);
    void func_0205ae14(const VecFx32* a, const VecFx32* b, const VecFx32* c);
    void func_0205b018(const VecFx32* a, const VecFx32* b, const VecFx32* c);
};

extern "C" Unk_020f5728* data_020f5728;

#endif
