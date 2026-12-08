// 0x020a863c..0x020aa35c (.text), 0x020e20c0..0x020e2990 (.data): one translation unit, Thumb except
// func_020a869c.
//
// Unk_020ffca8 (data_020ffca8, created by src/unk_02091efc.cpp): the vehicles' settings. func_020a8828 reads the
// script "config/vehicles": its "carParams" table holds one table of numbers per vehicle (keyed by the vehicle's
// name, kept only for the names data_020ffc58 lists), its "surfaceParams" table one table per surface ("Tarmac",
// "Grass", "Gravel", "Sand", "Rumble", "Dirt", "Wood"). The fields are named after the keys they are read from.
// The functions come in the reverse of their order here, then the copies of std::map's and std::vector's templates.
// Names are placeholders except where the code shows what a thing is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>
#include <nitro/fx/fx_cp.h>

// <vector> before <map>: the vectors' template copies come out before the maps' destructors, as in the ROM.
#include <string>
#include <vector>
#include <map>

#include "unk_020069b8.h"
#include "unk_02053a78.h"
#include "unk_02060598.h"
#include "unk_02060a0c.h"
#include "unk_0203ff90.h"

// ---- what the unit uses from elsewhere (dsd's names) ----

// src/unk_02093890.cpp's list (only what this file reads).
struct Unk_020ffc58_Entry {
    s32 unk_00;
    s32 unk_04;
    s32 unk_08;
    s32 unk_0C;
};

struct Unk_020ffc58 {
    u8 unk_00[4];
    std::vector<Unk_020ffc58_Entry> unk_04;
};

extern "C" {
extern Unk_020ffc58* data_020ffc58;
const char* func_02094bdc(Unk_020ffc58* p, s32 n);
}

// src/unk_020a58ac.h's object (0x3fc bytes); only what this file uses (that header's Unk_020738a0_Vec differs from
// this file's).
struct Unk_020a58ac {
    u8 unk_000[0x315];
    u8 unk_315;
    u8 unk_316[0x3fc - 0x316];

    Unk_020a58ac(const Unk_020069b8& id);
    ~Unk_020a58ac();
    void func_020a5320();
};

// ---- Unk_020ffca8 ----

struct Unk_020738a0_Vec : VecFx32 {
    Unk_020738a0_Vec() {}
    Unk_020738a0_Vec(const Unk_020738a0_Vec& o) {
        x = o.x;
        y = o.y;
        z = o.z;
    }
};

// One vehicle's numbers (0x14c bytes).
struct Unk_020ffca8_Car {
    fx32 frontRadius;
    fx32 rearRadius;
    fx32 sideFriction;
    fx32 steerEffectSpeedFraction1;
    fx32 steerEffectSpeedFraction2;
    fx32 steerWhenSlow;
    fx32 steerWhenFast;
    fx32 steerSpeedMultiplier;
    fx32 suspensionForceLinearY;
    fx32 suspensionForceLinearXZ;
    fx32 suspensionFrictionLinear;
    fx32 suspensionForceRoll;
    fx32 suspensionForcePitch;
    fx32 angularFrictionYAir;
    fx32 angularFrictionYGround;
    fx32 angularFrictionYHandbrake;
    fx32 angularFrictionXZAir;
    fx32 angularFrictionXZGround;
    fx32 collisionElasticity;
    fx32 selfRightingTorque;
    fx32 handbrakeFriction;
    fx32 brakeFriction;
    fx32 normalDrivingFriction;
    Unk_020738a0_Vec frontWheel;
    Unk_020738a0_Vec rearWheel;
    fx32 wheelTravelPhys;
    fx32 wheelTravelVisualMin;
    fx32 wheelTravelVisualMax;
    s32 unk_80;
    u8 useSpringSteering;
    fx32 steerRate;
    fx32 steerSpring;
    fx32 steerFriction;
    fx32 steerBrakeFriction;
    fx32 steerBrakeFrictionLow;
    fx32 steerBrakeFrictionHigh;
    fx32 steerBrakeRamp;
    fx32 torqueEngineBraking;
    fx32 rpmMin;
    fx32 rpmMax;
    fx32 rpmFullEngineBraking;
    fx32 rpmAutoUpshift;
    fx32 gearUpShiftDelay;
    fx32 fallingRpmFriction;
    s32 numGears;          // the "Gears" table's length - 1
    fx32 gearSpeed[6];     // "Gears"[1..]: [0] / 2.237 (miles an hour to metres a second?)
    fx32 gearTime[6];      // "Gears"[1..]: [1]
    fx32 reverseSpeed;     // "Gears"[0]
    fx32 reverseTime;
    fx32 slipstreamBoost;
    Unk_020738a0_Vec chassisExtentRightFront;
    Unk_020738a0_Vec chassisExtentRightRear;
    fx32 bodyRollMultiplier;
    fx32 bodyRollMax;
    fx32 centreOfGravityInZ;
    fx32 speedBoostTorque;
    fx32 speedTrapTorque;
    fx32 airBrakeFactor;
    fx32 airDragFactor;
    fx32 airTurnFactor;
    fx32 airTurnDecay;
    fx32 driftForwardMultiplier;
    fx32 driftEnergyDecay;
    fx32 powerSlideIncrement;
    fx32 powerSlideDecrement;
};

