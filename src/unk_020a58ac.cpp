// 0x020a0444..0x020a6050 (.text), 0x020e1e68..0x020e1f48 (.data: the wheels' turn cap and the string pool):
// Unk_020a58ac (src/unk_020a58ac.h), the vehicle's physics, ARM. One translation unit: the string pool runs from the
// surfaces' names (no code loads them) to "desert", "rally" and "vector length error" without a gap, and 0x020a5ca4
// (operator*), which only the physics functions call, sits among the template copies at the end.
//
// The constructor clears the fields, reserves room for four hits in each of the 16 hit lists, sets unk_3FA or unk_3FB
// when the id is "desert" or "rally", then calls func_020a2e18 and seeds the generator with 0. func_020a5528 resets
// most fields; func_020a5320 is the per-frame step, which calls the physics steps (func_020a074c .. func_020a25a8).
// See docs/2026-12-09_object_020a0330_notes.md.
//
// One function does not match yet: 0x020a0a74 is linked as the ROM's instructions (an `asm` body in
// src/asm/unk_020a58ac/, made by windows/asm_func.py); its C draft is under NONMATCHING
// (`python windows/match.py compile src/unk_020a58ac.cpp <dir> -DNONMATCHING`).
#include <nitro.h>

// The object has no data of src/unk_020069b8.h's func_02044db4.
#define UNK_020069B8_NO_FUNC_02044DB4
#include "unk_020a58ac.h"
#include "unk_020e54c0.h"
#include "unk_020ffca8_car.h"

// The collision world's interface (src/unk_0205e334.h); only its slot 10 is called here.
struct Unk_020debe8 {
    virtual ~Unk_020debe8();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9(u32 mask, u32 exclude);
    virtual void vf10(const Unk_0205d438_Seg* seg, std::vector<Unk_0205d438_Hit>* hits);
    virtual void vf11();
};
template <class T>
struct Unk_020dec44_T {
    static T* s_instance;
};

#include <nitro/code32.h>

// A field triple (unk_228.., unk_264..) as a vector.
#define V3(f) (*(Unk_020738a0_Vec*)&(f))

// a / b, 0 when b is 0 (both read before the test).
static inline fx32 func_020a0350_div(fx32 a, fx32 b) {
    return b == 0 ? 0 : FX_Div(a, b);
}

extern "C" s32 data_020dd388;

// .data 0x020e1e68 (0x333): the cap of the wheels' turn that 0x020a25a8 gives overlay 2's object.
fx32 data_020e1e68 = 0x333;

// An angle in fx32 radians as an FX_SinIdx/FX_CosIdx index (0x6488: 2 pi); src/unk_02046e5c.cpp has the same helper.
static inline int func_020a25a8_radToIdx(fx32 rad) {
    BOOL neg = rad < 0 ? TRUE : FALSE;
    if (neg) {
        rad = -rad;
    }
    rad = FX_ModS32(rad, 0x6488);
    if (neg) {
        rad = 0x6488 - rad;
    }
    return rad * 0xffff / 0x6488;
}

// The vehicles' settings (src/unk_020a863c.cpp); only func_020a87f4 is called here.
struct Unk_020ffca8 {
    BOOL func_020a863c(int i, Unk_020ffca8_Surface* out);
    const Unk_020ffca8_Car* func_020a87f4(const Unk_020069b8& name);
};
extern Unk_020ffca8* data_020ffca8;

// The Rumble Pak's requests (src/unk_020a759c.cpp), made on first use.
struct Unk_020a79ac {
    u8 unk_00[0x48];
    Unk_020a79ac();
};
// 0x68 bytes, made on first use (src/unk_020052cc.cpp has the same stand-in).
struct Unk_0203ddb0 {
    u8 unk_00[0x50];
    u8 unk_50[0x68 - 0x50];
    Unk_0203ddb0();
};
struct Unk_027e0bac {
    u8 unk_00[0x2c];
    u8 unk_2C;
};
extern "C" {
extern Unk_020a79ac* data_020ffca4;
extern Unk_0203ddb0* data_020f35dc;
extern Unk_027e0bac* data_027e0bac;
void func_020a7614(Unk_020a79ac* p, s32 a);
void func_020a76c8(Unk_020a79ac* p);
void func_020a78cc(Unk_020a79ac* p, s32 a);
void func_020a78ec(Unk_020a79ac* p, s32 a);
}
#include "unk_020f35d0.h"

static inline Unk_020a79ac* Unk_020a79ac_getInstance() {
    if (data_020ffca4 == 0) {
        data_020ffca4 = new Unk_020a79ac();
    }
    return data_020ffca4;
}

static inline Unk_0203ddb0* Unk_0203ddb0_getInstance() {
    if (data_020f35dc == 0) {
        data_020f35dc = new Unk_0203ddb0();
    }
    return data_020f35dc;
}

// Called, not inlined, by func_020a5024_project (0x020a5024, 0x020a17c0).
Unk_020738a0_Vec func_020a2190(const Unk_020738a0_Vec& a, const Unk_020738a0_Vec& b);
Unk_020738a0_Vec func_020a21d0(const Unk_020738a0_Vec& v, fx32 s);

// v without its part along n (n is a unit vector; v itself when n is zero).
// Inlined into its callers (0x020a5024, 0x020a17c0), the calls inside it are not: the copy constructor, dot,
// 0x020a21d0 and 0x020a2190 stay calls. The compiler does not inline a call inside a function it inlines, which is
// also why func_020a5320 calls normalize, cross and operator= (Unk_020a58ac_Mtx::fixRow).
static inline Unk_020738a0_Vec func_020a5024_project(const Unk_020738a0_Vec& v, const Unk_020738a0_Vec& n) {
    if (n.x == 0 && n.y == 0 && n.z == 0) {
        return v;
    }
    return func_020a2190(v, func_020a21d0(n, n.dot(v)));
}

// v scaled by k (0x020a49a0, and 0x020a17c0 for n * 15).
static inline Unk_020738a0_Vec func_020a49a0_scale(const Unk_020738a0_Vec& v, fx32 k) {
    return Unk_020738a0_Vec(FX_Mul(v.x, k), FX_Mul(v.y, k), FX_Mul(v.z, k));
}

// What the asm bodies call or load by their symbol names (mangled C++ names, which C++ cannot spell, declared as C
// names so that the assembler takes them as they are). Members of Unk_020a58ac are called by their short names.
extern "C" {
void _Znwm();
void _ZN12Unk_020a79acC1Ev();
void _ZNSt13__vec_deleterI16Unk_0205d438_HitSaIS0_EE12erase_at_endEmN10Metrowerks8int2typeILi0EEE();
}



// The surfaces' names: the first strings of the pool, which no code loads (the link left the table out).
static const char* s_surfaceNames[] = {
    "SURFACE_Unknown", "SURFACE_Tarmac", "SURFACE_Grass", "SURFACE_Gravel", "SURFACE_Sand", "SURFACE_Rumble",
    "SURFACE_Dirt", "SURFACE_Wood", "SURFACE_SpeedBoost", "SURFACE_SpeedTrap", "SURFACE_LoopDeLoop", "SURFACE_Count",
};

// The order of the functions. The compiler defers each function to the end of the file and then writes them in the
// reverse of their order here, so the source had them highest address first; whether a call is inlined depends on
// it. An `asm` function is written at once, though, ahead of all the deferred ones. So while some functions are asm,
// the source is in runs: each run of C functions highest address first, as the original, and the runs and asm
// functions in the ROM's order, with `#pragma defer_codegen off` around the asm ones. A function defined while it is
// off makes the compiler write the functions deferred so far, then that one, then the template copies those needed
// (tested). The copies must stay at the end, after the constructor: the run written early (0x020a074c, 0x020a0444)
// needs none, but a break after 0x020a2f1c or 0x020a3fe4 would move vector<unsigned long>'s copies or operator*
// forward (and change how vec_deleter<Hit>::allocate compiles). So everything after the asm function is one run, and
// 0x020a17c0, 0x020a15f0, 0x020a1550 and 0x020a13e8, which come right after it in the ROM, are the last functions of
// the file. Once it matches, the source goes back to one order. The NONMATCHING build leaves the pragmas out.

// 0x020a074c, OK (step 1 of func_020a5320): the surface most wheels are on (unk_244[i]->unk_44; -1 none) scales the
// vehicle's surface numbers (unk_000 into unk_018); surfaces 4, 7, 8, 9 and 10 under any wheel set flags (rumble,
// unk_368, unk_369, unk_36A, unk_36B).
void Unk_020a58ac::func_020a074c() {
    s32 best = -1;
    u8 f4 = 0;
    u8 f7 = 0;
    u8 f8 = 0;
    u8 f9 = 0;
    u8 f10 = 0;
    u32 bestCount = 0;
    for (s32 t = -1; t < 12; t++) {
        u32 count = 0;
        for (u32 i = 0; i < 4; i++) {
            s32 s = unk_244[i]->unk_44;
            if (s == t) {
                count++;
            }
            if (s == 4) {
                f4 = 1;
            } else if (s == 7) {
                f7 = 1;
            } else if (s == 8) {
                f8 = 1;
            } else if (s == 9) {
                f9 = 1;
            } else if (s == 10) {
                f10 = 1;
            }
        }
        if (count > bestCount) {
            best = t;
            bestCount = count;
        }
    }
    Unk_020a79ac* r = Unk_020a79ac_getInstance();
    if (f4) {
        func_020a78ec(r, unk_220);
    } else if (unk_308->unk_4C > 0) {
        func_020a78cc(r, unk_220);
    } else {
        func_020a76c8(r);
    }
    Unk_020ffca8_Surface surf;
    if (data_020ffca8->func_020a863c(best, &surf)) {
        unk_018.unk_00 = FX_Mul(unk_000.unk_00, surf.sideFriction);
        unk_018.unk_04 = FX_Mul(unk_000.unk_04, surf.steerWhenFast);
        unk_018.unk_08 = FX_Mul(unk_000.unk_08, surf.steerWhenSlow);
        unk_018.unk_0C = FX_Mul(unk_000.unk_0C, surf.angularFrictionYGround);
        unk_018.unk_10 = surf.normalDrivingFriction;
    } else {
        unk_018 = unk_000;
    }
    if (f7) {
        if (unk_328 != unk_3BC) {
            Unk_020f35d0* o = data_020f35d0;
            o->func_0203d16c(Unk_0203ddb0_getInstance()->unk_50);
            data_027e0bac->unk_2C = 1;
        }
        unk_328 = unk_3BC;
    }
    unk_368 = f7;
    if (f8) {
        if (!unk_369) {
            unk_320 = unk_31C;
        }
        unk_369 = 1;
    }
    if (unk_369 && f7) {
        unk_369 = 0;
    }
    unk_36A = f9;
    unk_36B = f10;
    if (unk_36B) {
        unk_3F4++;
    } else {
        unk_3F4 = 0;
    }
    if (unk_368) {
        return;
    }
    if (!unk_369) {
        unk_328 = FX32_ONE;
    }
}

