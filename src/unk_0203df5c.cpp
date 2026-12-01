// 0x0203df5c..0x0203ff90 (.text), 0x020dd130..0x020dd228 (.data): one translation unit. All of it is ARM code.
//
// Unk_020f35e0 is a singleton (data_020f35e0) whose vtable slots 0 and 1 the game calls once and every frame: slot 0
// loads overlays 1 and 3, reserves room in the tag tables and creates the other singletons; slot 1 runs the state
// table (data_020f3634) once per elapsed frame. Its base Unk_020dd174 is abstract.
// Names are placeholders except where the code shows what a thing is: getInstance, refCount, reserve.
#include <nitro/types.h>

#include <string.h>
#include <vector>
#include <list>

#include "unk_020069b8.h"
#include "unk_02042600.h"
#include "unk_02042aa4.h"

#include <nitro/code32.h>

// The tables' s_instance copies are in .bss in the reverse of the order the file first refers to them, and the ROM
// has them in the order of the tags' names (0x020f35f0 to 0x020f3610): the original referred to the tables in
// this order before Unk_020f35e0::vf0, which refers to them in another. This unused function (the compiler emits
// no code for it) stands for whatever did.
static inline void func_tables() {
    Unk_020069f8_T<Unk_020f3610>::getInstance();
    Unk_020069f8_T<Unk_020f360c>::getInstance();
    Unk_020069f8_T<Unk_020f3608>::getInstance();
    Unk_020069f8_T<Unk_020f3604>::getInstance();
    Unk_020069f8_T<Unk_020f3600>::getInstance();
    Unk_020069f8_T<Unk_020f35fc>::getInstance();
    Unk_020069f8_T<Unk_020f35f8>::getInstance();
    Unk_020069f8_T<Unk_020f35f4>::getInstance();
    Unk_020069f8_T<Unk_020f35f0>::getInstance();
}

// ---- what the unit uses from elsewhere (dsd's names) ----

extern "C" {
typedef u32 FSOverlayID;
BOOL FS_LoadOverlay(int target, FSOverlayID id);
BOOL FS_UnloadOverlay(int target, FSOverlayID id);
u64 OS_GetTick(void);
// dsd's linker script defines these as the overlay numbers (NitroSDK's FS_OVERLAY_ID is such an address).
extern u32 OVERLAY_1_ID[];
extern u32 OVERLAY_2_ID[];
extern u32 OVERLAY_3_ID[];
}
#define OVERLAY_ID(n) ((FSOverlayID)OVERLAY_##n##_ID)

// Counted objects: the count is in a virtual base.
struct Unk_020065f0 {
    virtual ~Unk_020065f0() {}
    s32 refCount;
};

// A counted pointer.
template <class T>
struct Unk_0203fb84_T {
    T* ptr;

    void release() {
        if (ptr != 0) {
            Unk_020065f0& p = *ptr;
            p.refCount--;
            if (p.refCount == 0) {
                delete &p;
            }
        }
    }
    void addRef() {
        if (ptr != 0) {
            ptr->refCount++;
        }
    }
    Unk_0203fb84_T() : ptr(0) {}
    Unk_0203fb84_T(const Unk_0203fb84_T& other) : ptr(other.ptr) { addRef(); }
    ~Unk_0203fb84_T() { release(); }
    Unk_0203fb84_T& operator=(T* p) {
        if (ptr != p) {
            if (ptr != 0) {
                Unk_020065f0& b = *ptr;
                b.refCount--;
                if (b.refCount == 0) {
                    delete &b;
                }
            }
            ptr = p;
            if (ptr != 0) {
                ptr->refCount++;
            }
        }
        return *this;
    }
    T* operator->() const { return ptr; }
    operator T*() const { return ptr; }
};

struct Unk_020538ec : virtual Unk_020065f0 {
    u8 unk_04[8];
    u32 unk_0C;
    u8 unk_10[0x54];
    Unk_020538ec();
};

struct Unk_02057d90 : virtual Unk_020065f0 {
    u8 unk_04[0x24];
    Unk_0203fb84_T<Unk_020538ec> unk_28;
    u8 unk_2C;
    Unk_02057d90(const Unk_020069b8_T<Unk_020f35f8>& name, int a, u32 b);
    void setUnk28(Unk_020538ec* p) { unk_28 = p; }
};

struct Unk_0205d3d4 {
    u8 unk_00[0x14];
    Unk_0205d3d4();
    ~Unk_0205d3d4();
};

struct Unk_0205d338 {
    u32 unk_00;
};

