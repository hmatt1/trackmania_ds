// 0x020cd1b0..0x020cdb94 (.text), 0x020e4a2c..0x020e4c68 (.data), 0x020ffda0..0x020ffdc8 (.bss), __sinit 0x020d431c:
// one translation unit, Thumb code except for the
// class's inline functions (ARM: the class is defined between nitro/code32.h and nitro/codereset.h).
//
// Unk_020cdb4c, one of the classes 0x02042b70 creates (src/unk_02042a10.cpp, its index 0x77), derived from
// MenuScreen (src/unk_020bb914.h). Its vf15 adds two items ("CustomDataDeleteButton", "CustomDataOverwriteButton");
// its vf26 adds the title "CustomDataOverwriteTitle", the texts func_020cd380 makes ("CustomDataBlocks" with the count
// overlay 2 keeps, "CustomDataAvailableBlocks" with func_020d1ab0's count) and, once func_020cd4c8 has set it up, the
// texts of one saved entry (its "CustomDataBlocks", "CustomDataLastUpdate" with the date and time, and its
// environment and "RaceMode"). vf9 sets the texts of the base object's question ("CustomDataDeleteConfirm",
// "CustomDataOverwriteConfirm"). The copies of its inline functions come first (D1, the inline virtual functions,
// D0), then its functions in the reverse of their order here.
// Names are placeholders except where the code shows what a thing is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "unk_020bb914.h"
#include "unk_02042aa4.h"
#include "unk_02042600.h"
#include "unk_0203df5c.h"

// ---- what the unit uses from elsewhere (dsd's names) ----

struct Unk_020ffcac;
// Overlay 2's: a count at 0x2170 (taken as a u16).
struct Unk_ov002_0212e674 {
    u8 unk_0000[0x2170];
    u32 unk_2170;
};
// Overlay 2's: a name at 0x18.
struct Unk_ov002_0212e598_cd1b0 {
    u8 unk_00[0x18];
    char unk_18[1];
};
extern "C" {
extern Unk_020ffcac* data_020ffcac;
extern Unk_ov002_0212e674* data_ov002_0212e674;
extern Unk_ov002_0212e598_cd1b0* data_ov002_0212e598;

Unk_0208fd8c* func_02090fa4(Unk_020ffc08* m, const char* s, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);
Unk_0208e034* func_020acbd8(Unk_020ffcac* p, const char* s);
// REVISIT: 0x0208f868 makes the counted pointer to the node from the text's (src/unk_0208a960.h, Unk_ptrFrom); its
// real form is not known.
Unk_Ptr<Unk_0208e034> func_0208f868(Unk_0208e034* p);
void func_020bd718(const char* s);
void func_020bd744(int a);
void func_020bd6c0(const char* s);
void func_020bd6f4(int a);
void func_020bd768(s32 a, s32 b);
void func_020bd640(int a);
void func_020bd664(int a, int b);
}

// ---- the unit ----

// The places of the screen's texts, built by the file's __sinit (0x020d431c) in this order.
// REVISIT: the three s_pad_* are unused; only here so mwcc's size sort gives the ROM's .bss order (a0 .. c0). Found
// with a simulator of the sort (no one or two items do it); stand-ins for something the original file had.
static u8 s_pad_020cd1b0_0[12];
static u8 s_pad_020cd1b0_1[12];
static Unk_Vec2 data_020ffda0(0xf7000, 0x91000);
static Unk_Vec2 data_020ffdb0(0xf7000, 0xa0000);
static Unk_Vec2 data_020ffda8(0xf7000, 0xaf000);
static Unk_Vec2 data_020ffdc0(0xf7000, 0x41000);
static u8 s_pad_020cd1b0_2[16];
static Unk_Vec2 data_020ffdb8(0xf7000, 0x50000);

#include <nitro/code32.h>

