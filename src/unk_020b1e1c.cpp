// 0x020b1e1c..0x020b223c (.text), 0x020e2f60..0x020e2f64 (.data), 0x020ffd1c..0x020ffd24 (.bss), __sinit
// 0x020d41d4: one translation unit, Thumb (0x020b218c and 0x020b21ac ARM, between nitro/code32.h and nitro/codereset.h). The race object's HUD parts are four
// units in a row (src/unk_020b1454.cpp, src/unk_020b179c.cpp, src/unk_020b1e1c.cpp, src/unk_020b223c.cpp), each
// with its own string pool; see src/unk_020b1454.h. The functions come in the reverse of their order here.
// HudMessages (race + 0x3c): three texts; showMessage shows a text for framesLeft frames.
// Names are placeholders except where the code shows what a thing is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "unk_0203df5c.h"
#include "unk_02042aa4.h"
#include "unk_0208a960.h"
#include "unk_02046e5c.h"
#include "unk_02070894.h"
#include "unk_027e0bb4.h"
#include "unk_ov002_0212e5c0.h"
#include "unk_020b1454.h"

// ---- what the unit uses from elsewhere (dsd's names) ----

// EVIDENCE: a view of RaceState (lapsLeft at 0x1c). Was Unk_ov002_0212e598_58.
struct RaceStateView {
    u8 unk_00[0x1c];
    s32 lapsLeft;  // See src/unk_02006588.h (RaceState). Was unk_1C.
};

struct RaceTrack {
    u8 unk_00[0x58];
    RaceStateView* state;  // See src/unk_ov002_021134b8.cpp. Was unk_58.
};

extern "C" {
extern RaceTrack* raceTrack;

s32 raceTrackGetFollowedPlayer(RaceTrack* self);
Unk_Vec2 hudTimerGetSize(int small);
TextNode* makeTextByName(UiFactory* self, const char* name, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);
// NOTE: 0x0208f868 (toNodePtr): see the REVISIT at Unk_ptrFrom in src/unk_0208a960.h.
Unk_Ptr<MenuNode> toNodePtr(MenuNode* text);
}

// ---- the unit ----

// The third text's offset; built by the file's __sinit (0x020d41d4).
// EVIDENCE: (2, 2): HudMessages::create puts its third text (depth 1) this far from the second's place. Was
//   data_020ffd1c.
static Unk_Vec2 hudMessageTextOffset(0x2000, 0x2000);

// REVISIT: the race object's parts are reached through these casts (src/unk_ov002_0212e5c0.h keeps them as bytes).
static inline Unk_Ptr<Menu>& Unk_020b1454_layer(RaceHud* race, int off) {
    return *(Unk_Ptr<Menu>*)((u8*)race + off);
}

// ---- HudMessages ----

HudMessages::HudMessages() : shown(1), created(0), framesLeft(0), unk_08(0) {
}

HudMessages::~HudMessages() {
}

#include <nitro/code32.h>

// EVIDENCE: RaceHud's bottomTree (0x6f8) and topTree (0x6f4). Were func_020b21ac, func_020b218c.
extern "C" Unk_Ptr<Menu> raceHudGetBottomTree(RaceHud* race) {
    return Unk_020b1454_layer(race, 0x6f8);
}

extern "C" Unk_Ptr<Menu> raceHudGetTopTree(RaceHud* race) {
    return Unk_020b1454_layer(race, 0x6f4);
}

#include <nitro/codereset.h>

void HudMessages::create(int mode) {
    UiFactory* fonts = uiFactory;
    RefPtr<Layer> unused = application->getLayer(0);
    bool second = mode == 1;
    Unk_Ptr<Menu> layer = second ? raceHudGetBottomTree(raceHud) : raceHudGetTopTree(raceHud);
    mainText = makeTextByName(fonts, "", 0x80000, 0x70000, 0, 1, 0, 0xfc000);
    mainText->setPaletteOffset(7);
    layer->addNode(toNodePtr(mainText.ptr));
    unk_10 = makeTextByName(fonts, "", 0x80000, 0x70000, 3, 1, 0, 0xfc000);
    unk_10->setPaletteOffset(7);
    layer->addNode(toNodePtr(unk_10.ptr));
    unk_14 = makeTextByName(fonts, "", hudMessageTextOffset.x + 0x80000, hudMessageTextOffset.y + 0x70000, 3, 1, 0, 0xfc000);
    unk_14->depth = 1;
    layer->addNode(toNodePtr(unk_14.ptr));
    created = 1;
}

void HudMessages::destroy() {
}

void HudMessages::reset() {
}

void HudMessages::update() {
    if (framesLeft > 0) {
        framesLeft--;
        if (framesLeft == 0) {
            mainText->setText("");
            mainText->setVisible(0);
            unk_10->setText("");
            unk_10->setVisible(0);
            unk_14->setText("");
            unk_14->setVisible(0);
        }
    }
}

void HudMessages::setShown(u8 show) {
    shown = show;
    mainText->setVisible(show);
    unk_10->setVisible(show);
    unk_14->setVisible(show);
}

void HudMessages::showMessage(const char* text, u8 flag, s32 frames) {
    if (stateMachine->current != 0 && stateMachine->current->index == 0x2a) {
        mainText->setPos(0x80000, 0x2b000);
    }
    mainText->setText(text);
    mainText->setVisible(1);
    unk_10->setText("");
    unk_10->setVisible(0);
    unk_14->setText("");
    unk_14->setVisible(0);
    framesLeft = frames;
    unk_08 = flag;
}
