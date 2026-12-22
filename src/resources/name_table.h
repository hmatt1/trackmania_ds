// Tables of named, counted entries, one per tag type, and counted ids into them.
//
// NameTable<T> is a table (a singleton, created on first use) of entries with a name (PooledString) and a
// count; NameId<T> holds an id into it (-1: none), counting the entry up while it does. Ten tag types use
// them (src/resources/name_tables.cpp has their functions). The tags were named after their table's s_instance; those
// with a known kind of name are named after it (their EVIDENCE comments keep the address).
// Names are placeholders except where the code shows what a thing is: id, refCount, addRef, release, lookup.
#ifndef UNK_020069B8_H
#define UNK_020069B8_H

#include <nitro/types.h>
#include <string.h>
#include <string>
#include <vector>

// A name kept in a pool (stringPool, 0x4000 bytes made on first use); offset is its offset there, 0 for none
// (src/resources/pooled_string_pool.cpp has the functions).
// EVIDENCE: a string copied into a block of the shared pool stringPool (allocate/useBlock strcpy it there, free gives
//   the block back); the unit right after its pool's (src/resources/pooled_string_pool_unused.cpp) makes an ObjectPool named
//   "elPooledString", the el prefix dropped as for Visual3d. Was Unk_02080fc4.
// EVIDENCE: stringPool: the 0x4000 bytes the strings' blocks are cut from. Was data_020fc3e0.
extern char* stringPool;

struct PooledString {
    u32 offset;  // EVIDENCE: where its block starts in stringPool (the name at +4); 0 for none. Was unk_00.

    PooledString();
    PooledString(const PooledString& other);
    ~PooledString();
    PooledString& operator=(const PooledString& other);
    // EVIDENCE: frees the string it holds, then allocate(str); returns *this. Was func_02080f4c.
    PooledString& assign(const char* str);
    // EVIDENCE: marks its block free, joins it with free neighbours and clears offset. Was func_02080cf4.
    void free();
    // EVIDENCE: takes block b for str (need bytes), copies str in and splits off the rest as a free block. Was
    //   func_02080dd8.
    void useBlock(u32* block, const char* str, u32 need);
    // EVIDENCE: finds the first free block of strlen(str) + 5 bytes (rounded to 8) and calls useBlock; offset 0 for
    //   "". Was func_02080e9c.
    void allocate(const char* str);
    const char* c_str() const { return stringPool + offset + 4; }
    // The name's length (0x0204d244 is a copy).
    // EVIDENCE: strlen of the name. Was func_0204d244.
    int length() const { return strlen(stringPool + offset + 4); }
};

// addRef is ARM code in the ROM (0x02006768); the constructor is Thumb (0x020449a4).
#include <nitro/code32.h>
// EVIDENCE: NameTable's entries: a name and the count of the NameIds that hold it (addRef; remove frees the entry at
//   0). Was Unk_02006a40_Elem.
struct NameTableEntry {
    PooledString name;  // EVIDENCE: the entry's name (find strcmp's it, c_str returns it). Was unk_00.
    s32 refCount;

    NameTableEntry();
    void addRef() { refCount++; }
};
#include <nitro/codereset.h>

inline NameTableEntry::NameTableEntry() : refCount(0) {}

// slotOfId: id -> slot, idOfSlot: slot -> id, freeIds: free ids, entries: the entries by slot; count entries,
// maxCount the most there have been, nextId ids handed out.
// EVIDENCE: NameTable's storage of its entries: add takes a free id (or the next) and the next slot, remove moves the
//   last entry into the freed slot and keeps the id; find walks entries. Was Unk_02006a40.
struct NameTableStorage {
    std::vector<s16> slotOfId;  // EVIDENCE: add sets [id] = slot; getElem reads the entry through it. Was unk_00.
    std::vector<s16> idOfSlot;  // EVIDENCE: add sets [slot] = id; find returns [i] for the entry it matched. Was unk_0C.
    std::vector<s16> freeIds;  // EVIDENCE: remove pushes the id; add pops one before handing out a new id. Was unk_18.
    std::vector<NameTableEntry> entries;  // EVIDENCE: the entries by slot (getElem, find). Was unk_24.
    s16 count;     // EVIDENCE: entries in use: add ++, remove --, find's loop bound. Was unk_30.
    s16 maxCount;  // EVIDENCE: the highest count there has been (add). Was unk_32.
    s16 nextId;    // EVIDENCE: the next new id when freeIds is empty (add). Was unk_34.

    NameTableStorage() : count(0), maxCount(0), nextId(0) {}
    NameTableEntry* getElem(int index) { return &entries[slotOfId[index]]; }
    void reserve(u32 count_);

