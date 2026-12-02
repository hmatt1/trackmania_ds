// The object of src/unk_0205e334.cpp (0x0205e334..0x02060598): Unk_020deacc, the one object behind 0x020f57b4
// (NitroMain makes it), which holds the counted shapes of src/unk_0205d438.h, tests segments and shapes against
// them through a table of pair tests by type (data_020f5734), makes the shapes in their pools and draws them through
// data_020f5728. Other code reaches it through that pointer (0x020f57b4) and the interface Unk_020debe8.
#ifndef UNK_0205E334_H
#define UNK_0205E334_H

#include <nitro.h>
#include <vector>

#include "unk_0205d438.h"
#include "unk_020578d4.h"

typedef Unk_0205d438_Seg Unk_020deacc_SegIn;
typedef Unk_0205d438_Hit Unk_020deacc_Hit;

// A pair test of data_020f5734 (by the two shapes' types): unk_00 tests the pair, with the two shapes swapped when
// unk_04 is set. NitroMain's object fills three of the sixteen (sphere against sphere, box and Unk_0206e6c4).
struct Unk_020f5734 {
    BOOL (*unk_00)(Unk_020de838* a, Unk_020de838* b, Unk_0205d438_Hit* hit, u8 swap);
    u8 unk_04;
    Unk_020f5734() {}
};
extern Unk_020f5734 data_020f5734[4][4];

// A segment to test (vf10) and the list its hits go to.
struct Unk_020deacc_Seg {
    Unk_0205d438_Seg unk_00;
    std::vector<Unk_0205d438_Hit>* unk_1C;
};

// What the shape of type 2 keeps in unk_58 (0x30 bytes): a hit among two words.
struct Unk_0206e6c4_58 {
    u32 unk_00;
    Unk_0205d438_Hit unk_04;
    u32 unk_2C;
};

extern "C" Unk_020fbef4 data_020fbebc;

// The shape of type 2 (0x2a0 bytes, from the pool data_020fbebc; src/unk_0206daa8.cpp): a collision mesh of the 12th
// table (unk_54, by the name unk_50) and twelve hits.
struct Unk_0206e6c4 : Unk_020dea38 {
    Unk_020069b8_T<Unk_020f35f0> unk_50;
    Unk_0204cc20_T<Unk_020f57b8> unk_54;
    Unk_0206e6c4_58 unk_58[12];

    Unk_0206e6c4(Unk_020069b8_T<Unk_020f35f0> k, u32 v);
    virtual ~Unk_0206e6c4();
    virtual BOOL vf0(const Unk_0205d438_Seg* seg, Unk_0205d438_Hit* hit);
    virtual void vf3(u32 a, u32 b);
    virtual void vf4(u32 a, u32 b);
    virtual void vf5(u32 a, u32 b, u32 c);
    virtual void vf8(u32 a, u32 b);
    virtual BOOL vf9(std::vector<Unk_020deacc_Seg>* segs, VecFx32* lo, VecFx32* hi);
    void func_0206dd68(u32 a, u32 b);
    static void operator delete(void* p, size_t size) { func_0207a6e4(&data_020fbebc, p, size, size); }
};

// The base keeps its s_instance (0x020f57b4, the object's .bss) pointing at the object while it lives (vtable
// 0x020dec44).
// REVISIT: a guess that the pointer is the template's static member: as a plain global it is sorted with the file's
// other data and comes before the pair-test table, as a class template static it comes after it, as in the ROM.
// The backup object's base (src/unk_0205cc9c.cpp, data_020f362c) may be the same.
template <class T>
struct Unk_020dec44_T {
    static T* s_instance;
    Unk_020dec44_T() { s_instance = (T*)this; }
    virtual ~Unk_020dec44_T() { s_instance = 0; }
};
template <class T>
T* Unk_020dec44_T<T>::s_instance;

