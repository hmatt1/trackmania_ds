// 0x0203d16c..0x0203ddb0 (.text), 0x020dcf7c..0x020dcff8 (.data), 0x020f35d0..0x020f35dc (.bss):
// Sound manager (Unk_020f35d0, singleton data_020f35d0). Thumb code, except Unk_020f35e0::func_0203dc64
// (inlined from unk_0203df5c.h, which is ARM).
#include <nitro/types.h>
#include <nitro/fx/fx.h>
#include <stdio.h>

#define UNK_020069B8_NO_FUNC_02044DB4
#include "unk_020069b8.h"
#include "unk_0203df5c.h"
#include "unk_020f35d0.h"
#include "unk_027e0bb4.h"

typedef Unk_020069b8_T<Unk_020f360c> SoundName;

struct Unk_020f35d0_Fade {
    u8 unk_00;
    s32 unk_04;
    s32 unk_08;
};

struct Unk_020f35d0_Impl {
    s32 unk_00;
    s32 unk_04;
    s32 unk_08;
    s32 unk_0C;
    u8 unk_10;
    u8 unk_11;
    u8 unk_12;
    u8 unk_13;
    Unk_020f35d0_Fade unk_14;
    Unk_020f35d0_Fade unk_20;
    u8 unk_2C;
    u8 unk_2D;
    u8 unk_2E[2];
};

struct Unk_0203d010 {
    SoundName unk_00;
    SoundName unk_04;
    SoundName unk_08;
    SoundName unk_0C;
    SoundName unk_10;
    SoundName unk_14;
    SoundName unk_18;
    SoundName unk_1C;
    SoundName unk_20;
    SoundName unk_24;
    SoundName unk_28;
    SoundName unk_2C;
    SoundName unk_30;
    SoundName unk_34;
    SoundName unk_38;
    SoundName unk_3C;
    SoundName unk_40;
    SoundName unk_44;
    SoundName unk_48;
    SoundName unk_4C;
    SoundName unk_50;

    Unk_0203d010();
};

struct Unk_0203ddb0 {
    u8 unk_00[0x20];
    SoundName unk_20;
    SoundName unk_24;
    SoundName unk_28;
    u8 unk_2C[0x38];
    SoundName unk_64;

    Unk_0203ddb0();
};

struct Unk_ov002_02119484 {
    u8 unk_00[0x318];
    Unk_ov002_02119484();
};

struct Unk_020ffc08 {
    u8 unk_00[0x20];
    u8 unk_20;
    u8 unk_21[3];
    SoundName unk_24;
    SoundName unk_28;
    SoundName unk_2C;
};

struct Unk_020f35d4 {
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24(s32 a);
};

struct Unk_020f35d8 {
    virtual void vf00();
    virtual void vf04();
    virtual void vf08(const char* path, s32 heapSize);
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14(const SoundName* name);
    virtual void vf18();
    virtual void vf1C();
    virtual s32 vf20(void* name);
    virtual void vf24();
    virtual s32 vf28(const SoundName* name, s32 a);
    virtual void vf2C();
    virtual s32 vf30(s32 handle, s32 fade);
    virtual void vf34(s32 a);
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual BOOL vf54(s32 handle);
    virtual s32 vf58();
    virtual void vf5C(s32 a);
    virtual void vf60();
    virtual void vf64(s32 vol);
    virtual s32 vf68();
    virtual void vf6C(s32 vol);
    virtual s32 vf70();
};

