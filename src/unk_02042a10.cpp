// 0x02042a10..0x020437a0 (.text), 0x020dd35c..0x020dd388 (.data), 0x020f362c..0x020f3638 (.bss, data_020f362c,
// data_020f3630, stateMachine): one translation unit, Thumb.
//
// StateMachine's constructor, destructor (and vtable) and 0x02042b70, which creates the 108 classes declared here
// (src/unk_02042aa4.h; its other functions are in src/unk_0204288c.cpp, a file of its own: the compiler would inline
// 0x020429fc into 0x02042b70 if they were in one). It ends with the std::vector copies the constructor needs. The
// object's functions come in the reverse of their order here.
// Names are placeholders (an address, a vtable slot or an offset) except where an EVIDENCE comment says otherwise.
#include <nitro/types.h>
#include <vector>

#include <nitro/code32.h>
#include "unk_02006588.h"
#include "unk_02042aa4.h"
#include "unk_020ffc44.h"
#include "unk_0203df5c.h"
#include <nitro/codereset.h>

// ---- what the unit uses from elsewhere (dsd's names) ----

// The classes 0x02042b70 creates (src/unk_0204279c.cpp has Unk_02042858). Each one's base is what its
// constructor calls (or, inlined, the vtable it stores first); the ones in between are named after their
// constructors. A class declares the virtual functions of GameState whose vtable slots differ from its base's
// vtable. Fields are not declared, except as one array up to the size 0x02042b70 allocates; the classes in between
// declare none.
#define VF2 virtual void load(u32 flags)
#define VF3 virtual void enter(int arg)
#define VF4 virtual void update(int arg)
#define VF5 virtual void leave(int arg)
#define VF6 virtual void unload(u32 flags)

// constructor 0x020bb914; vtable 0x020e3124
struct MenuScreen : GameState {
    virtual void load(u32 flags);
    virtual void enter(int arg);
    virtual void update(int arg);
    virtual void leave(int arg);
    virtual void unload(u32 flags);
};

// constructor 0x0210e594; vtable 0x02124984
struct Unk_ov003_0210e594 : GameState {
    virtual void enter(int arg);
    virtual void update(int arg);
    virtual void leave(int arg);
};

// constructor 0x02112a20; vtable 0x02124b74
struct FrontEndScreen : GameState {
    virtual void load(u32 flags);
    virtual void enter(int arg);
    virtual void update(int arg);
    virtual void leave(int arg);
    virtual void unload(u32 flags);
};

// constructor 0x020c846c; vtable 0x020e42b0
struct SavedTrackScreen : MenuScreen {
    virtual void enter(int arg);
    virtual void leave(int arg);
};

// constructor 0x0210c048; vtable 0x02124100
struct ScrollingTextScreen : FrontEndScreen {
    virtual void enter(int arg);
    virtual void leave(int arg);
};

// constructor 0x0211113c; vtable 0x02124ac0
struct FrontEndMenuScreen : FrontEndScreen {
    virtual void enter(int arg);
    virtual void leave(int arg);
};

// constructor 0x02103314; vtable 0x0212270c
struct Unk_ov003_02103314 : FrontEndMenuScreen {
    virtual void enter(int arg);
    virtual void leave(int arg);
};

// constructor 0x02118444; vtable 0x02125508
struct Unk_ov003_02118444 : FrontEndMenuScreen {
    virtual void leave(int arg);
};

// constructor 0x0211fbb0; vtable 0x02126c74
struct FrontEndSavedTrackScreen : FrontEndMenuScreen {
    virtual void enter(int arg);
    virtual void leave(int arg);
};

// constructor 0x020d0734; vtable 0x020e4efc
struct Unk_020d0734 : Unk_ov003_02118444 {
    virtual void enter(int arg);
    virtual void update(int arg);
    virtual void leave(int arg);
};

// constructor 0x0211e1b0; vtable 0x021268ac
struct Unk_ov003_0211e1b0 : Unk_ov003_02118444 {
    virtual void enter(int arg);
    virtual void update(int arg);
    virtual void leave(int arg);
};

