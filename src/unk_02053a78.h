// LuaRef: a Lua value held in the registry (luaL_ref on creation and assignment, luaL_unref on destruction).
// src/unk_02070014.cpp has its functions; each is named by the Lua calls it makes. Numbers are ints: the game's Lua
// has lua_Number int (LUA_NUMBER, src/vendor/lua/tm_prefix.h).
#ifndef UNK_02053A78_H
#define UNK_02053A78_H

#include <nitro/types.h>

struct lua_State;

// EVIDENCE: three numbers in a row: getVec3 (0x020704ec) reads elements 1, 2 and 3 of a table into it, and its only
//   callers (overlay 2, 0x0211f48c..0x0211f564, src/unk_ov002_0211f2e4.cpp) store it as the camera vectors
//   "BumperCamPos"/"BumperCamTarget"/"BonnetCamPos"/"BonnetCamTarget" of "config/cameras". Was Unk_020704ec_Result.
struct LuaVec3 {
    int x;   // EVIDENCE: table element 1 (getNumber(0)). Was unk_00.
    int y;   // EVIDENCE: table element 2 (getNumber(1)). Was unk_04.
    int z;   // EVIDENCE: table element 3 (getNumber(2)). Was unk_08.
    LuaVec3(int x_, int y_, int z_) : x(x_), y(y_), z(z_) {}
};

// EVIDENCE: a reference to a Lua value kept in the Lua registry. The constructor (0x02070640) and operator=
//   (0x020705dc) store luaL_ref(L, LUA_REGISTRYINDEX) in `ref`, the destructor (0x02070628) calls
//   luaL_unref(L, LUA_REGISTRYINDEX, ref) (liblua's, linked from src/vendor/lua and matched byte for byte), and every
//   other method is one Lua API call on that value (src/unk_02070014.cpp); 0x02006834 reads the "carParams" table of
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
    LuaVec3 getVec3();   // EVIDENCE: getNumber(0), (1), (2) into a LuaVec3 (camera position vectors). Was func_020704ec.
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
    // REVISIT: a stand-in name. An inline test returning bool: src/unk_020a863c.cpp's surface loop needs it (written
    // out, or returning BOOL, the compiler reads type once where the ROM reads it twice).
    bool isNilType() const { return type == 0; }
};

#endif