// 0x020a0444, OK (step 6 of func_020a5320): the pad changes the motion while unk_334 > 8. Left and Right (0x20, 0x10)
// move unk_268 by a step that shrinks each frame (unk_340 *= unk_33C), the first one held deciding the side; B or Down
// (2, 0x80) and, unless A (1) is held, each frame, take row 2 times unk_348 / unk_34C off unk_228 while it still
// points the way it did at the start (unk_350).
void Unk_020a58ac::func_020a0444() {
    if (unk_334 > 8) {
        Unk_020e54c0* pad = data_020e54c0;
        if (!unk_338) {
            unk_340 = unk_344;
            unk_339 = unk_33A = 0;
            unk_350.x = unk_228;
            unk_350.y = unk_22C;
            unk_350.z = unk_230;
            unk_35C = unk_0D4.row2;
        }
        unk_338 = 1;
        if (pad->vf2(0x20)) {
            if (!unk_33A) {
                unk_339 = 1;
            }
            if (unk_339) {
                unk_268 -= unk_340;
                unk_340 = FX_Mul(unk_340, unk_33C);
            }
        }
        if (pad->vf2(0x10)) {
            if (!unk_339) {
                unk_33A = 1;
            }
            if (unk_33A) {
                unk_268 += unk_340;
                unk_340 = FX_Mul(unk_340, unk_33C);
            }
        }
        if (pad->vf2(2) || pad->vf2(0x80)) {
            Unk_020738a0_Vec t(FX_Mul(unk_0D4.row2.x, unk_348), FX_Mul(unk_0D4.row2.y, unk_348),
                               FX_Mul(unk_0D4.row2.z, unk_348));
            Unk_020738a0_Vec v(unk_228 - t.x, unk_22C - t.y, unk_230 - t.z);
            if (v.dot(unk_350) > 0) {
                unk_228 = v.x;
                unk_22C = v.y;
                unk_230 = v.z;
            }
        }
        if (!pad->vf2(1)) {
            Unk_020738a0_Vec t(FX_Mul(unk_0D4.row2.x, unk_34C), FX_Mul(unk_0D4.row2.y, unk_34C),
                               FX_Mul(unk_0D4.row2.z, unk_34C));
            Unk_020738a0_Vec v(unk_228 - t.x, unk_22C - t.y, unk_230 - t.z);
            if (v.dot(unk_350) > 0) {
                unk_228 = v.x;
                unk_22C = v.y;
                unk_230 = v.z;
            }
        }
    } else {
        unk_338 = 0;
    }
}

#ifndef NONMATCHING
#pragma defer_codegen off
#endif

// 0x020a0a74 (called from 0x020a17c0 for each wheel): the wheel's first hit in unk_1B4[i] pushes the body back. The
// wheel's point p moved by this frame's and last frame's matrices gives its velocity; the impulse along the hit's
// normal (with the collision elasticity unk_088, a mass of 10 and an inertia of 2) goes to unk_120 and unk_32C; after
// 8 frames in the air a spin (unk_12C); the normal less 3/4 of the lever arm, flattened and scaled by the depth, to
// unk_10C; the hit's point and normal to unk_148 and unk_13C; a rumble; the list is cleared.
// REVISIT: asm stand-in; the C draft below is close (2026-12-16: windows/normdiff.py 24, 1 with --noregs; size and
// frame as in the ROM). It differs in one stack slot: the compiler's temporary for &unk_1B4[i] (the object clear()
// gets) is at sp+60 where the ROM has it at sp+8 (after rx and rz, before dy), so the slots between move by 4; and
// in J's registers (0x36c..0x3e0). The draft's shape: rx, ry, rz, dx, dy, dz and the s64 ny, nz, nx declared at the
// top (C style), r computed z, y, x, the s64 copies of r declared after the vn clamp, J from named s64 products.
// Every named form of the vector pointer changes the code (clear() then reads the size through it). Earlier notes
// (normdiff 65 then): the moved points
// through an inline helper with an out parameter (its temporaries then get the last stack slots, after J, t, u and w);
// r a copy of a with row 3 taken off in place (x, z, y); the lever arm and the normal as s64 locals (rz, ry, rx then
// nx, nz, ny) before the dot, so the cross is a full 64 x 64 multiply; imp after the cross; FX_Div(c.dot(c)) then
// FX_Inv into locals, added inverse first; J's fields multiplied by f into a Vec added field by field; w a copy of n
// with the lever arm taken off in place; unk_12C, unk_10C and unk_13C added field by field. Not found: the ROM builds
// r z, y, x and sign-extends r after imp's product (every source that does so moves this to r7 and spills 24 more
// bytes, unless `-(unk_088 + 1)` is a local, which gives other differences: normdiff about 210), and it multiplies J's
// fields y, z, x with x rounded and stored first. Also tried without effect (2026-12-16, ~250 variants): the cross in
// an inline helper with r as its own s64 locals (544..568); r sign-extended late (s64 locals after the clamp, after
// imp, or at the top; `(s64)` casts at the cross; each in all 6 r orders: 270..480); every order of the r subtractions
// and of the s64 r / n declarations, n declared before r, v or inv; r built by the constructor, field by field or
// through a `const&` to row 3; r before d; the hit in a one-field struct, `std::vector&` for the hits, n as a
// reference; imp's coefficient as a local or an inline getter (`FX_Mul(vn, -(unk_088 + FX32_ONE))`: 59/29, other
// differences); 17 forms of J (func_020a49a0_scale, FX_MulInline, `m.y += ONE`, three fx32 locals in 6 orders x 2);
// 4 forms of the vn clamp, inv as FX_Div.
static inline void func_020a0a74_mulo(Unk_020738a0_Vec& out, const Unk_020738a0_Vec& v, const Unk_020a58ac_Mtx& m) {
    Unk_020738a0_Vec t = v;
    MTX_MultVec43(&t, (const MtxFx43*)&m, &t);
    out = t;
}
#ifdef NONMATCHING
// REVISIT: draft-only shapes (2026-12-16): d, n and the s64 copies of r written through pointers to local structs
// (they are then scalarized in the optimizer's second pass, which gives the ROM's stack slots), with dead stores
// for the slot order. Only J's registers (0x36c..0x3e0) are left: normdiff 24, 0 with --noregs.
struct Unk_020a0a74_S64 {
    s64 x, y, z;
};
void Unk_020a58ac::func_020a0a74(int i, const Unk_020738a0_Vec& p) {
    fx32 rx, ry, rz;
    if (unk_36A) {
        return;
    }
    if (unk_3F4 > 6) {
        return;
    }
    if (unk_1B4[i].size() == 0) {
        return;
    }
    const Unk_0205d438_Hit& h = unk_1B4[i][0];
    Unk_020738a0_Vec a;
    func_020a0a74_mulo(a, p, unk_0D4);
    Unk_020738a0_Vec b;
    func_020a0a74_mulo(b, p, unk_298);
    Unk_020738a0_Vec d;
    Unk_020738a0_Vec* pd = &d;
    pd->x = a.x - b.x;
    pd->y = a.y - b.y;
    pd->z = a.z - b.z;
#define n (*(const Unk_020738a0_Vec*)&h.unk_14)
    fx32 inv = FX_Inv(0x44);
    Unk_020738a0_Vec v(FX_Mul(pd->x, inv), FX_Mul(pd->y, inv), FX_Mul(pd->z, inv));
    rz = a.z - unk_0D4.row3.z;
    ry = a.y - unk_0D4.row3.y;
    rx = a.x - unk_0D4.row3.x;
    Unk_020a0a74_S64 N;
    Unk_020a0a74_S64* pn = &N;
    pn->y = 0;
    pn->z = 0;
    pn->x = 0;
    pn->y = n.y;
    pn->x = n.x;
    pn->z = n.z;
    fx32 vn = v.dot(n);
    if (vn >= 0) {
        vn = 0;
    }
    Unk_020a0a74_S64 R;
    Unk_020a0a74_S64* pr = &R;
    pr->x = 0;
    pr->y = 0;
    pr->z = 0;
    pr->z = rz;
    pr->y = ry;
    pr->x = rx;
    Unk_020738a0_Vec c;
    c.x = (fx32)((R.y * N.z - R.z * N.y + 0x800) >> FX32_SHIFT);
    c.y = (fx32)((R.z * N.x - R.x * N.z + 0x800) >> FX32_SHIFT);
    c.z = (fx32)((R.x * N.y - R.y * N.x + 0x800) >> FX32_SHIFT);
    fx32 imp = FX_Mul(-(unk_088 + FX32_ONE), vn);
    fx32 cc = FX_Div(c.dot(c), 0x1ffe);
    fx32 im = FX_Inv(0xa000);
    fx32 j = func_020a0350_div(imp, im + cc);
    s64 px = (s64)n.x * j;
    s64 py = (s64)(n.y + FX32_ONE) * j;
    s64 pz = (s64)n.z * j;
    Unk_020738a0_Vec J((fx32)((px + 0x800) >> FX32_SHIFT), (fx32)((py + 0x800) >> FX32_SHIFT), (fx32)((pz + 0x800) >> FX32_SHIFT));
    J.y = FX_Mul(J.y, n.y);
    if (unk_334 > 8) {
        Unk_020738a0_Vec t = Unk_020738a0_Vec(rx, ry, rz);
        t.normalize();
        t.y = -t.y;
        t.x = -t.x;
        t.z = -t.z;
        t.y = FX_Mul(t.y, 0x333);
        Unk_020738a0_Vec u = t.cross(n);
        fx32 k = (0x3000 - h.unk_00) / 2;
        if (k < 0) {
            k = 0;
        }
        k = FX_Mul(k, 0x3c000);
        u.x = FX_Mul(u.x, k);
        u.y = FX_Mul(u.y, k);
        u.z = FX_Mul(u.z, k);
        fx32 s = FX_Mul(n.y, 0x19a);
        if (s < 0) {
            s = -s;
        }
        u.x = FX_Mul(u.x, s);
        u.z = FX_Mul(u.z, s);
        if (!unk_3FB) {
            u.y = -u.y;
        }
        unk_12C += u.x;
        unk_130 += u.y;
        unk_134 += u.z;
        unk_32C += VEC_Mag(&u);
    }
    fx32 f = FX_Div(FX32_ONE, 0xa000);
    Unk_020738a0_Vec g(FX_Mul(J.x, f), FX_Mul(J.y, f), FX_Mul(J.z, f));
    unk_120 += g.x;
    unk_124 += g.y;
    unk_128 += g.z;
    unk_148 = h.unk_08.x;
    unk_14C = h.unk_08.y;
    unk_150 = h.unk_08.z;
    Unk_020738a0_Vec w(n);
    w.x -= (fx32)((R.x * 0xc00 + 0x800) >> FX32_SHIFT);
    w.y -= (fx32)((R.y * 0xc00 + 0x800) >> FX32_SHIFT);
    w.z -= (fx32)((R.z * 0xc00 + 0x800) >> FX32_SHIFT);
    w.normalize();
    w.y = 0;
    fx32 q = FX_Mul(h.unk_00, 0x4400);
    w.x = FX_Mul(w.x, q);
    w.y = FX_Mul(w.y, q);
    w.z = FX_Mul(w.z, q);
    unk_10C += w.x;
    unk_110 += w.y;
    unk_114 += w.z;
    unk_13C += n.x;
    unk_140 += n.y;
    unk_144 += n.z;
    unk_138++;
    func_020a7614(Unk_020a79ac_getInstance(), unk_300);
    unk_1B4[i].clear();
    unk_30C = 1;
    unk_32C += VEC_Mag(&J);
}
#undef n
#else
asm void Unk_020a58ac::func_020a0a74(int i, const Unk_020738a0_Vec& p) {
#include "asm/unk_020a58ac/func_020a0a74.inc"
}
#endif

