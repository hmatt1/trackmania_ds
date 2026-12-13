// Overlay 2, 0x0211d9b0..0x0211e660 (.text), 0x0212b760..0x0212b76c (.rodata), 0x0212d8b4..0x0212d900 (.data),
// DTCM .bss 0x027e0bac..0x027e0bb0: one translation unit.
//
// Unk_027e0bac (camera manager singleton data_027e0bac): owns the camera instances (kinds 1, 2, 3, 4, 5, 11),
// fixed-camera and camera-path maps, FOV boost/lerp, camera switching, and matrix/FOV blending.
#include <nitro/types.h>
#include <nitro/fx/fx.h>
#include <nitro/fx/fx_cp.h>
#include <nitro/fx/fx_mtx43.h>
#include <nitro/mi/memory.h>

#include <algorithm>
#include <map>
#include <vector>

#include "unk_020069b8.h"
#include "unk_0203df5c.h"
#include "unk_02042600.h"
#include "unk_02097eb0.h"
#include "unk_020a58ac.h"
#include "unk_020e54c0.h"
#include "unk_027e0bb4.h"

struct Unk_02069814_Vtx {
    fx32 x;
    fx32 y;
    fx32 z;
};

#include <nitro/code32.h>
struct Unk_027e0bac_Vec {
    fx32 x;
    fx32 y;
    fx32 z;
    Unk_027e0bac_Vec(fx32 x_, fx32 y_, fx32 z_) : x(x_), y(y_), z(z_) {}
};
#include <nitro/codereset.h>

struct Unk_020abae4 : Unk_020e1afc {
    u8 unk_68[0xC8 - 0x68];
    Unk_020abae4();
    virtual ~Unk_020abae4();
    virtual int vf11();
};

struct Unk_020ac75c : Unk_020e1afc {
    u8 unk_68[0xB0 - 0x68];
    Unk_020ac75c();
    virtual ~Unk_020ac75c();
    virtual int vf11();
};

struct Unk_ov002_0211f8b4 : Unk_020e1afc {
    u8 unk_68[0x88 - 0x68];
    Unk_ov002_0211f8b4(s32 kind);
    virtual ~Unk_ov002_0211f8b4();
    virtual int vf11();
};

struct Unk_020e2b7c : Unk_020e1afc {
    u8 unk_68[0xB0 - 0x68];
    Unk_020e2b7c() : Unk_020e1afc(4) { vf6(); }
    virtual ~Unk_020e2b7c();
    virtual void vf5(BOOL on);
    virtual void vf6();
    virtual void vf7(const Unk_020e1afc_Target* target, const VecFx32* vel, int flag);
    virtual int vf11();
};

#include <nitro/code32.h>
struct Unk_020e1b34 : Unk_020e1afc {
    Unk_027e0bac_Vec unk_68;
    Unk_027e0bac_Vec unk_74;
    // REVISIT: dead statements keep MWCC from inlining Unk_020e1afc(11) and Unk_027e0bac_Vec(0,0,0) inside this
    // inlined constructor, matching the ROM's out-of-line ARM copies (0x0211e114, 0x0211e124).
    Unk_020e1b34() : Unk_020e1afc(11), unk_68(0, 0, 0), unk_74(0, 0, 0) {
        int _x = 0;
        _x++; _x++; _x++; _x++; _x++; _x++; _x++; _x++; _x++; _x++;
    }
    virtual ~Unk_020e1b34();
    virtual void vf5(BOOL on);
    virtual void vf6();
    virtual void vf7(const Unk_020e1afc_Target* target, const VecFx32* vel, int flag);
    virtual int vf11();
};
#include <nitro/codereset.h>

struct Unk_ov002_02124314 : Unk_020e1afc {
    Unk_ov002_02124314() : Unk_020e1afc(5) {}
    virtual ~Unk_ov002_02124314();
    virtual void vf6();
    virtual void vf7(const Unk_020e1afc_Target* target, const VecFx32* vel, int flag);
    virtual int vf11();
};

struct Unk_027e0bac_FixedCam {
    VecFx32 pos;
    fx32 fov;

