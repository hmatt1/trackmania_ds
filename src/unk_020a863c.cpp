// 0x020a863c..0x020aa35c (.text), 0x020e20c0..0x020e2990 (.data), 0x020ffca8 (.bss): one translation unit, Thumb
// except updateCars.
//
// VehicleConfig (vehicleConfig, created by src/unk_02091efc.cpp): the vehicles' settings. loadParams reads the
// script "config/vehicles": its "carParams" table holds one table of numbers per vehicle (keyed by the vehicle's
// name, kept only for the names raceSetup lists), its "surfaceParams" table one table per surface ("Tarmac",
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
struct RaceSetupPlayer {
    s32 kind;  // See src/unk_02093890.cpp. Was unk_00.
    s32 environment;  // See src/unk_02093890.cpp. Was unk_04.
    s32 carModel;  // See src/unk_02093890.cpp. Was unk_08.
    s32 ghostIndex;  // See src/unk_02093890.cpp. Was unk_0C.
};

struct RaceSetup {
    u8 unk_00[4];
    std::vector<RaceSetupPlayer> players;  // See src/unk_02093890.cpp. Was unk_04.
};

extern "C" {
extern RaceSetup* raceSetup;
const char* raceSetupGetEnvironmentName(RaceSetup* self, s32 environment);
}

// src/unk_020a58ac.h's object (0x3fc bytes); only what this file uses (that header's FxVec3 differs from
// this file's).
struct CarPhysics {
    u8 unk_000[0x315];
    u8 active;  // See src/unk_020a58ac.h. Was unk_315.
    u8 unk_316[0x3fc - 0x316];

    CarPhysics(const Unk_020069b8& id);
    ~CarPhysics();
    void update();
};

// ---- VehicleConfig ----

struct FxVec3 : VecFx32 {
    FxVec3() {}
    FxVec3(const FxVec3& other) {
        x = other.x;
        y = other.y;
        z = other.z;
    }
};

#include "unk_020ffca8_car.h"

// REVISIT: only the destructor of these two vectors is in the file; the element type is not known.
struct Unk_020ffca8_2AC {
    u32 unk_00;
};

// SurfaceType (the indices of surfaceParams the surface names map to) is in src/unk_020ffca8_car.h.

// EVIDENCE: holds what the script "config/vehicles" gives (its "carParams" and "surfaceParams" tables, read by
//   loadParams) and makes the per-vehicle objects (createCar). Singleton vehicleConfig, created by
//   src/unk_02091efc.cpp. Was Unk_020ffca8.
struct VehicleConfig {
    std::map<Unk_020069b8, int> carIndices;  // EVIDENCE: name -> index in carParams (loadParams). Was unk_04.
    std::vector<CarParams> carParams;        // EVIDENCE: one per "carParams" entry kept. Was unk_10.
    std::vector<Unk_020069b8> carNames;      // EVIDENCE: the "carParams" keys kept, in order. Was unk_1C.
    CarParams defaultCarParams;              // EVIDENCE: getCarParams' answer for an unknown name. Was unk_28.
    std::vector<CarPhysics*> cars;         // EVIDENCE: createCar's objects; updateCars walks it. Was unk_174.
    SurfaceParams surfaceParams[12];         // EVIDENCE: "surfaceParams" by SurfaceType. Was unk_180.
    u8 overrideElasticity;   // EVIDENCE: set in a network race (networkGame->inNetworkGame). Was unk_2A0.
    s32 elasticityOverride;  // EVIDENCE: every car's CollisionElasticity then (205). Was unk_2A4.
    u8 unk_2A8;  // NOTE: while set, updateCars updates no car; nothing in this unit sets it.
    std::vector<Unk_020ffca8_2AC> unk_2AC;
    std::vector<Unk_020069b8> unk_2B8;
    std::vector<Unk_020ffca8_2AC> unk_2C4;
    u8 unk_2D0[0x2ec - 0x2d0];

    VehicleConfig();
    virtual ~VehicleConfig();
    void loadParams();
    const CarParams* getCarParams(const Unk_020069b8& name);
    CarPhysics* createCar(const Unk_020069b8& id);
    void getWheels(const Unk_020069b8& name, FxVec3* front, FxVec3* rear, fx32* frontRadius,
                   fx32* rearRadius);
    void updateCars();
    BOOL getSurfaceParams(int surfaceParamIndex, SurfaceParams* out);
};