extern "C" {
s32 data_020dcf80 = 0x67c28;
const char* data_020dcf7c = "audio/sound_data.sdat";

// REVISIT: declaration order for .bss layout (0x020f35d0, 0x020f35d4, 0x020f35d8).
Unk_020f35d8* data_020f35d8;
Unk_020f35d0* data_020f35d0;
Unk_020f35d4* data_020f35d4;

extern Unk_0203d010* data_020f35cc;
extern Unk_0203ddb0* data_020f35dc;
extern Unk_020ffc08* data_020ffc08;
extern Unk_ov002_02119484* data_ov002_0212e5bc;

void func_ov002_02118114(Unk_ov002_02119484* p, MtxFx43* mtx);
void func_ov002_021188bc(Unk_ov002_02119484* p);
void func_ov002_02118b68(Unk_ov002_02119484* p);
void func_ov002_02119420(Unk_ov002_02119484* p);

void func_0203d184(Unk_020f35d0_Impl* self, s32 track, fx32 fadeSeconds);
void func_0203d93c(Unk_020f35d0_Impl* self, Unk_020f35d0_Fade* fade, fx32 seconds);
void func_0203d9a0(Unk_020f35d0_Impl* self, void* fade, fx32 seconds);
}

static inline Unk_0203d010* Unk_0203d010_getInstance() {
    if (data_020f35cc == 0) {
        data_020f35cc = new Unk_0203d010();
    }
    return data_020f35cc;
}

static inline Unk_0203ddb0* Unk_0203ddb0_getInstance() {
    if (data_020f35dc == 0) {
        data_020f35dc = new Unk_0203ddb0();
    }
    return data_020f35dc;
}

static inline Unk_ov002_02119484* Unk_ov002_02119484_getInstance() {
    if (data_ov002_0212e5bc == 0) {
        data_ov002_0212e5bc = new Unk_ov002_02119484();
    }
    return data_ov002_0212e5bc;
}

static inline void Unk_ov002_02119484_destroy() {
    func_ov002_021188bc(Unk_ov002_02119484_getInstance());
    Unk_ov002_02119484* p = data_ov002_0212e5bc;
    if (p != 0) {
        func_ov002_02119420(p);
        operator delete(p);
    }
    data_ov002_0212e5bc = 0;
}

Unk_020f35d0::Unk_020f35d0() {
    Unk_020f35d0_Impl* self = (Unk_020f35d0_Impl*)this;
    self->unk_00 = 0;
    self->unk_04 = 0;
    self->unk_08 = data_020f35d8->vf58();
    self->unk_0C = 0;
    self->unk_10 = 1;
    self->unk_11 = 1;
    self->unk_12 = 1;
    self->unk_2C = 0;
    self->unk_2D = 0;
    self->unk_14.unk_00 = 0;
    self->unk_14.unk_04 = 0;
    self->unk_14.unk_08 = 0;
    self->unk_20.unk_00 = 0;
    self->unk_20.unk_04 = 0;
    self->unk_20.unk_08 = 0;

    Unk_0203ddb0* sfx = Unk_0203ddb0_getInstance();
    Unk_0203d010_getInstance();
    Unk_020ffc08* p = data_020ffc08;
    p->unk_24 = sfx->unk_24;
    p->unk_28 = sfx->unk_28;
    p->unk_2C = sfx->unk_20;

    s32 heapSize = data_020dcf80;
    if (self->unk_0C != heapSize) {
        Unk_020f35d8* drv = data_020f35d8;
        drv->vf10();
        if (heapSize != 0) {
            drv->vf08(data_020dcf7c, heapSize);
        }
        self->unk_0C = heapSize;
    }
}