    Unk_027e0bac_FixedCam() {}
    Unk_027e0bac_FixedCam(const VecFx32& p, fx32 f) : pos(p), fov(f) {}
    Unk_027e0bac_FixedCam(const Unk_027e0bac_FixedCam& o) {
        pos.x = o.pos.x;
        pos.y = o.pos.y;
        pos.z = o.pos.z;
        fov = o.fov;
    }
};

struct Unk_027e0bac_020ffc58 {
    u8 unk_00[0x20];
    u32 unk_20;
};

struct Unk_027e0bac_Player {
    u8 unk_00[0xB4];
    Unk_020a58ac* unk_B4;
};

struct Unk_027e0bac {
    std::vector<Unk_020e1afc*> unk_00;
    std::map<Unk_020069b8_T<Unk_020f35fc>, Unk_027e0bac_FixedCam> unk_0C;
    std::map<Unk_020069b8_T<Unk_020f35fc>, std::vector<Unk_02069814_Vtx> > unk_18;
    s32 unk_24;
    fx32 unk_28;
    u8 unk_2C;
    s32 unk_30;
    fx32 unk_34;
    fx32 unk_38;
    fx32 unk_3C;
    fx32 unk_40;
    fx32 unk_44;
    u8 unk_48;
    u32 unk_4C;
    s32 unk_50;
    s32 unk_54;

    Unk_027e0bac();
    ~Unk_027e0bac();
};

extern "C" {
extern fx32 data_020f3638;
extern Unk_027e0bac_020ffc58* data_020ffc58;

void func_020567e0(MtxFx43* dst, const MtxFx43* a, const MtxFx43* b, fx32 t);
void func_020af9ec(void* p, u32 i, s32 v);

void func_ov002_0211d9b0(Unk_027e0bac* self, u8 allow);
s32 func_ov002_0211d9b8(Unk_027e0bac* self);
void func_ov002_0211d9c8(Unk_027e0bac* self, s32 kind);
void func_ov002_0211d9f4(Unk_027e0bac* self, fx32 defaultFov);
void func_ov002_0211dae0(Unk_027e0bac* self);
void func_ov002_0211dc10(Unk_027e0bac* self, const Unk_020069b8_T<Unk_020f35fc>& name, const VecFx32* pos, fx32 fov);
s32 func_ov002_0211dc30(Unk_027e0bac* self);
Unk_020e1afc* func_ov002_0211dc34(Unk_027e0bac* self, int i);
void func_ov002_0211dc3c(Unk_027e0bac* self, s32 kind, fx32 speed);
void func_ov002_0211dc4c(Unk_027e0bac* self, s32 kind, BOOL reset);
void func_ov002_0211dc74(Unk_027e0bac* self, s32 kind, BOOL instant, fx32 speed);
void func_ov002_0211dcf8(Unk_027e0bac* self, const Unk_020e1afc_Target* target, const VecFx32* vel, int flag);
}

#include <nitro/dtcm_begin.h>
Unk_027e0bac* data_027e0bac;
#include <nitro/dtcm_end.h>

static const s32 data_ov002_0212b760[3] = { 1, 3, 2 };

// REVISIT: volatile read keeps MWCC from reordering the c->unk_04 load after unk_00's data pointer load.
static inline s32 getCamKind(const Unk_020e1afc* c) {
    return *(const volatile s32*)&c->unk_04;
}

Unk_027e0bac::Unk_027e0bac()
    : unk_24(1),
      unk_28(0),
      unk_2C(0),
      unk_30(0),
      unk_34(0),
      unk_38(-4095),
      unk_3C(0),
      unk_40(0),
      unk_44(-4095),
      unk_48(0),
      unk_4C(0),
      unk_50(1),
      unk_54(0) {
    unk_00.resize(12);
    std::fill(unk_00.begin(), unk_00.end(), (Unk_020e1afc*)0);

    Unk_020e1afc* c;
    c = new Unk_020abae4();
    unk_00[getCamKind(c)] = c;
    c = new Unk_020ac75c();
    unk_00[getCamKind(c)] = c;
    c = new Unk_ov002_0211f8b4(3);
    unk_00[getCamKind(c)] = c;
    c = new Unk_020e2b7c();
    unk_00[getCamKind(c)] = c;
    c = new Unk_020e1b34();
    unk_00[getCamKind(c)] = c;
    c = new Unk_ov002_02124314();
    unk_00[getCamKind(c)] = c;

    func_ov002_0211dc74(this, 1, TRUE, FX32_ONE);
    unk_00[1]->vf6();
}