// EVIDENCE: the one VehicleConfig (src/unk_02091efc.cpp news it once and deletes it); every caller of
//   getCarParams/getWheels/createCar/updateCars goes through it. Was data_020ffca8.
extern "C" {
VehicleConfig* vehicleConfig;
}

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

VehicleConfig::VehicleConfig() : overrideElasticity(0), elasticityOverride(0), unk_2A8(0) {
    defaultCarParams.frontWheel.x = -1;
    defaultCarParams.frontWheel.y = -1;
    defaultCarParams.frontWheel.z = -1;
    defaultCarParams.rearWheel.x = -1;
    defaultCarParams.rearWheel.y = -1;
    defaultCarParams.rearWheel.z = -1;
    defaultCarParams.frontRadius = 1;
    defaultCarParams.rearRadius = 1;
    cars.reserve(8);
    if (networkGame->inNetworkGame != 0) {
        overrideElasticity = 1;
        elasticityOverride = 205;
    }
    loadParams();
}

VehicleConfig::~VehicleConfig() {
    for (std::vector<CarPhysics*>::iterator it = cars.begin(); it != cars.end(); ++it) {
        delete *it;
    }
    cars.clear();
}

// EVIDENCE: reads "config/vehicles": globals "carParams" and "surfaceParams". Was func_020a8828.
void VehicleConfig::loadParams() {
    RaceSetup* list = raceSetup;
    LuaScriptPtr script = ScriptLoader::getInstance()->load(ScriptName("config/vehicles"));
    LuaRef carTable = script->getGlobal("carParams");
    carParams.reserve(carTable.count());
    for (LuaRef key = carTable.first(); key.type != 0; key = carTable.next(key)) {
        LuaRef car = carTable.get(key);
        BOOL found = FALSE;
        Unk_020069b8 name(key.toString());
        for (u32 i = 0; i < list->players.size(); i++) {
            if (name == Unk_020069b8(raceSetupGetEnvironmentName(list, list->players.at(i).environment))) {
                found = TRUE;
                break;
            }
        }
        if (found) {
            CarParams params;
            LuaRef front = car.get("FrontWheel");
            params.frontWheel.x = front.getNumber(0);
            params.frontWheel.y = front.getNumber(1);
            params.frontWheel.z = front.getNumber(2);
            LuaRef rear = car.get("RearWheel");
            params.rearWheel.x = rear.getNumber(0);
            params.rearWheel.y = rear.getNumber(1);
            params.rearWheel.z = rear.getNumber(2);
            params.frontRadius = car.getNumber("FrontRadius");
            params.rearRadius = car.getNumber("RearRadius");
            params.sideFriction = car.getNumber("SideFriction");
            params.steerEffectSpeedFraction1 = car.getNumber("SteerEffectSpeedFraction1");
            params.steerEffectSpeedFraction2 = car.getNumber("SteerEffectSpeedFraction2");
            params.steerWhenSlow = car.getNumber("SteerWhenSlow");
            params.steerWhenFast = car.getNumber("SteerWhenFast");
            params.steerSpeedMultiplier = car.getNumber("SteerSpeedMultiplier");
            params.suspensionForceLinearY = car.getNumber("SuspensionForceLinearY");
            params.suspensionForceLinearXZ = car.getNumber("SuspensionForceLinearXZ");
            params.suspensionFrictionLinear = car.getNumber("SuspensionFrictionLinear");
            params.suspensionForceRoll = car.getNumber("SuspensionForceRoll");
            params.suspensionForcePitch = car.getNumber("SuspensionForcePitch");
            params.angularFrictionYAir = car.getNumber("AngularFrictionYAir");
            params.angularFrictionYGround = car.getNumber("AngularFrictionYGround");
            params.angularFrictionYHandbrake = car.getNumber("AngularFrictionYHandbrake");
            params.angularFrictionXZAir = car.getNumber("AngularFrictionXZAir");
            params.angularFrictionXZGround = car.getNumber("AngularFrictionXZGround");
            if (overrideElasticity != 0) {
                params.collisionElasticity = elasticityOverride;
            } else {
                params.collisionElasticity = car.getNumber("CollisionElasticity");
            }
            params.selfRightingTorque = car.getNumber("SelfRightingTorque");
            params.handbrakeFriction = car.getNumber("HandbrakeFriction");
            params.brakeFriction = car.getNumber("BrakeFriction");
            params.normalDrivingFriction = car.getNumber("NormalDrivingFriction");
            params.wheelTravelPhys = car.getNumber("WheelTravelPhys");
            params.wheelTravelVisualMin = car.getNumber("WheelTravelVisualMin");
            params.wheelTravelVisualMax = car.getNumber("WheelTravelVisualMax");
            params.useSpringSteering = car.getBool("UseSpringSteering");
            params.steerRate = car.getNumber("SteerRate");
            params.steerSpring = car.getNumber("SteerSpring");
            params.steerFriction = car.getNumber("SteerFriction");
            params.steerBrakeFriction = car.getNumber("SteerBrakeFriction");
            params.steerBrakeFrictionLow = car.getNumber("SteerBrakeFrictionLow");
            params.steerBrakeFrictionHigh = car.getNumber("SteerBrakeFrictionHigh");
            params.steerBrakeRamp = car.getNumber("SteerBrakeRamp");
            params.torqueEngineBraking = car.getNumber("TorqueEngineBraking");
            params.rpmMin = car.getNumber("RpmMin");
            params.rpmMax = car.getNumber("RpmMax");
            params.rpmFullEngineBraking = car.getNumber("RpmFullEngineBraking");
            params.rpmAutoUpshift = car.getNumber("RpmAutoUpshift");
            params.fallingRpmFriction = car.getNumber("FallingRpmFriction");
            params.driftForwardMultiplier = car.getNumber("DriftForwardMultiplier");
            params.driftEnergyDecay = car.getNumber("DriftEnergyDecay");
            params.powerSlideIncrement = car.getNumber("PowerSlideIncrement");
            params.powerSlideDecrement = car.getNumber("PowerSlideDecrement");
            LuaRef gears = car.get("Gears");
            params.numGears = gears.count() - 1;
            for (int i = 1; i < params.numGears + 1; i++) {
                LuaRef gear = gears.get(i);
                fx32 speed = FX_Div(gear.getNumber(0), 0x23cb);
                params.gearSpeed[i - 1] = speed;
                params.gearTime[i - 1] = gear.getNumber(1);
            }
            LuaRef reverse = gears.get(0);
            params.reverseSpeed = FX_Div(reverse.getNumber(0), 0x23cb);
            params.reverseTime = reverse.getNumber(1);
            params.gearUpShiftDelay = car.getNumber("GearUpShiftDelay");
            params.slipstreamBoost = car.getNumber("SlipstreamBoost");
            LuaRef chassisFront = car.get("ChassisExtentRightFront");
            params.chassisExtentRightFront.x = chassisFront.getNumber(0);
            params.chassisExtentRightFront.y = chassisFront.getNumber(1);
            params.chassisExtentRightFront.z = chassisFront.getNumber(2);
            LuaRef chassisRear = car.get("ChassisExtentRightRear");
            params.chassisExtentRightRear.x = chassisRear.getNumber(0);
            params.chassisExtentRightRear.y = chassisRear.getNumber(1);
            params.chassisExtentRightRear.z = chassisRear.getNumber(2);
            params.bodyRollMultiplier = car.getNumber("BodyRollMultiplier");
            params.bodyRollMax = car.getNumber("BodyRollMax");
            params.centreOfGravityInZ = car.getNumber("CentreOfGravityInZ");
            params.speedBoostTorque = car.getNumber("SpeedBoostTorque");
            params.speedTrapTorque = car.getNumber("SpeedTrapTorque");
            params.airBrakeFactor = car.getNumber("AirBrakeFactor");
            params.airDragFactor = car.getNumber("AirDragFactor");
            params.airTurnFactor = car.getNumber("AirTurnFactor");
            params.airTurnDecay = car.getNumber("AirTurnDecay");
            carParams.push_back(params);
            carNames.push_back(name);
            carIndices[name] = carParams.size() - 1;
        }
    }

    LuaRef surfaceTable = script->getGlobal("surfaceParams");
    std::map<std::string, SurfaceType> surfaces;
    surfaces["Tarmac"] = SURFACE_TARMAC;
    surfaces["Grass"] = SURFACE_GRASS;
    surfaces["Gravel"] = SURFACE_GRAVEL;
    surfaces["Sand"] = SURFACE_SAND;
    surfaces["Rumble"] = SURFACE_RUMBLE;
    surfaces["Dirt"] = SURFACE_DIRT;
    surfaces["Wood"] = SURFACE_WOOD;
    for (LuaRef key = surfaceTable.first(); !key.isNilType(); key = surfaceTable.next(key)) {
        LuaRef surface = surfaceTable.get(key);
        std::map<std::string, SurfaceType>::iterator it = surfaces.find(std::string(key.toString()));
        if (it != surfaces.end()) {
            int i = it->second;
            surfaceParams[i].sideFriction = surface.getNumber("SideFriction");
            surfaceParams[i].steerWhenFast = surface.getNumber("SteerWhenFast");
            surfaceParams[i].steerWhenSlow = surface.getNumber("SteerWhenSlow");
            surfaceParams[i].angularFrictionYGround = surface.getNumber("AngularFrictionYGround");
            surfaceParams[i].normalDrivingFriction = surface.getNumber("NormalDrivingFriction");
            surfaceParams[i].sideFriction = surface.getNumber("SideFriction");
            surfaceParams[i].loaded = 1;
        }
    }
}

