// Overlay 3, 0x0211c938..0x0211d3f4 (.text), 0x02121b44..0x02121b5c (.init), 0x02121c40..0x02121c44 (.ctor),
// 0x021266bc..0x021268a4 (.data), 0x02126e90..0x02126e98 (.bss): one translation unit, Thumb.
//
// The name entry: NameEntryScreen (index 8), derived from FrontEndScreen (src/unk_ov003_0211fbb0.h), the
// overlay's twin of the editor's src/unk_020caeec.cpp. unk_64 is the name (at most unk_80 characters, unk_7C typed)
// with a keyboard node (unk_88) of data_020ffcac's; vf8 keeps the name as it was (unk_6F) and makes the text node
// (unk_58) that shows it; vf7 types the keys into it (0x100 a space, 0x102 deletes, 0x101 the keyboard's vf7, 1000
// accepts it if func_0211c938 does, 1001 puts the old name back); func_0211c938 refuses a name of spaces, unlocks
// the cheat a name is (findCheat: tracks, blocks, skins, coppers, two messages) and refuses a name another
// profile has, through the message screen (0x96); vf5 trims the spaces and stores the name in the current profile.
// The functions come in the reverse of their order here.
// See docs/2026-12-10_object_ov003_0211c938_notes.md. Names are placeholders except where the code shows what a thing
// is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>
#include <string.h>

#include "unk_0208a960.h"
#include "unk_02042aa4.h"
#include "unk_02042600.h"
#include "unk_020ffbe0.h"
#include "unk_02046e5c.h"
#include "unk_020f35d0.h"

#include <nitro/code32.h>
#include "unk_ov003_0211fbb0.h"

// ---- what the unit uses from elsewhere (dsd's names) ----

struct Unk_020ffcac;

// The keyboard node (from func_020aca90), as src/unk_020caeec.cpp has it.
struct Unk_020aca90 : Unk_0208e034 {
    virtual ~Unk_020aca90();
    virtual void vf6(s32 lang);
    virtual void vf7();
    // REVISIT: a non-virtual wrapper, as in src/unk_020caeec.cpp (the ROM's order of the loads).
    void func_vf6(s32 lang) { vf6(lang); }
};

#include <nitro/codereset.h>

// REVISIT: data_020f35dc's object (0x68 bytes, src/unk_0203ddb0.cpp), only the part this unit passes on.
struct Unk_0203ddb0 {
    u8 unk_00[0x30];
    u8 unk_30[0x38];
    Unk_0203ddb0();
};

// REVISIT: a profile (saveTables's entries), only its name (as src/unk_ov003_02100a00.cpp has it).
struct Unk_ov003_0211c938_Profile {
    u8 unk_00[0x2d];
    char unk_2D[11];
};

extern "C" {
extern Unk_020ffcac* data_020ffcac;
extern Unk_0203ddb0* data_020f35dc;

Unk_0208fd8c* func_02090fa4(Unk_020ffc08* m, const char* s, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);
Unk_0208e034* func_020acbd8(Unk_020ffcac* p, const char* s);
Unk_0208e034* func_020acddc(Unk_020ffcac* p, int i);
Unk_0208e034* func_020acd98(Unk_020ffcac* p, int i);
Unk_020aca90* func_020aca90(Unk_020ffcac* p, int i);
void func_020b06f4(Unk_020aca90* p, BOOL lock);
char func_020b07c0(Unk_020aca90* p, s32 key);
// REVISIT: see src/unk_020c6010.cpp; 0x0208f868's real form is not known.
Unk_Ptr<Unk_0208e034> func_0208f868(Unk_0208e034* p);
int func_0208a368(const char* a, const char* b);
int findCheat(Progression* p, const char* s);
void setCheat(Progression* p, int n);
void func_020af948(Unk_020b00a4* p, const char* s);
void func_020af9a4(Unk_020b00a4* p, u8 v);

// the message screen's setters (src/unk_ov003_0211b4c4.cpp)
void func_ov003_0211b714(s32 next, u8 flag);
void func_ov003_0211b6fc(u8 v);
void func_ov003_0211b6c4(const char* name);
void func_ov003_0211b6a8(const char* s);
void func_ov003_0211b68c(u8 v);
void func_ov003_0211b62c(const char* s);
void func_ov003_0211b610(u8 v);
void func_ov003_0211b5d4(const char* name);
void func_ov003_0211b5b0(const char* s);
void func_ov003_0211b594(u8 v);
void func_ov003_0211b558(const char* name);
void func_ov003_0211b534(const char* s);
void func_ov003_0211b518(u8 v);
}

