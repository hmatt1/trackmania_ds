// 0x020052cc..0x02006600 (.text), 0x020db6a0..0x020db6f4 (.data), 0x020e54c0..0x020e54cc (.bss): one translation unit.
//
// Unk_02006588 is a base class: the classes with vtables at 0x020e2088, 0x020e2e88, ... reuse its functions and
// their constructors call its constructor. All of the unit is ARM code. The object's functions come in the reverse of
// their order here, after the copies of the inline virtual functions its vtable needs (0x020052cc..0x020052e0).
// The angles are radians in fx32 (0x6488 is 2 pi); the sine table is read as NitroSDK's SDK_FX_DYNAMIC_TABLE declares
// it (not const, so each value is loaded before the next call).
// Names here are placeholders: an address, a vtable slot or an offset, nothing about what a thing is for.
#include <nitro.h>
#include <nitro/code32.h>

#include <stdio.h>

// ---- what the unit uses from elsewhere (dsd's names) ----

struct Unk_02126ee4_Entry {
    u8 unk_00[0xc];
    VecFx32 unk_0C;
    VecFx32 unk_18;
    VecFx32 unk_24;
};

struct Unk_ov002_0212e598_Elem {
    u32 unk_00;
    u8 unk_04[0x24];
    VecFx32 unk_28;
    u8 unk_34[0x68];
    u8 unk_9C;
    u8 unk_9D;
    u8 unk_9E;
};

struct Unk_02006588;

struct Unk_ov002_0212e598 {
    u8 unk_0000[0x58];
    Unk_02006588* unk_0058;
    u8 unk_005C[4];
    Unk_ov002_0212e598_Elem* unk_0060[(0x2498 - 0x60) / 4];
    u8 unk_2498;
    u8 unk_2499[7];
    u8 unk_24A0;
    u8 unk_24A1[3];
    s32 unk_24A4;
    u8 unk_24A8[4];
    s32 unk_24AC;
};

struct Unk_ov002_0211015c_Obj {
    u8 unk_00[0xf8];
    u8 unk_F8;
};

struct Unk_02120074_Obj {
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
};

struct Unk_020e54c0 {
    virtual void vf0();
    virtual void vf1();
    virtual BOOL vf2(int arg);
    virtual void vf3();
    virtual BOOL vf4(int arg);
};

struct Unk_020ffc58 {
    u8 unk_00[0x10];
    s32 unk_10;
    u8 unk_14[0xc];
    s32 unk_20;
};

struct Unk_020f361c_Entry {
    u32 unk_00;
    u32 unk_04;
    u32 unk_08;
    u32 unk_0C;
};

// 16-byte records; the byte at +2 (an index, times 3) is in the first one.
union Unk_020f361c {
    struct {
        u8 unk_00[2];
        u8 unk_02;
    } header;
    Unk_020f361c_Entry entries[1];
};

struct Unk_020f35d0 {
    u8 unk_00[0x14];
    u8 unk_14[0xc];
    u8 unk_20[0xc];
    void func_0203d16c(void* a);
};

struct Unk_0212e5c0 {
    u8 unk_000[0x128];
    u8 unk_128[0x28];
    s32 unk_150;
    u8 unk_154[0xd];
    u8 unk_161;
};

// Counted objects: the count is in a virtual base.
struct Unk_020065f0 {
    virtual ~Unk_020065f0() {}
    s32 refCount;
};

struct Unk_027e0bb8_9C_18 {
    u8 unk_00[4];
    u8 unk_04;
    u8 unk_05;
    u8 unk_06;
};

struct Unk_027e0bb8_9C : virtual Unk_020065f0 {
    u8 unk_04[0x14];
    Unk_027e0bb8_9C_18* unk_18;
};

struct Unk_02005a3c {
    Unk_027e0bb8_9C* ptr;
    Unk_02005a3c(const Unk_02005a3c& other) : ptr(other.ptr) {
        if (ptr != 0) {
            ptr->refCount++;
        }
    }
    ~Unk_02005a3c() {
        if (ptr != 0) {
            Unk_020065f0& p = *ptr;
            p.refCount--;
            if (p.refCount == 0) {
                delete &p;
            }
        }
    }
};

struct Unk_027e0bb8 {
    u8 unk_00[0x9c];
    Unk_02005a3c unk_9C;
};

struct Unk_0203ddb0 {
    u8 unk_00[4];
    u8 unk_04[0x64];
    Unk_0203ddb0();
};

struct Unk_020a79ac {
    u8 unk_00[0x48];
    Unk_020a79ac();
};

