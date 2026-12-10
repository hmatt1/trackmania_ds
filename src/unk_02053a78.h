// Unk_02053a78: a Lua value held in the registry (luaL_ref on creation and assignment, luaL_unref on destruction).
// src/unk_02070014.cpp has its functions; each is named by the Lua calls it makes. Numbers are ints: the game's Lua
// has lua_Number int (LUA_NUMBER, src/vendor/lua/tm_prefix.h).
#ifndef UNK_02053A78_H
#define UNK_02053A78_H

#include <nitro/types.h>

struct lua_State;

// Three numbers in a row (0x020704ec reads elements 1, 2 and 3 of a table into it).
struct Unk_020704ec_Result {
    int unk_00;
    int unk_04;
    int unk_08;
    Unk_020704ec_Result(int a, int b, int c) : unk_00(a), unk_04(b), unk_08(c) {}
};

struct Unk_02053a78 {
    u32 type;   // topType(): 0 nil, 1 boolean, 2 number, 3 string, 4 table, 5 function, 6 anything else
    lua_State* L;
    s32 ref;

    Unk_02053a78(lua_State* L, int index);
    ~Unk_02053a78();
    Unk_02053a78& operator=(const Unk_02053a78& rhs);
    BOOL isNil();
    const char* toString();                     // lua_tostring
    Unk_020704ec_Result func_020704ec();
    int count();
    BOOL inRange(u32 i);
    BOOL has(const char* key);
    u32 getType(int i);
    Unk_02053a78 get(const Unk_02053a78& key);
    int getNumber(int i);
    int getNumber(const char* key);
    const char* getString(int i);
    const char* getString(const char* key);
    bool getBool(const char* key);
    Unk_02053a78 get(int i);
    Unk_02053a78 get(const char* key);
    Unk_02053a78 first();                       // lua_pushnil + lua_next: the first key of the table
    Unk_02053a78 next(const Unk_02053a78& key); // lua_next: the key after key
    u32 topType();
    // REVISIT: a stand-in name. An inline test returning bool: src/unk_020a863c.cpp's surface loop needs it (written
    // out, or returning BOOL, the compiler reads type once where the ROM reads it twice).
    bool isNilType() const { return type == 0; }
};

#endif