#ifndef NONMATCHING
#pragma defer_codegen reset
#endif


Unk_020a58ac::Unk_020a58ac(const Unk_020069b8& id)
    : unk_030(0), unk_034(0), unk_038(0), unk_040(0), unk_044(0), unk_050(0), unk_054(FX32_ONE), unk_058(0),
      unk_05C(0), unk_060(0), unk_064(0), unk_068(0), unk_06C(0), unk_070(0), unk_074(0), unk_07C(0), unk_080(0),
      unk_084(0), unk_088(0), unk_08C(0), unk_090(0), unk_094(0), unk_098(0, 0, 0), unk_0A4(0, 0, 0),
      unk_0B0(0, 0, 0), unk_0BC(0, 0, 0), unk_0C8(0),
      unk_0CC(0), unk_0D0(0), unk_104(0), unk_10C(0), unk_110(0), unk_114(0), unk_118(0), unk_11C(0), unk_120(0),
      unk_124(0), unk_128(0), unk_12C(0), unk_130(0), unk_134(0), unk_138(0), unk_13C(0), unk_140(1), unk_144(0),
      unk_148(0), unk_14C(0), unk_150(0), unk_218(FX32_ONE), unk_21C(FX32_ONE), unk_220(0), unk_224(0), unk_228(0),
      unk_22C(0), unk_230(0), unk_234(0), unk_238(0), unk_23C(0), unk_240(0), unk_250(0), unk_254(0), unk_258(0),
      unk_25C(0), unk_260(0), unk_264(0), unk_268(0), unk_26C(0), unk_270(0), unk_274(0), unk_278(0), unk_27C(0),
      unk_280(0), unk_284(0), unk_288(0), unk_28C(0), unk_290(0), unk_294(0), unk_2C8(0), unk_2CC(0), unk_2E0(0),
      unk_2E4(0), unk_2E8(0), unk_2EC(0), unk_2F0(0), unk_2F4(0), unk_2F8(0), unk_2FC(0), unk_300(0), unk_304(0),
      unk_308(0), unk_30C(0), unk_310(0), unk_314(1), unk_315(1), unk_318(id), unk_31C(0), unk_320(0),
      unk_324(-0x1fff), unk_328(FX32_ONE), unk_32C(0), unk_368(0), unk_369(0), unk_36A(0), unk_36B(0), unk_36C(0),
      unk_3AC(0), unk_3B0(0x10), unk_3B4(0x5666), unk_3B8(0x3666), unk_3BC(0x3800), unk_3C0(0x800), unk_3C4(0),
      unk_3C8(0), unk_3CC(0), unk_3D4(0), unk_3EC(0), unk_3F0(0), unk_3F8(0), unk_3F9(0), unk_3FA(0), unk_3FB(0) {
    for (int i = 0; i < 8; i++) {
        unk_154[i].reserve(4);
        unk_1B4[i].reserve(4);
    }
    if (id == Unk_020069b8("desert")) {
        unk_3FA = 1;
    } else if (id == Unk_020069b8("rally")) {
        unk_3FB = 1;
    }
    func_020a2e18(id);
    unk_2CC.func_0205d388(0);
}

Unk_020a58ac::~Unk_020a58ac() {
    delete unk_308;
    unk_308 = 0;
    for (int i = 0; i < (int)unk_244.size(); i++) {
        delete unk_244[i];
    }
    unk_244.clear();
}

void Unk_020a58ac::func_020a5528() {
    MTX_Identity43((MtxFx43*)&unk_0D4);
    MI_CpuCopyFast(&unk_0D4, &unk_298, sizeof(Unk_020a58ac_Mtx));
    unk_280 = 0;
    unk_104 = 0;
    unk_105 = 0;
    unk_10C = 0;
    unk_110 = 0;
    unk_114 = 0;
    unk_118 = 0;
    unk_11C = 0;
    unk_120 = 0;
    unk_124 = 0;
    unk_128 = 0;
    unk_12C = 0;
    unk_130 = 0;
    unk_134 = 0;
    unk_138 = 0;
    unk_13C = 0;
    unk_140 = 1;
    unk_144 = 0;
    unk_148 = 0;
    unk_14C = 0;
    unk_150 = 0;
    for (int i = 0; i < 4; i++) {
        unk_106[i] = 0;
    }
    unk_220 = 0;
    unk_224 = 0;
    unk_228 = 0;
    unk_22C = 0;
    unk_230 = 0;
    unk_264 = 0;
    unk_268 = 0;
    unk_26C = 0;
    unk_270 = 0;
    unk_278 = 0;
    unk_27C = 0;
    unk_284 = 0;
    unk_288 = 0;
    unk_28C = 0;
    unk_290 = 0;
    unk_294 = 0;
    unk_2E4 = 0;
    unk_368 = 0;
    unk_369 = 0;
    unk_36A = 0;
    unk_36B = 0;
    unk_36C = 0;
    unk_3F9 = 0;
    unk_3D8 = 0;
    unk_3A0 = 0;
    unk_3A4 = FX32_ONE;
    unk_3A8 = 0;
    unk_3EC = 0;
    unk_3F0 = 0;
    unk_3F8 = 0;
    unk_3F4 = 0;
    unk_338 = 0;
    unk_340 = 0;
    unk_330 = 0;
    unk_334 = 0;
    unk_234 = 0;
    unk_23C = 0;
    unk_240 = 0;
    unk_250 = 0;
    unk_258 = 0;
    unk_274 = 0;
    unk_2E0 = 0;
    unk_2F8 = 0;
    unk_2FC = 0;
    unk_300 = 0;
    unk_30C = 0;
    unk_314 = 1;
    unk_018 = unk_000;
    unk_328 = FX32_ONE;
    unk_32C = 0;
    unk_3AC = 0;
    unk_3D4 = 0;
    unk_320 = 0;
    unk_2E8 = 0;
    unk_2EC = 0;
    unk_2F0 = 0;
    unk_2F4 = 0;
    unk_324 = -0x1fff;
    for (u32 i = 0; i < unk_244.size(); i++) {
        unk_244[i]->func_020a0350();
    }
    unk_308->func_02112b08();
    for (u32 i = 0; i < 8; i++) {
        unk_154[i].clear();
        unk_1B4[i].clear();
    }
    unk_2CC.func_0205d388(0);
}

