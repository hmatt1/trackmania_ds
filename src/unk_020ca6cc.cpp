// 0x020ca6cc..0x020cac14 (.text), 0x020e44d8..0x020e45e4 (.data), 0x020ffd88..0x020ffd98 (.bss), __sinit 0x020d42dc:
// Unk_020cabfc, one of the classes 0x02042b70
// creates (src/unk_02042a10.cpp, its index 0x71), derived from SavedTrackScreen (src/unk_020c846c.h). Its vf26 adds the
// title "CustomDataSaveTrackTitle" and the texts func_020ca7e8 makes ("CustomDataBlocks" with the count overlay 2
// keeps, "CustomDataAvailableBlocks" with func_020d1ab0's count), as Unk_020cdb4c (src/unk_020cd1b0.cpp) does; vf3
// goes on from the screens 0x74 (Unk_020cb834, src/unk_020caeec.cpp) and 0x51. The class's inline functions are ARM
// copies first (the class is defined between nitro/code32.h and nitro/codereset.h), then its Thumb functions in the
// reverse of their order here.
// Names are placeholders except where the code shows what a thing is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "unk_020c846c.h"
#include "unk_02042aa4.h"

// ---- what the unit uses from elsewhere (dsd's names) ----

struct Unk_020ffcac;
// Overlay 2's: a count at 0x2170 (taken as a u16).
struct Unk_ov002_0212e674_ca6cc {
    u8 unk_0000[0x2170];
    u32 unk_2170;
};
// Overlay 2's: a name at 0x18.
struct Unk_ov002_0212e598_ca6cc {
    u8 unk_00[0x18];
    char unk_18[1];
};
extern "C" {
extern Unk_020ffcac* data_020ffcac;
extern Unk_ov002_0212e674_ca6cc* data_ov002_0212e674;
extern Unk_ov002_0212e598_ca6cc* data_ov002_0212e598;

Unk_0208fd8c* func_02090fa4(Unk_020ffc08* m, const char* s, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);
Unk_0208e034* func_020acbd8(Unk_020ffcac* p, const char* s);
// REVISIT: 0x0208f868 makes the counted pointer to the node from the text's (src/unk_0208a960.h, Unk_ptrFrom); its
// real form is not known.
Unk_Ptr<Unk_0208e034> func_0208f868(Unk_0208e034* p);
BOOL func_020bd698();
void func_ov002_02102bf8(Unk_020c846c_ov002* p, char* name);
}

// The name entry screen (src/unk_020caeec.cpp) and the overwrite screen (src/unk_020cd1b0.cpp): only their static
// functions.
struct Unk_020cb834 {
    static u8 func_020caf20();
    static char* func_020caf3c();
    static void func_020caf54(u8 v);
    static void func_020caf6c(const char* name);
};
struct Unk_020cdb4c {
    static void func_020cd4c8(s32 a, s32 b);
    static void func_020cd4f4(u8 v);
    static s32 func_020cd50c();
};

// ---- the unit ----

// The places of func_020ca7e8's two texts, built by the file's __sinit (0x020d42dc).
static Unk_Vec2 data_020ffd88(0xf7000, 0x41000);
static Unk_Vec2 data_020ffd90(0xf7000, 0x50000);

#include <nitro/code32.h>

struct Unk_020cabfc : SavedTrackScreen {
    Unk_020cabfc();
    virtual ~Unk_020cabfc() {}
    virtual void enter(int arg);
    virtual void leave(int arg);
    virtual BOOL onItemChosen(u32 i);
    virtual const char* topScreenBackground() { return "Editor/Screen/PauseTopBG"; }
    virtual const char* topScreenPalette() { return "Editor/Screen/help_all"; }
    virtual void makeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b);
    virtual s32 vf29();

    void func_020ca7e8(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b);
    static u8 func_020ca7bc();
};

#include <nitro/codereset.h>

// A text by its name (data_020ffbe0's).
inline const char* func_020cabfc_text(const char* name) {
    Unk_020ffbe0* t = data_020ffbe0;
    return func_0208a4a4(t, func_0208a4c8(t, name));
}

