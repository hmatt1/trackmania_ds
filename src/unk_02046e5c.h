// Classes of src/unk_02046e5c.cpp: the graphics manager Unk_020dd464, its bases, the resource-table template and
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

extern "C" Unk_020fbef4 data_020fbef4;  // the pool of Unk_02070894 objects

struct Unk_02057d90;  // src/unk_0203df5c.h
struct Unk_020538ec;  // src/unk_0203df5c.h
extern "C" u32 func_02057a08(Unk_02057d90* p);

// ---- element types defined elsewhere (their constructors/destructors are other files' functions) ----

// Palettes (0x06c: OBJ, 0x294: BG; [0] main, [1] sub).
#include "unk_0207841c.h"

// Character areas (0x4bc[6]).
#include "unk_02077d68.h"

// OBJ VRAM allocators (0x710[2]).
#include "unk_0207a648.h"

// ---- the counted objects at 0x730, 0x734, 0x738 (made by func_020499d8; named after their constructors) ----
struct Unk_0207179c;  // src/unk_0207179c.h
struct Unk_02071cc4;  // the font: src/unk_02071cc4.h
struct Unk_020711d4;  // src/unk_020711d4.h

// Made by vf2 from the pool data_020ffc18 (0x30 bytes, deleted through a virtual destructor). A light view of the
// class of src/unk_020918c4.h (the bitmap BG of each screen).
struct Unk_020918c4 {
    Unk_020918c4(int a);
    virtual ~Unk_020918c4();
    u8 unk_04[0x2c];
};

