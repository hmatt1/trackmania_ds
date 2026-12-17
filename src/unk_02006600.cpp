// 0x02006600..0x02006dfc (.text), 0x020db71c..0x020db760 (.data), 0x020e54cc (.bss): one translation unit.
//
// Most of its code is copies of inline functions and std::vector templates (CodeWarrior binding 13, "multidef"):
// the linker keeps the first copy in link order, so the rest of the game calls these. Its classes are the ones of
// src/unk_020069b8.h (the table, its element and the handle, as instances of the templates there) and
// src/unk_02053a78.h, and the compiler's own choice of what to inline and what to emit out of line gives the ROM's
// functions, in the ROM's order, once the linker has removed the ones nothing refers to (the C2/D2 copies,
// LuaScriptPtr's destructor, ~Unk_02006a40, ~__vec_deleter<Elem>).
// Flags: manifest.toml's cflags (-O4,p -thumb -inline on,auto -str pool).
#include <nitro/types.h>

// Placement new (0x02006a80) and Unk_02006a40_Elem::addRef (0x02006768) are ARM code in the ROM: their
// definitions were read in ARM mode.
#include <nitro/code32.h>
#include <new>
#include <nitro/codereset.h>

#include <vector>

#include "unk_020069b8.h"
#include "unk_02053a78.h"
#include "unk_02060598.h"

#include "unk_02060a0c.h"

// EVIDENCE: loadVehicles keeps the keys of "carParams" ("config/vehicles"), loadTracks those of "tracks"
//   ("config/tracks"); the constructor runs both. One instance, vehicleAndTrackNames (src/unk_02092e38.cpp).
//   Was Unk_02006914.
struct VehicleAndTrackNames {
    std::vector<Unk_020069b8> vehicles;
    std::vector<Unk_020069b8> tracks;

    VehicleAndTrackNames();
    ~VehicleAndTrackNames();
    void loadVehicles();
    void loadTracks();
};

// The object has the functions in the reverse of this order: loadTracks (0x02006600), loadVehicles (0x02006834),
// ~VehicleAndTrackNames (0x02006900), VehicleAndTrackNames (0x02006914), each followed by the copies it first needs.
VehicleAndTrackNames::VehicleAndTrackNames() {
    loadVehicles();
    loadTracks();
}

VehicleAndTrackNames::~VehicleAndTrackNames() {
}

void VehicleAndTrackNames::loadVehicles() {
    LuaScriptPtr obj = ScriptLoader::getInstance()->load(Unk_02044310("config/vehicles"));
    LuaRef table = obj.ptr->getGlobal("carParams");
    LuaRef key = table.first();
    while (key.type != 0) {
        vehicles.push_back(Unk_020069b8(key.toString()));
        key = table.next(key);
    }
}

void VehicleAndTrackNames::loadTracks() {
    LuaScriptPtr obj = ScriptLoader::getInstance()->load(Unk_02044310("config/tracks"));
    LuaRef table = obj.ptr->getGlobal("tracks");
    LuaRef key = table.first();
    while (key.type != 0) {
        tracks.push_back(Unk_020069b8(key.toString()));
        key = table.next(key);
    }
}
