// DRAFT (13 of 14 functions match; see docs/2026-12-07_object_020d2f14_notes.md). 0x020d2f14..0x020d37b0 (.text), 0x020e5354..0x020e5444 (.data),
// 0x020ffdcc..0x020ffdd4 (.bss; its range in delinks.txt runs on to the section's end 0x020ffde0, the linker script's
// ALIGN(32), which dsd wants inside the last unit), __sinit 0x020d4374: one translation unit, Thumb code.
//
// Unk_020d3744, the name entry screen: one of the classes 0x02042b70 creates (src/unk_02042a10.cpp, its index 0x4a),
// derived from overlay 3's FrontEndScreen (src/unk_ov003_0211fbb0.h). It keeps the name typed (unk_64, at most
// unk_80 characters, the cursor unk_7C; the rest shows '_') and a copy of it from before (unk_6F); its vf8 adds the
// title "NetShareEntryTitle", the keyboard (unk_88, from data_020ffcac) and the name's text (unk_58); its vf7 handles
// a key: 0x100 a space, 0x101 the keyboard's vf7, 0x102 back, 1000 enter (func_020d2f14: the name is not empty, not
// only spaces and no record of data_020ffdc8 has it, else it shows "NameEntryDuplicateErrorTitle"), others a character
// from the keyboard. vf5 trims the spaces of the name. The static functions read the screen's flag (unk_84) and name
// and set the name. The functions are in the reverse of their order here.
// Names are placeholders except where the code shows what a thing is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>
#include <string.h>

#include "unk_0208a960.h"
#include "unk_0208a344.h"
#include "unk_020065f0.h"
#include "unk_02042600.h"
#include "unk_02042aa4.h"
#include "unk_02046e5c.h"
#include "unk_020ffbe0.h"

// ---- what the unit uses from elsewhere (dsd's names) ----

// REVISIT: the keyboard node data_020ffcac's func_020aca90 makes; only the two virtual functions called here are known.
struct Unk_020aca90 : Unk_0208e034 {
    virtual ~Unk_020aca90();
    virtual void vf6(s32 language);
    virtual void vf7();
    // REVISIT: a non-virtual wrapper; with Unk_020ffbe0_getUnk00() it gives the ROM's order of vf8's loads.
    void func_vf6(s32 language) { vf6(language); }
};

struct Unk_020ffcac;
extern "C" {
extern Unk_020ffcac* data_020ffcac;

int func_0208a368(const char* a, const char* b);
Unk_0208fd8c* func_02090fa4(Unk_020ffc08* m, const char* s, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);
Unk_0208e034* func_020acbd8(Unk_020ffcac* p, const char* s);
Unk_0208e034* func_020acddc(Unk_020ffcac* p, int i);
Unk_020aca90* func_020aca90(Unk_020ffcac* p, int i);
// REVISIT: 0x0208f868 makes the counted pointer to the node from the text's (src/unk_0208a960.h, Unk_ptrFrom); its
// real form is not known.
Unk_Ptr<Unk_0208e034> func_0208f868(Unk_0208e034* p);
// REVISIT: the keyboard's functions (0x020b06f4, 0x020b07c0; 0x020cb6e4 makes its node, ARM)
void func_020b06f4(Unk_020aca90* p, int v);
char func_020b07c0(Unk_020aca90* p, s32 key);

// the message box (overlay 3, Thumb)
void func_ov003_0211b558(const char* s);
void func_ov003_0211b594(int v);
void func_ov003_0211b5d4(const char* s);
void func_ov003_0211b610(int v);
void func_ov003_0211b68c(int v);
void func_ov003_0211b6c4(const char* s);
void func_ov003_0211b6fc(int v);
}
// 0x020cb6e4 (ARM, src/unk_020caeec.cpp) makes the keyboard's node.
Unk_Ptr<Unk_0208e034> func_020cb6e4(Unk_020aca90* p);

// ---- the unit ----

// The place of the name being entered (vf8), built by the file's __sinit (0x020d4374).
static Unk_Vec2 data_020ffdcc(0x80000, 0x92000);

