// Overlay 3, 0x02100c3c..0x021013f8 (.text), 0x02121900..0x02121918 (.init), 0x02121c14..0x02121c18 (.ctor),
// 0x021221d8..0x02122688 (.data), 0x02126de0..0x02126de8 (.bss): one translation unit, Thumb code but the copies of
// the inline functions of the base class and the derived classes' vf27/vf28 (ARM).
//
// The environment menu (title "RaceEnviromentSelectMenuTitle"): Unk_ov003_021221d8, an abstract class derived from
// Unk_ov003_0211113c (src/unk_ov003_0211fbb0.h), and four classes derived from it, which 0x02042b70 creates
// (src/unk_02042a10.cpp): Unk_ov003_02100d14 (index 0x60), Unk_ov003_02100cec (0x61), Unk_ov003_02100cc4 (0x62) and
// Unk_ov003_02100c9c (99). They differ only in vf27 (where an environment's item leads) and vf28 (the screen to go
// back to). Its vf25 makes three items ("EnvironmentStadiumButton", "EnvironmentDesertButton",
// "EnvironmentRallyButton", environments 0..2); an environment the progression tables (data_020ffd2c, func_020bcf84)
// say is locked leads to 0x95 instead (only for index 0x60), and choosing it (vf15/vf16 call vf29) shows a message
// with the medals still needed for the menu state's difficulty. For index 0x60 each item also gets a medal mark
// (unk_30) from the third save table and the place data_ov003_02126de0, and vf8 draws the medal counts
// (func_ov003_02111978). vf23 stores the chosen environment in the menu state (func_ov003_0211bd18).
// The object starts with the copies of the base's inline functions (D1, vf10, vf11, D0), then the derived classes'
// constructors and the base's Thumb functions in the reverse of their order here, then the derived classes' copies.
// See docs/2026-12-10_object_ov003_02100c3c_notes.md. Names are placeholders except where the code shows what a thing
// is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "unk_0208a960.h"
#include "unk_0208a344.h"
#include "unk_02042600.h"
#include "unk_020ffbe0.h"

#include <nitro/code32.h>
#include "unk_ov003_0211fbb0.h"

// ---- what the unit uses from elsewhere (dsd's names) ----

struct Unk_020ffcac;
struct Unk_027e0c00;
extern "C" {
extern Unk_020ffcac* data_020ffcac;
extern Unk_027e0c00* data_027e0c00;

Unk_0208e034* func_020acbd8(Unk_020ffcac* p, const char* s);

// the progression tables' (src/unk_020bc444.cpp)
void func_020bd4dc(Unk_020ffd2c* p, u32* x, u32* y, u32* z, s32 mode, s32 a, s32 b, s32 c);
BOOL func_020bcf84(Unk_020ffd2c* p, s32 unused, s32 a, s32 c);

// data_027e0c00's functions (overlay 3, ARM)
s32 func_ov003_0211bd00(Unk_027e0c00* o);
void func_ov003_0211bd18(Unk_027e0c00* o, s32 v);
s32 func_ov003_0211bd20(Unk_027e0c00* o);

// the message box (overlay 3, Thumb)
void func_ov003_0211b534(const char* s);
void func_ov003_0211b594(int v);
void func_ov003_0211b5b0(const char* s);
void func_ov003_0211b610(int v);
void func_ov003_0211b6c4(const char* s);
void func_ov003_0211b6fc(int v);

// REVISIT: a non-virtual function of Unk_ov003_02112a20 (its object, Thumb); its real form is not known. It draws
// the three counts at the place given.
void func_ov003_02111978(Unk_ov003_02112a20* p, Unk_Ptr<Unk_02090a08> b, u32 x, u32 y, u32 z, Unk_Vec2* pos);
}

// ---- the unit ----

// REVISIT: named after its vtable (its constructor is inline in the four derived classes' constructors).
struct Unk_ov003_021221d8 : Unk_ov003_0211113c {
    // REVISIT: Unk_ov003_0211113c's fields from 0x58 (the current item at 0x5c, the items at 0x64), not in its
    // header; the other classes derived from it pad the same way.
    u8 unk_58[0x5c - 0x58];
    s32 unk_5C;
    u8 unk_60[0x64 - 0x60];
    Unk_020d1c4c* unk_64;
    u8 unk_68[0xe8 - 0x68];
    u8 unk_E8;