// The objects Unk_020f35e0::func_0203e19c shows (0x58 bytes, from the pool data_020fbef4). Counted: 0x020ce538 keeps
// one in a counted pointer.
struct Unk_02070894 : virtual Unk_020065f0 {
    typedef Unk_020069b8_T<Unk_020f3610> H;

    u8 unk_04[0xc];
    u8 unk_10;
    H unk_14;
    H unk_18;
    H unk_1C;
    u8 unk_20[0xc];
    s32 unk_2C;
    s32 unk_30;
    u8 unk_34[0x12];
    s16 unk_46;
    u8 unk_48[2];
    u8 unk_4A;
    u8 unk_4B;
    u8 unk_4C;
    u8 unk_4D;
    u8 unk_4E_0 : 1;
    u8 unk_4E_1 : 1;
    u8 unk_4E_2 : 1;
    u8 unk_4E_3 : 3;
    u8 unk_4E_6 : 1;
    u8 unk_4F;

    Unk_02070894();
    void func_0203e434(const H& h);
    void func_0203e450(const H& h);
    void func_0203e46c(const H& h);
};

struct Unk_020fbef4;

struct Unk_020f35e4;

// The abstract base of Unk_020f35e0 (0x020dd174 is its vtable). It is defined before Unk_020dd150: the order of
// the two classes decides the order of their vtables in .data and of their functions' copies.
struct Unk_020dd174 {
    virtual void vf0() = 0;
    virtual void vf1(u32 frames) = 0;
    virtual Unk_020f35e4* vf2() { return 0; }
    virtual u8 vf3() = 0;
    virtual ~Unk_020dd174() {}
};

// A file (0x020dd150 is its vtable, with no functions of its own but the destructor).
struct Unk_020dd150 {
    virtual ~Unk_020dd150() {}
    virtual BOOL vf2() = 0;
    virtual s32 vf3(void* buf, s32 size) = 0;
    virtual void vf4() = 0;
    virtual void vf5() = 0;
    virtual s32 vf6() = 0;
};

struct Unk_020f5720 {
    virtual Unk_020dd150* vf0(const char* path, int mode);
};

struct Unk_020e54c4 {
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8(int a);
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25(int a);
    virtual void vf26(int a);
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50(Unk_02070894** objs, int n, int a, int b);
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72(const Unk_020069b8_T<Unk_020f3610>& name, int a);
    virtual void vf73(int a);
};

struct Unk_020e54c0 {
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8(int a, int b);
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
};

struct Unk_020f35ec {
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8(u32 flags);
};

struct Unk_020f5728 {
    u8 unk_00[0x40];
    Unk_020f5728();
};

struct Unk_020f35e8 {
    u8 unk_00[4];
    u8 unk_04;
};

struct Unk_020ffbe0 {
    u8 unk_00[0x438];
    Unk_020ffbe0();
    void func_0208a7c0(int region);
};

struct Unk_020ffcac {
    u8 unk_00[0xa20];
    Unk_020ffcac();
};

struct Unk_020f35d0 {
    u8 unk_00[0x30];
    Unk_020f35d0();
};

struct Unk_020ffc58 {
    u8 unk_00[0x98];
    Unk_020ffc58();
};

struct Unk_020ffc5c {
    u8 unk_00[0x24];
    Unk_020ffc5c();
    int func_02095370();
};

struct Unk_020f3618 {
    u8 unk_000[0xb7];
    u8 unk_0B7;
    u8 unk_0B8[0x93c - 0xb8];
    Unk_020f3618();
};

struct Unk_020f35e4 {
    s32 unk_00;
};

extern "C" {
extern Unk_020f5720* data_020f5720;
extern Unk_020e54c4* data_020e54c4;
extern Unk_020e54c0* data_020e54c0;
extern Unk_020f5728* data_020f5728;
extern Unk_020ffbe0* data_020ffbe0;
extern Unk_020ffcac* data_020ffcac;
extern Unk_020f35d0* data_020f35d0;
extern Unk_02042600* data_020f361c;
extern Unk_020ffc58* data_020ffc58;
extern Unk_020ffc5c* data_020ffc5c;
extern Unk_020f3618* data_020f3618;
extern void* data_020ffadc;
extern Unk_020fbef4 data_020fbef4;

void* func_0207a784(Unk_020fbef4* pool, u32 size, u32 b);
void func_02057a08(Unk_02057d90* p);
void func_0205d388(Unk_0205d3d4* p, u32 tick);
void func_0205d338(Unk_0205d338* p, u32 tick);
void func_0205b1e0(Unk_020f5728* p);
void func_0208a060(void* p);
}

