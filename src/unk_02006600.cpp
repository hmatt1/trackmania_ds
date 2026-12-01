// 0x02006600..0x02006dfc (.text), 0x020db71c..0x020db760 (.data), 0x020e54cc (.bss): one translation unit.
//
// Most of its code is copies of inline functions and std::vector templates (CodeWarrior binding 13, "multidef"):
// the linker keeps the first copy in link order, so the rest of the game calls these. Its classes are the ones of
// src/unk_020069b8.h (the table, its element and the handle, as instances of the templates there) and
// src/unk_02053a78.h, and the compiler's own choice of what to inline and what to emit out of line gives the ROM's
// functions, in the ROM's order, once the linker has removed the ones nothing refers to (the C2/D2 copies,
// Unk_02060598_Ptr's destructor, ~Unk_02006a40, ~__vec_deleter<Elem>).
// Flags: manifest.toml's cflags (-O4,p -thumb -inline on,auto -str pool).
#include <nitro/types.h>

// Placement new (0x02006a80) and Unk_02006a40_Elem::addRef (0x02006768) are ARM code in the ROM: their
// definitions were read in ARM mode.
#include <nitro/code32.h>
#include <new>
#include <nitro/codereset.h>

#include <vector>

#include "unk_020069b8.h"
#include "unk_02053a78.h"

// A counted object (count at +4, deleted through the vtable at zero) holding a lua_State.
struct Unk_02060598_Obj {
    virtual ~Unk_02060598_Obj();
    s32 refCount;
    lua_State* L;
    Unk_02053a78 getGlobal(const char* name);   // lua_gettable(L, LUA_GLOBALSINDEX)
};

struct Unk_02060598_Ptr {
    Unk_02060598_Obj* ptr;
    ~Unk_02060598_Ptr() {
        Unk_02060598_Obj* p = ptr;
        if (p != 0) {
            p->refCount--;
            if (p->refCount == 0) {
                delete p;
            }
        }
    }
};

struct Unk_02060a0c {
    static Unk_02060a0c* s_instance;
    Unk_02060a0c();
    static Unk_02060a0c* getInstance() {
        if (s_instance == 0) {
            s_instance = new Unk_02060a0c();
        }
        return s_instance;
    }
    Unk_02060598_Ptr func_02060598(const Unk_02044310& path);
};

struct Unk_02006914 {
    std::vector<Unk_020069b8> vehicles;
    std::vector<Unk_020069b8> tracks;

    Unk_02006914();
    ~Unk_02006914();
    void loadVehicles();
    void loadTracks();
};

// The object has the functions in the reverse of this order: loadTracks (0x02006600), loadVehicles (0x02006834),
// ~Unk_02006914 (0x02006900), Unk_02006914 (0x02006914), each followed by the copies it first needs.
Unk_02006914::Unk_02006914() {
    loadVehicles();
    loadTracks();
}

Unk_02006914::~Unk_02006914() {
}

void Unk_02006914::loadVehicles() {
    Unk_02060598_Ptr obj = Unk_02060a0c::getInstance()->func_02060598(Unk_02044310("config/vehicles"));
    Unk_02053a78 table = obj.ptr->getGlobal("carParams");
    Unk_02053a78 key = table.first();
    while (key.type != 0) {
        vehicles.push_back(Unk_020069b8(key.toString()));
        key = table.next(key);
    }
}

void Unk_02006914::loadTracks() {
    Unk_02060598_Ptr obj = Unk_02060a0c::getInstance()->func_02060598(Unk_02044310("config/tracks"));
    Unk_02053a78 table = obj.ptr->getGlobal("tracks");
    Unk_02053a78 key = table.first();
    while (key.type != 0) {
        tracks.push_back(Unk_020069b8(key.toString()));
        key = table.next(key);
    }
}