// REVISIT: the ARM copy of the counted pointers' conversion in src/unk_020caeec.cpp.
Unk_Ptr<Unk_0208e034> func_020cb6e4(Unk_020aca90* p);

// ---- the unit ----

// EVIDENCE: NameEntryScreen: screen 8, the profile menu's "ProfileNameButton": a keyboard node and the name typed,
//   checks the cheat names ("CheatUnlockMsgTracks", "CheatUnlockMsgBlocks", ...) and stores the name in the
//   profile; the twin of the editor's name entry (src/unk_020caeec.cpp). Was Unk_ov003_0211d388.
struct NameEntryScreen : FrontEndScreen {
    Unk_Ptr<Unk_0208fd8c> unk_58;  // the name's text node
    s32 unk_5C;                    // the screen to go on to
    s32 unk_60;                    // the graphics manager's mode before
    u8 unk_64[11];                 // the name
    u8 unk_6F[11];                 // the name before the entry
    s32 unk_7C;                    // the characters typed
    s32 unk_80;                    // the most
    u8 unk_84;                     // the entry was cancelled
    u8 unk_85;                     // store the name in the profile
    Unk_Ptr<Unk_020aca90> unk_88;  // the keyboard

    NameEntryScreen();
    virtual ~NameEntryScreen();
    virtual void enter(int arg);
    virtual void leave(int arg);
    virtual void updateScreen(int arg);
    virtual void makeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b);
    virtual const char* topScreenBackground();
    virtual const char* bottomScreenBackground();

    BOOL func_0211c938();
};

// The text's place.
static Unk_Vec2 s_pos(FX32_CONST(128), FX32_CONST(146));

static inline NameEntryScreen* Unk_ov003_0211c938_screen() {
    return (NameEntryScreen*)stateMachine->getState(8);
}

static inline Unk_0203ddb0* Unk_ov003_0211c938_getInstance() {
    if (data_020f35dc == 0) {
        data_020f35dc = new Unk_0203ddb0();
    }
    return data_020f35dc;
}

// The current profile's name.
static inline char* Unk_ov003_0211c938_name(SaveTables* q) {
    return ((Unk_ov003_0211c938_Profile*)q->tables[q->profile * 3].table)->unk_2D;
}

NameEntryScreen::NameEntryScreen()
    : FrontEndScreen(8), unk_5C(0x98), unk_60(-1), unk_7C(0), unk_80(10), unk_84(0), unk_85(0),
      unk_88((Unk_020aca90*)0) {
    for (u32 i = 0; i < 11; i++) {
        unk_64[i] = unk_6F[i] = 0;
    }
}

NameEntryScreen::~NameEntryScreen() {
    unk_88 = (Unk_020aca90*)0;
}

void NameEntryScreen::enter(int arg) {
    GraphicsManagerBase* g = graphicsManager;
    unk_60 = g->vf3();
    g->vf2(4);
    s32 old = prevScreen;
    FrontEndScreen::enter(arg);
    prevScreen = arg;
    unk_5C = arg;
    if (arg == 0x96) {
        prevScreen = old;
        unk_5C = old;
    }
    if (prevScreen == 0x90) {
        unk_5C = 0x91;
    }
}

