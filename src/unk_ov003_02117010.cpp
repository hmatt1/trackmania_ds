// Overlay 3, 0x02117010..0x02117794 (.text), 0x021218d0..0x021218d4 (.rodata), 0x0212514c..0x02125284 (.data): one
// translation unit, Thumb code but the copies of vf10 and vf11 (ARM).
//
// The hot seat's player count ("HotseatPlayersSelectMenuTitle"): HotSeatPlayersScreen (index 0x3a), derived from
// FrontEndScreen (src/unk_ov003_0211fbb0.h). Its vf8 makes a choice node (unk_58: 2..8 players) and eight name
// buttons (unk_5C, ids 0x40..0x47, two columns) with the profile's eight player names, each cut until it fits;
// vf7 shows as many buttons as players. A name button opens the name entry (8) on that name (unk_80); vf3, coming
// back from it, writes the name entered to the profile. Key 1000 stores the count in the menu state (vf5) and goes
// on to 0x5b, or to the challenge screen 0x45 when the order is "select"; 1001 goes back to 0x39.
// The object starts with the copies of vf10 and vf11 (ARM), then its Thumb functions in the reverse of their order
// here.
// See docs/2026-12-10_object_ov003_02117010_notes.md. Names are placeholders except where the code shows what a thing
// is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "unk_0208a960.h"
#include "unk_02042600.h"
#include "unk_02042aa4.h"

#include <nitro/code32.h>
#include "unk_ov003_0211fbb0.h"
#include <nitro/codereset.h>

// ---- what the unit uses from elsewhere (dsd's names) ----

struct Unk_020ffcac;
struct Unk_027e0c00;
extern "C" {
extern Unk_020ffcac* data_020ffcac;
extern Unk_027e0c00* data_027e0c00;

Unk_0208e034* func_020acbd8(Unk_020ffcac* p, const char* s);
Unk_0208e034* func_020acddc(Unk_020ffcac* p, int i);
Unk_0208e034* func_020acd98(Unk_020ffcac* p, u32 kind);
// REVISIT: see src/unk_020c6010.cpp; 0x0208f868's real form is not known.
Unk_Ptr<Unk_0208e034> func_0208f868(Unk_0208e034* p);
void func_020af8cc(Unk_020b00a4* p, u32 i, const char* s);
Unk_Ptr<Unk_0208afe0> func_020910a4(Unk_020ffc08* m, int i);
Unk_0208fd8c* func_02090fa4(Unk_020ffc08* m, const char* s, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);

// data_027e0c00's functions (overlay 3, ARM)
void func_ov003_0211bca0(Unk_027e0c00* o, s32 v);
s32 func_ov003_0211bcf0(Unk_027e0c00* o);

// the name entry's (overlay 3, Thumb): the name entered, and the name to start from
const char* func_ov003_0211cbe4();
void func_ov003_0211cbfc(char* name);

// REVISIT: a non-virtual function of FrontEndScreen (its object, Thumb); its real form is not known.
void func_ov003_02111908(FrontEndScreen* p);
}
// The counted pointer to the node from a choice node's (ARM, src/unk_020c2230.cpp).
Unk_Ptr<Unk_0208e034> func_020c4198(Unk_0208f1e8* p);

// ---- the unit ----

// EVIDENCE: HotSeatPlayersScreen: screen 0x3a: top "Frontend/Screen/HotSeatTopBG", title
//   "HotseatPlayersSelectMenuTitle", "HotseatPlayersPrefix" (2..8 players) and the players' name buttons; back to
//   0x39 (HotSeatSetupScreen). Was Unk_ov003_02117748.
struct HotSeatPlayersScreen : FrontEndScreen {
    Unk_Ptr<Unk_0208f1e8> unk_58;     // how many players (0: two)
    Unk_Ptr<Unk_0208e034> unk_5C[8];  // the players' name buttons
    u8 unk_7C;                        // confirmed (key 1000)
    s32 unk_80;                       // the player whose name is being entered
    s32 unk_84;                       // unk_58's choice to show again

    HotSeatPlayersScreen();
    virtual ~HotSeatPlayersScreen();
    virtual void enter(int arg);
    virtual void leave(int arg);
    virtual void updateScreen(int arg);
    virtual void makeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b);
    virtual void freeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b);
    virtual const char* topScreenBackground();
    virtual const char* bottomScreenBackground();
};

// the player count node's height
static const fx32 s_ys[1] = {FX32_CONST(16)};

// The player's profile.
static inline Unk_020b00a4* Unk_ov003_02117010_profile() {
    SaveTables* q = saveTables;
    return (Unk_020b00a4*)q->tables[q->profile * 3].table;
}

// A player's name in the profile.
// REVISIT: the u32 index is what keeps vf8's loop from strength-reducing the address (the ROM multiplies by 11 in
// each pass); an accessor of the profile's class is a guess.
static inline char* Unk_ov003_02117010_name(Unk_020b00a4* p, u32 i) {
    return p->unk_38[i];
}

HotSeatPlayersScreen::HotSeatPlayersScreen() : FrontEndScreen(0x3a), unk_7C(0), unk_80(0), unk_84(0) {}

HotSeatPlayersScreen::~HotSeatPlayersScreen() {}

