// Classes of src/unk_02046e5c.cpp: the graphics manager GraphicsManager, its bases, the resource-table template and
// the types their members hold.

#include <nitro/types.h>
#include <nitro/fx/fx.h>
#include <string.h>

#include <vector>

#include "unk_020065f0.h"

#include <list>
#include <string>
#include "unk_020069b8.h"

struct Unk_020fbef4;
extern "C" void* func_0207a784(Unk_020fbef4* pool, u32 size, u32 b);

inline void* operator new(size_t size, Unk_020fbef4& pool) {
    return func_0207a784(&pool, size, size);
}

extern "C" Unk_020fbef4 spritePool;  // the pool of Visual2dSprite objects

struct Layer;  // src/unk_0203df5c.h
struct Camera;  // src/unk_0203df5c.h
extern "C" u32 func_02057a08(Layer* p);

// ---- element types defined elsewhere (their constructors/destructors are other files' functions) ----

// Palettes (0x06c: OBJ, 0x294: BG; [0] main, [1] sub).
#include "unk_0207841c.h"

// Character areas (0x4bc[6]).
#include "unk_02077d68.h"

// OBJ VRAM allocators (0x710[2]).
#include "unk_0207a648.h"

// ---- the counted objects at 0x730, 0x734, 0x738 (made by func_020499d8; named after their constructors) ----
struct MapScreen;  // src/unk_0207179c.h
struct MapCharacters;  // the font: src/unk_02071cc4.h
struct MapPalette;  // src/unk_020711d4.h

// Made by vf2 from the pool extendedMapContextPool (0x30 bytes, deleted through a virtual destructor). A light view of the
// class of src/unk_020918c4.h (the bitmap BG of each screen).
struct Visual2dTileMapContextExtended {
    Visual2dTileMapContextExtended(int a);
    virtual ~Visual2dTileMapContextExtended();
    u8 unk_04[0x2c];
};

// What Visual2dSprite::getContext makes. src/unk_02081fd0.cpp has the whole class and defines UNK_02084368_FULL.
// REVISIT: the two declarations of one class; it belongs in a header of its own.
#ifndef UNK_02084368_FULL
struct Visual2dSpriteContextFast {
    Visual2dSpriteContextFast(void* a, void* b);
    void* getCell();  // the cell (NNSG2dCellData) of the element's cell index
    void getCellChars(u8** chr, u32* size);
    void freeVram();
    void stampCell(const fx32* b, u16* c, u8* d);
    void drawSprite();  // ITCM
    u8 unk_00[0x38];
    s32 unk_38;  // -1: the ITCM frame code does not call freeVram for it
    u8 unk_3C[0x14];
};
#else
struct Visual2dSpriteContextFast;
#endif
extern "C" Unk_020fbef4 spriteContextPool;
#include "unk_02070894.h"
#ifndef UNK_02084368_FULL
inline Visual2dSpriteContextFast* Visual2dSprite::getContext() {
    Visual2dSpriteContextFast* p = (Visual2dSpriteContextFast*)unk_0C;  // the base's unk_0C holds what the graphics manager made
    if (p == 0) {
        p = new (spriteContextPool) Visual2dSpriteContextFast(&cellsName, this);
        unk_0C = (Unk_020dd5b8*)p;
    }
    return p;
}
#endif

// Four fx32 (colours: 0x02049b78 turns one into a GXRgb dividing each by 0x84); the constructor makes each 1.0.
struct Unk_020dd464_7B8 {
    fx32 unk_00;
    fx32 unk_04;
    fx32 unk_08;
    fx32 unk_0C;
    Unk_020dd464_7B8() : unk_00(0x1000), unk_04(0x1000), unk_08(0x1000), unk_0C(0x1000) {}
    Unk_020dd464_7B8(fx32 a, fx32 b, fx32 c, fx32 d) : unk_00(a), unk_04(b), unk_08(c), unk_0C(d) {}
};

// Blend settings (0x8a8, 0x8bc): the ITCM frame code passes unk_00..unk_0C to G2x_SetBlendAlpha_ when unk_10.
struct Unk_020dd464_8A8 {
    u32 unk_00;
    s32 unk_04;
    s32 unk_08;
    s32 unk_0C;
    u8 unk_10;
    u8 unk_11;
    Unk_020dd464_8A8() : unk_10(0), unk_11(0) {}
};

// 0xa34[8]: pending palette copies (vf69 adds, func_02047ffc copies unk_24 bytes from unk_04 to unk_00).
struct Unk_020dd464_A34 {
    u16* unk_00;
    u8 unk_04[0x20];
    u32 unk_24;
};

// unk_048/unk_054: the 0x87c objects to draw, which the ITCM frame code pushes and sorts by their byte +0x4a (std::sort
// on unk_048: 0x01ff95f4 in ITCM, its helpers 0x02050404..0x02050830 here). Not std::vector<T*>: their reserve,
// push_back and destructor are copies of their own (0x0204eb60, 0x0204eb3c, 0x0204eb18). The sort helpers need the
// constructor (the swaps keep their temporary on the stack) and the compare through an int (signed compare); with a
// plain struct or a u8 compare they differ.
struct Unk_020dd464_48 {
    Visual2dSprite* unk_00;
    Unk_020dd464_48(Visual2dSprite* p) : unk_00(p) {}
    bool operator<(const Unk_020dd464_48& o) const { return unk_00->getDepth() < o.unk_00->getDepth(); }
};

// ======== the resource tables (one class template, ten singletons) ========

// The tables' list entries (8 bytes); one type for all tables. The constructor from two references is 0x0204f008
// (as std::pair's); with it list::insert (0x02050108) copies the entry as the ROM does.
struct Unk_020f3614_0C {
    u32 unk_00;
    u32 unk_04;
    Unk_020f3614_0C(const u32& a, const u32& b) : unk_00(a), unk_04(b) {}
};

