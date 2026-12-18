// 0x020b1454..0x020b179c (.text), 0x020e2f00..0x020e2f34 (.data), 0x020db504..0x020db52c (.rodata): one translation unit, Thumb. The race object's HUD parts are four
// units in a row (src/unk_020b1454.cpp, src/unk_020b179c.cpp, src/unk_020b1e1c.cpp, src/unk_020b223c.cpp), each
// with its own string pool; see src/unk_020b1454.h. The functions come in the reverse of their order here.
// Speedometer (race + 0x2c): three digit sprites showing a player's speed times 3.6 (km/h).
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

extern "C" {
// EVIDENCE: "HUD/cell/HUD_Small", Speedometer's cell (create, and loadSprite). Was data_020e2f00.
const char* speedometerCellName = "HUD/cell/HUD_Small";
// EVIDENCE: "HUD/cell/HUD_UI_palette", Speedometer's palette (create). Was data_020e2f04.
const char* speedometerPaletteName = "HUD/cell/HUD_UI_palette";
}

// EVIDENCE: the width of each digit 0..9 Speedometer::update steps x back by before placing the digit's sprite. Was
//   data_020db504.
static const s32 speedDigitWidths[10] = {11, 11, 11, 11, 11, 11, 11, 11, 11, 11};

// ---- Speedometer ----

Speedometer::Speedometer() : shown(0), created(0) {
}

Speedometer::~Speedometer() {
}

void Speedometer::create(int mode) {
    H cell(speedometerCellName);
    H palette(speedometerPaletteName);
    RefPtr<Layer> layer = application->getLayer(0);
    // REVISIT: a switch gives the ROM's order of the two values (0 first), as in src/unk_020cdb94.cpp.
    BOOL flag;
    switch (mode) {
    case 0:
        flag = FALSE;
        break;
    default:
        flag = TRUE;
        break;
    }
    for (u32 i = 0; i < 3; i++) {
        digits[i] = new (spritePool) Visual2dSprite(cell, palette, flag, 0x32, 0);
        digits[i]->setPos(0xfc000, 0xb3000);
        digits[i]->visible = 0;
        layer->addVisual(digits[i].ptr);
    }
    graphicsManager->loadSprite(H(speedometerCellName));
    created = 1;
}

void Speedometer::destroy() {
    RefPtr<Layer> layer = application->getLayer(0);
    for (u32 i = 0; i < 3; i++) {
        layer->removeVisual(digits[i].ptr);
        digits[i] = 0;
    }
}

void Speedometer::reset() {
}

void Speedometer::setShown(u8 show) {
    if (created) {
        shown = show;
        if (!show) {
            for (u32 i = 0; i < 3; i++) {
                digits[i]->visible = 0;
            }
        }
    }
}

void Speedometer::update() {
    if (created && shown) {
        s32 i = raceTrackGetFollowedPlayer(raceTrack);
        s32 kmh = (fx32)(((fx64)playerManager->players[i]->speed * FX32_CONST(3.6) + 0x800) >> FX32_SHIFT) >> FX32_SHIFT;
        s32 digitValues[3];
        digitValues[0] = kmh / 100;
        kmh -= digitValues[0] * 100;
        digitValues[1] = kmh / 10;
        digitValues[2] = kmh - digitValues[1] * 10;
        fx32 x = 0xfc000;
        for (int j = 2; j >= 0; j--) {
            if (j == 0 && digitValues[0] == 0) {
                digits[j]->visible = 0;
            } else if (j == 1 && digitValues[1] == 0 && digitValues[0] == 0) {
                digits[j]->visible = 0;
            } else {
                if (digitValues[j] > 9) {
                    digitValues[j] = 9;
                } else if (digitValues[j] < 0) {
                    digitValues[j] = 0;
                }
                digits[j]->visible = 1;
                digits[j]->setCell(digitValues[j]);
                x -= (fx32)((speedDigitWidths[digitValues[j]] << 12) + 0.5);
                digits[j]->setPos(x, 0xb3000);
            }
        }
    }
}
