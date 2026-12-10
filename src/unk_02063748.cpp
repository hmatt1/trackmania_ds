// 0x02063748..0x0206472c (.text), 0x020dee88..0x020def34 (.data), DTCM 0x027e0060..0x027e0128 (.data) and
// 0x027e088c (.bss, since 2026-12-10, docs/2026-12-10_dtcm_notes.md): one translation unit, Thumb.
//
// The object behind data_020f35d4: 64 sounds placed in the world, each played through the sound object
// (data_020f35d8, src/unk_02060e30.cpp) with its volume and pan worked out each frame from where it is relative to
// a listener matrix (unk_D0C). They are slots of the same pool template the sound object uses (Unk_027e050c_T,
// src/unk_027e050c.h), here of 64 entries with a constructor; ids are (serial, slot, type 3). The interface
// Unk_020f35d4 has all its slots pure; Unk_020def2c_T under it keeps data_020f35d4 pointing at the one object, as
// Unk_020dee2c_T does for the sound object. The object's functions come in the reverse of their order here, then
// the copies of the inline functions and templates they need.
// Names are placeholders: an address, a vtable slot or an offset, nothing about what a thing is for.
#include <nitro.h>

// The object has no -1 temporaries (src/unk_020069b8.h).
#define UNK_020069B8_NO_FUNC_02044DB4

// ---- Unk_020def2c_T (vtable 0x020def2c): keeps data_020f35d4 pointing at the object while it lives ----
// REVISIT: defined before the sound object's headers (so before the pool's template) only because that gives the
// ROM's order of the copies (its D1 after the pool's first members), as Unk_020dee2c_T in src/unk_027e050c.h; where
// the original had it is not known.

struct Unk_020f35d4;
extern Unk_020f35d4* data_020f35d4;

template <class T>
struct Unk_020def2c_T {
    Unk_020def2c_T() { data_020f35d4 = (T*)this; }
    virtual ~Unk_020def2c_T() { data_020f35d4 = 0; }
};

#include "unk_020ded30.h"

// The sound object (data_020f35d8 is the same object through its interface).
extern Unk_020ded30* data_027e0508;

// ---- the placed sounds ----

// An id: a serial number, the slot and the type (3).
struct Unk_02063748_Id {
    s32 serial : 21;
    s32 slot : 8;
    s32 type : 3;

    bool operator==(const Unk_02063748_Id& o) const { return *(u32*)this == *(u32*)&o; }
};

// A position, zero when made.
struct Unk_02063748_Vec {
    fx32 x;
    fx32 y;
    fx32 z;
    Unk_02063748_Vec() : x(0), y(0), z(0) {}
};

// A placed sound (0x34 bytes): its links in the pool's lists, then the sound.
struct Unk_02063748_E {
    u32 next;
    u32 prev;
    Unk_02063748_Vec unk_08;  // where it is
    Unk_02060e30_Name unk_14;
    s32 unk_18;  // nearer than this: full volume
    s32 unk_1C;  // farther than this: none
    fx32 unk_20;  // 0x40000000 / (unk_1C - unk_18)
    u32 unk_24;  // the sound object's handle
    Unk_02063748_Id unk_28;
    u8 unk_2C_0 : 1;
    u8 unk_2C_1 : 1;
    u8 unk_2C_2 : 1;  // played by index (unk_30)
    s8 unk_2D;  // volume
    s8 unk_2E;  // volume heard
    s8 unk_2F;  // pan
    u32 unk_30;

    Unk_02063748_E();
    ~Unk_02063748_E();
};

typedef Unk_027e050c_T<Unk_02063748_E, 64> Unk_02063748_Pool;

// An id as the handle the functions take.
// REVISIT: func_0206400c passes its ids to vf8 through this, by value, only because the ROM copies the id to a
// stack temporary for each call; the original may have stored handles, not ids.
static inline u32 Unk_02063748_handle(Unk_02063748_Id id) {
    return *(u32*)&id;
}

// ---- Unk_020f35d4 (vtable 0x020deee0), on Unk_020def2c_T ----