#include <nitro/code32.h>
#include "unk_ov003_0211fbb0.h"

struct Unk_020d3744 : FrontEndScreen {
    Unk_Ptr<Unk_0208fd8c> unk_58;
    s32 unk_5C;
    s32 unk_60;
    u8 unk_64[11];
    u8 unk_6F[11];
    s32 unk_7C;
    s32 unk_80;
    u8 unk_84;
    u8 unk_85;
    Unk_Ptr<Unk_020aca90> unk_88;

    Unk_020d3744();
    virtual ~Unk_020d3744();
    virtual void enter(int arg);
    virtual void leave(int arg);
    virtual void updateScreen(int arg);
    virtual void makeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b);
    virtual const char* topScreenBackground();
    virtual const char* bottomScreenBackground();

    BOOL func_020d2f14();
    static BOOL func_020d300c(const char* name);
    static u8 func_020d305c();
    static char* func_020d3078();
    static void func_020d3090(const char* name);
};

#include <nitro/codereset.h>

Unk_020d3744::Unk_020d3744()
    : FrontEndScreen(0x4a), unk_5C(152), unk_60(-1), unk_7C(0), unk_80(10), unk_84(0), unk_85(0),
      unk_88((Unk_020aca90*)0) {
    for (u32 i = 0; i < 11; i++) {
        unk_64[i] = unk_6F[i] = 0;
    }
}

Unk_020d3744::~Unk_020d3744() {
    unk_88 = (Unk_020aca90*)0;
}

void Unk_020d3744::enter(int arg) {
    GraphicsManagerBase* g = graphicsManager;
    unk_60 = g->vf3();
    g->vf2(4);
    s32 old = prevScreen;
    FrontEndScreen::enter(arg);
    unk_5C = arg;
    if (arg == 150) {
        prevScreen = old;
        unk_5C = old;
    }
}

void Unk_020d3744::makeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b) {
    Unk_020ffc08* m = data_020ffc08;
    func_0208a388((char*)unk_6F, (char*)unk_64);
    u32 len = func_0208a390((char*)unk_64);
    for (u32 i = len; i < unk_80; i++) {
        unk_64[i] = '_';
    }
    unk_64[unk_80] = 0;
    unk_7C = len;
    BOOL one = FALSE;
    if (unk_80 == 1) {
        one = TRUE;
    }
    if (!one) {
        Unk_Ptr<Unk_0208e034> title = func_020acbd8(data_020ffcac, "NetShareEntryTitle");
        a.ptr->func_0209073c(func_0208f868(title.get()));
    }
    unk_88 = func_020aca90(data_020ffcac, 0);
    unk_88->func_vf6(Unk_020ffbe0_getUnk00());
    b.ptr->func_0209073c(func_020cb6e4(unk_88.ptr));
    unk_58 = func_02090fa4(m, (char*)unk_64, data_020ffdcc.x, data_020ffdcc.y, 2, 1, 0, 0xfc000);
    if (!one) {
        a.ptr->func_0209073c(func_0208f868(unk_58.ptr));
    }
    if (!one) {
        b.ptr->func_0209073c(func_020acddc(data_020ffcac, 23));
    }
}