// One surface's numbers (24 bytes); unk_14 is set once the script has them.
struct Unk_020ffca8_Surface {
    fx32 sideFriction;
    fx32 steerWhenFast;
    fx32 steerWhenSlow;
    fx32 angularFrictionYGround;
    fx32 normalDrivingFriction;
    u8 unk_14;
    Unk_020ffca8_Surface() : sideFriction(0), steerWhenFast(0), steerWhenSlow(0), angularFrictionYGround(0),
                             normalDrivingFriction(0), unk_14(0) {}
};

// REVISIT: only the destructor of these two vectors is in the file; the element type is not known.
struct Unk_020ffca8_2AC {
    u32 unk_00;
};

// The indices of unk_180 the surface names map to. An enum: the ROM's copies of std::map<std::string, ...>'s
// templates are this file's own (with an int they would be std::map<std::string, unsigned long>'s, which
// src/unk_02074d0c.cpp also has, and the link would keep one copy).
enum Unk_020ffca8_SurfaceType {
    SURFACE_TARMAC,
    SURFACE_GRASS,
    SURFACE_GRAVEL,
    SURFACE_SAND,
    SURFACE_RUMBLE,
    SURFACE_DIRT,
    SURFACE_WOOD
};

struct Unk_020ffca8 {
    std::map<Unk_020069b8, int> unk_04;          // vehicle name -> index in unk_10
    std::vector<Unk_020ffca8_Car> unk_10;
    std::vector<Unk_020069b8> unk_1C;            // the vehicles' names
    Unk_020ffca8_Car unk_28;                     // what a vehicle not in the script gets
    std::vector<Unk_020a58ac*> unk_174;
    Unk_020ffca8_Surface unk_180[12];
    u8 unk_2A0;
    s32 unk_2A4;  // the collision elasticity while unk_2A0 is set
    u8 unk_2A8;
    std::vector<Unk_020ffca8_2AC> unk_2AC;
    std::vector<Unk_020069b8> unk_2B8;
    std::vector<Unk_020ffca8_2AC> unk_2C4;
    u8 unk_2D0[0x2ec - 0x2d0];

    Unk_020ffca8();
    virtual ~Unk_020ffca8();
    void func_020a8828();
    const Unk_020ffca8_Car* func_020a87f4(const Unk_020069b8& name);
    Unk_020a58ac* func_020a876c(const Unk_020069b8& id);
    void func_020a8700(const Unk_020069b8& name, Unk_020738a0_Vec* front, Unk_020738a0_Vec* rear, fx32* frontRadius,
                       fx32* rearRadius);
    void func_020a869c();
    BOOL func_020a863c(int i, Unk_020ffca8_Surface* out);
};

