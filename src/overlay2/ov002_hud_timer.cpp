// Overlay 2, 0x0210e5cc..0x0210f0e8 (.text), 0x0212d210..0x0212d254 (.data): one translation unit, ARM code (the
// counter's small functions, after nitro/code32.h) then Thumb code (the functions before it).
//
// HudTimer: the HUD's time counter (84 bytes; src/hud/hud_parts.h, src/hud/hot_seat_panel.cpp, src/hud/network_panel.cpp
// and the hot seat race hold them). digits are its eight digit sprites (minutes, ':', seconds, ':', hundredths; font
// "Fonts/Cell/Font40" or "Fonts/Cell/Font28", palette "HUD/cell/HUD_UI_palette"), put in currentLayer by
// createSprites. time is the time (counting down when its countingDown is set); dashes set shows dashes instead (and
// marks the start countdown, see dashes).
// update runs it a frame: the time, the highlight (cellResetFrames frames of digitCell/separatorCell other than 15/25) and the
// blinking (blinkFrames frames, every 10th toggles the sprites). The functions come in the reverse of their order here.
// Names are placeholders except where the code shows what a thing is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>
#include <nitro/fx/fx_const.h>

// The object has no -1 temporaries of add (src/resources/name_table.h).
#define UNK_020069B8_NO_FUNC_02044DB4

#include "application.h"
#include "graphics_manager.h"
#include "visual2d_sprite.h"
#include "vec2.h"
#include "timer.h"

// ---- what the unit uses from elsewhere (dsd's names) ----

// ---- the unit ----

#include "ov002_hud_timer.h"

extern "C" {
void hudTimerStop(HudTimer* self);
void hudTimerStart(HudTimer* self);
void hudTimerSetCountDown(HudTimer* self);
void hudTimerSetCountUp(HudTimer* self);
void hudTimerClearBlinkAndHold(HudTimer* self);
void hudTimerBlink(HudTimer* self, int blinkFrames);
void hudTimerResetCells(HudTimer* self);
void hudTimerResetCellsFor(HudTimer* self, int cellResetFrames);
FxVec2 hudTimerGetSize(int small);
void hudTimerReset(HudTimer* self);
}

// EVIDENCE: "Fonts/Cell/Font28": HudTimer's small digit font (createSprites with smallFont set). Was data_ov002_0212d214.
static const char* hudTimerFont28 = "Fonts/Cell/Font28";
// EVIDENCE: "Fonts/Cell/Font40": HudTimer's large digit font (createSprites). Was data_ov002_0212d210.
static const char* hudTimerFont40 = "Fonts/Cell/Font40";

HudTimer::HudTimer() {
    time.seconds = 0;
    time.countingDown = 0;
    digitCell = 15;
    separatorCell = 25;
    shown = 0;
    running = 0;
    cellResetFrames = 0;
    redrawHoldFrames = 0;
    blinkFrames = 0;
    palette = 0;
    dashes = 0;
    resetTime = 0;
    graphicsManager->loadSprite(H(hudTimerFont28));
    graphicsManager->loadSprite(H(hudTimerFont40));
}

HudTimer::~HudTimer() {
    if (currentLayer) {
        moveToLayer(RefPtr<Layer>((Layer*)0));
    }
}

// EVIDENCE: makes the eight digit sprites (font "Fonts/Cell/Font40" or "Font28") at pos in layer 0.
//   Was func_0210ed60.
void HudTimer::createSprites(const FxVec2& pos, int screen, int unused, u8 dashes_, int resetTime_, u8 smallFont) {
    int flag;
    if (screen) {
        flag = 1;
    } else {
        flag = 0;
    }
    RefPtr<Layer> layer = application->getLayer(0);
    fx32 x = pos.x;
    fx32 y = pos.y;
    H pal("HUD/cell/HUD_UI_palette");
    H font;
    if (smallFont) {
        font.assign(hudTimerFont28);
    } else {
        font.assign(hudTimerFont40);
    }
    for (int i = 0; i < 8; i++) {
        RefPtr<Visual2dSprite> sprite = new (spritePool) Visual2dSprite();
        digits[i] = sprite;
        sprite->setCellsName(font);
        sprite->setCharsName(font);
        sprite->setPaletteName(pal);
        sprite->setPos(x, y);
        sprite->screen = flag;
        if (i == 2 || i == 5) {
            sprite->setCell(separatorCell);
            if (smallFont) {
                x += 0x5000;
            } else {
                x += 0x8000;
            }
        } else {
            sprite->setCell(digitCell);
            if (smallFont) {
                x += 0xa000;
            } else {
                x += 0xf000;
            }
        }
        sprite->visible = 1;
        if (layer) {
            layer->addVisual(sprite);
        }
    }
    currentLayer = layer;
    shown = 1;
    running = 0;
    dashes = dashes_;
    resetTime = resetTime_;
}

