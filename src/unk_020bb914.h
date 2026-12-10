// Unk_020bb914: the base of 26 of the classes 0x02042b70 creates (src/unk_02042a10.cpp declares it only as far as
// that file needs). Its constructor is 0x020bb914 and its vtable 0x020e3124 (28 slots); its own functions are Thumb
// code in 0x020ba5b4..0x020bd574, still copied from the ROM, and its small virtual functions are ARM code at
// 0x020b8b00..0x020b8b68. The derived classes' files (src/unk_020c5718.cpp, ...) declare what they override.
// Slots and parameters are what the derived classes' code shows; names are placeholders.
#ifndef UNK_020BB914_H
#define UNK_020BB914_H

#include <nitro/types.h>

#include <vector>

#include "unk_02042750.h"
#include "unk_0208a960.h"

// A 0x48-byte item (0x020bb9d0 is its constructor): unk_00 the text of the name (data_020ffbe0's), then the three
// values given. Unk_020c56ec (src/unk_020c4f64.cpp) sets the fields from unk_18 on.
// REVISIT: the item's own text as a struct, as the ROM copies it with a byte loop in member order.
struct Unk_020bb9d0_Text {
    char unk_00[12];
    operator char*() { return unk_00; }
};

// What an item leads to (the constructor's second value): compared with 5, 100..104, 149 and 152 by the base and
// handed to vf7 as the next screen's number. It is an enumeration: the ROM's std::swap of two items (0x020c8f0c,
// src/unk_020c70c0.cpp) keeps only word 0 of its temporary in a register, which an enum at 0x04 gives and s32, u32,
// int, a pointer or fx32 there do not (docs/2026-12-07_object_020c70c0_notes.md, "The item's member types").
// REVISIT: no enumerator's name is known, so the values stay numbers and the constructor casts.
enum Unk_020bb9d0_04 { Unk_020bb9d0_04_0 };

struct Unk_020bb9d0 {
    const char* unk_00;
    Unk_020bb9d0_04 unk_04;
    s32 unk_08;  // 1 or 2: which sound vf7 plays
    u8 unk_0C;
    s32 unk_10;
    s32 unk_14;
    u8 unk_18;
    Unk_020bb9d0_Text unk_19;
    // The ROM copies an item member by member with a generated copy constructor (0x020ca1d8 out of line; inlined in
    // the base's push_back copies 0x020b94b8 and 0x020bbedc) and passes items by value as the address of a temporary:
    // some member has a user copy constructor. The positions are the game's vector class, which has one.
    // REVISIT: any one of the three as Unk_Vec2 gives the ROM's code; that all three are is not shown by the code.
    Unk_Vec2 unk_28;  // where the item's own text (unk_19) goes
    s32 unk_30;       // a sprite's number (0: none)
    Unk_Vec2 unk_34;  // and its place
    s32 unk_3C;       // a second sprite
    Unk_Vec2 unk_40;

    Unk_020bb9d0(const char* name, s32 a, s32 b, u8 c);
    // 0x020bb9a0: the same with the text itself. REVISIT: the parameter's type only has to differ from the name's.
    Unk_020bb9d0(char* text, s32 a, s32 b, u8 c);
};

// The items (unk_64). The derived classes' files call push_back on it (their vf15): each object gets its own copies
// of the vector's functions, which the link drops for the base's (0x020b9448 and what it calls), and with them the
// "vector length error" that ends each of those files' strings.
typedef std::vector<Unk_020bb9d0> Unk_020bb914_Items;

// A 12-byte element of the second vector (unk_70; one per item shown, 0x020b8f50 makes it): three nodes of the
// texts' tree.
struct Unk_0208e034;
struct Unk_0208fd8c;
struct Unk_020bb914_70 {
    Unk_Ptr<Unk_0208e034> unk_00;  // the item's node
    Unk_Ptr<Unk_0208fd8c> unk_04;  // its text
    Unk_Ptr<Unk_0208e034> unk_08;
};

// What vf15 fills in (the base keeps it at 0x2C; vf26 sets the defaults before calling vf15).
struct Unk_020bb914_15 {
    s32 unk_00;  // a text's number (-1: none), shown as the title
    s32 unk_04;
    u8 unk_08;
    s32 unk_0C;
    u32 unk_10;  // how many items are shown at once
    u8 unk_14;
    fx32 unk_18;  // the first item's y
    fx32 unk_1C;  // the step between items (0: the height left divided by unk_10)
    fx32 unk_20;
    u8 unk_24;
    u8 unk_25;
    s32 unk_28;
    s32 unk_2C;
    fx32 unk_30;
    fx32 unk_34;
};

