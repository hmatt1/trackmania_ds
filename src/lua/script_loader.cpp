// 0x02060598..0x02060e30 (.text), 0x020decf8..0x020ded38 (.data), 0x020f57bc (.bss, ScriptLoader::s_instance): one
// translation unit, Thumb. ScriptLoader makes the Lua object of a script: it takes the script from the 11th
// resource table (ScriptTable), runs it in a new LuaScript and releases the table's entry. The rest of the
// object is that table's template code it instantiates (src/graphics/resource_table_impl.h). The object's functions come in
// the reverse of their order here, each followed by the copies it first needs.
#include "graphics_manager.h"
#include "resource_table_impl.h"
#include "script_loader.h"

// EVIDENCE: ResourceTable<ScriptTable>. Was Unk_020f3614_Table.
typedef ResourceTable<ScriptTable> ScriptResourceTable;

ScriptLoader* ScriptLoader::s_instance;

ScriptLoader::ScriptLoader() {}

// EVIDENCE: loads a script by name: takes its chunk from the script resource table (ScriptTable, whose objects read
//   "scripts/<name>.lua(c)" / "scenes/<name>.dcs(c)", src/resources/script_file.cpp), runs it in a new LuaScript (run:
//   luaL_loadbuffer + lua_pcall), releases the table's entry and collects garbage. Callers pass "config/vehicles",
//   "config/cameras", "config/caraudio", "config/credits", ... and read globals from the result. Was func_02060598.
LuaScriptPtr ScriptLoader::load(const ScriptName& path) {
    LuaScriptPtr ret;
    ScriptResourceTable* table = ScriptResourceTable::Single::getInstance();
    {
        ScriptResourceTable::Handle handle = table->get(path, false);
        ret = new LuaScript();
        // REVISIT: the script object (ScriptFile, src/resources/script_file.cpp) seen as run's (0x02053ab0) argument view;
        // the two types should be one.
        ret->run((LuaChunkView*)handle.p.ptr);
    }
    table->releaseEntry(path);
    ret->collectGarbage();
    return ret;
}