struct Unk_020f35d4 : Unk_020def2c_T<Unk_020f35d4> {
    virtual void vf2(const MtxFx43* m) = 0;
    virtual void vf3(const MtxFx43* m) = 0;
    virtual u32 vf4(const Unk_02060e30_Name& name, fx32 x, fx32 y, fx32 z, s32 min, s32 max, u8 flag) = 0;
    virtual u32 vf5(const Unk_02060e30_Name& name, const MtxFx43* m, s32 min, s32 max, u8 flag) = 0;
    virtual u32 vf6(const Unk_02060e30_Name& name, const VecFx32* v, s32 min, s32 max, u8 flag) = 0;
    virtual u32 vf7(const Unk_02060e30_Name& name, u32 index, const VecFx32* v, s32 min, s32 max) = 0;
    virtual u32 vf8(u32 h, int fade) = 0;
    virtual void vf9(int fade) = 0;
    virtual void vf10(u32 h, fx32 x, fx32 y, fx32 z) = 0;
    virtual void vf11(u32 h, const MtxFx43* m) = 0;
    virtual void vf12(u32 h, const VecFx32* v) = 0;
    virtual void vf13(u32 h, int volume) = 0;
    virtual void vf14(u32 h, int pitch) = 0;
    virtual BOOL vf15(u32 h) = 0;
    virtual u32 vf16() = 0;
};

// ---- Unk_020dee90 (vtable 0x020dee90) ----

struct Unk_020dee90 : Unk_020f35d4 {
    s32 unk_04;  // sounds playing
    Unk_02063748_Pool unk_08;
    u32 unk_D08;  // the next serial number
    MtxFx43 unk_D0C;  // the listener

    Unk_020dee90();
    virtual ~Unk_020dee90();
    virtual void vf2(const MtxFx43* m);
    virtual void vf3(const MtxFx43* m);
    virtual u32 vf4(const Unk_02060e30_Name& name, fx32 x, fx32 y, fx32 z, s32 min, s32 max, u8 flag);
    virtual u32 vf5(const Unk_02060e30_Name& name, const MtxFx43* m, s32 min, s32 max, u8 flag);
    virtual u32 vf6(const Unk_02060e30_Name& name, const VecFx32* v, s32 min, s32 max, u8 flag);
    virtual u32 vf7(const Unk_02060e30_Name& name, u32 index, const VecFx32* v, s32 min, s32 max);
    virtual u32 vf8(u32 h, int fade);
    virtual void vf9(int fade);
    virtual void vf10(u32 h, fx32 x, fx32 y, fx32 z);
    virtual void vf11(u32 h, const MtxFx43* m);
    virtual void vf12(u32 h, const VecFx32* v);
    virtual void vf13(u32 h, int volume);
    virtual void vf14(u32 h, int pitch);
    virtual BOOL vf15(u32 h);
    virtual u32 vf16();
    virtual void vf17();

    void func_0206400c();
    void func_02063ea8();

    // A free slot moved to the playing list with a new id, or 0.
    Unk_02063748_E* alloc() {
        Unk_02063748_E* e;
        if (!unk_08.func_02062b80()) {
            e = 0;
        } else {
            u32 i = unk_08.func_02062bc0(0);
            unk_08.func_02062b9c(1, i);
            e = &unk_08.nodes[i];
            e->unk_28.type = 3;
            e->unk_28.slot = i;
            e->unk_28.serial = unk_D08;
            unk_D08 = (unk_D08 + 1) & 0xfffff;
            if (unk_D08 == 0) {
                unk_D08 = (unk_D08 + 1) & 0xfffff;
            }
        }
        return e;
    }
};