extern "C" void func_0203dae4(Unk_020f35d0_Impl* self) {
    Unk_020f35d0_Fade* fades[2];
    fades[0] = &self->unk_14;
    fades[1] = &self->unk_20;
    Unk_020f35d8* drv = data_020f35d8;
    for (int i = 0; i < 2; i++) {
        Unk_020f35d0_Fade* f = fades[i];
        if (f->unk_08 != 0) {
            s32 vol;
            if (f->unk_00 != 0) {
                vol = ((f->unk_08 - f->unk_04) * 127) / f->unk_08;
                f->unk_04--;
                if (f->unk_04 == 0) {
                    f->unk_08 = 0;
                    vol = 127;
                }
            } else {
                vol = (f->unk_04 * 127) / f->unk_08;
                f->unk_04--;
                if (f->unk_04 == 0) {
                    f->unk_08 = 0;
                    vol = 0;
                    if (self->unk_2C != 0 && i == 1) {
                        Unk_020f35d8* drv2 = data_020f35d8;
                        if (drv2->vf54(self->unk_08)) {
                            self->unk_08 = drv2->vf30(self->unk_08, 0);
                            drv2->vf18();
                            self->unk_04 = 0;
                        }
                        self->unk_2C = 0;
                    }
                }
            }
            if (i == 0) {
                drv->vf64(vol);
            } else {
                drv->vf6C(vol);
            }
        }
    }

    if (self->unk_00 == 4) {
        MtxFx43* mtx = &data_020f35e0->func_0203dc64(0)->unk_28->unk_28;
        func_ov002_02118114(Unk_ov002_02119484_getInstance(), mtx);
    }
}

extern "C" void func_0203da28(Unk_020f35d0_Impl* self, fx32 seconds) {
    func_0203d93c(self, &self->unk_14, seconds);
    if (self->unk_2D == 0) {
        func_0203d93c(self, &self->unk_20, seconds);
        self->unk_2C = 1;
    }
}

extern "C" void func_0203d9a0(Unk_020f35d0_Impl* self, void* fadePtr, fx32 seconds) {
    Unk_020f35d0_Fade* fade = (Unk_020f35d0_Fade*)fadePtr;
    Unk_020f35d8* drv = data_020f35d8;
    if (seconds == 0) {
        if (fade == &self->unk_14) {
            drv->vf64(127);
        } else {
            drv->vf6C(127);
        }
        fade->unk_04 = 0;
        fade->unk_08 = 0;
    } else {
        s32 vol;
        if (fade == &self->unk_14) {
            vol = drv->vf68();
        } else {
            vol = drv->vf70();
        }
        if (vol != 127) {
            fade->unk_08 = FX_Whole(FX_MulInline(seconds, FX32_CONST(60.0f)));
            fade->unk_04 = fade->unk_08;
            fade->unk_00 = 1;
        }
    }
}

extern "C" void func_0203d93c(Unk_020f35d0_Impl* self, Unk_020f35d0_Fade* fade, fx32 seconds) {
    if (seconds == 0) {
        Unk_020f35d8* drv = data_020f35d8;
        if (fade == &self->unk_14) {
            drv->vf64(0);
        } else {
            drv->vf6C(0);
        }
        fade->unk_04 = 0;
        fade->unk_08 = 0;
    } else {
        fade->unk_08 = FX_Whole(FX_MulInline(seconds, FX32_CONST(60.0f)));
        fade->unk_04 = fade->unk_08;
        fade->unk_00 = 0;
    }
}

extern "C" void func_0203d938() {}
extern "C" void func_0203d934() {}
extern "C" void func_0203d930() {}

extern "C" void func_0203d86c(Unk_020f35d0_Impl* self) {
    if (self->unk_00 == 1) {
        return;
    }

    Unk_020f35d8* drv = data_020f35d8;
    drv->vf34(0);
    drv->vf1C();
    drv->vf14(&Unk_0203d010_getInstance()->unk_04);
    drv->vf14(&Unk_0203d010_getInstance()->unk_08);

    self->unk_14.unk_00 = 0;
    self->unk_14.unk_04 = 0;
    self->unk_14.unk_08 = 0;
    self->unk_20.unk_00 = 0;
    self->unk_20.unk_04 = 0;
    self->unk_20.unk_08 = 0;
    self->unk_2C = 0;
    drv->vf64(127);
    drv->vf6C(127);

    self->unk_04 = 0;
    self->unk_08 = drv->vf58();
    self->unk_2D = 1;
    self->unk_00 = 1;
}