struct Unk_02093554 : GameState { Unk_02093554(); VF3; VF4; VF5; u8 unk_10[0x24 - 0x10]; };
struct Unk_02097188 : GameState { Unk_02097188(); VF3; VF4; VF5; u8 unk_10[0x5c - 0x10]; };
struct Unk_ov003_0211c330 : GameState { Unk_ov003_0211c330(); VF3; VF4; VF5; u8 unk_10[0x30 - 0x10]; };
struct Unk_02095884 : GameState { Unk_02095884(); VF3; VF4; };
struct Unk_ov003_0211bc68 : GameState { Unk_ov003_0211bc68(); VF3; VF4; VF5; };
struct Unk_ov003_0211d388 : FrontEndScreen { Unk_ov003_0211d388(); VF3; VF5; u8 unk_10[0x8c - 0x10]; };
struct Unk_020a85ec : Unk_02006588 { Unk_020a85ec(); VF3; VF4; u8 unk_48[0x64 - 0x48]; };
struct Unk_020be9b8 : MenuScreen { Unk_020be9b8(); VF3; VF4; VF5; u8 unk_10[0x334 - 0x10]; };
struct Unk_020bef3c : MenuScreen { Unk_020bef3c(); VF3; VF4; VF5; u8 unk_10[0x1c8 - 0x10]; };
struct Unk_ov002_0210199c : MenuScreen { Unk_ov002_0210199c(); VF3; VF5; u8 unk_10[0xc0 - 0x10]; };
struct Unk_020bdba4 : MenuScreen { Unk_020bdba4(); VF3; u8 unk_10[0x2c8 - 0x10]; };
struct Unk_020ced38 : MenuScreen { Unk_020ced38(); VF3; VF4; VF5; u8 unk_10[0x4c4 - 0x10]; };
struct Unk_0209d25c : Unk_02006588 { Unk_0209d25c(); VF3; VF4; VF5; VF6; u8 unk_48[0x130 - 0x48]; };
struct Unk_020c2218 : MenuScreen { Unk_020c2218(); VF4; u8 unk_10[0xb4 - 0x10]; };
struct Unk_020c4580 : MenuScreen { Unk_020c4580(); VF4; VF5; u8 unk_10[0x10c - 0x10]; };
struct Unk_020c4f0c : MenuScreen { Unk_020c4f0c(); VF3; u8 unk_10[0xc4 - 0x10]; };
struct Unk_020c59d4 : MenuScreen { Unk_020c59d4(); VF3; VF4; u8 unk_10[0xb8 - 0x10]; };
struct Unk_020d0d7c : MenuScreen { Unk_020d0d7c(); VF3; VF4; u8 unk_10[0xb8 - 0x10]; };
struct Unk_020cf070 : MenuScreen { Unk_020cf070(); VF3; VF4; u8 unk_10[0xb8 - 0x10]; };
struct Unk_020cdfa4 : GameState { Unk_020cdfa4(); VF3; VF4; VF5; u8 unk_10[0x18 - 0x10]; };
struct Unk_020ca698 : SavedTrackScreen { Unk_020ca698(); VF3; u8 unk_10[0x3cc - 0x10]; };
struct Unk_020cabfc : SavedTrackScreen { Unk_020cabfc(); VF3; VF5; u8 unk_10[0x3cc - 0x10]; };
struct Unk_020caecc : SavedTrackScreen { Unk_020caecc(); VF3; VF5; u8 unk_10[0x3cc - 0x10]; };
struct Unk_020cb834 : MenuScreen { Unk_020cb834(); VF3; VF5; u8 unk_10[0xe8 - 0x10]; };
struct Unk_020cd184 : MenuScreen { Unk_020cd184(); u8 unk_10[0xb4 - 0x10]; };
struct Unk_020cccec : MenuScreen { Unk_020cccec(); u8 unk_10[0xb4 - 0x10]; };
struct Unk_020cdb4c : MenuScreen { Unk_020cdb4c(); VF3; VF5; u8 unk_10[0xd4 - 0x10]; };
struct Unk_ov002_0210a6c4 : Unk_02006588 { Unk_ov002_0210a6c4(); VF3; VF4; };
struct Unk_020c56ec : MenuScreen { Unk_020c56ec(); VF3; VF4; VF5; u8 unk_10[0xb8 - 0x10]; };
struct Unk_020b104c : Unk_02006588 { Unk_020b104c(); VF3; VF4; };
struct Unk_020b8ad0 : Unk_02006588 { Unk_020b8ad0(); VF3; VF4; u8 unk_48[0x50 - 0x48]; };
struct Unk_020b39f4 : Unk_02006588 { Unk_020b39f4(); VF3; VF4; VF6; u8 unk_48[0x94 - 0x48]; };
struct Unk_020bf250 : MenuScreen { Unk_020bf250(); VF3; VF5; u8 unk_10[0x1c4 - 0x10]; };
struct Unk_020bfee4 : MenuScreen { Unk_020bfee4(); VF3; VF5; u8 unk_10[0x1c4 - 0x10]; };
struct Unk_020bfb78 : MenuScreen { Unk_020bfb78(); VF3; VF5; u8 unk_10[0x1c4 - 0x10]; };
struct Unk_020bf780 : MenuScreen { Unk_020bf780(); VF3; VF5; u8 unk_10[0x1c4 - 0x10]; };
struct Unk_020bf4a0 : MenuScreen { Unk_020bf4a0(); VF3; VF5; u8 unk_10[0x1c4 - 0x10]; };
struct Unk_020bf804 : MenuScreen { Unk_020bf804(); VF3; VF5; u8 unk_10[0x1c4 - 0x10]; };
struct Unk_ov002_02101cb0 : MenuScreen { Unk_ov002_02101cb0(); VF3; VF5; u8 unk_10[0x1b8 - 0x10]; };
struct Unk_ov003_021154b8 : FrontEndScreen { Unk_ov003_021154b8(); VF3; VF5; u8 unk_10[0x18c - 0x10]; };
struct Unk_ov003_02104f90 : FrontEndScreen { Unk_ov003_02104f90(); u8 unk_10[0x58 - 0x10]; };
struct Unk_ov003_02109368 : FrontEndScreen { Unk_ov003_02109368(); u8 unk_10[0x58 - 0x10]; };
struct Unk_ov003_021097bc : FrontEndScreen { Unk_ov003_021097bc(); u8 unk_10[0x58 - 0x10]; };
struct Unk_ov003_02112d48 : GameState { Unk_ov003_02112d48(); VF3; VF4; };
struct Unk_ov003_0210abd0 : FrontEndScreen { Unk_ov003_0210abd0(); VF3; VF5; u8 unk_10[0x60 - 0x10]; };
struct Unk_ov003_0210c434 : FrontEndMenuScreen { Unk_ov003_0210c434(); u8 unk_10[0x1f0 - 0x10]; };
struct Unk_ov003_0210c230 : FrontEndSavedTrackScreen { Unk_ov003_0210c230(); VF3; VF5; u8 unk_10[0x3e0 - 0x10]; };
struct Unk_ov003_02109074 : FrontEndScreen { Unk_ov003_02109074(); VF3; VF5; u8 unk_10[0x8c - 0x10]; };
struct Unk_ov003_021083cc : FrontEndScreen { Unk_ov003_021083cc(); VF3; VF5; u8 unk_10[0x11c - 0x10]; };
struct Unk_ov003_02106e70 : FrontEndScreen { Unk_ov003_02106e70(); u8 unk_10[0xb0 - 0x10]; };
struct Unk_ov003_02105170 : FrontEndMenuScreen { Unk_ov003_02105170(); u8 unk_10[0xe8 - 0x10]; };
struct Unk_ov003_02116fe4 : FrontEndScreen { Unk_ov003_02116fe4(); VF3; u8 unk_10[0x98 - 0x10]; };
struct Unk_ov003_0210963c : FrontEndScreen { Unk_ov003_0210963c(); VF3; VF5; u8 unk_10[0x60 - 0x10]; };
struct Unk_ov003_0210c63c : FrontEndMenuScreen { Unk_ov003_0210c63c(); VF3; VF5; u8 unk_10[0xfc - 0x10]; };
struct Unk_020d3744 : FrontEndScreen { Unk_020d3744(); VF3; VF5; u8 unk_10[0x8c - 0x10]; };
struct Unk_020986b8 : GameState { Unk_020986b8(); VF3; VF4; VF5; u8 unk_10[0x50 - 0x10]; };
struct Unk_ov003_02104d14 : FrontEndMenuScreen { Unk_ov003_02104d14(); VF3; u8 unk_10[0xe8 - 0x10]; };
struct Unk_ov003_02100468 : FrontEndScreen { Unk_ov003_02100468(); VF3; VF5; u8 unk_10[0x78 - 0x10]; };
struct Unk_ov003_0211b498 : FrontEndScreen { Unk_ov003_0211b498(); VF3; VF5; u8 unk_10[0x94 - 0x10]; };
struct Unk_ov003_02117748 : FrontEndScreen { Unk_ov003_02117748(); VF3; VF5; u8 unk_10[0x88 - 0x10]; };
struct Unk_ov003_0211badc : FrontEndScreen { Unk_ov003_0211badc(); VF5; u8 unk_10[0x468 - 0x10]; };
struct Unk_ov003_0210065c : FrontEndMenuScreen { Unk_ov003_0210065c(); VF3; VF5; u8 unk_10[0xe8 - 0x10]; };
struct Unk_ov003_02104344 : FrontEndMenuScreen { Unk_ov003_02104344(); u8 unk_10[0xe8 - 0x10]; };
struct Unk_ov003_0210080c : FrontEndMenuScreen { Unk_ov003_0210080c(); u8 unk_10[0xe8 - 0x10]; };
struct Unk_ov003_02119e20 : FrontEndMenuScreen { Unk_ov003_02119e20(); VF3; u8 unk_10[0x1f4 - 0x10]; };
struct Unk_ov003_0211a490 : FrontEndScreen { Unk_ov003_0211a490(); VF3; u8 unk_10[0x5c - 0x10]; };
struct Unk_ov003_02119414 : FrontEndMenuScreen { Unk_ov003_02119414(); VF3; VF5; u8 unk_10[0xe8 - 0x10]; };
struct Unk_ov003_021193f4 : FrontEndMenuScreen { Unk_ov003_021193f4(); VF3; VF5; u8 unk_10[0xe8 - 0x10]; };
struct Unk_ov003_021193d4 : FrontEndMenuScreen { Unk_ov003_021193d4(); VF3; VF5; u8 unk_10[0xe8 - 0x10]; };
struct Unk_ov003_0211935c : Unk_ov003_02118444 { Unk_ov003_0211935c(); u8 unk_10[0xe8 - 0x10]; };
struct Unk_ov003_0211924c : Unk_ov003_02118444 { Unk_ov003_0211924c(); u8 unk_10[0xe8 - 0x10]; };
struct Unk_ov003_0211913c : Unk_ov003_02118444 { Unk_ov003_0211913c(); u8 unk_10[0xe8 - 0x10]; };
struct Unk_ov003_021189b4 : Unk_020d0734 { Unk_ov003_021189b4(); u8 unk_10[0x138 - 0x10]; };
struct Unk_ov003_021187ec : Unk_020d0734 { Unk_ov003_021187ec(); u8 unk_10[0x138 - 0x10]; };
struct Unk_ov003_02118624 : Unk_020d0734 { Unk_ov003_02118624(); u8 unk_10[0x138 - 0x10]; };
struct Unk_ov003_02119000 : Unk_ov003_0211e1b0 { Unk_ov003_02119000(); u8 unk_10[0x134 - 0x10]; };
struct Unk_ov003_02118df8 : Unk_ov003_0211e1b0 { Unk_ov003_02118df8(); u8 unk_10[0x134 - 0x10]; };
struct Unk_ov003_02118bf0 : Unk_ov003_0211e1b0 { Unk_ov003_02118bf0(); u8 unk_10[0x134 - 0x10]; };
struct Unk_ov003_02100c24 : FrontEndMenuScreen { Unk_ov003_02100c24(); VF5; u8 unk_10[0xe8 - 0x10]; };
struct Unk_ov003_0210c7f4 : FrontEndMenuScreen { Unk_ov003_0210c7f4(); u8 unk_10[0xe8 - 0x10]; };
struct Unk_ov003_0210c894 : FrontEndScreen { Unk_ov003_0210c894(); VF3; VF5; u8 unk_10[0x5c - 0x10]; };
struct Unk_ov003_0210c854 : FrontEndScreen { Unk_ov003_0210c854(); VF3; VF5; u8 unk_10[0x5c - 0x10]; };
struct Unk_ov003_0210c874 : FrontEndScreen { Unk_ov003_0210c874(); VF3; VF5; u8 unk_10[0x5c - 0x10]; };
struct Unk_ov003_0210c834 : FrontEndScreen { Unk_ov003_0210c834(); VF3; VF5; u8 unk_10[0x5c - 0x10]; };
struct Unk_ov003_0211ec54 : FrontEndMenuScreen { Unk_ov003_0211ec54(); VF3; VF5; u8 unk_10[0x3ec - 0x10]; };
struct Unk_ov003_0211e66c : FrontEndMenuScreen { Unk_ov003_0211e66c(); VF3; u8 unk_10[0xec - 0x10]; };
struct Unk_ov003_0210f504 : Unk_ov003_0210e594 { Unk_ov003_0210f504(); VF3; VF4; VF5; u8 unk_10[0xa0 - 0x10]; };
struct Unk_ov003_021009e8 : FrontEndMenuScreen { Unk_ov003_021009e8(); VF3; u8 unk_10[0xe8 - 0x10]; };
struct Unk_020c5ff8 : FrontEndSavedTrackScreen { Unk_020c5ff8(); VF3; u8 unk_10[0x3dc - 0x10]; };
struct Unk_ov003_0211bf5c : FrontEndMenuScreen { Unk_ov003_0211bf5c(); u8 unk_10[0xe8 - 0x10]; };
struct Unk_ov003_02103864 : FrontEndMenuScreen { Unk_ov003_02103864(); u8 unk_10[0xec - 0x10]; };
struct Unk_ov003_0210383c : FrontEndMenuScreen { Unk_ov003_0210383c(); u8 unk_10[0xec - 0x10]; };
struct Unk_ov003_02103814 : FrontEndMenuScreen { Unk_ov003_02103814(); u8 unk_10[0xec - 0x10]; };
struct Unk_ov003_02100d14 : FrontEndMenuScreen { Unk_ov003_02100d14(); u8 unk_10[0xec - 0x10]; };
struct Unk_ov003_02100cec : FrontEndMenuScreen { Unk_ov003_02100cec(); u8 unk_10[0xec - 0x10]; };
struct Unk_ov003_02100cc4 : FrontEndMenuScreen { Unk_ov003_02100cc4(); u8 unk_10[0xec - 0x10]; };
struct Unk_ov003_02100c9c : FrontEndMenuScreen { Unk_ov003_02100c9c(); u8 unk_10[0xec - 0x10]; };
struct Unk_ov003_021019ec : Unk_ov003_02103314 { Unk_ov003_021019ec(); u8 unk_10[0x258 - 0x10]; };
struct Unk_ov003_02101990 : Unk_ov003_02103314 { Unk_ov003_02101990(); u8 unk_10[0x258 - 0x10]; };
struct Unk_ov003_02101978 : Unk_ov003_02103314 { Unk_ov003_02101978(); u8 unk_10[0x258 - 0x10]; };
struct Unk_ov003_02109ab4 : FrontEndMenuScreen { Unk_ov003_02109ab4(); VF3; VF5; u8 unk_10[0xec - 0x10]; };
struct Unk_ov003_0210a0b8 : FrontEndScreen { Unk_ov003_0210a0b8(); VF3; VF5; u8 unk_10[0x74 - 0x10]; };
struct Unk_ov003_02104ae0 : FrontEndScreen { Unk_ov003_02104ae0(); VF3; u8 unk_10[0x64 - 0x10]; };
struct Unk_ov003_0210a800 : FrontEndScreen { Unk_ov003_0210a800(); VF3; VF5; u8 unk_10[0x6c - 0x10]; };
struct Unk_02097e6c : GameState { Unk_02097e6c(); VF3; VF4; VF5; u8 unk_10[0x38 - 0x10]; };
struct Unk_ov003_02117fb8 : FrontEndMenuScreen { Unk_ov003_02117fb8(); u8 unk_10[0xe8 - 0x10]; };
struct Unk_ov003_02117dd8 : FrontEndMenuScreen { Unk_ov003_02117dd8(); VF3; u8 unk_10[0xf8 - 0x10]; };
struct Unk_ov003_0210af94 : ScrollingTextScreen { Unk_ov003_0210af94(); VF4; u8 unk_10[0x8c - 0x10]; };

