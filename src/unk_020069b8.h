// Tables of named, counted entries, one per tag type, and counted ids into them.
//
// Unk_020069f8_T<T> is a table (a singleton, created on first use) of entries with a name (Unk_02080fc4) and a
// count; Unk_020069b8_T<T> holds an id into it (-1: none), counting the entry up while it does. Ten tag types use
// them (src/unk_02043858.cpp has their functions). The tags are named after their table's s_instance.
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
struct Unk_02006a40_Elem {
    Unk_02080fc4 unk_00;
    s32 refCount;

    Unk_02006a40_Elem();
    void addRef() { refCount++; }
};
#include <nitro/codereset.h>

inline Unk_02006a40_Elem::Unk_02006a40_Elem() : refCount(0) {}

// unk_00: id -> slot, unk_0C: slot -> id, unk_18: free ids, unk_24: the entries by slot; unk_30 entries,
// unk_32 the most there have been, unk_34 ids handed out.
struct Unk_02006a40 {
    std::vector<s16> unk_00;
    std::vector<s16> unk_0C;
    std::vector<s16> unk_18;
    std::vector<Unk_02006a40_Elem> unk_24;
    s16 unk_30;
    s16 unk_32;
    s16 unk_34;

    Unk_02006a40() : unk_30(0), unk_32(0), unk_34(0) {}
    Unk_02006a40_Elem* getElem(int index) { return &unk_24[unk_00[index]]; }
    void reserve(u32 n);

    // Unk_020069f8_T<T>::func_02044d1c's and func_02044db4's work (inlined into them).
    void func_02044d1c(int id) {
        s16 slot = unk_00.at(id);
        unk_30--;
        if (slot != unk_30) {
            s16 other = unk_0C.at(unk_30);
            unk_24.at(slot) = unk_24.at(unk_30);
            unk_00.at(other) = slot;
            unk_0C.at(slot) = other;
        }
        unk_24.at(unk_30) = Unk_02006a40_Elem();
        unk_18.push_back(id);
    }
    // Its two -1 temporaries are data of every object that reads this header; a file whose object in the ROM has
    // none defines UNK_020069B8_NO_FUNC_02044DB4 first (src/unk_0205d438.cpp).
#ifndef UNK_020069B8_NO_FUNC_02044DB4
    int func_02044db4() {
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

template <class T>
struct Unk_020069f8_T {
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

    static Unk_020069f8_T* s_instance;
    static Unk_020069f8_T* getInstance() {
        if (s_instance == 0) {
            s_instance = new Unk_020069f8_T();
        }
        return s_instance;
    }
    Unk_02006a40* getUnk04() { return &unk_04; }
    // src/unk_0203df5c.cpp calls this; inlined there, its three calls stay calls (README, src/unk_0203df5c.cpp).
    static void reserve(u32 n) { getInstance()->getUnk04()->reserve(n); }
    static Unk_02006a40_Elem* lookup(int id) { return getInstance()->getUnk04()->getElem(id); }

    // The object has these in the reverse of their order here.
    static int func_02044ea4(const char* name);
    static int func_02044db4(const char* name);
    static void func_02044d1c(int id);
    static std::string func_02044c4c(const char* name);
};

template <class T>
Unk_020069f8_T<T>* Unk_020069f8_T<T>::s_instance;

template <class T>
struct Unk_020069b8_T {
    typedef Unk_020069f8_T<T> M;
    s32 id;

    // The object has these in the reverse of their order here.
    void release();
    Unk_020069b8_T(const char* str);
    // An empty id (the entries of the tables' vectors).
    Unk_020069b8_T() : id(-1) {}
    // 0x0204d294, 0x0204d4cc (copies).
    bool func_0204d294() const { return id >= 0; }
    // The entry's index in the tables (0x020473bc, 0x0204b76c, 0x02047bf4 are copies).
    u32 func_020473bc() const { return id + 1; }
    // The id names an entry with a name (0x02047380, 0x0204779c, 0x0204b774, 0x02047bb8 are copies).
    BOOL func_02047380() const {
        BOOL r = FALSE;
        if (func_0204d294() && M::lookup(id)->unk_00.func_0204d244() > 0) {
            r = TRUE;
        }
        return r;
    }
    const char* func_020444e4();
    // Compares the ids (0x0205be40 and 0x0205c5a4 compare through these: written out, the compiler orders the loads
    // otherwise).
    bool operator==(const Unk_020069b8_T& other) const { return id == other.id; }
    bool operator!=(const Unk_020069b8_T& other) const { return id != other.id; }
    // The vehicle settings' std::map keyed by these orders them by id (src/unk_020a863c.cpp).
    bool operator<(const Unk_020069b8_T& other) const { return id < other.id; }
    Unk_020069b8_T& operator=(const Unk_020069b8_T& other);
    Unk_020069b8_T& func_020443bc(const char* str);
    Unk_020069b8_T(const Unk_020069b8_T& other) : id(other.id) {
        if (id >= 0) {
            M::lookup(id)->addRef();
        }
    }
    ~Unk_020069b8_T() { release(); }
};

// The tag types.
struct Unk_020e54cc;
struct Unk_020f35f0;
struct Unk_020f35f4;
struct Unk_020f35f8;
struct Unk_020f35fc;
struct Unk_020f3600;
struct Unk_020f3604;
struct Unk_020f3608;
struct Unk_020f360c;
struct Unk_020f3610;

typedef Unk_020069f8_T<Unk_020e54cc> Unk_020069f8;
typedef Unk_020069b8_T<Unk_020e54cc> Unk_020069b8;
typedef Unk_020069b8_T<Unk_020f3608> Unk_02044310;

#endif
