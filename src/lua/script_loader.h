// ScriptLoader (singleton s_instance 0x020f57bc, src/lua/script_loader.cpp): makes the Lua objects (LuaScript)
// of the scripts in the 11th resource table; LuaScriptPtr is its counted pointer to them.
#ifndef UNK_02060A0C_H
#define UNK_02060A0C_H

#include "name_table.h"
#include "lua_script.h"

// EVIDENCE: the counted pointer to a LuaScript that ScriptLoader::load returns (refCount of RefCounted, the script
//   deleted when it reaches 0); every caller keeps its loaded "config/..." script in one. Was Unk_02060598_Ptr.
struct LuaScriptPtr {
    LuaScript* ptr;
    LuaScriptPtr() : ptr(0) {}
    LuaScriptPtr& operator=(LuaScript* o) {
        LuaScript* p = ptr;
        if (p != o) {
            if (p != 0) {
                p->refCount--;
                if (p->refCount == 0) {
                    delete p;
                }
            }
            ptr = o;
            if (ptr != 0) {
                ptr->refCount++;
            }
        }
        return *this;
    }
    LuaScript* operator->() const { return ptr; }
    ~LuaScriptPtr() {
        LuaScript* ptr_ = ptr;
        if (ptr_ != 0) {
            ptr_->refCount--;
            if (ptr_->refCount == 0) {
                delete ptr_;
            }
        }
    }
};

// EVIDENCE: the singleton (s_instance 0x020f57bc, made by getInstance; constructor 0x02060a0c) whose only method
//   load (0x02060598) turns a script name into a LuaScript: every Lua config is read through it
//   (ScriptLoader::getInstance()->load("config/vehicles"), "config/cameras", "config/caraudio", "config/credits",
//   "config/tracks", ...). Was Unk_02060a0c.
struct ScriptLoader {
    static ScriptLoader* s_instance;
    ScriptLoader();
    static ScriptLoader* getInstance() {
        if (s_instance == 0) {
            s_instance = new ScriptLoader();
        }
        return s_instance;
    }
    LuaScriptPtr load(const ScriptName& path);
};

#endif