// The tables' counted objects, one class per tag (the vtables 0x020dddf0 and 0x020dd9ec of classes derived from
// it have slots 2..4 pure, slot 5 0x0204ce98 / 0x02047294, slot 6 0x0204d128 / 0x0204d3b0).
// EVIDENCE: what the resource tables hold: a counted object with its name and a loaded flag, made by the table's
//   loader (T::create) and told through vf2/vf3 when it gains its first user and loses its last
//   (ResourceEntry::addUser, ResourceTable::removeUser). Was Unk_0204ce98_T.
template <class Tag>
struct Resource : virtual Unk_020065f0 {
    typedef NameId<Tag> Id;
    Resource() : loaded(0) {}
    virtual ~Resource();
    virtual void vf2() = 0;
    virtual void vf3() = 0;
    virtual void vf4() = 0;
    virtual void vf5() {}
    virtual BOOL vf6() { return FALSE; }
    Id name;    // EVIDENCE: the name it was loaded by (setName from the entry's name). Was unk_04.
    u8 loaded;  // EVIDENCE: set by the loaders once load succeeded; ResourceHandle::isLoaded. Was unk_08.

    u8 isLoaded() { return loaded; }  // EVIDENCE: returns loaded. Was func_02047290.
    void setName(const Id& k) { name = k; }  // EVIDENCE: sets name. Was func_020472d0.
    // 0x020485ac (MapNames), 0x0204add0 (GraphicsNames)
    const Id& getName() const { return name; }  // EVIDENCE: returns name. Was func_020485ac.
};

template <class T> struct ResourceTable;

// A singleton: getInstance makes the object on first use (0x02050174..0x0205036c, s_instance data_020f56c0..).
// EVIDENCE: s_instance and a getInstance that news it on first use, nothing else. Was Unk_02050174_T.
template <class T>
struct Singleton {
    static T* s_instance;
    static T* getInstance();
};

// A table entry: its users, its name, its place in the table's list of loaded entries, its object.
// EVIDENCE: ResourceTable's vector element: counts users and makes its object through T::create on the first
//   (addUser). Was Unk_0204d0f4_T.
template <class T>
struct ResourceEntry {
    typedef ResourceTable<T> Table;
    typedef typename T::Tag Tag;
    typedef Resource<Tag> Obj;
    u32 users;  // EVIDENCE: counted up by addUser (loads at the first), down by ResourceTable::removeUser. Was unk_00.
    NameId<Tag> name;  // EVIDENCE: the name the object is made from (T::create). Was unk_04.
    // EVIDENCE: where its index is in ResourceTable::loadedList (erased by release). Was unk_08.
    std::list<Unk_020f3614_0C>::iterator listPos;
    Unk_0203fb84_T<Obj> object;  // EVIDENCE: what T::create made. Was unk_0C.

    ResourceEntry() : users(0) {}

    // 0x0204d0f4, 0x0204d37c
    BOOL func_0204d0f4() { return object.ptr != 0 && object.ptr->loaded != 0; }
    // 0x0204d108, 0x0204d390
    void func_0204d108() {
        if (object.ptr != 0 && object.ptr->vf6()) {
            object.ptr->vf5();
        }
    }
    // 0x0204b0c4 and its copies
    // EVIDENCE: drops the object when it has no users, then the name. Was func_0204b0c4.
    void release() {
        if (object != 0 && users == 0) {
            std::list<Unk_020f3614_0C>::iterator it = listPos;
            Table* t = Table::Single::getInstance();
            t->loadedList.erase(it);
            object = 0;
        }
        if (object == 0) {
            name.release();
        }
    }
    // 0x020930c0 (src/unk_02092e38.cpp): release's first half, telling whether the object is gone.
    BOOL func_020930c0() {
        if (object != 0 && users == 0) {
            std::list<Unk_020f3614_0C>::iterator it = listPos;
            Table* t = Table::Single::getInstance();
            t->loadedList.erase(it);
            object = 0;
        }
        return object == 0;
    }
    void addUser(bool flag);  // EVIDENCE: counts a user; the first makes the object (T::create). Was func_0204bf70_a.
};

// What the tables hand out: a counted pointer that also counts the table's entry.
// EVIDENCE: ResourceTable::get's result: holds the object and is one of its entry's users (addUser on copy,
//   removeUser on destruction). Was Unk_0204cc20_T.
template <class T>
struct ResourceHandle {
    typedef ResourceTable<T> Table;
    typedef Resource<typename T::Tag> Obj;
    Unk_0203fb84_T<Obj> p;

    ResourceHandle();
    ResourceHandle(const ResourceHandle& o);
    ~ResourceHandle();
    ResourceHandle(const typename Table::Key& k, bool flag, const Unk_0203fb84_T<Obj>& o);
    ResourceHandle& operator=(const ResourceHandle& o);
    void reset();  // EVIDENCE: removes its user and clears p. Was func_0204c9d0_a.
    // EVIDENCE: it has an object and the object is loaded. Was func_isLoaded.
    BOOL isLoaded() const { return p.ptr != 0 && p.ptr->loaded; }
};

// The tables (singletons: getInstance 0x02050174..0x0205036c, s_instance data_020f56c0..data_020f56e4); T gives
// the tag and the loader, and is named after the kind of file its loader reads.
// EVIDENCE: a table of loaded objects by name: get makes the entry of a name and hands out a counted handle to
//   its object, made by T::create on the first user; release/releaseAll drop them (the graphics manager's
//   loadModel.., releaseModel..). Was Unk_0204c114_T.
template <class T>
struct ResourceTable {
    typedef typename T::Tag Tag;
    typedef ResourceEntry<T> Elem;
    typedef NameId<Tag> Key;
    typedef ResourceHandle<T> Handle;
    std::vector<Elem> entries;  // EVIDENCE: the entries by NameId::tableIndex. Was unk_00.
    // EVIDENCE: the indices of the entries whose object was made, newest first (func_0204c04c); releaseAll walks it
    //   from the end. Was unk_0C.
    std::list<Unk_020f3614_0C> loadedList;
    u32 unk_18;

