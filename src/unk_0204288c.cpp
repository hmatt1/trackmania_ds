// 0x0204288c..0x020437a0 (.text), 0x020dd35c..0x020dd388 (.data): one translation unit, Thumb with ARM regions.
//
// Unk_02042aa4 keeps 0x99 objects derived from Unk_02042750 (src/unk_02042750.h) in a table, each at the index in
// its unk_04; 0x02042b70 creates them all. The object's functions come in the reverse of their order here.
// Names are placeholders: an address, a vtable slot or an offset, nothing about what a thing is for.
#include <nitro/types.h>
#include <vector>

#include <nitro/code32.h>
#include "unk_02006588.h"
#include <nitro/codereset.h>

// ---- what the unit uses from elsewhere (dsd's names) ----

struct Unk_020f35e0 {
    u8 unk_00[0x3c];
    u32 unk_3C;  // anded with Unk_02042aa4::unk_04[i]
};

struct Unk_020ffc44;

extern Unk_020f35e0* data_020f35e0;
extern Unk_020ffc44* data_020ffc44;

extern "C" {
void func_0203e0a8(Unk_020f35e0* p);
void func_0203e0f4(Unk_020f35e0* p);
void func_02091a74(Unk_020ffc44* p);
}

// ---- Unk_02042aa4 ----

struct Unk_02042aa4 {
    Unk_02042aa4();
    virtual ~Unk_02042aa4();
    void func_0204288c(u32 flags);
    void func_020428f0(u32 flags);
    void func_02042954(int arg);
    void func_020429e8(int i);
    Unk_02042750* func_020429f4(int i);
    void func_020429fc(Unk_02042750* obj);
    void func_02042b70();

    std::vector<u32> unk_04;            // per index: the object's unk_08
    std::vector<Unk_02042750*> unk_10;  // per index: the object
    Unk_02042750* unk_1C;
    Unk_02042750* unk_20;
    s32 unk_24;
    s32 unk_28;
};


// src/unk_0204279c.cpp
struct Unk_02042858 : Unk_02042750 {
    Unk_02042858();
    virtual ~Unk_02042858();
    virtual void vf3(int arg);
    virtual void vf4(int arg);
};

// The classes 0x02042b70 creates (src/unk_0204279c.cpp has Unk_02042858). Each one's base is what its
// constructor calls (or, inlined, the vtable it stores first); the ones in between are named after their
// constructors. A class declares the virtual functions of Unk_02042750 whose vtable slots differ from its base's
// vtable. Fields are not declared, except as one array up to the size 0x02042b70 allocates; the classes in between
// declare none.
#define VF2 virtual void vf2(u32 flags)
#define VF3 virtual void vf3(int arg)
#define VF4 virtual void vf4(int arg)
#define VF5 virtual void vf5(int arg)
#define VF6 virtual void vf6(u32 flags)

// constructor 0x020bb914; vtable 0x020e3124
struct Unk_020bb914 : Unk_02042750 {
    virtual void vf2(u32 flags);
    virtual void vf3(int arg);
    virtual void vf4(int arg);
    virtual void vf5(int arg);
    virtual void vf6(u32 flags);
};

// constructor 0x0210e594; vtable 0x02124984
struct Unk_ov003_0210e594 : Unk_02042750 {
    virtual void vf3(int arg);
    virtual void vf4(int arg);
    virtual void vf5(int arg);
};

// constructor 0x02112a20; vtable 0x02124b74
struct Unk_ov003_02112a20 : Unk_02042750 {
    virtual void vf2(u32 flags);
    virtual void vf3(int arg);
    virtual void vf4(int arg);
    virtual void vf5(int arg);
    virtual void vf6(u32 flags);
};

// constructor 0x020c846c; vtable 0x020e42b0
struct Unk_020c846c : Unk_020bb914 {
    virtual void vf3(int arg);
    virtual void vf5(int arg);
};

// constructor 0x0210c048; vtable 0x02124100
struct Unk_ov003_0210c048 : Unk_ov003_02112a20 {
    virtual void vf3(int arg);
    virtual void vf5(int arg);
};

