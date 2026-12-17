// 0x02060598..0x02060e30 (.text), 0x020decf8..0x020ded38 (.data), 0x020f57bc (.bss, ScriptLoader::s_instance): one
// translation unit, Thumb. ScriptLoader makes the Lua object of a script: it takes the script from the 11th
// resource table (Unk_020f3614), runs it in a new LuaScript and releases the table's entry. The rest of the
// object is that table's template code it instantiates (src/unk_0204c114_impl.h). The object's functions come in
// the reverse of their order here, each followed by the copies it first needs.
#include "unk_02046e5c.h"
#include "unk_0204c114_impl.h"
#include "unk_02060a0c.h"

typedef Unk_0204c114_T<Unk_020f3614> Unk_020f3614_Table;

ScriptLoader* ScriptLoader::s_instance;

ScriptLoader::ScriptLoader() {}

// EVIDENCE: loads a script by name: takes its chunk from the script resource table (Unk_020f3614, whose objects read
//   "scripts/<name>.lua(c)" / "scenes/<name>.dcs(c)", src/unk_020562b4.cpp), runs it in a new LuaScript (run:
//   luaL_loadbuffer + lua_pcall), releases the table's entry and collects garbage. Callers pass "config/vehicles",
//   "config/cameras", "config/caraudio", "config/credits", ... and read globals from the result. Was func_02060598.
LuaScriptPtr ScriptLoader::load(const Unk_02044310& path) {
    LuaScriptPtr ret;
    Unk_020f3614_Table* t = Unk_020f3614_Table::Single::getInstance();
    {
        Unk_020f3614_Table::Handle h = t->func_0204c114(path, false);
        ret = new LuaScript();
        // REVISIT: the script object (Unk_020de088, src/unk_020562b4.cpp) seen as run's (0x02053ab0) argument view;
        // the two types should be one.
        ret->run((LuaChunkView*)h.p.ptr);
    }
    t->func_0204d050_c(path);
    ret->collectGarbage();
    return ret;
}