struct Unk_ov002_02119484 {
    u8 unk_00[0x318];
    Unk_ov002_02119484();
};

extern "C" {
extern Unk_ov002_0212e598* data_ov002_0212e598;
extern void* data_ov002_0212e678;
extern Unk_0212e5c0* data_ov002_0212e5c0;
extern void* data_ov002_0212e518;
extern Unk_ov002_02119484* data_ov002_0212e5bc;
extern void* data_027e0bac;
extern void* data_027e0bb4;
extern Unk_027e0bb8* data_027e0bb8;
extern Unk_020f35d0* data_020f35d0;
extern Unk_0203ddb0* data_020f35dc;
extern Unk_020f361c* data_020f361c;
extern void* data_020f3634;
extern Unk_020ffc58* data_020ffc58;
extern void* data_020ffc44;
extern Unk_020a79ac* data_020ffca4;

u32 data_020e54c8;
u32 data_020e54c4;
Unk_020e54c0* data_020e54c0;

Unk_02126ee4_Entry* func_ov002_02126ee4(void* table, u32 id);
s32 func_ov002_021150ac(Unk_ov002_0212e598* p, Unk_ov002_0212e598_Elem* elem);
void func_ov002_02120bf4(Unk_027e0bb8* p, VecFx32* a, VecFx32* b);
void func_ov002_0210e8a0(void* p);
void func_ov002_0210e8c4(void* p);
void func_ov002_0210eb60(void* p);
void func_ov002_021201e0(void* p);
void func_ov002_021200f8(void* p);
Unk_02120074_Obj* func_ov002_02120074(void* p);
void func_ov002_02111758(Unk_02120074_Obj* p, int idx, int arg);
Unk_ov002_0212e598_Elem* func_ov002_02113e48(Unk_ov002_0212e598* p);
void func_ov002_02113d18(Unk_ov002_0212e598* p);
void func_ov002_02113844(Unk_ov002_0212e598* p);
BOOL func_ov002_02106bc0(Unk_ov002_0212e598_Elem* elem);
void func_ov002_0211d078(Unk_0212e5c0* p);
Unk_ov002_0211015c_Obj* func_ov002_0211015c(void* p, const char* str);
void func_ov002_02115b54(Unk_ov002_0212e598* p, s32 a);
void func_ov002_02115730(Unk_ov002_0212e598* p, s32 a, int b, int c);
void func_ov002_0211d3ac(Unk_0212e5c0* p, u8 a);
void func_ov002_0211d9b0(void* p, int a);
int func_ov002_0211d9b8(void* p);
void func_ov002_0211dc4c(void* p, int a, int b);
void func_ov002_0210faa0(void* p);
void func_ov002_0211b66c(Unk_0212e5c0* p);
void func_ov002_0211b3b0(Unk_0212e5c0* p);
void func_ov002_02116ee4(Unk_ov002_02119484* p, int a);
void func_0203d9a0(Unk_020f35d0* p, void* a, int b);
void func_020cbcf0(u32 a, s32 b);
void func_020429e8(void* p, int a);
void func_020a759c(Unk_020a79ac* p);
void func_02091a58(void* p, int a, int b, int c);
}

static inline Unk_0203ddb0* Unk_0203ddb0_getInstance() {
    if (data_020f35dc == 0) {
        data_020f35dc = new Unk_0203ddb0();
    }
    return data_020f35dc;
}

static inline Unk_020a79ac* Unk_020a79ac_getInstance() {
    if (data_020ffca4 == 0) {
        data_020ffca4 = new Unk_020a79ac();
    }
    return data_020ffca4;
}

static inline Unk_ov002_02119484* Unk_ov002_02119484_getInstance() {
    if (data_ov002_0212e5bc == 0) {
        data_ov002_0212e5bc = new Unk_ov002_02119484();
    }
    return data_ov002_0212e5bc;
}

// An angle in radians (fx32) to sine and cosine by NitroSDK's table.
static inline int RAD_TO_IDX(fx32 rad) {
    s32 r = FX_ModS32(rad, 0x6488);
    return r * 0xffff / 0x6488;
}

#define RotY(m, rad) MTX_RotY43((m), FX_SinIdx(RAD_TO_IDX(rad)), FX_CosIdx(RAD_TO_IDX(rad)))

// ---- Unk_02006588 ----

struct Unk_02042750 {
    Unk_02042750(u32 a) : unk_04(a), unk_08(2), unk_0C(0), unk_0D(0) {}
    virtual ~Unk_02042750() {}
    virtual void vf2();
    virtual void vf3(int arg);
    virtual void vf4() = 0;
    virtual void vf5() {}
    virtual void vf6();