// constructor 0x0211113c; vtable 0x02124ac0
struct Unk_ov003_0211113c : Unk_ov003_02112a20 {
    virtual void vf3(int arg);
    virtual void vf5(int arg);
};

// constructor 0x02103314; vtable 0x0212270c
struct Unk_ov003_02103314 : Unk_ov003_0211113c {
    virtual void vf3(int arg);
    virtual void vf5(int arg);
};

// constructor 0x02118444; vtable 0x02125508
struct Unk_ov003_02118444 : Unk_ov003_0211113c {
    virtual void vf5(int arg);
};

// constructor 0x0211fbb0; vtable 0x02126c74
struct Unk_ov003_0211fbb0 : Unk_ov003_0211113c {
    virtual void vf3(int arg);
    virtual void vf5(int arg);
};

// constructor 0x020d0734; vtable 0x020e4efc
struct Unk_020d0734 : Unk_ov003_02118444 {
    virtual void vf3(int arg);
    virtual void vf4(int arg);
    virtual void vf5(int arg);
};

// constructor 0x0211e1b0; vtable 0x021268ac
struct Unk_ov003_0211e1b0 : Unk_ov003_02118444 {
    virtual void vf3(int arg);
    virtual void vf4(int arg);
    virtual void vf5(int arg);
};

