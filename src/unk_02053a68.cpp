// 0x02053a68..0x02053d2c (.text), 0x020dd9a8..0x020dd9d4 (.data): one translation unit, Thumb.
//
// LuaScript's functions (src/unk_02060598.h): a lua_State with the base, table and math libraries, and a
// list of objects deleted when it closes. The object's functions come in the reverse of their order here, then the
// copies of std::list's functions; its .data is the vtable and the string "Memory allocation failure", a
// function-local static of the list's allocator::allocate (its copy of the MSL code that reports a failed new).
// Names with an EVIDENCE comment say what a thing is; the others are placeholders.
#include <nitro.h>

#define LUA_NUMBER int  // the game's Lua: lua_Number is an int (src/vendor/lua/tm_prefix.h)
extern "C" {
#include "vendor/lua/include/lua.h"
#include "vendor/lua/include/lualib.h"
#include "vendor/lua/include/lauxlib.h"
}

#include "unk_02060598.h"

static int onLuaPanic(lua_State* L);

// Stand-in (nothing calls it; the link drops it). The object's copies of std::list's erase(iterator) (0x02053c88)
// and insert (0x02053cb4) are called only by overlay 2 (0x0211e7ec, 0x0211e830; its own copies give way to these,
// which come first in the link). Nothing here calls them, so the function that asked for them in the original is
// not in the ROM: its link removed it, as it removes the unused functions of every object. This one asks for them;
// anywhere in the file it gives the copies the ROM's order.
// REVISIT: stand-in. The original function that used unk_18's erase and push_back was removed by the link; overlay
// 2's callers (0x0211e7ec, 0x0211e830) may show what it did. Replace this with it when found.
void func_list_standin(LuaScript* o, Unk_02060598_Item* p) {
    o->unk_18.erase(o->unk_18.begin());
    o->unk_18.push_back(p);
}

LuaScript::LuaScript() : L(0), ownsState(1), unk_10(0), unk_14(0) {
    L = lua_open();
    luaopen_base(L);
    lua_settop(L, 0);
    luaopen_table(L);
    lua_settop(L, 0);
    luaopen_math(L);
    lua_settop(L, 0);
    lua_atpanic(L, onLuaPanic);
}

LuaScript::~LuaScript() {
    close();
}

// EVIDENCE: closes the script: lua_close(L) (if ownsState), then deletes the objects of unk_18. The destructor
//   (0x02053b98) is only this call. Was func_02053b04.
void LuaScript::close() {
    if (L != 0 && ownsState) {
        lua_close(L);
    }
    L = 0;
    for (std::list<Unk_02060598_Item*>::iterator it = unk_18.begin(); it != unk_18.end(); ++it) {
        delete *it;
    }
    unk_18.clear();
}

// EVIDENCE: runs a script's chunk: luaL_loadbuffer then lua_pcall(L, 0, 0, 0), pops the error message on failure,
//   returns whether both succeeded. ScriptLoader::load (0x02060598) calls it on each script it loads.
//   Was func_02053ab0.
BOOL LuaScript::run(LuaChunkView* arg) {
    u32 size = arg->size;
    const char* buf = arg->data;
    int status = luaL_loadbuffer(L, buf, size, arg->name.func_020444e4());
    if (status == 0) {
        status = lua_pcall(L, 0, 0, 0);
    }
    if (status != 0) {
        lua_tostring(L, -1);
        lua_pop(L, 1);
    }
    return status == 0;
}

LuaRef LuaScript::getGlobal(const char* name) {
    lua_pushstring(L, name);
    lua_gettable(L, LUA_GLOBALSINDEX);
    LuaRef v(L, -1);
    lua_pop(L, 1);
    return v;
}

// EVIDENCE: lua_setgcthreshold(L, 0): in Lua 5.0.2 (src/vendor/lua/src/lapi.c) a threshold of 0 makes luaC_checkGC
//   collect at once. ScriptLoader::load calls it after running a script. Was func_02053a6c.
void LuaScript::collectGarbage() {
    lua_setgcthreshold(L, 0);
}

// EVIDENCE: the panic function the constructor installs with lua_atpanic; it returns 0 and does nothing else.
//   Was func_02053a68.
static int onLuaPanic(lua_State* L) {
    return 0;
}
