// Overlay 2, 0x0211e7ac..0x0211f2e4 (.text), 0x0212d92c..0x0212da6c (.data), 0x0212c550..0x0212c6f8 (.init, the
// __sinit), 0x0212e5dc..0x0212e668 (.bss), DTCM .bss 0x027e0bb0: one translation unit, all ARM code.
//
// Unk_027e0bb0 (data_027e0bb0, made and deleted in src/unk_02091efc.cpp): a list of pointers (overlay 2's
// 0x021103fc, 0x021105a8 and 0x0211086c remove and add them) and the kinds of trigger the track's Lua tables can name.
// Its constructor registers seven handlers in the kept objects of src/unk_02074d0c.cpp (data_020fbf90) and its
// destructor removes them: "FixedCamera" (the FOV handler, 0x021239c8), "CameraTrigger", "CarCamTrigger",
// "CameraFovTrigger" (main's CameraTriggerHandler), "SoundSource" (0x0211e76c), "ChallengeFinishLine" and
// "ChallengeFinishBox" (this file's two handlers). Those two make triggers of this file's two classes, as main's
// gaTrigger (src/unk_020a6b5c.cpp): a plane with a part at 0xf4 (Unk_ov002_0211f014) and a box with a marker at 0xf0
// (Unk_ov002_0211edf4), each in a pool of its own, with an optional "CullIndex".
// This file's own functions come in the reverse of their order here, as the compiler places them; the two trigger
// classes' come after them (see the REVISIT at the classes). See
// docs/2026-12-10_object_ov002_0211e7ac_notes.md. Names are placeholders except where the code shows what a thing is.
#include <nitro.h>
#include <list>

#include "unk_020069b8.h"
#include "unk_02053a78.h"
#include "unk_020578d4.h"
#include "unk_020a6154.h"
#include "unk_020a6a88.h"

#include <nitro/code32.h>

// ---- what the unit uses from elsewhere (dsd's names) ----

struct Unk_ov002_0212e518;
struct gaTrigger;

// The kept objects' base (src/unk_02074d0c.cpp; vtable 0x020e03c8, slot 2 pure), as src/unk_020a6b5c.cpp has it.
struct Unk_020e03b8_V {
    // REVISIT: a byte the derived classes' constructors set to 1 between the two vtable stores, as in
    // src/unk_020a6b5c.cpp.
    u8 unk_04;
    Unk_020e03b8_V() : unk_04(1) {}
    virtual ~Unk_020e03b8_V() {}
    virtual BOOL vf2(const char* name, const VecFx32* pos, const VecFx32* r0, const VecFx32* r1, const VecFx32* r2,
                     LuaRef* t) = 0;
};

// The kept objects by name (src/unk_02074d0c.cpp, 0x18 bytes); only what this file calls.
struct Unk_020e03b8 {
    u8 unk_04[0x14];

    Unk_020e03b8();
    virtual ~Unk_020e03b8();
    void func_02074d0c(const char* name);
    void func_02074d58(const char* name, Unk_020e03b8_V* v);
};

// Main's camera trigger handler (src/unk_020a6b5c.cpp, 0x28 bytes).
struct CameraTriggerHandler : Unk_020e03b8_V {
    u8 unk_08[0x20];

    CameraTriggerHandler(s32 kind);
    virtual ~CameraTriggerHandler();
    virtual BOOL vf2(const char* name, const VecFx32* pos, const VecFx32* r0, const VecFx32* r1, const VecFx32* r2,
                     LuaRef* t);
};

// Overlay 2's "SoundSource" handler (12 bytes; 0x0211e660..0x0211e7ac is its object).
struct Unk_ov002_0211e76c : Unk_020e03b8_V {
    u32 unk_08;

    Unk_ov002_0211e76c();
    virtual ~Unk_ov002_0211e76c();
    virtual BOOL vf2(const char* name, const VecFx32* pos, const VecFx32* r0, const VecFx32* r1, const VecFx32* r2,
                     LuaRef* t);
};