    Unk_ov003_021221d8(u32 index) : Unk_ov003_0211113c(index), unk_E8(0) {}
    // REVISIT: inline for the order of its copies (D1, the inline virtual functions, D0 at the start of the object).
    virtual ~Unk_ov003_021221d8() {}
    virtual void vf8(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b);
    virtual const char* vf10() { return "FrontEnd/Screen/EnvironmentTopBG"; }
    virtual const char* vf11() { return "FrontEnd/Screen/GenericSixButtonBottomBG"; }
    virtual void vf15(int i);
    virtual void vf16();
    virtual BOOL vf23(int i);
    virtual void vf25(Unk_ov003_0211113c_Items* items, Unk_ov003_0211113c_25* p);
    virtual u32 vf27() = 0;
    virtual u32 vf28() = 0;
    virtual void vf29(u32 text, int env);

    void func_021010f8(Unk_ov003_0211113c_Items* items, int env, const char* name);
};

#include <nitro/codereset.h>

// The place of the medal mark (set by __sinit_ov003_02121900).
static Unk_Vec2 data_ov003_02126de0(FX32_CONST(6), FX32_CONST(19));

static inline const char* Unk_ov003_02100c3c_text(const char* name) {
    Unk_020ffbe0* t = data_020ffbe0;
    return func_0208a4a4(t, func_0208a4c8(t, name));
}

void Unk_ov003_021221d8::vf25(Unk_ov003_0211113c_Items* items, Unk_ov003_0211113c_25* p) {
    func_021010f8(items, 0, "EnvironmentStadiumButton");
    func_021010f8(items, 1, "EnvironmentDesertButton");
    func_021010f8(items, 2, "EnvironmentRallyButton");
    p->unk_04 = vf28();
    p->unk_08 = 1;
    p->unk_0C = 0;
    p->unk_10 = 3;
    p->unk_18 = FX32_CONST(7);
    p->unk_1C = FX32_CONST(26);
    p->unk_14 = 1;
}

// REVISIT: the menu state read through an inline function in func_021010f8: its local then takes r4 and `this` r5,
// as in the ROM (read from the global, the two are swapped); what the original had is not known.
static inline Unk_027e0c00* Unk_ov003_02100c3c_state() { return data_027e0c00; }

void Unk_ov003_021221d8::func_021010f8(Unk_ov003_0211113c_Items* items, int env, const char* name) {
    u32 next = vf27();
    Unk_027e0c00* o = Unk_ov003_02100c3c_state();
    Unk_020ffd2c* g = data_020ffd2c;
    if (unk_04 == 0x60 && func_020bcf84(g, 1, func_ov003_0211bd00(o), env)) {
        items->push_back(Unk_020d1c4c(name, 0x95, unk_E8 ? 2 : 0, 0, 0, 0));
        return;
    }
    Unk_020d1c4c item(name, next, unk_E8 ? 2 : 0, 0, 0, 0);
    if (unk_04 == 0x60) {
        Unk_02042600* q = data_020f361c;
        Unk_020cc8b0* rec = (Unk_020cc8b0*)q->unk_04[q->unk_02 * 3 + 2].unk_00;
        u8 best = 7;
        for (int i = 0; i < 5; i++) {
            u8 r = rec->func_020cbfa8(func_ov003_0211bd20(o), env, func_ov003_0211bd00(o), i);
            u8 m = ((u8)(r & 1) << 3) | (r >> 1);
            if (m == 0) {
                best = 0;
                break;
            }
            if (m < best) {
                best = m;
            }
        }
        u8 w = ((u8)(best & 8) >> 1) | (best << 1);
        if (w & 1) {
            item.unk_30 = 0x8a;
        }
        if (w & 2) {
            item.unk_30 = 0x89;
        } else if (w & 4) {
            item.unk_30 = 0x88;
        } else if (w & 8) {
            item.unk_30 = 0x85;
        }
        item.unk_34 = data_ov003_02126de0.x;
        item.unk_38 = data_ov003_02126de0.y;
    }
    items->push_back(item);
}

BOOL Unk_ov003_021221d8::vf23(int i) {
    func_ov003_0211bd18(data_027e0c00, i);
    return TRUE;
}

void Unk_ov003_021221d8::vf8(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b) {
    Unk_ov003_0211113c::vf8(a, b);
    a.ptr->func_0209073c(func_020acbd8(data_020ffcac, "RaceEnviromentSelectMenuTitle"));
    if (unk_04 == 0x60) {
        Unk_02042600* q = data_020f361c;
        Unk_020cc8b0* rec = (Unk_020cc8b0*)q->unk_04[q->unk_02 * 3 + 2].unk_00;
        func_ov003_02111978(this, b, rec->func_020cc164(2, 1), rec->func_020cc164(1, 1), rec->func_020cc164(0, 1),
                            &Unk_Vec2(FX32_CONST(82), FX32_CONST(187)));
    }
}

