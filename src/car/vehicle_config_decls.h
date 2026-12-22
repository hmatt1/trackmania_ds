// The vehicle configuration's global (vehicleConfig, src/car/vehicle_config.cpp). Light: the class is only named here
// (src/car/vehicle_config.h has VehicleConfig, and includes this file; src/overlay2/ov002_player_car.cpp has its own
// partial VehicleConfig and includes only this one).
#ifndef VEHICLE_CONFIG_DECLS_H
#define VEHICLE_CONFIG_DECLS_H

struct VehicleConfig;

extern "C" {
extern VehicleConfig* vehicleConfig;
}

#endif
