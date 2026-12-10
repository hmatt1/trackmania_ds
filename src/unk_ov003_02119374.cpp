// Overlay 3, 0x02119374..0x021196dc (.text), 0x02125b38..0x02125e04 (.data): one translation unit, Thumb code but the
// copies of the inline functions of the base class and the derived classes' vf27..vf29 (ARM).
//
// The environment menu of the shop (title "RaceEnviromentSelectMenuTitle"): Unk_ov003_02125b38, an abstract class
// derived from Unk_ov003_0211113c (src/unk_ov003_0211fbb0.h), and three classes derived from it, which 0x02042b70
// creates (src/unk_02042a10.cpp): Unk_ov003_02119414 (index 0x7d), Unk_ov003_021193f4 (0x7b) and Unk_ov003_021193d4
// (0x7c). They differ only in vf27..vf29, the screens its three items ("EnvironmentStadiumButton",
// "EnvironmentDesertButton", "EnvironmentRallyButton") lead to; back to 0x78 (the shop). vf5 stores the chosen
// environment in the menu state (func_ov003_0211bd18); vf3, entered from one of the nine screens 0x7e..0x86, goes
// straight back to its own screen (func_0209763c).
// The object starts with the copies of the base's inline functions (D1, vf10, vf11, D0), then the derived classes'
// constructors and the base's Thumb functions in the reverse of their order here, then the derived classes' copies
// (each class's D1/D0, then their vf27..vf29).
// See docs/2026-12-10_object_ov003_02119374_notes.md. Names are placeholders except where the code shows what a thing
// is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "unk_0208a960.h"

#include <nitro/code32.h>
#include "unk_ov003_0211fbb0.h"

// ---- what the unit uses from elsewhere (dsd's names) ----

struct Unk_020ffcac;
struct Unk_027e0c00;
extern "C" {
extern Unk_020ffcac* data_020ffcac;
extern Unk_027e0c00* data_027e0c00;

Unk_0208e034* func_020acbd8(Unk_020ffcac* p, const char* s);
void func_0209763c(int a, int b, int c, int d);

// data_027e0c00's functions (overlay 3, ARM)
void func_ov003_0211bd18(Unk_027e0c00* o, s32 v);
}

// ---- the unit ----

// REVISIT: named after its vtable (its constructor is inline in the three derived classes' constructors).
struct Unk_ov003_02125b38 : Unk_ov003_0211113c {
    // REVISIT: Unk_ov003_0211113c's fields from 0x58 (the current item at 0x5c), not in its header; the other classes
    // derived from it pad the same way.
    u8 unk_58[0x5c - 0x58];
    s32 unk_5C;
    u8 unk_60[0xe8 - 0x60];

    Unk_ov003_02125b38(u32 index) : Unk_ov003_0211113c(index) {}
    // REVISIT: inline for the order of its copies (D1, the inline virtual functions, D0 at the start of the object).
    virtual ~Unk_ov003_02125b38() {}
    virtual void vf3(int arg);
    virtual void vf5(int arg);
    virtual void vf8(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b);
    virtual const char* vf10() { return "FrontEnd/Screen/EnvironmentTopBG"; }
    virtual const char* vf11() { return "FrontEnd/Screen/GenericSixButtonBottomBG"; }
    virtual void vf25(Unk_ov003_0211113c_Items* items, Unk_ov003_0211113c_25* p);
    // the screens the three environments lead to
    virtual u32 vf27() = 0;
    virtual u32 vf28() = 0;
    virtual u32 vf29() = 0;
};

#include <nitro/codereset.h>

void Unk_ov003_02125b38::vf3(int arg) {
    // the nine screens 0x7e..0x86 (vf27..vf29 of the three classes)
    if ((u32)(arg - 0x7e) <= 0x86 - 0x7e) {
        func_0209763c(unk_04, 1, 1, 3);
        return;
    }
    Unk_ov003_0211113c::vf3(arg);
}

void Unk_ov003_02125b38::vf5(int arg) {
    func_ov003_0211bd18(data_027e0c00, unk_5C);
    Unk_ov003_0211113c::vf5(arg);
}

void Unk_ov003_02125b38::vf8(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b) {
    Unk_ov003_0211113c::vf8(a, b);
    a.ptr->func_0209073c(func_020acbd8(data_020ffcac, "RaceEnviromentSelectMenuTitle"));
}

void Unk_ov003_02125b38::vf25(Unk_ov003_0211113c_Items* items, Unk_ov003_0211113c_25* p) {
    items->push_back(Unk_020d1c4c("EnvironmentStadiumButton", vf27(), 2, 0, 0, 0));
    items->push_back(Unk_020d1c4c("EnvironmentDesertButton", vf28(), 2, 0, 0, 0));
    items->push_back(Unk_020d1c4c("EnvironmentRallyButton", vf29(), 2, 0, 0, 0));
    p->unk_04 = 0x78;
    p->unk_08 = 1;
    p->unk_0C = 0;
    p->unk_10 = 3;
    p->unk_18 = FX32_CONST(7);
    p->unk_1C = FX32_CONST(26);
    p->unk_14 = 1;
}

struct Unk_ov003_02119414 : Unk_ov003_02125b38 {
    Unk_ov003_02119414();
    virtual u32 vf27();
    virtual u32 vf28();
    virtual u32 vf29();
};

struct Unk_ov003_021193f4 : Unk_ov003_02125b38 {
    Unk_ov003_021193f4();
    virtual u32 vf27();
    virtual u32 vf28();
    virtual u32 vf29();
};

struct Unk_ov003_021193d4 : Unk_ov003_02125b38 {
    Unk_ov003_021193d4();
    virtual u32 vf27();
    virtual u32 vf28();
    virtual u32 vf29();
};

Unk_ov003_02119414::Unk_ov003_02119414() : Unk_ov003_02125b38(0x7d) {}
Unk_ov003_021193f4::Unk_ov003_021193f4() : Unk_ov003_02125b38(0x7b) {}
Unk_ov003_021193d4::Unk_ov003_021193d4() : Unk_ov003_02125b38(0x7c) {}

#include <nitro/code32.h>
inline u32 Unk_ov003_02119414::vf27() { return 0x84; }
inline u32 Unk_ov003_02119414::vf28() { return 0x85; }
inline u32 Unk_ov003_02119414::vf29() { return 0x86; }
inline u32 Unk_ov003_021193f4::vf27() { return 0x7e; }
inline u32 Unk_ov003_021193f4::vf28() { return 0x7f; }
inline u32 Unk_ov003_021193f4::vf29() { return 0x80; }
inline u32 Unk_ov003_021193d4::vf27() { return 0x81; }
inline u32 Unk_ov003_021193d4::vf28() { return 0x82; }
inline u32 Unk_ov003_021193d4::vf29() { return 0x83; }
#include <nitro/codereset.h>