// 0x0203e19c reads data_020ffc5c through a function: a local loaded straight from the global gets another register.
static inline Unk_020ffc5c* Unk_020ffc5c_get() {
    return data_020ffc5c;
}

inline void* operator new(size_t size, Unk_020fbef4& pool) {
    return func_0207a784(&pool, size, size);
}

// ---- the 16-byte entries of Unk_020f3614's vector ----

struct Unk_0203fb10_0C : virtual Unk_020065f0 {};

struct Unk_0203fb10 {
    u32 unk_00;
    Unk_020069b8_T<Unk_020f3608> unk_04;
    u32 unk_08;
    Unk_0203fb84_T<Unk_0203fb10_0C> unk_0C;
};

struct Unk_020f3614_0C {
    u32 unk_00;
};

// A singleton (0x0203fcac); Unk_02060a0c::func_02060598 and func_0206073c (Thumb, elsewhere) use it. unk_18 is a
// count they raise to a new maximum. The constructor is defined outside the class: defined in it, it changes the
// order of the object's template copies.
struct Unk_020f3614 {
    std::vector<Unk_0203fb10> unk_00;
    std::list<Unk_020f3614_0C> unk_0C;
    u32 unk_18;

    Unk_020f3614();
};

inline Unk_020f3614::Unk_020f3614() : unk_18(0) {}

// A singleton of T, created on first use (0x0203fcac is T = Unk_020f3614's).
template <class T>
struct Unk_0203fcac_T {
    static T* s_instance;
    static T* getInstance();
};

template <class T>
T* Unk_0203fcac_T<T>::s_instance;

template <class T>
T* Unk_0203fcac_T<T>::getInstance() {
    if (s_instance == 0) {
        s_instance = new T();
    }
    return s_instance;
}

// ---- Unk_020f35e0 ----

struct Unk_020f35e0;
extern "C" Unk_020f35e0* data_020f35e0;

struct Unk_020f35e0 : Unk_020dd174 {
    Unk_0203fb84_T<Unk_02057d90> unk_04;
    Unk_0203fb84_T<Unk_02057d90> unk_08;
    Unk_0205d3d4 unk_0C;
    Unk_0205d338 unk_20;
    s32 unk_24;
    u32 unk_28;
    u32 unk_2C;
    u8 unk_30;
    u32 unk_34;
    u32 unk_38;
    u32 unk_3C;  // 1: overlay 3 is loaded, 2: overlay 2 is
    s32 unk_40;  // from raw:sku.bin: 0 "eu", 1 "us"
    u8 unk_44;

    Unk_020f35e0() : unk_24(0), unk_28(0), unk_30(0), unk_34(0), unk_38(0), unk_40(0), unk_44(0) {
        unk_40 = 1;
        func_0203e164();
    }
    virtual void vf0();
    virtual void vf1(u32 frames);
    virtual Unk_020f35e4* vf2();
    virtual u8 vf3() { return unk_44; }
    virtual ~Unk_020f35e0();

    static Unk_020f35e0* getInstance();

    void func_0203df64();
    s32 func_0203e0a0();
    void func_0203e0a8();
    void func_0203e0f4();
    void func_0203e140();
    void func_0203e164();
    void func_0203e19c(BOOL show, int a, int b);
    void func_0203e490(BOOL a, Unk_02057d90* b, Unk_02057d90* c);
    void func_0203e970();
};

// The object's .bss has these at 0x020f35e0, 0x020f35e4, 0x020f35e8, 0x020f35ec; the compiler puts globals in
// the reverse of their order here, but the last one last.
extern "C" {
Unk_020f35e4 data_020f35e4;
Unk_020f35ec* data_020f35ec;
Unk_020f35e0* data_020f35e0;
Unk_020f35e8* data_020f35e8;
}

Unk_020f35e0* Unk_020f35e0::getInstance() {
    if (data_020f35e0 == 0) {
        data_020f35e0 = new Unk_020f35e0();
    }
    return data_020f35e0;
}

Unk_020f35e0::~Unk_020f35e0() {
    FS_UnloadOverlay(0, OVERLAY_ID(1));
}