void Unk_020a58ac::func_020a5320() {
    unk_2FC++;
    func_020a074c();
    func_020a32a4();
    func_020a5024();
    func_020a49a0();
    func_020a3fe4();
    func_020a0444();
    func_020a17c0();
    for (int i = 0; i < 4; i++) {
        unk_244[i]->func_01fff404();
    }
    func_020a35c0();
    for (int i = 0; i < 4; i++) {
        unk_244[i]->func_01fff404();
    }
    unk_0D4.fixRow(unk_2E0);
    unk_2E0 = (unk_2E0 + 1) & 3;
    func_020a25a8();
    MI_CpuCopyFast(&unk_0D4, &unk_298, sizeof(Unk_020a58ac_Mtx));
    unk_274 += 0x44;
}




// 0x020a5024, OK (step 3 of func_020a5320): the wheels' contact normals averaged; row 2 projected on that plane pushes
// unk_228; then unk_23C, unk_240, unk_2E4 and unk_300.
void Unk_020a58ac::func_020a5024() {
    Unk_020738a0_Vec n(0, 0, 0);
    int count = 0;
    for (int i = 0; i < 4; i++) {
        Unk_020a58ac_244* w = unk_244[i];
        if (w->unk_00) {
            const Unk_020738a0_Vec& c = w->unk_04;
            n.x += c.x;
            n.y += c.y;
            n.z += c.z;
            count++;
        }
    }
    n.normalize();
    if (count != 0) {
        Unk_020738a0_Vec t = func_020a5024_project(unk_0D4.row2, n);
        fx32 k = FX_Mul(FX_Mul(unk_328, unk_308->unk_40), 0x44);
        Unk_020738a0_Vec f(FX_Mul(t.x, k), FX_Mul(t.y, k), FX_Mul(t.z, k));
        unk_228 += f.x;
        unk_22C += f.y;
        unk_230 += f.z;
    }
    unk_23C += FX_Mul(unk_220, unk_218 / data_020dd388);
    unk_240 += FX_Mul(unk_220, unk_21C / data_020dd388);
    if (unk_2EC != 0 && unk_308->unk_34 != -1 && MATH_ABS(unk_2F0) > 0x800) {
        unk_2E4 += unk_3E4;
        if (unk_2E4 > 0xf9a) {
            unk_2E4 = 0xf9a;
        }
    } else if (unk_2E4 > 0) {
        unk_2E4 -= unk_3E8;
        if (unk_2E4 < 0) {
            unk_2E4 = 0;
        }
    }
    unk_300 = func_020a0350_div(unk_220, unk_238);
}

// 0x020a4f4c, OK (called from 0x020a49a0): the forward friction's cap. d (the range of unk_234) computed before the
// product is what puts |unk_3D4| in lr.
fx32 Unk_020a58ac::func_020a4f4c() {
    Unk_020a58ac_308* o = unk_308;
    fx32 r = 0;
    if (o->unk_4C > 0) {
        r = FX_MulInline(o->unk_4C, unk_094);
    }
    if (o->unk_54 == 0 || unk_2E8 == 0) {
        r += o->unk_6C;
    }
    s32 d = unk_3CC - unk_3C8;
    fx32 a = FX_MulInline(MATH_ABS(unk_3D4), unk_3C4);
    s32 n = unk_234 - unk_3C8;
    if (n < 0) {
        n = 0;
    }
    if (n > d) {
        n = d;
    }
    fx32 t = d == 0 ? 0 : FX_Div(n, d);
    return r + FX_MulInline(a, t);
}

// 0x020a49a0, OK (step 4 of func_020a5320): on the ground, side and forward friction (row 0 against unk_224, row 2
// against unk_220, each capped) and the driving friction slow unk_228; unk_10C..unk_114 decay; the up vector unk_3A0
// follows the wheels' contact normals; gravity (unk_038 down) leans along it on surfaces 9 and 10 as unk_234 rises.
// The lean g is (gx, gy - grav, gz) scaled in place by r, with grav added back to y (a constructor from the scaled
// values gave the lean's x and y each other's registers).
void Unk_020a58ac::func_020a49a0() {
    if (unk_104) {
        fx32 lim;
        if (unk_234 < 0x2000) {
            lim = 0x1f4000;
        } else {
            lim = FX_Mul(unk_018.unk_00, FX32_ONE - unk_2E4);
        }
        lim = FX_Mul(lim, 0x44);
        fx32 f;
        if (unk_224 < -lim) {
        } else if (unk_224 < lim) {
            lim = -unk_224;
        } else {
            lim = -lim;
        }
        f = lim;
        Unk_020738a0_Vec a(FX_Mul(unk_0D4.row0.x, f), FX_Mul(unk_0D4.row0.y, f), FX_Mul(unk_0D4.row0.z, f));
        unk_228 += a.x;
        unk_22C += a.y;
        unk_230 += a.z;
        lim = FX_Mul(func_020a4f4c(), 0x44);
        if (unk_220 < -lim) {
        } else if (unk_220 < lim) {
            lim = -unk_220;
        } else {
            lim = -lim;
        }
        f = lim;
        Unk_020738a0_Vec b(FX_Mul(unk_0D4.row2.x, f), FX_Mul(unk_0D4.row2.y, f), FX_Mul(unk_0D4.row2.z, f));
        unk_228 += b.x;
        unk_22C += b.y;
        unk_230 += b.z;
        fx32 k = FX_Mul(unk_018.unk_10, 0x44);
        Unk_020738a0_Vec c = func_020a49a0_scale(*(const Unk_020738a0_Vec*)&unk_228, k);
        unk_228 -= c.x;
        unk_22C -= c.y;
        unk_230 -= c.z;
    }
    unk_10C = FX_Mul(unk_10C, 0xf33);
    unk_110 = FX_Mul(unk_110, 0xf33);
    unk_114 = FX_Mul(unk_114, 0xf33);
    Unk_020738a0_Vec n(*(const Unk_020738a0_Vec*)&unk_3A0);
    int count = 0;
    for (int i = 0; i < 4; i++) {
        Unk_020a58ac_244* w = unk_244[i];
        if (w->unk_00) {
            if (count == 0) {
                n = w->unk_04;
            } else {
                n += w->unk_04;
            }
            count++;
        }
    }
    if (count == 0) {
        unk_330 = 0;
        unk_334++;
    } else {
        unk_330++;
        unk_334 = 0;
    }
    n.normalize();
    *(Unk_020738a0_Vec*)&unk_3A0 = n;
    fx32 grav = unk_038;
    fx32 gx = FX_Mul(FX_Mul(n.x, grav), 0xc00);
    fx32 gy = FX_Mul(FX_Mul(n.y, grav), 0xc00);
    fx32 gz = FX_Mul(FX_Mul(n.z, grav), 0xc00);
    fx32 t = unk_234 - 0x2000;
    if (t > 0x14000) {
        t = 0x14000;
    }
    if (t < 0) {
        t = 0;
    }
    fx32 r = FX_Div(t, 0x14000);
    if (!unk_36A && !unk_36B) {
        r = 0;
    }
    Unk_020738a0_Vec g(gx, gy - grav, gz);
    g.x = (r * g.x) >> FX32_SHIFT;
    g.y = grav + ((r * g.y) >> FX32_SHIFT);
    g.z = (r * g.z) >> FX32_SHIFT;
    unk_228 += FX_Mul(g.x, 0x44);
    unk_22C += FX_Mul(g.y, 0x44);
    unk_230 += FX_Mul(g.z, 0x44);
}

extern "C" fx32 data_020f3638;  // the frame time

