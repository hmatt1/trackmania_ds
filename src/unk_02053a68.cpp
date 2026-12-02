// 0x02053a68..0x02053d2c (.text), 0x020dd9a8..0x020dd9d4 (.data): one translation unit, Thumb.
//
// Unk_02060598_Obj's functions (src/unk_02060598.h): a lua_State with the base, table and math libraries, and a
// list of objects deleted when it closes. The object's functions come in the reverse of their order here, then the
// copies of std::list's functions; its .data is the vtable and the string "Memory allocation failure", a
// function-local static of the list's allocator::allocate (its copy of the MSL code that reports a failed new).
// Names are placeholders: an address, a vtable slot or an offset, nothing about what a thing is for.
#include <nitro.h>

#define LUA_NUMBER int  // the game's Lua: lua_Number is an int (src/vendor/lua/tm_prefix.h)
extern "C" {
#include "vendor/lua/include/lua.h"
#include "vendor/lua/include/lualib.h"
#include "vendor/lua/include/lauxlib.h"
}

#include "unk_02060598.h"

static int func_02053a68(lua_State* L);

// Stand-in (nothing calls it; the link drops it). The object's copies of std::list's erase(iterator) (0x02053c88)
// and insert (0x02053cb4) are called only by overlay 2 (0x0211e7ec, 0x0211e830; its own copies give way to these,
// which come first in the link). Nothing here calls them, so the function that asked for them in the original is
// not in the ROM: its link removed it, as it removes the unused functions of every object. This one asks for them;
// anywhere in the file it gives the copies the ROM's order.
// REVISIT: stand-in. The original function that used unk_18's erase and push_back was removed by the link; overlay
// 2's callers (0x0211e7ec, 0x0211e830) may show what it did. Replace this with it when found.
void func_list_standin(Unk_02060598_Obj* o, Unk_02060598_Item* p) {
    o->unk_18.erase(o->unk_18.begin());
    o->unk_18.push_back(p);
}

Unk_02060598_Obj::Unk_02060598_Obj() : L(0), unk_0C(1), unk_10(0), unk_14(0) {
    L = lua_open();
    luaopen_base(L);
    lua_settop(L, 0);
    luaopen_table(L);
    lua_settop(L, 0);
    luaopen_math(L);
    lua_settop(L, 0);
    lua_atpanic(L, func_02053a68);
}

Unk_02060598_Obj::~Unk_02060598_Obj() {
    func_02053b04();
}

void Unk_02060598_Obj::func_02053b04() {
    if (L != 0 && unk_0C) {
        lua_close(L);
    }
    L = 0;
    for (std::list<Unk_02060598_Item*>::iterator it = unk_18.begin(); it != unk_18.end(); ++it) {
        delete *it;
    }
    unk_18.clear();
}

BOOL Unk_02060598_Obj::func_02053ab0(Unk_02053ab0_Arg* arg) {
    u32 size = arg->unk_18;
    const char* buf = arg->unk_14;
    int status = luaL_loadbuffer(L, buf, size, arg->unk_04.func_020444e4());
    if (status == 0) {
        status = lua_pcall(L, 0, 0, 0);
    }
    if (status != 0) {
        lua_tostring(L, -1);
        lua_pop(L, 1);
    }
    return status == 0;
}

Unk_02053a78 Unk_02060598_Obj::getGlobal(const char* name) {
    lua_pushstring(L, name);
    lua_gettable(L, LUA_GLOBALSINDEX);
    Unk_02053a78 v(L, -1);
    lua_pop(L, 1);
    return v;
}

void Unk_02060598_Obj::func_02053a6c() {
    lua_setgcthreshold(L, 0);
}

static int func_02053a68(lua_State* L) {
    return 0;
}