// The interface (vtable 0x020debe8: slots 2..20 pure).
class Unk_020debe8 : public Unk_020dec44_T<Unk_020debe8> {
public:
    // REVISIT: declared (inline) only for the order of the destructor copies (0x0205f4ac..: the base's D0, then
    // this class's D1, D0); left implicit, they came after the shapes'.
    virtual ~Unk_020debe8() {}
    virtual Unk_020de838* vf2(fx32 r, u32 mask) = 0;
    virtual Unk_020de838* vf3(const VecFx32* half, u32 mask) = 0;
    virtual Unk_020de838* vf4(const VecFx32* n, fx32 d, u32 mask, s32 v) = 0;
    virtual Unk_020de838* vf5(const Unk_020069b8_T<Unk_020f35f0>& k, u32 v) = 0;
    virtual Unk_020de838* vf6(const Unk_020069b8_T<Unk_020f35f0>& k, u32 a, u32 b, u32 c, u32 v) = 0;
    virtual BOOL vf7(Unk_020de838* a, Unk_020de838* b, Unk_0205d438_Hit* hit) = 0;
    virtual BOOL vf8(const Unk_0205d438_Seg* seg, std::vector<Unk_0205d438_Hit>* hits, u32 mask, u32 exclude) = 0;
    virtual void vf9(u32 mask, u32 exclude) = 0;
    virtual void vf10(const Unk_0205d438_Seg* seg, std::vector<Unk_0205d438_Hit>* hits) = 0;
    virtual BOOL vf11() = 0;
    virtual BOOL vf12(Unk_020de838* s, Unk_0205d438_Hit* hit, u32 mask, u32 exclude) = 0;
    virtual void vf13(Unk_020de838* s) = 0;
    virtual void vf14(Unk_020de838* s) = 0;
    virtual void vf15() = 0;
    virtual void vf16() = 0;
    virtual void vf17(u32 a, u32 b) = 0;
    virtual void vf18(u8 v) = 0;
    virtual u8 vf19() = 0;
    virtual u32 vf20() = 0;
};

// The object (vtable 0x020deacc): the shapes unk_04, the segments of this frame unk_10 (vf10 adds, vf11 tests and
// empties), the masks of vf11 unk_1C/unk_20, and the segments' bounds unk_24..unk_30.
class Unk_020deacc : public Unk_020debe8 {
public:
    std::vector<Unk_0203fb84_T<Unk_020de838> > unk_04;
    std::vector<Unk_020deacc_Seg> unk_10;
    u32 unk_1C;
    u32 unk_20;
    VecFx32 unk_24;
    VecFx32 unk_30;
    u8 unk_3C;
    u32 unk_40;

    Unk_020deacc();
    virtual ~Unk_020deacc();
    virtual Unk_020de838* vf2(fx32 r, u32 mask);
    virtual Unk_020de838* vf3(const VecFx32* half, u32 mask);
    virtual Unk_020de838* vf4(const VecFx32* n, fx32 d, u32 mask, s32 v);
    virtual Unk_020de838* vf5(const Unk_020069b8_T<Unk_020f35f0>& k, u32 v);
    virtual Unk_020de838* vf6(const Unk_020069b8_T<Unk_020f35f0>& k, u32 a, u32 b, u32 c, u32 v);
    virtual BOOL vf7(Unk_020de838* a, Unk_020de838* b, Unk_0205d438_Hit* hit);
    virtual BOOL vf8(const Unk_0205d438_Seg* seg, std::vector<Unk_0205d438_Hit>* hits, u32 mask, u32 exclude);
    virtual void vf9(u32 mask, u32 exclude);
    virtual void vf10(const Unk_0205d438_Seg* seg, std::vector<Unk_0205d438_Hit>* hits);
    virtual BOOL vf11();
    virtual BOOL vf12(Unk_020de838* s, Unk_0205d438_Hit* hit, u32 mask, u32 exclude);
    virtual void vf13(Unk_020de838* s);
    virtual void vf14(Unk_020de838* s);
    virtual void vf15();
    virtual void vf16();
    virtual void vf17(u32 a, u32 b);
    virtual void vf18(u8 v) { unk_3C = v; }
    virtual u8 vf19() { return unk_3C; }
    virtual u32 vf20() { return unk_40; }
};

#endif
