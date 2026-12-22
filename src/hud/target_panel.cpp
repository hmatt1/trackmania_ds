// 0x020b223c..0x020b2570 (.text), 0x020e2f64..0x020e2f78 (.data): one translation unit, Thumb. The race object's HUD parts are four
// units in a row (src/hud/speedometer.cpp, src/hud/lap_counter.cpp, src/hud/hud_messages.cpp, src/hud/target_panel.cpp), each
// with its own string pool; see src/hud/hud_parts.h. The functions come in the reverse of their order here.
// TargetPanel (race + 0x1ac): the texts "TargetText" and "BestText" and two overlay 2 counters.
// Names are placeholders except where the code shows what a thing is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "application.h"
#include "state_machine.h"
#include "menus/ui_nodes.h"
#include "graphics_manager.h"
#include "visual2d_sprite.h"
#include "player_manager.h"
#include "overlay2/ov002_race_hud.h"
#include "hud/hud_parts.h"
#include "race_state.h"

// ---- what the unit uses from elsewhere (dsd's names) ----

// RaceState (src/race/race_state.h) in place of a view; RaceState was Unk_ov002_0212e598_58 (a view) here.

struct RaceTrack {
    u8 unk_00[0x58];
    RaceState* state;  // See src/overlay2/ov002_track_editor.cpp. Was unk_58.
};

extern "C" {
extern RaceTrack* raceTrack;
extern FxVec2 hudMessageTextOffset;

s32 raceTrackGetFollowedPlayer(RaceTrack* self);
FxVec2 hudTimerGetSize(int small);
TextNode* makeTextByName(UiFactory* self, const char* name, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);
// NOTE: 0x0208f868 (toNodePtr): see the REVISIT at PtrFrom in src/menus/ui_nodes.h.
Ptr<MenuNode> toNodePtr(MenuNode* text);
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
    Ptr<Menu> layer = second ? raceHudGetBottomTree(raceHud) : raceHudGetTopTree(raceHud);
    FxVec2 size = hudTimerGetSize(1);
    fx32 x = 0x80000 - size.x / 2;
    targetLabel = makeTextByName(fonts, "TargetText", 0x80000, 0x78000, 0, 1, 0, 0xfc000);
    layer->addNode(toNodePtr(targetLabel.ptr));
    targetTime.createSprites(FxVec2(x, 0x8b000), second, 0x12, 0, 0, 1);
    bestLabel = makeTextByName(fonts, "BestText", 0x80000, 0xa5000, 0, 1, 0, 0xfc000);
    layer->addNode(toNodePtr(bestLabel.ptr));
    bestTime.createSprites(FxVec2(x, 0xb8000), second, 0x12, 0, 0, 1);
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

