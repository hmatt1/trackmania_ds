// 0x02070014..0x02070678 (.text): one translation unit, Thumb.
//
// LuaRef holds a Lua value in the registry (luaL_ref; luaL_unref when destroyed). Every function here is built
// on the Lua API, and the names say which calls they make (src/lua/lua_ref.h). The object has the functions in the
// reverse of their order here.
#include <nitro/types.h>

#define LUA_NUMBER int  // the game's Lua: lua_Number is an int (src/vendor/lua/tm_prefix.h)
extern "C" {
#include "vendor/lua/include/lua.h"
#include "vendor/lua/include/lauxlib.h"
}

#include "lua_ref.h"

LuaRef::LuaRef(lua_State* L_, int index) {
    type = 6;
    this->L = L_;
    ref = -1;
    if (index >= 0) {
        index++;
    }
    lua_pushvalue(this->L, index);
    type = topType();
    ref = luaL_ref(this->L, LUA_REGISTRYINDEX);
}

LuaRef::~LuaRef() {
    luaL_unref(L, LUA_REGISTRYINDEX, ref);
}

LuaRef& LuaRef::operator=(const LuaRef& rhs) {
    L = rhs.L;
    type = rhs.type;
    lua_rawgeti(rhs.L, LUA_REGISTRYINDEX, rhs.ref);
    lua_pushvalue(L, -1);
    type = topType();
    ref = luaL_ref(L, LUA_REGISTRYINDEX);
    lua_settop(rhs.L, -2);
    return *this;
}

BOOL LuaRef::isNil() {
    return type == 0;
}

const char* LuaRef::toString() {
    lua_rawgeti(L, LUA_REGISTRYINDEX, ref);
    const char* str = lua_tostring(L, -1);
    lua_settop(L, -2);
    return str;
}

// EVIDENCE: elements 1..3 of the table as numbers; overlay 2 reads "BumperCamPos"/"BonnetCamTarget"/... of
//   "config/cameras" with it (src/overlay2/ov002_sound_source_handler.cpp). Was func_020704ec.
FxVec3 LuaRef::getVec3() {
    return FxVec3(getNumber(0), getNumber(1), getNumber(2));
}

int LuaRef::count() {
    lua_rawgeti(L, LUA_REGISTRYINDEX, ref);
    int n = luaL_getn(L, -1);
    if (n == 0) {
        lua_pushnil(L);
        while (lua_next(L, -2) != 0) {
            n++;
            lua_settop(L, -2);
        }
    }
    lua_settop(L, -2);
    return n;
}

BOOL LuaRef::inRange(u32 index) {
    lua_rawgeti(L, LUA_REGISTRYINDEX, ref);
    u32 n = luaL_getn(L, -1);
    if (n == 0) {
        lua_pushnil(L);
        while (lua_next(L, -2) != 0) {
            n++;
            lua_settop(L, -2);
        }
    }
    lua_settop(L, -2);
    return index < n;
}

BOOL LuaRef::has(const char* key) {
    return get(key).type != 0;
}

u32 LuaRef::getType(int index) {
    lua_rawgeti(L, LUA_REGISTRYINDEX, ref);
    lua_rawgeti(L, -1, index + 1);
    u32 type = topType();
    lua_settop(L, -3);
    return type;
}

LuaRef LuaRef::get(const LuaRef& key) {
    lua_rawgeti(L, LUA_REGISTRYINDEX, ref);
    lua_rawgeti(key.L, LUA_REGISTRYINDEX, key.ref);
    lua_gettable(L, -2);
    LuaRef result(L, -1);
    lua_settop(L, -3);
    return result;
}

lua_Number LuaRef::getNumber(int index) {
    lua_rawgeti(L, LUA_REGISTRYINDEX, ref);
    lua_rawgeti(L, -1, index + 1);
    topType();
    lua_Number n = lua_tonumber(L, -1);
    lua_settop(L, -3);
    return n;
}

lua_Number LuaRef::getNumber(const char* key) {
    lua_rawgeti(L, LUA_REGISTRYINDEX, ref);
    lua_pushstring(L, key);
    lua_gettable(L, -2);
    topType();
    lua_Number n = lua_tonumber(L, -1);
    lua_settop(L, -3);
    return n;
}

const char* LuaRef::getString(int index) {
    lua_rawgeti(L, LUA_REGISTRYINDEX, ref);
    lua_rawgeti(L, -1, index + 1);
    topType();
    const char* str = lua_tostring(L, -1);
    lua_settop(L, -3);
    return str;
}

const char* LuaRef::getString(const char* key) {
    lua_rawgeti(L, LUA_REGISTRYINDEX, ref);
    lua_pushstring(L, key);
    lua_gettable(L, -2);
    topType();
    const char* str = lua_tostring(L, -1);
    lua_settop(L, -3);
    return str;
}

bool LuaRef::getBool(const char* key) {
    lua_rawgeti(L, LUA_REGISTRYINDEX, ref);
    lua_pushstring(L, key);
    lua_gettable(L, -2);
    topType();
    bool value = lua_toboolean(L, -1) != 0;
    lua_settop(L, -3);
    return value;
}

LuaRef LuaRef::get(int index) {
    lua_rawgeti(L, LUA_REGISTRYINDEX, ref);
    lua_rawgeti(L, -1, index + 1);
    LuaRef result(L, -1);
    lua_settop(L, -3);
    return result;
}

LuaRef LuaRef::get(const char* key) {
    lua_rawgeti(L, LUA_REGISTRYINDEX, ref);
    lua_pushstring(L, key);
    lua_gettable(L, -2);
    LuaRef result(L, -1);
    lua_settop(L, -3);
    return result;
}

LuaRef LuaRef::first() {
    lua_rawgeti(L, LUA_REGISTRYINDEX, ref);
    lua_pushnil(L);
    lua_next(L, -2);
    LuaRef result(L, -2);
    lua_settop(L, -4);
    return result;
}

LuaRef LuaRef::next(const LuaRef& key) {
    lua_rawgeti(L, LUA_REGISTRYINDEX, ref);
    lua_rawgeti(key.L, LUA_REGISTRYINDEX, key.ref);
    lua_next(L, -2);
    LuaRef result(L, -2);
    lua_settop(L, -1 - (result.type == 0 ? 1 : 3));
    return result;
}

u32 LuaRef::topType() {
    u32 type = 6;
    switch (lua_type(L, -1)) {
    case LUA_TNIL:
        type = 0;
        break;
    case LUA_TBOOLEAN:
        type = 1;
        break;
    case LUA_TNUMBER:
        type = 2;
        break;
    case LUA_TSTRING:
        type = 3;
        break;
    case LUA_TTABLE:
        type = 4;
        break;
    case LUA_TFUNCTION:
        type = 5;
        break;
    case LUA_TLIGHTUSERDATA:
    case LUA_TUSERDATA:
    case LUA_TTHREAD:
        type = 6;
        break;
    }
    return type;
}
