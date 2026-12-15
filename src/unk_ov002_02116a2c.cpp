// Overlay 2, 0x02116a2c..0x0211a91c (.text), 0x0212b754..0x0212b760 (.rodata), 0x0212d4bc..0x0212d5f4 (.data),
// 0x0212e5bc..0x0212e5c0 (.bss): one translation unit, ARM code except 0x021188bc, 0x02118b68 and 0x02118e4c (Thumb).
//
// Unk_ov002_02119484 (data_ov002_0212e5bc, 0x318 bytes, made on first use by its callers): the cars' engine and
// skid sounds. Each car near the player (a std::vector of Unk_ov002_02119484_Car) plays an idle and a revving sound
// placed in the world, with a Doppler pitch (0x02116a2c); the player's car plays three engine sounds whose volumes
// follow its rpm through the ranges read from the script "config/caraudio" (0x02118e4c). The functions come in the
// reverse of their order here, then the copies of std::sort and std::vector for the items.
// Names are placeholders except where the code shows what a thing is.
//
// Linked (2026-12-14). REVISIT: 0x02116ffc and 0x02117790 are stand-ins (C functions whose body is the ROM's
// instructions in an asm block, src/asm/unk_ov002_02116a2c/); their C drafts, under NONMATCHING, are 25 rows off (the
// sound manager, `speed` and `k` take r7/r9/r8 where the ROM has r9/r7/r8) and 23 (the player's car and the range
// pointer swap r7/r8), register allocation only; every other function, the data and the template copies match as C
// (`python windows/match.py --ov 2 compile src/unk_ov002_02116a2c.cpp build/match/nm -DNONMATCHING`). Tried for 0x02116ffc without
// effect: every order of its local declarations, FX_MUL for each multiply, parameter reuse for k and |dot|, inline
// getters for the sound manager / voice / k / |dot|, inline helpers for the pitch loop, the volume, the voice start,
// pos copied by operator= / a Vec parameter, `register`, u32 index. For 0x02117790: declaration orders, pointer
// walks and index forms of the loop, getters for the range/voice/gear, helpers for the placement loop and the car
// update, a member-function form, std::min/ternary for the rpm. dsd's 0x02119e10 and 0x0211a188 (4 bytes each) are
// the last instruction of the two __partition_const_ref copies before them (0x378 bytes each here).
#include <nitro/types.h>
#include <nitro/fx/fx.h>
#include <nitro/fx/fx_cp.h>
#include <nitro/fx/fx_vec.h>
#include <nitro/fx/fx_mtx43.h>
#include <stdio.h>
#include <algorithm>
#include <utility>
#include <vector>

// The object has no -1 temporaries (src/unk_020069b8.h).
#define UNK_020069B8_NO_FUNC_02044DB4
#include "unk_020069b8.h"
#include "unk_02053a78.h"
#include "unk_02060a0c.h"

// ---- what the unit uses from elsewhere (dsd's names) ----

typedef Unk_020069b8_T<Unk_020f360c> Unk_ov002_02119484_Name;

// The world sounds (src/unk_02063748.cpp); only the slots called here.
struct Unk_020f35d4 {
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(const MtxFx43* m);
    virtual void vf3(const MtxFx43* m);
    virtual void vf4();
    virtual void vf5();
    virtual u32 vf6(const Unk_ov002_02119484_Name& name, const VecFx32* v, s32 min, s32 max, u8 flag);
    virtual void vf7();
    virtual u32 vf8(u32 h, int fade);
    virtual void vf9(int fade);
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(u32 h, const VecFx32* v);
    virtual void vf13(u32 h, int volume);
    virtual void vf14(u32 h, int pitch);
    virtual BOOL vf15(u32 h);
    virtual u32 vf16();
};

// The sound names (src/unk_0203d16c.cpp's Unk_0203ddb0, 0x68 bytes, made on first use).
struct Unk_0203ddb0 {
    u8 unk_00[0x10];
    Unk_ov002_02119484_Name unk_10;
    Unk_ov002_02119484_Name unk_14;
    Unk_ov002_02119484_Name unk_18;
    Unk_ov002_02119484_Name unk_1C;
    u8 unk_20[0x60 - 0x20];
    Unk_ov002_02119484_Name unk_60;
    u8 unk_64[4];

    Unk_0203ddb0();
};

struct Unk_ov002_02119484_CarData {
    u8 unk_000[0x284];
    fx32 unk_284;  // rpm
    s32 unk_288;   // gear
};

// A player (src/unk_027e0bb4.h).
struct Unk_ov002_02119484_Player {
    void* vtable;
    Unk_020069b8 unk_04;  // the vehicle's name
    u8 unk_08[0x4c - 0x08];
    Unk_ov002_02119484_CarData* unk_4C;
    u32 unk_50;
    u8 unk_54[0xa0 - 0x54];
    fx32 unk_A0;  // speed
    u8 unk_A4[0xac - 0xa4];
    u8 unk_AC;
};

struct Unk_ov002_02119484_Players {
    std::vector<Unk_ov002_02119484_Player*> unk_00;
};

// The vehicles' settings (src/unk_020a863c.cpp); only gearSpeed and gearTime are read here.
struct Unk_ov002_02119484_VehicleData {
    u8 unk_00[0xc4];
    fx32 gearSpeed[6];
    fx32 gearTime[6];
};

struct Unk_020ffca8 {
    const Unk_ov002_02119484_VehicleData* func_020a87f4(const Unk_020069b8& name);
};

extern "C" {
extern Unk_020f35d4* data_020f35d4;
extern Unk_0203ddb0* data_020f35dc;
extern Unk_020ffca8* data_020ffca8;
extern Unk_ov002_02119484_Players* data_027e0bb4;

Unk_ov002_02119484_Player* func_ov002_02120074(Unk_ov002_02119484_Players* p);
MtxFx43* func_ov002_021108fc(Unk_ov002_02119484_Player* p);
}

static inline Unk_0203ddb0* Unk_0203ddb0_getInstance() {
    if (data_020f35dc == 0) {
        data_020f35dc = new Unk_0203ddb0();
    }
    return data_020f35dc;
}