struct Unk_02093554 : Unk_02042750 { Unk_02093554(); VF3; VF4; VF5; u8 unk_10[0x24 - 0x10]; };
struct Unk_02097188 : Unk_02042750 { Unk_02097188(); VF3; VF4; VF5; u8 unk_10[0x5c - 0x10]; };
struct Unk_ov003_0211c330 : Unk_02042750 { Unk_ov003_0211c330(); VF3; VF4; VF5; u8 unk_10[0x30 - 0x10]; };
struct Unk_02095884 : Unk_02042750 { Unk_02095884(); VF3; VF4; };
struct Unk_ov003_0211bc68 : Unk_02042750 { Unk_ov003_0211bc68(); VF3; VF4; VF5; };
struct Unk_ov003_0211d388 : Unk_ov003_02112a20 { Unk_ov003_0211d388(); VF3; VF5; u8 unk_10[0x8c - 0x10]; };
struct Unk_020a85ec : Unk_02006588 { Unk_020a85ec(); VF3; VF4; u8 unk_48[0x64 - 0x48]; };
struct Unk_020be9b8 : Unk_020bb914 { Unk_020be9b8(); VF3; VF4; VF5; u8 unk_10[0x334 - 0x10]; };
struct Unk_020bef3c : Unk_020bb914 { Unk_020bef3c(); VF3; VF4; VF5; u8 unk_10[0x1c8 - 0x10]; };
struct Unk_ov002_0210199c : Unk_020bb914 { Unk_ov002_0210199c(); VF3; VF5; u8 unk_10[0xc0 - 0x10]; };
struct Unk_020bdba4 : Unk_020bb914 { Unk_020bdba4(); VF3; u8 unk_10[0x2c8 - 0x10]; };
struct Unk_020ced38 : Unk_020bb914 { Unk_020ced38(); VF3; VF4; VF5; u8 unk_10[0x4c4 - 0x10]; };
struct Unk_0209d25c : Unk_02006588 { Unk_0209d25c(); VF3; VF4; VF5; VF6; u8 unk_48[0x130 - 0x48]; };
struct Unk_020c2218 : Unk_020bb914 { Unk_020c2218(); VF4; u8 unk_10[0xb4 - 0x10]; };
struct Unk_020c4580 : Unk_020bb914 { Unk_020c4580(); VF4; VF5; u8 unk_10[0x10c - 0x10]; };
struct Unk_020c4f0c : Unk_020bb914 { Unk_020c4f0c(); VF3; u8 unk_10[0xc4 - 0x10]; };
struct Unk_020c59d4 : Unk_020bb914 { Unk_020c59d4(); VF3; VF4; u8 unk_10[0xb8 - 0x10]; };
struct Unk_020d0d7c : Unk_020bb914 { Unk_020d0d7c(); VF3; VF4; u8 unk_10[0xb8 - 0x10]; };
struct Unk_020cf070 : Unk_020bb914 { Unk_020cf070(); VF3; VF4; u8 unk_10[0xb8 - 0x10]; };
struct Unk_020cdfa4 : Unk_02042750 { Unk_020cdfa4(); VF3; VF4; VF5; u8 unk_10[0x18 - 0x10]; };
struct Unk_020ca698 : Unk_020c846c { Unk_020ca698(); VF3; u8 unk_10[0x3cc - 0x10]; };
struct Unk_020cabfc : Unk_020c846c { Unk_020cabfc(); VF3; VF5; u8 unk_10[0x3cc - 0x10]; };
struct Unk_020caecc : Unk_020c846c { Unk_020caecc(); VF3; VF5; u8 unk_10[0x3cc - 0x10]; };
struct Unk_020cb834 : Unk_020bb914 { Unk_020cb834(); VF3; VF5; u8 unk_10[0xe8 - 0x10]; };
struct Unk_020cd184 : Unk_020bb914 { Unk_020cd184(); u8 unk_10[0xb4 - 0x10]; };
struct Unk_020cccec : Unk_020bb914 { Unk_020cccec(); u8 unk_10[0xb4 - 0x10]; };
struct Unk_020cdb4c : Unk_020bb914 { Unk_020cdb4c(); VF3; VF5; u8 unk_10[0xd4 - 0x10]; };
struct Unk_ov002_0210a6c4 : Unk_02006588 { Unk_ov002_0210a6c4(); VF3; VF4; };
struct Unk_020c56ec : Unk_020bb914 { Unk_020c56ec(); VF3; VF4; VF5; u8 unk_10[0xb8 - 0x10]; };
struct Unk_020b104c : Unk_02006588 { Unk_020b104c(); VF3; VF4; };
struct Unk_020b8ad0 : Unk_02006588 { Unk_020b8ad0(); VF3; VF4; u8 unk_48[0x50 - 0x48]; };
struct Unk_020b39f4 : Unk_02006588 { Unk_020b39f4(); VF3; VF4; VF6; u8 unk_48[0x94 - 0x48]; };
struct Unk_020bf250 : Unk_020bb914 { Unk_020bf250(); VF3; VF5; u8 unk_10[0x1c4 - 0x10]; };
struct Unk_020bfee4 : Unk_020bb914 { Unk_020bfee4(); VF3; VF5; u8 unk_10[0x1c4 - 0x10]; };
struct Unk_020bfb78 : Unk_020bb914 { Unk_020bfb78(); VF3; VF5; u8 unk_10[0x1c4 - 0x10]; };
struct Unk_020bf780 : Unk_020bb914 { Unk_020bf780(); VF3; VF5; u8 unk_10[0x1c4 - 0x10]; };
struct Unk_020bf4a0 : Unk_020bb914 { Unk_020bf4a0(); VF3; VF5; u8 unk_10[0x1c4 - 0x10]; };
struct Unk_020bf804 : Unk_020bb914 { Unk_020bf804(); VF3; VF5; u8 unk_10[0x1c4 - 0x10]; };
struct Unk_ov002_02101cb0 : Unk_020bb914 { Unk_ov002_02101cb0(); VF3; VF5; u8 unk_10[0x1b8 - 0x10]; };
struct Unk_ov003_021154b8 : Unk_ov003_02112a20 { Unk_ov003_021154b8(); VF3; VF5; u8 unk_10[0x18c - 0x10]; };
struct Unk_ov003_02104f90 : Unk_ov003_02112a20 { Unk_ov003_02104f90(); u8 unk_10[0x58 - 0x10]; };
struct Unk_ov003_02109368 : Unk_ov003_02112a20 { Unk_ov003_02109368(); u8 unk_10[0x58 - 0x10]; };
struct Unk_ov003_021097bc : Unk_ov003_02112a20 { Unk_ov003_021097bc(); u8 unk_10[0x58 - 0x10]; };
struct Unk_ov003_02112d48 : Unk_02042750 { Unk_ov003_02112d48(); VF3; VF4; };
struct Unk_ov003_0210abd0 : Unk_ov003_02112a20 { Unk_ov003_0210abd0(); VF3; VF5; u8 unk_10[0x60 - 0x10]; };
struct Unk_ov003_0210c434 : Unk_ov003_0211113c { Unk_ov003_0210c434(); u8 unk_10[0x1f0 - 0x10]; };
struct Unk_ov003_0210c230 : Unk_ov003_0211fbb0 { Unk_ov003_0210c230(); VF3; VF5; u8 unk_10[0x3e0 - 0x10]; };
struct Unk_ov003_02109074 : Unk_ov003_02112a20 { Unk_ov003_02109074(); VF3; VF5; u8 unk_10[0x8c - 0x10]; };
struct Unk_ov003_021083cc : Unk_ov003_02112a20 { Unk_ov003_021083cc(); VF3; VF5; u8 unk_10[0x11c - 0x10]; };
struct Unk_ov003_02106e70 : Unk_ov003_02112a20 { Unk_ov003_02106e70(); u8 unk_10[0xb0 - 0x10]; };
struct Unk_ov003_02105170 : Unk_ov003_0211113c { Unk_ov003_02105170(); u8 unk_10[0xe8 - 0x10]; };
struct Unk_ov003_02116fe4 : Unk_ov003_02112a20 { Unk_ov003_02116fe4(); VF3; u8 unk_10[0x98 - 0x10]; };
struct Unk_ov003_0210963c : Unk_ov003_02112a20 { Unk_ov003_0210963c(); VF3; VF5; u8 unk_10[0x60 - 0x10]; };
struct Unk_ov003_0210c63c : Unk_ov003_0211113c { Unk_ov003_0210c63c(); VF3; VF5; u8 unk_10[0xfc - 0x10]; };
struct Unk_020d3744 : Unk_ov003_02112a20 { Unk_020d3744(); VF3; VF5; u8 unk_10[0x8c - 0x10]; };
struct Unk_020986b8 : Unk_02042750 { Unk_020986b8(); VF3; VF4; VF5; u8 unk_10[0x50 - 0x10]; };
struct Unk_ov003_02104d14 : Unk_ov003_0211113c { Unk_ov003_02104d14(); VF3; u8 unk_10[0xe8 - 0x10]; };
struct Unk_ov003_02100468 : Unk_ov003_02112a20 { Unk_ov003_02100468(); VF3; VF5; u8 unk_10[0x78 - 0x10]; };
struct Unk_ov003_0211b498 : Unk_ov003_02112a20 { Unk_ov003_0211b498(); VF3; VF5; u8 unk_10[0x94 - 0x10]; };
struct Unk_ov003_02117748 : Unk_ov003_02112a20 { Unk_ov003_02117748(); VF3; VF5; u8 unk_10[0x88 - 0x10]; };
struct Unk_ov003_0211badc : Unk_ov003_02112a20 { Unk_ov003_0211badc(); VF5; u8 unk_10[0x468 - 0x10]; };
struct Unk_ov003_0210065c : Unk_ov003_0211113c { Unk_ov003_0210065c(); VF3; VF5; u8 unk_10[0xe8 - 0x10]; };
struct Unk_ov003_02104344 : Unk_ov003_0211113c { Unk_ov003_02104344(); u8 unk_10[0xe8 - 0x10]; };
struct Unk_ov003_0210080c : Unk_ov003_0211113c { Unk_ov003_0210080c(); u8 unk_10[0xe8 - 0x10]; };
struct Unk_ov003_02119e20 : Unk_ov003_0211113c { Unk_ov003_02119e20(); VF3; u8 unk_10[0x1f4 - 0x10]; };
struct Unk_ov003_0211a490 : Unk_ov003_02112a20 { Unk_ov003_0211a490(); VF3; u8 unk_10[0x5c - 0x10]; };
struct Unk_ov003_02119414 : Unk_ov003_0211113c { Unk_ov003_02119414(); VF3; VF5; u8 unk_10[0xe8 - 0x10]; };
struct Unk_ov003_021193f4 : Unk_ov003_0211113c { Unk_ov003_021193f4(); VF3; VF5; u8 unk_10[0xe8 - 0x10]; };
struct Unk_ov003_021193d4 : Unk_ov003_0211113c { Unk_ov003_021193d4(); VF3; VF5; u8 unk_10[0xe8 - 0x10]; };
struct Unk_ov003_0211935c : Unk_ov003_02118444 { Unk_ov003_0211935c(); u8 unk_10[0xe8 - 0x10]; };
struct Unk_ov003_0211924c : Unk_ov003_02118444 { Unk_ov003_0211924c(); u8 unk_10[0xe8 - 0x10]; };
struct Unk_ov003_0211913c : Unk_ov003_02118444 { Unk_ov003_0211913c(); u8 unk_10[0xe8 - 0x10]; };
struct Unk_ov003_021189b4 : Unk_020d0734 { Unk_ov003_021189b4(); u8 unk_10[0x138 - 0x10]; };
struct Unk_ov003_021187ec : Unk_020d0734 { Unk_ov003_021187ec(); u8 unk_10[0x138 - 0x10]; };
struct Unk_ov003_02118624 : Unk_020d0734 { Unk_ov003_02118624(); u8 unk_10[0x138 - 0x10]; };
struct Unk_ov003_02119000 : Unk_ov003_0211e1b0 { Unk_ov003_02119000(); u8 unk_10[0x134 - 0x10]; };
struct Unk_ov003_02118df8 : Unk_ov003_0211e1b0 { Unk_ov003_02118df8(); u8 unk_10[0x134 - 0x10]; };
struct Unk_ov003_02118bf0 : Unk_ov003_0211e1b0 { Unk_ov003_02118bf0(); u8 unk_10[0x134 - 0x10]; };
struct Unk_ov003_02100c24 : Unk_ov003_0211113c { Unk_ov003_02100c24(); VF5; u8 unk_10[0xe8 - 0x10]; };
struct Unk_ov003_0210c7f4 : Unk_ov003_0211113c { Unk_ov003_0210c7f4(); u8 unk_10[0xe8 - 0x10]; };
struct Unk_ov003_0210c894 : Unk_ov003_02112a20 { Unk_ov003_0210c894(); VF3; VF5; u8 unk_10[0x5c - 0x10]; };
struct Unk_ov003_0210c854 : Unk_ov003_02112a20 { Unk_ov003_0210c854(); VF3; VF5; u8 unk_10[0x5c - 0x10]; };
struct Unk_ov003_0210c874 : Unk_ov003_02112a20 { Unk_ov003_0210c874(); VF3; VF5; u8 unk_10[0x5c - 0x10]; };
struct Unk_ov003_0210c834 : Unk_ov003_02112a20 { Unk_ov003_0210c834(); VF3; VF5; u8 unk_10[0x5c - 0x10]; };
struct Unk_ov003_0211ec54 : Unk_ov003_0211113c { Unk_ov003_0211ec54(); VF3; VF5; u8 unk_10[0x3ec - 0x10]; };
struct Unk_ov003_0211e66c : Unk_ov003_0211113c { Unk_ov003_0211e66c(); VF3; u8 unk_10[0xec - 0x10]; };
struct Unk_ov003_0210f504 : Unk_ov003_0210e594 { Unk_ov003_0210f504(); VF3; VF4; VF5; u8 unk_10[0xa0 - 0x10]; };
struct Unk_ov003_021009e8 : Unk_ov003_0211113c { Unk_ov003_021009e8(); VF3; u8 unk_10[0xe8 - 0x10]; };
struct Unk_020c5ff8 : Unk_ov003_0211fbb0 { Unk_020c5ff8(); VF3; u8 unk_10[0x3dc - 0x10]; };
struct Unk_ov003_0211bf5c : Unk_ov003_0211113c { Unk_ov003_0211bf5c(); u8 unk_10[0xe8 - 0x10]; };
struct Unk_ov003_02103864 : Unk_ov003_0211113c { Unk_ov003_02103864(); u8 unk_10[0xec - 0x10]; };
struct Unk_ov003_0210383c : Unk_ov003_0211113c { Unk_ov003_0210383c(); u8 unk_10[0xec - 0x10]; };
struct Unk_ov003_02103814 : Unk_ov003_0211113c { Unk_ov003_02103814(); u8 unk_10[0xec - 0x10]; };
struct Unk_ov003_02100d14 : Unk_ov003_0211113c { Unk_ov003_02100d14(); u8 unk_10[0xec - 0x10]; };
struct Unk_ov003_02100cec : Unk_ov003_0211113c { Unk_ov003_02100cec(); u8 unk_10[0xec - 0x10]; };
struct Unk_ov003_02100cc4 : Unk_ov003_0211113c { Unk_ov003_02100cc4(); u8 unk_10[0xec - 0x10]; };
struct Unk_ov003_02100c9c : Unk_ov003_0211113c { Unk_ov003_02100c9c(); u8 unk_10[0xec - 0x10]; };
struct Unk_ov003_021019ec : Unk_ov003_02103314 { Unk_ov003_021019ec(); u8 unk_10[0x258 - 0x10]; };
struct Unk_ov003_02101990 : Unk_ov003_02103314 { Unk_ov003_02101990(); u8 unk_10[0x258 - 0x10]; };
struct Unk_ov003_02101978 : Unk_ov003_02103314 { Unk_ov003_02101978(); u8 unk_10[0x258 - 0x10]; };
struct Unk_ov003_02109ab4 : Unk_ov003_0211113c { Unk_ov003_02109ab4(); VF3; VF5; u8 unk_10[0xec - 0x10]; };
struct Unk_ov003_0210a0b8 : Unk_ov003_02112a20 { Unk_ov003_0210a0b8(); VF3; VF5; u8 unk_10[0x74 - 0x10]; };
struct Unk_ov003_02104ae0 : Unk_ov003_02112a20 { Unk_ov003_02104ae0(); VF3; u8 unk_10[0x64 - 0x10]; };
struct Unk_ov003_0210a800 : Unk_ov003_02112a20 { Unk_ov003_0210a800(); VF3; VF5; u8 unk_10[0x6c - 0x10]; };
struct Unk_02097e6c : Unk_02042750 { Unk_02097e6c(); VF3; VF4; VF5; u8 unk_10[0x38 - 0x10]; };
struct Unk_ov003_02117fb8 : Unk_ov003_0211113c { Unk_ov003_02117fb8(); u8 unk_10[0xe8 - 0x10]; };
struct Unk_ov003_02117dd8 : Unk_ov003_0211113c { Unk_ov003_02117dd8(); VF3; u8 unk_10[0xf8 - 0x10]; };
struct Unk_ov003_0210af94 : Unk_ov003_0210c048 { Unk_ov003_0210af94(); VF4; u8 unk_10[0x8c - 0x10]; };