Unk_027e0bac::~Unk_027e0bac() {
    for (std::vector<Unk_020e1afc*>::iterator it = unk_00.begin(); it != unk_00.end(); ++it) {
        delete *it;
        *it = 0;
    }
    unk_00.clear();
}

void func_ov002_0211dcf8(Unk_027e0bac* self, const Unk_020e1afc_Target* target, const VecFx32* vel, int flag) {
    func_ov002_0211dae0(self);

    MtxFx43 mtxs[2];
    fx32 weights[2];
    fx32 fovSum;
    fx32 weightSum;
    fx32 maxWeight;
    MtxFx43* dst = &data_020f35e0->func_0203dc64(0)->unk_28->unk_28;
    int count = 0;
    fovSum = 0;
    weightSum = 0;
    self->unk_24 = 0;
    maxWeight = -1;

    for (std::vector<Unk_020e1afc*>::iterator it = self->unk_00.begin(); it != self->unk_00.end(); ++it) {
        Unk_020e1afc* cam = *it;
        if (cam != 0 && (cam->vf2() != 0 || cam->vf3() != 0)) {
            cam->vf7(target, vel, flag);
        }
    }

    for (std::vector<Unk_020e1afc*>::iterator it = self->unk_00.begin(); it != self->unk_00.end(); ++it) {
        Unk_020e1afc* cam = *it;
        if (cam != 0 && cam->vf2() != 0) {
            count++;
            MI_CpuCopyFast(cam->vf8(), &mtxs[count - 1], sizeof(MtxFx43));
            weights[count - 1] = cam->vf9();
            fovSum += FX_MulInline(cam->func_02098018(), cam->vf9());
            weightSum += cam->vf9();
            if (cam->vf9() > maxWeight) {
                maxWeight = cam->vf9();
                self->unk_24 = cam->unk_04;
            }
        }
    }

    if (count == 0) {
        MTX_Identity43(dst);
        fovSum = FX32_CONST(65.0);
        weightSum = FX32_ONE;
    } else if (count == 1) {
        MI_CpuCopyFast(&mtxs[0], dst, sizeof(MtxFx43));
    } else if (count == 2) {
        fx32 sum = weights[0] + weights[1];
        fx32 t = (sum == 0) ? 0 : FX_Div(weights[1], sum);
        func_020567e0(dst, &mtxs[0], &mtxs[1], t);
    } else {
        MTX_Identity43(dst);
    }

    fx32 fov = (weightSum == 0) ? 0 : FX_Div(fovSum, weightSum);
    func_ov002_0211d9f4(self, fov);
}

void func_ov002_0211dc74(Unk_027e0bac* self, s32 kind, BOOL instant, fx32 speed) {
    for (std::vector<Unk_020e1afc*>::iterator it = self->unk_00.begin(); it != self->unk_00.end(); ++it) {
        Unk_020e1afc* cam = *it;
        if (cam != 0) {
            if (kind == cam->unk_04) {
                if (instant) {
                    cam->vf5(TRUE);
                } else {
                    cam->vf4(speed);
                }
            } else if (cam->vf2() != 0) {
                if (instant) {
                    cam->vf5(FALSE);
                } else {
                    cam->vf4(-speed);
                }
            }
        }
    }
    self->unk_54 = kind;
}

void func_ov002_0211dc4c(Unk_027e0bac* self, s32 kind, BOOL reset) {
    func_ov002_0211dc74(self, kind, TRUE, FX32_ONE);
    if (reset) {
        self->unk_00[kind]->vf6();
    }
}

void func_ov002_0211dc3c(Unk_027e0bac* self, s32 kind, fx32 speed) {
    func_ov002_0211dc74(self, kind, FALSE, speed);
}

Unk_020e1afc* func_ov002_0211dc34(Unk_027e0bac* self, int i) {
    return self->unk_00[i];
}

