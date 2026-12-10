// Overlay 3, 0x021037c0..0x02103f74 (.text), 0x02121958..0x02121970 (.init), 0x02121c1c..0x02121c20 (.ctor),
// 0x02122c64..0x021230d4 (.data), 0x02126e00..0x02126e08 (.bss): one translation unit, Thumb code but the copies of
// the inline functions of the base class and the derived classes' vf10/vf27/vf28 (ARM).
//
// The difficulty menu of a game mode (titles "RaceModeTitle", "PuzzleModeTitle", "PlatformModeTitle" by the menu
// state's func_ov003_0211bd20): Unk_ov003_02122c64, an abstract class derived from Unk_ov003_0211113c
// (src/unk_ov003_0211fbb0.h), and three classes derived from it, which 0x02042b70 creates (src/unk_02042a10.cpp):
// Unk_ov003_02103864 (index 0x5d, race, all six difficulties), Unk_ov003_0210383c (0x5e, puzzle) and
// Unk_ov003_02103814 (0x5f, platform). Its vf25 makes an item per difficulty ("DifficultyPracticeButton" ..
// "DifficultyExtremeButton", and "DifficultyInsaneButton" while unk_E8 is set); a difficulty the progression tables
// call locked (func_020bcfc4) leads to 0x95 (Insane is left out instead), choosing it (vf15/vf16 call vf29) shows a
// message with the medals still needed; the others get a medal mark (unk_30) from the third save table and the place
// data_ov003_02126e00. vf8 draws the mode's three medal counts; vf23 stores the difficulty in the menu state.
// The object starts with the copies of the base's inline functions (D1, vf11, D0; vf10 is Unk_ov003_02112a20's),
// then the derived classes' constructors and the base's Thumb functions in the reverse of their order here, then the
// derived classes' copies.
// See docs/2026-12-10_object_ov003_021037c0_notes.md. Names are placeholders except where the code shows what a thing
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
BOOL func_020bcfc4(Unk_020ffd2c* p, s32 mode, s32 a);

// data_027e0c00's functions (overlay 3, ARM)
void func_ov003_0211bd08(Unk_027e0c00* o, int v);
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

static const char* Unk_ov003_021037c0_title(Unk_027e0c00* o);


// REVISIT: named after its vtable (its constructor is inline in the three derived classes' constructors).
struct Unk_ov003_02122c64 : Unk_ov003_0211113c {
    // REVISIT: Unk_ov003_0211113c's fields from 0x58 (the current item at 0x5c, the items at 0x64), not in its
    // header; the other classes derived from it pad the same way.
    u8 unk_58[0x5c - 0x58];
    s32 unk_5C;
    u8 unk_60[0x64 - 0x60];
    Unk_020d1c4c* unk_64;
    u8 unk_68[0xe8 - 0x68];
    u8 unk_E8;  // the sixth difficulty ("DifficultyInsaneButton") is offered

    Unk_ov003_02122c64(u32 index) : Unk_ov003_0211113c(index), unk_E8(0) {}
    // REVISIT: inline for the order of its copies (D1, the inline virtual functions, D0 at the start of the object).
    virtual ~Unk_ov003_02122c64() {}
    virtual void vf8(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b);
    virtual const char* vf11() { return "FrontEnd/Screen/GenericSixButtonBottomBG"; }
    virtual void vf15(int i);
    virtual void vf16();
    virtual BOOL vf23(int i);
    virtual void vf25(Unk_ov003_0211113c_Items* items, Unk_ov003_0211113c_25* p);
    virtual u32 vf27() = 0;
    virtual u32 vf28() = 0;
    virtual void vf29(u32 text, int level);

    void func_02103c70(Unk_ov003_0211113c_Items* items, int level, const char* name);
};

#include <nitro/codereset.h>

// The place of the medal mark (set by __sinit_ov003_02121958).
static Unk_Vec2 data_ov003_02126e00(FX32_CONST(6), FX32_CONST(19));

static inline const char* Unk_ov003_021037c0_text(const char* name) {
    Unk_020ffbe0* t = data_020ffbe0;
    return func_0208a4a4(t, func_0208a4c8(t, name));
}

