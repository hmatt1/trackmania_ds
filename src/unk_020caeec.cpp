// Draft of src/unk_020caeec.cpp (0x020caeec..0x020cb8b8, .data 0x020e46b4..0x020e47ac): Unk_020cb834. All 18
// functions match except vf26 (0x020cb3ec), 6 differing rows; see docs/2026-12-07_object_020caeec_notes.md.

// 0x020caeec..0x020cb8b8 (.text), 0x020e46b4..0x020e47ac (.data), 0x020ffd98..0x020ffda0 (.bss), __sinit 0x020d4304:
// one translation unit, Thumb code except for the
// class's inline functions (ARM: the class is defined between nitro/code32.h and nitro/codereset.h) and a copy of the
// counted pointers' conversion (0x020cb6e4, also ARM).
//
// Unk_020cb834, one of the classes 0x02042b70 creates (src/unk_02042a10.cpp, its index 0x74), derived from
// MenuScreen (src/unk_020bb914.h): the entry of a name (unk_C0, at most unk_DC characters; unk_D8 the number typed)
// with a keyboard node (unk_E4) of data_020ffcac's. vf26 keeps the name as it was (unk_CB) and makes the text node
// (unk_B4) that shows it, vf25 types the keyboard's keys into it (0x100 a space, 0x102 deletes, 1000 accepts it if
// vf9 does, 1001 puts the old name back), vf9 refuses a name of spaces only or one a saved entry (data_020ffdc8's)
// already has, and vf5 trims the spaces. Unlike the other classes, its destructors are not inline (Thumb, after its
// other functions). The copies of its inline functions come first (vf15, vf19..vf22), then its functions in the
// reverse of their order here.
// Names are placeholders except where the code shows what a thing is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>
#include <string.h>

#include "unk_020bb914.h"
#include "unk_02042aa4.h"
#include "unk_02042600.h"
#include "unk_020ffc58.h"

// ---- what the unit uses from elsewhere (dsd's names) ----

struct Unk_020ffcac;

// The keyboard node (from func_020aca90): func_020b07c0 gives a key's character, func_020b06f4 locks it (when the
// name is full); vf6 is given the language.
struct Unk_020aca90 : Unk_0208e034 {
    virtual ~Unk_020aca90();
    virtual void vf6(s32 lang);
    virtual void vf7();
    // REVISIT: a non-virtual wrapper; with Unk_020ffbe0_getUnk00() it gives the ROM's order of vf26's loads.
    void func_vf6(s32 lang) { vf6(lang); }
};

extern "C" {
extern Unk_020ffcac* data_020ffcac;

Unk_0208fd8c* func_02090fa4(Unk_020ffc08* m, const char* s, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);
Unk_0208e034* func_020acbd8(Unk_020ffcac* p, const char* s);
Unk_0208e034* func_020acddc(Unk_020ffcac* p, int i);
Unk_0208e034* func_020acd98(Unk_020ffcac* p, int i);
Unk_020aca90* func_020aca90(Unk_020ffcac* p, int i);
void func_020b06f4(Unk_020aca90* p, BOOL lock);
char func_020b07c0(Unk_020aca90* p, s32 key);
// REVISIT: 0x0208f868 makes the counted pointer to the node from the text's (src/unk_0208a960.h, Unk_ptrFrom); its
// real form is not known.
Unk_Ptr<Unk_0208e034> func_0208f868(Unk_0208e034* p);
int func_0208a368(const char* a, const char* b);
}

// ---- the unit ----

// The place of the name being entered (vf26), built by the file's __sinit (0x020d4304).
static Unk_Vec2 data_020ffd98(0x80000, 0x92000);

#include <nitro/code32.h>


struct Unk_020cb834 : MenuScreen {
    Unk_Ptr<Unk_0208fd8c> unk_B4;  // the name's text node
    s32 unk_B8;
    s32 unk_BC;
    u8 unk_C0[11];  // the name
    u8 unk_CB[11];  // the name before the entry
    s32 unk_D8;       // the characters typed
    s32 unk_DC;       // the most
    u8 unk_E0;
    u8 unk_E1;
    Unk_Ptr<Unk_020aca90> unk_E4;

