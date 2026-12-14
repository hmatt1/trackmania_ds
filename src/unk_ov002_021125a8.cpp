// Overlay 2, 0x021125a8..0x021134b8 (.text), 0x0212d3f0..0x0212d420 (.data), 0x0212e594..0x0212e598 (.bss):
// one translation unit, all ARM code.
//
// Unk_020a58ac_308 (0x78 bytes), the gearbox the main module's car physics (src/unk_020a58ac.cpp) makes per car from
// its "config/vehicles" numbers (src/unk_020ffca8_car.h): the gears (a std::vector of Unk_020a58ac_308_Gear, from
// "Gears"[1..]) and the reverse gear, the engine's rpm and torque, and the automatic shifting.
// Names are placeholders except where the code shows what a thing is.
//
// REVISIT: the class is defined here in full; src/unk_020a58ac.h has a partial view of it (the fields main uses), with
// the same name. Once the header gets the full layout this file should include it.
#include <nitro.h>
#include <string>
#include <vector>

#include <nitro/code32.h>

// ---- what the unit uses from elsewhere (dsd's names) ----

struct Unk_020738a0_Vec : VecFx32 {
    Unk_020738a0_Vec() {}
};

#include "unk_020ffca8_car.h"

extern "C" {
extern fx32 data_020f3638;  // the frame time
}

// ---- the unit ----

// One gear (16 bytes).
struct Unk_020a58ac_308_Gear {
    fx32 unk_00;  // gearSpeed / (the rpm it shifts up at >> 10)
    fx32 unk_04;  // its torque
    fx32 unk_08;  // the rpm the gear starts at (the previous gear's top speed in this one)
    fx32 unk_0C;  // unk_08 - 500

    Unk_020a58ac_308_Gear() : unk_00(0), unk_04(0), unk_08(0), unk_0C(0) {}
};

struct Unk_020a58ac_308 {
    fx32 unk_00;  // torqueEngineBraking
    fx32 unk_04;  // rpmMin
    fx32 unk_08;  // rpmMax
    fx32 unk_0C;  // rpmFullEngineBraking
    u8 unk_10;    // set: shifts by itself
    fx32 unk_14;  // rpmAutoUpshift
    std::vector<Unk_020a58ac_308_Gear> unk_18;  // the forward gears
    Unk_020a58ac_308_Gear unk_24;               // the reverse gear
    s32 unk_34;   // the gear: -1 reverse, 0 neutral, 1.. forward
    fx32 unk_38;  // the speed
    fx32 unk_3C;
    fx32 unk_40;
    fx32 unk_44;  // the rpm
    fx32 unk_48;  // the throttle
    fx32 unk_4C;
    s32 unk_50;
    s32 unk_54;   // frames without throttle after an upshift
    fx32 unk_58;  // rearRadius
    s32 unk_5C;
    std::string unk_60;
    fx32 unk_6C;
    fx32 unk_70;  // fallingRpmFriction
    fx32 unk_74;  // gearUpShiftDelay

    Unk_020a58ac_308(const Unk_020ffca8_Car* car);
    ~Unk_020a58ac_308();
    void func_02112eac(const Unk_020ffca8_Car* car);
    s32 func_0211265c();
    void func_021127e0(fx32 a, fx32 b, fx32 c);
    void func_02112b08();
};

extern "C" {
u8 data_ov002_0212e594;

s32 func_ov002_021125a8(Unk_020a58ac_308* p, s32 v);
fx32 func_ov002_02112690(Unk_020a58ac_308* p, fx32 rpm);
void func_ov002_021127c0(Unk_020a58ac_308* p, s32 gear);
void func_ov002_02112b40(Unk_020a58ac_308* p, const Unk_020ffca8_Car* car);
}

static inline fx32 Unk_020a58ac_308_div(fx32 a, fx32 b) {
    if (b == 0) {
        return 0;
    }
    return FX_Div(a, b);
}