#include <nitro/dtcm_begin.h>
u8 data_027e0060[65] = {
    0x00, 0x01, 0x02, 0x02, 0x03, 0x04, 0x05, 0x06, 0x06, 0x07, 0x08, 0x09, 0x09, 0x0a, 0x0b, 0x0c,
    0x0d, 0x0e, 0x0e, 0x0f, 0x10, 0x11, 0x12, 0x13, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1a,
    0x1a, 0x1b, 0x1c, 0x1d, 0x1e, 0x1f, 0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27, 0x29, 0x2a,
    0x2b, 0x2c, 0x2d, 0x2e, 0x2f, 0x31, 0x32, 0x33, 0x35, 0x36, 0x37, 0x39, 0x3a, 0x3b, 0x3d, 0x3e,
    0x3f,
};
u16 data_027e00a4[65] = {
    0x1000, 0x0ff2, 0x0fe5, 0x0fd6, 0x0fc8, 0x0fb9, 0x0faa, 0x0f9c, 0x0f8b, 0x0f7c, 0x0f6c, 0x0f5e, 0x0f4f,
    0x0f3f, 0x0f2e, 0x0f1e, 0x0f0d, 0x0efd, 0x0eec, 0x0edb, 0x0eca, 0x0eb9, 0x0ea7, 0x0e95, 0x0e83, 0x0e72,
    0x0e5f, 0x0e4d, 0x0e3b, 0x0e28, 0x0e16, 0x0e03, 0x0df0, 0x0ddd, 0x0dca, 0x0db7, 0x0da2, 0x0d8f, 0x0d7c,
    0x0d67, 0x0d53, 0x0d3f, 0x0d2b, 0x0d15, 0x0d02, 0x0ced, 0x0cd9, 0x0cc3, 0x0caf, 0x0c9a, 0x0c85, 0x0c6f,
    0x0c59, 0x0c44, 0x0c2e, 0x0c18, 0x0c02, 0x0bed, 0x0bd7, 0x0bc0, 0x0baa, 0x0b93, 0x0b7e, 0x0b67, 0x0b50,
};
// The Unk_020dee90 NitroMain makes (src/unk_02003000.cpp, 0x020033a8) and calls each frame.
// REVISIT: that this object defines it is read from the DTCM order, not shown: it stands right after
// unk_02060e30's .dtcm.bss, where this object's would; NitroMain's other DTCM pointers stand with their classes'
// files too (docs/2026-12-10_dtcm_notes.md).
Unk_020dee90* data_027e088c;
#include <nitro/dtcm_end.h>

Unk_02063748_E::Unk_02063748_E() : unk_18(0), unk_1C(0), unk_20(0), unk_24(0) {
    unk_2C_0 = 0;
    unk_2C_1 = 0;
    unk_2C_2 = 0;
    unk_2D = 0;
    unk_2E = 0;
    unk_2F = 0;
    unk_30 = 0;
    unk_24 = data_020f35d8->vf22();
    unk_28.slot = 0xfe;
}

Unk_020dee90::Unk_020dee90() {
    unk_D08 = 0;
    if (unk_D08 == 0) {
        unk_D08++;
    }
    unk_04 = 0;
    MTX_Identity43(&unk_D0C);
}

Unk_020dee90::~Unk_020dee90() {
    vf9(0);
}

Unk_02063748_E::~Unk_02063748_E() {}

// The pool's order for vf17: the louder first.
static int func_02064254(Unk_02063748_E* a, Unk_02063748_E* b) {
    return b->unk_2E - a->unk_2E;
}

void Unk_020dee90::vf17() {
    if (data_027e0508->unk_10C == 0) {
        func_0206400c();
        unk_08.func_02064440(1, func_02064254);
        func_02063ea8();
    }
}