// Overlay 2's "FOV" handler (8 bytes; its object is 0x021239c8..0x02123a88, vtable 0x0212dcb8). Its constructor is
// inlined here.
struct FixedCameraHandler : Unk_020e03b8_V {
    FixedCameraHandler() {}
    virtual ~FixedCameraHandler();
    virtual BOOL vf2(const char* name, const VecFx32* pos, const VecFx32* r0, const VecFx32* r1, const VecFx32* r2,
                     LuaRef* t);
};

// The box (src/unk_020a6218.cpp).
struct Unk_020a64d8 {
    MtxFx43 unk_04;
    MtxFx43 unk_34;
    fx32 unk_64;
    fx32 unk_68;
    fx32 unk_6C;

    Unk_020a64d8(const MtxFx43* m);
    virtual void vf0(const MtxFx43* m);
    void func_020a6278(const MtxFx43* m);
    void func_020a627c(fx32 s);
    void func_020a63a8(const VecFx32* v);
    BOOL func_020a63fc(const VecFx32* v, int i, u8* out);
    void func_020a64d4();
};

// The box trigger's marker (src/unk_020a7228.cpp; its base is overlay 2's Unk_ov002_0210f624).
struct Unk_020a72a4 {
    u8 unk_04[0xc];

    // REVISIT: main declares the last two parameters as int; the box trigger passes its name and matrix.
    Unk_020a72a4(Unk_020a6154* a, int b, int c);
    virtual ~Unk_020a72a4();
    void func_020a7228();
    void func_020a7234(const MtxFx43* m);
    void func_020a7250(int i);
    void func_020a7254(int i);
    void func_020a7258(int i);
};

// The plane trigger's part (4 bytes). REVISIT: main's functions for it (src/unk_020a7318.cpp) are empty and have C
// names; what the part is, is not known.
struct Unk_ov002_0211f014_F4 {
    u32 unk_00;
};

extern "C" {
extern Unk_ov002_0212e518* data_ov002_0212e518;
extern Unk_020e03b8* data_020fbf90;

void func_0207a668(Unk_020fbef4* pool);
void func_020a7318(Unk_ov002_0211f014_F4* p, const MtxFx43* m);
void func_020a731c(Unk_ov002_0211f014_F4* p, const VecFx32* v);
void func_020a7320(Unk_ov002_0211f014_F4* p, const MtxFx43* m);
void func_020a7324(Unk_ov002_0211f014_F4* p);
void func_020a7328(Unk_ov002_0211f014_F4* p, int i);
void func_020a732c(Unk_ov002_0211f014_F4* p, int i);
void func_020a7330(Unk_ov002_0211f014_F4* p, int i);
void func_020a7334(Unk_ov002_0211f014_F4* p, Unk_020a6154* base, const char* name, const MtxFx43* m);
// REVISIT: members of the marker's base, Unk_ov002_0210f624.
void func_ov002_0210f0e8(Unk_020a72a4* p, const MtxFx43* m);
void func_ov002_0210f104(Unk_020a72a4* p, const VecFx32* v);
void func_ov002_02110230(Unk_ov002_0212e518* p, Unk_020a6154* t);
}

static inline Unk_020e03b8* Unk_020e03b8_getInstance() {
    if (data_020fbf90 == 0) {
        data_020fbf90 = new Unk_020e03b8();
    }
    return data_020fbf90;
}

// ---- the unit ----

// REVISIT: the two trigger classes are written as class templates (with a dummy parameter) because the ROM has
// their functions after all of this file's own, each deleting destructor (D0) last and in reverse order, with
// std::string's destructor inlined in it, which is how class templates' members come out here (instantiated at the end
// of the unit). Main's gaTrigger may be one instance of the same template; what the original was is not known.
// REVISIT: each class's pool (one block, named "gaTrigger") and the byte vf10/vf11 read and write are its static
// members. That gives the ROM's .bss (0x0212e5dc..0x0212e668): main's pool's destructor-chain entry, then for the box
// and then the plane the chain entry, the pool and the byte, then the guards. Templates' static members come out per
// template in the reverse of the order the templates are defined in, which is why the plane is defined first and
// main's pool's template last; what the original had is not known.