#include <nitro/code32.h>

// The game's vector (each file that uses it has its own copy).
struct Unk_020738a0_Vec : VecFx32 {
    Unk_020738a0_Vec() {}
    Unk_020738a0_Vec(fx32 x_, fx32 y_, fx32 z_) {
        x = x_;
        y = y_;
        z = z_;
    }
    Unk_020738a0_Vec(const Unk_020738a0_Vec& o) {
        x = o.x;
        y = o.y;
        z = o.z;
    }
    Unk_020738a0_Vec& operator=(const Unk_020738a0_Vec& o) {
        x = o.x;
        y = o.y;
        z = o.z;
        return *this;
    }
    fx32 dot(const VecFx32& o) const {
        return FX32_CAST(((s64)x * o.x + (s64)y * o.y + (s64)z * o.z + 0x800LL) >> FX32_SHIFT);
    }
    Unk_020738a0_Vec& normalize() {
        if (x == 0 && y == 0 && z == 0) {
            x = 0;
            y = 0;
            z = FX32_ONE;
        } else {
            VEC_Normalize(this, this);
        }
        return *this;
    }
};

#define POS(mtx) (*(const VecFx32*)(mtx).m[3])

// ---- the unit ----

// A sound placed in the world, played as one or more handles (one per 127 of volume).
struct Unk_ov002_02119484_Voice {
    Unk_ov002_02119484_Name name;
    u32 h[2];
    u8 loop : 1;
    s32 vol;
    Unk_020738a0_Vec pos;

    Unk_ov002_02119484_Voice() {
        loop = 0;
        vol = 0;
        pos.x = 0;
        pos.y = 0;
        pos.z = 0;
        u32 none = data_020f35d4->vf16();
        for (int i = 0; i < 2; i++) {
            h[i] = none;
        }
    }

    void stop() {
        Unk_020f35d4* snd = data_020f35d4;
        int volume = 0;
        int fade = 0;
        for (int i = 0; i < 2; i++) {
            if (snd->vf15(h[i])) {
                snd->vf13(h[i], volume);
                h[i] = snd->vf8(h[i], fade);
            }
        }
        loop = 0;
    }

};



// A car near the player (0x6c bytes).
struct Unk_ov002_02119484_Car {
    s32 unk_00;  // the player's index
    s32 unk_04;  // rpm
    s32 unk_08;  // gear
    s32 unk_0C;  // the Doppler pitch
    Unk_020738a0_Vec unk_10;
    // REVISIT: the sounds and what follows in a struct of their own: the items' copy constructor then calls the
    // sounds' (as in the ROM) instead of inlining it, and stores the rest through the struct's address.
    struct Sounds {
        Unk_ov002_02119484_Voice v[2];  // idle, revving
        fx32 unk_40;  // speed, smoothed
        u8 unk_44;
        s32 unk_48;
        s32 unk_4C;

        void setNames(const char* idle, const char* rev) {
            v[0].name.func_020443bc(idle);
            v[1].name.func_020443bc(rev);
        }
    } unk_1C;
};

// One engine sound's volume ranges (0x14 bytes).
struct Unk_ov002_02119484_Range {
    s32 maxVolume;
    s32 startRpm;
    s32 sustainRpm;
    s32 decayRpm;
    s32 releaseRpm;

    Unk_ov002_02119484_Range& operator=(const Unk_ov002_02119484_Range& o) {
        maxVolume = o.maxVolume;
        startRpm = o.startRpm;
        sustainRpm = o.sustainRpm;
        decayRpm = o.decayRpm;
        releaseRpm = o.releaseRpm;
        return *this;
    }
};

struct Unk_ov002_02119484_Gear {
    Unk_ov002_02119484_Range r[3];  // Idle, RevLow, RevMed
};

// The player's engine (0x1d0 bytes).
struct Unk_ov002_02119484_Engine {
    Unk_ov002_02119484_Voice v[3];
    Unk_ov002_02119484_Gear g[6];
    s32 unk_1C8;  // MaxRPM
    s32 unk_1CC;  // the reverse gear's index
};

struct Unk_ov002_02119484 {
    s32 unk_00;  // volume
    s32 unk_04;  // the volume it fades to
    s32 unk_08;  // the fade's step
    u8 unk_0C;
    u8 unk_0D;
    Unk_020738a0_Vec unk_10;  // the listener
    std::vector<Unk_ov002_02119484_Car> unk_1C;
    Unk_ov002_02119484_Car* unk_28;  // the player's
    Unk_ov002_02119484_Engine unk_2C;
    Unk_ov002_02119484_Voice unk_1FC[2];  // skids
    Unk_ov002_02119484_Voice unk_23C[4];
    Unk_ov002_02119484_Voice unk_2BC;
    fx32 unk_2DC[6];
    fx32 unk_2F4[6];
    s32 unk_30C;
    s32 unk_310;
    s32 unk_314;

    Unk_ov002_02119484();
    ~Unk_ov002_02119484();
};

typedef Unk_ov002_02119484 Self;
typedef Unk_ov002_02119484_Car Car;
typedef Unk_ov002_02119484_Voice Voice;

extern "C" {
void func_ov002_02116a2c(Self* self, Car* e);
void func_ov002_02116b74(Self* self);
void func_ov002_02116eb4(Self* self, int frames);
void func_ov002_02116ee4(Self* self, int frames);
void func_ov002_02116f0c(Self* self);
void func_ov002_02116f7c(Self* self);
void func_ov002_02116ffc(Self* self, s32 r, const VecFx32* v, fx32 speed, fx32 dot);
void func_ov002_021171c4(Self* self, const VecFx32* pos, Voice* v, u8 loop);
void func_ov002_0211730c(Self* self, u32 i);
void func_ov002_02117790(Self* self, Unk_ov002_02119484_Player* p, Unk_ov002_02119484_Engine* s);
void func_ov002_02117b60(Self* self, Unk_ov002_02119484_Player* p, BOOL own, Car* e);
void func_ov002_02117d08(Self* self, BOOL a, BOOL b, BOOL c);
void func_ov002_02118020(Self* self, u8 a);
void func_ov002_02118028(Self* self);
void func_ov002_02118114(Self* self, const MtxFx43* mtx);
void func_ov002_021188bc(Self* self);
void func_ov002_02118b68(Self* self);
void func_ov002_02118e4c(Self* self, Unk_ov002_02119484_Engine* s, Unk_020069b8* name);
s32 func_ov002_02119598(fx32 rpm, s32 maxRpm);
}