// EVIDENCE: returns the CarParams loaded for a vehicle name (defaultCarParams if none); callers 0x020a2238 copy
//   it into the car, car audio (ov002 0x02116a2c) its gears. Was func_020a87f4.
const CarParams* VehicleConfig::getCarParams(const Unk_020069b8& name) {
    std::map<Unk_020069b8, int>::iterator it = carIndices.find(name);
    if (it != carIndices.end()) {
        return &carParams[it->second];
    }
    return &defaultCarParams;
}

// EVIDENCE: news the per-vehicle object (src/unk_020a58ac.h) for an id, keeps it in cars; called by overlay 2's
//   driving player (src/unk_ov002_02111758.cpp). Was func_020a876c.
//   Workbench sessions 20261123-000950, 20261210-141258/141300: called once per race load, from LocalPlayer::load
//   (f2610, f5112), and calls CarPhysics's constructor.
CarPhysics* VehicleConfig::createCar(const Unk_020069b8& id) {
    cars.push_back(new CarPhysics(id));
    return cars.back();
}

// EVIDENCE: copies out the vehicle's FrontWheel, RearWheel, FrontRadius, RearRadius (left alone for an unknown
//   name); callers: overlay 2's ghost and network players. Was func_020a8700.
void VehicleConfig::getWheels(const Unk_020069b8& name, FxVec3* front, FxVec3* rear,
                              fx32* frontRadius, fx32* rearRadius) {
    const CarParams* carParams = getCarParams(name);
    if (carParams != &defaultCarParams) {
        *front = carParams->frontWheel;
        *rear = carParams->rearWheel;
        *frontRadius = carParams->frontRadius;
        *rearRadius = carParams->rearRadius;
    }
}

#include <nitro/code32.h>
// EVIDENCE: calls each car's CarPhysics::update (func_020a5320, its once-a-frame step, src/unk_020a58ac.h); called once per race frame
//   from updateRace (src/unk_01fffa74.cpp). Was func_020a869c.
//   Workbench session 20261123-000950: called only from updateRace, 3444 times over frames 2717..6197 of a race
//   (once a frame), calling CarPhysics::update.
void VehicleConfig::updateCars() {
    for (std::vector<CarPhysics*>::iterator it = cars.begin(); it != cars.end(); ++it) {
        if ((*it)->active != 0 && unk_2A8 == 0) {
            (*it)->update();
        }
    }
}
#include <nitro/codereset.h>

// EVIDENCE: copies surfaceParams[surfaceParamIndex] out, returns whether the script had that surface; used by the car code
//   (src/unk_020a58ac.cpp) to scale its friction/steer numbers. Was func_020a863c.
BOOL VehicleConfig::getSurfaceParams(int surfaceParamIndex, SurfaceParams* out) {
    if (surfaceParamIndex == -1) {
        return FALSE;
    }
    *out = surfaceParams[surfaceParamIndex];
    return out->loaded;
}
