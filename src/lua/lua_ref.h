// LuaRef: a Lua value held in the registry (luaL_ref on creation and assignment, luaL_unref on destruction).
// src/lua/lua_ref.cpp has its functions; each is named by the Lua calls it makes. Numbers are ints: the game's Lua
// has lua_Number int (LUA_NUMBER, src/vendor/lua/tm_prefix.h).
#ifndef UNK_02053A78_H
#define UNK_02053A78_H

#include <nitro/types.h>

#include "fx_vec3.h"

struct lua_State;

// EVIDENCE: a reference to a Lua value kept in the Lua registry. The constructor (0x02070640) and operator=
//   (0x020705dc) store luaL_ref(L, LUA_REGISTRYINDEX) in `ref`, the destructor (0x02070628) calls
//   luaL_unref(L, LUA_REGISTRYINDEX, ref) (liblua's, linked from src/vendor/lua and matched byte for byte), and every
//   other method is one Lua API call on that value (src/lua/lua_ref.cpp); 0x02006834 reads the "carParams" table of
//   "config/vehicles" with it. Was Unk_02053a78.
struct LuaRef {
    u32 type;   // topType(): 0 nil, 1 boolean, 2 number, 3 string, 4 table, 5 function, 6 anything else
    lua_State* L;
    s32 ref;

    LuaRef(lua_State* L_, int index);
    ~LuaRef();
    LuaRef& operator=(const LuaRef& rhs);
    BOOL isNil();
    const char* toString();                     // lua_tostring
    // EVIDENCE: getNumber(0), (1), (2), the table's elements 1, 2 and 3, into the game's vector (FxVec3; this header had
    //   its own three-int class, LuaVec3, which builds the same); its only callers (overlay 2, 0x0211f48c..0x0211f564,
    //   src/overlay2/ov002_sound_source_handler.cpp) store it as the camera vectors "BumperCamPos"/"BumperCamTarget"/"BonnetCamPos"/
    //   "BonnetCamTarget" of "config/cameras". Was func_020704ec.
    FxVec3 getVec3();
    int count();
    BOOL inRange(u32 index);
    BOOL has(const char* key);
    u32 getType(int index);
    LuaRef get(const LuaRef& key);
    int getNumber(int index);
    int getNumber(const char* key);
    const char* getString(int index);
    const char* getString(const char* key);
    bool getBool(const char* key);
    LuaRef get(int index);
    LuaRef get(const char* key);
    LuaRef first();                       // lua_pushnil + lua_next: the first key of the table
    LuaRef next(const LuaRef& key); // lua_next: the key after key
    u32 topType();
    // REVISIT: a stand-in name. An inline test returning bool: src/car/vehicle_config.cpp's surface loop needs it (written
    // out, or returning BOOL, the compiler reads type once where the ROM reads it twice).
    bool isNilType() const { return type == 0; }
};

#endif