    Unk_020cb834();
    virtual ~Unk_020cb834();
    virtual void enter(int arg);
    virtual void leave(int arg);
    virtual BOOL onItemChosen(u32 i);
    virtual void makeItems(Unk_020bb914_Items* items, Unk_020bb914_15* p) {}
    virtual const char* topScreenBackground() { return "Editor/Screen/PauseTopBG"; }
    virtual const char* topScreenPalette() { return "Editor/Screen/help_all"; }
    virtual const char* bottomScreenBackground() { return "Editor/screen/NameEntryBottomBG"; }
    virtual const char* bottomScreenPalette() { return "Editor/screen/Help_All"; }
    virtual void updateScreen(int arg);
    virtual void makeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b);

    static u8 func_020caf20();
    static char* func_020caf3c();
    static void func_020caf54(u8 v);
    static void func_020caf6c(const char* name);
};

#include <nitro/codereset.h>

Unk_Ptr<Unk_0208e034> func_020cb6e4(Unk_020aca90* p);

inline Unk_020cb834* func_020cb834_get() {
    return (Unk_020cb834*)stateMachine->getState(0x74);
}

Unk_020cb834::Unk_020cb834()
    : MenuScreen(0x74), unk_B8(0x98), unk_BC(-1), unk_D8(0), unk_DC(10), unk_E0(0), unk_E1(0),
      unk_E4((Unk_020aca90*)0) {
    for (u32 i = 0; i < 11; i++) {
        unk_C0[i] = unk_CB[i] = 0;
    }
    unk_7C = 1;
}

Unk_020cb834::~Unk_020cb834() {
    unk_E4 = (Unk_020aca90*)0;
}

void Unk_020cb834::enter(int arg) {
    MenuScreen::enter(arg);
}

#include <nitro/code32.h>
// REVISIT: 0x020cb6e4, the counted pointer to a node from the keyboard's: the ARM copy of what 0x0208f868 is in
// Thumb (Unk_ptrFrom in src/unk_0208a960.h). Its real form and owner are not known; src/unk_020d2f14.cpp calls it.
Unk_Ptr<Unk_0208e034> func_020cb6e4(Unk_020aca90* p) {
    return Unk_Ptr<Unk_0208e034>(p);
}
#include <nitro/codereset.h>

void Unk_020cb834::makeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b) {
    Unk_020aca90* keys;
    Unk_0208fd8c* text;
    Unk_020ffc08* m = data_020ffc08;
    Unk_020ffcac* c = data_020ffcac;
    func_0208a388((char*)unk_CB, (char*)unk_C0);
    u32 len = func_0208a390((char*)unk_C0);
    for (u32 i = len; i < unk_DC; i++) {
        unk_C0[i] = '_';
    }
    unk_C0[unk_DC] = 0;
    unk_D8 = len;
    BOOL single = FALSE;
    if (unk_DC == 1) {
        single = TRUE;
    }
    if (!single) {
        a.ptr->func_0209073c(func_020acbd8(data_020ffcac, "FileNameEntryTitle"));
    }
    keys = func_020aca90(data_020ffcac, 0);
    unk_E4 = keys;
    unk_E4->func_vf6(Unk_020ffbe0_getUnk00());
    b.ptr->func_0209073c(func_020cb6e4(unk_E4.ptr));
    text = func_02090fa4(m, (char*)unk_C0, data_020ffd98.x, data_020ffd98.y, 2, 1, 0, 0xfc000);
    unk_B4 = text;
    if (!single) {
        a.ptr->func_0209073c(func_0208f868(unk_B4.ptr));
    }
    if (!single) {
        // REVISIT: a switch for the ROM's two tests (an if with || gives a range test).
        switch (data_020ffc58->unk_10) {
        case 6:
        case 7:
            b.ptr->func_0209073c(func_020acddc(c, 23));
            break;
        default:
            b.ptr->func_0209073c(func_020acddc(c, 140));
            break;
        }
    }
    switch (data_020ffc58->unk_10) {
    case 6:
    case 7:
        b.ptr->func_0209073c(func_020acd98(c, 25));
        break;
    default:
        b.ptr->func_0209073c(func_020acd98(c, 141));
        break;
    }
}