void Unk_02042aa4::func_02042b70() {
    func_020429fc(new Unk_02042858);
    func_020429fc(new Unk_02093554);
    func_020429fc(new Unk_02097188);
    func_020429fc(new Unk_ov003_0211c330);
    func_020429fc(new Unk_02095884);
    func_020429fc(new Unk_ov003_0211bc68);
    func_020429fc(new Unk_ov003_0211d388);
    func_0203e0f4(data_020f35e0);
    func_020429fc(new Unk_020a85ec);
    func_020429fc(new Unk_020be9b8);
    func_020429fc(new Unk_020bef3c);
    func_020429fc(new Unk_ov002_0210199c);
    func_020429fc(new Unk_020bdba4);
    func_020429fc(new Unk_020ced38);
    func_020429fc(new Unk_0209d25c);
    func_020429fc(new Unk_020c2218);
    func_020429fc(new Unk_020c4580);
    func_020429fc(new Unk_020c4f0c);
    func_020429fc(new Unk_020c59d4);
    func_020429fc(new Unk_020d0d7c);
    func_020429fc(new Unk_020cf070);
    func_020429fc(new Unk_020cdfa4);
    func_020429fc(new Unk_020ca698);
    func_020429fc(new Unk_020cabfc);
    func_020429fc(new Unk_020caecc);
    func_020429fc(new Unk_020cb834);
    func_020429fc(new Unk_020cd184);
    func_020429fc(new Unk_020cccec);
    func_020429fc(new Unk_020cdb4c);
    func_020429fc(new Unk_ov002_0210a6c4);
    func_020429fc(new Unk_020c56ec);
    func_020429fc(new Unk_020b104c);
    func_020429fc(new Unk_020b8ad0);
    func_020429fc(new Unk_020b39f4);
    func_020429fc(new Unk_020bf250);
    func_020429fc(new Unk_020bfee4);
    func_020429fc(new Unk_020bfb78);
    func_020429fc(new Unk_020bf780);
    func_020429fc(new Unk_020bf4a0);
    func_020429fc(new Unk_020bf804);
    func_020429fc(new Unk_ov002_02101cb0);
    func_0203e0a8(data_020f35e0);
    func_020429fc(new Unk_ov003_021154b8);
    func_020429fc(new Unk_ov003_02104f90);
    func_020429fc(new Unk_ov003_02109368);
    func_020429fc(new Unk_ov003_021097bc);
    func_020429fc(new Unk_ov003_02112d48);
    func_020429fc(new Unk_ov003_0210abd0);
    func_020429fc(new Unk_ov003_0210c434);
    func_020429fc(new Unk_ov003_0210c230);
    func_020429fc(new Unk_ov003_02109074);
    func_020429fc(new Unk_ov003_021083cc);
    func_020429fc(new Unk_ov003_02106e70);
    func_020429fc(new Unk_ov003_02105170);
    func_020429fc(new Unk_ov003_02116fe4);
    func_020429fc(new Unk_ov003_0210963c);
    func_020429fc(new Unk_ov003_0210c63c);
    func_020429fc(new Unk_020d3744);
    func_020429fc(new Unk_020986b8);
    func_020429fc(new Unk_ov003_02104d14);
    func_020429fc(new Unk_ov003_02100468);
    func_020429fc(new Unk_ov003_0211b498);
    func_020429fc(new Unk_ov003_02117748);
    func_020429fc(new Unk_ov003_0211badc);
    func_020429fc(new Unk_ov003_0210065c);
    func_020429fc(new Unk_ov003_02104344);
    func_020429fc(new Unk_ov003_0210080c);
    func_020429fc(new Unk_ov003_02119e20);
    func_020429fc(new Unk_ov003_0211a490);
    func_020429fc(new Unk_ov003_02119414);
    func_020429fc(new Unk_ov003_021193f4);
    func_020429fc(new Unk_ov003_021193d4);
    func_020429fc(new Unk_ov003_0211935c);
    func_020429fc(new Unk_ov003_0211924c);
    func_020429fc(new Unk_ov003_0211913c);
    func_020429fc(new Unk_ov003_021189b4);
    func_020429fc(new Unk_ov003_021187ec);
    func_020429fc(new Unk_ov003_02118624);
    func_020429fc(new Unk_ov003_02119000);
    func_020429fc(new Unk_ov003_02118df8);
    func_020429fc(new Unk_ov003_02118bf0);
    func_020429fc(new Unk_ov003_02100c24);
    func_020429fc(new Unk_ov003_0210c7f4);
    func_020429fc(new Unk_ov003_0210c894);
    func_020429fc(new Unk_ov003_0210c854);
    func_020429fc(new Unk_ov003_0210c874);
    func_020429fc(new Unk_ov003_0210c834);
    func_020429fc(new Unk_ov003_0211ec54);
    func_020429fc(new Unk_ov003_0211e66c);
    func_020429fc(new Unk_ov003_0210f504);
    func_020429fc(new Unk_ov003_021009e8);
    func_020429fc(new Unk_020c5ff8);
    func_020429fc(new Unk_ov003_0211bf5c);
    func_020429fc(new Unk_ov003_02103864);
    func_020429fc(new Unk_ov003_0210383c);
    func_020429fc(new Unk_ov003_02103814);
    func_020429fc(new Unk_ov003_02100d14);
    func_020429fc(new Unk_ov003_02100cec);
    func_020429fc(new Unk_ov003_02100cc4);
    func_020429fc(new Unk_ov003_02100c9c);
    func_020429fc(new Unk_ov003_021019ec);
    func_020429fc(new Unk_ov003_02101990);
    func_020429fc(new Unk_ov003_02101978);
    func_020429fc(new Unk_ov003_02109ab4);
    func_020429fc(new Unk_ov003_0210a0b8);
    func_020429fc(new Unk_ov003_02104ae0);
    func_020429fc(new Unk_ov003_0210a800);
    func_020429fc(new Unk_02097e6c);
    func_020429fc(new Unk_ov003_02117fb8);
    func_020429fc(new Unk_ov003_02117dd8);
    func_020429fc(new Unk_ov003_0210af94);
}