void Unk_020f35e0::vf0() {
    FS_LoadOverlay(0, OVERLAY_ID(1));
    FS_LoadOverlay(0, OVERLAY_ID(3));
    unk_3C = 1;
    Unk_020069f8_T<Unk_020f3610>::reserve(0x40);
    Unk_020069f8_T<Unk_020f3600>::reserve(0x20);
    Unk_020069f8_T<Unk_020e54cc>::reserve(0xc0);
    Unk_020069f8_T<Unk_020f35fc>::reserve(0x200);
    Unk_020069f8_T<Unk_020f3608>::reserve(0x20);
    Unk_020069f8_T<Unk_020f35f8>::reserve(0x20);
    Unk_020069f8_T<Unk_020f35f4>::reserve(0x20);
    Unk_020069f8_T<Unk_020f360c>::reserve(0xe0);
    Unk_020069f8_T<Unk_020f35f0>::reserve(0x180);
    Unk_020069f8_T<Unk_020f3604>::reserve(0x20);
    Unk_0203fcac_T<Unk_020f3614>::getInstance()->unk_00.reserve(0x20);
    if (data_020f5728 == 0) {
        data_020f5728 = new Unk_020f5728();
    }
    data_020f35e8->unk_04 = 0;
    func_0203df64();
    func_0203e490(TRUE, 0, 0);
    Unk_020e54c4* p = data_020e54c4;
    p->vf8(1);
    p->vf25(0);
    p->vf26(0);
    Unk_020ffbe0* q = data_020ffbe0;
    switch (unk_40) {
    case 0:
        q->func_0208a7c0(0);
        break;
    case 1:
        q->func_0208a7c0(1);
        break;
    }
    if (data_020ffcac == 0) {
        data_020ffcac = new Unk_020ffcac();
    }
    if (data_020f35d0 == 0) {
        data_020f35d0 = new Unk_020f35d0();
    }
    if (data_020f3634 == 0) {
        data_020f3634 = new Unk_02042aa4();
    }
    if (data_020ffbe0 == 0) {
        data_020ffbe0 = new Unk_020ffbe0();
    }
    if (data_020ffd2c == 0) {
        data_020ffd2c = new Unk_020ffd2c();
    }
    if (data_020f361c == 0) {
        data_020f361c = new Unk_02042600();
    }
    if (data_020ffc58 == 0) {
        data_020ffc58 = new Unk_020ffc58();
    }
    if (data_020ffc5c == 0) {
        data_020ffc5c = new Unk_020ffc5c();
    }
    if (data_020f3618 == 0) {
        data_020f3618 = new Unk_020f3618();
    }
    data_020f35ec->vf8(0x80022a);
    data_020e54c0->vf8(1, 1);
    data_020f3634->func_020429e8(0);
}

void Unk_020f35e0::vf1(u32 frames) {
    *(vu16*)0x05000000 = 0x7fff;
    u32 n = frames;
    if (unk_44 != 0) {
        if (frames < 2) {
            n = 2;
        }
        if (n > 3) {
            n = 3;
        }
        if (frames < 2) {
            frames = 2;
        }
    } else {
        if (frames > 3) {
            n = 3;
        }
        BOOL b = unk_2C == 1 && n >= 2;
        if (b) {
            n = 1;
        }
        unk_2C = frames;
        if (n > 1) {
            unk_24++;
        }
        if (unk_24 > 25) {
            unk_24 = -1;
            n = 1;
        }
        if (unk_24 < 0) {
            n = 1;
        }
    }
    if (frames > 4) {
        frames = 4;
    }
    while (n != 0) {
        if (data_020f5728 == 0) {
            data_020f5728 = new Unk_020f5728();
        }
        func_0205b1e0(data_020f5728);
        data_020f3634->func_02042954(frames - n + 1);
        unk_28++;
        frames = 1;
        n--;
        if (n != 0) {
            data_020e54c0->vf14();
            func_0208a060(data_020ffadc);
        }
    }
}

Unk_020f35e4* Unk_020f35e0::vf2() {
    return data_020f35e4.unk_00 != 0 ? &data_020f35e4 : 0;
}

void Unk_020f35e0::func_0203e970() {
    if (unk_04 != 0) {
        func_02057a08(unk_04);
    }
    unk_04 = 0;
    if (unk_08 != 0) {
        func_02057a08(unk_08);
    }
    unk_08 = 0;
}

void Unk_020f35e0::func_0203e490(BOOL a, Unk_02057d90* b, Unk_02057d90* c) {
    if (unk_04 != 0 && a) {
        func_02057a08(unk_04);
    }
    if (unk_08 != 0 && a) {
        func_02057a08(unk_08);
    }
    unk_04 = 0;
    unk_08 = 0;
    if (b != 0) {
        unk_04 = b;
        unk_08 = c;
        return;
    }
    unk_04 = new Unk_02057d90(Unk_020069b8_T<Unk_020f35f8>(""), 0, 0x200);
    unk_08 = new Unk_02057d90(Unk_020069b8_T<Unk_020f35f8>(""), 1, 0x200);
    Unk_020538ec* p = new Unk_020538ec();
    p->unk_0C = 0x226000;
    unk_04->setUnk28(p);
    unk_08->setUnk28(p);
}

