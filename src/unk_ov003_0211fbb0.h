// Overlay 3's screen classes Unk_ov003_02112a20 (vtable 0x02124b74, 15 slots), Unk_ov003_0211113c (0x02124ac0, 27
// slots) and Unk_ov003_0211fbb0 (0x02126c74, 29 slots), and the classes of the main program derived from them
// (src/unk_020c5d20.cpp, ...). Their own functions are overlay 3's (Thumb); their small inline virtual functions are
// ARM copies in the main program's objects that use them first (0x020c5d80..0x020c5da0 in src/unk_020c5d20.cpp,
// 0x020cf98c, 0x020cf990 in the object at 0x020cf7e8). The derived classes' files declare what they override.
// The slots' signatures are only known where code calls or defines them; the others are placeholders (void, no
// arguments). Include it inside a code32 block (the inline functions are ARM code), after "unk_0208a960.h" (Unk_Ptr;
// that header has no include guard and includes <nitro.h>, which would end the code32 block).
// Names are placeholders except where the code shows what a thing is.
#ifndef UNK_OV003_0211FBB0_H
#define UNK_OV003_0211FBB0_H

#include <nitro/types.h>

#include "unk_02042750.h"

// constructor 0x02112a20 (its argument is the index, as Unk_02042750's), destructor 0x02112880.
// REVISIT: the fields are what src/unk_020c5d20.cpp and src/unk_020d2f14.cpp use.
struct Unk_ov003_02112a20 : Unk_02042750 {
    s32 unk_10;
    u8 unk_14[0x40 - 0x14];
    Unk_Ptr<Unk_02090a08> unk_40;
    Unk_Ptr<Unk_02090a08> unk_44;
    u8 unk_48[0x58 - 0x48];

    Unk_ov003_02112a20(u32 index);
    virtual ~Unk_ov003_02112a20();
    virtual void vf2(u32 flags);
    virtual void vf3(int arg);
    virtual void vf4(int arg);
    virtual void vf5(int arg);
    virtual void vf6(u32 flags);
    virtual void vf7();
    virtual void vf8(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b);
    virtual void vf9() {}                // 0x020c5d9c
    virtual const char* vf10();
    virtual const char* vf11();
    virtual BOOL vf12() { return TRUE; }  // 0x020c5da0
    virtual void vf13(s32 a, int b, int c, int d, int e);
    virtual void vf14();

    // REVISIT: inline ARM functions (copies at 0x020d0714 and 0x020d06f4 in the object at 0x020cf7e8, not linked
    // yet), declared here without their bodies so that no other unit makes a copy.
    Unk_Ptr<Unk_02090a08> func_020d0714();
    Unk_Ptr<Unk_02090a08> func_020d06f4();
};

// constructor 0x0211113c
struct Unk_ov003_0211113c : Unk_ov003_02112a20 {
    virtual void vf3(int arg);
    virtual void vf5(int arg);
    virtual void vf7();
    virtual void vf8(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b);
    virtual void vf13(s32 a, int b, int c, int d, int e);
    virtual void vf15();
    virtual void vf16() {}  // 0x020c5d80
    virtual void vf17() {}  // 0x020c5d84
    virtual void vf18() {}  // 0x020c5d88
    virtual void vf19() {}  // 0x020c5d8c
    virtual void vf20() {}  // 0x020c5d90
    virtual void vf21() {}  // 0x020cf98c
    virtual void vf22();
    virtual BOOL vf23(int i) { return TRUE; }  // 0x020cf990
    virtual BOOL vf24() { return TRUE; }       // 0x020c5d94
    virtual void vf25() = 0;
    virtual void vf26();
};

// constructor 0x0211fbb0 (its argument is the index, as Unk_02042750's), destructor 0x0211f900.
// REVISIT: the fields are what src/unk_020c5d20.cpp uses: the items at 0x64 (0x3c bytes each, the s32 at 0x10 an
// index into data_020ffdc8's records), 0x80 and 0xe8.
struct Unk_ov003_0211fbb0_Item {
    u8 unk_00[0x10];
    s32 unk_10;
    u8 unk_14[0x3c - 0x14];
};

struct Unk_ov003_0211fbb0 : Unk_ov003_0211113c {
    u8 unk_58[0x64 - 0x58];
    Unk_ov003_0211fbb0_Item* unk_64;
    u8 unk_68[0x80 - 0x68];
    s32 unk_80;
    u8 unk_84[0xe8 - 0x84];
    u8 unk_E8;

    Unk_ov003_0211fbb0(u32 index);
    virtual ~Unk_ov003_0211fbb0();
    virtual void vf3(int arg);
    virtual void vf5(int arg);
    virtual void vf8(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b);
    virtual void vf21();
    virtual void vf22();
    virtual void vf25();
    virtual int vf27() = 0;
    virtual void vf28();
};

#endif