    ResourceTable();
    typedef Singleton<ResourceTable> Single;
    static void reserve(u32 n) { Single::getInstance()->entries.reserve(n); }

    // 0x02048584 (MapPaletteTable): an entry's user is gone.
    // EVIDENCE: counts the entry's users down, vf3 at 0. Was func_02048584.
    void removeUser(const Key& k) {
        Elem& e = entries.at(k.id + 1);
        e.users--;
        if (e.users == 0 && e.object.ptr != 0) {
            e.object.ptr->vf3();
        }
    }
    // Release every entry, last first (releaseAllModels, releaseAllAnims, releaseAll2d, releaseAllMaps).
    static void releaseAll() {  // EVIDENCE: release on every loaded entry. Was func_releaseAll.
        ResourceTable* t = Single::getInstance();
        std::list<Unk_020f3614_0C>::iterator it = --t->loadedList.end();
        while (it != t->loadedList.end()) {
            std::list<Unk_020f3614_0C>::iterator prev = it;
            --prev;
            t->entries.at(it->unk_00).release();
            it = prev;
        }
    }
    // The same through func_020930c0 (src/unk_02092e38.cpp).
    // REVISIT: a twin of releaseAll; whether the original had one function with the other's body is not known.
    static void func_releaseAll_b() {
        ResourceTable* t = Single::getInstance();
        std::list<Unk_020f3614_0C>::iterator it = --t->loadedList.end();
        while (it != t->loadedList.end()) {
            std::list<Unk_020f3614_0C>::iterator prev = it;
            --prev;
            t->entries.at(it->unk_00).func_020930c0();
            it = prev;
        }
    }
    // Release the entry of a name (modelExists, animExists, releaseModel, releaseAnim).
    static void release(const Key& k) {  // EVIDENCE: ResourceEntry::release on the name's entry. Was func_0204d050_b.
        ResourceTable* t = Single::getInstance();
        if (k.hasName()) {
            u32 i = k.tableIndex();
            if (i < t->entries.size()) {
                t->entries.at(i).release();
            }
        }
    }
    // The same on this table (src/unk_02060598.cpp): inlined, its calls stay calls.
    // REVISIT: a member twin of release only because 0x02060598 uses the table it already has (no second
    // getInstance) while what it calls stays out of line; the original may have had release call this.
    void func_0204d050_c(const Key& k) {
        if (k.hasName()) {
            u32 i = k.tableIndex();
            if (i < entries.size()) {
                entries.at(i).release();
            }
        }
    }
    // 0x0204d208, 0x0204d490
    BOOL func_0204d208(const Key& k) {
        BOOL ok = TRUE;
        u32 i = k.tableIndex();
        if (i >= entries.size()) {
            ok = FALSE;
        } else if (!entries.at(i).name.hasName()) {
            ok = FALSE;
        }
        return ok;
    }
    // 0x0204d138, 0x0204d3c0
    Elem& func_0204d138(const Key& k) {
        u32 i = k.tableIndex();
        if (i >= entries.size()) {
            if (i + 1 > unk_18) {
                unk_18 = i + 1;
            }
            if (i + 1 >= entries.capacity()) {
                for (u32 n = 0; n < entries.size(); n++) {
                }
            }
            entries.resize(i + 1);
        }
        Elem& e = entries.at(i);
        e.name = k;
        return e;
    }
    // 0x0204d12c, 0x0204d3b4
    Elem* func_0204d12c(const Key& k) { return &entries.at(k.id + 1); }

    Handle get(const Key& k, bool flag);  // EVIDENCE: the name's entry (made if new) as a handle. Was func_0204c114.
    static BOOL func_0204d050_a(const Key& k) {
        ResourceTable* t = Single::getInstance();
        if (!t->func_0204d208(k)) {
            t->func_0204d138(k);
        }
        Elem* e = t->func_0204d12c(k);
        e->func_0204d108();
        return e->func_0204d0f4();
    }
    void addUser(const Key& k, bool flag);  // EVIDENCE: ResourceEntry::addUser on the name's entry. Was func_0204c1d4.
    std::list<Unk_020f3614_0C>::iterator func_0204c04c(const Key& k) {
        u32 i = k.tableIndex();
        loadedList.push_front(Unk_020f3614_0C(i, 0));
        return loadedList.begin();
    }
};

// The tables: their tag and their object loader (other units' functions). Each is named after the files its loader
// reads (the loader's file has the path); the EVIDENCE comments keep the s_instance each was named after.
#define UNK_0204C114_TABLE(name, tag)                                                                                 \
    struct name {                                                                                                     \
        typedef tag Tag;                                                                                              \
        static Unk_0203fb84_T<Resource<tag> > create(const NameId<tag>& k, BOOL flag);                            \
    };