// The plane trigger (0xf8 bytes, vtable 0x0212d954).
template <int N>
struct Unk_ov002_0211f014_T : Unk_020a6154 {
    Unk_020a6a88 unk_80;
    Unk_ov002_0211f014_F4 unk_F4;

    Unk_ov002_0211f014_T(const char* name, const MtxFx43* m) : Unk_020a6154(name, m), unk_80(m) {
        func_020a7334(&unk_F4, this, name, m);
    }
    virtual ~Unk_ov002_0211f014_T() {}
    virtual void vf2(const VecFx32* v) {
        Unk_020a6154::vf2(v);
        unk_80.func_020a68b4(v);
        func_020a731c(&unk_F4, v);
    }
    virtual void vf3(const MtxFx43* m) {
        Unk_020a6154::vf3(m);
        func_020a7318(&unk_F4, m);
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
                    func_020a7330(&unk_F4, i);
                    unk_78 |= bit;
                } else {
                    func_020a732c(&unk_F4, i);
                }
            } else if (unk_78 & bit) {
                unk_78 &= ~bit;
                func_020a7328(&unk_F4, i);
            }
        } else {
            unk_78 = 0;
        }
    }
    virtual void vf8() {
        Unk_020a6154::vf8();
        unk_80.func_020a674c(&unk_40);
        func_020a7320(&unk_F4, &unk_40);
        unk_78 = 0;
    }
    virtual void vf7() { func_020a7324(&unk_F4); }
    virtual void vf9(const MtxFx43* m) { unk_80.vf0(m); }
    virtual u8 vf10() { return s_unk; }
    virtual void vf11(u8 v) { s_unk = v; }

    static void* operator new(size_t size) {
        return func_0207a784(&s_pool, size, size);
    }
    static void operator delete(void* p, size_t size) {
        func_0207a6e4(&s_pool, p, size, size);
    }

    static Unk_020fbef4 s_pool;
    static u8 s_unk;
};

template <int N>
Unk_020fbef4 Unk_ov002_0211f014_T<N>::s_pool(1, "gaTrigger");

template <int N>
u8 Unk_ov002_0211f014_T<N>::s_unk;

typedef Unk_ov002_0211f014_T<0> Unk_ov002_0211f014;

// The box trigger (0x100 bytes, vtable 0x0212d98c).
template <int N>
struct Unk_ov002_0211edf4_T : Unk_020a6154 {
    Unk_020a64d8 unk_80;
    Unk_020a72a4 unk_F0;

    Unk_ov002_0211edf4_T(const char* name, const MtxFx43* m)
        : Unk_020a6154(name, m), unk_80(m), unk_F0(this, (int)name, (int)m) {}
    virtual ~Unk_ov002_0211edf4_T() {}
    virtual void vf2(const VecFx32* v) {
        Unk_020a6154::vf2(v);
        unk_80.func_020a63a8(v);
        func_ov002_0210f104(&unk_F0, v);
    }
    virtual void vf3(const MtxFx43* m) {
        Unk_020a6154::vf3(m);
        func_ov002_0210f0e8(&unk_F0, m);
    }
    virtual void vf4(fx32 s) { unk_80.func_020a627c(s); }
    virtual void vf5(int i, const VecFx32* v) {
        unk_80.func_020a64d4();
        unk_78 &= ~(1 << i);
    }
    virtual void vf6(int i, const VecFx32* v) {
        if (unk_7E_0) {
            s32 bit = 1 << i;
            u8 b = 0;
            if (unk_80.func_020a63fc(v, i, &b)) {
                if (!(unk_78 & bit)) {
                    unk_F0.func_020a7258(i);
                    unk_78 |= bit;
                } else {
                    unk_F0.func_020a7254(i);
                }
            } else if (unk_78 & bit) {
                unk_78 &= ~bit;
                unk_F0.func_020a7250(i);
            }
        } else {
            unk_78 = 0;
        }
    }
    virtual void vf8() {
        Unk_020a6154::vf8();
        unk_80.func_020a6278(&unk_40);
        unk_F0.func_020a7234(&unk_40);
        unk_78 = 0;
    }
    virtual void vf7() { unk_F0.func_020a7228(); }
    virtual void vf9(const MtxFx43* m) { unk_80.vf0(m); }
    virtual u8 vf10() { return s_unk; }
    virtual void vf11(u8 v) { s_unk = v; }

