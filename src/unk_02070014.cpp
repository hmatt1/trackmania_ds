// 0x02070014..0x02070678 (.text): one translation unit, Thumb.
//
// Unk_02053a78 holds a Lua value in the registry (luaL_ref; luaL_unref when destroyed). Every function here is built
// on the Lua API, and the names say which calls they make. The object has the functions in the reverse of their order
// here; a function is inlined only where it is defined above its caller.
#include <nitro/types.h>

#define LUA_NUMBER int  // the game's Lua: lua_Number is an int (src/vendor/lua/tm_prefix.h)
extern "C" {
#include "vendor/lua/include/lua.h"
#include "vendor/lua/include/lauxlib.h"
}

// Three numbers in a row (0x020704ec reads elements 1, 2 and 3 of a table into it).
struct Unk_020704ec_Result {
    lua_Number unk_00;
    lua_Number unk_04;
    lua_Number unk_08;
    Unk_020704ec_Result(lua_Number a, lua_Number b, lua_Number c) : unk_00(a), unk_04(b), unk_08(c) {}
};

struct Unk_02053a78 {
    u32 type;   // topType(): 0 nil, 1 boolean, 2 number, 3 string, 4 table, 5 function, 6 anything else
    lua_State* L;
    s32 ref;

    Unk_02053a78(lua_State* L, int index);
    ~Unk_02053a78();
    Unk_02053a78& operator=(const Unk_02053a78& rhs);
    BOOL isNil();
    const char* toString();
    Unk_020704ec_Result func_020704ec();
    int count();
    BOOL inRange(u32 i);
    BOOL has(const char* key);
    u32 getType(int i);
    Unk_02053a78 get(const Unk_02053a78& key);
    lua_Number getNumber(int i);
    lua_Number getNumber(const char* key);
    const char* getString(int i);
    const char* getString(const char* key);
    BOOL getBool(const char* key);
    Unk_02053a78 get(int i);
    Unk_02053a78 get(const char* key);
    Unk_02053a78 first();
    Unk_02053a78 next(const Unk_02053a78& key);
    u32 topType();
};

Unk_02053a78::Unk_02053a78(lua_State* L, int index) {
    type = 6;
    this->L = L;
    ref = -1;
    if (index >= 0) {
        index++;
    }
    lua_pushvalue(this->L, index);
    type = topType();
    ref = luaL_ref(this->L, LUA_REGISTRYINDEX);
}

Unk_02053a78::~Unk_02053a78() {
    luaL_unref(L, LUA_REGISTRYINDEX, ref);
}

Unk_02053a78& Unk_02053a78::operator=(const Unk_02053a78& rhs) {
    L = rhs.L;
    type = rhs.type;
    lua_rawgeti(rhs.L, LUA_REGISTRYINDEX, rhs.ref);
    lua_pushvalue(L, -1);
    type = topType();
    ref = luaL_ref(L, LUA_REGISTRYINDEX);
    lua_settop(rhs.L, -2);
    return *this;
}

BOOL Unk_02053a78::isNil() {
    return type == 0;
}

const char* Unk_02053a78::toString() {
    lua_rawgeti(L, LUA_REGISTRYINDEX, ref);
    const char* s = lua_tostring(L, -1);
    lua_settop(L, -2);
    return s;
}

Unk_020704ec_Result Unk_02053a78::func_020704ec() {
    return Unk_020704ec_Result(getNumber(0), getNumber(1), getNumber(2));
}

