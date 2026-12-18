// 0x020b223c..0x020b2570 (.text), 0x020e2f64..0x020e2f78 (.data): one translation unit, Thumb. The race object's HUD parts are four
// units in a row (src/unk_020b1454.cpp, src/unk_020b179c.cpp, src/unk_020b1e1c.cpp, src/unk_020b223c.cpp), each
// with its own string pool; see src/unk_020b1454.h. The functions come in the reverse of their order here.
// TargetPanel (race + 0x1ac): the texts "TargetText" and "BestText" and two overlay 2 counters.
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
extern Unk_Vec2 hudMessageTextOffset;

s32 raceTrackGetFollowedPlayer(RaceTrack* self);
Unk_Vec2 hudTimerGetSize(int small);
TextNode* makeTextByName(UiFactory* self, const char* name, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);
// NOTE: 0x0208f868 (toNodePtr): see the REVISIT at Unk_ptrFrom in src/unk_0208a960.h.
Unk_Ptr<MenuNode> toNodePtr(MenuNode* text);
}

// ---- the unit ----

// ---- TargetPanel ----

TargetPanel::TargetPanel() : shown(1), created(0) {
}

TargetPanel::~TargetPanel() {
}

void TargetPanel::create(int mode) {
    UiFactory* fonts = uiFactory;
    RefPtr<Layer> unused = application->getLayer(0);
    bool second = mode == 1;
    Unk_Ptr<Menu> layer = second ? raceHudGetBottomTree(raceHud) : raceHudGetTopTree(raceHud);
    Unk_Vec2 size = hudTimerGetSize(1);
    fx32 x = 0x80000 - size.x / 2;
    targetLabel = makeTextByName(fonts, "TargetText", 0x80000, 0x78000, 0, 1, 0, 0xfc000);
    layer->addNode(toNodePtr(targetLabel.ptr));
    targetTime.createSprites(Unk_Vec2(x, 0x8b000), second, 0x12, 0, 0, 1);
    bestLabel = makeTextByName(fonts, "BestText", 0x80000, 0xa5000, 0, 1, 0, 0xfc000);
    layer->addNode(toNodePtr(bestLabel.ptr));
    bestTime.createSprites(Unk_Vec2(x, 0xb8000), second, 0x12, 0, 0, 1);
    created = 1;
}

void TargetPanel::destroy() {
    targetTime.removeSprites();
    bestTime.removeSprites();
}

void TargetPanel::reset() {
}

void TargetPanel::setShown(u8 show) {
    if (created) {
        shown = show;
        targetLabel->setVisible(show);
        targetTime.setShown(show);
        bestLabel->setVisible(show);
        bestTime.setShown(show);
    }
}

void TargetPanel::update(s32 frames) {
    targetTime.update(frames);
    bestTime.update(frames);
}