Unk_ov002_02119484* data_ov002_0212e5bc;

// The skid sounds' names, copied by 0x02118b68.
struct Unk_ov002_02119484_SkidNames {
    const char* n[2];
};
static const Unk_ov002_02119484_SkidNames s_skidNames = {{"SKID_TARMAC", "SKID_DIRT"}};

// REVISIT: unused names whose strings are in the ROM's string pool (in this order, after the skids'); the arrays
// themselves are not in the ROM (nothing refers to them, so the link drops them).
static const char* const s_gearNames[6] = {"FIRST", "SECOND", "THIRD", "FOURTH", "FIFTH", "SIXTH"};
static const char* const s_soundNames[4] = {"idle", "low", "med", "high"};
static const char* const s_stageNames[4] = {"start", "sustain", "decay", "release"};
static const char* const s_paramNames[5] = {"MaxVolume", "StartRPM", "SustainRPM", "DecayRPM", "ReleaseRPM"};

static int data_ov002_0212d4bc = 2;
static const int data_ov002_0212b75c = 1;

// REVISIT: not inlined into 0x02118e4c in the ROM.
#pragma auto_inline off
s32 func_ov002_02119598(fx32 rpm, s32 maxRpm) {
    return FX_Mul(FX_Div(rpm, 0x400000), (fx32)((maxRpm << FX32_SHIFT) + 0.5)) >> FX32_SHIFT;
}
#pragma auto_inline reset

Unk_ov002_02119484::Unk_ov002_02119484()
    : unk_00(127), unk_04(127), unk_08(0), unk_0C(0), unk_0D(0), unk_28(0), unk_30C(5), unk_310(100), unk_314(-1) {}

// REVISIT: callers declare this as extern "C" func_ov002_02119420 (src/unk_0203d16c.cpp).
Unk_ov002_02119484::~Unk_ov002_02119484() {
    func_ov002_021188bc(this);
}

#include <nitro/codereset.h>

void func_ov002_02118e4c(Self* self, Unk_ov002_02119484_Engine* s, Unk_020069b8* name) {
    s->v[0].name.func_020443bc("CAR_IDLE");
    s->v[1].name.func_020443bc("CAR_LOW");
    s->v[2].name.func_020443bc("CAR_MED");
    for (int g = 0; g < 6; g++) {
        for (int i = 0; i < 3; i++) {
            s->g[g].r[i].maxVolume = 0;
            s->g[g].r[i].startRpm = 0;
            s->g[g].r[i].sustainRpm = 0;
            s->g[g].r[i].decayRpm = 10000;
            s->g[g].r[i].releaseRpm = 10000;
        }
    }
    const Unk_ov002_02119484_VehicleData* car = data_020ffca8->func_020a87f4(*name);
    for (int i = 0; i < 6; i++) {
        self->unk_2DC[i] = car->gearSpeed[i];
        self->unk_2F4[i] = car->gearTime[i];
    }
    Unk_02060598_Ptr obj = Unk_02060a0c::getInstance()->func_02060598(Unk_02044310("config/caraudio"));
    Unk_02053a78 params = obj->getGlobal("AudioParams");
    for (Unk_02053a78 key = params.first(); key.type != 0; key = params.next(key)) {
        Unk_02053a78 val = params.get(key);
        BOOL other = Unk_020069b8(key.toString()) != *name;
        if (other) {
            continue;
        }
        s->unk_1C8 = val.getNumber("MaxRPM") >> FX32_SHIFT;
        s->unk_1CC = (val.getNumber("ReverseGear") >> FX32_SHIFT) - 1;
        Unk_02053a78 gears = val.get("Gears");
        if (gears.type != 0) {
            u32 n = gears.count();
            u32 i;
            for (i = 0; i < n; i++) {
                Unk_02053a78 gear = gears.get((int)i);
                {
                    Unk_02053a78 idle = gear.get("Idle");
                    name->func_020444e4();
                    s32 maxRpm = s->unk_1C8;
                    s->g[i].r[0].maxVolume = idle.getNumber("MaxVolume") >> FX32_SHIFT;
                    s->g[i].r[0].startRpm = func_ov002_02119598(idle.getNumber("StartRPM"), maxRpm);
                    s->g[i].r[0].sustainRpm = func_ov002_02119598(idle.getNumber("SustainRPM"), maxRpm);
                    s->g[i].r[0].decayRpm = func_ov002_02119598(idle.getNumber("DecayRPM"), maxRpm);
                    s->g[i].r[0].releaseRpm = func_ov002_02119598(idle.getNumber("ReleaseRPM"), maxRpm);
                }
                {
                    Unk_02053a78 low = gear.get("RevLow");
                    name->func_020444e4();
                    s32 maxRpm = s->unk_1C8;
                    s->g[i].r[1].maxVolume = low.getNumber("MaxVolume") >> FX32_SHIFT;
                    s->g[i].r[1].startRpm = func_ov002_02119598(low.getNumber("StartRPM"), maxRpm);
                    s->g[i].r[1].sustainRpm = func_ov002_02119598(low.getNumber("SustainRPM"), maxRpm);
                    s->g[i].r[1].decayRpm = func_ov002_02119598(low.getNumber("DecayRPM"), maxRpm);
                    s->g[i].r[1].releaseRpm = func_ov002_02119598(low.getNumber("ReleaseRPM"), maxRpm);
                }
                {
                    Unk_02053a78 med = gear.get("RevMed");
                    name->func_020444e4();
                    s32 maxRpm = s->unk_1C8;
                    s->g[i].r[2].maxVolume = med.getNumber("MaxVolume") >> FX32_SHIFT;
                    s->g[i].r[2].startRpm = func_ov002_02119598(med.getNumber("StartRPM"), maxRpm);
                    s->g[i].r[2].sustainRpm = func_ov002_02119598(med.getNumber("SustainRPM"), maxRpm);
                    s->g[i].r[2].decayRpm = func_ov002_02119598(med.getNumber("DecayRPM"), maxRpm);
                    s->g[i].r[2].releaseRpm = func_ov002_02119598(med.getNumber("ReleaseRPM"), maxRpm);
                }
            }
            for (u32 j = n; j < 6; j++) {
                s->g[j] = s->g[n - 1];
            }
        } else {
            {
                Unk_02053a78 idle = val.get("Idle");
                name->func_020444e4();
                s32 maxRpm = s->unk_1C8;
                s->g[0].r[0].maxVolume = idle.getNumber("MaxVolume") >> FX32_SHIFT;
                s->g[0].r[0].startRpm = func_ov002_02119598(idle.getNumber("StartRPM"), maxRpm);
                s->g[0].r[0].sustainRpm = func_ov002_02119598(idle.getNumber("SustainRPM"), maxRpm);
                s->g[0].r[0].decayRpm = func_ov002_02119598(idle.getNumber("DecayRPM"), maxRpm);
                s->g[0].r[0].releaseRpm = func_ov002_02119598(idle.getNumber("ReleaseRPM"), maxRpm);
            }
            {
                Unk_02053a78 low = val.get("RevLow");
                name->func_020444e4();
                s32 maxRpm = s->unk_1C8;
                s->g[0].r[1].maxVolume = low.getNumber("MaxVolume") >> FX32_SHIFT;
                s->g[0].r[1].startRpm = func_ov002_02119598(low.getNumber("StartRPM"), maxRpm);
                s->g[0].r[1].sustainRpm = func_ov002_02119598(low.getNumber("SustainRPM"), maxRpm);
                s->g[0].r[1].decayRpm = func_ov002_02119598(low.getNumber("DecayRPM"), maxRpm);
                s->g[0].r[1].releaseRpm = func_ov002_02119598(low.getNumber("ReleaseRPM"), maxRpm);
            }
            {
                Unk_02053a78 med = val.get("RevMed");
                name->func_020444e4();
                s32 maxRpm = s->unk_1C8;
                s->g[0].r[2].maxVolume = med.getNumber("MaxVolume") >> FX32_SHIFT;
                s->g[0].r[2].startRpm = func_ov002_02119598(med.getNumber("StartRPM"), maxRpm);
                s->g[0].r[2].sustainRpm = func_ov002_02119598(med.getNumber("SustainRPM"), maxRpm);
                s->g[0].r[2].decayRpm = func_ov002_02119598(med.getNumber("DecayRPM"), maxRpm);
                s->g[0].r[2].releaseRpm = func_ov002_02119598(med.getNumber("ReleaseRPM"), maxRpm);
            }
            for (int j = 1; j < 6; j++) {
                s->g[j] = s->g[0];
            }
        }
    }
}

