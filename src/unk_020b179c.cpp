// 0x020b179c..0x020b1e1c (.text), 0x020e2f34..0x020e2f60 (.data), 0x020db52c..0x020db554 (.rodata): one translation unit, Thumb. The race object's HUD parts are four
// units in a row (src/unk_020b1454.cpp, src/unk_020b179c.cpp, src/unk_020b1e1c.cpp, src/unk_020b223c.cpp), each
// with its own string pool; see src/unk_020b1454.h. The functions come in the reverse of their order here.
// LapCounter (race + 0x04): five digit sprites, lap of lapCount ("n/m", sprite 0xe between).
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

// EVIDENCE: the width of each digit 0..9 (Unk_020b1de4_width) LapCounter places its digit sprites by. Was
//   data_020db52c.
static const s32 lapDigitWidths[10] = {10, 8, 11, 11, 12, 11, 11, 9, 10, 10};

// ---- LapCounter ----

static inline fx32 Unk_020b1de4_width(int digit) {
    return (fx32)((lapDigitWidths[digit] << 12) + 0.5);
}

LapCounter::LapCounter() : shown(1), created(0), lap(-1), lapCount(1), separatorX(0) {
}

LapCounter::~LapCounter() {
}

void LapCounter::create(int mode) {
    H palette("HUD/cell/HUD_UI_palette");
    H cell("HUD/cell/HUD_Small");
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
    lap = -1;
    for (u32 i = 0; i < 5; i++) {
        digits[i] = new (spritePool) Visual2dSprite(cell, palette, flag, 0x32, 0);
        digits[i]->visible = 0;
        layer->addVisual(digits[i].ptr);
    }
    fx32 x = 0x21000;
    x -= Unk_020b1de4_width(0);
    digits[4]->setCell(0);
    digits[4]->setPos(x, 0xb3000);
    digits[4]->visible = 0;
    x -= Unk_020b1de4_width(0);
    digits[3]->setCell(0);
    digits[3]->setPos(x, 0xb3000);
    x -= 0x6000;
    separatorX = x;
    digits[2]->setCell(0xe);
    digits[2]->setPos(x, 0xb3000);
    x -= Unk_020b1de4_width(0);
    digits[1]->setCell(0);
    digits[1]->setPos(x, 0xb3000);
    x -= Unk_020b1de4_width(0);
    digits[0]->setCell(0);
    digits[0]->setPos(x, 0xb3000);
    digits[0]->visible = 0;
    created = 1;
}

void LapCounter::destroy() {
    RefPtr<Layer> layer = application->getLayer(0);
    for (u32 i = 0; i < 5; i++) {
        if (digits[i].ptr != 0) {
            layer->removeVisual(digits[i].ptr);
        }
        digits[i] = 0;
    }
}

void LapCounter::setShown(u8 show) {
    if (created) {
        shown = show;
        for (u32 i = 0; i < 5; i++) {
            if (digits[i].ptr != 0) {
                digits[i]->visible = show;
            }
        }
        if (show) {
            if (lapCount < 10 && digits[4].ptr != 0) {
                digits[4]->visible = 0;
            }
            if (lap < 10 && digits[0].ptr != 0) {
                digits[0]->visible = 0;
            }
        }
    }
}

void LapCounter::reset() {
    lap = -1;
    setLapCount(lapCount);
}

void LapCounter::update() {
    if (created) {
        s32 n = lapCount;
        s32 shownLap = n - raceTrack->state->lapsLeft + 1;
        if (shownLap > n) {
            shownLap = n;
        }
        if (shownLap != lap) {
            if (lap < 10 && shownLap >= 10) {
                digits[0]->visible = 1;
            }
            fx32 x = separatorX;
            if (shownLap >= 10) {
                s32 digit = shownLap % 10;
                x -= Unk_020b1de4_width(digit);
                digits[1]->setCell(digit);
                digits[1]->setPos(x, 0xb3000);
                digit = shownLap / 10;
                x -= Unk_020b1de4_width(digit);
                digits[0]->setCell(digit);
                digits[0]->setPos(x, 0xb3000);
            } else {
                x -= Unk_020b1de4_width(shownLap);
                digits[1]->setCell(shownLap % 10);
                digits[1]->setPos(x, 0xb3000);
            }
            lap = shownLap;
        }
    }
}

void LapCounter::setLapCount(u32 lapCount_) {
    if (created) {
        fx32 x = lapCount_ > 9 ? 0x32000 : 0x21000;
        if (lapCount_ >= 10) {
            u32 digit = lapCount_ % 10;
            x -= Unk_020b1de4_width(digit);
            digits[4]->setCell(digit);
            digits[4]->setPos(x, 0xb3000);
            digit = lapCount_ / 10;
            x -= Unk_020b1de4_width(digit);
            digits[3]->setCell(digit);
            digits[3]->setPos(x, 0xb3000);
        } else {
            x -= Unk_020b1de4_width(lapCount_);
            digits[4]->setPos(x, 0xb3000);
            digits[4]->visible = 0;
            digits[3]->setCell(lapCount_);
            digits[3]->setPos(x, 0xb3000);
        }
        x -= 0x6000;
        separatorX = x;
        digits[2]->setCell(0xe);
        digits[2]->setPos(x, 0xb3000);
        if (lap != -1) {
            if (lap >= 10) {
                s32 digit = lap % 10;
                x -= Unk_020b1de4_width(digit);
                digits[1]->setCell(digit);
                digits[1]->setPos(x, 0xb3000);
                digit = lap / 10;
                x -= Unk_020b1de4_width(digit);
                digits[0]->setCell(digit);
                digits[0]->setPos(x, 0xb3000);
            } else {
                x -= Unk_020b1de4_width(lap);
                digits[1]->setCell(lap % 10);
                digits[1]->setPos(x, 0xb3000);
            }
        }
        lapCount = lapCount_;
    }
}