void HotSeatPlayersScreen::enter(int arg) {
    if (arg == 8) {
        Unk_020b00a4* p = Unk_ov003_02117010_profile();
        stateMachine->getState(8);
        func_020af8cc(p, unk_80, func_ov003_0211cbe4());
    }
    FrontEndScreen::enter(arg);
    unk_58->func_0208ea54(unk_84);
}

void HotSeatPlayersScreen::leave(int arg) {
    if (unk_7C != 0) {
        Unk_027e0c00* o = data_027e0c00;
        switch (unk_58->unk_A0) {
        case 0:
            func_ov003_0211bca0(o, 2);
            break;
        case 1:
            func_ov003_0211bca0(o, 3);
            break;
        case 2:
            func_ov003_0211bca0(o, 4);
            break;
        case 3:
            func_ov003_0211bca0(o, 5);
            break;
        case 4:
            func_ov003_0211bca0(o, 6);
            break;
        case 5:
            func_ov003_0211bca0(o, 7);
            break;
        case 6:
            func_ov003_0211bca0(o, 8);
            break;
        }
    }
    FrontEndScreen::leave(arg);
}

void HotSeatPlayersScreen::updateScreen(int arg) {
    func_020d0714().ptr->func_020901f8();
    s32 key = func_020d06f4().ptr->func_020901f8();
    switch (key) {
    case 1000:
        unk_7C = 1;
        if (func_ov003_0211bcf0(data_027e0c00) == 2) {
            goTo(0x45, 0, 0, 0, 1);
        } else {
            goTo(0x5b, 2, 0, 0, 1);
        }
        break;
    case 1001:
        unk_84 = unk_58->unk_A0;
        unk_7C = 0;
        goTo(0x39, 0, 0, 0, 1);
        break;
    }
    if (key >= 0x40 && key < 0x48) {
        Unk_020b00a4* p = Unk_ov003_02117010_profile();
        stateMachine->getState(8);
        unk_84 = unk_58->unk_A0;
        unk_80 = key - 0x40;
        func_ov003_0211cbfc(Unk_ov003_02117010_name(p, unk_80));
        goTo(8, 2, 0, 0, 1);
    }
    for (int i = 0; i < 8; i++) {
        // REVISIT: a signed compare in the ROM (bge); unk_A0 is u32 in the header.
        unk_5C[i]->func_0208c4d8(i < (s32)unk_58->unk_A0 + 2);
    }
    func_ov003_02111908(this);
}

void HotSeatPlayersScreen::makeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b) {
    Unk_020ffc08* fonts = data_020ffc08;
    Unk_Ptr<Unk_0208e034> title = func_020acbd8(data_020ffcac, "HotseatPlayersSelectMenuTitle");
    a.ptr->func_0209073c(func_0208f868(title.get()));
    unk_58 = new Unk_0208f1e8(FX32_CONST(128), s_ys[0], FX32_CONST(240), 0x10, 7, 0, FX32_CONST(128));
    unk_58->func_0208f024("HotseatPlayersPrefix");
    unk_58->func_0208ef8c("HotseatPlayers_2");
    unk_58->func_0208ef8c("HotseatPlayers_3");
    unk_58->func_0208ef8c("HotseatPlayers_4");
    unk_58->func_0208ef8c("HotseatPlayers_5");
    unk_58->func_0208ef8c("HotseatPlayers_6");
    unk_58->func_0208ef8c("HotseatPlayers_7");
    unk_58->func_0208ef8c("HotseatPlayers_8");
    b.ptr->func_0209073c(func_020c4198(unk_58.ptr));
    Unk_020b00a4* p = Unk_ov003_02117010_profile();
    for (int i = 0; i < 8; i++) {
        char name[64];
        func_0208a388(name, Unk_ov003_02117010_name(p, i));
        u32 len = func_0208a390(name);
        char* end = name + len;
        while (func_0208a960(func_020910a4(data_020ffc08, 0).ptr, name) > FX32_CONST(124)) {
            if (len == 1) {
                break;
            }
            end--;
            len--;
            *end = 0;
        }
        Unk_Ptr<Unk_0208fd8c> text = func_02090fa4(fonts, name, 0, FX32_CONST(16), 0, 1, 0, FX32_CONST(252));
        unk_5C[i] = new Unk_0208e034((i & 1) ? FX32_CONST(192) : FX32_CONST(64), FX32_CONST(26) * (i >> 1) + FX32_CONST(48),
                                     FX32_CONST(128), FX32_CONST(16), i + 0x40);
        unk_5C[i]->func_0208dda4(func_0208f868(text.get()));
        unk_5C[i]->func_0208c4d8(0);
        unk_5C[i]->unk_50 = 0;
        b.ptr->func_0209073c(unk_5C[i]);
    }
    b.ptr->func_0209073c(func_020acddc(data_020ffcac, 23));
    b.ptr->func_0209073c(func_020acd98(data_020ffcac, 25));
}

void HotSeatPlayersScreen::freeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b) {
    for (int i = 0; i < 8; i++) {
        unk_5C[i] = (Unk_0208e034*)0;
    }
    unk_58 = (Unk_0208f1e8*)0;
}

#include <nitro/code32.h>

inline const char* HotSeatPlayersScreen::bottomScreenBackground() {
    return "Frontend/Screen/GenericBlankButtonBG";
}

inline const char* HotSeatPlayersScreen::topScreenBackground() {
    return "Frontend/Screen/HotSeatTopBG";
}

#include <nitro/codereset.h>