int Unk_02053a78::count() {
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

BOOL Unk_02053a78::inRange(u32 i) {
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
    return i < n;
}

BOOL Unk_02053a78::has(const char* key) {
    return get(key).type != 0;
}

u32 Unk_02053a78::getType(int i) {
    lua_rawgeti(L, LUA_REGISTRYINDEX, ref);
    lua_rawgeti(L, -1, i + 1);
    u32 t = topType();
    lua_settop(L, -3);
    return t;
}

Unk_02053a78 Unk_02053a78::get(const Unk_02053a78& key) {
    lua_rawgeti(L, LUA_REGISTRYINDEX, ref);
    lua_rawgeti(key.L, LUA_REGISTRYINDEX, key.ref);
    lua_gettable(L, -2);
    Unk_02053a78 result(L, -1);
    lua_settop(L, -3);
    return result;
}

lua_Number Unk_02053a78::getNumber(int i) {
    lua_rawgeti(L, LUA_REGISTRYINDEX, ref);
    lua_rawgeti(L, -1, i + 1);
    topType();
    lua_Number n = lua_tonumber(L, -1);
    lua_settop(L, -3);
    return n;
}

lua_Number Unk_02053a78::getNumber(const char* key) {
    lua_rawgeti(L, LUA_REGISTRYINDEX, ref);
    lua_pushstring(L, key);
    lua_gettable(L, -2);
    topType();
    lua_Number n = lua_tonumber(L, -1);
    lua_settop(L, -3);
    return n;
}

const char* Unk_02053a78::getString(int i) {
    lua_rawgeti(L, LUA_REGISTRYINDEX, ref);
    lua_rawgeti(L, -1, i + 1);
    topType();
    const char* s = lua_tostring(L, -1);
    lua_settop(L, -3);
    return s;
}

const char* Unk_02053a78::getString(const char* key) {
    lua_rawgeti(L, LUA_REGISTRYINDEX, ref);
    lua_pushstring(L, key);
    lua_gettable(L, -2);
    topType();
    const char* s = lua_tostring(L, -1);
    lua_settop(L, -3);
    return s;
}

BOOL Unk_02053a78::getBool(const char* key) {
    lua_rawgeti(L, LUA_REGISTRYINDEX, ref);
    lua_pushstring(L, key);
    lua_gettable(L, -2);
    topType();
    bool b = lua_toboolean(L, -1) != 0;
    lua_settop(L, -3);
    return b;
}

Unk_02053a78 Unk_02053a78::get(int i) {
    lua_rawgeti(L, LUA_REGISTRYINDEX, ref);
    lua_rawgeti(L, -1, i + 1);
    Unk_02053a78 result(L, -1);
    lua_settop(L, -3);
    return result;
}

Unk_02053a78 Unk_02053a78::get(const char* key) {
    lua_rawgeti(L, LUA_REGISTRYINDEX, ref);
    lua_pushstring(L, key);
    lua_gettable(L, -2);
    Unk_02053a78 result(L, -1);
    lua_settop(L, -3);
    return result;
}

Unk_02053a78 Unk_02053a78::first() {
    lua_rawgeti(L, LUA_REGISTRYINDEX, ref);
    lua_pushnil(L);
    lua_next(L, -2);
    Unk_02053a78 result(L, -2);
    lua_settop(L, -4);
    return result;
}

Unk_02053a78 Unk_02053a78::next(const Unk_02053a78& key) {
    lua_rawgeti(L, LUA_REGISTRYINDEX, ref);
    lua_rawgeti(key.L, LUA_REGISTRYINDEX, key.ref);
    lua_next(L, -2);
    Unk_02053a78 result(L, -2);
    lua_settop(L, -1 - (result.type == 0 ? 1 : 3));
    return result;
}

u32 Unk_02053a78::topType() {
    u32 t = 6;
    switch (lua_type(L, -1)) {
    case LUA_TNIL:
        t = 0;
        break;
    case LUA_TBOOLEAN:
        t = 1;
        break;
    case LUA_TNUMBER:
        t = 2;
        break;
    case LUA_TSTRING:
        t = 3;
        break;
    case LUA_TTABLE:
        t = 4;
        break;
    case LUA_TFUNCTION:
        t = 5;
        break;
    case LUA_TLIGHTUSERDATA:
    case LUA_TUSERDATA:
    case LUA_TTHREAD:
        t = 6;
        break;
    }
    return t;
}