// 0x020a3fe4, OK (step 5 of func_020a5320): steering and the move. On the ground, the steering unk_250 spins the body about
// row 1 (by the speed unk_220 and a factor going from the slow to the fast steering of the surface numbers as the speed
// goes from unk_040 to unk_044); a drift (unk_3D8) builds while steering hard and pushes along row 2. The spin unk_264
// turns the matrix and the speed plus the push unk_10C moves it (unless both are small); upside down the car rests on
// the ground found above (unk_3F0, 0x020a17c0), and the position is kept inside the track's bounds (unk_36C).
// What made it match: axis and rot declared first (the stack has them below the operator* result), the angle's
// magnitude in a local, and the absolute values as MATH_ABS each time (the ROM takes |unk_250| twice).
void Unk_020a58ac::func_020a3fe4() {
    Unk_020738a0_Vec axis;
    MtxFx43 rot;
    if (unk_104 && unk_238 > 0) {
        fx32 k = FX32_ONE;
        if (unk_238 != 0) {
            fx32 s = unk_300;
            if (unk_2E8 == 0) {
                s = FX_Mul(s, unk_054);
            }
            fx32 t = func_020a0350_div(s - unk_040, unk_044 - unk_040);
            if (t < 0) {
                t = 0;
            } else if (t >= FX32_ONE) {
                t = FX32_ONE;
            }
            t = FX32_ONE - t;
            t = FX_Mul(t, t);
            k = unk_018.unk_08 + FX_Mul(unk_018.unk_04 - unk_018.unk_08, FX32_ONE - t);
        }
        fx32 a = FX_Mul(FX_Mul(FX_Mul(unk_250, k), unk_220), 0x44);
        Unk_020738a0_Vec w = func_020a49a0_scale(unk_0D4.row1, a);
        unk_264 -= w.x;
        unk_268 -= w.y;
        unk_26C -= w.z;
    }
    fx32 d = MATH_ABS(FX_Mul(unk_224, data_020f3638));
    fx32 h = FX32_ONE - MATH_ABS(unk_250);
    if (h < 0xe66) {
        unk_3D8 += FX_Mul(d, MATH_ABS(unk_250));
    }
    if (unk_2E8 > 0x19a) {
        Unk_020738a0_Vec m = FX_Mul(FX_Mul(unk_3D8, unk_3DC), h) * unk_0D4.row2;
        unk_228 += m.x;
        unk_22C += m.y;
        unk_230 += m.z;
    }
    unk_3D8 = FX_Mul(unk_3D8, unk_3E0);
    Unk_020738a0_Vec v(unk_228 + unk_10C, unk_22C + unk_110, unk_230 + unk_114);
    if (unk_3F9 || (unk_2E8 == 0 && v.dot(v) < 0x19a)) {
        v.x = 0;
        v.y = 0;
        v.z = 0;
    } else {
        axis = V3(unk_264);
        axis.normalize();
        fx32 mag = VEC_Mag(&V3(unk_264));
        fx32 ang = FX_Mul(-mag, 0x44);
        MTX_RotAxis43(&rot, &axis, FX_SinIdx(func_020a25a8_radToIdx(ang)), FX_CosIdx(func_020a25a8_radToIdx(ang)));
        MTX_Concat33((const MtxFx33*)&unk_0D4, (const MtxFx33*)&rot, (MtxFx33*)&unk_0D4);
    }
    unk_0D4.row3.x += FX_Mul(v.x, 0x44);
    unk_0D4.row3.y += FX_Mul(v.y, 0x44);
    unk_0D4.row3.z += FX_Mul(v.z, 0x44);
    unk_3F9 = 0;
    if (unk_0D4.row1.y < 0 && unk_3EC) {
        if (unk_0D4.row3.y < unk_3F0) {
            unk_0D4.row3.y = unk_3F0;
            unk_22C = 0;
            unk_228 = FX_Mul(unk_228, 0x59a);
            unk_230 = FX_Mul(unk_230, 0x59a);
            unk_264 = FX_Mul(unk_264, 0x733);
            unk_268 = FX_Mul(unk_268, 0x733);
            unk_26C = FX_Mul(unk_26C, 0x733);
            unk_10C = FX_Mul(unk_10C, 0x733);
            unk_110 = FX_Mul(unk_110, 0x733);
            unk_114 = FX_Mul(unk_114, 0x733);
            unk_3F9 = 1;
        }
    } else if (unk_0D4.row3.y < -0xccc) {
        unk_22C = 0;
        unk_0D4.row3.y = -0x7ff;
    }
    unk_36C = 0;
    if (unk_0D4.row3.x < -0x2ffff) {
        unk_0D4.row3.x = -0x2ffff;
        unk_228 = FX_Mul(unk_228, 0xf85);
        unk_22C = FX_Mul(unk_22C, 0xf85);
        unk_230 = FX_Mul(unk_230, 0xf85);
        unk_36C = 1;
    }
    if (unk_0D4.row3.x > 0x290000) {
        unk_0D4.row3.x = 0x290000;
        unk_228 = FX_Mul(unk_228, 0xf85);
        unk_22C = FX_Mul(unk_22C, 0xf85);
        unk_230 = FX_Mul(unk_230, 0xf85);
        unk_36C = 1;
    }
    if (unk_0D4.row3.z < -0x2ffff) {
        unk_0D4.row3.z = -0x2ffff;
        unk_228 = FX_Mul(unk_228, 0xf85);
        unk_22C = FX_Mul(unk_22C, 0xf85);
        unk_230 = FX_Mul(unk_230, 0xf85);
        unk_36C = 1;
    }
    if (unk_0D4.row3.z > 0x290000) {
        unk_0D4.row3.z = 0x290000;
        unk_228 = FX_Mul(unk_228, 0xf85);
        unk_22C = FX_Mul(unk_22C, 0xf85);
        unk_230 = FX_Mul(unk_230, 0xf85);
        unk_36C = 1;
    }
    unk_234 = VEC_Mag(&V3(unk_228));
    unk_3D4 += FX_Mul(unk_250 - unk_3D4, unk_3D0);
}

// 0x020a35c0 (step 8 of func_020a5320, between the two 0x01fff404 loops): the wheels that touch push the body. Each
// one's force (its contact normal times its compression unk_28) adds to the force F (scaled by unk_060, unk_05C,
// unk_060) and, at its point (scaled by unk_068, unk_06C, turned by the matrix), to the torque T. The spin (unk_264)
// is damped in the body's space (about y by the angular friction on the ground, unk_070 in the air; about x and z by
// unk_080), and its roll part tilts unk_3AC (desert), clamped to unk_3B4 and given to overlay 2's object. In the air,
// row 0 times unk_3B8 rights the car. The speed along row 1 is damped by unk_064 per wheel; F and T over a frame
// (0x44) go into unk_228 and unk_264, both capped. unk_280, unk_284, unk_11C and the drift sum unk_28C follow.
// OK. What made it match: f and r copied then scaled field by field, ang as an if, g declared before s (its stack slot
// comes first), s copied with the copy constructor, row 1 bound to a reference after the second MTX_MultVec33, T += g
// before the dot, the drift as a Vec of the differences added field by field, and the torque added by
// func_020a35c0_addCross (T += f.cross(r) rotates fp, sl and r9; binding the cross to a const reference first leaves
// the last field's add scheduled late).
// d += a x b, field by field.
static inline void func_020a35c0_addCross(Unk_020738a0_Vec& d, const Unk_020738a0_Vec& a, const Unk_020738a0_Vec& b) {
    d.x += FX32_CAST(((s64)a.y * b.z - (s64)a.z * b.y + 0x800LL) >> FX32_SHIFT);
    d.y += FX32_CAST(((s64)a.z * b.x - (s64)a.x * b.z + 0x800LL) >> FX32_SHIFT);
    d.z += FX32_CAST(((s64)a.x * b.y - (s64)a.y * b.x + 0x800LL) >> FX32_SHIFT);
}
void Unk_020a58ac::func_020a35c0() {
    Unk_020738a0_Vec F(0, 0, 0);
    Unk_020738a0_Vec T(0, 0, 0);
    int count = 0;
    for (int i = 0; i < (int)unk_244.size(); i++) {
        Unk_020a58ac_244* w = unk_244[i];
        if (w->unk_00 && !unk_3F9) {
            Unk_020738a0_Vec f(w->unk_04);
            f.x = FX_Mul(f.x, w->unk_28);
            f.y = FX_Mul(f.y, w->unk_28);
            f.z = FX_Mul(f.z, w->unk_28);
            count++;
            F.x += FX_Mul(f.x, unk_060);
            F.y += FX_Mul(f.y, unk_05C);
            F.z += FX_Mul(f.z, unk_060);
            Unk_020738a0_Vec r(w->unk_1C);
            r.x = FX_Mul(r.x, unk_068);
            r.z = FX_Mul(r.z, unk_06C);
            MTX_MultVec33(&r, (const MtxFx33*)&unk_0D4, &r);
            func_020a35c0_addCross(T, f, r);
        }
    }
    fx32 ang = unk_070;
    if (unk_104) {
        ang = unk_018.unk_0C;
    }
    MtxFx43 m;
    MI_CpuCopyFast(&unk_0D4, &m, sizeof(MtxFx43));
    m._30 = 0;
    m._31 = 0;
    m._32 = 0;
    MTX_Inverse43(&m, &m);
    Unk_020738a0_Vec g;
    Unk_020738a0_Vec s(V3(unk_264));
    MTX_MultVec43(&s, &m, &s);
    g = Unk_020738a0_Vec(0, 0, 0);
    g.y = -FX_Mul(s.y, ang);
    g.x = -FX_Mul(s.x, unk_080);
    g.z = -FX_Mul(s.z, unk_080);
    unk_3AC += FX_Mul(FX_Mul(unk_234, unk_3B0), g.y) >> 7;
    if (unk_0D4.row1.y < 0x9c3) {
        unk_3AC = FX_Mul(unk_3AC, 0xe66);
    }
    unk_3AC = FX_Mul(unk_3AC, 0xccd);
    if (unk_3AC > unk_3B4) {
        unk_3AC = unk_3B4;
    } else if (unk_3AC < -unk_3B4) {
        unk_3AC = -unk_3B4;
    }
    unk_304->unk_2B8 = unk_3AC;
    if (!unk_104 && unk_334 > 4) {
        if (unk_0D4.row1.y >= 0xf29) {
            T.x -= FX_Mul(unk_0D4.row0.x, unk_3B8);
            T.y -= FX_Mul(unk_0D4.row0.y, unk_3B8);
            T.z -= FX_Mul(unk_0D4.row0.z, unk_3B8);
        } else if (unk_0D4.row1.y > 0) {
            fx32 k = FX_Mul(unk_3B8, unk_0D4.row1.y >> 2);
            T.x -= FX_Mul(unk_0D4.row0.x, k);
            T.y -= FX_Mul(unk_0D4.row0.y, k);
            T.z -= FX_Mul(unk_0D4.row0.z, k);
        }
    }
    MTX_MultVec33(&g, (const MtxFx33*)&unk_0D4, &g);
    T += g;
    const Unk_020738a0_Vec& up = unk_0D4.row1;
    fx32 v = V3(unk_228).dot(up);
    if (count > 0) {
        fx32 k = FX_Mul(v, unk_064 * count);
        F.x -= FX_Mul(up.x, k);
        F.y -= FX_Mul(up.y, k);
        F.z -= FX_Mul(up.z, k);
    }
    unk_228 += FX_Mul(F.x, 0x44);
    unk_22C += FX_Mul(F.y, 0x44);
    unk_230 += FX_Mul(F.z, 0x44);
    unk_264 += FX_Mul(T.x, 0x44);
    unk_268 += FX_Mul(T.y, 0x44);
    unk_26C += FX_Mul(T.z, 0x44);
    fx32 cap = 0x40000;
    fx32 speed = VEC_Mag(&V3(unk_228));
    if (unk_3FA) {
        cap = 0x30000;
    }
    if ((unk_36A || unk_36B) && speed > cap) {
        V3(unk_228).normalize();
        unk_228 = FX_Mul(unk_228, cap);
        unk_22C = FX_Mul(unk_22C, cap);
        unk_230 = FX_Mul(unk_230, cap);
    }
    if (VEC_Mag(&V3(unk_264)) > 0xf000) {
        V3(unk_264).normalize();
        unk_264 = FX_Mul(unk_264, 0xf000);
        unk_268 = FX_Mul(unk_268, 0xf000);
        unk_26C = FX_Mul(unk_26C, 0xf000);
    }
    if (unk_0D4.row1.y > 0) {
        unk_280 = unk_274;
    }
    if (count != 2 && count != 1) {
        unk_284 = unk_274;
    }
    if (unk_118) {
        unk_11C = 0;
    } else {
        unk_11C += 0x44;
    }
    if (unk_11C < 0x19a && unk_288 < 0x119a) {
        Unk_020738a0_Vec d(unk_0D4.row3.x - unk_298.row3.x, unk_0D4.row3.y - unk_298.row3.y, unk_0D4.row3.z - unk_298.row3.z);
        unk_28C += d.x;
        unk_290 += d.y;
        unk_294 += d.z;
        unk_288 += 0x44;
    } else {
        unk_28C = 0;
        unk_290 = 0;
        unk_294 = 0;
        unk_288 = 0;
    }
}

