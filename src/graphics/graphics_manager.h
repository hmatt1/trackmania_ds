// Classes of src/graphics/graphics_manager.cpp: the graphics manager GraphicsManager, its bases, the resource-table template and
// the types their members hold.
#ifndef GRAPHICS_MANAGER_H
#define GRAPHICS_MANAGER_H

#include <nitro/types.h>
#include <nitro/fx/fx.h>
#include <string.h>

#include <vector>

#include "ref_counted.h"

#include <list>
#include <string>
#include "name_table.h"

struct ObjectPool;
extern "C" void* poolAlloc(ObjectPool* pool, u32 size, u32 blockSize);

inline void* operator new(size_t size, ObjectPool& pool) {
    return poolAlloc(&pool, size, size);
}

extern "C" ObjectPool spritePool;  // the pool of Visual2dSprite objects

struct Layer;  // src/core/application.h
struct Camera;  // src/core/application.h
extern "C" u32 layerGetVisualCount(Layer* self);

// ---- element types defined elsewhere (their constructors/destructors are other files' functions) ----

// Palettes (0x06c: OBJ, 0x294: BG; [0] main, [1] sub).
#include "palette_slots.h"

// Character areas (0x4bc[6]).
#include "char_area.h"

// OBJ VRAM allocators (0x710[2]).
#include "obj_vram_allocator.h"

// ---- the counted objects at 0x730, 0x734, 0x738 (made by loadFont; named after their constructors) ----
struct MapScreen;  // src/resources/map_screen.h
struct MapCharacters;  // the font: src/resources/map_characters.h
struct MapPalette;  // src/resources/map_palette.h

// Made by setDisplayMode from the pool extendedMapContextPool (0x30 bytes, deleted through a virtual destructor). A light view of the
// class of src/graphics/visual2d_tile_map_context_extended.h (the bitmap BG of each screen).
struct Visual2dTileMapContextExtended {
    Visual2dTileMapContextExtended(int bg);
    virtual ~Visual2dTileMapContextExtended();
    u8 unk_04[0x2c];
};

// What Visual2dSprite::getContext makes. src/graphics/visual2d_sprite_context_fast.cpp has the whole class and defines UNK_02084368_FULL.
// REVISIT: the two declarations of one class; it belongs in a header of its own.
#ifndef UNK_02084368_FULL
struct Visual2dSpriteContextFast {
    Visual2dSpriteContextFast(void* cellsName, void* sprite_);
    void* getCell();  // the cell (NNSG2dCellData) of the element's cell index
    void getCellChars(u8** chr, u32* size);
    void freeVram();
    void stampCell(const fx32* position, u16* screen_, u8* chars_);
    void drawSprite();  // ITCM
    u8 unk_00[0x38];
    s32 vramOffset;  // See src/graphics/visual2d_sprite_context_fast.cpp (-1: the ITCM frame code does not call freeVram for it). Was unk_38.
    u8 unk_3C[0x14];
};
#else
struct Visual2dSpriteContextFast;
#endif
extern "C" ObjectPool spriteContextPool;
#include "visual2d_sprite.h"
#ifndef UNK_02084368_FULL
inline Visual2dSpriteContextFast* Visual2dSprite::getContext() {
    Visual2dSpriteContextFast* context_ = (Visual2dSpriteContextFast*)context;  // the base's context holds what the graphics manager made
    if (context_ == 0) {
        context_ = new (spriteContextPool) Visual2dSpriteContextFast(&cellsName, this);
        context = (VisualContext*)context_;
    }
    return context_;
}
#endif

// Four fx32 (colours: 0x02049b78 turns one into a GXRgb dividing each by 0x84); the constructor makes each 1.0.
// EVIDENCE: an RGBA colour in fx32 (1.0 = full): setClearColor, setLight, setFog and Model's material colours turn
//   unk_00..unk_08 into GX_RGB(r / 0x84, g / 0x84, b / 0x84); setClearColor uses unk_0C as the alpha (* 31).
//   Was Unk_020dd464_7B8.
struct FxColor {
    fx32 r;  // EVIDENCE: GX_RGB's red (r / 0x84) in setClearColor, setLight, setFog and Model's material colours. Was unk_00.
    fx32 g;  // EVIDENCE: GX_RGB's green (g / 0x84), as r. Was unk_04.
    fx32 b;  // EVIDENCE: GX_RGB's blue (b / 0x84), as r. Was unk_08.
    fx32 a;  // EVIDENCE: setClearColor's alpha (a * 31 / 0x1000 into G3X_SetClearColor). Was unk_0C.
    FxColor() : r(0x1000), g(0x1000), b(0x1000), a(0x1000) {}
    FxColor(fx32 red, fx32 green, fx32 blue, fx32 alpha) : r(red), g(green), b(blue), a(alpha) {}
};

// Blend settings (0x8a8, 0x8bc): the ITCM frame code passes plane1..ev2 to G2x_SetBlendAlpha_ when alphaPending,
// plane1 and plane2OrBrightness to G2x_SetBlendBrightness when brightnessPending.
// EVIDENCE: one engine's pending G2_SetBlendAlpha / G2_SetBlendBrightness arguments (setBlendAlpha, setBrightness;
//   drawFrame applies and clears them). Was Unk_020dd464_8A8.
struct BlendSettings {
    u32 plane1;  // EVIDENCE: G2_SetBlendAlpha's plane1 (setBlendAlpha's plane1), or G2_SetBlendBrightness's plane (setBrightness's plane). Was unk_00.
    s32 plane2OrBrightness;  // EVIDENCE: G2_SetBlendAlpha's plane2 (setBlendAlpha's plane2), or G2_SetBlendBrightness's brightness (setBrightness's brightness). Was unk_04.
    s32 ev1;  // EVIDENCE: G2_SetBlendAlpha's ev1 (setBlendAlpha's ev1Percent * 16 / 100). Was unk_08.
    s32 ev2;  // EVIDENCE: G2_SetBlendAlpha's ev2 (setBlendAlpha's ev2Percent * 16 / 100). Was unk_0C.
    u8 alphaPending;  // EVIDENCE: set by setBlendAlpha; the frame code calls G2_SetBlendAlpha / G2S_SetBlendAlpha and clears it. Was unk_10.
    u8 brightnessPending;  // EVIDENCE: set by setBrightness; the frame code calls G2_SetBlendBrightness / G2S_ and clears it. Was unk_11.
    BlendSettings() : alphaPending(0), brightnessPending(0) {}
};

// 0xa34[8]: pending palette copies (queuePaletteCopy adds, onVBlank copies size bytes from unk_04 to dst).
// EVIDENCE: queuePaletteCopy's slot: colours for palette RAM copied at the next VBlank (onVBlank). Was Unk_020dd464_A34.
struct PaletteCopy {
    u16* dst;  // EVIDENCE: the palette RAM address queuePaletteCopy was given (0x05000200 / 0x05000600 + start). Was unk_00.
    u8 colors[0x20];  // EVIDENCE: the colours (count * 2 bytes) queuePaletteCopy memcpys in, later MIi_CpuCopy16'd to dst. Was unk_04.
    u32 size;  // EVIDENCE: count * 2 bytes; 0 when the slot is free (onVBlank clears it after the copy). Was unk_24.
};

// sortedSprites/unsortedSprites: the 0x87c objects to draw, which the ITCM frame code pushes and sorts by their byte +0x4a (std::sort
// on sortedSprites: 0x01ff95f4 in ITCM, its helpers 0x02050404..0x02050830 here). Not std::vector<T*>: their reserve,
// push_back and destructor are copies of their own (0x0204eb60, 0x0204eb3c, 0x0204eb18). The sort helpers need the
// constructor (the swaps keep their temporary on the stack) and the compare through an int (signed compare); with a
// plain struct or a u8 compare they differ.
// EVIDENCE: sortedSprites' element: a sprite, ordered by Visual2dSprite::getDepth (std::sort in drawFrame).
//   Was Unk_020dd464_48.
struct SpriteSortEntry {
    Visual2dSprite* sprite;  // EVIDENCE: the sprite drawFrame pushes; operator< compares its getDepth. Was unk_00.
    SpriteSortEntry(Visual2dSprite* sprite_) : sprite(sprite_) {}
    bool operator<(const SpriteSortEntry& o) const { return sprite->getDepth() < o.sprite->getDepth(); }
};

// ======== the resource tables (one class template, ten singletons) ========

// The tables' list entries (8 bytes); one type for all tables. The constructor from two references is 0x0204f008
// (as std::pair's); with it list::insert (0x02050108) copies the entry as the ROM does.
// EVIDENCE: ResourceTable::loadedList's element: index is the entry's index (addLoaded pushes (index, 0); releaseAll
//   releases entries.at(index)); ResourceEntry::listPos points at it. Was Unk_020f3614_0C.
struct ResourceListEntry {
    u32 index;  // EVIDENCE: the entry's index in ResourceTable::entries (addLoaded; releaseAll releases entries.at(index)). Was unk_00.
    u32 unk_04;  // NOTE: addLoaded always passes 0; nothing reads it.
    ResourceListEntry(const u32& index_, const u32& b) : index(index_), unk_04(b) {}
};