// REVISIT: a stand-in nothing uses (the link leaves it out): the strings of a debug page the ROM no longer has
// code for, in the string pool's order.
static const char* s_debug_strings[] = {
    "  %d   ", "  %s   ", "  Page: %d - %s", "  ", "  %s", "  %d", "                                    ", "*",
    "Side Friction", "Steer Fraction 1", "Steer Fraction 2", "Steer When Slow", "Steer When Fast",
    "Steer Multiplier", "Susp Linear Y", "Susp Linear XZ", "Susp Friction", "Susp Force Roll", "Susp Force Pitch",
    "Steer Brake Friction", "Steer Brake Friction L", "Steer Brake Friction H", "Steer Brake Ramp",
    "Falling RPM friction", "Body Roll Multiplier", "Body Roll Max", "Centre Gravity Z", "Speed Boost Torque",
    "Speed Trap Torque", "Air Brake Factor", "Air Drag Factor", "Air Control Turn", "Air Control Turn Decay",
    "Drift Forward Mult", "Drift Energy Decay", "Powerslide Increment", "Powerslide Decrement", "Num Gears",
    "GearSpeed0", "GearTime0", "GearSpeed1", "GearTime1", "GearSpeed2", "GearTime2", "GearSpeed3", "GearTime3",
    "GearSpeed4", "GearTime4", "GearSpeed5", "GearTime5", "ReverseSpeed", "ReverseTime",
    "SideFriction", "SteerFast", "SteerSlow", "AngularY", "DrivingFriction",
};

// REVISIT: a stand-in nothing calls (the link leaves it out). With a default-constructed std::string in the file,
// mwcc names the copies of string::reserve and string::do_replace in their long form
// (_ZNSt12basic_stringIcSt11char_traitsIcESaIcEE...), and the ROM's insert_node_at calls those (0x02059ca8,
// 0x02055164), not the short-named _ZNSs copies (0x020273a0, 0x02027744). The debug page's code may have had it.
static void Unk_020a863c_string_names() { std::string u; }

// REVISIT: a stand-in nothing calls (the link leaves it out). The ROM's std::map<std::string, ...> lookups inline
// string::pointer_size (const), which needs a function using it compiled before them; the debug page's code may
// have been that.
static int Unk_020a863c_standin(const std::string& s) {
    return s.end() - s.begin();
}

Unk_020ffca8::Unk_020ffca8() : unk_2A0(0), unk_2A4(0), unk_2A8(0) {
    unk_28.frontWheel.x = -1;
    unk_28.frontWheel.y = -1;
    unk_28.frontWheel.z = -1;
    unk_28.rearWheel.x = -1;
    unk_28.rearWheel.y = -1;
    unk_28.rearWheel.z = -1;
    unk_28.frontRadius = 1;
    unk_28.rearRadius = 1;
    unk_174.reserve(8);
    if (data_020f3618->unk_B7 != 0) {
        unk_2A0 = 1;
        unk_2A4 = 205;
    }
    func_020a8828();
}

Unk_020ffca8::~Unk_020ffca8() {
    for (std::vector<Unk_020a58ac*>::iterator it = unk_174.begin(); it != unk_174.end(); ++it) {
        delete *it;
    }
    unk_174.clear();
}

