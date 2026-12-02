// The counted shapes of src/unk_0205d438.cpp (0x0205d438..0x0205e334): Unk_020de838 with a matrix, a parent and a list,
// and the shapes under it, each tested against a segment (vf0) or a point (vf1). The objects after it derive from
// Unk_020de8b8, Unk_020de8f8 and Unk_020de978. Each class is named after its vtable; every one derives virtually from
// the counted base Unk_020065f0 (src/unk_020065f0.h).
#ifndef UNK_0205D438_H
#define UNK_0205D438_H

#include <nitro.h>
#include <vector>

#include "unk_020065f0.h"
#include "unk_020069b8.h"

struct Unk_020de838;

// A point or a direction of a segment or a hit.
// REVISIT: a VecFx32 with a user copy constructor is a guess from the code: the ROM copies segments and hits a word
// at a time (a plain VecFx32 is copied with ldmia/stmia), and the hit list's push_back is too big to inline at its
// two calls (0x0205ea80), which a plain copy does not give.
struct Unk_0205d438_Vec {
    fx32 x;
    fx32 y;
    fx32 z;
    Unk_0205d438_Vec() {}
    Unk_0205d438_Vec(const Unk_0205d438_Vec& o) : x(o.x), y(o.y), z(o.z) {}
    Unk_0205d438_Vec& operator=(const Unk_0205d438_Vec& o) {
        x = o.x;
        y = o.y;
        z = o.z;
        return *this;
    }
};

// What vf0 tests: a start point, a direction and a length.
struct Unk_0205d438_Seg {
    Unk_0205d438_Vec unk_00;
    Unk_0205d438_Vec unk_0C;
    fx32 unk_18;
};

// What vf0 writes on a hit: the distance, the point, the normal, a value of the shape and the shape.
struct Unk_0205d438_Hit {
    fx32 unk_00;
    s32 unk_04;
    Unk_0205d438_Vec unk_08;
    Unk_0205d438_Vec unk_14;
    s32 unk_20;
    Unk_0203fb84_T<Unk_020de838> unk_24;

    // src/unk_0205e334.cpp makes them (its hit lists).
    inline Unk_0205d438_Hit();
};

// An entry of Unk_020de838's list (8 bytes).
// REVISIT: the counted pointer's type is a guess: only its virtual base is seen (its release reads the base's offset).
struct Unk_020de838_E {
    Unk_020069b8_T<Unk_020f35fc> unk_00;
    Unk_0203fb84_T<Unk_020de838> unk_04;
};

// The base (vtable 0x020de838): a matrix (vf2 copies it out and passes it on to the parent unk_40), the parent and a
// list. vf0 and vf1 are pure.
struct Unk_020de838 : virtual Unk_020065f0 {
    volatile u32 unk_04;  // the type: 0 sphere, 1 box, 2 Unk_0206e6c4, 3 plane (src/unk_0205e334.cpp's table)
    u32 unk_08;  // tested against the masks of src/unk_0205e334.cpp's queries
    u32 unk_0C;
    MtxFx43 unk_10;
    Unk_0203fb84_T<Unk_020de838> unk_40;
    std::vector<Unk_020de838_E> unk_44;

    // The constructors are src/unk_0205e334.cpp's (inlined into its derived classes' base constructors there).
    Unk_020de838(u32 type, u32 mask) : unk_04(type), unk_08(mask), unk_0C(0) { MTX_Identity43(&unk_10); }

    virtual BOOL vf0(const Unk_0205d438_Seg* seg, Unk_0205d438_Hit* hit) = 0;
    virtual BOOL vf1(const VecFx32* p) = 0;
    virtual void vf2(MtxFx43* m) {
        MI_CpuCopyFast(m, &unk_10, sizeof(MtxFx43));
        if (unk_40) {
            unk_40->vf2(m);
        }
    }
    virtual void vf3(u32 a, u32 b) {
        if (unk_40) {
            unk_40->vf3(a, b);
        }
    }
    virtual void vf4(u32 a, u32 b) {
        if (unk_40) {
            unk_40->vf4(a, b);
        }
    }
    virtual void vf5(u32 a, u32 b, u32 c) {
        if (unk_40) {
            unk_40->vf5(a, b, c);
        }
    }
    virtual ~Unk_020de838() {}
};