// The tables' counted objects, one class per tag (the vtables 0x020dddf0 and 0x020dd9ec of classes derived from
// it have slots 2..4 pure, slot 5 0x0204ce98 / 0x02047294, slot 6 0x0204d128 / 0x0204d3b0).
// EVIDENCE: what the resource tables hold: a counted object with its name and a loaded flag, made by the table's
//   loader (T::create) and told through onFirstUser/onLastUser when it gains its first user and loses its last
//   (ResourceEntry::addUser, ResourceTable::removeUser). Was Unk_0204ce98_T.
template <class Tag>
struct Resource : virtual RefCounted {
    typedef NameId<Tag> Id;
    Resource() : loaded(0) {}
    virtual ~Resource();
    // EVIDENCE: ResourceEntry::addUser calls it when the entry's user count goes from 0 to 1. Was vf2.
    virtual void onFirstUser() = 0;
    // EVIDENCE: ResourceTable::removeUser calls it when the entry's user count drops to 0. Was vf3.
    virtual void onLastUser() = 0;
    // EVIDENCE: every loader (T::create) calls it right after load succeeded and loaded was set. Was vf4.
    virtual void onLoaded() = 0;
    // EVIDENCE: called when the object is not loaded yet: by addUser when the caller passed flag 0 (most do; the
    //   3D element's 1 and the particle context's TRUE skip it) and by ResourceEntry::finishLoadingIfPending when isLoading.
    //   Empty here and never overridden. Was vf5.
    virtual void finishLoading() {}
    // EVIDENCE: FileResource's returns its loading flag (1 until the loader has called load); finishLoadingIfPending calls
    //   finishLoading when it is TRUE, the 3D element marks a model failed when it is neither loaded nor loading.
    //   Was vf6.
    virtual BOOL isLoading() { return FALSE; }
    Id name;    // EVIDENCE: the name it was loaded by (setName from the entry's name). Was unk_04.
    u8 loaded;  // EVIDENCE: set by the loaders once load succeeded; ResourceHandle::isLoaded. Was unk_08.

    u8 isLoaded() { return loaded; }  // EVIDENCE: returns loaded. Was func_02047290.
    void setName(const Id& name_) { name = name_; }  // EVIDENCE: sets name. Was func_020472d0.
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
    std::list<ResourceListEntry>::iterator listPos;
    RefPtr<Obj> object;  // EVIDENCE: what T::create made. Was unk_0C.

    ResourceEntry() : users(0) {}