// EVIDENCE: loader func_02079eb4 reads "graphics/2dsprites/.../<name>.ncgr" (src/unk_02079e90.cpp). Was Unk_020f56c0.
UNK_0204C114_TABLE(SpriteCharTable, SpriteNames)
// EVIDENCE: loader func_02079b84 reads "graphics/2dsprites/.../<name>.ncer" (src/unk_02079b60.cpp). Was Unk_020f56c4.
UNK_0204C114_TABLE(SpriteCellTable, SpriteNames)
// EVIDENCE: loader func_02079770 reads "graphics/2dsprites/.../<name>.nanr" (src/unk_02079684.cpp). Was Unk_020f56c8.
UNK_0204C114_TABLE(SpriteAnimTable, SpriteNames)
// EVIDENCE: loader func_0207a1c8 reads "graphics/2dsprites/.../<name>.nclr" (src/unk_0207a1a4.cpp). Was Unk_020f56dc.
UNK_0204C114_TABLE(SpritePaletteTable, SpriteNames)
// EVIDENCE: loader func_020718e4 reads "graphics/2dmaps/.../<name>.ncgr" (src/unk_0207185c.cpp). Was Unk_020f56e4.
UNK_0204C114_TABLE(MapCharTable, MapNames)
// EVIDENCE: loader func_020713c8 reads "graphics/2dmaps/.../<name>.nsc" (src/unk_0207139c.cpp). Was Unk_020f56d8.
UNK_0204C114_TABLE(MapScreenTable, MapNames)
// EVIDENCE: loader func_02070e28 reads "graphics/2dmaps/.../<name>.nclr" (src/unk_02070d3c.cpp). Was Unk_020f56e0.
UNK_0204C114_TABLE(MapPaletteTable, MapNames)
// EVIDENCE: loader func_02055fa0 reads "graphics/<name>.nsbca" (src/unk_02055e14.cpp). Was Unk_020f56d0.
UNK_0204C114_TABLE(AnimTable, AnimNames)
// EVIDENCE: loader func_02054d08 reads "graphics/<name>.nsbmd" (src/unk_02054d08.cpp). Was Unk_020f56d4.
UNK_0204C114_TABLE(ModelTable, GraphicsNames)
// EVIDENCE: loader func_020598f8 reads "graphics/<name>.pvs" (src/unk_02058474.cpp). Was Unk_020f56cc.
UNK_0204C114_TABLE(PvsTable, GraphicsNames)
// The 11th table, the startup unit's (src/unk_0203df5c.cpp: getInstance 0x0203fcac, ARM; s_instance 0x020f3614).
// ScriptLoader::load and func_0206073c (Thumb, elsewhere) use it.
// EVIDENCE: its loader reads "scripts/%s.lua", "scenes/%s.dcs" (src/unk_020562b4.cpp). Was Unk_020f3614.
UNK_0204C114_TABLE(ScriptTable, ScriptNames)

// The singleton, the tables' constructor (defined outside the class: defined in it, it changes the order of the
// startup unit's template copies).
template <class T>
T* Singleton<T>::s_instance;

template <class T>
inline ResourceTable<T>::ResourceTable() : unk_18(0) {}

template <class T>
T* Singleton<T>::getInstance() {
    if (s_instance == 0) {
        s_instance = new T();
    }
    return s_instance;
}

// The tables' singletons are first referred to in this order: their getInstance copies (0x02050174..0x0205036c)
// come in this order and their s_instance (.bss data_020f56c0..data_020f56e4) in the reverse. The singleton is a
// class of its own because the tables' vector code (0x0204e8cc..) comes in another order (that of the tables'
// classes). This unused function (no code) stands for whatever referred to them so in the original.
// REVISIT: stand-in (no code), like func_tables_0203df5c in src/unk_0203df5c.cpp. Also check whether the
// separate singleton class is the original's design or only a way to get the two orders.
static inline void func_tables() {
    (void)Singleton<ResourceTable<MapCharTable> >::s_instance;
    (void)Singleton<ResourceTable<MapPaletteTable> >::s_instance;
    (void)Singleton<ResourceTable<SpritePaletteTable> >::s_instance;
    (void)Singleton<ResourceTable<MapScreenTable> >::s_instance;
    (void)Singleton<ResourceTable<ModelTable> >::s_instance;
    (void)Singleton<ResourceTable<AnimTable> >::s_instance;
    (void)Singleton<ResourceTable<PvsTable> >::s_instance;
    (void)Singleton<ResourceTable<SpriteAnimTable> >::s_instance;
    (void)Singleton<ResourceTable<SpriteCellTable> >::s_instance;
    (void)Singleton<ResourceTable<SpriteCharTable> >::s_instance;
}


// The tables' objects (only what this unit uses), named after their loaders.
#include "unk_02054d08.h"
#include "unk_020711d4.h"
#include "unk_0207179c.h"
#include "unk_02071cc4.h"
// EVIDENCE: the part of SpritePalette (src/unk_0207a1a4.cpp) this unit reads: unk_14 its palette data
//   (copySpritePalette, setSpritePalette). A view under its own name: that file includes this header.
//   Was Unk_0207a1c8.
struct SpritePaletteView : Resource<SpriteNames> {
    u8 unk_09[0xb];
    Unk_0204701c_Data* unk_14;
};
#include "unk_020598f8.h"

// EVIDENCE: a handle of ModelTable (unk_B74, vf52). Was Unk_020dd464_B74.
typedef ResourceHandle<ModelTable> ModelHandle;

// A row of 16 words (0x608, 0x688: [2][16]).
typedef s32 Unk_020dd464_608[16];
// Palette numbers by colour, main and sub screen (0x78c[2][4]).
typedef s32 Unk_020dd464_78C[4];

// vf80's argument (the draw list's elements of type 1) and what it makes for it (0x78 bytes from the pool
// visual3dContextPool; the constructor is ARM code at 0x020738a0). A view: the class is in src/unk_02071d9c.cpp.
#include "unk_020559dc.h"
struct Visual3dContext {
    u8 unk_00[0x8];
    s32 unk_08;  // the id it was made for (the frame code remakes it when the element's unk_1C differs)
    u8 unk_0C[0x6c];
    Visual3dContext(NameId<GraphicsNames> id, Visual3d* p);
};