void func_ov002_02118b68(Self* self) {
    // REVISIT: declarations in this order and j outside its loop for the ROM's stack slots; the vehicle's name in a
    // struct of one (the struct locals' slots come after the scalars', so it goes below names as in the ROM).
    Unk_0203ddb0* names;
    Unk_ov002_02119484_Player* own;
    int j;
    struct {
        Unk_020069b8* p;
    } name;
    names = Unk_0203ddb0_getInstance();
    Unk_ov002_02119484_Players* players = data_027e0bb4;
    own = func_ov002_02120074(players);
    self->unk_1C.resize(std::min(data_ov002_0212d4bc, (int)players->unk_00.size()));
    name.p = &own->unk_04;
    for (u32 i = 0; i < self->unk_1C.size(); i++) {
        Car* e = &self->unk_1C[i];
        e->unk_00 = -1;
        e->unk_04 = 0;
        e->unk_08 = 0;
        e->unk_0C = 0;
        e->unk_10.x = 0;
        e->unk_10.y = 0;
        e->unk_10.z = 0;
        e->unk_1C.unk_40 = 0;
        e->unk_1C.unk_44 = 1;
        e->unk_1C.unk_48 = 0;
        e->unk_1C.unk_4C = 0;
        e->unk_1C.setNames("CAR_IDLE", "CAR_MED");
        if (i != self->unk_1C.size() - 1) {
            func_ov002_021171c4(self, &e->unk_10, &e->unk_1C.v[0], TRUE);
        }
    }
    self->unk_28 = &self->unk_1C[self->unk_1C.size() - 1];
    self->unk_28->unk_00 = own->unk_50;
    func_ov002_02118e4c(self, &self->unk_2C, name.p);
    Unk_ov002_02119484_SkidNames skids = s_skidNames;
    for (j = 0; j < 2; j++) {
        char buf[0x100];
        snprintf(buf, sizeof(buf), "%s", skids.n[j]);
        self->unk_1FC[j].name.func_020443bc(buf);
    }
    self->unk_23C[0].name = names->unk_10;
    self->unk_23C[0].vol = 0;
    self->unk_23C[1].name = names->unk_14;
    self->unk_23C[1].vol = 0;
    self->unk_23C[2].name = names->unk_18;
    self->unk_23C[2].vol = 0;
    self->unk_23C[3].name = names->unk_1C;
    self->unk_23C[3].vol = 0;
    self->unk_314 = -1;
    self->unk_2BC.name = names->unk_60;
    self->unk_2BC.vol = 0;
}

