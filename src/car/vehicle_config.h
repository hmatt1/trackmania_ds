// VehicleConfig (vehicleConfig, 0x2ec bytes, created by src/core/in_game_mode.cpp): the vehicles' settings.
// src/car/vehicle_config.cpp has its functions and says what it is. Reads name_table.h (VehicleNameId) and
// car_params.h, which reads fx_vec3.h: a file whose FxVec3 code is ARM includes this one where it includes fx_vec3.h.
#ifndef VEHICLE_CONFIG_H
#define VEHICLE_CONFIG_H

#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include <vector>
#include <map>

#include "name_table.h"
#include "car_params.h"

struct CarPhysics;

// REVISIT: only the destructor of these two vectors is in the file; the element type is not known.
struct VehicleConfigEntry {
    u32 unk_00;
};

// EVIDENCE: holds what the script "config/vehicles" gives (its "carParams" and "surfaceParams" tables, read by
//   loadParams) and makes the per-vehicle objects (createCar). Singleton vehicleConfig, created by
//   src/core/in_game_mode.cpp. Was Unk_020ffca8.
struct VehicleConfig {
    std::map<VehicleNameId, int> carIndices;  // EVIDENCE: name -> index in carParams (loadParams). Was unk_04.
    std::vector<CarParams> carParams;        // EVIDENCE: one per "carParams" entry kept. Was unk_10.
    std::vector<VehicleNameId> carNames;      // EVIDENCE: the "carParams" keys kept, in order. Was unk_1C.
    CarParams defaultCarParams;              // EVIDENCE: getCarParams' answer for an unknown name. Was unk_28.
    std::vector<CarPhysics*> cars;         // EVIDENCE: createCar's objects; updateCars walks it. Was unk_174.
    SurfaceParams surfaceParams[12];         // EVIDENCE: "surfaceParams" by SurfaceType. Was unk_180.
    u8 overrideElasticity;   // EVIDENCE: set in a network race (networkGame->inNetworkGame). Was unk_2A0.
    s32 elasticityOverride;  // EVIDENCE: every car's CollisionElasticity then (205). Was unk_2A4.
    u8 unk_2A8;  // NOTE: while set, updateCars updates no car; nothing in this unit sets it.
    std::vector<VehicleConfigEntry> unk_2AC;
    std::vector<VehicleNameId> unk_2B8;
    std::vector<VehicleConfigEntry> unk_2C4;
    u8 unk_2D0[0x2ec - 0x2d0];

    VehicleConfig();
    virtual ~VehicleConfig();
    void loadParams();
    const CarParams* getCarParams(const VehicleNameId& name);
    CarPhysics* createCar(const VehicleNameId& id);
    void getWheels(const VehicleNameId& name, FxVec3* front, FxVec3* rear, fx32* frontRadius,
                   fx32* rearRadius);
    void updateCars();
    BOOL getSurfaceParams(int surface, SurfaceParams* out);
};

#include "vehicle_config_decls.h"

#endif