void NameEntryScreen::makeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b) {
    Unk_020aca90* keys;
    Unk_0208fd8c* text;
    Unk_020ffc08* m = data_020ffc08;
    func_0208a388((char*)unk_6F, (char*)unk_64);
    u32 len = func_0208a390((char*)unk_64);
    for (u32 i = len; i < unk_80; i++) {
        unk_64[i] = '_';
    }
    unk_64[unk_80] = 0;
    unk_7C = len;
    BOOL single = FALSE;
    if (unk_80 == 1) {
        single = TRUE;
    }
    if (!single) {
        Unk_Ptr<Unk_0208e034> title(func_020acbd8(data_020ffcac, "NameEntryTitle"));
        a.ptr->func_0209073c(func_0208f868(title.ptr));
    }
    keys = func_020aca90(data_020ffcac, 0);
    unk_88 = keys;
    unk_88->func_vf6(Unk_020ffbe0_getUnk00());
    b.ptr->func_0209073c(func_020cb6e4(unk_88.ptr));
    text = func_02090fa4(m, (char*)unk_64, s_pos.x, s_pos.y, 2, 1, 0, 0xfc000);
    unk_58 = text;
    if (!single) {
        a.ptr->func_0209073c(func_0208f868(unk_58.ptr));
    }
    if (!single) {
        b.ptr->func_0209073c(func_020acddc(data_020ffcac, 0x17));
    }
    if (unk_5C != 2) {
        b.ptr->func_0209073c(func_020acd98(data_020ffcac, 0x19));
    }
}

void NameEntryScreen::updateScreen(int arg) {
    func_020d0714().ptr->func_020901f8();
    s32 r = func_020d06f4().ptr->func_020901f8();
    switch (r) {
    case -1:
        break;
    case 1000:
        unk_64[unk_7C] = 0;
        unk_85 = 1;
        if (func_0211c938()) {
            goTo(unk_5C, 2, 0, 0, 1);
            unk_84 = 0;
            if (unk_5C == 0x3a) {
                unk_85 = 0;
            }
        }
        break;
    case 1001:
        func_0208a388((char*)unk_64, (char*)unk_6F);
        goTo(prevScreen, 2, 0, 0, 1);
        unk_84 = 1;
        unk_85 = 0;
        break;
    case 0x101:
        unk_88->vf7();
        break;
    case 0x102:
        if (unk_7C == unk_80) {
            func_020b06f4(unk_88.ptr, FALSE);
            unk_7C--;
            unk_64[unk_7C] = '_';
        } else if (unk_7C > 0) {
            unk_7C--;
            unk_64[unk_7C] = '_';
        }
        unk_58->func_0208fbfc((char*)unk_64);
        break;
    case 0x100:
        if (unk_7C < unk_80) {
            unk_64[unk_7C] = ' ';
            unk_58->func_0208fbfc((char*)unk_64);
            unk_7C++;
            if (unk_7C == unk_80) {
                func_020b06f4(unk_88.ptr, TRUE);
            }
        }
        break;
    default:
        if (func_020b07c0(unk_88.ptr, r) != ' ' && unk_7C < unk_80) {
            unk_64[unk_7C] = func_020b07c0(unk_88.ptr, r);
            unk_7C++;
            unk_58->func_0208fbfc((char*)unk_64);
            if (unk_7C == unk_80) {
                func_020b06f4(unk_88.ptr, TRUE);
            }
            if (unk_80 == 1) {
                unk_64[unk_7C] = 0;
                goTo(unk_5C, 2, 0, 0, 1);
                unk_84 = 0;
            }
        }
        break;
    }
}

const char* NameEntryScreen::topScreenBackground() {
    return "FrontEnd/Screen/NameEntryTopBG";
}

const char* NameEntryScreen::bottomScreenBackground() {
    return "FrontEnd/Screen/NameEntryBottomBG";
}

void NameEntryScreen::leave(int arg) {
    FrontEndScreen::leave(arg);
    unk_58 = (Unk_0208fd8c*)0;
    unk_80 = 10;
    unk_88 = (Unk_020aca90*)0;
    if (unk_84 == 0) {
        u32 i;
        s32 n = unk_7C;
        for (i = 0; i < n; i++) {
            if (unk_64[i] != ' ') {
                break;
            }
        }
        if (i == n) {
            for (u32 j = 0; j < 11; j++) {
                unk_64[j] = 0;
            }
        } else {
            memmove(unk_64, unk_64 + i, 11 - i);
            int k;
            for (k = n - 1; k >= 0; k--) {
                if (unk_64[k] != ' ') {
                    break;
                }
            }
            for (u32 j = k + 1; j < 11; j++) {
                unk_64[j] = 0;
            }
        }
    }
    if (unk_85) {
        SaveTables* q = saveTables;
        func_020af948((Unk_020b00a4*)q->tables[q->profile * 3].table, (char*)unk_64);
        func_020af9a4((Unk_020b00a4*)q->tables[q->profile * 3].table, 1);
    }
    graphicsManager->vf2(unk_60);
    unk_60 = -1;
}

