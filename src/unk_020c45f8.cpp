// 0x020c4640..0x020c4f64 (.text), 0x020db5d8..0x020db5ec (.rodata), 0x020e3e18..0x020e3f18 (.data): one translation
// unit, all ARM code.
//
// Unk_020c4f0c, one of the classes 0x02042b70 creates (src/unk_02042a10.cpp, its index 0x6e), derived from
// MenuScreen (src/unk_020bb914.h): its vf3 checks the track (the overlay-2 object at 0x0212e598) and, when
// something is missing, its vf26 shows one of the texts "Validate1StartPiece", ...; otherwise it goes on to index
// 0x56. The class's inline functions come first (D1, vf15, vf23, D0), then the others in the reverse of their order
// here.
//
// The file is named after 0x020c45f8, where the unit was thought to start: that function, the 0x48 bytes before D1,
// is the last one of the object before this (the editor's settings, src/unk_020c2230.cpp):
// Unk_Ptr<Unk_0208f1e8>'s destructor, emitted after that class's constructor.
// Names are placeholders except where the code shows what a thing is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "unk_020bb914.h"
#include "unk_02042aa4.h"

#include <nitro/code32.h>

// ---- what the unit uses from elsewhere (dsd's names) ----

struct Unk_ov002_0212e240 {
    u8 unk_000[0x149];
    u8 unk_149;
};

// The overlay-2 track object (src/unk_020052cc.cpp has more of it); only what this file reads.
struct Unk_020c45f8_Track {
    u8 unk_0000[4];
    u8 unk_0004;
    u8 unk_0005[0x2498 - 5];
    u8 unk_2498;
};
struct Unk_020c45f8_Piece;

extern "C" {
extern Unk_ov002_0212e240* data_ov002_0212e240;
extern Unk_020c45f8_Track* data_ov002_0212e598;
void func_ov002_02105bac(Unk_ov002_0212e240* p, int arg);
void func_ov002_02101e68(Unk_ov002_0212e240* p, int a, int b);
Unk_020c45f8_Piece* func_ov002_02113e48(Unk_020c45f8_Track* p);
u32 func_ov002_02113de8(Unk_020c45f8_Track* p);
s32 func_ov002_02113d88(Unk_020c45f8_Track* p);
BOOL func_ov002_02106bc0(Unk_020c45f8_Piece* p);
Unk_0208fd8c* func_02091010(Unk_020ffc08* m, const char* name, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);
Unk_Ptr<Unk_0208e034> func_0208f868(Unk_0208fd8c* p);
}

// The heights of the texts vf26 shows.
extern "C" const fx32 data_020db5d8[5] = {0x36000, 0x56000, 0x76000, 0x99000, 0xaa000};

// ---- the unit ----


struct Unk_020c4f0c : MenuScreen {
    s32 unk_B4;  // what is missing (1: nothing)
    Unk_Ptr<Unk_0208fd8c> unk_B8[3];

    Unk_020c4f0c();
    // REVISIT: inline for the order of its copies (D1, D0 at the start of the object), as in src/unk_020ced8c.cpp.
    // Inline, in this order: their copies are the start of the object (D1, vf15, vf23, D0).
    virtual ~Unk_020c4f0c() {}
    virtual void enter(int arg);
    virtual void onConfirmNoItem();
    virtual void makeItems(Unk_020bb914_Items* items, Unk_020bb914_15* p) {}
    virtual const char* topScreenCells() { return "Editor/cell/EditorTop"; }
    virtual void updateScreen(int arg);
    virtual void makeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b);
    virtual void freeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b);
};

Unk_020c4f0c::Unk_020c4f0c() : MenuScreen(0x6e), unk_B4(0) {}

void Unk_020c4f0c::enter(int arg) {
    unk_B4 = 1;
    Unk_020c45f8_Track* t = data_ov002_0212e598;
    Unk_020c45f8_Piece* piece = func_ov002_02113e48(t);
    if (piece == 0) {
        unk_B4 = 2;
    } else if (func_ov002_02113de8(t) > 1) {
        unk_B4 = 3;
    }
    if (unk_B4 == 1) {
        if (func_ov002_02106bc0(piece)) {
            if (func_ov002_02113d88(t) != 1) {
                unk_B4 = 5;
            }
            if (t->unk_2498 == 1) {
                unk_B4 = 6;
            }
            if (unk_B4 == 1) {
                u8& s = t->unk_0004;
                if (s <= 1) {
                    s = 2;
                }
            }
        } else {
            if (func_ov002_02113d88(t) == 0) {
                unk_B4 = 4;
            }
            if (unk_B4 == 1) {
                t->unk_0004 = 1;
            }
        }
    }
    if (unk_B4 == 1) {
        data_ov002_0212e240->unk_149 = 1;
        stateMachine->setNextState(0x56);
        return;
    }
    func_ov002_02101e68(data_ov002_0212e240, 19, 0);
    MenuScreen::enter(arg);
}

void Unk_020c4f0c::updateScreen(int arg) {
    func_ov002_02105bac(data_ov002_0212e240, arg);
    MenuScreen::updateScreen(arg);
}

void Unk_020c4f0c::onConfirmNoItem() {
    goTo(0x56, 2, 0, 0, 1);
}

void Unk_020c4f0c::makeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b) {
    // REVISIT: the font set's pointer is a field of a local struct (a one-element array does the same): as a plain
    // local, used in five blocks, it takes a register below the parameters' (r5), and the ROM has it above (r8).
    // What the original held it in is not known.
    struct {
        Unk_020ffc08* m;
    } s = {data_020ffc08};
    data_ov002_0212e240->unk_149 = 0;
    u8 i = 0;
    if (unk_B4 == 2) {
        unk_B8[i] = func_02091010(s.m, "Validate1StartPiece", 0x80000, data_020db5d8[i], 1, 1, 0, 0xdc000);
        b.ptr->func_0209073c(func_0208f868(unk_B8[i].ptr));
        i++;
    }
    if (unk_B4 == 3) {
        unk_B8[i] = func_02091010(s.m, "ValidateOnly1Start", 0x80000, data_020db5d8[i], 1, 1, 0, 0xdc000);
        b.ptr->func_0209073c(func_0208f868(unk_B8[i].ptr));
        i++;
    }
    if (unk_B4 == 4) {
        unk_B8[i] = func_02091010(s.m, "Validate1FinishPiece", 0x80000, data_020db5d8[i], 1, 1, 0, 0xdc000);
        b.ptr->func_0209073c(func_0208f868(unk_B8[i].ptr));
        i++;
    }
    if (unk_B4 == 5) {
        unk_B8[i] = func_02091010(s.m, "Validate1MultilapNoStartFinish", 0x80000, data_020db5d8[i], 1, 1, 0, 0xdc000);
        b.ptr->func_0209073c(func_0208f868(unk_B8[i].ptr));
        i++;
    }
    if (unk_B4 == 6) {
        unk_B8[i] = func_02091010(s.m, "ValidateCheckpoint", 0x80000, data_020db5d8[i], 1, 1, 0, 0xdc000);
        b.ptr->func_0209073c(func_0208f868(unk_B8[i].ptr));
        i++;
    }
    MenuScreen::makeMenus(a, b);
}

void Unk_020c4f0c::freeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b) {
    for (int i = 0; i < 3; i++) {
        unk_B8[i] = (Unk_0208fd8c*)0;
    }
}
