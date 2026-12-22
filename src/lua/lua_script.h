// LuaScript: a counted object holding a lua_State (src/lua/lua_script.cpp has its functions; ScriptLoader::load
// (0x02060598) makes it, runs a script's chunk with run and keeps it in a LuaScriptPtr). ownsState: whether it closes
// L; unk_18: objects it deletes when it closes.
#ifndef UNK_02060598_H
#define UNK_02060598_H

#include <nitro/types.h>
#include <list>

#include "ref_counted.h"
#include "name_table.h"
#include "lua_ref.h"

struct lua_State;

// EVIDENCE: what LuaScript::run (0x02053ab0) passes to luaL_loadbuffer: `data`/`size` the chunk and its size, `name`
//   the chunk name (luaL_loadbuffer's 4th argument). It is a view of the script resource ScriptFile
//   (src/resources/script_file.cpp), whose load reads "scripts/%s.lua", "scripts/%s.luac", "scenes/%s.dcs" or
//   "scenes/%s.dcsc" into data/size. Was Unk_02053ab0_Arg.
struct LuaChunkView {
    u32 unk_00;
    ScriptName name;     // EVIDENCE: luaL_loadbuffer's chunk name (via c_str). Was unk_04.
    u8 unk_08[0xc];
    const char* data;      // EVIDENCE: luaL_loadbuffer's buffer; ScriptFile reads the file into it. Was unk_14.
    u32 size;              // EVIDENCE: luaL_loadbuffer's size; ScriptFile's file size. Was unk_18.
};

// The objects in unk_18: only their virtual destructor is known.
// NOTE: deleted by LuaScript::close; no kept code adds them (overlay 2's calls 0x0211e7ec/0x0211e830 to this list
//   type's copies are TrackObjectSetup's own std::list<MovableObjectList*>: every pointer list shares
//   __list_deleter<const void*>), so the type and the list keep their placeholders.
// Was Unk_02060598_Item.
struct LuaScriptItem {
    virtual ~LuaScriptItem();
};

// EVIDENCE: one Lua state per loaded script. The constructor (0x02053bd0) calls lua_open, luaopen_base,
//   luaopen_table, luaopen_math and lua_atpanic; run (0x02053ab0) is luaL_loadbuffer + lua_pcall; getGlobal
//   (0x02053a78) reads a global; close (0x02053b04) calls lua_close. ScriptLoader::load (0x02060598) makes one per
//   "config/..." script ("config/vehicles", "config/cameras", "config/caraudio", "config/credits", ...).
//   Was Unk_02060598_Obj.
struct LuaScript : RefCounted {
    lua_State* L;
    u8 ownsState;   // EVIDENCE: set to 1 by the constructor; close calls lua_close(L) only if it is set. Was unk_0C.
    u32 unk_10;
    u8 unk_14;
    std::list<LuaScriptItem*> unk_18;

    LuaScript();
    virtual ~LuaScript();
    void collectGarbage();
    LuaRef getGlobal(const char* name);   // lua_gettable(L, LUA_GLOBALSINDEX)
    BOOL run(LuaChunkView* chunk);
    void close();
    // Adds an object to unk_18 / takes it off (src/lua/lua_script.cpp: the link drops both).
    void addItem(LuaScriptItem* item);
    void removeItem(LuaScriptItem* item);
};

#endif