// EVIDENCE: takes the digit sprites out of their layer and drops them. Was func_0210ec5c.
void HudTimer::removeSprites() {
    for (int i = 0; i < 8; i++) {
        if (digits[i]) {
            if (currentLayer) {
                currentLayer->removeVisual(digits[i]);
            }
            digits[i] = (Visual2dSprite*)0;
        }
    }
    if (unk_20) {
        if (currentLayer) {
            currentLayer->removeVisual(unk_20);
        }
    }
    unk_20 = (Visual2dSprite*)0;
    currentLayer = (Layer*)0;
    shown = 0;
    running = 0;
}

// EVIDENCE: moves the digit sprites (and the backing) from the layer they are on to layer (removeVisual/addVisual);
//   the destructor passes none. Was func_0210ebb4.
void HudTimer::moveToLayer(const RefPtr<Layer>& layer) {
    if (currentLayer.ptr != layer.ptr) {
        if (currentLayer) {
            for (int i = 0; i < 8; i++) {
                if (digits[i]) {
                    currentLayer->removeVisual(digits[i]);
                }
            }
            if (unk_20) {
                currentLayer->removeVisual(unk_20);
            }
        }
        currentLayer = layer;
        if (currentLayer) {
            for (int i = 0; i < 8; i++) {
                if (digits[i]) {
                    currentLayer->addVisual(digits[i]);
                }
            }
            if (unk_20) {
                currentLayer->addVisual(unk_20);
            }
        }
    }
}

// EVIDENCE: back to the cells 15/25, shown, stopped, no highlight or blinking, the time back to resetTime.
//   Was func_ov002_0210eb60.
void hudTimerReset(HudTimer* self) {
    self->digitCell = 15;
    self->separatorCell = 25;
    self->shown = 1;
    self->running = 0;
    self->cellResetFrames = 0;
    self->redrawHoldFrames = 0;
    self->blinkFrames = 0;
    if (self->dashes) {
        self->time.countDown(self->resetTime);
    } else {
        self->time.countUp();
        self->time.seconds = self->resetTime;
    }
    if (self->digits[0]) {
        self->updateDigits();
    }
}

// EVIDENCE: shows or hides every sprite and keeps the flag in shown. Was func_0210eb34.
void HudTimer::setShown(u8 show) {
    for (int i = 0; i < 8; i++) {
        if (digits[i]) {
            digits[i]->visible = show;
        }
    }
    if (unk_20) {
        unk_20->visible = show;
    }
    shown = show;
}

// EVIDENCE: the counter's width and height: (70, 12) small, else (106, 18); TargetPanel and the race HUD centre it
//   with x = 128 - size.x / 2. Was func_ov002_0210eb0c.
FxVec2 hudTimerGetSize(int small) {
    if (small) {
        return FxVec2(0x46000, 0xc000);
    }
    return FxVec2(0x6a000, 0x12000);
}

#include <nitro/code32.h>

// EVIDENCE: a step of `frames` frames: moves the time on while running, counts the highlight and blinking down, redraws.
//   Was func_0210e9ac.
void HudTimer::update(s32 frames) {
    if (running) {
        time.advanceFrames(frames);
    }
    if (cellResetFrames > 0) {
        cellResetFrames--;
        if (cellResetFrames == 0) {
            digitCell = 15;
            separatorCell = 25;
        }
    }
    if (redrawHoldFrames > 0) {
        redrawHoldFrames--;
    }
    if (blinkFrames != 0) {
        blinkFrames--;
        if (blinkFrames == 0) {
            setShown(shown);
        } else if (shown && blinkFrames % 10 == 0) {
            for (int i = 0; i < 8; i++) {
                if (digits[i]) {
                    digits[i]->visible = !digits[i]->visible;
                }
            }
            if (unk_20) {
                unk_20->visible = !unk_20->visible;
            }
        }
    }
    if (digits[0] && redrawHoldFrames == 0) {
        updateDigits();
    }
}

// EVIDENCE: puts the cells back to 15/25 (digitCell/separatorCell), stores the frame count it is given in cellResetFrames (update puts them back
//   to 15/25 again when it runs out) and redraws unless redrawHoldFrames; HotSeatRace::restart passes 180,
//   HotSeatPanel::showRanking 0 on the selected player's row (a highlight is likely meant, but the cells set here are
//   the normal ones). Was func_ov002_0210e974.
void hudTimerResetCellsFor(HudTimer* self, int cellResetFrames) {
    self->cellResetFrames = cellResetFrames;
    self->digitCell = 15;
    self->separatorCell = 25;
    if (self->redrawHoldFrames == 0) {
        self->updateDigits();
    }
}

