// Overlay 3, 0x0211b4c4..0x0211bb2c (.text), 0x02121b2c..0x02121b44 (.init), 0x02121c3c..0x02121c40 (.ctor),
// 0x021263f8..0x02126464 (.data), 0x02126e88..0x02126e90 (.bss): one translation unit, Thumb code but the copies of
// the inline functions (D1, vf11, D0: ARM).
//
// The message screen: MessageScreen (index 0x96), derived from FrontEndScreen (src/unk_ov003_0211fbb0.h).
// Other screens fill it in before going to it through the C functions at the end of this file (each gets the screen
// from stateMachine): a title (unk_58/unk_59), a second text on the top screen (unk_159/unk_15A, shown under the
// title, or as a text of its own where unk_464 is set), two lines on the bottom screen (unk_25A/unk_25B,
// unk_35B/unk_35C), each a string or a text's name, and the screen keys 1000 and 1001 lead to (unk_460, 0x98: back to
// unk_10) with its vf13 argument (unk_45C). vf5 clears them all when it is left.
// The object starts with the copies of the inline functions (D1, vf11, D0), then its Thumb functions in the reverse
// of their order here.
// See docs/2026-12-10_object_ov003_0211b4c4_notes.md. Names are placeholders except where the code shows what a thing
// is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "unk_0208a960.h"
#include "unk_02042aa4.h"
#include "unk_020ffbe0.h"
#include "unk_0208a344.h"

#include <nitro/code32.h>
#include "unk_ov003_0211fbb0.h"

// ---- what the unit uses from elsewhere (dsd's names) ----

struct Unk_020ffcac;
extern "C" {
extern Unk_020ffcac* data_020ffcac;

Unk_0208e034* func_020acb1c(Unk_020ffcac* p, const char* s);
Unk_0208e034* func_020acabc(Unk_020ffcac* p, const char* s);
Unk_0208e034* func_020acddc(Unk_020ffcac* p, int i);
Unk_0208e034* func_020acd98(Unk_020ffcac* p, u32 kind);
// REVISIT: see src/unk_020c6010.cpp; 0x0208f868's real form is not known.
Unk_Ptr<Unk_0208e034> func_0208f868(Unk_0208e034* p);
Unk_0208fd8c* func_02090fa4(Unk_020ffc08* m, const char* s, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);
}

// ---- the unit ----

// EVIDENCE: MessageScreen: screen 0x96: a title, a top text and two bottom lines that the fourteen C setters after
//   it fill in before goTo(0x96) (the locked-item messages, "ProfileMissingErrorTitle", ...), keys 1000/1001 lead
//   to the screen set (unk_460) or back. Was Unk_ov003_0211badc.
struct MessageScreen : FrontEndScreen {
    u8 unk_58;           // the title is shown
    char unk_59[0x100];  // the title
    u8 unk_159;          // the second text is shown
    char unk_15A[0x100];
    u8 unk_25A;          // the first bottom line is shown
    char unk_25B[0x100];
    u8 unk_35B;          // the second bottom line is shown
    char unk_35C[0x100];
    u8 unk_45C;          // vf13's second argument: 2 if set, else 0
    s32 unk_460;         // the screen keys 1000 and 1001 go to (0x98: unk_10)
    u8 unk_464;          // the second text is a text of its own (not under the title)

    MessageScreen();
    virtual ~MessageScreen() {}
    virtual void leave(int arg);
    virtual void updateScreen(int arg);
    virtual void makeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b);
    virtual const char* bottomScreenBackground() { return "FrontEnd/Screen/GenericBlankButtonBG"; }
};

#include <nitro/codereset.h>

// the second text's place when it is a text of its own
static Unk_Vec2 s_pos(FX32_CONST(128), FX32_CONST(146));

static inline MessageScreen* Unk_ov003_0211b4c4_screen() {
    return (MessageScreen*)stateMachine->getState(0x96);
}

MessageScreen::MessageScreen() : FrontEndScreen(0x96) {
    unk_58 = 0;
    unk_159 = 0;
    unk_25A = 0;
    unk_35B = 0;
    unk_45C = 0;
    unk_460 = 0x98;
    unk_464 = 0;
}

void MessageScreen::leave(int arg) {
    FrontEndScreen::leave(arg);
    unk_58 = 0;
    unk_159 = 0;
    unk_25A = 0;
    unk_35B = 0;
    unk_45C = 0;
    unk_460 = 0x98;
    unk_464 = 0;
}