void Unk_ov003_021221d8::vf15(int i) {
    Unk_ov003_0211113c::vf15(i);
    Unk_020d1c4c* it = &unk_64[i];
    if (it->unk_04 == 0x95) {
        vf29(it->unk_00.v, i);
    }
}

void Unk_ov003_021221d8::vf16() {
    Unk_020d1c4c* it = &unk_64[unk_5C];
    if (it->unk_04 == 0x95) {
        vf29(it->unk_00.v, unk_5C);
    }
}

void Unk_ov003_021221d8::vf29(u32 text, int env) {
    u32 a;
    u32 b;
    u32 c;
    char title[255];
    char need[100];
    char msg[255];
    Unk_020ffd2c* g = data_020ffd2c;
    Unk_027e0c00* o = data_027e0c00;
    func_020bd4dc(g, &a, &b, &c, func_ov003_0211bd20(o), func_ov003_0211bd00(o), 0, env);
    const char* level;
    switch (func_ov003_0211bd00(o)) {
    case 0:
        level = "DifficultyPracticeButton";
        break;
    case 1:
        level = "DifficultyEasyButton";
        break;
    case 2:
        level = "DifficultyMediumButton";
        break;
    case 3:
        level = "DifficultyHardButton";
        break;
    case 4:
        level = "DifficultyExtremeButton";
        break;
    case 5:
        level = "DifficultyInsaneButton";
        break;
    }
    const char* locked;
    switch (env) {
    case 0:
        locked = "LockedStadiumMessage";
        break;
    case 1:
        locked = "LockedDesertMessage";
        break;
    case 2:
        locked = "LockedRallyMessage";
        break;
    }
    func_0208a344(title, sizeof(title), "%s %s", Unk_ov003_02100c3c_text(level), Unk_ov003_02100c3c_text(locked));
    if (a != 0 && b != 0) {
        func_0208a344(need, sizeof(need), Unk_ov003_02100c3c_text("LockedRequirementBronzeSilverGold"), c, b, a);
    } else if (b != 0) {
        func_0208a344(need, sizeof(need), Unk_ov003_02100c3c_text("LockedRequirementBronzeSilver"), c, b);
    } else {
        func_0208a344(need, sizeof(need), Unk_ov003_02100c3c_text("LockedRequirementBronze"), c);
    }
    func_0208a344(msg, sizeof(msg), "%s %s %s", need, Unk_ov003_02100c3c_text("LockedRequirementRaceMedals"),
                  Unk_ov003_02100c3c_text("LockedRequirementEnvironment"));
    func_ov003_0211b6c4("RaceEnviromentSelectMenuTitle");
    func_ov003_0211b5b0(title);
    func_ov003_0211b534(msg);
    func_ov003_0211b6fc(1);
    func_ov003_0211b610(1);
    func_ov003_0211b594(1);
    vf13(0x96, 0, 0, 0, 1);
}

struct Unk_ov003_02100d14 : Unk_ov003_021221d8 {
    Unk_ov003_02100d14();
    virtual u32 vf27();
    virtual u32 vf28();
};

struct Unk_ov003_02100cec : Unk_ov003_021221d8 {
    Unk_ov003_02100cec();
    virtual u32 vf27();
    virtual u32 vf28();
};

struct Unk_ov003_02100cc4 : Unk_ov003_021221d8 {
    Unk_ov003_02100cc4();
    virtual u32 vf27();
    virtual u32 vf28();
};

struct Unk_ov003_02100c9c : Unk_ov003_021221d8 {
    Unk_ov003_02100c9c();
    virtual u32 vf27();
    virtual u32 vf28();
};

Unk_ov003_02100d14::Unk_ov003_02100d14() : Unk_ov003_021221d8(0x60) {}
Unk_ov003_02100cec::Unk_ov003_02100cec() : Unk_ov003_021221d8(0x61) {}
Unk_ov003_02100cc4::Unk_ov003_02100cc4() : Unk_ov003_021221d8(0x62) {}
Unk_ov003_02100c9c::Unk_ov003_02100c9c() : Unk_ov003_021221d8(99) {}

#include <nitro/code32.h>
inline u32 Unk_ov003_02100d14::vf27() { return 100; }
inline u32 Unk_ov003_02100d14::vf28() { return 0x5d; }
inline u32 Unk_ov003_02100cec::vf27() { return 0x65; }
inline u32 Unk_ov003_02100cec::vf28() { return 0x5e; }
inline u32 Unk_ov003_02100cc4::vf27() { return 0x66; }
inline u32 Unk_ov003_02100cc4::vf28() { return 0x5f; }
inline u32 Unk_ov003_02100c9c::vf27() { return 0x69; }
inline u32 Unk_ov003_02100c9c::vf28() { return 0x67; }
#include <nitro/codereset.h>