// EVIDENCE: the same with cellResetFrames 0: the cells back to 15/25 and a redraw unless redrawHoldFrames;
//   HotSeatPanel::showRanking calls it on every row first. Was func_ov002_0210e938.
void hudTimerResetCells(HudTimer* self) {
    self->cellResetFrames = 0;
    self->digitCell = 15;
    self->separatorCell = 25;
    if (self->redrawHoldFrames == 0) {
        self->updateDigits();
    }
}

// EVIDENCE: sets blinkFrames (raceHudOnFinish blinks the clock 1000 frames). Was func_ov002_0210e930.
void hudTimerBlink(HudTimer* self, int blinkFrames) {
    self->blinkFrames = blinkFrames;
}

// EVIDENCE: stops it and shows dashes when dashes_ (a missing record, src/overlay2/ov002_race_hud.cpp). Was func_0210e918.
void HudTimer::setDashes(int dashes_) {
    running = 0;
    dashes = dashes_;
    updateDigits();
}

// EVIDENCE: clears blinkFrames and redrawHoldFrames (which holds updateDigits off while counting down), nothing else
//   (the sprites keep their visibility); NetworkRace calls it on the race clock when a round restarts. Was
//   func_ov002_0210e908.
void hudTimerClearBlinkAndHold(HudTimer* self) {
    self->blinkFrames = 0;
    self->redrawHoldFrames = 0;
}

// EVIDENCE: stores the time and redraws. Was func_0210e8e0.
void HudTimer::setTime(s32 seconds) {
    time.seconds = seconds;
    if (redrawHoldFrames == 0) {
        updateDigits();
    }
}

// EVIDENCE: keeps the time, counts it up (Timer::countUp), no dashes. Was func_ov002_0210e8c4.
void hudTimerSetCountUp(HudTimer* self) {
    fx32 seconds = self->time.seconds;
    self->time.countUp();
    self->time.seconds = seconds;
    self->dashes = 0;
}

// EVIDENCE: keeps the time, counts it down (unk_04 = 1), shows dashes; raceHudRestart uses it for the start
//   countdown. Was func_ov002_0210e8ac.
void hudTimerSetCountDown(HudTimer* self) {
    fx32 seconds = self->time.seconds;
    // REVISIT: volatile keeps the store of the value just read (the ROM has it).
    *(volatile fx32*)&self->time.seconds = seconds;
    self->time.countingDown = 1;
    self->dashes = 1;
}

// EVIDENCE: running = 1. Was func_ov002_0210e8a0.
void hudTimerStart(HudTimer* self) {
    self->running = 1;
}

// EVIDENCE: running = 0 (raceHudOnFinish stops the race clock). Was func_ov002_0210e894.
void hudTimerStop(HudTimer* self) {
    self->running = 0;
}

// EVIDENCE: sets the eight sprites' cells from the time (or dashes). Was func_0210e5cc.
void HudTimer::updateDigits() {
    if (dashes) {
        digits[0]->setCell(12);
        digits[1]->setCell(12);
        digits[2]->setCell(25);
        digits[3]->setCell(12);
        digits[4]->setCell(12);
        digits[5]->setCell(25);
        digits[6]->setCell(12);
        digits[7]->setCell(12);
    } else {
        fx32 time_ = this->time.seconds;
        if (time_ < 0) {
            time_ = 0;
        } else if (time_ >= 0x176ffd7) {
            time_ = 0x176ffd7;
        }
        s32 seconds = time_ >> FX32_SHIFT;
        time_ -= seconds << FX32_SHIFT;
        s32 minutes = seconds / 60;
        seconds -= minutes * 60;
        s32 hundredths = FX_Mul(time_, FX32_CONST(100)) >> FX32_SHIFT;
        digits[0]->setCell(digitCell + (minutes / 10 >= 10 ? 9 : minutes / 10));
        digits[1]->setCell(digitCell + minutes % 10);
        digits[2]->setCell(separatorCell);
        digits[3]->setCell(digitCell + seconds / 10);
        digits[4]->setCell(digitCell + seconds % 10);
        digits[5]->setCell(separatorCell);
        digits[6]->setCell(digitCell + hundredths / 10);
        digits[7]->setCell(digitCell + hundredths % 10);
    }
    for (int i = 0; i < 8; i++) {
        digits[i]->paletteOffset = palette;
    }
}
