// 0x020a6b5c..0x020a7228 (.text), 0x020e1f98..0x020e2040 (.data), 0x020ffc64..0x020ffca4 (.bss), __sinit at
// 0x020d4054: one translation unit, ARM.
//
// gaTrigger (vtable 0x020e1fac; the name is its pool's, "gaTrigger"): an Unk_020a6154 (src/unk_020a6154.h) with an
// Unk_020a6a88 (the plane, at 0x80) and an Unk_020a6b1c (at 0xf4), made in its pool (data_020ffc70, 0x38 blocks).
// unk_78 (the base's) holds a bit per point index that was inside the plane's square when it crossed it (vf6).
//
// Unk_020a6f64 (vtable 0x020e1f98), derived from the kept objects of src/unk_02074d0c.cpp, made by overlay 2: the
// ids of seven names (unk_0C..unk_24) and a kind (unk_08). Its vf2 makes a gaTrigger from a name, a position, three
// rows and a Lua table: kind 0 reads "CameraName" (an id), kind 1 "CamMode" (which of the seven names, 4 when none or
// "left"), kind 2 "NewFOV" and "LERPDuration" (numbers); it hands the trigger to overlay 2's data_ov002_0212e518 and
// returns 0, or 1 when the table lacks what the kind needs.
// The functions come in the reverse of their order here. Names are placeholders except gaTrigger.
#include <nitro.h>

#include "unk_020069b8.h"
#include "unk_02053a78.h"
#include "unk_020578d4.h"
#include "unk_020a6154.h"
#include "unk_020a6a88.h"
#include "unk_020a6b1c.h"

#include <nitro/code32.h>

struct Unk_ov002_0212e518;
extern "C" Unk_ov002_0212e518* data_ov002_0212e518;

// The kept objects' base (src/unk_02074d0c.cpp; vtable 0x020e03c8, slot 2 pure).
struct Unk_020e03b8_V {
    // REVISIT: a byte the derived class's constructor sets to 1 between the two vtable stores, so set here; src/unk_02074d0c.cpp's
    // declaration has no fields.
    u8 unk_04;
    Unk_020e03b8_V() : unk_04(1) {}
    virtual ~Unk_020e03b8_V() {}
    virtual BOOL vf2(const char* name, const VecFx32* pos, const VecFx32* r0, const VecFx32* r1, const VecFx32* r2,
                     Unk_02053a78* t) = 0;
};

extern "C" void func_ov002_02110230(Unk_ov002_0212e518* p, Unk_020a6154* t);

// REVISIT: a class template's static member stands for the guarded pool (its __sinit tests data_020ffca0); what
// the original's template was is not known. Its name is written in the initializer: the ROM's pool has "gaTrigger"
// last, where the __sinit's strings go (an inline function's string would be a data item of its own).
// REVISIT: the byte vf10/vf11 read and write (data_020ffc9c) comes after the pool in .bss, which a plain static member
// (sorted with the file's other data, smallest first) does not give; as a class template's static it does.
template <class T>
struct Unk_020a6b5c_Flag {
    static u8 s_unk;
};

template <class T>
u8 Unk_020a6b5c_Flag<T>::s_unk;

template <class T>
struct Unk_020a6b5c_Pool {
    static Unk_020fbef4 s_pool;
};

template <class T>
Unk_020fbef4 Unk_020a6b5c_Pool<T>::s_pool(0x38, "gaTrigger");

struct gaTrigger : Unk_020a6154 {
    Unk_020a6a88 unk_80;
    Unk_020a6b1c unk_F4;

    // REVISIT: Unk_020a6f64::vf2 reads its part through this; written as &g->unk_F4 the part and the kind swap
    // callee-saved registers (a value from an inline function counts as given later).
    Unk_020a6b1c* getPart() { return &unk_F4; }