void Unk_020cb834::updateScreen(int arg) {
    func_020ba594().ptr->func_020901f8();
    s32 r = func_020b9428().ptr->func_020901f8();
    switch (r) {
    case -1:
        break;
    case 1000:
        unk_C0[unk_D8] = 0;
        if (onItemChosen(0)) {
            goTo(prevScreen, 2, 0, 0, 1);
            unk_E0 = 0;
        }
        break;
    case 1001:
        func_0208a388((char*)unk_C0, (char*)unk_CB);
        goTo(prevScreen, 2, 0, 0, 1);
        unk_E0 = 1;
        break;
    case 0x101:
        unk_E4->vf7();
        break;
    case 0x102:
        if (unk_D8 == unk_DC) {
            func_020b06f4(unk_E4.ptr, FALSE);
            unk_D8--;
            unk_C0[unk_D8] = '_';
        } else if (unk_D8 > 0) {
            unk_D8--;
            unk_C0[unk_D8] = '_';
        }
        unk_B4->func_0208fbfc((char*)unk_C0);
        break;
    case 0x100:
        if (unk_D8 < unk_DC) {
            unk_C0[unk_D8] = ' ';
            unk_B4->func_0208fbfc((char*)unk_C0);
            unk_D8++;
            if (unk_D8 == unk_DC) {
                func_020b06f4(unk_E4.ptr, TRUE);
            }
        }
        break;
    default:
        if (func_020b07c0(unk_E4.ptr, r) != ' ' && unk_D8 < unk_DC) {
            unk_C0[unk_D8] = func_020b07c0(unk_E4.ptr, r);
            unk_D8++;
            unk_B4->func_0208fbfc((char*)unk_C0);
            if (unk_D8 == unk_DC) {
                func_020b06f4(unk_E4.ptr, TRUE);
            }
            if (unk_DC == 1) {
                unk_C0[unk_D8] = 0;
                goTo(prevScreen, 2, 0, 0, 1);
                unk_E0 = 0;
            }
        }
        break;
    }
}

void Unk_020cb834::leave(int arg) {
    MenuScreen::leave(arg);
    unk_B8 = 0x98;
    unk_B4 = (Unk_0208fd8c*)0;
    unk_DC = 10;
    unk_E4 = (Unk_020aca90*)0;
    unk_E1 = 0;
    if (unk_E0 == 0) {
        u32 i;
        s32 n = unk_D8;
        for (i = 0; i < n; i++) {
            if (unk_C0[i] != ' ') {
                break;
            }
        }
        if (i == n) {
            for (u32 j = 0; j < 11; j++) {
                unk_C0[j] = 0;
            }
            return;
        }
        memmove(unk_C0, unk_C0 + i, 11 - i);
        int k;
        for (k = n - 1; k >= 0; k--) {
            if (unk_C0[k] != ' ') {
                break;
            }
        }
        for (u32 j = k + 1; j < 11; j++) {
            unk_C0[j] = 0;
        }
    }
}

BOOL Unk_020cb834::onItemChosen(u32 i) {
    if (func_0208a390((char*)unk_C0) == 0) {
        return FALSE;
    }
    BOOL found = FALSE;
    for (u32 j = 0; j < func_0208a390((char*)unk_C0); j++) {
        if (unk_C0[j] != ' ') {
            found = TRUE;
            break;
        }
    }
    if (!found) {
        return FALSE;
    }
    if (!unk_E1 || func_0208a368((char*)unk_C0, (char*)unk_CB) != 0) {
        Unk_02093828 r;
        Unk_02042720* d = data_020ffdc8;
        for (int k = 0; k < d->func_020d1ad8(); k++) {
            d->func_020d199c(k, &r);
            if (func_0208a368((char*)unk_C0, r.unk_14) == 0) {
                goTo(0x75, 2, 0, 0, 1);
                return FALSE;
            }
        }
    }
    return TRUE;
}

void Unk_020cb834::func_020caf6c(const char* name) {
    func_0208a388((char*)func_020cb834_get()->unk_C0, name);
}

void Unk_020cb834::func_020caf54(u8 v) {
    func_020cb834_get()->unk_E1 = v;
}

char* Unk_020cb834::func_020caf3c() {
    return (char*)func_020cb834_get()->unk_C0;
}

u8 Unk_020cb834::func_020caf20() {
    return func_020cb834_get()->unk_E0;
}