Unk_020a58ac_308::Unk_020a58ac_308(const Unk_020ffca8_Car* car)
    : unk_00(car->torqueEngineBraking), unk_04(car->rpmMin), unk_08(car->rpmMax), unk_0C(car->rpmFullEngineBraking),
      unk_10(1), unk_14(car->rpmAutoUpshift), unk_34(1), unk_38(0), unk_3C(0), unk_40(0), unk_44(0), unk_48(0),
      unk_4C(0), unk_50(0), unk_54(0), unk_58(car->rearRadius), unk_5C(0), unk_6C(0),
      unk_70(car->fallingRpmFriction), unk_74(car->gearUpShiftDelay) {
    func_02112eac(car);
}

Unk_020a58ac_308::~Unk_020a58ac_308() {}

void Unk_020a58ac_308::func_02112eac(const Unk_020ffca8_Car* car) {
    unk_00 = car->torqueEngineBraking;
    unk_04 = car->rpmMin;
    unk_08 = car->rpmMax;
    unk_0C = car->rpmFullEngineBraking;
    unk_14 = car->rpmAutoUpshift;
    unk_58 = car->rearRadius;
    unk_70 = car->fallingRpmFriction;
    unk_74 = car->gearUpShiftDelay;
    func_ov002_02112b40(this, car);
}

static inline void Unk_020a58ac_308_setGear(Unk_020a58ac_308_Gear* g, int i, fx32 speed, fx32 time, fx32 prev,
                                            fx32 rpm) {
    g->unk_00 = Unk_020a58ac_308_div(speed, rpm >> 10);
    g->unk_08 = 0;
    if (prev > 0) {
        g->unk_08 = Unk_020a58ac_308_div(prev, g->unk_00) << 10;
    }
    fx32 f = Unk_020a58ac_308_div(rpm - g->unk_08, rpm);
    g->unk_04 = FX_Mul(speed, g->unk_00);
    g->unk_04 = FX_Mul(g->unk_04, f);
    g->unk_04 = Unk_020a58ac_308_div(g->unk_04, time);
    if (i > 0) {
        g->unk_0C = g->unk_08 - FX32_CONST(500);
    }
}

void func_ov002_02112b40(Unk_020a58ac_308* p, const Unk_020ffca8_Car* car) {
    p->unk_18.resize(car->numGears);
    fx32 prev = 0;
    int i;
    for (i = 0; i < car->numGears - 1; i++) {
        Unk_020a58ac_308_setGear(&p->unk_18[i], i, car->gearSpeed[i], car->gearTime[i], prev, p->unk_14);
        prev = car->gearSpeed[i];
    }
    i = car->numGears - 1;
    Unk_020a58ac_308_setGear(&p->unk_18[i], i, car->gearSpeed[i], car->gearTime[i], prev, p->unk_08);
    Unk_020a58ac_308_setGear(&p->unk_24, 0, car->reverseSpeed, car->reverseTime, 0, p->unk_08);
}

void Unk_020a58ac_308::func_02112b08() {
    unk_34 = 1;
    unk_38 = 0;
    unk_3C = 0;
    unk_40 = 0;
    unk_44 = 0;
    unk_48 = 0;
    unk_4C = 0;
    unk_50 = 0;
    unk_54 = 0;
    unk_5C = 0;
    unk_6C = 0;
}

