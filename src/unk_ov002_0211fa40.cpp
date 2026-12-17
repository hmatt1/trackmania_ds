// Overlay 2, 0x0211fa40..0x02120bf4 (.text, ARM), 0x0212db20..0x0212db24 (.data: std::sort constant -4), DTCM .bss
// 0x027e0bb4 (data_027e0bb4).
//
// Unk_027e0bb4 (data_027e0bb4, 0x244 bytes): the players manager. Holds four player pointer vectors (all players,
// two auxiliary/sorted lists, ghosts), the human player index (unk_34), the ghost index (unk_23C), and an 8x8
// symmetric fx64 squared-distance table between players (unk_3C).
// Names are placeholders except where the code shows what a thing is.
#include <nitro.h>
#include <algorithm>
#include <vector>

#include <nitro/code32.h>

// ---- what the unit uses from elsewhere (dsd's names) ----

struct Unk_027e0bb4_Elem {
    virtual ~Unk_027e0bb4_Elem();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(u8 a);
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9(int a);
    u8 unk_04[0x4c];
    u32 unk_50;
};

struct Unk_ov002_0211171c : Unk_027e0bb4_Elem {
    u8 unk_54[0xdc - 0x54];
    Unk_ov002_0211171c(s32 a);
};

struct Unk_ov002_02111c84 : Unk_027e0bb4_Elem {
    u8 unk_54[0xf8 - 0x54];
    Unk_ov002_02111c84(s32 a);
};

struct Unk_ov002_02112538 : Unk_027e0bb4_Elem {
    u8 unk_54[0x3b4 - 0x54];
    Unk_ov002_02112538(s32 a);
};

struct Unk_ov002_0212e598_58 {
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
};

struct Unk_ov002_0212e598 {
    u8 unk_00[0x58];
    Unk_ov002_0212e598_58* unk_58;
};

struct Unk_027e0bb4 {
    std::vector<Unk_027e0bb4_Elem*> unk_00;
    std::vector<Unk_027e0bb4_Elem*> unk_0C;
    std::vector<Unk_027e0bb4_Elem*> unk_18;
    std::vector<Unk_027e0bb4_Elem*> unk_24;
    u32 unk_30;
    s32 unk_34;
    u32 unk_38;
    fx64 unk_3C[8][8];
    s32 unk_23C;
    u32 unk_240;

    Unk_027e0bb4();
    ~Unk_027e0bb4();
};

extern "C" {
extern Unk_027e0bb4* data_027e0bb4;
extern Unk_ov002_0212e598* data_ov002_0212e598;

MtxFx43* func_ov002_021108fc(Unk_027e0bb4_Elem* p);

void func_ov002_0211fa40(Unk_027e0bb4* self, Unk_027e0bb4_Elem* p);
Unk_027e0bb4_Elem* func_ov002_0211fb90(Unk_027e0bb4* self, BOOL flag);
Unk_027e0bb4_Elem* func_ov002_0211fd7c(Unk_027e0bb4* self);
Unk_027e0bb4_Elem* func_ov002_0211feec(Unk_027e0bb4* self);
Unk_027e0bb4_Elem* func_ov002_02120068(Unk_027e0bb4* self, u32 i);
Unk_027e0bb4_Elem* func_ov002_02120074(Unk_027e0bb4* self);
void func_ov002_02120084(Unk_027e0bb4* self, int a);
void func_ov002_021200f8(Unk_027e0bb4* self);
void func_ov002_021201e0(Unk_027e0bb4* self);
void func_ov002_02120258(Unk_027e0bb4* self);
bool func_ov002_021204c8(Unk_027e0bb4_Elem* a, Unk_027e0bb4_Elem* b);
}

// ---- the unit ----

// The one Unk_027e0bb4 (src/unk_02091efc.cpp makes and deletes it), in DTCM.
// REVISIT: that this object defines it is read from the DTCM order and the constructor's place (docs/
// 2026-12-10_dtcm_notes.md), not shown.
#include <nitro/dtcm_begin.h>
Unk_027e0bb4* data_027e0bb4;
#include <nitro/dtcm_end.h>

bool func_ov002_021204c8(Unk_027e0bb4_Elem* a, Unk_027e0bb4_Elem* b) {
    return a->unk_50 < b->unk_50;
}

Unk_027e0bb4::Unk_027e0bb4()
    : unk_30(0), unk_34(0), unk_38(0), unk_23C(-1), unk_240(0) {
    for (u32 i = 0; i < 8; i++) {
        for (u32 j = 0; j < 8; j++) {
            unk_3C[i][j] = 0;
        }
    }
    unk_24.reserve(8);
    unk_00.reserve(8);
    unk_0C.reserve(8);
    unk_18.reserve(8);
}

Unk_027e0bb4::~Unk_027e0bb4() {
    for (std::vector<Unk_027e0bb4_Elem*>::iterator it = unk_00.begin(); it != unk_00.end(); ++it) {
        (*it)->vf3();
    }
    for (int i = 0; i < unk_00.size(); i++) {
        delete unk_00[i];
    }
    unk_00.clear();
    unk_0C.clear();
    unk_18.clear();
    unk_24.clear();
    data_027e0bb4 = 0;
}