    // 0x0204d0f4, 0x0204d37c
    // EVIDENCE: the object exists and is loaded (the table's exists checks, isEntryLoaded). Was func_0204d0f4.
    BOOL isObjectLoaded() { return object.ptr != 0 && object.ptr->loaded != 0; }
    // 0x0204d108, 0x0204d390
    // EVIDENCE: finishLoading on the object when isLoading; the table's exists checks (isEntryLoaded) call it
    //   before isObjectLoaded. Was func_0204d108.
    void finishLoadingIfPending() {
        if (object.ptr != 0 && object.ptr->isLoading()) {
            object.ptr->finishLoading();
        }
    }
    // 0x0204b0c4 and its copies
    // EVIDENCE: drops the object when it has no users, then the name. Was func_0204b0c4.
    void release() {
        if (object != 0 && users == 0) {
            std::list<ResourceListEntry>::iterator it = listPos;
            Table* table = Table::Single::getInstance();
            table->loadedList.erase(it);
            object = 0;
        }
        if (object == 0) {
            name.release();
        }
    }
    // 0x020930c0 (src/core/front_end_mode.cpp): release's first half, telling whether the object is gone.
    // EVIDENCE: as above: drops the object when it has no users; TRUE when there is none. Was func_020930c0.
    BOOL dropUnusedObject() {
        if (object != 0 && users == 0) {
            std::list<ResourceListEntry>::iterator it = listPos;
            Table* table = Table::Single::getInstance();
            table->loadedList.erase(it);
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
    RefPtr<Obj> p;

    ResourceHandle();
    ResourceHandle(const ResourceHandle& o);
    ~ResourceHandle();
    ResourceHandle(const typename Table::Key& k, bool flag, const RefPtr<Obj>& o);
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
    // EVIDENCE: the indices of the entries whose object was made, newest first (addLoaded); releaseAll walks it
    //   from the end. Was unk_0C.
    std::list<ResourceListEntry> loadedList;
    u32 entryHighWater;  // EVIDENCE: makeEntry raises it to the highest index + 1 it has made an entry for. Was unk_18.

    ResourceTable();
    typedef Singleton<ResourceTable> Single;
    static void reserve(u32 count) { Single::getInstance()->entries.reserve(count); }

    // 0x02048584 (MapPaletteTable): an entry's user is gone.
    // EVIDENCE: counts the entry's users down, onLastUser at 0. Was func_02048584.
    void removeUser(const Key& name) {
        Elem& entry = entries.at(name.id + 1);
        entry.users--;
        if (entry.users == 0 && entry.object.ptr != 0) {
            entry.object.ptr->onLastUser();
        }
    }
    // Release every entry, last first (releaseAllModels, releaseAllAnims, releaseAll2d, releaseAllMaps).
    static void releaseAll() {  // EVIDENCE: release on every loaded entry. Was func_releaseAll.
        ResourceTable* table = Single::getInstance();
        std::list<ResourceListEntry>::iterator it = --table->loadedList.end();
        while (it != table->loadedList.end()) {
            std::list<ResourceListEntry>::iterator prev = it;
            --prev;
            table->entries.at(it->index).release();
            it = prev;
        }
    }
    // The same through dropUnusedObject (src/core/front_end_mode.cpp).
    // REVISIT: a twin of releaseAll; whether the original had one function with the other's body is not known.
    // EVIDENCE: dropUnusedObject on every loaded entry, last first (drops objects with no users, keeps the names).
    //   Was func_releaseAll_b.
    static void dropAllUnused() {
        ResourceTable* table = Single::getInstance();
        std::list<ResourceListEntry>::iterator it = --table->loadedList.end();
        while (it != table->loadedList.end()) {
            std::list<ResourceListEntry>::iterator prev = it;
            --prev;
            table->entries.at(it->index).dropUnusedObject();
            it = prev;
        }
    }
    // Release the entry of a name (modelExists, animExists, releaseModel, releaseAnim).
    static void release(const Key& name) {  // EVIDENCE: ResourceEntry::release on the name's entry. Was func_0204d050_b.
        ResourceTable* table = Single::getInstance();
        if (name.hasName()) {
            u32 i = name.tableIndex();
            if (i < table->entries.size()) {
                table->entries.at(i).release();
            }
        }
    }
    // The same on this table (src/lua/script_loader.cpp): inlined, its calls stay calls.
    // REVISIT: a member twin of release only because 0x02060598 uses the table it already has (no second
    // getInstance) while what it calls stays out of line; the original may have had release call this.
    // EVIDENCE: ResourceEntry::release on the name's entry of this table (member form of release, which was
    //   func_0204d050_b). Was func_0204d050_c, then release_c.
    void releaseEntry(const Key& name) {
        if (name.hasName()) {
            u32 i = name.tableIndex();
            if (i < entries.size()) {
                entries.at(i).release();
            }
        }
    }
    // 0x0204d208, 0x0204d490
    // EVIDENCE: the name's entry exists and has a name. Was func_0204d208.
    BOOL hasNamedEntry(const Key& name) {
        BOOL ok = TRUE;
        u32 i = name.tableIndex();
        if (i >= entries.size()) {
            ok = FALSE;
        } else if (!entries.at(i).name.hasName()) {
            ok = FALSE;
        }
        return ok;
    }
    // 0x0204d138, 0x0204d3c0
    // EVIDENCE: grows entries to the name's index and names the entry; called when hasNamedEntry is FALSE. Was
    //   func_0204d138.
    Elem& makeEntry(const Key& name) {
        u32 i = name.tableIndex();
        if (i >= entries.size()) {
            if (i + 1 > entryHighWater) {
                entryHighWater = i + 1;
            }
            if (i + 1 >= entries.capacity()) {
                for (u32 n = 0; n < entries.size(); n++) {
                }
            }
            entries.resize(i + 1);
        }
        Elem& entry = entries.at(i);
        entry.name = name;
        return entry;
    }
    // 0x0204d12c, 0x0204d3b4
    // EVIDENCE: the name's entry. Was func_0204d12c.
    Elem* entryOf(const Key& name) { return &entries.at(name.id + 1); }

    Handle get(const Key& k, bool flag);  // EVIDENCE: the name's entry (made if new) as a handle. Was func_0204c114.
    // EVIDENCE: the animExists/modelExists helper: makes the name's entry if missing, finishes a pending load
    //   (finishLoadingIfPending), then returns isObjectLoaded. Was func_0204d050_a, then animExists_a.
    static BOOL isEntryLoaded(const Key& name) {
        ResourceTable* table = Single::getInstance();
        if (!table->hasNamedEntry(name)) {
            table->makeEntry(name);
        }
        Elem* entry = table->entryOf(name);
        entry->finishLoadingIfPending();
        return entry->isObjectLoaded();
    }
    void addUser(const Key& k, bool flag);  // EVIDENCE: ResourceEntry::addUser on the name's entry. Was func_0204c1d4.
    // EVIDENCE: puts the name's index at the front of loadedList (ResourceEntry::addUser keeps the place in
    //   listPos when the object is made). Was func_0204c04c.
    std::list<ResourceListEntry>::iterator addLoaded(const Key& name) {
        u32 i = name.tableIndex();
        loadedList.push_front(ResourceListEntry(i, 0));
        return loadedList.begin();
    }
};

// The tables: their tag and their object loader (other units' functions). Each is named after the files its loader
// reads (the loader's file has the path); the EVIDENCE comments keep the s_instance each was named after.
#define UNK_0204C114_TABLE(name, tag)                                                                                 \
    struct name {                                                                                                     \
        typedef tag Tag;                                                                                              \
        static RefPtr<Resource<tag> > create(const NameId<tag>& k, BOOL flag);                            \
    };
// EVIDENCE: loader func_02079eb4 reads "graphics/2dsprites/.../<name>.ncgr" (src/resources/sprite_characters.cpp). Was Unk_020f56c0.
UNK_0204C114_TABLE(SpriteCharTable, SpriteNames)
// EVIDENCE: loader func_02079b84 reads "graphics/2dsprites/.../<name>.ncer" (src/resources/sprite_cell_bank.cpp). Was Unk_020f56c4.
UNK_0204C114_TABLE(SpriteCellTable, SpriteNames)
// EVIDENCE: loader func_02079770 reads "graphics/2dsprites/.../<name>.nanr" (src/resources/sprite_anim_bank.cpp). Was Unk_020f56c8.
UNK_0204C114_TABLE(SpriteAnimTable, SpriteNames)
// EVIDENCE: loader func_0207a1c8 reads "graphics/2dsprites/.../<name>.nclr" (src/resources/sprite_palette.cpp). Was Unk_020f56dc.
UNK_0204C114_TABLE(SpritePaletteTable, SpriteNames)
// EVIDENCE: loader func_020718e4 reads "graphics/2dmaps/.../<name>.ncgr" (src/resources/map_characters.cpp). Was Unk_020f56e4.
UNK_0204C114_TABLE(MapCharTable, MapNames)
// EVIDENCE: loader func_020713c8 reads "graphics/2dmaps/.../<name>.nsc" (src/resources/map_screen.cpp). Was Unk_020f56d8.
UNK_0204C114_TABLE(MapScreenTable, MapNames)
// EVIDENCE: loader func_02070e28 reads "graphics/2dmaps/.../<name>.nclr" (src/resources/map_palette.cpp). Was Unk_020f56e0.
UNK_0204C114_TABLE(MapPaletteTable, MapNames)
// EVIDENCE: loader func_02055fa0 reads "graphics/<name>.nsbca" (src/resources/animation.cpp). Was Unk_020f56d0.
UNK_0204C114_TABLE(AnimTable, AnimNames)
// EVIDENCE: loader func_02054d08 reads "graphics/<name>.nsbmd" (src/resources/model_resource.cpp). Was Unk_020f56d4.
UNK_0204C114_TABLE(ModelTable, GraphicsNames)
// EVIDENCE: loader func_020598f8 reads "graphics/<name>.pvs" (src/resources/pvs_data.cpp). Was Unk_020f56cc.
UNK_0204C114_TABLE(PvsTable, GraphicsNames)
// The 11th table, the startup unit's (src/core/application.cpp: getInstance 0x0203fcac, ARM; s_instance 0x020f3614).
// ScriptLoader::load and func_0206073c (Thumb, elsewhere) use it.
// EVIDENCE: its loader reads "scripts/%s.lua", "scenes/%s.dcs" (src/resources/script_file.cpp). Was Unk_020f3614.
UNK_0204C114_TABLE(ScriptTable, ScriptNames)

// The singleton, the tables' constructor (defined outside the class: defined in it, it changes the order of the
// startup unit's template copies).
template <class T>
T* Singleton<T>::s_instance;

template <class T>
inline ResourceTable<T>::ResourceTable() : entryHighWater(0) {}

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
// REVISIT: stand-in (no code), like func_tables_0203df5c in src/core/application.cpp. Also check whether the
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
#include "model_resource.h"
#include "map_palette.h"
#include "map_screen.h"
#include "map_characters.h"
// EVIDENCE: the part of SpritePalette (src/resources/sprite_palette.cpp) this unit reads: paletteData
//   (copySpritePalette, setSpritePalette). A view under its own name: that file includes this header.
//   Was Unk_0207a1c8.
struct SpritePaletteView : Resource<SpriteNames> {
    u8 unk_09[0xb];
    PaletteDataView* paletteData;  // See src/resources/sprite_palette.cpp. Was unk_14.
};
#include "pvs_data.h"

// EVIDENCE: a handle of ModelTable (keptModels, keepModel). Was Unk_020dd464_B74.
typedef ResourceHandle<ModelTable> ModelHandle;

// A row of 16 words (0x608, 0x688: [2][16]).
// Was Unk_020dd464_608.
typedef s32 BgPaletteSlots[16];
// Palette numbers by colour, main and sub screen (0x78c[2][4], textColorPalettes).
// Was Unk_020dd464_78C.
typedef s32 TextColorPaletteSlots[4];

// makeVisual3dContext's argument (the draw list's elements of type 1) and what it makes for it (0x78 bytes from the pool
// visual3dContextPool; the constructor is ARM code at 0x020738a0). A view: the class is in src/graphics/visual3d_context.cpp.
#include "visual3d.h"
struct Visual3dContext {
    u8 unk_00[0x8];
    s32 modelId;  // EVIDENCE: the id it was made for (the frame code remakes it when the element's unk_1C differs). Was unk_08.
    u8 unk_0C[0x6c];
    Visual3dContext(NameId<GraphicsNames> id, Visual3d* visual_);
};

// setMapColor's argument and what it makes (0xe0 bytes from the pool mapContextPool; the constructor is ARM code at
// 0x02080778).
struct Visual2dMap;
struct Visual2dTileMapContext {
    u8 unk_00[0xe0];
    Visual2dTileMapContext(void* unused, Visual2dMap* map_);
};
// The draw list's elements of type 3 (src/graphics/visual2d_map.h).
#include "visual2d_map.h"
// Elements of type 4.
// EVIDENCE: the part of VisualParticle (src/graphics/visual_particle.h: the elements of type 4, pool "elVisualParticle") the
//   frame code reads: drawImmediately at +0x34. Was Unk_02057a08_E4.
struct VisualParticleView {
    u8 unk_00[0x34];
    u8 drawImmediately;
};

// addSpriteToAffineLayer's first argument: +0x0c made on first use, from +0x38.
// EVIDENCE: a view of Visual2dMap (src/graphics/visual2d_map.h): the frame code makes a type 3 element's affine context the
//   same way, from &screenName (+0x38) into context. Was Unk_020486a8_A.
struct Visual2dTileMapContextAffine {
    Visual2dTileMapContextAffine(void* screenName, void* map_, int forSprites_);
    u8 unk_00[0x80];
};
extern "C" ObjectPool affineMapContextPool;
struct Visual2dMapView {
    u8 unk_00[0xc];
    Visual2dTileMapContextAffine* context;  // See src/graphics/visual.h (Visual::context). Was unk_0C.
    u8 unk_10[0x28];
    u8 screenName[1];  // See src/graphics/visual2d_map.h (Visual2dMap::screenName). Was unk_38.

    // EVIDENCE: makes (once) the element's Visual2dTileMapContextAffine (forSprites: 1), as
    //   Visual2dSprite::getContext. Was getUnk0C.
    Visual2dTileMapContextAffine* getContext() {
        Visual2dTileMapContextAffine* context_ = context;
        if (context_ == 0) {
            context_ = new (affineMapContextPool) Visual2dTileMapContextAffine(screenName, this, 1);
            context = context_;
        }
        return context_;
    }
};

// The vector code comes in the order the file first needs the vectors' classes: std::vector<u32>'s reallocate_copy
// (0x0204e844), then MapPaletteTable's table (0x0204e8cc.., needed by LinePaletteTransfer below), then the manager's other
// vectors. Nothing in this unit needs std::vector<u32> before the manager does; this unused function (no code)
// stands for what did (a header, probably).
// REVISIT: stand-in for whatever first needed std::vector<u32> in the original (a header?).
static inline void func_u32() { (void)sizeof(std::vector<u32>); }

// Three palette transfers (DTCM, 0x027e04b0, linePaletteTransfers): onVBlank runs those with line == 0x200 (copies
// size bytes from src to dst and sets done), hblankHandler the others.
// EVIDENCE: what setLinePalette fills and hblankHandler runs: a palette copy due at a scanline. Was Unk_027e04b0.
struct LinePaletteTransfer {
    s32 line;  // EVIDENCE: hblankHandler copies once GX_GetVCount() >= it; 0x200: at VBlank (onVBlank); 0x10000: unused. Was unk_00.
    void* src;  // EVIDENCE: the MapPalette's colours (setLinePalette); 0: free. Was unk_04.
    u16* dst;  // EVIDENCE: the BG palette address, palette paletteIndex. Was unk_08.
    s32 paletteIndex;  // EVIDENCE: setLinePalette's b; dst = BG palette + b * 16. Was unk_0C.
    u32 size;  // EVIDENCE: MIi_CpuCopy16's size (the palette's colour count << 5). Was unk_10.
    u8 done;  // EVIDENCE: set after the copy, cleared each VBlank (onVBlank). Was unk_14.
    ResourceTable<MapPaletteTable>::Handle paletteHandle;  // EVIDENCE: keeps the MapPalette loaded. Was unk_18.
};
template <class T> struct GraphicsManagerHolder;
struct GraphicsManagerBase;
extern "C" GraphicsManagerBase* graphicsManager;

// EVIDENCE: its constructor points graphicsManager at the object and its destructor clears it (src/graphics/graphics_manager.cpp);
//   GraphicsManagerBase's base. Was Unk_020dd714_T.
template <class T>
struct GraphicsManagerHolder {
    GraphicsManagerHolder();
    virtual ~GraphicsManagerHolder();
};

// EVIDENCE: the abstract base of GraphicsManager (79 pure slots); graphicsManager points to the manager through it.
//   Was Unk_020dd5c8.
struct GraphicsManagerBase : GraphicsManagerHolder<GraphicsManagerBase> {
    u8 paused;  // EVIDENCE: while set the frame code does not count frameCount (the models' animation clock); PauseScreen sets it on entering, clears it on leaving. Was unk_04.
    u8 mirrored;  // EVIDENCE: setupCamera concatenates a matrix with row 0 negated when set; the frame code copies it to data_027e049c (the billboards' and particles' mirror flag). Was unk_05.
    GraphicsManagerBase();
    // EVIDENCE: sets up the VRAM banks, BG modes and controls, the character areas, the OBJ VRAM and the texture /
    //   palette VRAM managers for mode 1..7 (GX_SetBankFor*, GX_SetGraphicsMode, G2_SetBGxControl,
    //   NNS_GfdInitLnkTexVramManager); does nothing when displayMode is already mode. Mode 1 has texture VRAM A..C
    //   (initialize), 4 none (menu screens switch to it), 7 VRAM A and B as LCDC. Was vf2.
    virtual void setDisplayMode(int mode) = 0;
    // EVIDENCE: returns displayMode; screens save it before setDisplayMode and restore it after. Was vf3.
    virtual u32 getDisplayMode() = 0;
    // EVIDENCE: GX_SetDispSelect(mainOnBottom_ ? GX_DISP_SELECT_SUB_MAIN : GX_DISP_SELECT_MAIN_SUB): the main engine's picture on
    //   the bottom screen when mainOnBottom_ (mainOnBottom keeps the setting). Was vf4.
    virtual void setMainOnBottom(u8 mainOnBottom_) = 0;
    // EVIDENCE: returns mainOnBottom (setMainOnBottom's setting). Was vf5.
    virtual u8 isMainOnBottom() = 0;
    // EVIDENCE: setupCamera(a), then NNS_G3dWorldPosToScrPos(pWorld, px, py) == 0. Was vf6.
    virtual BOOL worldToScreen(u32 camera, const VecFx32* pWorld, int* px, int* py) = 0;
    // EVIDENCE: setupCamera(a), then NNS_G3dScrPosToWorldLine(px, py, pNear, pFar) == 0 (the editor's touch picking).
    //   Was vf7.
    virtual BOOL screenToWorldLine(u32 camera, int px, int py, VecFx32* pNear, VecFx32* pFar) = 0;
    // EVIDENCE: sets manualSort, which makes the frame code's G3_SwapBuffers use GX_SORTMODE_MANUAL. Was vf8.
    virtual void setManualSort(u8 manualSort_) = 0;
    // EVIDENCE: G3X_SetClearColor from the colour (each component / 0x84). Was vf9.
    virtual void setClearColor(const FxColor* color) = 0;
    // EVIDENCE: NNS_G3dGlbLightVector(lightID, a) and NNS_G3dGlbLightColor(lightID, b as GXRgb); initialize sets the four lights.
    //   Was vf10.
    virtual void setLight(int lightID, const VecFx32* direction, const FxColor* color) = 0;
    // NOTE: stores v in unk_769, which nothing reads.
    virtual void vf11(u8 v) = 0;
    // NOTE: returns unk_76C, which only the constructor writes (0).
    virtual u32 vf12() = 0;
    // EVIDENCE: returns polygonCount (G3X_GetPolygonListRamCount after each swap); RaceTrack lowers its detail above
    //   2000. Was vf13.
    virtual u32 getPolygonCount() = 0;
    // EVIDENCE: returns vertexCount (G3X_GetVtxListRamCount after each swap). Was vf14.
    virtual u32 getVertexCount() = 0;
    // EVIDENCE: heapFreeBytes: the heap's size less dlmallinfo's in-use bytes. Was vf15.
    virtual int getFreeMemory() = 0;
    // EVIDENCE: vsnprintf, then each character's glyph slot (font) at x, y in the main screen's text
    //   map (mainTextMap, palettes textColorPalettes[0]). Was vf16.
    virtual void printMain(int x, int y, int color, const char* fmt, ...) = 0;
    // EVIDENCE: printMain at rows y + 32: the map's second screen block, the right half of a 512-wide BG1 (wideTextMap,
    //   setDisplayMode's 512x256 text screen); updateScrollingText prints there while the scroll is in 0x200..0x2ff.
    //   Was vf17.
    virtual void printMainRight(int x, int y, int color, const char* fmt, ...) = 0;
    // EVIDENCE: printMain for the sub screen's text map (subTextMap, palettes textColorPalettes[1]). Was vf18.
    virtual void printSub(int x, int y, int color, const char* fmt, ...) = 0;
    // EVIDENCE: printSub at rows y + 32, as printMainRight. Was vf19.
    virtual void printSubRight(int x, int y, int color, const char* fmt, ...) = 0;
    // EVIDENCE: recolours the font's characters with the colour's 4-bit index and copies them to the screen's
    //   character area. Was vf20.
    virtual void setTextColor(u32 color, int sel) = 0;
    // EVIDENCE: printMain at x = 16 - length / 2. Was vf21.
    virtual void printMainCentered(int y, int color, const char* fmt, ...) = 0;
    // EVIDENCE: printSub at x = 16 - length / 2. Was vf22.
    virtual void printSubCentered(int y, int color, const char* fmt, ...) = 0;
    // EVIDENCE: keeps (mainTextScrollX_, mainTextScrollY_) for flushTextMaps, which writes them to REG_BG1HOFS/VOFS (0x04000014). Was vf23.
    virtual void setMainTextScroll(s32 mainTextScrollX_, s32 mainTextScrollY_) = 0;
    // EVIDENCE: the same for the sub engine's BG1 (0x04001014). Was vf24.
    virtual void setSubTextScroll(s32 subTextScrollX_, s32 subTextScrollY_) = 0;
    // EVIDENCE: sets autoClearText[0]: flushTextMaps clears the main text map (clearMainText) after loading it. Was vf25.
    virtual void setAutoClearMainText(u8 enabled) = 0;
    // EVIDENCE: the same for the sub text map (clearSubText). Was vf26.
    virtual void setAutoClearSubText(u8 enabled) = 0;
    // EVIDENCE: zeroes 24 rows of mainTextMap (rows 32.. when a: the right half). Was vf27.
    virtual void clearMainText(int a) = 0;
    // EVIDENCE: the same for subTextMap. Was vf28.
    virtual void clearSubText(int a) = 0;
    // EVIDENCE: loadTextColors(0, a): takes four BG palettes for the text colours (the font palette's colours 1..4)
    //   when a, gives them back when not. Was vf29.
    virtual void loadMainTextColors(int load) = 0;
    // EVIDENCE: loadTextColors(1, a). Was vf30.
    virtual void loadSubTextColors(int load) = 0;
    // EVIDENCE: TRUE when ModelTable has it loaded or "graphics/<name>.pvs" or ".nsbmd" exists (vf1 of the file
    //   system). Was vf31.
    virtual BOOL modelExists(const NameId<GraphicsNames>& name) = 0;
    // EVIDENCE: TRUE when AnimTable has it loaded or "graphics/<name>.nsbca" exists. Was vf32.
    virtual BOOL animExists(const NameId<AnimNames>& name) = 0;
    // EVIDENCE: get on PvsTable and ModelTable (makes the objects). Was vf33.
    virtual void loadModel(const NameId<GraphicsNames>& name, BOOL flag) = 0;
    // EVIDENCE: get on AnimTable. Was vf34.
    virtual void loadAnim(const NameId<AnimNames>& name) = 0;
    // EVIDENCE: get on ModelTable for each model the name's PvsData lists (and its TextureBatch). Was vf35.
    virtual void loadPvsModels(const NameId<GraphicsNames>& name) = 0;
    // EVIDENCE: get on MapScreenTable and MapCharTable, and MapPaletteTable when flag. Was vf36.
    virtual void loadMap(const NameId<MapNames>& name, BOOL flag) = 0;
    // EVIDENCE: get on SpritePaletteTable. Was vf37.
    virtual void loadSpritePalette(const NameId<SpriteNames>& name) = 0;
    // EVIDENCE: get on SpriteCellTable and SpriteCharTable. Was vf38.
    virtual void loadSprite(const NameId<SpriteNames>& name) = 0;
    // EVIDENCE: ResourceTable::release of the PvsData's models, then of the name in ModelTable and PvsTable.
    //   Was vf39.
    virtual void releaseModel(const NameId<GraphicsNames>& name) = 0;
    // EVIDENCE: releaseAll on ModelTable and PvsTable. Was vf40.
    virtual void releaseAllModels() = 0;
    // EVIDENCE: release of the name in AnimTable. Was vf41.
    virtual void releaseAnim(const NameId<AnimNames>& name) = 0;
    // EVIDENCE: releaseAll on AnimTable. Was vf42.
    virtual void releaseAllAnims() = 0;
    // EVIDENCE: releaseAllMaps, then releaseAll on the four sprite tables. Was vf43.
    virtual void releaseAll2d() = 0;
    // EVIDENCE: releaseAll on the three map tables. Was vf44.
    virtual void releaseAllMaps() = 0;
    // EVIDENCE: stores (plane1, plane2, ev1Percent, ev2Percent) in blends[sub] for the frame code's G2_SetBlendAlpha /
    //   G2S_SetBlendAlpha (main or sub engine; BackgroundFader's cross-fades); the two blend factors come in percent
    //   (ev = percent * 16 / 100). Was vf45.
    virtual void setBlendAlpha(u32 plane1, s32 plane2, s32 ev1Percent, s32 ev2Percent, u8 sub) = 0;
    // EVIDENCE: stores plane and brightness (>> 8) in blends[sub] for the frame code's G2_SetBlendBrightness /
    //   G2S_SetBlendBrightness (BrightnessFade calls it per screen). Was vf46.
    virtual void setBrightness(u32 plane, s32 brightness, BOOL sub) = 0;
    // EVIDENCE: sets captureEva / captureEvb, the frame code's GX_SetCapture blend factors (eva, evb). Was vf47.
    virtual void setCaptureBlend(u8 captureEva_, u8 captureEvb_) = 0;
    // EVIDENCE: stores ambient b, diffuse c, specular d and light mask a for i (0..3); Model::setupMaterials reads them
    //   back (getMaterialColors) into NNS_G3dMdlSetMdlAmb / Spec / Diff and NNS_G3dMdlSetMdlLightEnableFlag. Was vf48.
    virtual void setMaterialColors(u32 materialIndex, u8 lightFlags, FxColor ambient, FxColor diffuse, FxColor specular) = 0;
    // EVIDENCE: G3X_SetFogColor(color), and keeps fogEnabled_, fogSlope_, fogOffset_ for the frame code's G3X_SetFog(fogEnabled_, ..., slope fogSlope_, offset fogOffset_).
    //   Was vf49.
    virtual void setFog(u32 fogEnabled_, FxColor color, s32 fogSlope_, int fogOffset_) = 0;
    // EVIDENCE: keeps the count sprites in loadingSprites (the loading animation vblankHandler steps) and draws them;
    //   Application::showLoadingScreen passes the "FrontEnd/cell/loading" sprites, (0, 0, 0, 1) to stop. Was vf50.
    virtual void setLoadingSprites(Visual2dSprite** objs, u32 count, int mode, u8 flag) = 0;
    // EVIDENCE: sets loading sprite loadingSpriteIndex's cell to cell (animation off) and redraws it (the link level icon: 10 + level).
    //   Was vf51.
    virtual void setLoadingSpriteCell(int loadingSpriteIndex, s32 cell) = 0;  // cell is stored as a u16; 0x02095fec passes it untruncated
    // EVIDENCE: keeps a ModelTable handle of k in keptModels and binds its textures (modelAcquireTextures); unless b, also
    //   modelFreeTextureData (flushes and frees the model's texture data). Callers keep "particles/spray", "hud/backing", the
    //   cars' LOD models. Was vf52.
    virtual void keepModel(const NameId<GraphicsNames>& name, int keepTextureData) = 0;
    // EVIDENCE: unbinds (modelReleaseTextures) and drops every handle keepModel kept. Was vf53.
    virtual void releaseKeptModels() = 0;
    // EVIDENCE: the model's bounding box size (NNSG3dResMdlInfo boxW, boxH, boxD times posScale). Was vf54.
    virtual BOOL getModelSize(const NameId<GraphicsNames>& name, VecFx32* out) = 0;
    // EVIDENCE: Visual2dSpriteContextFast::stampCell of the sprite into canvasScreen / canvasChars (display mode 6's
    //   sub BG3) and marks the canvas for flushCanvas. Was vf55.
    virtual void stampSpriteOnCanvas(Visual2dSprite* obj, u32 position) = 0;
    // EVIDENCE: zeroes the canvas tile under pos (its 32 bytes in canvasChars). Was vf56.
    virtual void clearCanvasTile(const VecFx32* pos) = 0;
    // EVIDENCE: sets canvasX/Y (a, clamped to 0..0xff000) and canvasOffsetX/Y (b), flushCanvas's scroll. Was vf57.
    virtual void setCanvasScroll(const VecFx32* scroll, const VecFx32* offset) = 0;
    // EVIDENCE: shows sub BG3 and zeroes canvasChars and canvasScreen; setDisplayMode(6) calls it. Was vf58.
    virtual void clearCanvas() = 0;
    // EVIDENCE: addSpriteToAffineMap(a's Visual2dTileMapContextAffine, made on first use, b's sprite context, pos, id):
    //   only for an affine map layer (the free function is the one that copies the sprite). Was vf59, then addSpriteToMap.
    virtual void addSpriteToAffineLayer(Visual2dMapView* map, Visual2dSprite* sprite, u32 pos, u8 id) = 0;
    // EVIDENCE: bitmapBgDrawSprite on the sprite's screen's bitmap BG (bitmapBgs): draws the sprite's cell into the
    //   bitmap at the position a with palette pal (ScrollingTextScreen's frame). Was vf60.
    virtual void drawSpriteToBitmap(Visual2dSprite* obj, u32 pos, u32 pal) = 0;
    // EVIDENCE: bitmapBgClear on bitmapBgs[bitmapBgIndex]: clears the bitmap and hides the BG. Was vf61.
    virtual void clearBitmap(int bitmapBgIndex) = 0;
    // EVIDENCE: bitmapBgSetPixel on bitmapBgs[bitmapBgIndex]: the pixel at pos set to a. Was vf62.
    virtual void setBitmapPixel(const VecFx32* pos, u32 color, int bitmapBgIndex) = 0;
    // EVIDENCE: bitmapBgSetColor on bitmapBgs[bitmapBgIndex]: colour a of its extended palette set to b. Was vf63.
    virtual void setBitmapColor(u32 paletteIndex, u32 color, int bitmapBgIndex) = 0;
    // EVIDENCE: bitmapBgGetPixel on bitmapBgs[bitmapBgIndex]: the pixel at pos. Was vf64.
    virtual int getBitmapPixel(const VecFx32* pos, int bitmapBgIndex) = 0;
    // EVIDENCE: copies str to scrollText and starts the BG1 text scrolling in from the right (scrollTextColor_, row scrollTextY_,
    //   speed scrollTextSpeed_, loop scrollTextLoop_, vertical offset scrollTextOffsetY_); updateScrollingText prints it a character per 8 pixels. Empty: stops. Was vf65.
    virtual void startScrollingText(const u8* str, s32 scrollTextColor_, s32 scrollTextY_, s32 scrollTextSpeed_, u8 scrollTextLoop_, s32 scrollTextOffsetY_) = 0;
    // EVIDENCE: sets scrollTextSpeed. Was vf66.
    virtual void setScrollingTextSpeed(s32 scrollTextSpeed_) = 0;
    // EVIDENCE: a LinePaletteTransfer of the MapPalette id into BG palette paletteIndex of the screen from scanline line (0x200: at
    //   VBlank), and hblankHandler set as the HBlank interrupt (OS_SetIrqFunction, GX_HBlankIntr). Was vf67.
    virtual void setLinePalette(u32 line, int paletteIndex, const NameId<MapNames>& id, u8 sub) = 0;
    // EVIDENCE: turns the HBlank interrupt off and frees every LinePaletteTransfer. Was vf68.
    virtual void clearLinePalettes() = 0;
    // EVIDENCE: copies count colours from src into a PaletteCopy for OBJ palette RAM (sub: 0x05000600, else
    //   0x05000200) + start; onVBlank copies them. Was vf69.
    virtual void queuePaletteCopy(BOOL sub, int start, int count, const void* src) = 0;
    // EVIDENCE: copies count colours from start of the name's SpritePaletteTable palette to dst. Was vf70.
    virtual BOOL copySpritePalette(const NameId<SpriteNames>& id, void* dst, int start, int count) = 0;
    // EVIDENCE: the same from MapPaletteTable. Was vf71.
    virtual BOOL copyMapPalette(const NameId<MapNames>& id, void* dst, int start, int count) = 0;
    // EVIDENCE: copies the name's sprite palette (SpritePaletteTable, 0x200 bytes) into the screen's OBJ palette
    //   (objPalettes[which]) and marks it (subObjPaletteState / mainObjPaletteState = 2); callers pass ".../cell/..." names per
    //   screen ("HUD/cell/HUD_UI_palette", "Editor/cell/EditorTop"). Was vf72.
    virtual void setSpritePalette(const NameId<SpriteNames>& id, int which) = 0;
    // EVIDENCE: clears setSpritePalette's mark for the screen (subObjPaletteState / mainObjPaletteState = 0). Was vf73.
    virtual void clearSpritePalette(BOOL which) = 0;
    // EVIDENCE: colour i of the map's palette set to v (setTileMapColor, the context made if needed); with no map,
    //   colour i of both BG palettes. Was vf74.
    virtual void setMapColor(Visual2dMap* map, u32 colorIndex, u16 color) = 0;
    // EVIDENCE: returns lineBufferUnderflow (G3X_IsLineBufferUnderflow, last frame). Was vf75.
    virtual u8 hasLineBufferUnderflow() = 0;
    // EVIDENCE: framesSinceUnderflow < 15. Was vf76.
    virtual BOOL hadRecentUnderflow() = 0;
    // EVIDENCE: returns listRamOverflow (G3X_IsListRamOverflow, last frame). Was vf77.
    virtual u8 hasListRamOverflow() = 0;
    // EVIDENCE: sets waitForVBlank: flushOam and flushTileMap then wait for the VBlank when called mid-frame
    //   (OS_WaitVBlankIntr if GX_GetVCount is 1..191); PauseScreen and the 3D menus set it. Was vf78.
    virtual void setWaitForVBlank(u8 waitForVBlank_) = 0;
    // EVIDENCE: modelFreeTextureData (texture data flushed and freed after the texture manager's waitForLoads) on the
    //   model named id (ModelTable) when it is loaded; what the step is for is not shown. Was vf79.
    virtual void freeModelTextureData(const NameId<GraphicsNames>& id) = 0;
    // EVIDENCE: makes the Visual3d's Visual3dContext (from visual3dContextPool) unless it has one. Was vf80.
    virtual void makeVisual3dContext(Visual3d* visual) = 0;
};

// EVIDENCE: the graphics manager: loads and releases models, animations, 2D maps and sprites through the resource
//   tables (loadModel.., releaseAll..), keeps the screens' palettes and character areas, prints text (printMain)
//   and draws the frame (drawFrame, each frame from NitroMain). Was Unk_020dd464.
//   Its partial views, replaced by it (V3): Was Unk_ov002_0212e598_04a0.
struct GraphicsManager : GraphicsManagerBase {
    u32 currentCamera;  // EVIDENCE: the Camera of the layer drawFrame is drawing (setupCamera's; the particles' and PVS code read its matrix). Was unk_008.
    u8 manualSort;  // EVIDENCE: G3_SwapBuffers(manualSort ? GX_SORTMODE_MANUAL : AUTO) in drawFrame; setManualSort. Was unk_00C.
    u8 unk_00D[0x3];
    u32 frameCount;  // EVIDENCE: counted by drawFrame unless paused; passed to the 3D and particle drawing as their frame. Was unk_010.
    u8 autoClearText[2];  // EVIDENCE: setAutoClearMainText / SubText; flushTextMaps clears the text map after loading it when set. Was unk_014.
    u8 unk_016[0x2];
    std::vector<u32> tileMapCopies;  // EVIDENCE: the Visual2dTileMapContexts queued by queueTileMapCopy; flushTileMap on each at the frame's end. Was unk_018.
    std::vector<u32> affineMapDraws;  // EVIDENCE: queued by queueAffineMapDraw; drawAffineMap on each at the frame's end. Was unk_024.
    std::vector<u32> unk_030;  // NOTE: only constructed and destroyed; nothing pushes to it.
    std::vector<u32> deferredParticles;  // EVIDENCE: the VisualParticles without drawImmediately, drawn after the sprites (drawVisualParticles). Was unk_03C.
    std::vector<SpriteSortEntry> sortedSprites;  // EVIDENCE: the frame's sprites with a depth, std::sort-ed by it before drawing. Was unk_048.
    std::vector<SpriteSortEntry> unsortedSprites;  // EVIDENCE: the frame's sprites of depth 0, drawn after sortedSprites unsorted. Was unk_054.
    std::vector<u32> immediateParticle;  // EVIDENCE: one element: a VisualParticle with drawImmediately, drawn at once. Was unk_060.
    PaletteSlots objPalettes[2];  // EVIDENCE: on HW_OBJ_PLTT / HW_DB_OBJ_PLTT (setDisplayMode); getObjPalette. Was unk_06C.
    PaletteSlots bgPalettes[2];  // EVIDENCE: on HW_BG_PLTT / HW_DB_BG_PLTT (setDisplayMode); getBgPalette. Was unk_294.
    CharArea charAreas[6];  // EVIDENCE: the BG character areas setDisplayMode sets up (charAreaInit) per mode. Was unk_4BC.
    CharArea* mainCharAreas[4];  // EVIDENCE: the character area of main BG0..3 (getCharArea(0, bg)). Was unk_5DC.
    CharArea* subCharAreas[4];  // EVIDENCE: the same for the sub BGs (getCharArea(1, bg)). Was unk_5EC.
    u8 unk_5FC[0xc];
    BgPaletteSlots bgPalettePlaced[2];  // EVIDENCE: setupTextLayer: [screen][7] = 1 once the font's palette 7 got a BG palette slot, the rest 0. Was unk_608.
    BgPaletteSlots bgSlotPalette[2];  // EVIDENCE: setupTextLayer: [screen][slot] = 7 for the BG palette slot paletteSlotsAcquire gave the font's palette 7, -1 for the others. Was unk_688.
    u16 unk_708[2];  // NOTE: only the constructor writes it (0).
    u8 unk_70C;  // NOTE: only the constructor writes it (0).
    u8 unk_70D;  // NOTE: only the constructor writes it (0).
    u8 unk_70E[0x2];
    ObjVramAllocator objVram[2];  // EVIDENCE: objVramInit on HW_OBJ_VRAM / HW_DB_OBJ_VRAM (setDisplayMode); getObjVram. Was unk_710.
    RefPtr<MapScreen> fontScreen;  // EVIDENCE: loadFont's MapScreen (32x32). Was unk_730.
    RefPtr<MapCharacters> font;  // EVIDENCE: loadFont's MapCharacters from fontNcgr; its glyph slots in printMain. Was unk_734.
    RefPtr<MapPalette> fontPalette;  // EVIDENCE: loadFont's MapPalette from fontNclr. Was unk_738.
    u32 fontScreenData;  // EVIDENCE: loadFont copies fontScreen's screen data pointer here; nothing reads it. Was unk_73C.
    u8* fontCharData;  // EVIDENCE: loadFont copies font's character data pointer here; nothing reads it. Was unk_740.
    u32 fontPaletteData;  // EVIDENCE: loadFont copies fontPalette's colour data pointer here; nothing reads it. Was unk_744.
    s32 displayMode;  // EVIDENCE: setDisplayMode's mode (getDisplayMode). Was unk_748.
    u8* texVramWork;  // EVIDENCE: NNS_GfdInitLnkTexVramManager's management work (setDisplayMode). Was unk_74C.
    u8* plttVramWork;  // EVIDENCE: NNS_GfdInitLnkPlttVramManager's management work. Was unk_750.
    // NOTE: unk_754..unk_764: only the constructor writes them (0, 0, 0, 0, -1.0f).
    u32 unk_754;
    u32 unk_758;
    u32 unk_75C;
    u32 unk_760;
    f32 unk_764;
    u8 showPerfBars;  // EVIDENCE: drawFrame calls drawPerfBars when set. Was unk_768.
    u8 unk_769;
    u8 unk_76A[0x2];
    s32 unk_76C;
    s32 polygonCount;  // EVIDENCE: G3X_GetPolygonListRamCount after the swap (getPolygonCount). Was unk_770.
    s32 vertexCount;  // EVIDENCE: G3X_GetVtxListRamCount after the swap (getVertexCount). Was unk_774.
    s32 plttVramSize;  // EVIDENCE: NNS_GfdInitLnkPlttVramManager's size (setDisplayMode per mode). Was unk_778.
    s32 texVramSize;  // EVIDENCE: NNS_GfdInitLnkTexVramManager's size. Was unk_77C.
    s32 tex4x4VramSize;  // EVIDENCE: NNS_GfdInitLnkTexVramManager's 4x4 size. Was unk_780.
    u8 listRamOverflow;  // EVIDENCE: G3X_IsListRamOverflow after drawing (hasListRamOverflow). Was unk_784.
    u8 lineBufferUnderflow;  // EVIDENCE: G3X_IsLineBufferUnderflow after drawing (hasLineBufferUnderflow). Was unk_785.
    u8 unk_786[0x2];
    u32 framesSinceUnderflow;  // EVIDENCE: 0 on a line buffer underflow, else counted up to 60 (hadRecentUnderflow). Was unk_788.
    TextColorPaletteSlots textColorPalettes[2];  // EVIDENCE: the BG palette of each text colour per screen (loadTextColors; printMain's color). Was unk_78C.
    s32 mainTextColorCount;  // EVIDENCE: printMain's color modulo it (4). Was unk_7AC.
    s32 subTextColorCount;  // EVIDENCE: printSub's color modulo it (4). Was unk_7B0.
    u8 captureEnabled;  // EVIDENCE: drawFrame calls GX_SetCapture when set. Was unk_7B4.
    u8 captureEva;  // EVIDENCE: GX_SetCapture's eva (setCaptureBlend). Was unk_7B5.
    u8 captureEvb;  // EVIDENCE: GX_SetCapture's evb (setCaptureBlend). Was unk_7B6.
    u8 unk_7B7[0x1];
    FxColor materialAmbient[4];  // EVIDENCE: setMaterialColors' ambient; Model::setupMaterials's NNS_G3dMdlSetMdlAmb. Was unk_7B8.
    FxColor materialDiffuse[4];  // EVIDENCE: setMaterialColors' diffuse (NNS_G3dMdlSetMdlDiff). Was unk_7F8.
    FxColor materialSpecular[4];  // EVIDENCE: setMaterialColors' specular (NNS_G3dMdlSetMdlSpec). Was unk_838.
    u8 materialLights[4];  // EVIDENCE: setMaterialColors' lightFlags; Model's NNS_G3dMdlSetMdlLightEnableFlag. Was unk_878.
    RefPtr<Visual2dSprite> loadingSprites[8];  // EVIDENCE: setLoadingSprites' sprites; drawFrame draws them over the frame. Was unk_87C.
    s32 fogSlope;  // EVIDENCE: G3X_SetFog's slope (setFog's fogSlope_). Was unk_89C.
    u16 fogOffset;  // EVIDENCE: G3X_SetFog's offset (setFog's fogOffset_). Was unk_8A0.
    u8 unk_8A2[0x2];
    u32 fogEnabled;  // EVIDENCE: G3X_SetFog's enable (setFog's fogEnabled_). Was unk_8A4.
    BlendSettings blends[2];  // EVIDENCE: setBlendAlpha / setBrightness per engine, applied by drawFrame. Was unk_8A8.
    u8 textScrollPending[2];  // EVIDENCE: setMainTextScroll / SubText set it; flushTextMaps writes the BG1 offset and clears it. Was unk_8D0.
    u8 unk_8D2[0x2];
    s32 mainTextScrollX;  // EVIDENCE: REG_BG1HOFS (setMainTextScroll's a). Was unk_8D4.
    s32 mainTextScrollY;  // EVIDENCE: REG_BG1VOFS (setMainTextScroll's b). Was unk_8D8.
    s32 subTextScrollX;  // EVIDENCE: the sub BG1 offset (setSubTextScroll's a). Was unk_8DC.
    s32 subTextScrollY;  // EVIDENCE: the sub BG1 offset (setSubTextScroll's b). Was unk_8E0.
    u8 wideTextMap[2];  // EVIDENCE: the screen's text BG1 is 512 wide: flushTextMaps loads 4 KB, not 2 (setDisplayMode). Was unk_8E4.
    u8 extendedBg[2];  // EVIDENCE: per screen (0 main, 1 sub): BG2/BG3 are 256x16-palette affine BGs with extended palettes (setDisplayMode, isExtendedBg). Was unk_8E6.
    u8* canvasChars;  // EVIDENCE: display mode 6's 0x20000-byte character buffer of sub BG3 (stampSpriteOnCanvas, flushCanvas). Was unk_8E8.
    u16* canvasScreen;  // EVIDENCE: its 64x64 screen (0x1000 entries). Was unk_8EC.
    s32 canvasX;  // EVIDENCE: the canvas position flushCanvas shows (setCanvasScroll). Was unk_8F0.
    s32 canvasY;  // EVIDENCE: as canvasX. Was unk_8F4.
    s32 canvasOffsetX;  // EVIDENCE: subtracted in the BG3 offset (setCanvasScroll's b). Was unk_8F8.
    s32 canvasOffsetY;  // EVIDENCE: as canvasOffsetX. Was unk_8FC.
    u8 canvasDirty;  // EVIDENCE: set by the canvas functions; drawFrame calls flushCanvas when set. Was unk_900.
    u8 unk_901[0x3];
    Visual2dTileMapContextExtended* bitmapBgs[2];  // EVIDENCE: the bitmap BG per screen made in extended BG modes (setDisplayMode); drawSpriteToBitmap.., drawFrame flushes them. Was unk_904.
    u8 subBg2OwnChars;  // EVIDENCE: setDisplayMode sets it in modes 1 and 2: sub BG2 then uses character base 0x4000 and its own character area (charAreas[4] at sub BG VRAM + 0x4000). Was unk_90C.
    u8 mainBg3OwnChars;  // EVIDENCE: the same for main BG3 (character base 0x10000, charAreas[2] at BG VRAM + 0x10000). NOTE: setDisplayMode only clears it. Was unk_90D.
    u8 waitForVBlank;  // EVIDENCE: flushOam's argument and flushTileMap's test: wait for VBlank before VRAM copies mid-frame (setWaitForVBlank). Was unk_90E.
    u8 mainOnBottom;  // EVIDENCE: setMainOnBottom's setting (GX_SetDispSelect). Was unk_90F.
    const volatile u8* scrollTextNext;  // EVIDENCE: the next character of scrollText updateScrollingText prints. Was unk_910.
    u8 scrollText[0x100];  // EVIDENCE: startScrollingText's string (formatString "%s"). Was unk_914.
    u8 scrollTextActive;  // EVIDENCE: set by startScrollingText; onVBlank calls updateScrollingText while set. Was unk_A14.
    u8 unk_A15[0x3];
    volatile s32 scrollTextPos;  // EVIDENCE: the BG1 horizontal scroll, from 0x100 up by scrollTextSpeed each VBlank. Was unk_A18.
    s32 scrollTextBlanks;  // EVIDENCE: spaces printed after the text's end; at 33 it restarts (loop) or stops. Was unk_A1C.
    s32 scrollTextY;  // EVIDENCE: the text row (startScrollingText's b). Was unk_A20.
    s32 scrollTextColor;  // EVIDENCE: printMain's color (startScrollingText's a). Was unk_A24.
    volatile s32 scrollTextSpeed;  // EVIDENCE: added to scrollTextPos each VBlank (setScrollingTextSpeed). Was unk_A28.
    s32 scrollTextOffsetY;  // EVIDENCE: the vertical scroll passed to setMainTextScroll. Was unk_A2C.
    u8 scrollTextLoop;  // EVIDENCE: restart at the end instead of stopping (startScrollingText's d). Was unk_A30.
    u8 hblankEnabled;  // EVIDENCE: the HBlank interrupt for hblankHandler is on (setLinePalette, clearLinePalettes). Was unk_A31.
    u8 paletteCopiesPending;  // EVIDENCE: queuePaletteCopy sets it; onVBlank runs paletteCopies and clears it. Was unk_A32.
    u8 unk_A33[0x1];
    PaletteCopy paletteCopies[8];  // EVIDENCE: queuePaletteCopy's slots. Was unk_A34.
    std::vector<ModelHandle> keptModels;  // EVIDENCE: keepModel's handles (releaseKeptModels drops them). Was unk_B74.
    GraphicsManager();
    virtual ~GraphicsManager();
    virtual void setDisplayMode(int mode);
    virtual u32 getDisplayMode();
    virtual void setMainOnBottom(u8 mainOnBottom_);
    virtual u8 isMainOnBottom();
    virtual BOOL worldToScreen(u32 camera, const VecFx32* pWorld, int* px, int* py);
    virtual BOOL screenToWorldLine(u32 camera, int px, int py, VecFx32* pNear, VecFx32* pFar);
    virtual void setManualSort(u8 manualSort_);
    virtual void setClearColor(const FxColor* color);
    virtual void setLight(int lightID, const VecFx32* direction, const FxColor* color);
    virtual void vf11(u8 v);
    virtual u32 vf12();
    virtual u32 getPolygonCount();
    virtual u32 getVertexCount();
    virtual int getFreeMemory();
    virtual void printMain(int x, int y, int color, const char* fmt, ...);
    virtual void printMainRight(int x, int y, int color, const char* fmt, ...);
    virtual void printSub(int x, int y, int color, const char* fmt, ...);
    virtual void printSubRight(int x, int y, int color, const char* fmt, ...);
    virtual void setTextColor(u32 color, int sel);
    virtual void printMainCentered(int y, int color, const char* fmt, ...);
    virtual void printSubCentered(int y, int color, const char* fmt, ...);
    virtual void setMainTextScroll(s32 mainTextScrollX_, s32 mainTextScrollY_);
    virtual void setSubTextScroll(s32 subTextScrollX_, s32 subTextScrollY_);
    virtual void setAutoClearMainText(u8 enabled);
    virtual void setAutoClearSubText(u8 enabled);
    virtual void clearMainText(int a);
    virtual void clearSubText(int a);
    virtual void loadMainTextColors(int load);
    virtual void loadSubTextColors(int load);
    virtual BOOL modelExists(const NameId<GraphicsNames>& name);
    virtual BOOL animExists(const NameId<AnimNames>& name);
    virtual void loadModel(const NameId<GraphicsNames>& name, BOOL flag);
    virtual void loadAnim(const NameId<AnimNames>& name);
    virtual void loadPvsModels(const NameId<GraphicsNames>& name);
    virtual void loadMap(const NameId<MapNames>& name, BOOL flag);
    virtual void loadSpritePalette(const NameId<SpriteNames>& name);
    virtual void loadSprite(const NameId<SpriteNames>& name);
    virtual void releaseModel(const NameId<GraphicsNames>& name);
    virtual void releaseAllModels();
    virtual void releaseAnim(const NameId<AnimNames>& name);
    virtual void releaseAllAnims();
    virtual void releaseAll2d();
    virtual void releaseAllMaps();
    virtual void setBlendAlpha(u32 plane1, s32 plane2, s32 ev1Percent, s32 ev2Percent, u8 sub);
    virtual void setBrightness(u32 plane, s32 brightness, BOOL sub);
    virtual void setCaptureBlend(u8 captureEva_, u8 captureEvb_);
    virtual void setMaterialColors(u32 materialIndex, u8 lightFlags, FxColor ambient, FxColor diffuse, FxColor specular);
    virtual void setFog(u32 fogEnabled_, FxColor color, s32 fogSlope_, int fogOffset_);
    virtual void setLoadingSprites(Visual2dSprite** objs, u32 count, int mode, u8 flag);
    virtual void setLoadingSpriteCell(int loadingSpriteIndex, s32 cell);
    virtual void keepModel(const NameId<GraphicsNames>& name, int keepTextureData);
    virtual void releaseKeptModels();
    virtual BOOL getModelSize(const NameId<GraphicsNames>& name, VecFx32* out);
    virtual void stampSpriteOnCanvas(Visual2dSprite* obj, u32 position);
    virtual void clearCanvasTile(const VecFx32* pos);
    virtual void setCanvasScroll(const VecFx32* scroll, const VecFx32* offset);
    virtual void clearCanvas();
    virtual void addSpriteToAffineLayer(Visual2dMapView* map, Visual2dSprite* sprite, u32 pos, u8 id);
    virtual void drawSpriteToBitmap(Visual2dSprite* obj, u32 pos, u32 pal);
    virtual void clearBitmap(int bitmapBgIndex);
    virtual void setBitmapPixel(const VecFx32* pos, u32 color, int bitmapBgIndex);
    virtual void setBitmapColor(u32 paletteIndex, u32 color, int bitmapBgIndex);
    virtual int getBitmapPixel(const VecFx32* pos, int bitmapBgIndex);
    virtual void startScrollingText(const u8* str, s32 scrollTextColor_, s32 scrollTextY_, s32 scrollTextSpeed_, u8 scrollTextLoop_, s32 scrollTextOffsetY_);
    virtual void setScrollingTextSpeed(s32 scrollTextSpeed_);
    virtual void setLinePalette(u32 line, int paletteIndex, const NameId<MapNames>& id, u8 sub);
    virtual void clearLinePalettes();
    virtual void queuePaletteCopy(BOOL sub, int start, int count, const void* src);
    virtual BOOL copySpritePalette(const NameId<SpriteNames>& id, void* dst, int start, int count);
    virtual BOOL copyMapPalette(const NameId<MapNames>& id, void* dst, int start, int count);
    virtual void setSpritePalette(const NameId<SpriteNames>& id, int which);
    virtual void clearSpritePalette(BOOL which);
    virtual void setMapColor(Visual2dMap* map, u32 colorIndex, u16 color);
    virtual u8 hasLineBufferUnderflow();
    virtual BOOL hadRecentUnderflow();
    virtual u8 hasListRamOverflow();
    virtual void setWaitForVBlank(u8 waitForVBlank_);
    // NOTE: modelFreeTextureData on the model of that name when loaded; no caller known (slot 79 unread in the
    //   workbench sessions).
    virtual void freeModelTextureData(const NameId<GraphicsNames>& id);
    virtual void makeVisual3dContext(Visual3d* visual);
    // EVIDENCE: returns autoClearText[0] (setAutoClearMainText's). Was vf81.
    virtual u8 getAutoClearMainText();
    // EVIDENCE: returns autoClearText[1]. Was vf82.
    virtual u8 getAutoClearSubText();
    // EVIDENCE: the camera's projection (NNS_G3dGlbPerspectiveW) and view (NNS_G3dGlbLookAt), mirrored when
    //   mirrored; with a layer also its side vectors (docs/2026-12-01_func_01ff8484.md). Was func_01ff8484.
    void setupCamera(Camera* camera, Layer* layer);
    // EVIDENCE: NitroMain's per-frame draw: 3D state, each layer's camera, viewport and elements by type, the sorted
    //   sprites, the swap (G3_SwapBuffers), the blends, capture and the queued 2D copies. Was func_01ff897c.
    void drawFrame();
    // EVIDENCE: returns extendedBg[screen] (0 main, 1 sub: Visual2dTileMapContext passes 0 for BG0-3, 1 for BG4-7) and
    //   uses extended palettes for that screen's BG2/3 when set. Was func_02047d24. Param was bg.
    u8 isExtendedBg(int screen);
    // EVIDENCE: scrollTextPos += scrollTextSpeed; prints the next character of scrollText every 8 pixels (in the
    //   right half at 0x200..0x2ff, the left from 0x300) and sets the BG1 scroll. Was func_02047d30.
    void updateScrollingText();
    // EVIDENCE: what vblankHandler calls: the line-0x200 LinePaletteTransfers, the queued PaletteCopies, then
    //   updateScrollingText. Was func_02047ffc.
    void onVBlank();
    // NOTE: TRUE unless displayMode is 6 (the canvas mode); the model loader and the texture manager free the
    //   textures' CPU copies only when TRUE.
    // Was func_020485b0.
    BOOL isNotCanvasMode();
    // EVIDENCE: copies the visible 33x25 tiles of canvasChars / canvasScreen into sub BG3 (0x06210000, 0x0620b000)
    //   and sets its offset from canvasX/Y. Was func_02048714.
    void flushCanvas();
    // EVIDENCE: GX_LoadBG1Scr / GXS_LoadBG1Scr of mainTextMap / subTextMap (and the pending scroll) when BG1 is
    //   visible; clears them after when autoClearText. Was func_02049140.
    void flushTextMaps();
    // EVIDENCE: loadMainTextColors / loadSubTextColors' shared body. Was func_02049744_inl.
    void loadTextColors(int sub, int load);
    // EVIDENCE: after setDisplayMode's VRAM setup: reserves BG palette 7 for the font and copies its 128 glyphs into
    //   both screens' BG1 character areas, BG1 offset 0. Was func_020498cc.
    void setupTextLayer();
    // EVIDENCE: makes font, fontScreen, fontPalette once from the built-in fontNcgr / fontNclr and clears the text
    //   maps; initialize calls it. Was func_020499d8.
    void loadFont();
    // EVIDENCE: returns setMaterialColors' colours and light mask for i (Model::setupMaterials). Was func_02049bd8.
    u8 getMaterialColors(u32 materialIndex, FxColor* ambient, FxColor* diffuse, FxColor* specular);
    // EVIDENCE: deletes every layer element's context (unk_0C) before setDisplayMode changes the VRAM layout.
    //   Was func_0204ab30.
    void deleteContexts();
    // EVIDENCE: returns &objVram[objVramIndex] (Visual2dSpriteContextFast's OBJ VRAM). Was func_0204abd0.
    ObjVramAllocator* getObjVram(int objVramIndex);
    // EVIDENCE: returns &objPalettes[objPaletteIndex]. Was func_0204abe0.
    PaletteSlots* getObjPalette(int objPaletteIndex);
    // EVIDENCE: returns &bgPalettes[bgPaletteIndex] (the tile map contexts' palettes). Was func_0204abf0.
    PaletteSlots* getBgPalette(int bgPaletteIndex);
    // EVIDENCE: returns subCharAreas[i] when a, else mainCharAreas[i] (the tile map contexts' character areas).
    //   Was func_0204ac04.
    CharArea* getCharArea(int sub, int bg);
    // EVIDENCE: adds x to affineMapDraws once (the affine map contexts' draw at the frame's end). Was func_0204ae04.
    void queueAffineMapDraw(u32 context);
    // EVIDENCE: adds x to tileMapCopies once (updateTileMap; flushTileMap at the frame's end). Was func_0204ae7c.
    void queueTileMapCopy(u32 context);
    // EVIDENCE: in an orthographic view, bars of polygonCount / 1900 and the texture manager's texture, 4x4 and
    //   palette VRAM use over texVramSize, tex4x4VramSize, plttVramSize (drawDebugRect). Was func_0204d574.
    void drawPerfBars();
    // EVIDENCE: NitroMain's set-up after making the manager: clears VRAM, OAM and palettes, NNS_G3dInit, the 3D
    //   state, fog table, clear colour, four lights, setDisplayMode(1), the pools, the tables' sizes, GX_DispOn.
    //   Was func_0204d8e4.
    BOOL initialize();
};

#endif