void Unk_020ffca8::func_020a8828() {
    Unk_020ffc58* list = data_020ffc58;
    Unk_02060598_Ptr script = Unk_02060a0c::getInstance()->func_02060598(Unk_02044310("config/vehicles"));
    Unk_02053a78 cars = script->getGlobal("carParams");
    unk_10.reserve(cars.count());
    for (Unk_02053a78 key = cars.first(); key.type != 0; key = cars.next(key)) {
        Unk_02053a78 car = cars.get(key);
        BOOL found = FALSE;
        Unk_020069b8 name(key.toString());
        for (u32 i = 0; i < list->unk_04.size(); i++) {
            if (name == Unk_020069b8(func_02094bdc(list, list->unk_04.at(i).unk_04))) {
                found = TRUE;
                break;
            }
        }
        if (found) {
            Unk_020ffca8_Car c;
            Unk_02053a78 front = car.get("FrontWheel");
            c.frontWheel.x = front.getNumber(0);
            c.frontWheel.y = front.getNumber(1);
            c.frontWheel.z = front.getNumber(2);
            Unk_02053a78 rear = car.get("RearWheel");
            c.rearWheel.x = rear.getNumber(0);
            c.rearWheel.y = rear.getNumber(1);
            c.rearWheel.z = rear.getNumber(2);
            c.frontRadius = car.getNumber("FrontRadius");
            c.rearRadius = car.getNumber("RearRadius");
            c.sideFriction = car.getNumber("SideFriction");
            c.steerEffectSpeedFraction1 = car.getNumber("SteerEffectSpeedFraction1");
            c.steerEffectSpeedFraction2 = car.getNumber("SteerEffectSpeedFraction2");
            c.steerWhenSlow = car.getNumber("SteerWhenSlow");
            c.steerWhenFast = car.getNumber("SteerWhenFast");
            c.steerSpeedMultiplier = car.getNumber("SteerSpeedMultiplier");
            c.suspensionForceLinearY = car.getNumber("SuspensionForceLinearY");
            c.suspensionForceLinearXZ = car.getNumber("SuspensionForceLinearXZ");
            c.suspensionFrictionLinear = car.getNumber("SuspensionFrictionLinear");
            c.suspensionForceRoll = car.getNumber("SuspensionForceRoll");
            c.suspensionForcePitch = car.getNumber("SuspensionForcePitch");
            c.angularFrictionYAir = car.getNumber("AngularFrictionYAir");
            c.angularFrictionYGround = car.getNumber("AngularFrictionYGround");
            c.angularFrictionYHandbrake = car.getNumber("AngularFrictionYHandbrake");
            c.angularFrictionXZAir = car.getNumber("AngularFrictionXZAir");
            c.angularFrictionXZGround = car.getNumber("AngularFrictionXZGround");
            if (unk_2A0 != 0) {
                c.collisionElasticity = unk_2A4;
            } else {
                c.collisionElasticity = car.getNumber("CollisionElasticity");
            }
            c.selfRightingTorque = car.getNumber("SelfRightingTorque");
            c.handbrakeFriction = car.getNumber("HandbrakeFriction");
            c.brakeFriction = car.getNumber("BrakeFriction");
            c.normalDrivingFriction = car.getNumber("NormalDrivingFriction");
            c.wheelTravelPhys = car.getNumber("WheelTravelPhys");
            c.wheelTravelVisualMin = car.getNumber("WheelTravelVisualMin");
            c.wheelTravelVisualMax = car.getNumber("WheelTravelVisualMax");
            c.useSpringSteering = car.getBool("UseSpringSteering");
            c.steerRate = car.getNumber("SteerRate");
            c.steerSpring = car.getNumber("SteerSpring");
            c.steerFriction = car.getNumber("SteerFriction");
            c.steerBrakeFriction = car.getNumber("SteerBrakeFriction");
            c.steerBrakeFrictionLow = car.getNumber("SteerBrakeFrictionLow");
            c.steerBrakeFrictionHigh = car.getNumber("SteerBrakeFrictionHigh");
            c.steerBrakeRamp = car.getNumber("SteerBrakeRamp");
            c.torqueEngineBraking = car.getNumber("TorqueEngineBraking");
            c.rpmMin = car.getNumber("RpmMin");
            c.rpmMax = car.getNumber("RpmMax");
            c.rpmFullEngineBraking = car.getNumber("RpmFullEngineBraking");
            c.rpmAutoUpshift = car.getNumber("RpmAutoUpshift");
            c.fallingRpmFriction = car.getNumber("FallingRpmFriction");
            c.driftForwardMultiplier = car.getNumber("DriftForwardMultiplier");
            c.driftEnergyDecay = car.getNumber("DriftEnergyDecay");
            c.powerSlideIncrement = car.getNumber("PowerSlideIncrement");
            c.powerSlideDecrement = car.getNumber("PowerSlideDecrement");
            Unk_02053a78 gears = car.get("Gears");
            c.numGears = gears.count() - 1;
            for (int i = 1; i < c.numGears + 1; i++) {
                Unk_02053a78 gear = gears.get(i);
                fx32 speed = FX_Div(gear.getNumber(0), 0x23cb);
                c.gearSpeed[i - 1] = speed;
                c.gearTime[i - 1] = gear.getNumber(1);
            }
            Unk_02053a78 reverse = gears.get(0);
            c.reverseSpeed = FX_Div(reverse.getNumber(0), 0x23cb);
            c.reverseTime = reverse.getNumber(1);
            c.gearUpShiftDelay = car.getNumber("GearUpShiftDelay");
            c.slipstreamBoost = car.getNumber("SlipstreamBoost");
            Unk_02053a78 chassisFront = car.get("ChassisExtentRightFront");
            c.chassisExtentRightFront.x = chassisFront.getNumber(0);
            c.chassisExtentRightFront.y = chassisFront.getNumber(1);
            c.chassisExtentRightFront.z = chassisFront.getNumber(2);
            Unk_02053a78 chassisRear = car.get("ChassisExtentRightRear");
            c.chassisExtentRightRear.x = chassisRear.getNumber(0);
            c.chassisExtentRightRear.y = chassisRear.getNumber(1);
            c.chassisExtentRightRear.z = chassisRear.getNumber(2);
            c.bodyRollMultiplier = car.getNumber("BodyRollMultiplier");
            c.bodyRollMax = car.getNumber("BodyRollMax");
            c.centreOfGravityInZ = car.getNumber("CentreOfGravityInZ");
            c.speedBoostTorque = car.getNumber("SpeedBoostTorque");
            c.speedTrapTorque = car.getNumber("SpeedTrapTorque");
            c.airBrakeFactor = car.getNumber("AirBrakeFactor");
            c.airDragFactor = car.getNumber("AirDragFactor");
            c.airTurnFactor = car.getNumber("AirTurnFactor");
            c.airTurnDecay = car.getNumber("AirTurnDecay");
            unk_10.push_back(c);
            unk_1C.push_back(name);
            unk_04[name] = unk_10.size() - 1;
        }
    }

    Unk_02053a78 surfaceTable = script->getGlobal("surfaceParams");
    std::map<std::string, Unk_020ffca8_SurfaceType> surfaces;
    surfaces["Tarmac"] = SURFACE_TARMAC;
    surfaces["Grass"] = SURFACE_GRASS;
    surfaces["Gravel"] = SURFACE_GRAVEL;
    surfaces["Sand"] = SURFACE_SAND;
    surfaces["Rumble"] = SURFACE_RUMBLE;
    surfaces["Dirt"] = SURFACE_DIRT;
    surfaces["Wood"] = SURFACE_WOOD;
    for (Unk_02053a78 key = surfaceTable.first(); !key.isNilType(); key = surfaceTable.next(key)) {
        Unk_02053a78 v = surfaceTable.get(key);
        std::map<std::string, Unk_020ffca8_SurfaceType>::iterator it = surfaces.find(std::string(key.toString()));
        if (it != surfaces.end()) {
            int i = it->second;
            unk_180[i].sideFriction = v.getNumber("SideFriction");
            unk_180[i].steerWhenFast = v.getNumber("SteerWhenFast");
            unk_180[i].steerWhenSlow = v.getNumber("SteerWhenSlow");
            unk_180[i].angularFrictionYGround = v.getNumber("AngularFrictionYGround");
            unk_180[i].normalDrivingFriction = v.getNumber("NormalDrivingFriction");
            unk_180[i].sideFriction = v.getNumber("SideFriction");
            unk_180[i].unk_14 = 1;
        }
    }
}