void func_ov002_02120258(Unk_027e0bb4* self) {
    for (std::vector<Unk_027e0bb4_Elem*>::iterator it = self->unk_00.begin(); it != self->unk_00.end(); ++it) {
        (*it)->vf2();
    }
}

void func_ov002_021201e0(Unk_027e0bb4* self) {
    for (std::vector<Unk_027e0bb4_Elem*>::iterator it = self->unk_00.begin(); it != self->unk_00.end(); ++it) {
        (*it)->vf5();
    }
    if (data_ov002_0212e598->unk_58 != 0) {
        data_ov002_0212e598->unk_58->vf12();
    }
}

void func_ov002_021200f8(Unk_027e0bb4* self) {
    for (u32 i = 0; i < 8; i++) {
        for (u32 j = 0; j < 8; j++) {
            self->unk_3C[i][j] = 0;
        }
    }
    std::sort(self->unk_00.begin(), self->unk_00.end(), func_ov002_021204c8);
    std::sort(self->unk_0C.begin(), self->unk_0C.end(), func_ov002_021204c8);
    for (std::vector<Unk_027e0bb4_Elem*>::iterator it = self->unk_00.begin(); it != self->unk_00.end(); ++it) {
        (*it)->vf8();
    }
}

void func_ov002_02120084(Unk_027e0bb4* self, int a) {
    func_ov002_021108fc(self->unk_00[self->unk_34]);
    for (int i = 0; i < self->unk_00.size(); i++) {
        Unk_027e0bb4_Elem* e = self->unk_00[i];
        e->vf9(a);
        func_ov002_0211fa40(self, e);
    }
}

Unk_027e0bb4_Elem* func_ov002_02120074(Unk_027e0bb4* self) {
    return self->unk_00[self->unk_34];
}

Unk_027e0bb4_Elem* func_ov002_02120068(Unk_027e0bb4* self, u32 i) {
    return self->unk_24[i];
}

Unk_027e0bb4_Elem* func_ov002_0211feec(Unk_027e0bb4* self) {
    Unk_027e0bb4_Elem* e = new Unk_ov002_02111c84(self->unk_00.size());
    self->unk_00.push_back(e);
    self->unk_0C.push_back(e);
    self->unk_18.push_back(e);
    self->unk_34 = self->unk_00.size() - 1;
    return e;
}

Unk_027e0bb4_Elem* func_ov002_0211fd7c(Unk_027e0bb4* self) {
    Unk_027e0bb4_Elem* e = new Unk_ov002_02112538(self->unk_00.size());
    self->unk_00.push_back(e);
    self->unk_0C.push_back(e);
    self->unk_18.push_back(e);
    return e;
}

Unk_027e0bb4_Elem* func_ov002_0211fb90(Unk_027e0bb4* self, BOOL flag) {
    Unk_027e0bb4_Elem* e = new Unk_ov002_0211171c(self->unk_00.size());
    self->unk_24.push_back(e);
    self->unk_00.push_back(e);
    self->unk_0C.push_back(e);
    self->unk_18.push_back(e);
    if (flag) {
        self->unk_23C = self->unk_00.size() - 1;
    }
    return e;
}

struct Unk_020738a0_Vec : VecFx32 {
    Unk_020738a0_Vec() {}
    Unk_020738a0_Vec(fx32 x_, fx32 y_, fx32 z_) {
        x = x_;
        y = y_;
        z = z_;
    }
    Unk_020738a0_Vec operator-(const VecFx32& o) const {
        return Unk_020738a0_Vec(x - o.x, y - o.y, z - o.z);
    }
};

void func_ov002_0211fa40(Unk_027e0bb4* self, Unk_027e0bb4_Elem* p) {
    const VecFx32& a = *(const VecFx32*)func_ov002_021108fc(p)->m[3];
    fx32 ax = a.x;
    fx32 ay = a.y;
    fx32 az = a.z;
    u32 idx = p->unk_50;
    for (int i = 0; i < self->unk_00.size(); i++) {
        Unk_027e0bb4_Elem* other = self->unk_00[i];
        if ((u32)i > idx) {
            const VecFx32& b = *(const VecFx32*)func_ov002_021108fc(other)->m[3];
            Unk_020738a0_Vec d = Unk_020738a0_Vec(ax, ay, az) - b;
            fx64 sum = 0;
            sum += ((fx64)d.x * d.x + 0x800LL) >> FX32_SHIFT;
            sum += ((fx64)d.y * d.y + 0x800LL) >> FX32_SHIFT;
            sum += ((fx64)d.z * d.z + 0x800LL) >> FX32_SHIFT;
            self->unk_3C[idx][i] = sum;
        } else if ((u32)i == p->unk_50) {
            self->unk_3C[idx][i] = 0;
        } else {
            self->unk_3C[idx][i] = self->unk_3C[i][idx];
        }
    }
}