// 0x0203e19c calls these, twice each, where the compiler would inline them: it inlines a function that more than one
// call uses only while the function is small, and statements that make no code count (with 14 SDK_ASSERTs each,
// these are not inlined either). What made the original's bigger is not known; the pragma stands for it.
#pragma auto_inline off
void Unk_02070894::func_0203e46c(const H& h) {
    unk_14 = h;
    unk_4E_0 = 1;
}

void Unk_02070894::func_0203e450(const H& h) {
    unk_4E_2 = 1;
    unk_1C = h;
}

void Unk_02070894::func_0203e434(const H& h) {
    unk_4E_1 = 1;
    unk_18 = h;
}

#pragma auto_inline reset

void Unk_020f35e0::func_0203e19c(BOOL show, int a, int b) {
    if (show) {
        if (unk_30) {
            return;
        }
        data_020e54c4->vf72(Unk_02070894::H("FrontEnd/cell/loading"), 0);
        Unk_02070894* s1 = new (data_020fbef4) Unk_02070894();
        s1->func_0203e46c(Unk_02070894::H("FrontEnd/cell/loading"));
        s1->func_0203e450(Unk_02070894::H("FrontEnd/cell/loading"));
        s1->func_0203e434(Unk_02070894::H("FrontEnd/cell/loading"));
        s1->unk_2C = 0x60000;
        s1->unk_30 = 0x80000;
        s1->unk_4C = 0;
        s1->unk_4A = 0;
        s1->unk_10 = 1;
        s1->unk_4E_6 = 0;
        s1->unk_46 = 0;
        Unk_02070894* s2 = 0;
        Unk_020ffc5c* c = Unk_020ffc5c_get();
        if (data_020f3618->unk_0B7 != 0 && c->func_02095370() != 0) {
            s2 = new (data_020fbef4) Unk_02070894();
            s2->func_0203e46c(Unk_02070894::H("FrontEnd/cell/loading"));
            s2->func_0203e450(Unk_02070894::H("FrontEnd/cell/loading"));
            s2->func_0203e434(Unk_02070894::H("FrontEnd/cell/loading"));
            s2->unk_2C = 0x78000;
            s2->unk_30 = 0xa4000;
            s2->unk_4C = 0;
            s2->unk_4A = 0;
            s2->unk_10 = 1;
            s16 v = c->func_02095370() + 10;
            s2->unk_4E_6 = 0;
            s2->unk_46 = v;
        }
        Unk_02070894* s[2] = {s1, s2};
        unk_30 = 1;
        data_020e54c4->vf50(s, 2, a, b);
    } else {
        unk_30 = 0;
        data_020e54c4->vf50(0, 0, 0, 1);
        data_020e54c4->vf73(0);
    }
}

void Unk_020f35e0::func_0203e164() {
    u32 t = (u32)(OS_GetTick() & 0xffffffff);
    unk_38 = t;
    unk_34 = t;
    func_0203e140();
}

void Unk_020f35e0::func_0203e140() {
    func_0205d388(&unk_0C, unk_38);
    func_0205d338(&unk_20, unk_34);
}

void Unk_020f35e0::func_0203e0f4() {
    if (unk_3C & 1) {
        FS_UnloadOverlay(0, OVERLAY_ID(3));
    }
    if (!(unk_3C & 2)) {
        FS_LoadOverlay(0, OVERLAY_ID(2));
    }
    unk_3C = 2;
}

void Unk_020f35e0::func_0203e0a8() {
    if (unk_3C & 2) {
        FS_UnloadOverlay(0, OVERLAY_ID(2));
    }
    if (!(unk_3C & 1)) {
        FS_LoadOverlay(0, OVERLAY_ID(3));
    }
    unk_3C = 1;
}

s32 Unk_020f35e0::func_0203e0a0() {
    return unk_40;
}

void Unk_020f35e0::func_0203df64() {
    Unk_020dd150* f = data_020f5720->vf0("raw:sku.bin", 1);
    if (f->vf2()) {
        u32 n = f->vf6();
        if (n > 8) {
            n = 8;
        }
        char* buf = new char[n + 1];
        f->vf3(buf, n);
        buf[n] = 0;
        f->vf5();
        BOOL found = TRUE;
        if (strcmp(buf, "eu") == 0) {
            unk_40 = 0;
        } else if (strcmp(buf, "us") == 0) {
            unk_40 = 1;
        } else {
            found = FALSE;
        }
        if (!found) {
            unk_40 = 0;
        }
        delete[] buf;
    }
    delete f;
}