void func_ov002_021188bc(Self* self) {
    for (u32 k = 0; k < self->unk_1C.size(); k++) {
        Car& c = self->unk_1C[k];
        for (u32 i = 0; i < 2; i++) {
            c.unk_1C.v[i].stop();
        }
    }
    self->unk_1C.clear();
    for (u32 i = 0; i < 3; i++) {
        self->unk_2C.v[i].stop();
    }
    for (int i = 0; i < 2; i++) {
        self->unk_1FC[i].stop();
    }
    for (int i = 0; i < 4; i++) {
        self->unk_23C[i].stop();
    }
    self->unk_2BC.stop();
    self->unk_28 = 0;
}

#include <nitro/code32.h>

void func_ov002_02118114(Self* self, const MtxFx43* mtx) {
    Unk_020f35d4* snd = data_020f35d4;
    snd->vf3(mtx);
    self->unk_10.x = mtx->m[3][0];
    self->unk_10.y = mtx->m[3][1];
    self->unk_10.z = mtx->m[3][2];
    if (self->unk_08 != 0) {
        if (self->unk_04 > self->unk_00) {
            self->unk_00 += self->unk_08;
            if (self->unk_00 > self->unk_04) {
                self->unk_00 = self->unk_04;
            }
        } else {
            self->unk_00 -= self->unk_08;
            if (self->unk_00 < self->unk_04) {
                self->unk_00 = self->unk_04;
            }
        }
        if (self->unk_00 == self->unk_04) {
            self->unk_08 = 0;
        }
    }
    Unk_ov002_02119484_Players* players = data_027e0bb4;
    Unk_ov002_02119484_Player* own = func_ov002_02120074(players);
    u32 ownIndex = own->unk_50;
    std::pair<fx64, int> dist[8];
    u32 n = players->unk_00.size();
    for (u32 i = 0; i < n; i++) {
        const VecFx32& p = POS(*func_ov002_021108fc(players->unk_00[i]));
        Unk_020738a0_Vec d(p.x - self->unk_10.x, p.y - self->unk_10.y, p.z - self->unk_10.z);
        fx64 sum = 0;
        sum += ((fx64)d.x * d.x + 0x800LL) >> FX32_SHIFT;
        sum += ((fx64)d.y * d.y + 0x800LL) >> FX32_SHIFT;
        sum += ((fx64)d.z * d.z + 0x800LL) >> FX32_SHIFT;
        dist[i] = std::make_pair(sum, (int)i);
    }
    std::sort(dist, dist + n);
    int last = n - 1;
    int max = std::min(data_ov002_0212b75c, last);
    u32 count = 0;
    Car* e = &self->unk_1C[0];
    for (u32 i = 0; i < n; i++) {
        u32 idx = dist[i].second;
        if (ownIndex != idx && players->unk_00[idx]->unk_AC) {
            (e++)->unk_00 = idx;
            count++;
        }
        if (e == &self->unk_1C[0] + max) {
            break;
        }
    }
    for (u32 i = 0; i < count; i++) {
        Car* c = &self->unk_1C[i];
        const VecFx32& p = POS(*func_ov002_021108fc(players->unk_00[c->unk_00]));
        c->unk_10.x = p.x;
        c->unk_10.y = p.y;
        c->unk_10.z = p.z;
        func_ov002_0211730c(self, i);
    }
    for (u32 i = count; i < data_ov002_0212b75c; i++) {
        Car* c = &self->unk_1C[i];
        if (snd->vf15(c->unk_1C.v[0].h[0])) {
            c->unk_1C.v[1].stop();
        }
        if (snd->vf15(c->unk_1C.v[1].h[0])) {
            c->unk_1C.v[1].stop();
        }
    }
    const MtxFx43* m = func_ov002_021108fc(own);
    self->unk_28->unk_10 = Unk_020738a0_Vec(m->m[3][0] + FX_Mul(m->m[2][0], 0x19a), m->m[3][1] + FX_Mul(m->m[2][1], 0x19a),
                                            m->m[3][2] + FX_Mul(m->m[2][2], 0x19a));
    func_ov002_02117790(self, own, &self->unk_2C);
    for (int i = 0; i < 2; i++) {
        Car* c = self->unk_28;
        Unk_020f35d4* s = data_020f35d4;
        for (int j = 0; j < 2; j++) {
            if (s->vf15(self->unk_1FC[i].h[j])) {
                if (self->unk_1FC[i].vol >= self->unk_00) {
                    s->vf13(self->unk_1FC[i].h[j], self->unk_00);
                }
                Unk_020738a0_Vec p(c->unk_10.x + self->unk_1FC[i].pos.x, c->unk_10.y + self->unk_1FC[i].pos.y, c->unk_10.z + self->unk_1FC[i].pos.z);
                s->vf12(self->unk_1FC[i].h[j], &p);
            }
        }
    }
    for (int i = 0; i < 4; i++) {
        Car* c = self->unk_28;
        Unk_020f35d4* s = data_020f35d4;
        for (int j = 0; j < 2; j++) {
            if (s->vf15(self->unk_23C[i].h[j])) {
                if (self->unk_23C[i].vol >= self->unk_00) {
                    s->vf13(self->unk_23C[i].h[j], self->unk_00);
                }
                Unk_020738a0_Vec p(c->unk_10.x + self->unk_23C[i].pos.x, c->unk_10.y + self->unk_23C[i].pos.y, c->unk_10.z + self->unk_23C[i].pos.z);
                s->vf12(self->unk_23C[i].h[j], &p);
            }
        }
    }
    {
        Car* c = self->unk_28;
        Unk_020f35d4* s = data_020f35d4;
        for (int j = 0; j < 2; j++) {
            if (s->vf15(self->unk_2BC.h[j])) {
                if (self->unk_2BC.vol >= self->unk_00) {
                    s->vf13(self->unk_2BC.h[j], self->unk_00);
                }
                Unk_020738a0_Vec p(c->unk_10.x + self->unk_2BC.pos.x, c->unk_10.y + self->unk_2BC.pos.y, c->unk_10.z + self->unk_2BC.pos.z);
                s->vf12(self->unk_2BC.h[j], &p);
            }
        }
    }
}