    u32 unk_04;
    s32 unk_08;
    u8 unk_0C;
    u8 unk_0D;
};

struct Unk_02006588 : Unk_02042750 {
    Unk_02006588(u32 a);
    virtual ~Unk_02006588();
    virtual void vf3(int arg);
    virtual void vf4();
    virtual void vf7() {}
    virtual void vf8(BOOL arg);
    virtual void vf9();
    virtual void vf10(int index, int arg);
    virtual BOOL vf11() { return TRUE; }
    virtual void vf12() {}

    void func_020052e0(const VecFx32* src, int rot, Unk_ov002_0212e598_Elem* elem);
    void func_020056b0();

    s32 unk_10;
    u8 unk_14;
    s32 unk_18;
    s32 unk_1C;
    u8 unk_20;
    u8 unk_21;
    u8 unk_22;
    VecFx32 unk_24;
    VecFx32 unk_30;
    s32 unk_3C;
    u32 unk_40;
    u8 unk_44;
    u8 unk_45;
};

Unk_02006588::Unk_02006588(u32 a) : Unk_02042750(a) {
    unk_10 = 100;
    unk_14 = 1;
    unk_18 = -1;
    unk_1C = 2;
    unk_20 = 1;
    unk_21 = 0;
    unk_3C = 0;
    unk_40 = 0;
    unk_44 = 0;
    unk_45 = 0;
}

Unk_02006588::~Unk_02006588() {
}

void Unk_02006588::vf3(int arg) {
    if (arg == 0x23) {
        unk_1C = 2;
        unk_20 = 1;
        unk_21 = 0;
        unk_3C = 0;
        unk_40 = 0;
        unk_44 = 0;
        unk_45 = 0;
        unk_24.x = 0;
        unk_24.y = 0;
        unk_24.z = 0;
        unk_30.x = 0;
        unk_30.y = 0;
        unk_30.z = 0;
        unk_22 = 1;
        vf8(TRUE);
        Unk_0212e5c0* p = data_ov002_0212e5c0;
        func_ov002_0211b66c(p);
        func_ov002_0211b3b0(p);
        unk_14 = 1;
        unk_18 = -1;
        Unk_020f35d0* q = data_020f35d0;
        func_0203d9a0(q, q->unk_14, 0xc00);
        func_0203d9a0(q, q->unk_20, 0xc00);
        func_ov002_02116ee4(Unk_ov002_02119484_getInstance(), 0xf);
    }
}

void Unk_02006588::vf8(BOOL arg) {
    Unk_ov002_0212e598* p598 = data_ov002_0212e598;
    void* p0bb4 = data_027e0bb4;
    p598->unk_0058 = this;
    Unk_020ffc58* pffc58 = data_020ffc58;
    if (unk_21) {
        arg = TRUE;
    }
    if (!arg && unk_40 == 0) {
        arg = TRUE;
    }
    if (pffc58->unk_10 != 2 && pffc58->unk_10 != 4 && pffc58->unk_10 != 5) {
        Unk_0212e5c0* p = data_ov002_0212e5c0;
        if (arg) {
            func_ov002_021200f8(p0bb4);
            unk_14 = p598->unk_24A4 == 0;
            unk_18 = -1;
            func_ov002_0211d3ac(p, unk_14);
        } else {
            func_ov002_021201e0(p0bb4);
        }
    }
    if (pffc58->unk_10 != 6 && pffc58->unk_10 != 7) {
        func_ov002_0211d9b0(data_027e0bac, 1);
        void* q = data_027e0bac;
        func_ov002_0211dc4c(q, func_ov002_0211d9b8(q), 1);
    }
    Unk_ov002_0212e598_Elem* elem = 0;
    unk_21 = 0;
    if (arg) {
        unk_40 = 0;
        unk_1C = p598->unk_24AC;
        func_ov002_0210faa0(data_ov002_0212e518);
        elem = func_ov002_02113e48(p598);
        func_ov002_02113d18(p598);
        func_ov002_02113844(p598);
    }
    if (arg || unk_40 == 0) {
        unk_20 = 1;
        if (elem != 0) {
            func_ov002_02115730(p598, func_ov002_021150ac(p598, elem), 0, 0);
            func_020052e0(&elem->unk_28, elem->unk_9C, elem);
        }
        if (p598->unk_24A4 == 2) {
            unk_14 = 0;
            func_ov002_02120074(p0bb4)->vf8();
            func_ov002_021201e0(p0bb4);
        } else {
            func_ov002_02120074(p0bb4)->vf8();
        }
    } else {
        func_ov002_02115730(p598, unk_3C, 0, 0);
        func_ov002_02120bf4(data_027e0bb8, &unk_24, &unk_30);
        func_ov002_02120074(p0bb4)->vf8();
        func_ov002_021201e0(p0bb4);
    }
    if (p598->unk_24A4 == 0) {
        func_020a759c(Unk_020a79ac_getInstance());
    }
    func_02091a58(data_020ffc44, 0x3f, 0x3f, 0xf6);
}