struct Unk_020cdb4c : MenuScreen {
    s32 unk_B4;
    u8 unk_B8;
    s32 unk_BC;
    s32 unk_C0;
    u8 unk_C4;
    Unk_Ptr<Unk_0208fd8c> unk_C8;
    Unk_Ptr<Unk_0208fd8c> unk_CC;
    Unk_Ptr<Unk_0208fd8c> unk_D0;

    Unk_020cdb4c();
    // REVISIT: inline for the order of its copies (D1, the inline virtual functions, D0 at the start of the object).
    virtual ~Unk_020cdb4c() {}
    virtual void enter(int arg);
    virtual void leave(int arg);
    virtual BOOL onItemChosen(u32 i);
    virtual void makeItems(Unk_020bb914_Items* items, Unk_020bb914_15* p);
    virtual const char* topScreenBackground() { return "Editor/Screen/PauseTopBG"; }
    virtual const char* topScreenPalette() { return "Editor/Screen/help_all"; }
    virtual const char* bottomScreenBackground() { return "hud/screen/pausebottomscreen"; }
    virtual const char* bottomScreenPalette() { return "hud/screen/hud_palette8bit"; }
    virtual void makeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b);

    void func_020cd380(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b);
    static void func_020cd4c8(s32 a, s32 b);
    static void func_020cd4f4(u8 v);
    static s32 func_020cd50c();
};

#include <nitro/codereset.h>

// A text by its name (data_020ffbe0's), as src/unk_02090c14.cpp's func_02091010 reads it.
inline const char* func_020cdb4c_text(const char* name) {
    Unk_020ffbe0* t = data_020ffbe0;
    return func_0208a4a4(t, func_0208a4c8(t, name));
}

Unk_020cdb4c::Unk_020cdb4c() : MenuScreen(0x77), unk_B4(2), unk_B8(1), unk_C4(0) {
    unk_7C = 1;
}

void Unk_020cdb4c::enter(int arg) {
    MenuScreen::enter(arg);
}

void Unk_020cdb4c::leave(int arg) {
    unk_C8 = 0;
    unk_D0 = 0;
    unk_CC = 0;
    unk_C4 = 0;
    MenuScreen::leave(arg);
}

BOOL Unk_020cdb4c::onItemChosen(u32 i) {
    unk_B4 = i;
    switch (unk_B4) {
    case 0:
        func_020bd718("CustomDataOverwriteTitle");
        func_020bd744(1);
        func_020bd6c0("CustomDataDeleteConfirm");
        func_020bd6f4(1);
        func_020bd768(prevScreen, prevScreen);
        func_020bd640(1);
        func_020bd664(1, 1);
        break;
    case 1:
        func_020bd718("CustomDataOverwriteTitle");
        func_020bd744(1);
        func_020bd6c0("CustomDataOverwriteConfirm");
        func_020bd6f4(1);
        func_020bd768(prevScreen, prevScreen);
        func_020bd640(1);
        func_020bd664(1, 1);
        break;
    }
    return TRUE;
}