extern "C" {
// REVISIT: C functions (other units call them by these names); in the editor's twin they are static members.
void func_ov003_0211cbfc(const char* name) {
    func_0208a388((char*)Unk_ov003_0211c938_screen()->unk_64, name);
}

char* func_ov003_0211cbe4() {
    return (char*)Unk_ov003_0211c938_screen()->unk_64;
}

u8 func_ov003_0211cbc8() {
    return Unk_ov003_0211c938_screen()->unk_84;
}
}

BOOL NameEntryScreen::func_0211c938() {
    if (func_0208a390((char*)unk_64) == 0) {
        return FALSE;
    }
    BOOL found = FALSE;
    for (u32 j = 0; j < func_0208a390((char*)unk_64); j++) {
        if (unk_64[j] != ' ') {
            found = TRUE;
            break;
        }
    }
    if (!found) {
        return FALSE;
    }
    Progression* t = progression;
    int cheat = findCheat(t, (char*)unk_64);
    if (cheat != 0) {
        setCheat(t, cheat);
        Unk_020f35d0* o = data_020f35d0;
        o->func_0203d16c(Unk_ov003_0211c938_getInstance()->unk_30);
        switch (cheat) {
        case 1:
            func_ov003_0211b5d4("CheatUnlockMsgTracks");
            break;
        case 2:
            func_ov003_0211b5d4("CheatUnlockMsgBlocks");
            break;
        case 3:
            func_ov003_0211b5d4("CheatUnlockMsgSkins");
            break;
        case 4:
            func_ov003_0211b5d4("CheatUnlockMsgCoppers");
            break;
        case 5:
            func_ov003_0211b6a8("Hi Cheryl, Andrew, William and James!");
            func_ov003_0211b5b0("Thanks for all your support and testing!");
            func_ov003_0211b534("I hope you enjoy the game.  Adam");
            func_ov003_0211b6fc(1);
            func_ov003_0211b68c(0);
            func_ov003_0211b610(1);
            func_ov003_0211b594(1);
            func_ov003_0211b714(5, 1);
            func_ov003_0211b518(1);
            stateMachine->setNextState(0x96);
            return FALSE;
        case 6:
            func_ov003_0211b6a8("Love to Alex and Chrissie");
            func_ov003_0211b5b0("From Bryan");
            func_ov003_0211b534("");
            func_ov003_0211b6fc(1);
            func_ov003_0211b68c(0);
            func_ov003_0211b610(1);
            func_ov003_0211b594(1);
            func_ov003_0211b714(5, 1);
            func_ov003_0211b518(1);
            stateMachine->setNextState(0x96);
            return FALSE;
        }
        func_ov003_0211b6c4("NameEntryTitle");
        func_ov003_0211b62c((char*)unk_64);
        func_ov003_0211b558("CheatUnlockMsgReboot");
        func_ov003_0211b6fc(1);
        func_ov003_0211b68c(1);
        func_ov003_0211b610(1);
        func_ov003_0211b594(1);
        func_ov003_0211b714(5, 1);
        func_ov003_0211b518(1);
        unk_85 = 0;
        stateMachine->setNextState(0x96);
        return FALSE;
    }
    SaveTables* q = saveTables;
    u8 cur = q->profile;
    for (u8 i = 0; i < 3; i++) {
        q->profile = i;
        if (i != cur && func_0208a368((char*)unk_64, Unk_ov003_0211c938_name(q)) == 0) {
            func_ov003_0211b6c4("NameEntryDuplicateErrorTitle");
            func_ov003_0211b5d4("NameEntryDuplicateErrorMsg1");
            func_ov003_0211b558("NameEntryDuplicateErrorMsg2");
            func_ov003_0211b6fc(1);
            func_ov003_0211b68c(0);
            func_ov003_0211b610(1);
            func_ov003_0211b594(1);
            unk_84 = 1;
            unk_85 = 0;
            stateMachine->setNextState(0x96);
            q->profile = cur;
            return FALSE;
        }
    }
    q->profile = cur;
    return TRUE;
}