void Unk_02006588::vf4() {
    Unk_ov002_0212e598* p598 = data_ov002_0212e598;
    Unk_020e54c0* pe54c0 = data_020e54c0;
    if (unk_21) {
        return;
    }
    if (!p598->unk_24A0) {
        return;
    }
    if (pe54c0->vf2(0x100)) {
        return;
    }
    if (!pe54c0->vf4(8)) {
        return;
    }
    if (p598->unk_24A4 == 0) {
        func_020429e8(data_020f3634, 0x50);
    }
}

void Unk_02006588::vf9() {
    Unk_ov002_0212e598_Elem* elem = func_ov002_02113e48(data_ov002_0212e598);
    if (elem != 0 && !func_ov002_02106bc0(elem)) {
        if (unk_40 == data_ov002_0212e598->unk_2498) {
            unk_21 = 1;
            func_ov002_0211d078(data_ov002_0212e5c0);
        }
        return;
    }
    if (unk_20) {
        unk_20 = 0;
        return;
    }
    Unk_ov002_0212e598_Elem* elem2 = func_ov002_02113e48(data_ov002_0212e598);
    BOOL result = elem2 != 0 ? func_ov002_02106bc0(elem2) : FALSE;
    if (!result) {
        return;
    }
    BOOL flag = TRUE;
    Unk_ov002_0212e598* p598 = data_ov002_0212e598;
    for (u32 i = 0; i < p598->unk_2498 - 1; i++) {
        char buf[20];
        snprintf(buf, sizeof(buf), "cp%d", i);
        Unk_ov002_0211015c_Obj* obj = func_ov002_0211015c(data_ov002_0212e518, buf);
        if (obj == 0) {
            return;
        }
        if (obj->unk_F8) {
            flag = FALSE;
            break;
        }
    }
    if (!flag) {
        return;
    }
    unk_1C--;
    if (unk_1C == 0) {
        unk_21 = 1;
        func_ov002_0211d078(data_ov002_0212e5c0);
    } else {
        Unk_ov002_0212e598* p598b = data_ov002_0212e598;
        func_ov002_02115b54(p598b, func_ov002_021150ac(p598b, elem));
    }
    for (u32 i = 0; i < p598->unk_2498 - 1; i++) {
        char buf[20];
        snprintf(buf, sizeof(buf), "cp%d", i);
        Unk_ov002_0211015c_Obj* obj = func_ov002_0211015c(data_ov002_0212e518, buf);
        if (obj == 0) {
            return;
        }
        obj->unk_F8 = 1;
    }
}

void Unk_02006588::vf10(int index, int arg) {
    Unk_ov002_0212e598* p598 = data_ov002_0212e598;
    u32 unk;
    Unk_ov002_0212e598_Elem* elem = p598->unk_0060[index];
    unk = elem->unk_00 & 0xff;
    Unk_02126ee4_Entry* entry = func_ov002_02126ee4(data_ov002_0212e678, unk);
    unk_40++;
    if (data_020ffc58->unk_20 != 0 || (unk != 0x81 && unk != 0x80)) {
        unk_3C = index;
        const VecFx32* src = &elem->unk_28;
        unk_24.x = src->x;
        unk_24.y = src->y;
        unk_24.z = src->z;
        unk_30 = entry->unk_24;
        const VecFx32* v = elem->unk_9E ? &entry->unk_18 : &entry->unk_0C;
        VecFx32 vAdd;
        vAdd.x = v->x;
        vAdd.y = v->y;
        vAdd.z = v->z;
        MtxFx43 m;
        switch (elem->unk_9C) {
        case 0:
            RotY(&m, 0);
            break;
        case 1:
            RotY(&m, 0x1922);
            break;
        case 2:
            RotY(&m, 0x3244);
            break;
        case 3:
            RotY(&m, 0x4b66);
            break;
        }
        MTX_MultVec33(&unk_30, (MtxFx33*)&m, &unk_30);
        MTX_MultVec33(&vAdd, (MtxFx33*)&m, &vAdd);
        unk_24.x += vAdd.x;
        unk_24.y += vAdd.y;
        unk_24.z += vAdd.z;
    }
    if (p598->unk_24A4 == 0) {
        func_ov002_02111758(func_ov002_02120074(data_027e0bb4), index, arg);
    }
}