// 0x020a32a4, OK (step 2 of func_020a5320): unk_250 follows unk_2F0 (at unk_2C8 per second, or, while unk_254 is set, as
// a spring: unk_258 its speed, unk_25C and unk_260 stiffness and damping); unk_220 and unk_224 the speed along rows 2
// and 0; unk_31C chosen from the flags and passed on to overlay 2's object; unk_250 kept in -0xfff..0x1000.
void Unk_020a58ac::func_020a32a4() {
    if (!unk_254) {
        if (unk_2F0 > unk_250) {
            unk_250 += FX_Mul(unk_2C8, 0x44);
            if (unk_250 > unk_2F0) {
                unk_250 = unk_2F0;
            }
        } else if (unk_2F0 < unk_250) {
            unk_250 -= FX_Mul(unk_2C8, 0x44);
            if (unk_250 < unk_2F0) {
                unk_250 = unk_2F0;
            }
        }
    } else {
        unk_258 += FX_Mul(FX_Mul(unk_2F0 - unk_250, unk_25C) - FX_Mul(unk_258, unk_260), 0x44);
        unk_250 += FX_Mul(unk_258, 0x44);
    }
    unk_220 = unk_0D4.row2.dot(*(Unk_020738a0_Vec*)&unk_228);
    unk_224 = unk_0D4.row0.dot(*(Unk_020738a0_Vec*)&unk_228);
    unk_31C = 0;
    if (unk_368) {
        unk_31C = FX32_ONE;
    } else if (unk_369) {
        if (unk_220 > 0x19a && unk_2EC > 0) {
            unk_31C = -unk_2EC;
        } else {
            unk_31C = unk_320;
        }
        unk_328 = FX_Mul(unk_328, unk_3C0);
        if (unk_328 < 32) {
            unk_328 = 0;
        }
    } else if (unk_2E8 > 0 && unk_2EC > 0) {
        if (unk_234 < unk_310) {
            unk_31C = FX32_ONE;
        }
    } else if (unk_2E8 > 0) {
        unk_31C = unk_2E8;
    } else {
        unk_31C = -unk_2EC;
    }
    unk_308->func_021127e0(unk_220, unk_31C, FX_Mul(unk_0D4.row1.y, FX32_ONE));
    unk_250 = unk_250 < -0xfff ? -0xfff : (unk_250 >= FX32_ONE ? FX32_ONE : unk_250);
}

// Deletes what the pointers point to and empties the vector (inlined; its clear's temporary comes after the
// caller's own on the stack, so it was a function, not written out in place).
template <class T>
static inline void deleteAll(std::vector<T*>& v) {
    for (int i = 0; i < (int)v.size(); i++) {
        delete v[i];
    }
    v.clear();
}

// 0x020a2f1c, OK (the constructor's step, 0x020a2e18): the four wheels made again. unk_098, unk_0A4, unk_0B0 and unk_0BC
// are vectors (two pairs of points: front and back?), the other side's the same with x negated.
void Unk_020a58ac::func_020a2f1c() {
    deleteAll(unk_244);
    Unk_020738a0_Vec b0(unk_0B0);
    Unk_020738a0_Vec b1(unk_0BC);
    Unk_020738a0_Vec a0(unk_098);
    Unk_020738a0_Vec a1(unk_0A4);
    b0.x = -b0.x;
    b1.x = -b1.x;
    a0.x = -a0.x;
    a1.x = -a1.x;
    unk_244.push_back(new Unk_020a58ac_244(unk_098, unk_0B0, unk_0C8, unk_030, unk_0CC, unk_0D0));
    unk_244.push_back(new Unk_020a58ac_244(a0, b0, unk_0C8, unk_030, unk_0CC, unk_0D0));
    unk_244.push_back(new Unk_020a58ac_244(unk_0A4, unk_0BC, unk_0C8, unk_034, unk_0CC, unk_0D0));
    unk_244.push_back(new Unk_020a58ac_244(a1, b1, unk_0C8, unk_034, unk_0CC, unk_0D0));
}

// 0x020a2e48, OK (called from overlay 2): the matrix from m, the motion fields cleared.
void Unk_020a58ac::func_020a2e48(const MtxFx43* m, BOOL update) {
    MI_CpuCopyFast(m, &unk_0D4, sizeof(unk_0D4));
    MI_CpuCopyFast(&unk_0D4, &unk_298, sizeof(unk_298));
    unk_280 = 0;
    unk_104 = 1;
    unk_10C = 0;
    unk_110 = 0;
    unk_114 = 0;
    unk_118 = 0;
    unk_11C = 0;
    unk_120 = 0;
    unk_124 = 0;
    unk_128 = 0;
    unk_12C = 0;
    unk_130 = 0;
    unk_134 = 0;
    unk_138 = 0;
    unk_220 = 0;
    unk_224 = 0;
    unk_228 = 0;
    unk_22C = 0;
    unk_230 = 0;
    unk_264 = 0;
    unk_268 = 0;
    unk_26C = 0;
    unk_270 = 0;
    unk_278 = 0;
    unk_27C = 1;
    unk_284 = 0;
    unk_288 = 0;
    unk_28C = 0;
    unk_290 = 0;
    unk_294 = 0;
    unk_2E4 = 0;
    unk_3F9 = 0;
    if (update) {
        func_020a25a8();
    }
}

// 0x020a2e18, OK: the constructor's last step.
void Unk_020a58ac::func_020a2e18(const Unk_020069b8& id) {
    func_020a2238(id);
    func_020a2f1c();
    unk_218 = FX_Inv(unk_030);
    unk_21C = FX_Inv(unk_034);
}

// 0x020a25a8, OK (step 9 of func_020a5320, and 0x020a2e48): the wheels turned (by the speed; the rear ones by overlay 2's
// spin when it is faster) and their surface noted; then, with overlay 2's object (unk_304), each wheel's matrix: the
// body's rows, the wheel's place, its roll (unk_38), the front ones' steering (unk_2F8), and in the desert the tilt
// (unk_3AC: one side's wheels raised along row 1 and the matrix turned about row 2).
// The spills' stack slots follow the order the variables are declared in: contact, the roll's cosine, -speed and spin
// (a temporary goes after them all, so the cosine and -speed are named locals to get their slots).
void Unk_020a58ac::func_020a25a8() {
    unk_2F8 = 0;
    unk_2F8 = FX_Mul(unk_250, unk_058);
    MtxFx43 steer;
    fx32 a = unk_2F8;
    MTX_RotY43(&steer, FX_SinIdx(func_020a25a8_radToIdx(a)), FX_CosIdx(func_020a25a8_radToIdx(a)));
    MtxFx43 tilt;
    if (unk_3FA) {
        fx32 b = unk_3AC;
        const VecFx32* axis = &unk_0D4.row2;
        MTX_RotAxis43(&tilt, axis, FX_SinIdx(func_020a25a8_radToIdx(b)), FX_CosIdx(func_020a25a8_radToIdx(b)));
    }
    u8 contact;
    fx32 cs;
    fx32 speed = unk_220;
    fx32 nspeed = -speed;
    fx32 spin = unk_308->unk_3C;
    for (int i = 0; i < 4; i++) {
        std::vector<Unk_0205d438_Hit>& hits = unk_154[i];
        if (i < 2) {
            unk_244[i]->func_01fff25c(speed);
        } else if ((spin < 0 ? -spin : spin) > (speed < 0 ? nspeed : speed)) {
            unk_244[i]->func_01fff25c(spin);
        } else {
            unk_244[i]->func_01fff25c(speed);
        }
        s32 surf = 0;
        if (hits.size() != 0) {
            surf = hits[0].unk_20;
        }
        unk_244[i]->unk_44 = surf;
        if (unk_304 != 0 && unk_314) {
            Unk_020738a0_Vec p = unk_244[i]->func_01fff384(unk_0D4);
            contact = unk_244[i]->unk_00;
            Unk_020a58ac_Mtx m;
            m.row0 = unk_0D4.row0;
            m.row1 = unk_0D4.row1;
            m.row2 = unk_0D4.row2;
            m.row3 = p;
            MtxFx43 roll;
            fx32 c = unk_244[i]->unk_38;
            cs = FX_CosIdx(func_020a25a8_radToIdx(c));
            MTX_RotX43(&roll, FX_SinIdx(func_020a25a8_radToIdx(c)), cs);
            if (unk_3FA) {
                fx32 t = unk_3AC;
                if (t > 0 && (i == 0 || i == 2)) {
                    if (t > 0x333) {
                        contact = 0;
                    }
                    fx32 k = FX_Mul(t, 0x1333);
                    Unk_020738a0_Vec r = unk_0D4.row1;
                    Unk_020738a0_Vec d(FX_Mul(r.x, k), FX_Mul(r.y, k), FX_Mul(r.z, k));
                    m.row3 += d;
                    MTX_Concat33((MtxFx33*)&m, (MtxFx33*)&tilt, (MtxFx33*)&m);
                } else if (t < 0 && (i == 1 || i == 3)) {
                    if (t < -0x333) {
                        contact = 0;
                    }
                    fx32 k = FX_Mul(-t, 0x1333);
                    Unk_020738a0_Vec r = unk_0D4.row1;
                    Unk_020738a0_Vec d(FX_Mul(r.x, k), FX_Mul(r.y, k), FX_Mul(r.z, k));
                    m.row3 += d;
                    MTX_Concat33((MtxFx33*)&m, (MtxFx33*)&tilt, (MtxFx33*)&m);
                }
            }
            if (i >= 2) {
                Unk_020a58ac_244*& wheel = unk_244[i];
                s32 surface = hits.size() == 0 ? -1 : hits[0].unk_20;
                MtxFx43 w;
                MI_CpuCopyFast(&roll, &w, sizeof(MtxFx43));
                MTX_Concat43(&w, (MtxFx43*)&m, &w);
                unk_304->func_0210bfb8(i, &w, contact, surface, wheel->func_01fff35c());
            } else {
                Unk_020a58ac_244*& wheel = unk_244[i];
                s32 surface = hits.size() == 0 ? -1 : hits[0].unk_20;
                MtxFx43 w;
                MtxFx43 rs;
                MI_CpuCopyFast(&roll, &rs, sizeof(MtxFx43));
                MTX_Concat43(&rs, &steer, &rs);
                MI_CpuCopyFast(&rs, &w, sizeof(MtxFx43));
                MTX_Concat43(&w, (MtxFx43*)&m, &w);
                unk_304->func_0210bfb8(i, &w, contact, surface, wheel->func_01fff35c());
            }
            if (i >= 2) {
                unk_304->func_0210c00c(i, (MtxFx43*)&m);
            } else {
                MtxFx43 w;
                MI_CpuCopyFast(&steer, &w, sizeof(MtxFx43));
                MTX_Concat43(&w, (MtxFx43*)&m, &w);
                unk_304->func_0210c00c(i, &w);
            }
        }
    }
    if (unk_304 == 0) {
        return;
    }
    fx32 turn = func_020a0350_div(FX_Mul(speed, 0x44), unk_244[0]->unk_34);
    fx32 v;
    if (turn < -data_020e1e68) {
        v = -data_020e1e68;
    } else if (turn < data_020e1e68) {
        v = turn;
    } else {
        v = data_020e1e68;
    }
    unk_304->unk_28C = v;
    unk_304->unk_290 = unk_250;
}