void StateMachine::createStates() {
    addState(new Unk_02042858);
    addState(new Unk_02093554);
    addState(new Unk_02097188);
    addState(new Unk_ov003_0211c330);
    addState(new Unk_02095884);
    addState(new Unk_ov003_0211bc68);
    addState(new Unk_ov003_0211d388);
    data_020f35e0->func_0203e0f4();
    addState(new Unk_020a85ec);
    addState(new Unk_020be9b8);
    addState(new Unk_020bef3c);
    addState(new Unk_ov002_0210199c);
    addState(new Unk_020bdba4);
    addState(new Unk_020ced38);
    addState(new Unk_0209d25c);
    addState(new Unk_020c2218);
    addState(new Unk_020c4580);
    addState(new Unk_020c4f0c);
    addState(new Unk_020c59d4);
    addState(new Unk_020d0d7c);
    addState(new Unk_020cf070);
    addState(new Unk_020cdfa4);
    addState(new Unk_020ca698);
    addState(new Unk_020cabfc);
    addState(new Unk_020caecc);
    addState(new Unk_020cb834);
    addState(new Unk_020cd184);
    addState(new Unk_020cccec);
    addState(new Unk_020cdb4c);
    addState(new Unk_ov002_0210a6c4);
    addState(new Unk_020c56ec);
    addState(new Unk_020b104c);
    addState(new Unk_020b8ad0);
    addState(new Unk_020b39f4);
    addState(new Unk_020bf250);
    addState(new Unk_020bfee4);
    addState(new Unk_020bfb78);
    addState(new Unk_020bf780);
    addState(new Unk_020bf4a0);
    addState(new Unk_020bf804);
    addState(new Unk_ov002_02101cb0);
    data_020f35e0->func_0203e0a8();
    addState(new Unk_ov003_021154b8);
    addState(new Unk_ov003_02104f90);
    addState(new Unk_ov003_02109368);
    addState(new Unk_ov003_021097bc);
    addState(new Unk_ov003_02112d48);
    addState(new Unk_ov003_0210abd0);
    addState(new Unk_ov003_0210c434);
    addState(new Unk_ov003_0210c230);
    addState(new Unk_ov003_02109074);
    addState(new Unk_ov003_021083cc);
    addState(new Unk_ov003_02106e70);
    addState(new Unk_ov003_02105170);
    addState(new Unk_ov003_02116fe4);
    addState(new Unk_ov003_0210963c);
    addState(new Unk_ov003_0210c63c);
    addState(new Unk_020d3744);
    addState(new Unk_020986b8);
    addState(new Unk_ov003_02104d14);
    addState(new Unk_ov003_02100468);
    addState(new Unk_ov003_0211b498);
    addState(new Unk_ov003_02117748);
    addState(new Unk_ov003_0211badc);
    addState(new Unk_ov003_0210065c);
    addState(new Unk_ov003_02104344);
    addState(new Unk_ov003_0210080c);
    addState(new Unk_ov003_02119e20);
    addState(new Unk_ov003_0211a490);
    addState(new Unk_ov003_02119414);
    addState(new Unk_ov003_021193f4);
    addState(new Unk_ov003_021193d4);
    addState(new Unk_ov003_0211935c);
    addState(new Unk_ov003_0211924c);
    addState(new Unk_ov003_0211913c);
    addState(new Unk_ov003_021189b4);
    addState(new Unk_ov003_021187ec);
    addState(new Unk_ov003_02118624);
    addState(new Unk_ov003_02119000);
    addState(new Unk_ov003_02118df8);
    addState(new Unk_ov003_02118bf0);
    addState(new Unk_ov003_02100c24);
    addState(new Unk_ov003_0210c7f4);
    addState(new Unk_ov003_0210c894);
    addState(new Unk_ov003_0210c854);
    addState(new Unk_ov003_0210c874);
    addState(new Unk_ov003_0210c834);
    addState(new Unk_ov003_0211ec54);
    addState(new Unk_ov003_0211e66c);
    addState(new Unk_ov003_0210f504);
    addState(new Unk_ov003_021009e8);
    addState(new Unk_020c5ff8);
    addState(new Unk_ov003_0211bf5c);
    addState(new Unk_ov003_02103864);
    addState(new Unk_ov003_0210383c);
    addState(new Unk_ov003_02103814);
    addState(new Unk_ov003_02100d14);
    addState(new Unk_ov003_02100cec);
    addState(new Unk_ov003_02100cc4);
    addState(new Unk_ov003_02100c9c);
    addState(new Unk_ov003_021019ec);
    addState(new Unk_ov003_02101990);
    addState(new Unk_ov003_02101978);
    addState(new Unk_ov003_02109ab4);
    addState(new Unk_ov003_0210a0b8);
    addState(new Unk_ov003_02104ae0);
    addState(new Unk_ov003_0210a800);
    addState(new Unk_02097e6c);
    addState(new Unk_ov003_02117fb8);
    addState(new Unk_ov003_02117dd8);
    addState(new Unk_ov003_0210af94);
}