void Unk_02006588::func_020056b0() {
    Unk_0212e5c0* p = data_ov002_0212e5c0;
    if (!p->unk_161) {
        func_ov002_0210e8a0(p->unk_128);
    }
    s32 n150 = p->unk_150;
    Unk_02005a3c ref(data_027e0bb8->unk_9C);
    if (n150 > 0x2000) {
        if (ref.ptr != 0) {
            ref.ptr->unk_18->unk_04 = 13;
            ref.ptr->unk_18->unk_05 = 0;
            ref.ptr->unk_18->unk_06 = 0;
        }
        if (unk_18 != 0) {
            Unk_020f35d0* q = data_020f35d0;
            q->func_0203d16c(Unk_0203ddb0_getInstance());
            unk_18 = 0;
        }
    } else if (n150 > 0x1000) {
        if (ref.ptr != 0) {
            ref.ptr->unk_18->unk_04 = 13;
            ref.ptr->unk_18->unk_05 = 0;
            ref.ptr->unk_18->unk_06 = 0;
        }
        if (unk_18 != 1) {
            Unk_020f35d0* q = data_020f35d0;
            q->func_0203d16c(Unk_0203ddb0_getInstance());
            unk_18 = 1;
        }
    } else if (n150 > 0) {
        if (ref.ptr != 0) {
            ref.ptr->unk_18->unk_04 = 0;
            ref.ptr->unk_18->unk_05 = 13;
            ref.ptr->unk_18->unk_06 = 0;
        }
        if (unk_18 != 2) {
            Unk_020f35d0* q = data_020f35d0;
            q->func_0203d16c(Unk_0203ddb0_getInstance());
            unk_18 = 2;
        }
    } else if (n150 == 0) {
        if (ref.ptr != 0) {
            ref.ptr->unk_18->unk_04 = 0;
            ref.ptr->unk_18->unk_05 = 0;
            ref.ptr->unk_18->unk_06 = 13;
        }
        unk_14 = 0;
        func_ov002_0210e8c4(p->unk_128);
        func_ov002_0210eb60(p->unk_128);
        func_ov002_0210e8a0(p->unk_128);
        func_ov002_021201e0(data_027e0bb4);
        Unk_020f361c* q = data_020f361c;
        func_020cbcf0(q->entries[q->header.unk_02 * 3 + 2].unk_04, data_020ffc58->unk_10);
        if (unk_18 != 3) {
            Unk_020f35d0* q2 = data_020f35d0;
            q2->func_0203d16c(Unk_0203ddb0_getInstance()->unk_04);
            unk_18 = 3;
        }
    }
}

void Unk_02006588::func_020052e0(const VecFx32* src, int rot, Unk_ov002_0212e598_Elem* elem) {
    VecFx32 v30;
    VecFx32 vAdd;
    VecFx32 v24;
    v30.x = 0;
    v30.y = 0;
    v30.z = -0xfff;
    vAdd.x = 0;
    vAdd.y = 0;
    vAdd.z = 0;
    v24.x = src->x;
    v24.y = src->y;
    v24.z = src->z;
    if (elem != 0) {
        Unk_02126ee4_Entry* entry = func_ov002_02126ee4(data_ov002_0212e678, elem->unk_00);
        v30 = entry->unk_24;
        vAdd = elem->unk_9E ? entry->unk_18 : entry->unk_0C;
    }
    MtxFx43 m;
    switch (rot) {
    case 0:
        RotY(&m, 0);
        break;
    case 1:
        RotY(&m, 0x1922);
        break;
    case 2:
        RotY(&m, 0x3244);
        break;
    case 3:
        RotY(&m, 0x4b66);
        break;
    }
    MTX_MultVec33(&v30, (MtxFx33*)&m, &v30);
    MTX_MultVec33(&vAdd, (MtxFx33*)&m, &vAdd);
    v24.x += vAdd.x;
    v24.y += vAdd.y;
    v24.z += vAdd.z;
    unk_24 = v24;
    unk_30 = v30;
    unk_3C = func_ov002_021150ac(data_ov002_0212e598, elem);
    func_ov002_02120bf4(data_027e0bb8, &v24, &v30);
}