void Unk_020d3744::updateScreen(int arg) {
    func_020d0714().ptr->func_020901f8();
    s32 key = func_020d06f4().ptr->func_020901f8();
    switch (key) {
    case 1000:
        unk_64[unk_7C] = 0;
        if (func_020d2f14()) {
            goTo(unk_5C, 2, 0, 0, 1);
            unk_84 = 0;
            unk_85 = 1;
        }
        return;
    case -1:
        return;
    case 0x101:
        unk_88.ptr->vf7();
        return;
    case 0x102:
        if (unk_7C == unk_80) {
            func_020b06f4(unk_88.ptr, 0);
            unk_7C--;
            unk_64[unk_7C] = '_';
        } else if (unk_7C > 0) {
            unk_7C--;
            unk_64[unk_7C] = '_';
        }
        unk_58.ptr->func_0208fbfc((char*)unk_64);
        return;
    case 0x100:
        if (unk_7C < unk_80) {
            unk_64[unk_7C] = ' ';
            unk_58.ptr->func_0208fbfc((char*)unk_64);
            unk_7C++;
            if (unk_7C == unk_80) {
                func_020b06f4(unk_88.ptr, 1);
            }
        }
        return;
    default:
        if (func_020b07c0(unk_88.ptr, key) != ' ' && unk_7C < unk_80) {
            unk_64[unk_7C] = func_020b07c0(unk_88.ptr, key);
            unk_7C++;
            unk_58.ptr->func_0208fbfc((char*)unk_64);
            if (unk_7C == unk_80) {
                func_020b06f4(unk_88.ptr, 1);
            }
            if (unk_80 == 1) {
                unk_64[unk_7C] = 0;
                goTo(unk_5C, 2, 0, 0, 1);
                unk_84 = 0;
            }
        }
        return;
    }
}

const char* Unk_020d3744::topScreenBackground() {
    return "FrontEnd/Screen/NameEntryTopBG";
}

const char* Unk_020d3744::bottomScreenBackground() {
    return "FrontEnd/Screen/NameEntryBottomBG";
}

void Unk_020d3744::leave(int arg) {
    FrontEndScreen::leave(arg);
    unk_58 = (Unk_0208fd8c*)0;
    unk_80 = 10;
    unk_88 = (Unk_020aca90*)0;
    if (unk_84 == 0) {
        u32 i;
        u32 n = unk_7C;
        for (i = 0; i < n; i++) {
            if (unk_64[i] != ' ') {
                break;
            }
        }
        if (i == n) {
            for (i = 0; i < 11; i++) {
                unk_64[i] = 0;
            }
        } else {
            memmove(unk_64, unk_64 + i, 11 - i);
            int j;
            for (j = n - 1; j >= 0; j--) {
                if (unk_64[j] != ' ') {
                    break;
                }
            }
            for (i = j + 1; i < 11; i++) {
                unk_64[i] = 0;
            }
        }
    }
    graphicsManager->vf2(unk_60);
    unk_60 = -1;
}

void Unk_020d3744::func_020d3090(const char* name) {
    func_0208a388((char*)((Unk_020d3744*)stateMachine->getState(0x4a))->unk_64, name);
}

char* Unk_020d3744::func_020d3078() {
    return (char*)((Unk_020d3744*)stateMachine->getState(0x4a))->unk_64;
}

u8 Unk_020d3744::func_020d305c() {
    return ((Unk_020d3744*)stateMachine->getState(0x4a))->unk_84;
}

BOOL Unk_020d3744::func_020d300c(const char* name) {
    TrackInfo rec;
    Unk_02042720* s = data_020ffdc8;
    for (int i = 0; i < s->func_020d1ad8(); i++) {
        s->func_020d199c(i, &rec);
        if (func_0208a368(name, rec.trackName) == 0) {
            return FALSE;
        }
    }
    return TRUE;
}

BOOL Unk_020d3744::func_020d2f14() {
    if (func_0208a390((char*)unk_64) == 0) {
        return FALSE;
    }
    BOOL any = FALSE;
    for (u32 i = 0; i < func_0208a390((char*)unk_64); i++) {
        if (unk_64[i] != ' ') {
            any = TRUE;
            break;
        }
    }
    if (!any) {
        return FALSE;
    }
    if (!func_020d300c((char*)unk_64)) {
        func_ov003_0211b6c4("NameEntryDuplicateErrorTitle");
        func_ov003_0211b5d4("NameEntryDuplicateErrorMsg1");
        func_ov003_0211b558("NameEntryDuplicateErrorMsg2");
        func_ov003_0211b6fc(1);
        func_ov003_0211b68c(0);
        func_ov003_0211b610(1);
        func_ov003_0211b594(1);
        unk_84 = 1;
        unk_85 = 0;
        stateMachine->setNextState(150);
        return FALSE;
    }
    return TRUE;
}