// 0x020a2238, OK (the constructor's step, 0x020a2e18): the vehicle's numbers (Unk_020ffca8_Car) copied in; overlay 2's
// object made or given them; the left wheels' and corners' x negated for the right side.
void Unk_020a58ac::func_020a2238(const Unk_020069b8& id) {
    if (unk_3FA) {
        unk_038 = -0x257ff;
    } else if (unk_3FB) {
        unk_038 = -0x2cfff;
    } else {
        unk_038 = -0x29fff;
    }
    unk_0CC = -0x199;
    unk_0D0 = 0x19a;
    unk_058 = FX32_HALF;
    const Unk_020ffca8_Car* c = data_020ffca8->func_020a87f4(id);
    unk_030 = c->frontRadius;
    unk_034 = c->rearRadius;
    unk_040 = c->steerEffectSpeedFraction1;
    unk_044 = c->steerEffectSpeedFraction2;
    unk_050 = c->steerWhenFast;
    unk_054 = c->steerSpeedMultiplier;
    unk_05C = c->suspensionForceLinearY;
    unk_060 = c->suspensionForceLinearXZ;
    unk_064 = c->suspensionFrictionLinear;
    unk_068 = c->suspensionForceRoll;
    unk_06C = c->suspensionForcePitch;
    unk_070 = c->angularFrictionYAir;
    unk_07C = c->angularFrictionXZAir;
    unk_080 = c->angularFrictionXZGround;
    unk_074 = c->angularFrictionYHandbrake;
    unk_088 = c->collisionElasticity;
    unk_08C = c->selfRightingTorque;
    unk_090 = c->handbrakeFriction;
    unk_094 = c->brakeFriction;
    unk_0C8 = c->wheelTravelPhys;
    unk_0CC = c->wheelTravelVisualMin;
    unk_0D0 = c->wheelTravelVisualMax;
    unk_098 = c->frontWheel;
    unk_0A4 = c->rearWheel;
    unk_0B0 = unk_098;
    unk_0BC = unk_0A4;
    unk_370 = c->chassisExtentRightFront;
    unk_37C = c->chassisExtentRightFront;
    unk_388 = c->chassisExtentRightRear;
    unk_394 = c->chassisExtentRightRear;
    unk_37C.x = -unk_37C.x;
    unk_394.x = -unk_394.x;
    unk_3B0 = c->bodyRollMultiplier;
    unk_3B4 = c->bodyRollMax;
    unk_3B8 = c->centreOfGravityInZ;
    unk_3BC = c->speedBoostTorque;
    unk_3C0 = c->speedTrapTorque;
    unk_344 = c->airTurnFactor;
    unk_33C = c->airTurnDecay;
    unk_348 = c->airBrakeFactor;
    unk_34C = c->airDragFactor;
    unk_310 = FX_Mul(c->gearSpeed[0], FX32_HALF);
    unk_2C8 = c->steerRate;
    unk_25C = c->steerSpring;
    unk_260 = c->steerFriction;
    unk_254 = c->useSpringSteering;
    unk_3DC = c->driftForwardMultiplier;
    unk_3E0 = c->driftEnergyDecay;
    unk_3E4 = c->powerSlideIncrement;
    unk_3E8 = c->powerSlideDecrement;
    if (unk_308 == 0) {
        unk_308 = new Unk_020a58ac_308(c);
    } else {
        unk_308->func_02112eac(c);
    }
    unk_238 = unk_308->func_0211265c();
    unk_3C4 = c->steerBrakeFriction;
    unk_3C8 = c->steerBrakeFrictionLow;
    unk_3CC = c->steerBrakeFrictionHigh;
    unk_3D0 = c->steerBrakeRamp;
    unk_000.unk_00 = c->sideFriction;
    unk_000.unk_04 = c->steerWhenFast;
    unk_000.unk_08 = c->steerWhenSlow;
    unk_000.unk_0C = c->angularFrictionYGround;
    unk_000.unk_10 = c->normalDrivingFriction;
    unk_018 = unk_000;
}

// 0x020a21d0, OK (called from 0x020a17c0 and 0x020a5024): v scaled by s.
Unk_020738a0_Vec func_020a21d0(const Unk_020738a0_Vec& v, fx32 s) {
    return Unk_020738a0_Vec(FX_MulInline(v.x, s), FX_MulInline(v.y, s), FX_MulInline(v.z, s));
}

// 0x020a2190, OK (called from 0x020a17c0 and 0x020a5024): a - b.
Unk_020738a0_Vec func_020a2190(const Unk_020738a0_Vec& a, const Unk_020738a0_Vec& b) {
    return Unk_020738a0_Vec(a.x - b.x, a.y - b.y, a.z - b.z);
}