// REVISIT: the three pointers are defined in this order only because the size sort's shuffle of equal-sized items
// then gives the ROM's (362c, 3630, 3634).

// The one StateMachine, made by Unk_020f35e0::vf0 (src/unk_0203df5c.cpp).
// EVIDENCE: stateMachine: the one StateMachine (src/unk_02042aa4.h). Was data_020f3634.
StateMachine* stateMachine;

// The save data's backup object (src/unk_0205cc9c.cpp's Unk_0204382c; its base Unk_020de750_T keeps this pointing
// at it). REVISIT: owner picked, not shown: src/unk_02041e40.cpp is the only unit the link order allows that uses
// it (its save tables), but there the size sort would put it before that file's 11-byte data_020f3620, not after;
// so it stands here with the next interface pointers.
struct Unk_020f362c;
Unk_020f362c* data_020f362c;

// The console's owner settings (src/unk_0207a998.cpp's object; its base Unk_020e0cec_T keeps this pointing at it).
// REVISIT: owner picked, not shown: nothing in this file uses it; the link order allows only this unit or
// src/unk_02041e40.cpp, whose 11-byte buffer data_020f3620 the size sort would put after it.
struct Unk_020f3630;
Unk_020f3630* data_020f3630;

StateMachine::StateMachine() : current(NULL), pending(NULL), unk_24(0), unk_28(0) {
    stateMasks.resize(0x99);
    states.resize(0x99);
    for (int i = 0; i < 0x99; i++) {
        stateMasks[i] = 0xffffffff;
    }
    createStates();
    current = states[0];
}

StateMachine::~StateMachine() {
    for (std::vector<GameState*>::iterator it = states.begin(); it != states.end(); ++it) {
        delete *it;
        *it = NULL;
    }
}