// vf74's argument and what it makes (0xe0 bytes from the pool mapContextPool; the constructor is ARM code at
// 0x02080778).
struct Visual2dMap;
struct Visual2dTileMapContext {
    u8 unk_00[0xe0];
    Visual2dTileMapContext(void* a, Visual2dMap* p);
};
// The draw list's elements of type 3 (src/unk_02047bfc.h).
#include "unk_02047bfc.h"
// Elements of type 4.
struct Unk_02057a08_E4 {
    u8 unk_00[0x34];
    u8 drawImmediately;
};

// vf59's first argument: +0x0c made on first use, from +0x38.
struct Visual2dTileMapContextAffine {
    Visual2dTileMapContextAffine(void* a, void* b, int c);
    u8 unk_00[0x80];
};
extern "C" Unk_020fbef4 affineMapContextPool;
struct Unk_020486a8_A {
    u8 unk_00[0xc];
    Visual2dTileMapContextAffine* unk_0C;
    u8 unk_10[0x28];
    u8 unk_38[1];

    // EVIDENCE: makes (once) the element's Visual2dTileMapContextAffine (forSprites: 1), as
    //   Visual2dSprite::getContext. Was getUnk0C.
    Visual2dTileMapContextAffine* getContext() {
        Visual2dTileMapContextAffine* p = unk_0C;
        if (p == 0) {
            p = new (affineMapContextPool) Visual2dTileMapContextAffine(unk_38, this, 1);
            unk_0C = p;
        }
        return p;
    }
};

// The vector code comes in the order the file first needs the vectors' classes: std::vector<u32>'s reallocate_copy
// (0x0204e844), then MapPaletteTable's table (0x0204e8cc.., needed by Unk_027e04b0 below), then the manager's other
// vectors. Nothing in this unit needs std::vector<u32> before the manager does; this unused function (no code)
// stands for what did (a header, probably).
// REVISIT: stand-in for whatever first needed std::vector<u32> in the original (a header?).
static inline void func_u32() { (void)sizeof(std::vector<u32>); }

// Three palette transfers (DTCM, 0x027e04b0): 0x02047ffc runs those with unk_00 == 0x200 (copies unk_10 bytes from
// unk_04 to unk_08 and sets unk_14).
struct Unk_027e04b0 {
    s32 unk_00;
    void* unk_04;
    u16* unk_08;
    s32 unk_0C;
    u32 unk_10;
    u8 unk_14;
    ResourceTable<MapPaletteTable>::Handle unk_18;
};
template <class T> struct GraphicsManagerHolder;
struct GraphicsManagerBase;
extern "C" GraphicsManagerBase* graphicsManager;

// EVIDENCE: its constructor points graphicsManager at the object and its destructor clears it (src/unk_02046e5c.cpp);
//   GraphicsManagerBase's base. Was Unk_020dd714_T.
template <class T>
struct GraphicsManagerHolder {
    GraphicsManagerHolder();
    virtual ~GraphicsManagerHolder();
};