void func_ov002_02118028(Self* self) {
    func_ov002_02116b74(self);
    self->unk_00 = 127;
    self->unk_04 = 127;
    self->unk_08 = 0;
    self->unk_0C = 0;
    self->unk_0D = 0;
    self->unk_30C = 5;
    self->unk_310 = 100;
    self->unk_314 = -1;
    for (u32 i = 0; i < self->unk_1C.size(); i++) {
        Car* e = &self->unk_1C[i];
        e->unk_00 = -1;
        e->unk_04 = 0;
        e->unk_08 = 0;
        e->unk_0C = 0;
        e->unk_10.x = 0;
        e->unk_10.y = 0;
        e->unk_10.z = 0;
        e->unk_1C.unk_40 = 0;
        e->unk_1C.unk_44 = 1;
        e->unk_1C.unk_48 = 0;
        e->unk_1C.unk_4C = 0;
        if (i != self->unk_1C.size() - 1) {
            func_ov002_021171c4(self, &e->unk_10, &e->unk_1C.v[0], TRUE);
        }
    }
    self->unk_28->unk_00 = func_ov002_02120074(data_027e0bb4)->unk_50;
}

void func_ov002_02118020(Self* self, u8 a) {
    self->unk_0C = a;
}

// REVISIT: the world sounds read through an inline getter here only (the ROM's registers; a plain read of
// data_020f35d4 gives the same code with three registers rotated).
static inline Unk_020f35d4* Unk_020f35d4_getInstance() {
    return data_020f35d4;
}

void func_ov002_02117d08(Self* self, BOOL a, BOOL b, BOOL c) {
    Unk_020f35d4* snd = Unk_020f35d4_getInstance();
    if (a) {
        if (b) {
            self->unk_1FC[0].vol += 18;
            if (self->unk_1FC[0].vol > self->unk_00) {
                self->unk_1FC[0].vol = self->unk_00;
            }
            if (!snd->vf15(self->unk_1FC[0].h[0])) {
                self->unk_1FC[0].vol = 0;
                func_ov002_021171c4(self, &self->unk_28->unk_10, &self->unk_1FC[0], TRUE);
            } else {
                snd->vf13(self->unk_1FC[0].h[0], self->unk_1FC[0].vol);
            }
        }
        if (c) {
            self->unk_1FC[1].vol += 18;
            if (self->unk_1FC[1].vol > self->unk_00 >> 2) {
                self->unk_1FC[1].vol = self->unk_00 >> 2;
            }
            if (!snd->vf15(self->unk_1FC[1].h[0])) {
                self->unk_1FC[1].vol = 0;
                func_ov002_021171c4(self, &self->unk_28->unk_10, &self->unk_1FC[1], TRUE);
            } else {
                snd->vf13(self->unk_1FC[1].h[0], self->unk_1FC[1].vol);
            }
        }
    }
    if (!a || !b) {
        if (snd->vf15(self->unk_1FC[0].h[0])) {
            self->unk_1FC[0].vol -= 18;
            if (self->unk_1FC[0].vol <= 0) {
                self->unk_1FC[0].stop();
                self->unk_1FC[0].vol = 0;
            } else {
                snd->vf13(self->unk_1FC[0].h[0], self->unk_1FC[0].vol);
            }
        }
    }
    if (!a || !c) {
        if (snd->vf15(self->unk_1FC[1].h[0])) {
            self->unk_1FC[1].vol -= 18;
            if (self->unk_1FC[1].vol <= 0) {
                self->unk_1FC[1].stop();
                self->unk_1FC[1].vol = 0;
            } else {
                snd->vf13(self->unk_1FC[1].h[0], self->unk_1FC[1].vol);
            }
        }
    }
}

void func_ov002_02117b60(Self* self, Unk_ov002_02119484_Player* p, BOOL own, Car* e) {
    if (own) {
        e->unk_04 = p->unk_4C->unk_284 >> FX32_SHIFT;
        e->unk_08 = p->unk_4C->unk_288;
        return;
    }
    fx32 s = e->unk_1C.unk_40 + FX_Mul(p->unk_A0 - e->unk_1C.unk_40, 41);
    e->unk_1C.unk_40 = s;
    if (s < 0x19a) {
        e->unk_08 = 0;
        e->unk_04 = 7000;
    } else {
        e->unk_08 = 6;
        for (int i = 0; i < 6; i++) {
            if (s < self->unk_2DC[i]) {
                e->unk_08 = i + 1;
                break;
            }
        }
        s32 gear = e->unk_08;
        // REVISIT: unsigned indexes (the ROM does not fold the -1 and -2 into the offset).
        fx32 hi = self->unk_2DC[(u32)(gear - 1)];
        fx32 lo = gear == 1 ? 0 : self->unk_2DC[(u32)(gear - 2)];
        fx32 t = hi - lo == 0 ? 0 : FX_Div(s - lo, hi - lo);
        s32 target = (FX_Mul(t, 2000 << FX32_SHIFT) + (7000 << FX32_SHIFT)) >> FX32_SHIFT;
        fx32 k = 0x800;
        if (e->unk_08 > 1 && target <= e->unk_04) {
            k = 0x333;
        }
        e->unk_04 = e->unk_04 + FX_Mul(target - e->unk_04, k);
    }
    e->unk_04 = e->unk_04 < 800 ? 800 : e->unk_04 - 800;
    e->unk_1C.unk_4C = e->unk_08;
    e->unk_1C.unk_44 = e->unk_1C.unk_4C == 0;
}

// REVISIT: the player's car read through an inline getter (moves its register next to the ROM's; 23 rows left,
// the car's and the range pointer's registers swapped).
static inline Car* Unk_ov002_02119484_ownCar(Self* self) {
    return self->unk_28;
}