Unk_020cabfc::Unk_020cabfc() : SavedTrackScreen(0x71) {}

void Unk_020cabfc::enter(int arg) {
    Unk_020c846c_ov002* o = data_ov002_0212e240;
    Unk_02042720* d = data_020ffdc8;
    o->unk_14C = -1;
    if (arg == 0x74) {
        if (Unk_020cb834::func_020caf20() == 0) {
            if (unk_C4 == 0) {
                func_ov002_02102bf8(o, Unk_020cb834::func_020caf3c());
                o->unk_14C = unk_C0;
                stateMachine->setNextState(0x56);
                Unk_020cb834::func_020caf6c("");
                return;
            }
            if (unk_C4 == 1) {
                return;
            }
            func_ov002_02102bf8(o, Unk_020cb834::func_020caf3c());
            o->unk_14C = unk_C0;
            stateMachine->setNextState(0x56);
            Unk_020cb834::func_020caf6c("");
            return;
        }
    } else if (arg == 0x51 && func_020bd698()) {
        switch (Unk_020cdb4c::func_020cd50c()) {
        case 0:
            if (unk_C4 == 0) {
                d->func_020d145c(unk_C0);
            }
            break;
        case 1:
            Unk_020cb834::func_020caf54(1);
            Unk_02093828 rec;
            d->func_020d199c(unk_C0, &rec);
            Unk_020cb834::func_020caf6c(rec.unk_14);
            stateMachine->setNextState(0x74);
            return;
        }
    }
    unk_B4 = d->func_020d1a80();
    SavedTrackScreen::enter(arg);
}

void Unk_020cabfc::leave(int arg) {
    SavedTrackScreen::leave(arg);
}

BOOL Unk_020cabfc::onItemChosen(u32 i) {
    SavedTrackScreen::onItemChosen(i);
    if (unk_B4 != 0 && i == 0) {
        Unk_020cb834::func_020caf6c(data_ov002_0212e598->unk_18);
        return 1;
    }
    u8 none = FALSE;
    if (unk_C4 == 0) {
        none = TRUE;
    }
    // REVISIT: the ROM reads unk_C4 again for the call; a volatile read stands for whatever kept it from being reused.
    Unk_020cdb4c::func_020cd4c8(*(volatile s32*)&unk_C4, unk_C0);
    Unk_020cdb4c::func_020cd4f4(none);
    goTo(0x77, 2, 0, 0, 1);
    return 0;
}

void Unk_020cabfc::makeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b) {
    SavedTrackScreen::makeMenus(a, b);
    Unk_Ptr<Unk_0208e034> title = func_020acbd8(data_020ffcac, "CustomDataSaveTrackTitle");
    title->func_0208c7bc(0xf7000, 0x28000);
    a.ptr->func_0209073c(func_0208f868(title.get()));
    func_020ca7e8(a, b);
}

void Unk_020cabfc::func_020ca7e8(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b) {
    u16 n = data_ov002_0212e674->unk_2170;
    char blocks[0x100];
    char avail[0x100];
    func_0208a344(blocks, 0x100, "%s (%d %s)", data_ov002_0212e598->unk_18, n, func_020cabfc_text("CustomDataBlocks"));
    int count = data_020ffdc8->func_020d1ab0();
    func_0208a344(avail, 0x100, "%s %d", func_020cabfc_text("CustomDataAvailableBlocks"), count);
    a.ptr->func_0209073c(func_02090fa4(data_020ffc08, blocks, data_020ffd88.x, data_020ffd88.y, 0, 2, 0, 0xfc000));
    a.ptr->func_0209073c(func_02090fa4(data_020ffc08, avail, data_020ffd90.x, data_020ffd90.y, 0, 2, 0, 0xfc000));
}

s32 Unk_020cabfc::vf29() {
    return data_020ffdc8->func_020d1ad8();
}

u8 Unk_020cabfc::func_020ca7bc() {
    return ((Unk_020cabfc*)stateMachine->getState(0x71))->unk_D4;
}