s32 func_ov002_0211dc30(Unk_027e0bac* self) {
    return self->unk_24;
}

void func_ov002_0211dc10(Unk_027e0bac* self, const Unk_020069b8_T<Unk_020f35fc>& name, const VecFx32* pos, fx32 fov) {
    fx32 x = pos->x;
    fx32 y = pos->y;
    fx32 z = pos->z;
    Unk_027e0bac_FixedCam& fc = self->unk_0C[name];
    fc.pos.x = x;
    fc.pos.y = y;
    fc.pos.z = z;
    fc.fov = fov;
}

void func_ov002_0211dae0(Unk_027e0bac* self) {
    Unk_020e54c0* inp = data_020e54c0;
    if (!self->unk_48) {
        return;
    }
    if (!inp->vf4(4) || inp->vf2(0x100)) {
        return;
    }

    int activeCount = 0;
    for (std::vector<Unk_020e1afc*>::iterator it = self->unk_00.begin(); it != self->unk_00.end(); ++it) {
        if (*it != 0 && (*it)->vf2() != 0) {
            activeCount++;
        }
    }
    if (activeCount != 1) {
        return;
    }

    u32 prev = self->unk_4C;
    self->unk_4C++;
    if (self->unk_4C >= 3) {
        self->unk_4C = 0;
    }

    if (data_ov002_0212b760[self->unk_4C] == 0 && self->unk_00[0] != 0) {
        self->unk_00[0]->vf10(self->unk_00[self->unk_24]);
    }
    if (data_ov002_0212b760[prev] == 0) {
        Unk_020e1afc** cams = &self->unk_00[0];
        Unk_020a58ac* car = ((Unk_027e0bac_Player*)func_ov002_02120074(data_027e0bb4))->unk_B4;
        car->func_020a2e48(cams[0]->vf8(), FALSE);
    }

    Unk_027e0bac_020ffc58* list = data_020ffc58;
    Unk_02042600* tables = data_020f361c;
    void* slot = tables->unk_04[tables->unk_02 * 3].unk_00;
    s32 cam = data_ov002_0212b760[self->unk_4C];
    if (cam == 1) {
        func_020af9ec(slot, list->unk_20, 0);
    } else if (cam == 3) {
        func_020af9ec(slot, list->unk_20, 1);
    } else if (cam == 2) {
        func_020af9ec(slot, list->unk_20, 2);
    }

    func_ov002_0211dc74(self, data_ov002_0212b760[self->unk_4C], TRUE, FX32_ONE);
}

void func_ov002_0211d9f4(Unk_027e0bac* self, fx32 defaultFov) {
    if (self->unk_44 >= 0 && self->unk_44 < self->unk_40) {
        fx32 t = (self->unk_40 == 0) ? 0 : FX_Div(self->unk_44, self->unk_40);
        self->unk_44 += data_020f3638;
        self->unk_38 = self->unk_34 + FX_MulInline(self->unk_3C - self->unk_34, t);
    }

    if (self->unk_2C != 0) {
        self->unk_28 += 0xA66;
        if (self->unk_28 > 0x9000) {
            self->unk_2C = 0;
        }
    }
    if (self->unk_28 > 0) {
        self->unk_28 -= 0x10A;
    }
    if (self->unk_28 < 0) {
        self->unk_28 = 0;
    }

    fx32 fov = self->unk_38;
    if (fov < 0) {
        fov = defaultFov;
    }
    if (self->unk_28 != 0) {
        fov += self->unk_28;
    }
    data_020f35e0->func_0203dc64(0)->unk_28->func_0205383c(fov);
}

void func_ov002_0211d9c8(Unk_027e0bac* self, s32 kind) {
    self->unk_50 = kind;
    for (u32 i = 0; i < 3; i++) {
        if (kind == data_ov002_0212b760[i]) {
            self->unk_4C = i;
            return;
        }
    }
}

s32 func_ov002_0211d9b8(Unk_027e0bac* self) {
    return data_ov002_0212b760[self->unk_4C];
}

void func_ov002_0211d9b0(Unk_027e0bac* self, u8 allow) {
    self->unk_48 = allow;
}