    // NameTable<T>::remove's and add's work (inlined into them).
    void remove(int id) {
        s16 slot = slotOfId.at(id);
        count--;
        if (slot != count) {
            s16 other = idOfSlot.at(count);
            entries.at(slot) = entries.at(count);
            slotOfId.at(other) = slot;
            idOfSlot.at(slot) = other;
        }
        entries.at(count) = NameTableEntry();
        freeIds.push_back(id);
    }
    // Its two -1 temporaries are data of every object that reads this header; a file whose object in the ROM has
    // none defines UNK_020069B8_NO_FUNC_02044DB4 first (src/collision/collision_shape.cpp).
#ifndef UNK_020069B8_NO_FUNC_02044DB4
    int add() {
        s16 slot = count++;
        if (count > maxCount) {
            maxCount = count;
        }
        if (slot >= (int)entries.size()) {
            slotOfId.capacity();
            u32 n = (slot + 8) & ~7;
            entries.resize(n);
            idOfSlot.resize(n, -1);
        }
        int id;
        if (freeIds.size() != 0) {
            id = freeIds.back();
            freeIds.pop_back();
        } else {
            id = nextId++;
            if (id >= (int)slotOfId.size()) {
                slotOfId.capacity();
                slotOfId.resize((id + 8) & ~7, -1);
            }
        }
        slotOfId.at(id) = slot;
        idOfSlot.at(slot) = id;
        return id;
    }
#endif
};

// ARM code in the ROM (0x0203f460, in src/core/application.cpp's object).
#include <nitro/code32.h>
inline void NameTableStorage::reserve(u32 count_) {
    slotOfId.reserve(count_);
    freeIds.reserve(count_);
    idOfSlot.reserve(count_);
    entries.reserve(count_);
}
#include <nitro/codereset.h>

// EVIDENCE: a table of names: find looks a name up (strcmp over the entries), add stores a new one, remove frees
//   one when its count drops to 0, normalize makes a name lower case with '/' and '\\' made one character
//   (src/resources/name_tables.cpp). Was Unk_020069f8_T.
template <class T>
struct NameTable {
    // Per tag (each tag's getInstance copy in src/core/application.cpp calls its own copies of their constructors).
    // NOTE: NormalizeOptionsPlaceholder has the same defaults as NormalizeOptions (0, 1, 0x5c) but nothing reads it; kept as a placeholder.
    // Was Unk_02006a70.
    struct NormalizeOptionsPlaceholder {
        u8 unk_00;
        u8 unk_01;
        u8 unk_02;
        NormalizeOptionsPlaceholder() {
            unk_00 = 0;
            unk_01 = 1;
            unk_02 = 0x5c;
        }
    };

    // NormalizeOptions's keepCase: 0 makes names lower case; mapSlashes: '/' and '\\' in names become slash.
    // EVIDENCE: what normalize reads: keepCase 0 lower-cases A..Z, mapSlashes makes '/' and '\\' slash. Was Unk_02006a30.
    struct NormalizeOptions {
        u8 keepCase;    // EVIDENCE: normalize lower-cases when 0. Was unk_00.
        u8 mapSlashes;  // EVIDENCE: normalize replaces '/' and '\\' when set. Was unk_01.
        s8 slash;       // EVIDENCE: what normalize writes for '/' and '\\' ('\\'). Was unk_02.
        NormalizeOptions() {
            keepCase = 0;
            mapSlashes = 1;
            slash = 0x5c;
        }
    };

    NormalizeOptionsPlaceholder unk_00;
    NameTableStorage storage;  // EVIDENCE: its entries (NameTableStorage). Was unk_04.
    NormalizeOptions options;  // EVIDENCE: normalize's settings. Was unk_3C.

    static NameTable* s_instance;
    static NameTable* getInstance() {
        if (s_instance == 0) {
            s_instance = new NameTable();
        }
        return s_instance;
    }
    // EVIDENCE: returns storage. Was getUnk04.
    NameTableStorage* getStorage() { return &storage; }
    // src/core/application.cpp calls this; inlined there, its three calls stay calls (README, src/core/application.cpp).
    static void reserve(u32 count) { getInstance()->getStorage()->reserve(count); }
    static NameTableEntry* lookup(int id) { return getInstance()->getStorage()->getElem(id); }

    // The object has these in the reverse of their order here.
    // EVIDENCE: the id of the entry whose name strcmp's equal, -1 if none. Was func_02044ea4.
    static int find(const char* name);
    static int add(const char* name);   // EVIDENCE: a new entry (a free id) given the name. Was func_02044db4.
    static void remove(int id);         // EVIDENCE: frees the entry (release, at count 0). Was func_02044d1c.
    // EVIDENCE: the name lower case, '/' and '\\' made options.slash (NameId's constructor, assign). Was func_02044c4c.
    static std::string normalize(const char* name);
};

template <class T>
NameTable<T>* NameTable<T>::s_instance;

// EVIDENCE: a counted id of a name in NameTable<T>: made from a string (normalize, then find or add), compared by
//   id; c_str gives the name back. Was Unk_020069b8_T (now VehicleNameId for GeneralNames).
template <class T>
struct NameId {
    typedef NameTable<T> M;
    s32 id;