// What Unk_02070894::getUnk0C makes. src/unk_02081fd0.cpp has the whole class and defines UNK_02084368_FULL.
// REVISIT: the two declarations of one class; it belongs in a header of its own.
#ifndef UNK_02084368_FULL
struct Unk_02084368 {
    Unk_02084368(void* a, void* b);
    void* func_02081fd0();  // the cell (NNSG2dCellData) of the element's cell index
    void func_02081ff4(u8** chr, u32* size);
    void func_02083018();
    void func_02082070(const fx32* b, u16* c, u8* d);
    void func_01ffd97c();  // ITCM
    u8 unk_00[0x38];
    s32 unk_38;  // -1: the ITCM frame code does not call func_02083018 for it
    u8 unk_3C[0x14];
};
#else
struct Unk_02084368;
#endif
extern "C" Unk_020fbef4 data_020fc428;
#include "unk_02070894.h"
#ifndef UNK_02084368_FULL
inline Unk_02084368* Unk_02070894::getUnk0C() {
    Unk_02084368* p = (Unk_02084368*)unk_0C;  // the base's unk_0C holds what the graphics manager made
    if (p == 0) {
        p = new (data_020fc428) Unk_02084368(&unk_14, this);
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
    Unk_02070894* unk_00;
    Unk_020dd464_48(Unk_02070894* p) : unk_00(p) {}
    bool operator<(const Unk_020dd464_48& o) const { return unk_00->getUnk4A() < o.unk_00->getUnk4A(); }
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
template <class Tag>
struct Unk_0204ce98_T : virtual Unk_020065f0 {
    typedef Unk_020069b8_T<Tag> Id;
    Unk_0204ce98_T() : unk_08(0) {}
    virtual ~Unk_0204ce98_T();
    virtual void vf2() = 0;
    virtual void vf3() = 0;
    virtual void vf4() = 0;
    virtual void vf5() {}
    virtual BOOL vf6() { return FALSE; }
    Id unk_04;
    u8 unk_08;

    u8 func_02047290() { return unk_08; }
    void func_020472d0(const Id& k) { unk_04 = k; }
    // 0x020485ac (Unk_020f3600), 0x0204add0 (Unk_020f35f0)
    const Id& func_020485ac() const { return unk_04; }
};

template <class T> struct Unk_0204c114_T;

// A singleton: getInstance makes the object on first use (0x02050174..0x0205036c, s_instance data_020f56c0..).
template <class T>
struct Unk_02050174_T {
    static T* s_instance;
    static T* getInstance();
};

// A table entry: unk_00 users, unk_04 the name, unk_08 its place in the table's list, unk_0C the object.
template <class T>
struct Unk_0204d0f4_T {
    typedef Unk_0204c114_T<T> Table;
    typedef typename T::Tag Tag;
    typedef Unk_0204ce98_T<Tag> Obj;
    u32 unk_00;
    Unk_020069b8_T<Tag> unk_04;
    std::list<Unk_020f3614_0C>::iterator unk_08;
    Unk_0203fb84_T<Obj> unk_0C;

    Unk_0204d0f4_T() : unk_00(0) {}

    // 0x0204d0f4, 0x0204d37c
    BOOL func_0204d0f4() { return unk_0C.ptr != 0 && unk_0C.ptr->unk_08 != 0; }
    // 0x0204d108, 0x0204d390
    void func_0204d108() {
        if (unk_0C.ptr != 0 && unk_0C.ptr->vf6()) {
            unk_0C.ptr->vf5();
        }
    }
    // 0x0204b0c4 and its copies
    void func_0204b0c4() {
        if (unk_0C != 0 && unk_00 == 0) {
            std::list<Unk_020f3614_0C>::iterator it = unk_08;
            Table* t = Table::Single::getInstance();
            t->unk_0C.erase(it);
            unk_0C = 0;
        }
        if (unk_0C == 0) {
            unk_04.release();
        }
    }
    // 0x020930c0 (src/unk_02092e38.cpp): func_0204b0c4's first half, telling whether the object is gone.
    BOOL func_020930c0() {
        if (unk_0C != 0 && unk_00 == 0) {
            std::list<Unk_020f3614_0C>::iterator it = unk_08;
            Table* t = Table::Single::getInstance();
            t->unk_0C.erase(it);
            unk_0C = 0;
        }
        return unk_0C == 0;
    }
    void func_0204bf70_a(bool flag);
};

// What the tables hand out: a counted pointer that also counts the table's entry.
template <class T>
struct Unk_0204cc20_T {
    typedef Unk_0204c114_T<T> Table;
    typedef Unk_0204ce98_T<typename T::Tag> Obj;
    Unk_0203fb84_T<Obj> p;

    Unk_0204cc20_T();
    Unk_0204cc20_T(const Unk_0204cc20_T& o);
    ~Unk_0204cc20_T();
    Unk_0204cc20_T(const typename Table::Key& k, bool flag, const Unk_0203fb84_T<Obj>& o);
    Unk_0204cc20_T& operator=(const Unk_0204cc20_T& o);
    void func_0204c9d0_a();
    BOOL func_isLoaded() const { return p.ptr != 0 && p.ptr->unk_08; }
};

// The tables (singletons: getInstance 0x02050174..0x0205036c, s_instance data_020f56c0..data_020f56e4); T is
// named after the s_instance and gives the tag and the loader.
template <class T>
struct Unk_0204c114_T {
    typedef typename T::Tag Tag;
    typedef Unk_0204d0f4_T<T> Elem;
    typedef Unk_020069b8_T<Tag> Key;
    typedef Unk_0204cc20_T<T> Handle;
    std::vector<Elem> unk_00;
    std::list<Unk_020f3614_0C> unk_0C;
    u32 unk_18;

    Unk_0204c114_T();
    typedef Unk_02050174_T<Unk_0204c114_T> Single;
    static void reserve(u32 n) { Single::getInstance()->unk_00.reserve(n); }

    // 0x02048584 (Unk_020f56e0): an entry's user is gone.
    void func_02048584(const Key& k) {
        Elem& e = unk_00.at(k.id + 1);
        e.unk_00--;
        if (e.unk_00 == 0 && e.unk_0C.ptr != 0) {
            e.unk_0C.ptr->vf3();
        }
    }
    // Release every entry, last first (vf40, vf42, vf43, vf44).
    static void func_releaseAll() {
        Unk_0204c114_T* t = Single::getInstance();
        std::list<Unk_020f3614_0C>::iterator it = --t->unk_0C.end();
        while (it != t->unk_0C.end()) {
            std::list<Unk_020f3614_0C>::iterator prev = it;
            --prev;
            t->unk_00.at(it->unk_00).func_0204b0c4();
            it = prev;
        }
    }
    // The same through func_020930c0 (src/unk_02092e38.cpp).
    // REVISIT: a twin of func_releaseAll; whether the original had one function with the other's body is not known.
    static void func_releaseAll_b() {
        Unk_0204c114_T* t = Single::getInstance();
        std::list<Unk_020f3614_0C>::iterator it = --t->unk_0C.end();
        while (it != t->unk_0C.end()) {
            std::list<Unk_020f3614_0C>::iterator prev = it;
            --prev;
            t->unk_00.at(it->unk_00).func_020930c0();
            it = prev;
        }
    }
    // Release the entry of a name (vf31, vf32, vf39, vf41).
    static void func_0204d050_b(const Key& k) {
        Unk_0204c114_T* t = Single::getInstance();
        if (k.func_02047380()) {
            u32 i = k.func_020473bc();
            if (i < t->unk_00.size()) {
                t->unk_00.at(i).func_0204b0c4();
            }
        }
    }
    // The same on this table (src/unk_02060598.cpp): inlined, its calls stay calls.
    // REVISIT: a member twin of func_0204d050_b only because 0x02060598 uses the table it already has (no second
    // getInstance) while what it calls stays out of line; the original may have had func_0204d050_b call this.
    void func_0204d050_c(const Key& k) {
        if (k.func_02047380()) {
            u32 i = k.func_020473bc();
            if (i < unk_00.size()) {
                unk_00.at(i).func_0204b0c4();
            }
        }
    }
    // 0x0204d208, 0x0204d490
    BOOL func_0204d208(const Key& k) {
        BOOL ok = TRUE;
        u32 i = k.func_020473bc();
        if (i >= unk_00.size()) {
            ok = FALSE;
        } else if (!unk_00.at(i).unk_04.func_02047380()) {
            ok = FALSE;
        }
        return ok;
    }
    // 0x0204d138, 0x0204d3c0
    Elem& func_0204d138(const Key& k) {
        u32 i = k.func_020473bc();
        if (i >= unk_00.size()) {
            if (i + 1 > unk_18) {
                unk_18 = i + 1;
            }
            if (i + 1 >= unk_00.capacity()) {
                for (u32 n = 0; n < unk_00.size(); n++) {
                }
            }
            unk_00.resize(i + 1);
        }
        Elem& e = unk_00.at(i);
        e.unk_04 = k;
        return e;
    }
    // 0x0204d12c, 0x0204d3b4
    Elem* func_0204d12c(const Key& k) { return &unk_00.at(k.id + 1); }

    Handle func_0204c114(const Key& k, bool flag);
    static BOOL func_0204d050_a(const Key& k) {
        Unk_0204c114_T* t = Single::getInstance();
        if (!t->func_0204d208(k)) {
            t->func_0204d138(k);
        }
        Elem* e = t->func_0204d12c(k);
        e->func_0204d108();
        return e->func_0204d0f4();
    }
    void func_0204c1d4(const Key& k, bool flag);
    std::list<Unk_020f3614_0C>::iterator func_0204c04c(const Key& k) {
        u32 i = k.func_020473bc();
        unk_0C.push_front(Unk_020f3614_0C(i, 0));
        return unk_0C.begin();
    }
};

// The tables, named after their s_instance: their tag and their object loader (other units' functions).
#define UNK_0204C114_TABLE(name, tag)                                                                                 \
    struct name {                                                                                                     \
        typedef tag Tag;                                                                                              \
        static Unk_0203fb84_T<Unk_0204ce98_T<tag> > create(const Unk_020069b8_T<tag>& k, BOOL flag);                  \
    };
UNK_0204C114_TABLE(Unk_020f56c0, Unk_020f3610)  // loader func_02079eb4
UNK_0204C114_TABLE(Unk_020f56c4, Unk_020f3610)  // func_02079b84
UNK_0204C114_TABLE(Unk_020f56c8, Unk_020f3610)  // func_02079770
UNK_0204C114_TABLE(Unk_020f56dc, Unk_020f3610)  // func_0207a1c8
UNK_0204C114_TABLE(Unk_020f56e4, Unk_020f3600)  // func_020718e4
UNK_0204C114_TABLE(Unk_020f56d8, Unk_020f3600)  // func_020713c8
UNK_0204C114_TABLE(Unk_020f56e0, Unk_020f3600)  // func_02070e28
UNK_0204C114_TABLE(Unk_020f56d0, Unk_020f3604)  // func_02055fa0
UNK_0204C114_TABLE(Unk_020f56d4, Unk_020f35f0)  // func_02054d08
UNK_0204C114_TABLE(Unk_020f56cc, Unk_020f35f0)  // func_020598f8
// The 11th table, the startup unit's (src/unk_0203df5c.cpp: getInstance 0x0203fcac, ARM; s_instance 0x020f3614).
// Unk_02060a0c::func_02060598 and func_0206073c (Thumb, elsewhere) use it.
UNK_0204C114_TABLE(Unk_020f3614, Unk_020f3608)

// The singleton, the tables' constructor (defined outside the class: defined in it, it changes the order of the
// startup unit's template copies).
template <class T>
T* Unk_02050174_T<T>::s_instance;

template <class T>
inline Unk_0204c114_T<T>::Unk_0204c114_T() : unk_18(0) {}

template <class T>
T* Unk_02050174_T<T>::getInstance() {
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
    (void)Unk_02050174_T<Unk_0204c114_T<Unk_020f56e4> >::s_instance;
    (void)Unk_02050174_T<Unk_0204c114_T<Unk_020f56e0> >::s_instance;
    (void)Unk_02050174_T<Unk_0204c114_T<Unk_020f56dc> >::s_instance;
    (void)Unk_02050174_T<Unk_0204c114_T<Unk_020f56d8> >::s_instance;
    (void)Unk_02050174_T<Unk_0204c114_T<Unk_020f56d4> >::s_instance;
    (void)Unk_02050174_T<Unk_0204c114_T<Unk_020f56d0> >::s_instance;
    (void)Unk_02050174_T<Unk_0204c114_T<Unk_020f56cc> >::s_instance;
    (void)Unk_02050174_T<Unk_0204c114_T<Unk_020f56c8> >::s_instance;
    (void)Unk_02050174_T<Unk_0204c114_T<Unk_020f56c4> >::s_instance;
    (void)Unk_02050174_T<Unk_0204c114_T<Unk_020f56c0> >::s_instance;
}


// The tables' objects (only what this unit uses), named after their loaders.
#include "unk_02054d08.h"
#include "unk_020711d4.h"
#include "unk_0207179c.h"
#include "unk_02071cc4.h"
struct Unk_0207a1c8 : Unk_0204ce98_T<Unk_020f3610> {
    u8 unk_09[0xb];
    Unk_0204701c_Data* unk_14;
};
#include "unk_020598f8.h"

typedef Unk_0204cc20_T<Unk_020f56d4> Unk_020dd464_B74;

// A row of 16 words (0x608, 0x688: [2][16]).
typedef s32 Unk_020dd464_608[16];
// Palette numbers by colour, main and sub screen (0x78c[2][4]).
typedef s32 Unk_020dd464_78C[4];

// vf80's argument (the draw list's elements of type 1) and what it makes for it (0x78 bytes from the pool
// data_020fbf64; the constructor is ARM code at 0x020738a0). A view: the class is in src/unk_02071d9c.cpp.
#include "unk_020559dc.h"
struct dsVisual3dContext {
    u8 unk_00[0x8];
    s32 unk_08;  // the id it was made for (the frame code remakes it when the element's unk_1C differs)
    u8 unk_0C[0x6c];
    dsVisual3dContext(Unk_020069b8_T<Unk_020f35f0> id, elVisual3d* p);
};

// vf74's argument and what it makes (0xe0 bytes from the pool data_020fc3b4; the constructor is ARM code at
// 0x02080778).
struct Unk_02047bfc;
struct Unk_02080778 {
    u8 unk_00[0xe0];
    Unk_02080778(void* a, Unk_02047bfc* p);
};
// The draw list's elements of type 3 (src/unk_02047bfc.h).
#include "unk_02047bfc.h"
// Elements of type 4.
struct Unk_02057a08_E4 {
    u8 unk_00[0x34];
    u8 unk_34;
};

// vf59's first argument: +0x0c made on first use, from +0x38.
struct Unk_02089b20 {
    Unk_02089b20(void* a, void* b, int c);
    u8 unk_00[0x80];
};
extern "C" Unk_020fbef4 data_020ff9b0;
struct Unk_020486a8_A {
    u8 unk_00[0xc];
    Unk_02089b20* unk_0C;
    u8 unk_10[0x28];
    u8 unk_38[1];

    Unk_02089b20* getUnk0C() {
        Unk_02089b20* p = unk_0C;
        if (p == 0) {
            p = new (data_020ff9b0) Unk_02089b20(unk_38, this, 1);
            unk_0C = p;
        }
        return p;
    }
};

// The vector code comes in the order the file first needs the vectors' classes: std::vector<u32>'s reallocate_copy
// (0x0204e844), then Unk_020f56e0's table (0x0204e8cc.., needed by Unk_027e04b0 below), then the manager's other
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
    Unk_0204c114_T<Unk_020f56e0>::Handle unk_18;
};
template <class T> struct Unk_020dd714_T;
struct Unk_020dd5c8;
extern "C" Unk_020dd5c8* data_020e54c4;

template <class T>
struct Unk_020dd714_T {
    Unk_020dd714_T();
    virtual ~Unk_020dd714_T();
};

struct Unk_020dd5c8 : Unk_020dd714_T<Unk_020dd5c8> {
    u8 unk_04;
    u8 unk_05;
    Unk_020dd5c8();
    virtual void vf2(int mode) = 0;
    virtual u32 vf3() = 0;
    virtual void vf4(u8 v) = 0;
    virtual u8 vf5() = 0;
    virtual BOOL vf6(u32 a, const VecFx32* pWorld, int* px, int* py) = 0;
    virtual BOOL vf7(u32 a, int px, int py, VecFx32* pNear, VecFx32* pFar) = 0;
    virtual void vf8(u8 v) = 0;
    virtual void vf9(const Unk_020dd464_7B8* c) = 0;
    virtual void vf10(int i, const VecFx32* a, const Unk_020dd464_7B8* b) = 0;
    virtual void vf11(u8 v) = 0;
    virtual u32 vf12() = 0;
    virtual u32 vf13() = 0;
    virtual u32 vf14() = 0;
    virtual int vf15() = 0;
    virtual void vf16(int x, int y, int color, const char* fmt, ...) = 0;
    virtual void vf17(int x, int y, int color, const char* fmt, ...) = 0;
    virtual void vf18(int x, int y, int color, const char* fmt, ...) = 0;
    virtual void vf19(int x, int y, int color, const char* fmt, ...) = 0;
    virtual void vf20(u32 color, int sel) = 0;
    virtual void vf21(int y, int color, const char* fmt, ...) = 0;
    virtual void vf22(int y, int color, const char* fmt, ...) = 0;
    virtual void vf23(s32 a, s32 b) = 0;
    virtual void vf24(s32 a, s32 b) = 0;
    virtual void vf25(u8 v) = 0;
    virtual void vf26(u8 v) = 0;
    virtual void vf27(int a) = 0;
    virtual void vf28(int a) = 0;
    virtual void vf29(int a) = 0;
    virtual void vf30(int a) = 0;
    virtual BOOL vf31(const Unk_020069b8_T<Unk_020f35f0>& k) = 0;
    virtual BOOL vf32(const Unk_020069b8_T<Unk_020f3604>& k) = 0;
    virtual void vf33(const Unk_020069b8_T<Unk_020f35f0>& k, BOOL flag) = 0;
    virtual void vf34(const Unk_020069b8_T<Unk_020f3604>& k) = 0;
    virtual void vf35(const Unk_020069b8_T<Unk_020f35f0>& k) = 0;
    virtual void vf36(const Unk_020069b8_T<Unk_020f3600>& k, BOOL flag) = 0;
    virtual void vf37(const Unk_020069b8_T<Unk_020f3610>& k) = 0;
    virtual void vf38(const Unk_020069b8_T<Unk_020f3610>& k) = 0;
    virtual void vf39(const Unk_020069b8_T<Unk_020f35f0>& k) = 0;
    virtual void vf40() = 0;
    virtual void vf41(const Unk_020069b8_T<Unk_020f3604>& k) = 0;
    virtual void vf42() = 0;
    virtual void vf43() = 0;
    virtual void vf44() = 0;
    virtual void vf45(u32 a, s32 b, s32 c, s32 d, u8 sub) = 0;
    virtual void vf46(u32 a, s32 b, BOOL sub) = 0;
    virtual void vf47(u8 a, u8 b) = 0;
    virtual void vf48(u32 i, u8 a, Unk_020dd464_7B8 b, Unk_020dd464_7B8 c, Unk_020dd464_7B8 d) = 0;
    virtual void vf49(u32 a, Unk_020dd464_7B8 color, s32 b, int c) = 0;
    virtual void vf50(Unk_02070894** objs, u32 n, int mode, u8 flag) = 0;
    virtual void vf51(int i, s32 v) = 0;  // v is stored as a u16; 0x02095fec passes it untruncated
    virtual void vf52(const Unk_020069b8_T<Unk_020f35f0>& k, int b) = 0;
    virtual void vf53() = 0;
    virtual BOOL vf54(const Unk_020069b8_T<Unk_020f35f0>& k, VecFx32* out) = 0;
    virtual void vf55(Unk_02070894* obj, u32 a) = 0;
    virtual void vf56(const VecFx32* pos) = 0;
    virtual void vf57(const VecFx32* a, const VecFx32* b) = 0;
    virtual void vf58() = 0;
    virtual void vf59(Unk_020486a8_A* a, Unk_02070894* b, u32 c, u8 d) = 0;
    virtual void vf60(Unk_02070894* obj, u32 a, u32 b) = 0;
    virtual void vf61(int i) = 0;
    virtual void vf62(const VecFx32* pos, u32 a, int i) = 0;
    virtual void vf63(u32 a, u32 b, int i) = 0;
    virtual int vf64(const VecFx32* pos, int i) = 0;
    virtual void vf65(const u8* str, s32 a, s32 b, s32 c, u8 d, s32 e) = 0;
    virtual void vf66(s32 v) = 0;
    virtual void vf67(u32 a, int b, const Unk_020069b8_T<Unk_020f3600>& id, u8 sub) = 0;
    virtual void vf68() = 0;
    virtual void vf69(BOOL sub, int start, int count, const void* src) = 0;
    virtual BOOL vf70(const Unk_020069b8_T<Unk_020f3610>& id, void* dst, int start, int count) = 0;
    virtual BOOL vf71(const Unk_020069b8_T<Unk_020f3600>& id, void* dst, int start, int count) = 0;
    virtual void vf72(const Unk_020069b8_T<Unk_020f3610>& id, int which) = 0;
    virtual void vf73(BOOL which) = 0;
    virtual void vf74(Unk_02047bfc* p, u32 i, u16 v) = 0;
    virtual u8 vf75() = 0;
    virtual BOOL vf76() = 0;
    virtual u8 vf77() = 0;
    virtual void vf78(u8 v) = 0;
    virtual void vf79(const Unk_020069b8_T<Unk_020f35f0>& id) = 0;
    virtual void vf80(elVisual3d* p) = 0;
};

struct Unk_020dd464 : Unk_020dd5c8 {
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
    Unk_0203fb84_T<Unk_0207179c> unk_730;
    Unk_0203fb84_T<Unk_02071cc4> unk_734;
    Unk_0203fb84_T<Unk_020711d4> unk_738;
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
    Unk_0203fb84_T<Unk_02070894> unk_87C[8];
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
    Unk_020918c4* unk_904[2];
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
    std::vector<Unk_020dd464_B74> unk_B74;
    Unk_020dd464();
    virtual ~Unk_020dd464();
    virtual void vf2(int mode);
    virtual u32 vf3();
    virtual void vf4(u8 v);
    virtual u8 vf5();
    virtual BOOL vf6(u32 a, const VecFx32* pWorld, int* px, int* py);
    virtual BOOL vf7(u32 a, int px, int py, VecFx32* pNear, VecFx32* pFar);
    virtual void vf8(u8 v);
    virtual void vf9(const Unk_020dd464_7B8* c);
    virtual void vf10(int i, const VecFx32* a, const Unk_020dd464_7B8* b);
    virtual void vf11(u8 v);
    virtual u32 vf12();
    virtual u32 vf13();
    virtual u32 vf14();
    virtual int vf15();
    virtual void vf16(int x, int y, int color, const char* fmt, ...);
    virtual void vf17(int x, int y, int color, const char* fmt, ...);
    virtual void vf18(int x, int y, int color, const char* fmt, ...);
    virtual void vf19(int x, int y, int color, const char* fmt, ...);
    virtual void vf20(u32 color, int sel);
    virtual void vf21(int y, int color, const char* fmt, ...);
    virtual void vf22(int y, int color, const char* fmt, ...);
    virtual void vf23(s32 a, s32 b);
    virtual void vf24(s32 a, s32 b);
    virtual void vf25(u8 v);
    virtual void vf26(u8 v);
    virtual void vf27(int a);
    virtual void vf28(int a);
    virtual void vf29(int a);
    virtual void vf30(int a);
    virtual BOOL vf31(const Unk_020069b8_T<Unk_020f35f0>& k);
    virtual BOOL vf32(const Unk_020069b8_T<Unk_020f3604>& k);
    virtual void vf33(const Unk_020069b8_T<Unk_020f35f0>& k, BOOL flag);
    virtual void vf34(const Unk_020069b8_T<Unk_020f3604>& k);
    virtual void vf35(const Unk_020069b8_T<Unk_020f35f0>& k);
    virtual void vf36(const Unk_020069b8_T<Unk_020f3600>& k, BOOL flag);
    virtual void vf37(const Unk_020069b8_T<Unk_020f3610>& k);
    virtual void vf38(const Unk_020069b8_T<Unk_020f3610>& k);
    virtual void vf39(const Unk_020069b8_T<Unk_020f35f0>& k);
    virtual void vf40();
    virtual void vf41(const Unk_020069b8_T<Unk_020f3604>& k);
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45(u32 a, s32 b, s32 c, s32 d, u8 sub);
    virtual void vf46(u32 a, s32 b, BOOL sub);
    virtual void vf47(u8 a, u8 b);
    virtual void vf48(u32 i, u8 a, Unk_020dd464_7B8 b, Unk_020dd464_7B8 c, Unk_020dd464_7B8 d);
    virtual void vf49(u32 a, Unk_020dd464_7B8 color, s32 b, int c);
    virtual void vf50(Unk_02070894** objs, u32 n, int mode, u8 flag);
    virtual void vf51(int i, s32 v);
    virtual void vf52(const Unk_020069b8_T<Unk_020f35f0>& k, int b);
    virtual void vf53();
    virtual BOOL vf54(const Unk_020069b8_T<Unk_020f35f0>& k, VecFx32* out);
    virtual void vf55(Unk_02070894* obj, u32 a);
    virtual void vf56(const VecFx32* pos);
    virtual void vf57(const VecFx32* a, const VecFx32* b);
    virtual void vf58();
    virtual void vf59(Unk_020486a8_A* a, Unk_02070894* b, u32 c, u8 d);
    virtual void vf60(Unk_02070894* obj, u32 a, u32 b);
    virtual void vf61(int i);
    virtual void vf62(const VecFx32* pos, u32 a, int i);
    virtual void vf63(u32 a, u32 b, int i);
    virtual int vf64(const VecFx32* pos, int i);
    virtual void vf65(const u8* str, s32 a, s32 b, s32 c, u8 d, s32 e);
    virtual void vf66(s32 v);
    virtual void vf67(u32 a, int b, const Unk_020069b8_T<Unk_020f3600>& id, u8 sub);
    virtual void vf68();
    virtual void vf69(BOOL sub, int start, int count, const void* src);
    virtual BOOL vf70(const Unk_020069b8_T<Unk_020f3610>& id, void* dst, int start, int count);
    virtual BOOL vf71(const Unk_020069b8_T<Unk_020f3600>& id, void* dst, int start, int count);
    virtual void vf72(const Unk_020069b8_T<Unk_020f3610>& id, int which);
    virtual void vf73(BOOL which);
    virtual void vf74(Unk_02047bfc* p, u32 i, u16 v);
    virtual u8 vf75();
    virtual BOOL vf76();
    virtual u8 vf77();
    virtual void vf78(u8 v);
    virtual void vf79(const Unk_020069b8_T<Unk_020f35f0>& id);
    virtual void vf80(elVisual3d* p);
    virtual u8 vf81();
    virtual u8 vf82();
    void func_01ff8484(Unk_020538ec* c, Unk_02057d90* v);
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