    static void* operator new(size_t size) {
        return func_0207a784(&s_pool, size, size);
    }
    static void operator delete(void* p, size_t size) {
        func_0207a6e4(&s_pool, p, size, size);
    }

    static Unk_020fbef4 s_pool;
    static u8 s_unk;
};

template <int N>
Unk_020fbef4 Unk_ov002_0211edf4_T<N>::s_pool(1, "gaTrigger");

template <int N>
u8 Unk_ov002_0211edf4_T<N>::s_unk;

typedef Unk_ov002_0211edf4_T<0> Unk_ov002_0211edf4;

// Main's gaTrigger pool (data_020ffc70, src/unk_020a6b5c.cpp). The destructor clears it, so this unit's __sinit
// makes it too (under main's guard, data_020ffca0); the link keeps main's copy of it.
template <class T>
struct Unk_020a6b5c_Pool {
    static Unk_020fbef4 s_pool;
};

template <class T>
Unk_020fbef4 Unk_020a6b5c_Pool<T>::s_pool(0x38, "gaTrigger");

// The trigger's "CullIndex", when its table has one.
// REVISIT: a function template stands for the four separate "CullIndex" strings (the strings of an inline function
// with external linkage are data items of their own, one pair per instance); what the original had is not known.
template <class T>
inline void Unk_ov002_0211e7ac_setCull(T* g, LuaRef* t) {
    if (t->has("CullIndex")) {
        int i = t->getNumber("CullIndex");
        if (i >= 0) {
            g->func_020a60a0(i >> FX32_SHIFT);
        }
    }
}

// The "ChallengeFinishLine" handler (vtable 0x0212d940): a plane trigger.
struct Unk_ov002_0211eb14 : Unk_020e03b8_V {
    virtual ~Unk_ov002_0211eb14();
    virtual BOOL vf2(const char* name, const VecFx32* pos, const VecFx32* r0, const VecFx32* r1, const VecFx32* r2,
                     LuaRef* t);
};

// The "ChallengeFinishBox" handler (vtable 0x0212d92c): a box trigger.
struct Unk_ov002_0211eb5c : Unk_020e03b8_V {
    virtual ~Unk_ov002_0211eb5c();
    virtual BOOL vf2(const char* name, const VecFx32* pos, const VecFx32* r0, const VecFx32* r1, const VecFx32* r2,
                     LuaRef* t);
};

// What the list holds. REVISIT: its callers (0x021103fc, 0x021105a8, 0x0211086c) are not decompiled.
struct Unk_027e0bb0_Elem;

struct Unk_027e0bb0 {
    std::list<Unk_027e0bb0_Elem*> unk_00;

    Unk_027e0bb0();
    ~Unk_027e0bb0();
    void func_ov002_0211e7b0(Unk_027e0bb0_Elem* e);
    void func_ov002_0211e80c(Unk_027e0bb0_Elem* e);
};

// The one Unk_027e0bb0 (src/unk_02091efc.cpp makes and deletes it), in DTCM.
// REVISIT: that this object defines it is read from the DTCM order and the constructor's place (docs/
// 2026-12-10_dtcm_notes.md), not shown.
#include <nitro/dtcm_begin.h>
Unk_027e0bb0* data_027e0bb0;
#include <nitro/dtcm_end.h>

// REVISIT: main calls it by address (src/unk_02091efc.cpp); it does nothing.
extern "C" void func_ov002_0211e7ac(Unk_027e0bb0* p);