    // The object has these in the reverse of their order here.
    void release();
    NameId(const char* str);
    // An empty id (the entries of the tables' vectors).
    NameId() : id(-1) {}
    // 0x0204d294, 0x0204d4cc (copies).
    bool isValid() const { return id >= 0; }  // EVIDENCE: id >= 0 (-1 is none). Was func_0204d294.
    // The entry's index in the tables (0x020473bc, 0x0204b76c, 0x02047bf4 are copies).
    u32 tableIndex() const { return id + 1; }  // EVIDENCE: the index into ResourceTable's entries. Was func_020473bc.
    // The id names an entry with a name (0x02047380, 0x0204779c, 0x0204b774, 0x02047bb8 are copies).
    BOOL hasName() const {  // EVIDENCE: the entry's name is not empty. Was func_02047380.
        BOOL r = FALSE;
        if (isValid() && M::lookup(id)->name.length() > 0) {
            r = TRUE;
        }
        return r;
    }
    const char* c_str();  // EVIDENCE: the entry's name (PooledString::c_str), NULL for none. Was func_020444e4.
    // Compares the ids (0x0205be40 and 0x0205c5a4 compare through these: written out, the compiler orders the loads
    // otherwise).
    bool operator==(const NameId& other) const { return id == other.id; }
    bool operator!=(const NameId& other) const { return id != other.id; }
    // The vehicle settings' std::map keyed by these orders them by id (src/car/vehicle_config.cpp).
    bool operator<(const NameId& other) const { return id < other.id; }
    NameId& operator=(const NameId& other);
    NameId& assign(const char* str);  // EVIDENCE: the constructor's work on an existing id. Was func_020443bc.
    NameId(const NameId& other) : id(other.id) {
        if (id >= 0) {
            M::lookup(id)->addRef();
        }
    }
    ~NameId() { release(); }
};

// The tag types (each names one NameTable; a tag is named by what its names name).
// EVIDENCE: the tag for names of several unrelated kinds, as opposed to the tables of one kind below: vehicle /
//   environment names (VehicleConfig's carNames, CarPhysics "desert"/"rally", setVehicle in src/core/in_game_mode.cpp),
//   track names (src/resources/early_template_copies.cpp, src/overlay2/ov002_track_scene_manager_data.cpp) and editor folders ("TopFolder",
//   src/overlay2/ov002_editor_ui.cpp). Was Unk_020e54cc.
struct GeneralNames;
// EVIDENCE: the names of ModelTable, PvsTable and CollisionMeshTable, whose loaders read "graphics/<name>.nsbmd",
//   "graphics/<name>.pvs" and "graphics/<name>.hzc" (src/resources/model_resource.cpp, unk_02058474.cpp, unk_02069814.cpp).
//   Was Unk_020f35f0.
struct GraphicsNames;
// EVIDENCE: the XML reader's element and attribute names ("pvs", "sets", "count", "Set", "name", src/resources/pvs_data.cpp;
//   "__EmbeddedData", "data", src/io/xml_reader.cpp). Was Unk_020f35f4.
struct XmlNames;
// EVIDENCE: the names of Layers: Layer's constructor takes one ("savescreen", src/menus/save_screen.cpp; "" for the two
//   GraphicsManager layers, src/core/application.cpp). Was Unk_020f35f8.
struct LayerNames;
// EVIDENCE: names cameras ("follow", "bonnet", ..., src/collision/camera_trigger_handler.cpp) and collision triggers
// (src/collision/collision_mesh.h, src/collision/collision_shape.h). Was Unk_020f35fc.
struct CameraNames;
// EVIDENCE: the names of the 2D map tables MapPaletteTable, MapScreenTable and MapCharTable, whose loaders read
//   "graphics/2dmaps/<region>/<name>" .nclr, .nsc and .ncgr (src/resources/map_palette.cpp, unk_0207139c.cpp,
//   unk_0207185c.cpp). Was Unk_020f3600.
struct MapNames;
// EVIDENCE: the names of AnimTable, whose loader reads "graphics/<name>.nsbca" (src/resources/animation.cpp).
//   Was Unk_020f3604.
struct AnimNames;
// EVIDENCE: the names of ScriptTable, whose loader reads "scripts/%s.lua" or "scenes/%s.dcs" (src/resources/script_file.cpp).
//   Was Unk_020f3608.
struct ScriptNames;
// EVIDENCE: sound sample names: the "Sample" key of a sound source (src/overlay2/ov002_car_rumble.cpp), the SoundName
//   typedefs of the sound units (src/sound/sound_effect_names.cpp, unk_0203d010.cpp, unk_0203d16c.cpp). Was Unk_020f360c.
struct SoundNames;
// EVIDENCE: the names of the 2D sprite tables (SpriteAnimTable, SpriteCellTable, SpriteCharTable,
//   SpritePaletteTable), whose loaders read "graphics/2dsprites/<language>/<name>" .nanr, .ncer, .ncgr, .nclr
//   (src/resources/sprite_anim_bank.cpp, unk_02079b60.cpp, unk_02079e90.cpp, unk_0207a1a4.cpp). Was Unk_020f3610.
struct SpriteNames;

typedef NameTable<GeneralNames> GeneralNameTable;
typedef NameId<GeneralNames> VehicleNameId;
// EVIDENCE: a script's name (NameId<ScriptNames>): the key of ScriptTable, e.g. "config/vehicles"
//   (src/car/vehicle_config.cpp). Was Unk_02044310.
typedef NameId<ScriptNames> ScriptName;

#endif
