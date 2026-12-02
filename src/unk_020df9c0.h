// The collision mesh of the 12th table (the object at 0x02069814, docs/drafts/unk_02069814.cpp.txt; not linked yet):
// Unk_020df9c0 and its parts. The shape of type 2 (src/unk_0206daa8.cpp) reads it. Include after
// src/unk_02046e5c.h (which has no include guard).
#ifndef UNK_020DF9C0_H
#define UNK_020DF9C0_H

#include <nitro.h>
#include <string>
#include <vector>

#include "unk_020dd150.h"

typedef Unk_020069b8_T<Unk_020f35fc> Unk_02069814_Id;

// A typed value of a material's table: the name's id and the value.
template <class V>
struct Unk_02069814_Entry {
    Unk_02069814_Id unk_00;
    V unk_04;
};

typedef std::vector<Unk_02069814_Entry<fx32> > Unk_02069814_Floats;
typedef std::vector<Unk_02069814_Entry<u8> > Unk_02069814_Bools;
typedef std::vector<Unk_02069814_Entry<std::string> > Unk_02069814_Strings;

// A material's values (0x30 bytes, vtable 0x020dfa24): "float", "bool" and "string" values by name.
struct Unk_020dfa24 : virtual Unk_020065f0 {
    Unk_02069814_Floats unk_04;
    Unk_02069814_Bools unk_10;
    Unk_02069814_Strings unk_1C;

    virtual ~Unk_020dfa24() {}

    int func_0206a640(const Unk_02069814_Id& k, const Unk_02069814_Floats& v);
    int func_0206a5a8(const Unk_02069814_Id& k, const Unk_02069814_Bools& v);
    int func_0206a510(const Unk_02069814_Id& k, const Unk_02069814_Strings& v);
};

// A triangle: three vertex indices.
struct Unk_02069814_Tri {
    u16 unk_00;
    u16 unk_02;
    u16 unk_04;
};

// A vertex: a point copied member by member.
// REVISIT: guessed: a user copy constructor makes the vectors' copies (0x0206c0a0, 0x0206c114) copy one word at a
// time, as the ROM's; the original's vertex type is not known.
struct Unk_02069814_Vtx : VecFx32 {
    Unk_02069814_Vtx() {}
    Unk_02069814_Vtx(const Unk_02069814_Vtx& o) {
        x = o.x;
        y = o.y;
        z = o.z;
    }
    Unk_02069814_Vtx operator-(const Unk_02069814_Vtx& o) const {
        Unk_02069814_Vtx r(*this);
        r.x -= o.x;
        r.y -= o.y;
        r.z -= o.z;
        return r;
    }
};

// A cell's list entry: a triangle and the next entry (0xffff: none).
struct Unk_02069814_Link {
    u16 unk_00;
    u16 unk_02;
};

// A material: its name and its values.
struct Unk_02069814_Mat {
    Unk_02069814_Id unk_00;
    Unk_0203fb84_T<Unk_020dfa24> unk_04;
};

// The grid (func_0207ea1c sets it up).
struct Unk_02069814_Grid {
    u32 unk_00[3];
    VecFx32 unk_0C;
    u8 unk_18[0xc];
    fx64 unk_24[3];
    fx64 unk_3C[3];
    u32 unk_54[3];
};

extern "C" void func_0207ea1c(Unk_02069814_Grid* g, const u32* dims, const VecFx32* min, const VecFx32* size);
extern "C" BOOL func_02079064(const VecFx32* p, const VecFx32* tri);

struct Unk_020df9c0;
// A sphere (the box query's argument) and a segment (the segment query's: a start, a direction and a length).
struct Unk_02069814_Sphere {
    VecFx32 unk_00;
    fx32 unk_0C;
};
struct Unk_02069814_Seg {
    VecFx32 unk_00;
    VecFx32 unk_0C;
    fx32 unk_18;
};
// The ITCM queries (another object's): the grid's cells in a box, and along a segment (calling back for each cell).
extern "C" void func_01ff99c0(Unk_020df9c0* o, const VecFx32* lo, const VecFx32* hi, std::vector<u32>* out);
extern "C" void func_01ffc950(const VecFx32* a, const VecFx32* b, BOOL (*cb)(u32* cell, Unk_020df9c0* o),
                              Unk_020df9c0* o);

struct Unk_020df9c0 : Unk_020ddadc_T<Unk_020f35f0> {
    std::vector<Unk_02069814_Vtx> unk_14;
    std::vector<Unk_02069814_Vtx> unk_20;
    std::vector<Unk_02069814_Tri> unk_2C;
    std::vector<VecFx32> unk_38;
    std::vector<s16> unk_44;
    std::vector<Unk_02069814_Mat> unk_50;
    Unk_02069814_Grid unk_5C;
    std::vector<Unk_02069814_Link> unk_BC;
    u16* unk_C8;
    std::vector<u32>* unk_CC;
    std::vector<VecFx32> unk_D0;
    std::vector<VecFx32> unk_DC;
    std::vector<Unk_02069814_Vtx> unk_E8;
    std::vector<s16> unk_F4;
    MtxFx43 unk_100;
    u8 unk_130;

    Unk_020df9c0();
    virtual ~Unk_020df9c0();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual BOOL vf7(const char* name);
    virtual void vf10();

    void func_02069824();
    void func_02069ca8(const u32* dims);
    void func_0206a1c4(Unk_020dfa24* t, const char* s);
    BOOL func_0206a668(const u16* hdr, Unk_020dd150* f);
    void func_0206a928();
    void func_0206abc0(const MtxFx43* m, const MtxFx43* keep);
    void func_0206ad28(const MtxFx43* m, const MtxFx43* keep);
    void func_0206b07c(u32 x, u32 y, u32 z);
    void func_0206b108();
    void func_0206b10c();
    void func_0206b3dc(u32 x, u32 y, u32 z);
    void func_0206b42c(const VecFx32* p);
    void func_0206b73c(const Unk_02069814_Sphere* p, std::vector<u32>* out);
    void func_0206b83c(const Unk_02069814_Seg* p, std::vector<u32>* out);
};

#endif