BOOL Unk_ov002_0211eb5c::vf2(const char* name, const VecFx32* pos, const VecFx32* r0, const VecFx32* r1, const VecFx32* r2,
                                LuaRef* t) {
    MtxFx43 m;
    m.m[3][0] = pos->x;
    m.m[3][1] = pos->y;
    m.m[3][2] = pos->z;
    m.m[0][0] = r0->x;
    m.m[0][1] = r0->y;
    m.m[0][2] = r0->z;
    m.m[2][0] = r2->x;
    m.m[2][1] = r2->y;
    m.m[2][2] = r2->z;
    m.m[1][0] = r1->x;
    m.m[1][1] = r1->y;
    m.m[1][2] = r1->z;
    Unk_ov002_0211edf4* g = new Unk_ov002_0211edf4(name, &m);
    Unk_ov002_0211e7ac_setCull(g, t);
    func_ov002_02110230(data_ov002_0212e518, g);
    return FALSE;
}

BOOL Unk_ov002_0211eb14::vf2(const char* name, const VecFx32* pos, const VecFx32* r0, const VecFx32* r1, const VecFx32* r2,
                                LuaRef* t) {
    MtxFx43 m;
    m.m[3][0] = pos->x;
    m.m[3][1] = pos->y;
    m.m[3][2] = pos->z;
    m.m[0][0] = r0->x;
    m.m[0][1] = r0->y;
    m.m[0][2] = r0->z;
    m.m[2][0] = r2->x;
    m.m[2][1] = r2->y;
    m.m[2][2] = r2->z;
    m.m[1][0] = r1->x;
    m.m[1][1] = r1->y;
    m.m[1][2] = r1->z;
    Unk_ov002_0211f014* g = new Unk_ov002_0211f014(name, &m);
    Unk_ov002_0211e7ac_setCull(g, t);
    func_ov002_02110230(data_ov002_0212e518, g);
    return FALSE;
}

Unk_ov002_0211eb5c::~Unk_ov002_0211eb5c() {}

Unk_ov002_0211eb14::~Unk_ov002_0211eb14() {}

Unk_027e0bb0::Unk_027e0bb0() {
    Unk_020e03b8* r = Unk_020e03b8_getInstance();
    r->func_02074d58("FixedCamera", new FixedCameraHandler());
    r->func_02074d58("CameraTrigger", new CameraTriggerHandler(0));
    r->func_02074d58("CarCamTrigger", new CameraTriggerHandler(1));
    r->func_02074d58("CameraFovTrigger", new CameraTriggerHandler(2));
    r->func_02074d58("SoundSource", new Unk_ov002_0211e76c());
    r->func_02074d58("ChallengeFinishLine", new Unk_ov002_0211eb14());
    r->func_02074d58("ChallengeFinishBox", new Unk_ov002_0211eb5c());
}

Unk_027e0bb0::~Unk_027e0bb0() {
    Unk_020e03b8* r = Unk_020e03b8_getInstance();
    r->func_02074d0c("ChallengeFinishBox");
    r->func_02074d0c("ChallengeFinishLine");
    r->func_02074d0c("SoundSource");
    r->func_02074d0c("CameraFovTrigger");
    r->func_02074d0c("CarCamTrigger");
    r->func_02074d0c("CameraTrigger");
    r->func_02074d0c("FixedCamera");
    delete data_020fbf90;
    data_020fbf90 = 0;
    func_0207a668(&Unk_020a6b5c_Pool<gaTrigger>::s_pool);
}

void Unk_027e0bb0::func_ov002_0211e80c(Unk_027e0bb0_Elem* e) {
    unk_00.push_back(e);
}

void Unk_027e0bb0::func_ov002_0211e7b0(Unk_027e0bb0_Elem* e) {
    for (std::list<Unk_027e0bb0_Elem*>::iterator it = unk_00.begin(); it != unk_00.end(); ++it) {
        if (*it == e) {
            unk_00.erase(it);
            return;
        }
    }
}

void func_ov002_0211e7ac(Unk_027e0bb0* p) {}