void MessageScreen::updateScreen(int arg) {
    func_020d0714().ptr->func_020901f8();
    Unk_Ptr<Unk_02090a08> bottom = func_020d06f4();
    s32 key = bottom->func_020901f8();
    if ((u32)(key - 1000) <= 1) {
        s32 next = unk_460;
        if (next == 0x98) {
            next = prevScreen;
        }
        goTo(next, unk_45C ? 2 : 0, 0, 0, 1);
        return;
    }
}

void MessageScreen::makeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b) {
    Unk_020ffcac* c = data_020ffcac;
    Unk_020ffc08* fonts = data_020ffc08;
    if (unk_58) {
        Unk_Ptr<Unk_0208e034> title = func_020acb1c(c, unk_59);
        if (unk_464 && unk_159) {
            a.ptr->func_0209073c(func_02090fa4(data_020ffc08, unk_15A, s_pos.x, s_pos.y, 2, 1, 0, FX32_CONST(252)));
        } else if (unk_159) {
            title->func_0208c7bc(FX32_CONST(247), FX32_CONST(56));
            a.ptr->func_0209073c(func_020acabc(data_020ffcac, unk_15A));
        }
        a.ptr->func_0209073c(func_0208f868(title.get()));
    }
    if (unk_25A) {
        b.ptr->func_0209073c(func_02090fa4(fonts, unk_25B, FX32_CONST(128), FX32_CONST(40), 1, 1, 1, FX32_CONST(256)));
    }
    if (unk_35B) {
        b.ptr->func_0209073c(func_02090fa4(fonts, unk_35C, FX32_CONST(128), FX32_CONST(100), 1, 1, 1, FX32_CONST(256)));
    }
    b.ptr->func_0209073c(func_020acddc(c, 23));
    b.ptr->func_0209073c(func_020acd98(c, 25));
}

// REVISIT: probably the class's static member functions; C functions with dsd's names here because the units that
// call them declare them so (each with the types it uses).
extern "C" {
void func_ov003_0211b714(s32 next, u8 flag) {
    MessageScreen* p = Unk_ov003_0211b4c4_screen();
    p->unk_460 = next;
    p->unk_45C = flag;
}

void func_ov003_0211b6fc(u8 v) { Unk_ov003_0211b4c4_screen()->unk_58 = v; }

void func_ov003_0211b6c4(const char* name) {
    MessageScreen* p = Unk_ov003_0211b4c4_screen();
    Unk_020ffbe0* t = data_020ffbe0;
    func_0208a388(p->unk_59, func_0208a4a4(t, func_0208a4c8(t, name)));
}

void func_ov003_0211b6a8(const char* s) { func_0208a388(Unk_ov003_0211b4c4_screen()->unk_59, s); }

void func_ov003_0211b68c(u8 v) { Unk_ov003_0211b4c4_screen()->unk_159 = v; }

void func_ov003_0211b650(const char* name) {
    MessageScreen* p = Unk_ov003_0211b4c4_screen();
    Unk_020ffbe0* t = data_020ffbe0;
    func_0208a388(p->unk_15A, func_0208a4a4(t, func_0208a4c8(t, name)));
}

void func_ov003_0211b62c(const char* s) { func_0208a388(Unk_ov003_0211b4c4_screen()->unk_15A, s); }

void func_ov003_0211b610(u8 v) { Unk_ov003_0211b4c4_screen()->unk_25A = v; }

void func_ov003_0211b5d4(const char* name) {
    MessageScreen* p = Unk_ov003_0211b4c4_screen();
    Unk_020ffbe0* t = data_020ffbe0;
    func_0208a388(p->unk_25B, func_0208a4a4(t, func_0208a4c8(t, name)));
}

void func_ov003_0211b5b0(const char* s) { func_0208a388(Unk_ov003_0211b4c4_screen()->unk_25B, s); }

void func_ov003_0211b594(u8 v) { Unk_ov003_0211b4c4_screen()->unk_35B = v; }

void func_ov003_0211b558(const char* name) {
    MessageScreen* p = Unk_ov003_0211b4c4_screen();
    Unk_020ffbe0* t = data_020ffbe0;
    func_0208a388(p->unk_35C, func_0208a4a4(t, func_0208a4c8(t, name)));
}

void func_ov003_0211b534(const char* s) { func_0208a388(Unk_ov003_0211b4c4_screen()->unk_35C, s); }

void func_ov003_0211b518(u8 v) { Unk_ov003_0211b4c4_screen()->unk_464 = v; }
}