// EVIDENCE: the abstract base of GraphicsManager (79 pure slots); graphicsManager points to the manager through it.
//   Was Unk_020dd5c8.
struct GraphicsManagerBase : GraphicsManagerHolder<GraphicsManagerBase> {
    u8 unk_04;
    u8 unk_05;
    GraphicsManagerBase();
    virtual void vf2(int mode) = 0;
    virtual u32 vf3() = 0;
    // EVIDENCE: GX_SetDispSelect(v ? GX_DISP_SELECT_SUB_MAIN : GX_DISP_SELECT_MAIN_SUB): the main engine's picture on
    //   the bottom screen when v (unk_90F keeps the setting). Was vf4.
    virtual void setMainOnBottom(u8 v) = 0;
    virtual u8 vf5() = 0;
    virtual BOOL vf6(u32 a, const VecFx32* pWorld, int* px, int* py) = 0;
    virtual BOOL vf7(u32 a, int px, int py, VecFx32* pNear, VecFx32* pFar) = 0;
    virtual void vf8(u8 v) = 0;
    // EVIDENCE: G3X_SetClearColor from the colour (each component / 0x84). Was vf9.
    virtual void setClearColor(const Unk_020dd464_7B8* c) = 0;
    virtual void vf10(int i, const VecFx32* a, const Unk_020dd464_7B8* b) = 0;
    virtual void vf11(u8 v) = 0;
    virtual u32 vf12() = 0;
    virtual u32 vf13() = 0;
    virtual u32 vf14() = 0;
    virtual int vf15() = 0;
    // EVIDENCE: vsnprintf, then each character's glyph slot (unk_734, the font) at x, y in the main screen's text
    //   map (data_020f46c0, palettes unk_78C[0]). Was vf16.
    // NOTE: vf17 and vf19 are the same at y + 32 (main, sub); what those 32 rows are for is not known.
    virtual void printMain(int x, int y, int color, const char* fmt, ...) = 0;
    virtual void vf17(int x, int y, int color, const char* fmt, ...) = 0;
    // EVIDENCE: printMain for the sub screen's text map (data_020f36c0, palettes unk_78C[1]). Was vf18.
    virtual void printSub(int x, int y, int color, const char* fmt, ...) = 0;
    virtual void vf19(int x, int y, int color, const char* fmt, ...) = 0;
    // EVIDENCE: recolours the font's characters with the colour's 4-bit index and copies them to the screen's
    //   character area. Was vf20.
    virtual void setTextColor(u32 color, int sel) = 0;
    // EVIDENCE: printMain at x = 16 - length / 2. Was vf21.
    virtual void printMainCentered(int y, int color, const char* fmt, ...) = 0;
    // EVIDENCE: printSub at x = 16 - length / 2. Was vf22.
    virtual void printSubCentered(int y, int color, const char* fmt, ...) = 0;
    virtual void vf23(s32 a, s32 b) = 0;
    virtual void vf24(s32 a, s32 b) = 0;
    virtual void vf25(u8 v) = 0;
    virtual void vf26(u8 v) = 0;
    virtual void vf27(int a) = 0;
    virtual void vf28(int a) = 0;
    virtual void vf29(int a) = 0;
    virtual void vf30(int a) = 0;
    // EVIDENCE: TRUE when ModelTable has it loaded or "graphics/<name>.pvs" or ".nsbmd" exists (vf1 of the file
    //   system). Was vf31.
    virtual BOOL modelExists(const NameId<GraphicsNames>& k) = 0;
    // EVIDENCE: TRUE when AnimTable has it loaded or "graphics/<name>.nsbca" exists. Was vf32.
    virtual BOOL animExists(const NameId<AnimNames>& k) = 0;
    // EVIDENCE: get on PvsTable and ModelTable (makes the objects). Was vf33.
    virtual void loadModel(const NameId<GraphicsNames>& k, BOOL flag) = 0;
    // EVIDENCE: get on AnimTable. Was vf34.
    virtual void loadAnim(const NameId<AnimNames>& k) = 0;
    // EVIDENCE: get on ModelTable for each model the name's PvsData lists (and its TextureBatch). Was vf35.
    virtual void loadPvsModels(const NameId<GraphicsNames>& k) = 0;
    // EVIDENCE: get on MapScreenTable and MapCharTable, and MapPaletteTable when flag. Was vf36.
    virtual void loadMap(const NameId<MapNames>& k, BOOL flag) = 0;
    // EVIDENCE: get on SpritePaletteTable. Was vf37.
    virtual void loadSpritePalette(const NameId<SpriteNames>& k) = 0;
    // EVIDENCE: get on SpriteCellTable and SpriteCharTable. Was vf38.
    virtual void loadSprite(const NameId<SpriteNames>& k) = 0;
    // EVIDENCE: ResourceTable::release of the PvsData's models, then of the name in ModelTable and PvsTable.
    //   Was vf39.
    virtual void releaseModel(const NameId<GraphicsNames>& k) = 0;
    // EVIDENCE: releaseAll on ModelTable and PvsTable. Was vf40.
    virtual void releaseAllModels() = 0;
    // EVIDENCE: release of the name in AnimTable. Was vf41.
    virtual void releaseAnim(const NameId<AnimNames>& k) = 0;
    // EVIDENCE: releaseAll on AnimTable. Was vf42.
    virtual void releaseAllAnims() = 0;
    // EVIDENCE: releaseAllMaps, then releaseAll on the four sprite tables. Was vf43.
    virtual void releaseAll2d() = 0;
    // EVIDENCE: releaseAll on the three map tables. Was vf44.
    virtual void releaseAllMaps() = 0;
    // EVIDENCE: stores (a, b, c, d) in unk_8A8[sub] for the frame code's G2_SetBlendAlpha / G2S_SetBlendAlpha (main
    //   or sub engine; BackgroundFader's cross-fades). Was vf45.
    virtual void setBlendAlpha(u32 a, s32 b, s32 c, s32 d, u8 sub) = 0;
    // EVIDENCE: stores the planes a and brightness b in unk_8A8[sub] for the frame code's G2_SetBlendBrightness /
    //   G2S_SetBlendBrightness (BrightnessFade calls it per screen). Was vf46.
    virtual void setBrightness(u32 a, s32 b, BOOL sub) = 0;
    virtual void vf47(u8 a, u8 b) = 0;
    virtual void vf48(u32 i, u8 a, Unk_020dd464_7B8 b, Unk_020dd464_7B8 c, Unk_020dd464_7B8 d) = 0;
    virtual void vf49(u32 a, Unk_020dd464_7B8 color, s32 b, int c) = 0;
    // EVIDENCE: keeps the n sprites in unk_87C (the loading animation vblankHandler steps) and draws them;
    //   Application::showLoadingScreen passes the "FrontEnd/cell/loading" sprites, (0, 0, 0, 1) to stop. Was vf50.
    virtual void setLoadingSprites(Visual2dSprite** objs, u32 n, int mode, u8 flag) = 0;
    virtual void vf51(int i, s32 v) = 0;  // v is stored as a u16; 0x02095fec passes it untruncated
    virtual void vf52(const NameId<GraphicsNames>& k, int b) = 0;
    virtual void vf53() = 0;
    virtual BOOL vf54(const NameId<GraphicsNames>& k, VecFx32* out) = 0;
    virtual void vf55(Visual2dSprite* obj, u32 a) = 0;
    virtual void vf56(const VecFx32* pos) = 0;
    virtual void vf57(const VecFx32* a, const VecFx32* b) = 0;
    virtual void vf58() = 0;
    virtual void vf59(Unk_020486a8_A* a, Visual2dSprite* b, u32 c, u8 d) = 0;
    virtual void vf60(Visual2dSprite* obj, u32 a, u32 b) = 0;
    virtual void vf61(int i) = 0;
    virtual void vf62(const VecFx32* pos, u32 a, int i) = 0;
    virtual void vf63(u32 a, u32 b, int i) = 0;
    virtual int vf64(const VecFx32* pos, int i) = 0;
    virtual void vf65(const u8* str, s32 a, s32 b, s32 c, u8 d, s32 e) = 0;
    virtual void vf66(s32 v) = 0;
    virtual void vf67(u32 a, int b, const NameId<MapNames>& id, u8 sub) = 0;
    virtual void vf68() = 0;
    virtual void vf69(BOOL sub, int start, int count, const void* src) = 0;
    // EVIDENCE: copies count colours from start of the name's SpritePaletteTable palette to dst. Was vf70.
    virtual BOOL copySpritePalette(const NameId<SpriteNames>& id, void* dst, int start, int count) = 0;
    // EVIDENCE: the same from MapPaletteTable. Was vf71.
    virtual BOOL copyMapPalette(const NameId<MapNames>& id, void* dst, int start, int count) = 0;
    // EVIDENCE: copies the name's sprite palette (SpritePaletteTable, 0x200 bytes) into the screen's OBJ palette
    //   (unk_06C[which]) and marks it (data_027e089c / data_027e08a0 = 2); callers pass ".../cell/..." names per
    //   screen ("HUD/cell/HUD_UI_palette", "Editor/cell/EditorTop"). Was vf72.
    virtual void setSpritePalette(const NameId<SpriteNames>& id, int which) = 0;
    // EVIDENCE: clears setSpritePalette's mark for the screen (data_027e089c / data_027e08a0 = 0). Was vf73.
    virtual void clearSpritePalette(BOOL which) = 0;
    virtual void vf74(Visual2dMap* p, u32 i, u16 v) = 0;
    virtual u8 vf75() = 0;
    virtual BOOL vf76() = 0;
    virtual u8 vf77() = 0;
    virtual void vf78(u8 v) = 0;
    virtual void vf79(const NameId<GraphicsNames>& id) = 0;
    virtual void vf80(Visual3d* p) = 0;
};