// Each playing sound's volume and pan from where it is; the ones out of reach stopped.
void Unk_020dee90::func_0206400c() {
    Unk_020f35d8* snd = data_020f35d8;
    u32 i;
    BOOL stop;
    BOOL update;
    BOOL restart;
    s32 vol;
    fx32 slope;
    Unk_02063748_Id id;
    VecFx32 pos;
    u32 next;
    for (i = unk_08.func_02062bc0(1); i != 1; i = next) {
        next = unk_08.nodes[i].next;
        Unk_02063748_E* e = &unk_08.nodes[i];
        id = e->unk_28;
        if (!e->unk_2C_0 && !e->unk_2C_1 && !snd->vf20(e->unk_24)) {
            vf8(Unk_02063748_handle(id), 0);
            unk_04--;
        } else {
            pos.x = e->unk_08.x;
            pos.y = e->unk_08.y;
            pos.z = e->unk_08.z;
            MTX_MultVec43(&pos, &unk_D0C, &pos);
            s32 d = VEC_Mag(&pos) >> FX32_SHIFT;
            s32 max = e->unk_1C;
            slope = e->unk_20;
            s32 min = e->unk_18;
            vol = e->unk_2D;
            if (d > min) {
                if (d >= max) {
                    vol = 0;
                } else {
                    fx64 t = (fx64)vol * (d - min);
                    vol -= (s32)(t * slope >> 30);
                }
            }
            stop = FALSE;
            update = FALSE;
            restart = FALSE;
            if (!e->unk_2C_0) {
                if (d >= max) {
                    stop = TRUE;
                } else {
                    update = TRUE;
                }
            } else if (snd->vf21(e->unk_24)) {
                if (!snd->vf20(e->unk_24) || d >= max) {
                    restart = TRUE;
                } else {
                    update = TRUE;
                }
            } else if (d < max) {
                update = TRUE;
            }
            if (stop) {
                vf8(Unk_02063748_handle(id), 0);
            } else if (restart) {
                e->unk_24 = snd->vf12(e->unk_24, 0);
                e->unk_2E = 0;
                e->unk_2C_1 = 0;
                unk_04--;
            } else if (update) {
                fx32 z = pos.z;
                fx32 x = pos.x;
                if (z < 0) {
                    z = -z;
                }
                x = -x;
                s32 p = FX_CosIdx(FX_Atan2Idx(z, x)) * 127 >> FX32_SHIFT;
                s32 k;
                if (p >= 0) {
                    k = p >> 1;
                } else {
                    k = -p >> 1;
                }
                s32 v = (fx32)(((fx64)(vol << FX32_SHIFT) * data_027e00a4[k] + 0x800) >> FX32_SHIFT) >> FX32_SHIFT;
                s32 pan;
                if (p >= 0) {
                    pan = data_027e0060[k] << 1;
                } else {
                    pan = -data_027e0060[k] << 1;
                }
                e->unk_2E = v;
                e->unk_2F = pan;
                e->unk_2C_1 = 0;
            }
        }
    }
}

// The sounds that should be heard started (at most 8 at once: past that, one playing is stopped for it), and the
// volume and pan of those playing set.
void Unk_020dee90::func_02063ea8() {
    Unk_020f35d8* snd = data_020f35d8;
    u32 next;
    for (u32 i = unk_08.func_02062bc0(1); i != 1; i = next) {
        next = unk_08.nodes[i].next;
        Unk_02063748_E* e = &unk_08.nodes[i];
        u32 h = e->unk_24;
        BOOL had = h != snd->vf22();
        if (e->unk_2E > 0 && !snd->vf20(h)) {
            if (unk_04 < 8) {
                if (e->unk_2C_2) {
                    e->unk_24 = snd->vf11(e->unk_14, e->unk_30);
                } else {
                    e->unk_24 = snd->vf8(e->unk_14);
                }
                if (snd->vf21(e->unk_24) && !had) {
                    unk_04++;
                }
            } else {
                for (u32 j = unk_08.func_02064664(1); j != 1; j = unk_08.nodes[j].prev) {
                    if (snd->vf20(e->unk_24)) {
                        e->unk_24 = snd->vf12(e->unk_24, 0);
                        if (e->unk_2C_2) {
                            e->unk_24 = snd->vf11(e->unk_14, e->unk_30);
                        } else {
                            e->unk_24 = snd->vf8(e->unk_14);
                        }
                        if (!snd->vf21(e->unk_24)) {
                            unk_04--;
                        }
                        break;
                    }
                }
            }
        }
        if (snd->vf20(e->unk_24)) {
            snd->vf16(e->unk_24, e->unk_2F);
            vf13(e->unk_24, e->unk_2E);
        }
    }
}

void Unk_020dee90::vf2(const MtxFx43* m) {
    MI_CpuCopyFast(m, &unk_D0C, sizeof(MtxFx43));
}