struct Unk_020bb914 : Unk_02042750 {
    u32 unk_10;  // the item the pad is on (0x020b8b6c)
    s32 unk_14;
    u8 unk_18;
    u8 unk_19;
    u8 unk_1A;  // set by the race result screens (src/unk_020bdbf0.cpp) for a new record
    u8 unk_1B;
#ifndef UNK_020BB914_OWN
    u32 unk_1C;
    u32 unk_20;
    Unk_0208e034* unk_24;  // the race result screens (src/unk_020bdbf0.cpp) hide them (0x0208c4d8)
    Unk_0208e034* unk_28;
    u8 unk_2C[0x64 - 0x2c];
    Unk_020bb914_Items unk_64;
    std::vector<Unk_020bb914_70> unk_70;  // the nodes of the items shown; Unk_020c846c reads its size
    u8 unk_7C;
    u8 unk_7D[0xb4 - 0x7d];
#else
    // The base's own object (src/unk_020b8b00.cpp) sees the full layout; the same bytes.
    UNK_020BB914_OWN_FIELDS
#endif

    Unk_020bb914(u32 index);
    virtual ~Unk_020bb914();
    virtual void vf2(u32 flags);
    virtual void vf3(int arg);
    virtual void vf4(int arg);
    virtual void vf5(int arg);
    virtual void vf6(u32 flags);
    virtual void vf7(u32 a, s32 b, s32 c, s32 d, s32 e);
#ifndef UNK_020BB914_OWN
    virtual void vf8(u32 i);
    virtual BOOL vf9(u32 i);
    virtual BOOL vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14(s32 r);  // r: what the tree's func_020901f8 returned (not an item)
#else
    // REVISIT: the base's small virtual functions are ARM copies at the start of its object (0x020b8b00..), the
    // copies of a vtable's inline functions; each of vf21..vf24 has a string pool of its own, as in-class functions
    // do. Defined in the class body only for the base's object, so the derived classes' files make no copies.
    virtual void vf8(u32 i) {}
    virtual BOOL vf9(u32 i) { return 1; }
    virtual BOOL vf10() { return 1; }
    virtual void vf11() {}
    virtual void vf12() {}
    virtual void vf13() {}
    virtual void vf14(s32 r) {}
#endif
    virtual void vf15(Unk_020bb914_Items* items, Unk_020bb914_15* p) = 0;
    virtual void vf16(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b);
    virtual void vf17(u32 i);
#ifndef UNK_020BB914_OWN
    virtual void vf18();
    virtual const char* vf19();  // the base returns 0
    virtual const char* vf20();  // the base returns 0
    virtual const char* vf21();
    virtual const char* vf22();
    virtual const char* vf23();
    virtual const char* vf24();
#else
    virtual void vf18() {}
    virtual const char* vf19() { return 0; }
    virtual const char* vf20() { return 0; }
    virtual const char* vf21() { return "hud/screen/pausebottomscreen"; }
    virtual const char* vf22() { return "hud/screen/hud_palette8bit"; }
    virtual const char* vf23() { return "FE/Cell/FrontEnd"; }
    virtual const char* vf24() { return "FE/Cell/FrontEnd"; }
#endif
    virtual void vf25(int arg);
    virtual void vf26(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b);

    void func_020b9bb8();  // Unk_020c846c::vf14 calls the two (src/unk_020c70c0.cpp)
    void func_020b92c4();

    // ARM, in the base's object: they return the counted pointers at 0x80 and 0x84.
#ifndef UNK_020BB914_OWN
    Unk_Ptr<Unk_02090a08> func_020ba594();
    Unk_Ptr<Unk_02090a08> func_020b9428();
#else
    // REVISIT: inline (ARM copies after their first callers).
    Unk_Ptr<Unk_02090a08> func_020ba594() { return unk_80; }
    Unk_Ptr<Unk_02090a08> func_020b9428() { return unk_84; }
#endif
    // vf6 calls it with the two counted pointers (0x80, 0x84) as vf2 calls vf26.
#ifndef UNK_020BB914_OWN
    virtual void vf27(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b);
#else
    virtual void vf27(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b) {}
    // REVISIT: the in-class functions' bodies are read at the end of the class, in the mode in effect there: ARM,
    // for the copies at 0x020b8b00. The members' templates were instantiated above, in the file's mode.
#include <nitro/code32.h>
#endif
};
#ifdef UNK_020BB914_OWN
#include <nitro/codereset.h>
#endif

#endif