// EVIDENCE: the graphics manager: loads and releases models, animations, 2D maps and sprites through the resource
//   tables (loadModel.., releaseAll..), keeps the screens' palettes and character areas, prints text (printMain)
//   and draws the frame (func_01ff897c, each frame from NitroMain). Was Unk_020dd464.
struct GraphicsManager : GraphicsManagerBase {
    u32 unk_008;
    u8 unk_00C;
    u8 unk_00D[0x3];
    u32 unk_010;
    u8 unk_014[2];
    u8 unk_016[0x2];
    std::vector<u32> unk_018;
    std::vector<u32> unk_024;
    std::vector<u32> unk_030;
    std::vector<u32> unk_03C;
    std::vector<Unk_020dd464_48> unk_048;
    std::vector<Unk_020dd464_48> unk_054;
    std::vector<u32> unk_060;
    Unk_0207841c unk_06C[2];
    Unk_0207841c unk_294[2];
    Unk_02077d68 unk_4BC[6];
    Unk_02077d68* unk_5DC[4];
    Unk_02077d68* unk_5EC[4];
    u8 unk_5FC[0xc];
    Unk_020dd464_608 unk_608[2];
    Unk_020dd464_608 unk_688[2];
    u16 unk_708[2];
    u8 unk_70C;
    u8 unk_70D;
    u8 unk_70E[0x2];
    Unk_0207a648 unk_710[2];
    Unk_0203fb84_T<MapScreen> unk_730;
    Unk_0203fb84_T<MapCharacters> unk_734;
    Unk_0203fb84_T<MapPalette> unk_738;
    u32 unk_73C;
    u8* unk_740;
    u32 unk_744;
    s32 unk_748;
    u8* unk_74C;
    u8* unk_750;
    u32 unk_754;
    u32 unk_758;
    u32 unk_75C;
    u32 unk_760;
    f32 unk_764;
    u8 unk_768;
    u8 unk_769;
    u8 unk_76A[0x2];
    s32 unk_76C;
    s32 unk_770;
    s32 unk_774;
    s32 unk_778;
    s32 unk_77C;
    s32 unk_780;
    u8 unk_784;
    u8 unk_785;
    u8 unk_786[0x2];
    u32 unk_788;
    Unk_020dd464_78C unk_78C[2];
    s32 unk_7AC;
    s32 unk_7B0;
    u8 unk_7B4;
    u8 unk_7B5;
    u8 unk_7B6;
    u8 unk_7B7[0x1];
    Unk_020dd464_7B8 unk_7B8[4];
    Unk_020dd464_7B8 unk_7F8[4];
    Unk_020dd464_7B8 unk_838[4];
    u8 unk_878[4];
    Unk_0203fb84_T<Visual2dSprite> unk_87C[8];
    s32 unk_89C;
    u16 unk_8A0;
    u8 unk_8A2[0x2];
    u32 unk_8A4;
    Unk_020dd464_8A8 unk_8A8[2];
    u8 unk_8D0[2];
    u8 unk_8D2[0x2];
    s32 unk_8D4;
    s32 unk_8D8;
    s32 unk_8DC;
    s32 unk_8E0;
    u8 unk_8E4[2];
    u8 unk_8E6[2];
    u8* unk_8E8;
    u16* unk_8EC;
    s32 unk_8F0;
    s32 unk_8F4;
    s32 unk_8F8;
    s32 unk_8FC;
    u8 unk_900;
    u8 unk_901[0x3];
    Visual2dTileMapContextExtended* unk_904[2];
    u8 unk_90C;
    u8 unk_90D;
    u8 unk_90E;
    u8 unk_90F;
    const volatile u8* unk_910;
    u8 unk_914[0x100];
    u8 unk_A14;
    u8 unk_A15[0x3];
    volatile s32 unk_A18;
    s32 unk_A1C;
    s32 unk_A20;
    s32 unk_A24;
    volatile s32 unk_A28;
    s32 unk_A2C;
    u8 unk_A30;
    u8 unk_A31;
    u8 unk_A32;
    u8 unk_A33[0x1];
    Unk_020dd464_A34 unk_A34[8];
    std::vector<ModelHandle> unk_B74;
    GraphicsManager();
    virtual ~GraphicsManager();
    virtual void vf2(int mode);
    virtual u32 vf3();
    virtual void setMainOnBottom(u8 v);
    virtual u8 vf5();
    virtual BOOL vf6(u32 a, const VecFx32* pWorld, int* px, int* py);
    virtual BOOL vf7(u32 a, int px, int py, VecFx32* pNear, VecFx32* pFar);
    virtual void vf8(u8 v);
    virtual void setClearColor(const Unk_020dd464_7B8* c);
    virtual void vf10(int i, const VecFx32* a, const Unk_020dd464_7B8* b);
    virtual void vf11(u8 v);
    virtual u32 vf12();
    virtual u32 vf13();
    virtual u32 vf14();
    virtual int vf15();
    virtual void printMain(int x, int y, int color, const char* fmt, ...);
    virtual void vf17(int x, int y, int color, const char* fmt, ...);
    virtual void printSub(int x, int y, int color, const char* fmt, ...);
    virtual void vf19(int x, int y, int color, const char* fmt, ...);
    virtual void setTextColor(u32 color, int sel);
    virtual void printMainCentered(int y, int color, const char* fmt, ...);
    virtual void printSubCentered(int y, int color, const char* fmt, ...);
    virtual void vf23(s32 a, s32 b);
    virtual void vf24(s32 a, s32 b);
    virtual void vf25(u8 v);
    virtual void vf26(u8 v);
    virtual void vf27(int a);
    virtual void vf28(int a);
    virtual void vf29(int a);
    virtual void vf30(int a);
    virtual BOOL modelExists(const NameId<GraphicsNames>& k);
    virtual BOOL animExists(const NameId<AnimNames>& k);
    virtual void loadModel(const NameId<GraphicsNames>& k, BOOL flag);
    virtual void loadAnim(const NameId<AnimNames>& k);
    virtual void loadPvsModels(const NameId<GraphicsNames>& k);
    virtual void loadMap(const NameId<MapNames>& k, BOOL flag);
    virtual void loadSpritePalette(const NameId<SpriteNames>& k);
    virtual void loadSprite(const NameId<SpriteNames>& k);
    virtual void releaseModel(const NameId<GraphicsNames>& k);
    virtual void releaseAllModels();
    virtual void releaseAnim(const NameId<AnimNames>& k);
    virtual void releaseAllAnims();
    virtual void releaseAll2d();
    virtual void releaseAllMaps();
    virtual void setBlendAlpha(u32 a, s32 b, s32 c, s32 d, u8 sub);
    virtual void setBrightness(u32 a, s32 b, BOOL sub);
    virtual void vf47(u8 a, u8 b);
    virtual void vf48(u32 i, u8 a, Unk_020dd464_7B8 b, Unk_020dd464_7B8 c, Unk_020dd464_7B8 d);
    virtual void vf49(u32 a, Unk_020dd464_7B8 color, s32 b, int c);
    virtual void setLoadingSprites(Visual2dSprite** objs, u32 n, int mode, u8 flag);
    virtual void vf51(int i, s32 v);
    virtual void vf52(const NameId<GraphicsNames>& k, int b);
    virtual void vf53();
    virtual BOOL vf54(const NameId<GraphicsNames>& k, VecFx32* out);
    virtual void vf55(Visual2dSprite* obj, u32 a);
    virtual void vf56(const VecFx32* pos);
    virtual void vf57(const VecFx32* a, const VecFx32* b);
    virtual void vf58();
    virtual void vf59(Unk_020486a8_A* a, Visual2dSprite* b, u32 c, u8 d);
    virtual void vf60(Visual2dSprite* obj, u32 a, u32 b);
    virtual void vf61(int i);
    virtual void vf62(const VecFx32* pos, u32 a, int i);
    virtual void vf63(u32 a, u32 b, int i);
    virtual int vf64(const VecFx32* pos, int i);
    virtual void vf65(const u8* str, s32 a, s32 b, s32 c, u8 d, s32 e);
    virtual void vf66(s32 v);
    virtual void vf67(u32 a, int b, const NameId<MapNames>& id, u8 sub);
    virtual void vf68();
    virtual void vf69(BOOL sub, int start, int count, const void* src);
    virtual BOOL copySpritePalette(const NameId<SpriteNames>& id, void* dst, int start, int count);
    virtual BOOL copyMapPalette(const NameId<MapNames>& id, void* dst, int start, int count);
    virtual void setSpritePalette(const NameId<SpriteNames>& id, int which);
    virtual void clearSpritePalette(BOOL which);
    virtual void vf74(Visual2dMap* p, u32 i, u16 v);
    virtual u8 vf75();
    virtual BOOL vf76();
    virtual u8 vf77();
    virtual void vf78(u8 v);
    virtual void vf79(const NameId<GraphicsNames>& id);
    virtual void vf80(Visual3d* p);
    virtual u8 vf81();
    virtual u8 vf82();
    void func_01ff8484(Camera* c, Layer* v);
    void func_01ff897c();
    u8 func_02047d24(int i);
    void func_02047d30();
    void func_02047ffc();
    BOOL func_020485b0();
    void func_02048714();
    void func_02049140();
    void func_02049744_inl(int s, int a);
    void func_020498cc();
    void func_020499d8();
    u8 func_02049bd8(u32 i, Unk_020dd464_7B8* a, Unk_020dd464_7B8* b, Unk_020dd464_7B8* c);
    void func_0204ab30();
    Unk_0207a648* func_0204abd0(int i);
    Unk_0207841c* func_0204abe0(int i);
    Unk_0207841c* func_0204abf0(int i);
    Unk_02077d68* func_0204ac04(int a, int i);
    void func_0204ae04(u32 x);
    void func_0204ae7c(u32 x);
    void func_0204d574();
    BOOL func_0204d8e4();
};