#ifndef NONMATCHING
// The division helper the stand-in calls by name.
extern "C" void _s32_div_f();
#endif
// REVISIT: stand-in (src/asm/unk_ov002_02116a2c/func_ov002_02117790.inc, the ROM's instructions in an asm block). The C draft
// under NONMATCHING is 23 rows off: the car pointer and the range pointer swap r7/r8.
#ifdef NONMATCHING
void func_ov002_02117790(Self* self, Unk_ov002_02119484_Player* p, Unk_ov002_02119484_Engine* s) {
    s32 rpm;
    Unk_020f35d4* snd = data_020f35d4;
    Car* e = Unk_ov002_02119484_ownCar(self);
    if (!self->unk_0D) {
        e->unk_0C = 0;
    } else {
        func_ov002_02116a2c(self, e);
    }
    func_ov002_02117b60(self, p, self->unk_0C == 0, e);
    s32 gear = s->unk_1CC;
    s32 g = e->unk_08;
    if (g >= 0) {
        if (g > 0) {
            g--;
        }
        if (g >= 6) {
            g = 5;
        }
        gear = g;
    }
    rpm = s->unk_1C8;
    if (e->unk_04 <= rpm) {
        rpm = e->unk_04;
    }
    for (u32 i = 0; i < 3; i++) {
        Unk_ov002_02119484_Range* r = &s->g[gear].r[i];
        Voice* v = &s->v[i];
        if (rpm > r->releaseRpm || rpm < r->startRpm) {
            v->vol = 0;
            v->stop();
        } else if (!snd->vf15(v->h[0])) {
            func_ov002_021171c4(self, &self->unk_28->unk_10, v, TRUE);
        }
        if (snd->vf15(v->h[0])) {
            if (rpm < r->sustainRpm) {
                s32 vol = r->maxVolume * (rpm - r->startRpm) / (r->sustainRpm - r->startRpm);
                if (vol > self->unk_00) {
                    vol = self->unk_00;
                }
                snd->vf13(v->h[0], vol);
                v->vol = vol;
            } else if (rpm > r->decayRpm) {
                s32 vol = r->maxVolume * (r->releaseRpm - rpm) / (r->releaseRpm - r->decayRpm);
                if (vol > self->unk_00) {
                    vol = self->unk_00;
                }
                snd->vf13(v->h[0], vol);
                v->vol = vol;
            } else if (r->maxVolume > self->unk_00) {
                if (v->vol != self->unk_00) {
                    snd->vf13(v->h[0], self->unk_00);
                }
                v->vol = self->unk_00;
            } else {
                if (v->vol != r->maxVolume) {
                    snd->vf13(v->h[0], r->maxVolume);
                }
                v->vol = r->maxVolume;
            }
            snd->vf14(v->h[0], v->vol * 3 + self->unk_28->unk_0C);
        }
        Unk_020f35d4* s2 = data_020f35d4;
        for (int j = 0; j < 2; j++) {
            if (s2->vf15(v->h[j])) {
                if (v->vol >= self->unk_00) {
                    s2->vf13(v->h[j], self->unk_00);
                }
                Unk_020738a0_Vec q(e->unk_10.x + v->pos.x, e->unk_10.y + v->pos.y, e->unk_10.z + v->pos.z);
                s2->vf12(v->h[j], &q);
            }
        }
    }
}
#else
void func_ov002_02117790(Self* self, Unk_ov002_02119484_Player* p, Unk_ov002_02119484_Engine* s) {
    u32 frame[8];
    asm {
#include "asm/unk_ov002_02116a2c/func_ov002_02117790.inc"
    }
}
#endif

void func_ov002_0211730c(Self* self, u32 i) {
    Car* e = &self->unk_1C[i];
    Unk_020f35d4* snd = data_020f35d4;
    func_ov002_02117b60(self, data_027e0bb4->unk_00[e->unk_00], FALSE, e);
    func_ov002_02116a2c(self, e);
    if (e->unk_1C.unk_44) {
        if (e->unk_1C.unk_48 == 0 && snd->vf15(e->unk_1C.v[1].h[0])) {
            e->unk_1C.v[1].stop();
        }
        if (!snd->vf15(e->unk_1C.v[0].h[0])) {
            func_ov002_021171c4(self, &e->unk_10, &e->unk_1C.v[0], TRUE);
            snd->vf14(e->unk_1C.v[1].h[0], e->unk_0C);
        }
        if (e->unk_1C.unk_48 != 0) {
            e->unk_1C.unk_48--;
            if (e->unk_1C.unk_48 < 0) {
                e->unk_1C.unk_48 = 0;
            }
        }
    } else {
        s32 pitch = e->unk_04 * 800 / 8200 - 500;
        if (pitch > 300) {
            pitch = 300;
        }
        if (snd->vf15(e->unk_1C.v[1].h[0])) {
            snd->vf14(e->unk_1C.v[1].h[0], pitch + e->unk_0C);
        } else {
            func_ov002_021171c4(self, &e->unk_10, &e->unk_1C.v[1], TRUE);
        }
        if (e->unk_1C.unk_48 != self->unk_00) {
            e->unk_1C.unk_48++;
            if (e->unk_1C.unk_48 > self->unk_00) {
                e->unk_1C.unk_48 = self->unk_00;
            }
        }
    }
    for (int k = 0; k < 2; k++) {
        Unk_020f35d4* s = data_020f35d4;
        for (int j = 0; j < 2; j++) {
            if (s->vf15(e->unk_1C.v[k].h[j])) {
                if (e->unk_1C.v[k].vol >= self->unk_00) {
                    s->vf13(e->unk_1C.v[k].h[j], self->unk_00);
                }
                Unk_020738a0_Vec q(e->unk_10.x + e->unk_1C.v[k].pos.x, e->unk_10.y + e->unk_1C.v[k].pos.y,
                                   e->unk_10.z + e->unk_1C.v[k].pos.z);
                s->vf12(e->unk_1C.v[k].h[j], &q);
            }
        }
    }
    snd->vf13(e->unk_1C.v[1].h[0], FX_Mul(e->unk_1C.unk_48, FX32_ONE));
    if (!snd->vf15(e->unk_1C.v[0].h[0])) {
        return;
    }
    snd->vf13(e->unk_1C.v[0].h[0], FX_Mul(self->unk_00 - e->unk_1C.unk_48 / 2, FX32_ONE));
    snd->vf14(e->unk_1C.v[0].h[0], e->unk_0C);
    if (e->unk_1C.unk_48 != self->unk_00) {
        return;
    }
    if (!snd->vf15(e->unk_1C.v[0].h[0])) {
        return;
    }
    e->unk_1C.v[0].stop();
}