// The listener from a camera matrix: its inverse (the rotation transposed, the position turned back).
void Unk_020dee90::vf3(const MtxFx43* m) {
    unk_D0C._00 = m->_00;
    unk_D0C._01 = m->_10;
    unk_D0C._02 = m->_20;
    unk_D0C._10 = m->_01;
    unk_D0C._11 = m->_11;
    unk_D0C._12 = m->_21;
    unk_D0C._20 = m->_02;
    unk_D0C._21 = m->_12;
    unk_D0C._22 = m->_22;
    fx64 x = -m->_30;
    fx64 y = -m->_31;
    fx64 z = -m->_32;
    unk_D0C._30 = (fx32)((x * unk_D0C._00 + y * unk_D0C._10 + z * unk_D0C._20) >> FX32_SHIFT);
    unk_D0C._31 = (fx32)((x * unk_D0C._01 + y * unk_D0C._11 + z * unk_D0C._21) >> FX32_SHIFT);
    unk_D0C._32 = (fx32)((x * unk_D0C._02 + y * unk_D0C._12 + z * unk_D0C._22) >> FX32_SHIFT);
}

u32 Unk_020dee90::vf4(const Unk_02060e30_Name& name, fx32 x, fx32 y, fx32 z, s32 min, s32 max, u8 flag) {
    if (!unk_08.func_02062b80()) {
        return data_020f35d8->vf22();
    }
    // REVISIT: zz (and reading it back from v.z) only so z gets a stack slot of its own before v, after x's and
    // y's homes, as in the ROM (a plain copy is propagated away). The original may have passed the position some
    // other way (three fields of a struct?).
    fx32 zz = z;
    VecFx32 v;
    v.x = x;
    v.y = y;
    v.z = zz;
    zz = v.z;
    MTX_MultVec43(&v, &unk_D0C, &v);
    s32 d = VEC_Mag(&v) >> FX32_SHIFT;
    if (!flag && d >= max) {
        return data_020f35d8->vf22();
    }
    Unk_02063748_E* e = alloc();
    if (e == 0) {
        return data_020f35d8->vf22();
    }
    e->unk_08.x = x;
    e->unk_08.y = y;
    e->unk_08.z = zz;
    e->unk_14 = name;
    e->unk_18 = min;
    e->unk_1C = max;
    e->unk_24 = data_020f35d8->vf22();
    e->unk_2C_0 = flag;
    e->unk_2D = 0x7f;
    e->unk_2C_1 = 1;
    e->unk_2C_2 = 0;
    e->unk_2E = 0;
    if (max == min) {
        e->unk_20 = 0x40000000;
    } else {
        e->unk_20 = FX_DivS32(0x40000000, max - min);
    }
    return *(u32*)&e->unk_28;
}

u32 Unk_020dee90::vf5(const Unk_02060e30_Name& name, const MtxFx43* m, s32 min, s32 max, u8 flag) {
    return vf4(name, m->_30, m->_31, m->_32, min, max, flag);
}

u32 Unk_020dee90::vf6(const Unk_02060e30_Name& name, const VecFx32* v, s32 min, s32 max, u8 flag) {
    return vf4(name, v->x, v->y, v->z, min, max, flag);
}

u32 Unk_020dee90::vf7(const Unk_02060e30_Name& name, u32 index, const VecFx32* v, s32 min, s32 max) {
    if (!unk_08.func_02062b80()) {
        return data_020f35d8->vf22();
    }
    VecFx32 t;
    t.x = v->x;
    t.y = v->y;
    t.z = v->z;
    MTX_MultVec43(&t, &unk_D0C, &t);
    Unk_02063748_E* e = alloc();
    if (e == 0) {
        return data_020f35d8->vf22();
    }
    e->unk_08.x = v->x;
    e->unk_08.y = v->y;
    e->unk_08.z = v->z;
    e->unk_14 = name;
    e->unk_18 = min;
    e->unk_1C = max;
    e->unk_24 = data_020f35d8->vf22();
    e->unk_2C_0 = 1;
    e->unk_2D = 0x7f;
    e->unk_2C_1 = 1;
    e->unk_2C_2 = 1;
    e->unk_30 = index;
    if (max == min) {
        e->unk_20 = 0x40000000;
    } else {
        e->unk_20 = FX_DivS32(0x40000000, max - min);
    }
    return *(u32*)&e->unk_28;
}