extern "C" void func_0203d780(Unk_020f35d0_Impl* self) {
    if (self->unk_00 == 3) {
        return;
    }

    Unk_020f35d8* drv = data_020f35d8;
    drv->vf34(0);
    drv->vf1C();
    drv->vf14(&Unk_0203d010_getInstance()->unk_04);
    drv->vf14(&Unk_0203d010_getInstance()->unk_08);
    drv->vf14(&Unk_0203d010_getInstance()->unk_0C);

    self->unk_14.unk_00 = 0;
    self->unk_14.unk_04 = 0;
    self->unk_14.unk_08 = 0;
    self->unk_20.unk_00 = 0;
    self->unk_20.unk_04 = 0;
    self->unk_20.unk_08 = 0;
    self->unk_2C = 0;
    drv->vf64(127);
    drv->vf6C(127);

    self->unk_04 = 0;
    self->unk_08 = drv->vf58();
    self->unk_2D = 1;
    self->unk_00 = 3;
}

extern "C" void func_0203d44c(Unk_020f35d0_Impl* self, s32 env, s32 horn, s32 arg3) {
    if (self->unk_00 == 4) {
        func_ov002_02118b68(Unk_ov002_02119484_getInstance());
        return;
    }

    data_020f35d8->vf5C(arg3);
    Unk_020f35d8* drv = data_020f35d8;
    Unk_0203d010* banks = Unk_0203d010_getInstance();
    drv->vf1C();
    drv->vf14(&banks->unk_04);
    drv->vf14(&banks->unk_00);

    switch (env) {
        case 0:
        case 3:
            drv->vf14(&banks->unk_10);
            break;
        case 2:
        case 5:
            drv->vf14(&banks->unk_14);
            break;
        case 1:
        case 4:
            drv->vf14(&banks->unk_18);
            break;
    }

    switch (horn) {
        case 0:
            drv->vf14(&banks->unk_28);
            break;
        case 1:
            drv->vf14(&banks->unk_2C);
            break;
        case 2:
            drv->vf14(&banks->unk_30);
            break;
        case 3:
            drv->vf14(&banks->unk_34);
            break;
        case 4:
            drv->vf14(&banks->unk_38);
            break;
        case 5:
            drv->vf14(&banks->unk_3C);
            break;
        case 6:
            drv->vf14(&banks->unk_40);
            break;
        case 7:
            drv->vf14(&banks->unk_44);
            break;
    }

    SoundName name;
    if (env == 3 || env == 4 || env == 5) {
        drv->vf14(&Unk_0203d010_getInstance()->unk_0C);
        drv->vf14(&Unk_0203d010_getInstance()->unk_08);
        if (self->unk_11 != 0) {
            switch (env) {
                case 3:
                    drv->vf14(&banks->unk_48);
                    break;
                case 4:
                    drv->vf14(&banks->unk_4C);
                    break;
                case 5:
                    drv->vf14(&banks->unk_50);
                    break;
            }
            name = Unk_0203ddb0_getInstance()->unk_64;
            self->unk_08 = drv->vf20(&name);
        }
    } else if (self->unk_10 != 0) {
        switch (env) {
            case 0:
                name.func_020443bc("SEQARC_StadiumMusic");
                break;
            case 2:
                name.func_020443bc("SEQARC_RallyMusic");
                break;
            case 1:
                name.func_020443bc("SEQARC_DesertMusic");
                break;
        }
        drv->vf14(&name);
        self->unk_08 = drv->vf28(&name, 0);
    }

    self->unk_14.unk_00 = 0;
    self->unk_14.unk_04 = 0;
    self->unk_14.unk_08 = 0;
    self->unk_20.unk_00 = 0;
    self->unk_20.unk_04 = 0;
    self->unk_20.unk_08 = 0;
    self->unk_2C = 0;
    drv->vf64(127);
    drv->vf6C(127);

    char buf[0x100];
    snprintf(buf, 0x100, "SEQARC_CAR_%s", ((Unk_020069b8*)func_ov002_02120074(data_027e0bb4)->unk_04)->func_020444e4());
    {
        SoundName carBank(buf);
        drv->vf14(&carBank);
    }

    self->unk_2D = (env == 3 || env == 4 || env == 5) ? 1 : 0;
    func_ov002_02118b68(Unk_ov002_02119484_getInstance());
    self->unk_00 = 4;
}