void Unk_020cdb4c::makeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b) {
    s32 day;
    s32 month;
    Unk_020ffc08* m;
    const char* mode;
    MenuScreen::makeMenus(a, b);
    Unk_Ptr<Unk_0208e034> title = func_020acbd8(data_020ffcac, "CustomDataOverwriteTitle");
    title->func_0208c7bc(0xf7000, 0x28000);
    a.ptr->func_0209073c(func_0208f868(title.get()));
    func_020cd380(a, b);
    if (unk_C4 != 0) {
        m = data_020ffc08;
        Unk_020ffbe0* t = data_020ffbe0;
        s32 env = 3;
        char blocks[0x100];
        char date[0x100];
        if (unk_BC == 0) {
            Unk_02093828 r;
            data_020ffdc8->func_020d199c(unk_C0, &r);
            func_0208a344(blocks, 0x100, "%s (%u %s)", r.unk_14, r.unk_03, func_0208a4a4(t, func_0208a4c8(t, "CustomDataBlocks")));
            unk_C8 = func_02090fa4(m, blocks, data_020ffda0.x, data_020ffda0.y, 0, 2, 0, 0xfc000);
            env = r.unk_04;
            day = r.unk_34;
            month = r.unk_30;
            if (data_020f35e0->func_0203e0a0() == 1) {
                day = r.unk_30;
                month = r.unk_34;
            }
            func_0208a344(date, 0x100, "%s %02u/%02u/%02u - %02u:%02u",
                          func_0208a4a4(t, func_0208a4c8(t, "CustomDataLastUpdate")), day, month, r.unk_2C, r.unk_38,
                          r.unk_3C);
        } else if (unk_BC != 1) {
            return;
        }
        const char* envName;
        if (env == 0) {
            envName = "StadiumEnvironment";
        } else if (env == 1) {
            envName = "DesertEnvironment";
        } else {
            envName = "RallyEnvironment";
        }
        // REVISIT: the name in a local gives the ROM's order (its address loaded before t is passed).
        const char* modeName = "RaceMode";
        char envText[0x100];
        mode = func_0208a4a4(t, func_0208a4c8(t, modeName));
        func_0208a344(envText, 0x100, "%s >> %s", func_0208a4a4(t, func_0208a4c8(t, envName)), mode);
        unk_D0 = func_02090fa4(m, date, data_020ffda8.x, data_020ffda8.y, 0, 2, 0, 0xfc000);
        unk_CC = func_02090fa4(m, envText, data_020ffdb0.x, data_020ffdb0.y, 0, 2, 0, 0xfc000);
        if (unk_C8.ptr != 0) {
            a.ptr->func_0209073c(func_0208f868(unk_C8.ptr));
        }
        a.ptr->func_0209073c(func_0208f868(unk_D0.ptr));
        a.ptr->func_0209073c(func_0208f868(unk_CC.ptr));
    }
}

void Unk_020cdb4c::makeItems(Unk_020bb914_Items* items, Unk_020bb914_15* p) {
    p->unk_10 = 2;
    p->unk_18 = 0x3b000;
    p->unk_1C = 0x1a000;
    p->unk_04 = prevScreen;
    p->unk_08 = 1;
    p->unk_0C = 2;
    items->push_back(Unk_020bb9d0("CustomDataDeleteButton", 0x51, 2, 0));
    items->push_back(Unk_020bb9d0("CustomDataOverwriteButton", unk_B8 ? 0x51 : 0x98, 2, 0));
}

s32 Unk_020cdb4c::func_020cd50c() {
    return ((Unk_020cdb4c*)stateMachine->getState(0x77))->unk_B4;
}

void Unk_020cdb4c::func_020cd4f4(u8 v) {
    ((Unk_020cdb4c*)stateMachine->getState(0x77))->unk_B8 = v;
}

void Unk_020cdb4c::func_020cd4c8(s32 a, s32 b) {
    Unk_020cdb4c* p = (Unk_020cdb4c*)stateMachine->getState(0x77);
    p->unk_BC = a;
    p->unk_C0 = b;
    p->unk_C4 = 1;
}

void Unk_020cdb4c::func_020cd380(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b) {
    u16 n = data_ov002_0212e674->unk_2170;
    char blocks[0x100];
    char avail[0x100];
    func_0208a344(blocks, 0x100, "%s (%d %s)", data_ov002_0212e598->unk_18, n, func_020cdb4c_text("CustomDataBlocks"));
    int count = data_020ffdc8->func_020d1ab0();
    func_0208a344(avail, 0x100, "%s %d", func_020cdb4c_text("CustomDataAvailableBlocks"), count);
    a.ptr->func_0209073c(func_02090fa4(data_020ffc08, blocks, data_020ffdc0.x, data_020ffdc0.y, 0, 2, 0, 0xfc000));
    a.ptr->func_0209073c(func_02090fa4(data_020ffc08, avail, data_020ffdb8.x, data_020ffdb8.y, 0, 2, 0, 0xfc000));
}