void Unk_020a58ac_308::func_021127e0(fx32 a, fx32 b, fx32 c) {
    unk_38 = a;
    fx32 t;
    if (unk_10) {
        if (b >= 0 && unk_34 > 0) {
            t = b;
        } else if (b <= 0 && unk_34 < 0) {
            t = -b;
        } else {
            t = 0;
        }
    } else {
        t = b < 0 ? 0 : b;
    }
    unk_48 = t;
    if (unk_54 > 0) {
        unk_48 = 0;
        unk_54 -= data_020f3638;
        if (unk_54 < 0) {
            unk_54 = 0;
        }
    }
    unk_4C = func_ov002_021125a8(this, b);
    s32 gear = unk_34;
    if (unk_10) {
        if (c < 0) {
            c = -c;
        }
        fx32 lim = FX_Mul(FX32_ONE - c, FX32_CONST(10)) + 205;
        fx32 sp = unk_38;
        if (sp < 0) {
            sp = -sp;
        }
        if (sp < lim && unk_4C > 0) {
            unk_50 += data_020f3638;
            if (unk_50 > 205) {
                if (gear == -1) {
                    func_ov002_021127c0(this, 1);
                } else {
                    func_ov002_021127c0(this, -1);
                }
                unk_50 = 0;
            }
        }
    }
    s32 cur = unk_34;
    fx32 ratio = 0;
    if (cur != 0) {
        if (cur > 0) {
            ratio = unk_18[cur - 1].unk_00;
        } else if (cur == -1) {
            ratio = unk_24.unk_00;
        }
        unk_44 = Unk_020a58ac_308_div(a, ratio) << 10;
        if (unk_44 < unk_04) {
            unk_44 = unk_04;
        }
        fx32 thr = unk_48;
        fx32 tq = func_ov002_02112690(this, unk_44);
        if (tq < 0) {
            thr = FX32_ONE;
        } else if (thr < 0) {
            thr = 0;
        }
        unk_40 = FX_Mul(tq, thr);
        unk_40 = Unk_020a58ac_308_div(unk_40, ratio);
    } else {
        unk_40 = 0;
    }
    unk_6C = 0;
    if (unk_48 == 0 && ratio != 0) {
        unk_6C = unk_70;
    }
    if (unk_10 && unk_34 > 0) {
        if (unk_44 > unk_14 && unk_34 < (s32)unk_18.size()) {
            unk_34++;
            unk_54 = unk_74;
        } else if (unk_44 < unk_18[unk_34 - 1].unk_0C && unk_34 > 1) {
            unk_34--;
        }
    }
    if (data_ov002_0212e594 && unk_5C != 0) {
        unk_5C -= data_020f3638;
        if (unk_5C < 0) {
            unk_5C = 0;
        }
    }
}

void func_ov002_021127c0(Unk_020a58ac_308* p, s32 gear) {
    s32 n = p->unk_18.size();
    if (gear > n) {
        gear = n;
    }
    if (gear < -1) {
        gear = -1;
    }
    p->unk_34 = gear;
}

fx32 func_ov002_02112690(Unk_020a58ac_308* p, fx32 rpm) {
    if (p->unk_34 == 0) {
        return 0;
    }
    Unk_020a58ac_308_Gear* g = p->unk_34 >= 0 ? &p->unk_18[p->unk_34 - 1] : &p->unk_24;
    fx32 start = g->unk_08;
    fx32 torque = g->unk_04;
    if (rpm < start) {
        return FX_Mul(torque, Unk_020a58ac_308_div(rpm, start));
    }
    if (rpm < p->unk_14) {
        return torque;
    }
    if (rpm < p->unk_08) {
        return torque + FX_Mul(-torque, Unk_020a58ac_308_div(rpm - p->unk_14, p->unk_08 - p->unk_14));
    }
    if (rpm < p->unk_0C) {
        return FX_Mul(p->unk_00, Unk_020a58ac_308_div(rpm - p->unk_08, p->unk_0C - p->unk_08));
    }
    return p->unk_00;
}

s32 Unk_020a58ac_308::func_0211265c() {
    return FX_Mul(unk_08 >> 10, unk_18[unk_18.size() - 1].unk_00);
}

s32 func_ov002_021125a8(Unk_020a58ac_308* p, s32 v) {
    if (p->unk_10) {
        if (p->unk_34 > 0) {
            if (p->unk_38 >= 0 && v < 0) {
                return -v;
            }
            if (p->unk_38 <= 0 && v > 0) {
                return v;
            }
            if (p->unk_38 <= 0 && v < 0) {
                return -v;
            }
        } else {
            if (p->unk_38 >= 0 && v > 0) {
                return v;
            }
            if (p->unk_38 >= 0 && v < 0) {
                return -v;
            }
            if (p->unk_38 <= 0 && v > 0) {
                return v;
            }
        }
        return 0;
    }
    return v > 0 ? 0 : -v;
}
