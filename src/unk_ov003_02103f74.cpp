// Overlay 3, 0x02103f74..0x0210435c (.text), 0x021230d4..0x0212324c (.data): one translation unit, Thumb code but the
// copies of the class's inline functions (ARM).
//
// The solo menu ("SoloMenuTitle"): Unk_ov003_02104344 (index 0x5c), derived from Unk_ov003_0211113c
// (src/unk_ov003_0211fbb0.h). Its vf25 makes five items: "RaceButton" (to 0x5d), "PlatformButton" (0x5f) and
// "PuzzleButton" (0x5e), each locked (0x95) until the progression tables open it, "QuickRaceButton" (0x5b) and
// "CustomRaceButton" (0x68 while a saved custom track is in use, else 0x98). Choosing a locked one (vf15/vf16) shows
// a message box; vf23 stores the game mode in the menu state (1 race, 8 platform, 7 puzzle, 3 quick race; custom race:
// 1 and the difficulty 6, unless it leads to 0x98).
// See docs/2026-12-10_object_ov003_02103f74_notes.md. Names are placeholders except where the code shows what a thing
// is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "unk_0208a960.h"
#include "unk_0208a344.h"
#include "unk_02042600.h"

#include <nitro/code32.h>
#include "unk_ov003_0211fbb0.h"

// ---- what the unit uses from elsewhere (dsd's names) ----

struct Unk_020ffcac;
struct Unk_027e0c00;
extern "C" {
extern Unk_020ffcac* data_020ffcac;
extern Unk_027e0c00* data_027e0c00;
extern Unk_02042720* data_020ffdc8;

Unk_0208e034* func_020acbd8(Unk_020ffcac* p, const char* s);

// the progression tables' (src/unk_020bc444.cpp): the platform and puzzle modes are open
BOOL func_020bce00(Unk_020ffd2c* p);
u8 func_020bcdd4(Unk_020ffd2c* p);

// data_027e0c00's functions (overlay 3, ARM)
void func_ov003_0211bd08(Unk_027e0c00* o, int v);
void func_ov003_0211bd28(Unk_027e0c00* o, s32 v);

// the message box (overlay 3, Thumb)
void func_ov003_0211b558(const char* s);
void func_ov003_0211b594(int v);
void func_ov003_0211b5d4(const char* s);
void func_ov003_0211b610(int v);
void func_ov003_0211b6c4(const char* s);
void func_ov003_0211b6fc(int v);
}

// ---- the unit ----

struct Unk_ov003_02104344 : Unk_ov003_0211113c {
    // REVISIT: Unk_ov003_0211113c's fields from 0x58 (the current item at 0x5c, the items at 0x64), not in its
    // header; the other classes derived from it pad the same way.
    u8 unk_58[0x5c - 0x58];
    s32 unk_5C;
    u8 unk_60[0x64 - 0x60];
    Unk_020d1c4c* unk_64;

    Unk_ov003_02104344();
    // REVISIT: inline for the order of its copies (D1, the inline virtual functions, D0 at the start of the object).
    virtual ~Unk_ov003_02104344() {}
    virtual void vf8(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b);
    virtual const char* vf10() { return "FrontEnd/Screen/GameModeTopBG"; }
    virtual const char* vf11() { return "FrontEnd/Screen/GenericSixButtonBottomBG"; }
    virtual void vf15(int i);
    virtual void vf16();
    virtual BOOL vf23(int i);
    virtual void vf25(Unk_ov003_0211113c_Items* items, Unk_ov003_0211113c_25* p);
};

#include <nitro/codereset.h>

Unk_ov003_02104344::Unk_ov003_02104344() : Unk_ov003_0211113c(0x5c) {}

void Unk_ov003_02104344::vf8(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b) {
    Unk_ov003_0211113c::vf8(a, b);
    a.ptr->func_0209073c(func_020acbd8(data_020ffcac, "SoloMenuTitle"));
}

void Unk_ov003_02104344::vf25(Unk_ov003_0211113c_Items* items, Unk_ov003_0211113c_25* p) {
    // REVISIT: i and used declared first, for their registers and stack places.
    s32 i;
    BOOL used;
    Unk_020ffd2c* g = data_020ffd2c;
    Unk_02042720* save = data_020ffdc8;
    used = FALSE;
    for (i = 0; i < save->func_020d1ad8(); i++) {
        Unk_02093828 rec;
        save->func_020d199c(i, &rec);
        if (rec.func_020936dc()) {
            used = TRUE;
            break;
        }
    }
    u32 custom = used ? 0x68 : 0x98;
    u32 platform = func_020bce00(g) ? 0x5f : 0x95;
    u32 puzzle = func_020bcdd4(g) ? 0x5e : 0x95;
    items->push_back(Unk_020d1c4c("RaceButton", 0x5d, 0, 0, 0, 0));
    items->push_back(Unk_020d1c4c("PlatformButton", platform, 0, 0, 0, 0));
    items->push_back(Unk_020d1c4c("PuzzleButton", puzzle, 0, 0, 0, 0));
    items->push_back(Unk_020d1c4c("QuickRaceButton", 0x5b, 2, 0, 0, 0));
    items->push_back(Unk_020d1c4c("CustomRaceButton", custom, 0, 0, 0, 0));
    p->unk_04 = 5;
    p->unk_08 = 1;
    p->unk_0C = 0;
    p->unk_10 = 5;
    p->unk_18 = FX32_CONST(7);
    p->unk_1C = FX32_CONST(26);
    p->unk_14 = 1;
}

void Unk_ov003_02104344::vf15(int i) {
    Unk_ov003_0211113c::vf15(i);
    if (unk_64[i].unk_04 == 0x95) {
        if (i == 1) {
            func_ov003_0211b6c4("PlatformButton");
            func_ov003_0211b5d4("LockedPlatformMessage");
            func_ov003_0211b558("LockedPlatformMode");
        } else {
            func_ov003_0211b6c4("PuzzleButton");
            func_ov003_0211b5d4("LockedPuzzleMessage");
            func_ov003_0211b558("LockedPuzzleMode");
        }
        func_ov003_0211b6fc(1);
        func_ov003_0211b610(1);
        func_ov003_0211b594(1);
        vf13(0x96, 0, 0, 0, 1);
    }
}

void Unk_ov003_02104344::vf16() {
    if (unk_64[unk_5C].unk_04 == 0x95) {
        if (unk_5C == 1) {
            func_ov003_0211b6c4("PlatformButton");
            func_ov003_0211b5d4("LockedPlatformMessage");
            func_ov003_0211b558("LockedPlatformMode");
        } else {
            func_ov003_0211b6c4("PuzzleButton");
            func_ov003_0211b5d4("LockedPuzzleMessage");
            func_ov003_0211b558("LockedPuzzleMode");
        }
        func_ov003_0211b6fc(1);
        func_ov003_0211b610(1);
        func_ov003_0211b594(1);
        vf13(0x96, 0, 0, 0, 1);
    }
}

BOOL Unk_ov003_02104344::vf23(int i) {
    Unk_027e0c00* o = data_027e0c00;
    switch (i) {
    case 0:
        func_ov003_0211bd28(o, 1);
        break;
    case 1:
        func_ov003_0211bd28(o, 8);
        break;
    case 2:
        func_ov003_0211bd28(o, 7);
        break;
    case 3:
        func_ov003_0211bd28(o, 3);
        break;
    case 4:
        if (unk_64[4].unk_04 == 0x98) {
            return FALSE;
        }
        func_ov003_0211bd28(o, 1);
        func_ov003_0211bd08(o, 6);
        break;
    default:
        return FALSE;
    }
    return TRUE;
}