    gaTrigger(const char* name, const MtxFx43* m) : Unk_020a6154(name, m), unk_80(m), unk_F4(this, name, m) {}
    virtual ~gaTrigger() {}
    virtual void vf2(const VecFx32* v) {
        Unk_020a6154::vf2(v);
        unk_80.func_020a68b4(v);
        unk_F4.func_020a6ad0(v);
    }
    virtual void vf3(const MtxFx43* m) {
        Unk_020a6154::vf3(m);
        unk_F4.func_020a6acc(m);
    }
    virtual void vf4(fx32 s) { unk_80.func_020a68d0(); }
    virtual void vf5(int i, const VecFx32* v) {
        unk_80.func_020a6a18(i, v);
        unk_78 &= ~(1 << i);
    }
    virtual void vf6(int i, const VecFx32* v) {
        if (unk_7E_0) {
            s32 bit = 1 << i;
            u8 b = 0;
            if (unk_80.func_020a68d4(v, i, &b)) {
                if (!(unk_78 & bit)) {
                    unk_F4.func_020a6ae4(i);
                    unk_78 |= bit;
                } else {
                    unk_F4.func_020a6ae0(i);
                }
            } else if (unk_78 & bit) {
                unk_78 &= ~bit;
                unk_F4.func_020a6adc(i);
            }
        } else {
            unk_78 = 0;
        }
    }
    virtual void vf8() {
        Unk_020a6154::vf8();
        unk_80.func_020a674c(&unk_40);
        unk_F4.func_020a6ad4(&unk_40);
        unk_78 = 0;
    }
    virtual void vf7() { unk_F4.func_020a6ad8(); }
    virtual void vf9(const MtxFx43* m) { unk_80.vf0(m); }
    virtual u8 vf10() { return Unk_020a6b5c_Flag<gaTrigger>::s_unk; }
    virtual void vf11(u8 v) { Unk_020a6b5c_Flag<gaTrigger>::s_unk = v; }

    static void* operator new(size_t size) {
        return func_0207a784(&Unk_020a6b5c_Pool<gaTrigger>::s_pool, size, size);
    }
    static void operator delete(void* p, size_t size) {
        func_0207a6e4(&Unk_020a6b5c_Pool<gaTrigger>::s_pool, p, size, size);
    }
};

struct Unk_020a6f64 : Unk_020e03b8_V {
    s32 unk_08;
    Unk_020069b8_T<Unk_020f35fc> unk_0C;
    Unk_020069b8_T<Unk_020f35fc> unk_10;
    Unk_020069b8_T<Unk_020f35fc> unk_14;
    Unk_020069b8_T<Unk_020f35fc> unk_18;
    Unk_020069b8_T<Unk_020f35fc> unk_1C;
    Unk_020069b8_T<Unk_020f35fc> unk_20;
    Unk_020069b8_T<Unk_020f35fc> unk_24;

    Unk_020a6f64(s32 kind);
    virtual ~Unk_020a6f64() {}
    virtual BOOL vf2(const char* name, const VecFx32* pos, const VecFx32* r0, const VecFx32* r1, const VecFx32* r2,
                     Unk_02053a78* t);
};

Unk_020a6f64::Unk_020a6f64(s32 kind)
    : unk_08(kind), unk_0C("follow"), unk_10("bonnet"), unk_14("bumper"), unk_18("left"),
      unk_1C("right"), unk_20("back"), unk_24("front") {}

BOOL Unk_020a6f64::vf2(const char* name, const VecFx32* pos, const VecFx32* r0, const VecFx32* r1,
                       const VecFx32* r2, Unk_02053a78* t) {
    MtxFx43 m;
    m.m[0][0] = r0->x;
    m.m[0][1] = r0->y;
    m.m[0][2] = r0->z;
    m.m[1][0] = r1->x;
    m.m[1][1] = r1->y;
    m.m[1][2] = r1->z;
    m.m[2][0] = r2->x;
    m.m[2][1] = r2->y;
    m.m[2][2] = r2->z;
    m.m[3][0] = pos->x;
    m.m[3][1] = pos->y;
    m.m[3][2] = pos->z;
    gaTrigger* g = new gaTrigger(name, &m);
    Unk_020a6b1c* part = g->getPart();
    switch (unk_08) {
    case 0:
        if (t->has("CameraName")) {
            Unk_020069b8_T<Unk_020f35fc> id(t->getString("CameraName"));
            part->func_020a6ae8(0);
            part->func_020a6b04(id);
        } else {
            delete g;
            g = 0;
        }
        break;
    case 1: {
        s32 kind = 4;
        if (t->has("CamMode")) {
            Unk_020069b8_T<Unk_020f35fc> id(t->getString("CamMode"));
            if (id == unk_0C) {
                kind = 1;
            } else if (id == unk_10) {
                kind = 2;
            } else if (id == unk_14) {
                kind = 3;
            } else if (id == unk_18) {
                kind = 4;
            } else if (id == unk_1C) {
                kind = 5;
            } else if (id == unk_20) {
                kind = 6;
            } else if (id == unk_24) {
                kind = 7;
            }
        }
        part->func_020a6ae8(kind);
        break;
    }
    case 2:
        if (t->has("NewFOV") || !t->has("LERPDuration")) {
            g->unk_F4.func_020a6af0(t->getNumber("NewFOV"), t->getNumber("LERPDuration"));
        } else {
            delete g;
            g = 0;
        }
        break;
    default:
        delete g;
        g = 0;
        break;
    }
    if (g == 0) {
        return TRUE;
    }
    func_ov002_02110230(data_ov002_0212e518, g);
    return FALSE;
}