// 0x020a17c0 (step 7 of func_020a5320): the wheels' rays and contacts. Each wheel's ray down (0x020a15f0) and the
// four chassis corners' segments up to the roof height (0x020a13e8) are cast; while upside down a ray along row 1
// (unk_1B4[4]: the ground under the roof, unk_3F0), on surfaces 9 and 10 one along -row 1 (unk_1B4[5]: pulls unk_228
// toward the surface by the depth). The wheels are set from their rays (0x020a1550), each corner's contact pushes the
// body (0x020a0a74); the averaged contact normal takes its part out of unk_228, the impulses (unk_120, unk_12C) are
// added to unk_228 and unk_264 over their count, and the speed is damped.
// Matching needed: vf9's second argument (the zero stays in r2 for it), the roof height in a local added before
// unk_098.y, (int) on the loops' size(), the scaled vectors added field by field (V3(...) += takes the field's
// address), 0x020a49a0's scale helper for n * 15, the negated row 1 through a Vec temporary, and the depth's absolute
// value as a ?: in the call to operator*. The test of k is dead code the ROM keeps (k is never 0).
void Unk_020a58ac::func_020a17c0() {
    unk_12C = 0;
    unk_130 = 0;
    unk_134 = 0;
    unk_120 = 0;
    unk_124 = 0;
    unk_128 = 0;
    unk_13C = 0;
    unk_140 = 0;
    unk_144 = 0;
    unk_138 = 0;
    unk_148 = 0;
    unk_14C = 0;
    unk_150 = 0;
    Unk_020debe8* world = Unk_020dec44_T<Unk_020debe8>::s_instance;
    world->vf9(1, 0);
    u8 wasOnGround = unk_104;
    unk_118 = 0;
    unk_104 = 0;
    unk_214 = 0;
    for (int i = 0; i < (int)unk_244.size(); i++) {
        func_020a15f0(unk_244[i], &unk_154[i]);
    }
    fx32 h = FX_Mul(FX_Mul(unk_304->unk_27C, FX32_HALF), 0xae1);
    Unk_020738a0_Vec up(0, h + unk_098.y, 0);
    Unk_020738a0_Vec c0(unk_37C);
    Unk_020738a0_Vec c1(unk_370);
    Unk_020738a0_Vec c2(unk_394);
    Unk_020738a0_Vec c3(unk_388);
    func_020a13e8(0, up, c0);
    func_020a13e8(1, up, c1);
    func_020a13e8(2, up, c2);
    func_020a13e8(3, up, c3);
    if (unk_0D4.row1.y >= 0) {
        unk_3EC = 0;
    } else {
        unk_3EC = 1;
        Unk_0205d438_Seg seg;
        seg.unk_00.x = unk_0D4.row3.x;
        seg.unk_00.y = unk_0D4.row3.y;
        seg.unk_00.z = unk_0D4.row3.z;
        seg.unk_0C.x = unk_0D4.row1.x;
        seg.unk_0C.y = unk_0D4.row1.y;
        seg.unk_0C.z = unk_0D4.row1.z;
        seg.unk_18 = 0x2000;
        Unk_020dec44_T<Unk_020debe8>::s_instance->vf10(&seg, &unk_1B4[4]);
    }
    if (unk_36A || unk_36B) {
        unk_3F8 = 1;
        Unk_0205d438_Seg seg;
        seg.unk_00.x = unk_0D4.row3.x;
        seg.unk_00.y = unk_0D4.row3.y;
        seg.unk_00.z = unk_0D4.row3.z;
        Unk_020738a0_Vec d(-unk_0D4.row1.x, -unk_0D4.row1.y, -unk_0D4.row1.z);
        seg.unk_0C.x = d.x;
        seg.unk_0C.y = d.y;
        seg.unk_0C.z = d.z;
        seg.unk_18 = FX32_ONE;
        Unk_020dec44_T<Unk_020debe8>::s_instance->vf10(&seg, &unk_1B4[5]);
    }
    world->vf11();
    int touching = 0;
    for (int i = 0; i < (int)unk_244.size(); i++) {
        u8 c = func_020a1550(unk_244[i], unk_154[i]);
        unk_106[i] = c;
        if (c) {
            touching++;
        }
    }
    unk_105 = touching == 4;
    unk_214 = !wasOnGround && unk_104;
    unk_30C = 0;
    unk_32C = 0;
    func_020a0a74(0, c0);
    func_020a0a74(1, c1);
    func_020a0a74(2, c2);
    func_020a0a74(3, c3);
    if (unk_3EC) {
        if (unk_1B4[4].size() != 0) {
            unk_3F0 = unk_1B4[4][0].unk_08.y + FX32_ONE;
        } else {
            unk_3EC = 0;
        }
        unk_1B4[4].clear();
    }
    if (unk_3F8) {
        if (unk_1B4[5].size() != 0) {
            fx32 t = unk_234 - FX32_ONE;
            if (t > 0x5000) {
                t = 0x5000;
            }
            if (t < 0) {
                t = 0;
            }
            const Unk_0205d438_Hit& h = unk_1B4[5][0];
            t = FX_Mul(FX_Div(t, 0x5000), 0x2000);
            Unk_020738a0_Vec m = (h.unk_00 < 0 ? -h.unk_00 : h.unk_00) * Unk_020738a0_Vec(-h.unk_14.x, -h.unk_14.y, -h.unk_14.z);
            Unk_020738a0_Vec a(FX_Mul(m.x, t), FX_Mul(m.y, t), FX_Mul(m.z, t));
            unk_228 += a.x;
            unk_22C += a.y;
            unk_230 += a.z;
        }
        unk_3F8 = 0;
        unk_1B4[5].clear();
    }
    if (unk_138 <= 0) {
        return;
    }
    unk_13C /= unk_138;
    unk_140 /= unk_138;
    unk_144 /= unk_138;
    V3(unk_228) = func_020a5024_project(V3(unk_228), V3(unk_13C));
    if (unk_3F9) {
        return;
    }
    fx32 inv = FX_Inv((fx32)(unk_138 * FX32_ONE + 0.5));
    Unk_020738a0_Vec a(FX_Mul(unk_120, inv), FX_Mul(unk_124, inv), FX_Mul(unk_128, inv));
    unk_228 += a.x;
    unk_22C += a.y;
    unk_230 += a.z;
    inv = FX_Inv((fx32)(unk_138 * FX32_ONE + 0.5));
    Unk_020738a0_Vec b(FX_Mul(unk_12C, inv), FX_Mul(unk_130, inv), FX_Mul(unk_134, inv));
    unk_264 += b.x;
    unk_268 += b.y;
    unk_26C += b.z;
    Unk_020738a0_Vec n(V3(unk_120));
    n.normalize();
    if (unk_3FA && unk_330 < 16 && n.y > 0xe3d && n.y < 0xfae) {
        Unk_020738a0_Vec c = func_020a49a0_scale(n, 0xf000);
        unk_228 += c.x;
        unk_22C += c.y;
        unk_230 += c.z;
    }
    fx32 k = n.y < unk_3FA ? 0xe66 : 0xf33;
    if (k != 0) {
        if (unk_3FA) {
            unk_228 = FX_Mul(unk_228, 0xef6);
            unk_230 = FX_Mul(unk_230, 0xef6);
        } else {
            unk_228 = FX_Mul(unk_228, 0xef6);
            unk_22C = FX_Mul(unk_22C, 0xef6);
            unk_230 = FX_Mul(unk_230, 0xef6);
        }
        unk_320 -= 0x400;
        if (unk_320 < 0) {
            unk_320 = 0;
        }
    } else {
        unk_22C = FX_Mul(unk_22C, 0xacd);
    }
}

// 0x020a15f0, OK (called from 0x020a17c0): the ray down from w (along -row1), its hits into *hits. s is a copy of
// a with the fields added in place (a Vec made from the sums computes a and s field by field).
void Unk_020a58ac::func_020a15f0(Unk_020a58ac_244* w, std::vector<Unk_0205d438_Hit>* hits) {
    Unk_020738a0_Vec p = w->func_01fff308(unk_0D4);
    Unk_020738a0_Vec a(p.x - FX_Mul(unk_0D4.row1.x, w->unk_34), p.y - FX_Mul(unk_0D4.row1.y, w->unk_34),
                       p.z - FX_Mul(unk_0D4.row1.z, w->unk_34));
    Unk_020738a0_Vec s(a);
    s.x += FX_Mul(unk_0D4.row1.x, 0x1800);
    s.y += FX_Mul(unk_0D4.row1.y, 0x1800);
    s.z += FX_Mul(unk_0D4.row1.z, 0x1800);
    if (s.y < 20) {
        s.y = 20;
    }
    Unk_0205d438_Seg seg;
    seg.unk_00.x = s.x;
    seg.unk_00.y = s.y;
    seg.unk_00.z = s.z;
    Unk_020738a0_Vec d(-unk_0D4.row1.x, -unk_0D4.row1.y, -unk_0D4.row1.z);
    seg.unk_0C.x = d.x;
    seg.unk_0C.y = d.y;
    seg.unk_0C.z = d.z;
    seg.unk_18 = 0x1800 + 0x1332;
    hits->clear();
    Unk_020dec44_T<Unk_020debe8>::s_instance->vf10(&seg, hits);
}

// 0x020a1550, OK (called from 0x020a17c0): w from the first hit of a list (none: not touching).
u8 Unk_020a58ac::func_020a1550(Unk_020a58ac_244* w, const std::vector<Unk_0205d438_Hit>& hits) {
    if (hits.empty()) {
        w->unk_00 = 0;
        w->unk_28 = w->unk_34 - 0x1332;
        return 0;
    }
    const Unk_0205d438_Hit& h = hits[0];
    s32 depth = 0x1800 - h.unk_00;
    w->unk_28 = depth;
    w->unk_2C = depth;
    w->unk_00 = depth > 0;
    w->unk_04.x = h.unk_14.x;
    w->unk_04.y = h.unk_14.y;
    w->unk_04.z = h.unk_14.z;
    w->func_01fff404();
    if (w->unk_00) {
        unk_104 = 1;
    }
    return w->unk_00;
}

// 0x020a13e8, OK (called from 0x020a17c0): the segment from..to (both in the object's space, moved by the matrix), its
// hits into unk_1B4[i]. What matching needed: the copy c (a held in registers over the second call), the difference
// taken in place in c (z, y, x) before its fields are stored, len stored after FX_InvFx64c, fy and fz read first (the
// ROM loads y, z, x) and the unk_00 stores in y, x, z order.
void Unk_020a58ac::func_020a13e8(int i, const Unk_020738a0_Vec& to, const Unk_020738a0_Vec& from) {
    if (unk_36A) {
        return;
    }
    if (unk_3F4 > 6) {
        return;
    }
    Unk_0205d438_Seg seg;
    fx32 fy = from.y;
    fx32 fz = from.z;
    Unk_020738a0_Vec a(from.x, fy, fz);
    MTX_MultVec43(&a, (const MtxFx43*)&unk_0D4, &a);
    Unk_020738a0_Vec c(a);
    Unk_020738a0_Vec b(to);
    MTX_MultVec43(&b, (const MtxFx43*)&unk_0D4, &b);
    seg.unk_00.y = b.y;
    seg.unk_00.x = b.x;
    seg.unk_00.z = b.z;
    c.z -= b.z;
    c.y -= b.y;
    c.x -= b.x;
    seg.unk_0C.x = c.x;
    seg.unk_0C.y = c.y;
    seg.unk_0C.z = c.z;
    fx32 len = VEC_Mag((const VecFx32*)&seg.unk_0C);
    fx64c inv = FX_InvFx64c(len);
    seg.unk_18 = len;
    seg.unk_0C.x = FX_Mul32x64c(seg.unk_0C.x, inv);
    seg.unk_0C.y = FX_Mul32x64c(seg.unk_0C.y, inv);
    seg.unk_0C.z = FX_Mul32x64c(seg.unk_0C.z, inv);
    Unk_020dec44_T<Unk_020debe8>::s_instance->vf10(&seg, &unk_1B4[i]);
}