void Unk_ov003_02122c64::vf25(Unk_ov003_0211113c_Items* items, Unk_ov003_0211113c_25* p) {
    func_02103c70(items, 0, "DifficultyPracticeButton");
    func_02103c70(items, 1, "DifficultyEasyButton");
    func_02103c70(items, 2, "DifficultyMediumButton");
    func_02103c70(items, 3, "DifficultyHardButton");
    func_02103c70(items, 4, "DifficultyExtremeButton");
    if (unk_E8 != 0) {
        func_02103c70(items, 5, "DifficultyInsaneButton");
    }
    p->unk_10 = 6;
    p->unk_04 = vf28();
    p->unk_08 = 1;
    p->unk_0C = 0;
    p->unk_18 = FX32_CONST(7);
    p->unk_1C = FX32_CONST(26);
    p->unk_14 = 1;
}

void Unk_ov003_02122c64::func_02103c70(Unk_ov003_0211113c_Items* items, int level, const char* name) {
    u32 next = vf27();
    if (level == 6) {
        next = 0x5b;
    }
    Unk_027e0c00* o = data_027e0c00;
    Unk_020ffd2c* g = data_020ffd2c;
    Unk_02042600* q = data_020f361c;
    Unk_020cc8b0* rec = (Unk_020cc8b0*)q->unk_04[q->unk_02 * 3 + 2].unk_00;
    if (func_020bcfc4(g, func_ov003_0211bd20(o), level)) {
        if (level != 5) {
            items->push_back(Unk_020d1c4c(name, 0x95, 0, 0, 0, 0));
        }
        return;
    }
    Unk_020d1c4c item(name, next, 0, 0, 0, 0);
    u8 best = 7;
    for (int k = 0; k < 3; k++) {
        int n = 3;
        if (unk_04 == 0x5d) {
            n = 5;
        }
        for (int i = 0; i < n; i++) {
            u8 r = rec->func_020cbfa8(func_ov003_0211bd20(o), k, level, i);
            u8 m = ((u8)(r & 1) << 3) | (r >> 1);
            if (m == 0) {
                best = 0;
                break;
            }
            if (m < best) {
                best = m;
            }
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
    item.unk_34.x = data_ov003_02126e00.x;
    item.unk_34.y = data_ov003_02126e00.y;
    items->push_back(item);
}

BOOL Unk_ov003_02122c64::vf23(int i) {
    func_ov003_0211bd08(data_027e0c00, i);
    return TRUE;
}

void Unk_ov003_02122c64::vf8(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b) {
    Unk_ov003_0211113c::vf8(a, b);
    Unk_027e0c00* o = data_027e0c00;
    Unk_020ffcac* c = data_020ffcac;
    a.ptr->func_0209073c(func_020acbd8(c, Unk_ov003_021037c0_title(o)));
    Unk_02042600* q = data_020f361c;
    Unk_020cc8b0* rec = (Unk_020cc8b0*)q->unk_04[q->unk_02 * 3 + 2].unk_00;
    func_ov003_02111978(this, b, rec->func_020cc164(2, func_ov003_0211bd20(o)),
                        rec->func_020cc164(1, func_ov003_0211bd20(o)), rec->func_020cc164(0, func_ov003_0211bd20(o)),
                        &Unk_Vec2(FX32_CONST(82), FX32_CONST(187)));
}

void Unk_ov003_02122c64::vf15(int i) {
    Unk_ov003_0211113c::vf15(i);
    Unk_020d1c4c* it = &unk_64[i];
    if (it->unk_04 == 0x95) {
        vf29(it->unk_00, i);
    }
}

void Unk_ov003_02122c64::vf16() {
    Unk_020d1c4c* it = &unk_64[unk_5C];
    if (it->unk_04 == 0x95) {
        vf29(it->unk_00, unk_5C);
    }
}

void Unk_ov003_02122c64::vf29(u32 text, int level) {
    u32 a;
    u32 b;
    u32 c;
    char title[255];
    char need[100];
    char msg[255];
    if (level == 6) {
        return;
    }
    Unk_020ffd2c* g = data_020ffd2c;
    func_020bd4dc(g, &a, &b, &c, func_ov003_0211bd20(data_027e0c00), level, 0, 0);
    const char* locked;
    switch (unk_04) {
    case 0x5d:
        locked = "LockedRaceMessage";
        break;
    case 0x5e:
        locked = "LockedPuzzleMessage";
        break;
    case 0x5f:
        locked = "LockedPlatformMessage";
        break;
    }
    func_0208a344(title, sizeof(title), "%s %s", text, Unk_ov003_021037c0_text(locked));
    if (a != 0 && b != 0) {
        func_0208a344(need, sizeof(need), Unk_ov003_021037c0_text("LockedRequirementBronzeSilverGold"), c, b, a);
    } else if (b != 0) {
        func_0208a344(need, sizeof(need), Unk_ov003_021037c0_text("LockedRequirementBronzeSilver"), c, b);
    } else {
        func_0208a344(need, sizeof(need), Unk_ov003_021037c0_text("LockedRequirementBronze"), c);
    }
    const char* medals;
    switch (unk_04) {
    case 0x5d:
        medals = "LockedRequirementRaceMedals";
        break;
    case 0x5e:
        medals = "LockedRequirementPuzzleMedals";
        break;
    case 0x5f:
        medals = "LockedRequirementPlatformMedals";
        break;
    }
    func_0208a344(msg, sizeof(msg), "%s %s %s", need, Unk_ov003_021037c0_text(medals),
                  Unk_ov003_021037c0_text("LockedRequirementDifficulty"));
    func_ov003_0211b6c4(Unk_ov003_021037c0_title(data_027e0c00));
    func_ov003_0211b5b0(title);
    func_ov003_0211b534(msg);
    func_ov003_0211b6fc(1);
    func_ov003_0211b610(1);
    func_ov003_0211b594(1);
    vf13(0x96, 0, 0, 0, 1);
}

struct Unk_ov003_02103864 : Unk_ov003_02122c64 {
    Unk_ov003_02103864();
    virtual const char* vf10();
    virtual u32 vf27();
    virtual u32 vf28();
};

struct Unk_ov003_0210383c : Unk_ov003_02122c64 {
    Unk_ov003_0210383c();
    virtual const char* vf10();
    virtual u32 vf27();
    virtual u32 vf28();
};

struct Unk_ov003_02103814 : Unk_ov003_02122c64 {
    Unk_ov003_02103814();
    virtual const char* vf10();
    virtual u32 vf27();
    virtual u32 vf28();
};

Unk_ov003_02103864::Unk_ov003_02103864() : Unk_ov003_02122c64(0x5d) {
    unk_E8 = 1;
}
Unk_ov003_0210383c::Unk_ov003_0210383c() : Unk_ov003_02122c64(0x5e) {}
Unk_ov003_02103814::Unk_ov003_02103814() : Unk_ov003_02122c64(0x5f) {}

// The title by the menu state's mode (1 race, 7 puzzle, else platform). Both callers inline it.
// REVISIT: a static function defined last, for the place of its strings in the pool (right after the inline
// functions', before vf29's); its unused copy is dropped by the link. What the original had is not known.
static const char* Unk_ov003_021037c0_title(Unk_027e0c00* o) {
    if (func_ov003_0211bd20(o) == 1) {
        return "RaceModeTitle";
    } else if (func_ov003_0211bd20(o) == 7) {
        return "PuzzleModeTitle";
    }
    return "PlatformModeTitle";
}

#include <nitro/code32.h>
inline const char* Unk_ov003_02103864::vf10() { return "FrontEnd/Screen/RaceTopBG"; }
inline u32 Unk_ov003_02103864::vf27() { return 0x60; }
inline u32 Unk_ov003_02103864::vf28() { return 0x5c; }
inline const char* Unk_ov003_0210383c::vf10() { return "FrontEnd/Screen/PuzzleTopBG_B"; }
inline u32 Unk_ov003_0210383c::vf27() { return 0x65; }
inline u32 Unk_ov003_0210383c::vf28() { return 0x5c; }
inline const char* Unk_ov003_02103814::vf10() { return "FrontEnd/Screen/PlatformTopBG_B"; }
inline u32 Unk_ov003_02103814::vf27() { return 0x66; }
inline u32 Unk_ov003_02103814::vf28() { return 0x5c; }
#include <nitro/codereset.h>