void func_ov002_021171c4(Self* self, const VecFx32* pos, Voice* v, u8 loop) {
    Unk_020f35d4* snd = data_020f35d4;
    v->loop = loop;
    // REVISIT: n declared before vol (the ROM's registers).
    int n;
    s32 vol = v->vol;
    if (vol > 127) {
        n = vol / 127;
        for (int i = 0; i < n; i++) {
            int full = 127;
            v->h[i] = snd->vf6(v->name, pos, self->unk_30C, self->unk_310, loop);
            if (vol > 127) {
                snd->vf13(v->h[i], full);
                vol -= 127;
            } else {
                snd->vf13(v->h[i], vol);
            }
        }
        return;
    }
    v->h[0] = snd->vf6(v->name, pos, self->unk_30C, self->unk_310, loop);
    snd->vf13(v->h[0], v->vol);
}

// REVISIT: stand-in (src/asm/unk_ov002_02116a2c/func_ov002_02116ffc.inc, the ROM's instructions in an asm block). The C draft
// under NONMATCHING is 25 rows off: snd, speed and k in r7/r8/r9 where the ROM has r9/r7/r8.
#ifdef NONMATCHING
void func_ov002_02116ffc(Self* self, s32 r, const VecFx32* v, fx32 speed, fx32 dot) {
    Unk_020f35d4* snd = data_020f35d4;
    fx32 d;
    fx32 k;
    if (snd->vf15(self->unk_23C[r].h[0])) {
        return;
    }
    d = dot < 0 ? -dot : dot;
    k = FX_Mul(speed, 51);
    s32 vol = (FX_Mul(d, 0x3f8000) >> FX32_SHIFT) * (FX_Mul(k, 0x3f8000) >> FX32_SHIFT) / 127;
    if (vol < 32) {
        vol = 32;
    } else if (vol > 254) {
        vol = 254;
    }
    Voice& c = self->unk_23C[r];
    c.vol = vol;
    if (c.vol > self->unk_00) {
        c.vol = self->unk_00;
    }
    func_ov002_021171c4(self, &self->unk_28->unk_10, &c, FALSE);
    c.pos.x = v->x;
    c.pos.y = v->y;
    c.pos.z = v->z;
    s32 pitch = FX_Mul(k, 600 << FX32_SHIFT) >> FX32_SHIFT;
    if (pitch > 600 << FX32_SHIFT) {
        pitch = 600 << FX32_SHIFT;
    }
    for (int i = 0; i < 2; i++) {
        if (snd->vf15(c.h[i])) {
            snd->vf14(c.h[i], pitch);
        }
    }
}
#else
void func_ov002_02116ffc(Self* self, s32 r, const VecFx32* v, fx32 speed, fx32 dot) {
    asm {
#include "asm/unk_ov002_02116a2c/func_ov002_02116ffc.inc"
    }
}
#endif

void func_ov002_02116f7c(Self* self) {
    Unk_020f35d4* snd = data_020f35d4;
    Voice& v = self->unk_23C[0];
    if (snd->vf15(v.h[0])) {
        return;
    }
    v.vol = 254;
    if (v.vol > self->unk_00) {
        v.vol = self->unk_00;
    }
    func_ov002_021171c4(self, &self->unk_28->unk_10, &v, FALSE);
    v.pos.x = 0;
    v.pos.y = 0;
    v.pos.z = 0;
}

void func_ov002_02116f0c(Self* self) {
    Unk_020f35d4* snd = data_020f35d4;
    Voice& v = self->unk_2BC;
    if (snd->vf15(v.h[0])) {
        return;
    }
    v.vol = 127;
    if (v.vol > self->unk_00) {
        v.vol = self->unk_00;
    }
    func_ov002_021171c4(self, &self->unk_28->unk_10, &v, FALSE);
}

void func_ov002_02116ee4(Self* self, int frames) {
    self->unk_04 = 127;
    if (frames == 0) {
        self->unk_08 = 127;
        return;
    }
    self->unk_08 = 127 / frames;
}

void func_ov002_02116eb4(Self* self, int frames) {
    self->unk_04 = 0;
    if (frames == 0) {
        self->unk_08 = 127;
        return;
    }
    self->unk_08 = 127 / frames;
}

void func_ov002_02116b74(Self* self) {
    for (int i = 0; i < 2; i++) {
        self->unk_1FC[i].stop();
    }
    for (int i = 0; i < 4; i++) {
        self->unk_23C[i].stop();
    }
    for (int i = 0; i < 3; i++) {
        self->unk_2C.v[i].stop();
    }
    for (u32 k = 0; k < self->unk_1C.size(); k++) {
        for (int i = 0; i < 2; i++) {
            self->unk_1C[k].unk_1C.v[i].stop();
        }
    }
}

void func_ov002_02116a2c(Self* self, Car* e) {
    Unk_ov002_02119484_Players* players = data_027e0bb4;
    fx32 base = self->unk_0D ? 0 : func_ov002_02120074(players)->unk_A0;
    Unk_ov002_02119484_Player* p = players->unk_00[e->unk_00];
    fx32 rel = p->unk_A0 - base;
    const VecFx32& pos = POS(*func_ov002_021108fc(p));
    Unk_020738a0_Vec d(self->unk_10.x - pos.x, self->unk_10.y - pos.y, self->unk_10.z - pos.z);
    d.normalize();
    Unk_020738a0_Vec dir(d);
    const Unk_020738a0_Vec& fwd = *(const Unk_020738a0_Vec*)func_ov002_021108fc(p)->m[2];
    fx32 v = FX_Mul(rel, fwd.dot(dir));
    fx32 den = 0x157000 - v;
    fx32 q = den == 0 ? 0 : FX_Div(0x157000, den);
    e->unk_0C = (q - FX32_ONE) >> 2;
}