void Unk_020dee90::vf10(u32 h, fx32 x, fx32 y, fx32 z) {
    Unk_02063748_Id id;
    *(u32*)&id = h;
    s32 slot = id.slot;
    if (slot < 64) {
        Unk_02063748_E& e = unk_08.nodes[slot];
        e.unk_08.x = x;
        e.unk_08.y = y;
        e.unk_08.z = z;
    }
}

void Unk_020dee90::vf11(u32 h, const MtxFx43* m) {
    vf10(h, m->_30, m->_31, m->_32);
}

void Unk_020dee90::vf12(u32 h, const VecFx32* v) {
    vf10(h, v->x, v->y, v->z);
}

BOOL Unk_020dee90::vf15(u32 h) {
    Unk_02063748_Id id;
    *(u32*)&id = h;
    if (id.type == 3) {
        s32 slot = id.slot;
        if (slot == 0xfe) {
            return FALSE;
        }
        if (slot >= 64) {
            return FALSE;
        }
        if (unk_08.nodes[slot].unk_28 == id) {
            return TRUE;
        }
        return FALSE;
    }
    return data_020f35d8->vf21(h);
}

u32 Unk_020dee90::vf8(u32 h, int fade) {
    if (!vf15(h)) {
        return data_020f35d8->vf22();
    }
    Unk_02063748_Id id;
    *(u32*)&id = h;
    if (id.type == 3) {
        s32 slot = id.slot;
        // REVISIT: the offset first, then added to the pool's address, in two statements, only so the
        // multiplication comes before the pool's address as in the ROM (unk_08.nodes[slot] computes the address first).
        Unk_02063748_E* p = (Unk_02063748_E*)(slot * sizeof(Unk_02063748_E));
        p = (Unk_02063748_E*)((u32)&unk_08 + (u32)p);
        Unk_02063748_E& e = *p;
        if (data_020f35d8->vf21(e.unk_24)) {
            e.unk_24 = data_020f35d8->vf12(e.unk_24, fade);
            unk_04--;
        }
        e.unk_28.slot = 0xfe;
        e.unk_28.serial = 0;
        unk_08.func_02062b9c(0, slot);
        return data_020f35d8->vf22();
    }
    return h;
}

void Unk_020dee90::vf13(u32 h, int volume) {
    Unk_02063748_Id id;
    *(u32*)&id = h;
    if (id.type != 3) {
        data_020f35d8->vf17(h, volume);
        return;
    }
    s32 slot = id.slot;
    if (slot < 64) {
        Unk_02063748_E& e = unk_08.nodes[slot];
        e.unk_2D = Unk_MIN(Unk_MAX(volume, 0), 127);
    }
}

void Unk_020dee90::vf14(u32 h, int pitch) {
    Unk_02063748_Id id;
    *(u32*)&id = h;
    if (id.type == 3) {
        s32 slot = id.slot;
        if (slot < 64) {
            data_027e0508->vf18(unk_08.nodes[slot].unk_24, pitch);
        }
    }
}

void Unk_020dee90::vf9(int fade) {
    if (unk_08.func_02062bc0(1) != 1) {
        do {
            Unk_02063748_E& e = unk_08.nodes[unk_08.func_02062bc0(1)];
            if (data_020f35d8->vf21(e.unk_24)) {
                e.unk_24 = data_020f35d8->vf12(e.unk_24, fade);
            }
            u32 i = unk_08.func_02062bc0(1);
            Unk_02063748_E& n = unk_08.nodes[i];
            n.unk_28.slot = 0xfe;
            n.unk_28.serial = 0;
            unk_08.func_02062b9c(0, i);
        } while (unk_08.func_02062bc0(1) != 1);
    }
    unk_04 = 0;
}

u32 Unk_020dee90::vf16() {
    return data_027e0508->vf22();
}