inline Unk_0205d438_Hit::Unk_0205d438_Hit() : unk_00(-1), unk_20(-1), unk_24(0) {}

// Unk_020de838 again, with nothing of its own (vtable 0x020dea7c, VTT 0x020deabc).
// REVISIT: every class below declares its destructor only because that gives the ROM's order of the destructor copies
// (several subsets do; all of them is the uniform choice). The classes stand in the order sphere, box, plane,
// Unk_020dea38: their vtables and VTTs are made in the reverse of that order (each class: its vtable, its bases'
// construction vtables, its VTT; Unk_020de838's own vtable last), and that order, sorted by size, is the ROM's
// .data. A model of the sort (MSL's heapsort, sizes only) with three header items before them gives the ROM's order
// from this one and from no other class order.
struct Unk_020dea7c : Unk_020de838 {
    Unk_020dea7c(u32 type, u32 mask) : Unk_020de838(type, mask) {}
    virtual ~Unk_020dea7c() {}
};

// A sphere (vtable 0x020de8f8): its centre unk_50 (the matrix's translation) and radius unk_5C.
struct Unk_020de8f8 : Unk_020dea7c {
    Unk_020de8f8(fx32 r, u32 mask) : Unk_020dea7c(0, mask) {
        unk_50.x = 0;
        unk_50.y = 0;
        unk_50.z = 0;
        unk_5C = r;
    }
    virtual ~Unk_020de8f8() {}
    VecFx32 unk_50;
    fx32 unk_5C;

    virtual BOOL vf0(const Unk_0205d438_Seg* seg, Unk_0205d438_Hit* hit);
    virtual BOOL vf1(const VecFx32* p);
    virtual void vf2(MtxFx43* m);
};

// A box (vtable 0x020de978): its centre unk_50, half sizes unk_5C and axes unk_68 (the matrix's, negated).
struct Unk_020de978 : Unk_020dea7c {
    Unk_020de978(const VecFx32* half, u32 mask) : Unk_020dea7c(1, mask) {
        unk_5C = *half;
        unk_50.x = 0;
        unk_50.y = 0;
        unk_50.z = 0;
        unk_68[0].x = FX32_ONE;
        unk_68[0].y = 0;
        unk_68[0].z = 0;
        unk_68[1].x = 0;
        unk_68[1].y = FX32_ONE;
        unk_68[1].z = 0;
        unk_68[2].x = 0;
        unk_68[2].y = 0;
        unk_68[2].z = FX32_ONE;
    }
    virtual ~Unk_020de978() {}
    VecFx32 unk_50;
    VecFx32 unk_5C;
    VecFx32 unk_68[3];

    virtual BOOL vf1(const VecFx32* p);
    virtual void vf2(MtxFx43* m);
};

// A plane through the origin (vtable 0x020de8b8): its normal unk_50; unk_60 goes to the hit.
struct Unk_020de8b8 : Unk_020dea7c {
    Unk_020de8b8(const VecFx32* n, fx32 d, u32 mask, s32 v) : Unk_020dea7c(3, mask), unk_60(v) {
        unk_50 = *n;
        unk_5C = d;
    }
    virtual ~Unk_020de8b8() {}
    VecFx32 unk_50;
    fx32 unk_5C;
    s32 unk_60;

    virtual BOOL vf0(const Unk_0205d438_Seg* seg, Unk_0205d438_Hit* hit);
    virtual BOOL vf1(const VecFx32* p);
};

// Unk_020de838 with vf1 and its own copies of vf2..vf5, and a new pure slot (vtable 0x020dea38, VTT 0x020de760).
// REVISIT: vf2..vf5 have the same code as Unk_020de838's but are functions of their own (0x0205d984..0x0205d9bc), so
// the class overrides them; written out again here. A macro or a template the original shared would explain it.
struct Unk_020dea38 : Unk_020de838 {
    // src/unk_0206daa8.cpp's shape of type 2 (inlined there).
    Unk_020dea38(u32 type, u32 mask) : Unk_020de838(type, mask) {}
    virtual ~Unk_020dea38() {}
    virtual BOOL vf1(const VecFx32* p);
    virtual void vf2(MtxFx43* m);
    virtual void vf3(u32 a, u32 b);
    virtual void vf4(u32 a, u32 b);
    virtual void vf5(u32 a, u32 b, u32 c);
    virtual void vf8(u32 a, u32 b) = 0;
};

#endif
