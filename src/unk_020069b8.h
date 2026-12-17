// Tables of named, counted entries, one per tag type, and counted ids into them.
//
// NameTable<T> is a table (a singleton, created on first use) of entries with a name (Unk_02080fc4) and a
// count; NameId<T> holds an id into it (-1: none), counting the entry up while it does. Ten tag types use
// them (src/unk_02043858.cpp has their functions). The tags were named after their table's s_instance; those
// with a known kind of name are named after it (their EVIDENCE comments keep the address).
// Names are placeholders except where the code shows what a thing is: id, refCount, addRef, release, lookup.
#ifndef UNK_020069B8_H
#define UNK_020069B8_H

#include <nitro/types.h>
#include <string.h>
#include <string>
#include <vector>

// A name kept in a pool (data_020fc3e0, 0x4000 bytes made on first use); unk_00 is its offset there, 0 for none
// (src/unk_02080cf4.cpp has the functions).
extern char* data_020fc3e0;

struct Unk_02080fc4 {
    u32 unk_00;

    Unk_02080fc4();
    Unk_02080fc4(const Unk_02080fc4& other);
    ~Unk_02080fc4();
    Unk_02080fc4& operator=(const Unk_02080fc4& other);
    Unk_02080fc4& func_02080f4c(const char* str);
    void func_02080cf4();
    void func_02080dd8(u32* b, const char* str, u32 need);
    void func_02080e9c(const char* str);
    const char* c_str() const { return data_020fc3e0 + unk_00 + 4; }
    // The name's length (0x0204d244 is a copy).
    int func_0204d244() const { return strlen(data_020fc3e0 + unk_00 + 4); }
};

// addRef is ARM code in the ROM (0x02006768); the constructor is Thumb (0x020449a4).
#include <nitro/code32.h>
// EVIDENCE: NameTable's entries: a name and the count of the NameIds that hold it (addRef; remove frees the entry at
//   0). Was Unk_02006a40_Elem.
struct NameTableEntry {
    Unk_02080fc4 unk_00;
    s32 refCount;

    NameTableEntry();
    void addRef() { refCount++; }
};
#include <nitro/codereset.h>

inline NameTableEntry::NameTableEntry() : refCount(0) {}

// unk_00: id -> slot, unk_0C: slot -> id, unk_18: free ids, unk_24: the entries by slot; unk_30 entries,
// unk_32 the most there have been, unk_34 ids handed out.
struct Unk_02006a40 {
    std::vector<s16> unk_00;
    std::vector<s16> unk_0C;
    std::vector<s16> unk_18;
    std::vector<NameTableEntry> unk_24;
    s16 unk_30;
    s16 unk_32;
    s16 unk_34;

    Unk_02006a40() : unk_30(0), unk_32(0), unk_34(0) {}
    NameTableEntry* getElem(int index) { return &unk_24[unk_00[index]]; }
    void reserve(u32 n);

    // NameTable<T>::remove's and add's work (inlined into them).
    void remove(int id) {
        s16 slot = unk_00.at(id);
        unk_30--;
        if (slot != unk_30) {
            s16 other = unk_0C.at(unk_30);
            unk_24.at(slot) = unk_24.at(unk_30);
            unk_00.at(other) = slot;
            unk_0C.at(slot) = other;
        }
        unk_24.at(unk_30) = NameTableEntry();
        unk_18.push_back(id);
    }
    // Its two -1 temporaries are data of every object that reads this header; a file whose object in the ROM has
    // none defines UNK_020069B8_NO_FUNC_02044DB4 first (src/unk_0205d438.cpp).
#ifndef UNK_020069B8_NO_FUNC_02044DB4
    int add() {
        s16 slot = unk_30++;
        if (unk_30 > unk_32) {
            unk_32 = unk_30;
        }
        if (slot >= (int)unk_24.size()) {
            unk_00.capacity();
            u32 n = (slot + 8) & ~7;
            unk_24.resize(n);
            unk_0C.resize(n, -1);
        }
        int id;
        if (unk_18.size() != 0) {
            id = unk_18.back();
            unk_18.pop_back();
        } else {
            id = unk_34++;
            if (id >= (int)unk_00.size()) {
                unk_00.capacity();
                unk_00.resize((id + 8) & ~7, -1);
            }
        }
        unk_00.at(id) = slot;
        unk_0C.at(slot) = id;
        return id;
    }
#endif
};

// ARM code in the ROM (0x0203f460, in src/unk_0203df5c.cpp's object).
#include <nitro/code32.h>
inline void Unk_02006a40::reserve(u32 n) {
    unk_00.reserve(n);
    unk_18.reserve(n);
    unk_0C.reserve(n);
    unk_24.reserve(n);
}
#include <nitro/codereset.h>

// EVIDENCE: a table of names: find looks a name up (strcmp over the entries), add stores a new one, remove frees
//   one when its count drops to 0, normalize makes a name lower case with '/' and '\\' made one character
//   (src/unk_02043858.cpp). Was Unk_020069f8_T.
template <class T>
struct NameTable {
    // Per tag (each tag's getInstance copy in src/unk_0203df5c.cpp calls its own copies of their constructors).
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

    // Unk_02006a30's unk_00: 0 makes names lower case; unk_01: '/' and '\\' in names become unk_02.
    struct Unk_02006a30 {
        u8 unk_00;
        u8 unk_01;
        s8 unk_02;
        Unk_02006a30() {
            unk_00 = 0;
            unk_01 = 1;
            unk_02 = 0x5c;
        }
    };