Unk_02042aa4::Unk_02042aa4() : unk_1C(NULL), unk_20(NULL), unk_24(0), unk_28(0) {
    unk_04.resize(0x99);
    unk_10.resize(0x99);
    for (int i = 0; i < 0x99; i++) {
        unk_04[i] = 0xffffffff;
    }
    func_02042b70();
    unk_1C = unk_10[0];
}

Unk_02042aa4::~Unk_02042aa4() {
    for (std::vector<Unk_02042750*>::iterator it = unk_10.begin(); it != unk_10.end(); ++it) {
        delete *it;
        *it = NULL;
    }
}

// 0x02042b70 calls this; the compiler would inline it there
#pragma auto_inline off
void Unk_02042aa4::func_020429fc(Unk_02042750* obj) {
    unk_10[obj->unk_04] = obj;
    unk_04[obj->unk_04] = obj->unk_08;
}
#pragma auto_inline reset

Unk_02042750* Unk_02042aa4::func_020429f4(int i) {
    return unk_10[i];
}

void Unk_02042aa4::func_020429e8(int i) {
    unk_20 = unk_10[i];
}

#include <nitro/code32.h>

void Unk_02042aa4::func_02042954(int arg) {
    if (unk_20 != NULL) {
        Unk_02042750* next = unk_20;
        unk_20 = NULL;
        u32 id = next->unk_04;
        int prev = 0x98;
        if (unk_1C != NULL) {
            unk_1C->vf5(id);
            prev = unk_1C->unk_04;
        }
        next->vf3(prev);
        unk_1C = next;
    }
    if (unk_20 == NULL) {
        unk_1C->vf4(arg);
    }
    func_02091a74(data_020ffc44);
}

#include <nitro/codereset.h>

void Unk_02042aa4::func_020428f0(u32 flags) {
    if (flags & 1) {
        unk_24++;
    }
    if (flags & 2) {
        unk_28++;
    }
    u32 mask = data_020f35e0->unk_3C;
    for (int i = 0; i < unk_10.size(); i++) {
        Unk_02042750* obj = unk_10[i];
        if (obj != NULL && (mask & unk_04[i]) != 0) {
            obj->vf2(flags);
        }
    }
}

void Unk_02042aa4::func_0204288c(u32 flags) {
    if (flags & 1) {
        unk_24--;
    }
    if (flags & 2) {
        unk_28--;
    }
    u32 mask = data_020f35e0->unk_3C;
    for (int i = 0; i < unk_10.size(); i++) {
        Unk_02042750* obj = unk_10[i];
        if (obj != NULL && (mask & unk_04[i]) != 0) {
            obj->vf6(flags);
        }
    }
}
