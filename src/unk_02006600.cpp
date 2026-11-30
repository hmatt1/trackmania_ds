// 0x02006600..0x02006dfc (.text), 0x020db71c..0x020db760 (.data), 0x020e54cc (.bss): one translation unit.
//
// Most of its code is copies of inline functions and std::vector templates (CodeWarrior binding 13, "multidef"):
// the linker keeps the first copy in link order, so the rest of the game calls these. The classes are written the
// way a header would have them (everything in the class body), and the compiler's own choice of what to inline and
// what to emit out of line gives the ROM's functions, in the ROM's order, once the linker has removed the ones
// nothing refers to (the C2/D2 copies, Unk_02060598_Ptr's destructor, ~Unk_02006a40, ~__vec_deleter<Elem>).
// Flags: manifest.toml's cflags (-O4,p -thumb -inline on,auto -str pool).
#include <nitro/types.h>

// Placement new (0x02006a80) and Unk_02006a40_Elem::addRef (0x02006768) are ARM code in the ROM: their
// definitions were read in ARM mode.
#include <nitro/code32.h>
#include <new>
#include <nitro/codereset.h>

#include <vector>

struct lua_State;

// Like Unk_020069b8: an id into a table of counted entries (0x02044310 looks the string up, 0x02044384 releases).
struct Unk_02044310 {
    s32 id;
    Unk_02044310(const char* str);
    ~Unk_02044310() { release(); }
    void release();
};

// A Lua value held in the registry: luaL_ref on creation and assignment, luaL_unref on destruction. type is the
// game's own code for lua_type (0x02070014; 0 is nil).
struct Unk_02053a78 {
    u32 type;
    lua_State* L;
    s32 ref;
    ~Unk_02053a78();
    Unk_02053a78 first();                       // lua_pushnil + lua_next: the first key of the table
    Unk_02053a78 next(const Unk_02053a78& key); // lua_next: the key after key
    Unk_02053a78& operator=(const Unk_02053a78& rhs);
    const char* toString();                     // lua_tostring
};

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

#include <nitro/code32.h>
struct Unk_02006a40_Elem {
    u32 unk_00;
    s32 refCount;
    ~Unk_02006a40_Elem();
    void addRef() { refCount++; }
};
#include <nitro/codereset.h>

struct Unk_02006a40 {
    std::vector<s16> unk_00;
    std::vector<s16> unk_0C;
    std::vector<s16> unk_18;
    std::vector<Unk_02006a40_Elem> unk_24;
    u16 unk_30;
    u16 unk_32;
    u16 unk_34;

    Unk_02006a40() : unk_30(0), unk_32(0), unk_34(0) {}
    Unk_02006a40_Elem* getElem(int index) { return &unk_24[unk_00[index]]; }
};

struct Unk_02006a70 {
    u8 unk_00;
    u8 unk_01;
    u8 unk_02;
    Unk_02006a70() {
        unk_00 = 0;
        unk_01 = 1;
        unk_02 = 0x5c;
    }
};

struct Unk_02006a30 {
    u8 unk_00;
    u8 unk_01;
    u8 unk_02;
    Unk_02006a30() {
        unk_00 = 0;
        unk_01 = 1;
        unk_02 = 0x5c;
    }
};

struct Unk_020069f8 {
    Unk_02006a70 unk_00;
    Unk_02006a40 unk_04;
    Unk_02006a30 unk_3C;

    static Unk_020069f8* s_instance;
    static Unk_020069f8* getInstance() {
        if (s_instance == 0) {
            s_instance = new Unk_020069f8();
        }
        return s_instance;
    }
    Unk_02006a40* getUnk04() { return &unk_04; }
    static Unk_02006a40_Elem* lookup(int id) { return getInstance()->getUnk04()->getElem(id); }
};

// A counted reference to an entry of Unk_020069f8's table (id -1: none). The constructor (0x02044510) and
// release (0x02044584) are in another unit; overlay 2 passes the destructor's copy here (0x020066cc) to
// __cxa_vec_ctor/__cxa_vec_dtor.
struct Unk_020069b8 {
    s32 id;
    Unk_020069b8(const char* str);
    Unk_020069b8(const Unk_020069b8& other) : id(other.id) {
        if (id >= 0) {
            Unk_020069f8::lookup(id)->addRef();
        }
    }
    ~Unk_020069b8() { release(); }
    void release();
};

struct Unk_02006914 {
    std::vector<Unk_020069b8> vehicles;
    std::vector<Unk_020069b8> tracks;

    Unk_02006914();
    ~Unk_02006914();
    void loadVehicles();
    void loadTracks();
};

Unk_020069f8* Unk_020069f8::s_instance;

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