    Unk_02006a70 unk_00;
    Unk_02006a40 unk_04;
    Unk_02006a30 unk_3C;

    static NameTable* s_instance;
    static NameTable* getInstance() {
        if (s_instance == 0) {
            s_instance = new NameTable();
        }
        return s_instance;
    }
    Unk_02006a40* getUnk04() { return &unk_04; }
    // src/unk_0203df5c.cpp calls this; inlined there, its three calls stay calls (README, src/unk_0203df5c.cpp).
    static void reserve(u32 n) { getInstance()->getUnk04()->reserve(n); }
    static NameTableEntry* lookup(int id) { return getInstance()->getUnk04()->getElem(id); }

    // The object has these in the reverse of their order here.
    // EVIDENCE: the id of the entry whose name strcmp's equal, -1 if none. Was func_02044ea4.
    static int find(const char* name);
    static int add(const char* name);   // EVIDENCE: a new entry (a free id) given the name. Was func_02044db4.
    static void remove(int id);         // EVIDENCE: frees the entry (release, at count 0). Was func_02044d1c.
    // EVIDENCE: the name lower case, '/' and '\\' made unk_3C.unk_02 (NameId's constructor, assign). Was func_02044c4c.
    static std::string normalize(const char* name);
};

template <class T>
NameTable<T>* NameTable<T>::s_instance;

// EVIDENCE: a counted id of a name in NameTable<T>: made from a string (normalize, then find or add), compared by
//   id; c_str gives the name back. Was Unk_020069b8_T.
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
        if (isValid() && M::lookup(id)->unk_00.func_0204d244() > 0) {
            r = TRUE;
        }
        return r;
    }
    const char* c_str();  // EVIDENCE: the entry's name (Unk_02080fc4::c_str), NULL for none. Was func_020444e4.
    // Compares the ids (0x0205be40 and 0x0205c5a4 compare through these: written out, the compiler orders the loads
    // otherwise).
    bool operator==(const NameId& other) const { return id == other.id; }
    bool operator!=(const NameId& other) const { return id != other.id; }
    // The vehicle settings' std::map keyed by these orders them by id (src/unk_020a863c.cpp).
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
//   environment names (VehicleConfig's carNames, CarPhysics "desert"/"rally", setVehicle in src/unk_02091efc.cpp),
//   track names (src/unk_02006600.cpp, src/unk_ov002_02120bf4.cpp) and editor folders ("TopFolder",
//   src/unk_ov002_02101cd0.cpp). Was Unk_020e54cc.
struct GeneralNames;
// EVIDENCE: the names of ModelTable, PvsTable and CollisionMeshTable, whose loaders read "graphics/<name>.nsbmd",
//   "graphics/<name>.pvs" and "graphics/<name>.hzc" (src/unk_02054d08.cpp, unk_02058474.cpp, unk_02069814.cpp).
//   Was Unk_020f35f0.
struct GraphicsNames;
// EVIDENCE: the XML reader's element and attribute names ("pvs", "sets", "count", "Set", "name", src/unk_02058474.cpp;
//   "__EmbeddedData", "data", src/unk_0205c348.cpp). Was Unk_020f35f4.
struct XmlNames;
// EVIDENCE: the names of Layers: Layer's constructor takes one ("savescreen", src/unk_0209763c.cpp; "" for the two
//   GraphicsManager layers, src/unk_0203df5c.cpp). Was Unk_020f35f8.
struct LayerNames;
// NOTE: Unk_020f35fc names cameras ("follow", "bonnet", ..., src/unk_020a6b5c.cpp) and others (src/unk_020df9c0.h,
//   src/unk_0205d438.h). Kept: more than one kind.
struct Unk_020f35fc;
// EVIDENCE: the names of the 2D map tables MapPaletteTable, MapScreenTable and MapCharTable, whose loaders read
//   "graphics/2dmaps/<region>/<name>" .nclr, .nsc and .ncgr (src/unk_02070d3c.cpp, unk_0207139c.cpp,
//   unk_0207185c.cpp). Was Unk_020f3600.
struct MapNames;
// EVIDENCE: the names of AnimTable, whose loader reads "graphics/<name>.nsbca" (src/unk_02055e14.cpp).
//   Was Unk_020f3604.
struct AnimNames;
// EVIDENCE: the names of ScriptTable, whose loader reads "scripts/%s.lua" or "scenes/%s.dcs" (src/unk_020562b4.cpp).
//   Was Unk_020f3608.
struct ScriptNames;
// EVIDENCE: sound sample names: the "Sample" key of a sound source (src/unk_ov002_0211e660.cpp), the SoundName
//   typedefs of the sound units (src/unk_0203ddb0.cpp, unk_0203d010.cpp, unk_0203d16c.cpp). Was Unk_020f360c.
struct SoundNames;
// EVIDENCE: the names of the 2D sprite tables (SpriteAnimTable, SpriteCellTable, SpriteCharTable,
//   SpritePaletteTable), whose loaders read "graphics/2dsprites/<language>/<name>" .nanr, .ncer, .ncgr, .nclr
//   (src/unk_02079684.cpp, unk_02079b60.cpp, unk_02079e90.cpp, unk_0207a1a4.cpp). Was Unk_020f3610.
struct SpriteNames;

typedef NameTable<GeneralNames> Unk_020069f8;
typedef NameId<GeneralNames> Unk_020069b8;
// EVIDENCE: a script's name (NameId<ScriptNames>): the key of ScriptTable, e.g. "config/vehicles"
//   (src/unk_020a863c.cpp). Was Unk_02044310.
typedef NameId<ScriptNames> ScriptName;

#endif