const Unk_020ffca8_Car* Unk_020ffca8::func_020a87f4(const Unk_020069b8& name) {
    std::map<Unk_020069b8, int>::iterator it = unk_04.find(name);
    if (it != unk_04.end()) {
        return &unk_10[it->second];
    }
    return &unk_28;
}

Unk_020a58ac* Unk_020ffca8::func_020a876c(const Unk_020069b8& id) {
    unk_174.push_back(new Unk_020a58ac(id));
    return unk_174.back();
}

void Unk_020ffca8::func_020a8700(const Unk_020069b8& name, Unk_020738a0_Vec* front, Unk_020738a0_Vec* rear,
                                 fx32* frontRadius, fx32* rearRadius) {
    const Unk_020ffca8_Car* c = func_020a87f4(name);
    if (c != &unk_28) {
        *front = c->frontWheel;
        *rear = c->rearWheel;
        *frontRadius = c->frontRadius;
        *rearRadius = c->rearRadius;
    }
}

#include <nitro/code32.h>
void Unk_020ffca8::func_020a869c() {
    for (std::vector<Unk_020a58ac*>::iterator it = unk_174.begin(); it != unk_174.end(); ++it) {
        if ((*it)->unk_315 != 0 && unk_2A8 == 0) {
            (*it)->func_020a5320();
        }
    }
}
#include <nitro/codereset.h>

BOOL Unk_020ffca8::func_020a863c(int i, Unk_020ffca8_Surface* out) {
    if (i == -1) {
        return FALSE;
    }
    *out = unk_180[i];
    return out->unk_14;
}