extern "C" void func_0203d350(Unk_020f35d0_Impl* self) {
    if (self->unk_2D == 0) {
        Unk_ov002_02119484_destroy();
        return;
    }

    Unk_020f35d8* drv = data_020f35d8;
    Unk_020f35d4* drv2 = data_020f35d4;
    drv->vf3C();
    if (self->unk_00 == 4) {
        Unk_ov002_02119484_destroy();
    }
    if (drv->vf54(self->unk_08)) {
        self->unk_08 = drv->vf30(self->unk_08, 0);
    }
    drv2->vf24(0);
    drv->vf34(0);
    drv->vf1C();
    self->unk_00 = 0;
    self->unk_04 = 0;
    drv->vf5C(0);
}

extern "C" void func_0203d324(Unk_020f35d0_Impl* self, u8 enable, fx32 fadeSeconds, s32 track) {
    if (self->unk_10 != enable) {
        self->unk_10 = enable;
        if (self->unk_10 == 0 && self->unk_04 != 0) {
            func_0203d184(self, 0, fadeSeconds);
        } else if (self->unk_10 != 0) {
            func_0203d184(self, track, fadeSeconds);
        }
    }
}

extern "C" void func_0203d318(Unk_020f35d0_Impl* self, u8 enable) {
    if (self->unk_11 != enable) {
        self->unk_11 = enable;
    }
}

extern "C" void func_0203d2a0(Unk_020f35d0_Impl* self, u8 enable, fx32 fadeSeconds) {
    if (self->unk_12 != enable) {
        self->unk_12 = enable;
        data_020ffc08->unk_20 = self->unk_12;
        if (self->unk_12 == 0) {
            if (fadeSeconds == 0) {
                data_020f35d8->vf64(0);
                self->unk_14.unk_04 = 0;
                self->unk_14.unk_08 = 0;
            } else {
                self->unk_14.unk_08 = FX_Whole(FX_MulInline(fadeSeconds, FX32_CONST(60.0f)));
                self->unk_14.unk_04 = self->unk_14.unk_08;
                self->unk_14.unk_00 = 0;
            }
        } else if (self->unk_12 != 0) {
            func_0203d9a0(self, &self->unk_14, fadeSeconds);
        }
    }
}

extern "C" void func_0203d184(Unk_020f35d0_Impl* self, s32 track, fx32 fadeSeconds) {
    Unk_020f35d8* drv = data_020f35d8;
    if (self->unk_04 == track && drv->vf54(self->unk_08)) {
        if (data_020f35d8->vf70() != 127) {
            func_0203d9a0(self, &self->unk_14, fadeSeconds);
            func_0203d9a0(self, &self->unk_20, fadeSeconds);
        }
        return;
    }

    if (drv->vf54(self->unk_08)) {
        self->unk_08 = drv->vf30(self->unk_08, 0);
        drv->vf18();
        self->unk_04 = 0;
    }

    SoundName name;
    if (self->unk_10 != 0) {
        switch (track) {
            case 1:
                name.func_020443bc("SEQARC_FrontEndMusic");
                break;
            case 2:
                name.func_020443bc("SEQARC_DesertMusic");
                break;
            case 3:
                name.func_020443bc("SEQARC_RallyMusic");
                break;
            case 4:
                name.func_020443bc("SEQARC_StadiumMusic");
                break;
            case 0:
                break;
        }
        if (name.id >= 0) {
            drv->vf14(&name);
            self->unk_08 = drv->vf28(&name, 0);
        }
        func_0203d9a0(self, &self->unk_14, fadeSeconds);
        func_0203d9a0(self, &self->unk_20, fadeSeconds);
        self->unk_04 = track;
        self->unk_2C = 0;
    }
}

void Unk_020f35d0::func_0203d16c(void* a) {
    data_020f35d8->vf20(a);
}
