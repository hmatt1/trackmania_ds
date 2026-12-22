// 0x020cdb94..0x020cde64 (.text), 0x020e4c68..0x020e4c9c (.data): one translation unit, Thumb code.
//
// CountdownDisplay: one sprite (Visual2dSprite) of the cell "HUD/cell/HUD_Small", only used by overlay 2's code.
// create makes it and adds it to the first layer (application's), destroy takes it out and lets go
// of it. update sets its frame (10 to 13) from the race clock's time (raceHud->raceTime, 0x150) when the
// clock's byte at 0x174 is set. The functions come out in the reverse of their order here.
// Names are placeholders except where the code shows what a thing is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "menus/ui_nodes.h"
#include "graphics_manager.h"
#include "overlay2/ov002_race_hud.h"

extern "C" {
// EVIDENCE: "HUD/cell/HUD_Small", CountdownDisplay::create's cell. Was data_020e4c68.
const char* countdownCellName = "HUD/cell/HUD_Small";
// EVIDENCE: "HUD/cell/HUD_UI_palette", CountdownDisplay::create's palette. Was data_020e4c6c.
const char* countdownPaletteName = "HUD/cell/HUD_UI_palette";
}

// NOTE: what raceHud has at 0x128 (its unk_128) is its race clock, a HudTimer (RaceHud::raceClock in
// src/overlay2/ov002_race_hud.cpp; the class in src/overlay2/ov002_hud_timer.cpp): 0x28 is its time (Timer::seconds),
// 0x4c its dashes flag. The code takes its address once and reads these two fields.
// REVISIT: a view only because the whole HudTimer is not in a header (src/hud/hud_parts.h keeps it as bytes).
struct HudTimerView {
    u8 unk_00[0x28];
    s32 seconds;  // Was unk_28. the race clock's time (Timer::seconds)
    u8 unk_2C[0x20];
    // HudTimer::dashes: set by hudTimerSetCountDown during the start countdown (and by setDashes for a missing record);
    //   update shows the 3-2-1 only while it is set. Was unk_4C.
    u8 dashesFlag;
};

// EVIDENCE: the start countdown: update shows frame 12, 11, 10 while the race clock (raceHud->raceClock, counting
//   down from 3.0 after raceHudRestart(.., 1)) is above 2.0, 1.0, 0, then frame 13 at 0 for 60 frames;
//   RaceHud::countdown (raceHudRestart shows it when counting down). Was Unk_020cde4c.
struct CountdownDisplay {
    typedef NameId<SpriteNames> H;

    u8 visible;     // EVIDENCE: what func_set gives the sprite's visibility. Was unk_00.
    u8 created;     // the sprite is made. EVIDENCE: set at the end of create. Was unk_01.
    u8 shown;       // EVIDENCE: setShown's value; update does nothing while clear. Was unk_02.
    RefPtr<Visual2dSprite> sprite;  // EVIDENCE: the one sprite create makes. Was unk_04.
    s32 step;       // EVIDENCE: 3, 2, 1, 0 as the clock passes 2.0, 1.0, 0 (update); -1 for none. Was unk_08.
    s32 goFrames;   // EVIDENCE: 60 frames the last frame (13) stays after step 0. Was unk_0C.

    CountdownDisplay();
    ~CountdownDisplay();
    void create(BOOL screen);    // EVIDENCE: RaceHud::load. Was func_020cdd24.
    void destroy();         // EVIDENCE: RaceHud::unload. Was func_020cdc9c.
    void reset();           // empty; raceHudReset. Was func_020cdc98.
    void update(s32 frames);     // EVIDENCE: raceHudUpdate while countdownShown. Was func_020cdbac.
    void setShown(u8 shown_);    // EVIDENCE: raceHudShowTop / raceHudHideTop / raceHudRestart. Was func_020cdb94.

    // REVISIT: a helper for the two places that set visible and the sprite's visible together; its real form is not
    // known.
    void func_set(u8 visible_) {
        if (created != 0) {
            visible = visible_;
            sprite->visible = visible_;
        }
    }
};

CountdownDisplay::CountdownDisplay() : visible(0), created(0), shown(1), step(-1), goFrames(60) {}

CountdownDisplay::~CountdownDisplay() {}

void CountdownDisplay::create(BOOL screen) {
    H cell(countdownCellName);
    H palette(countdownPaletteName);
    RefPtr<Layer> layer = application->getLayer(0);
    // REVISIT: a switch gives the ROM's order of the two values (0 first); screen ? 1 : 0 and every if/else put 1 first.
    int flag;
    switch (screen) {
    case 0:
        flag = 0;
        break;
    default:
        flag = 1;
        break;
    }
    sprite = new (spritePool) Visual2dSprite(cell, palette, flag, 50, 10);
    sprite->setPos(0x80000, 0x4b000);
    sprite->visible = 0;
    layer->addVisual(sprite.ptr);
    created = 1;
}

void CountdownDisplay::destroy() {
    RefPtr<Layer> layer = application->getLayer(0);
    layer->removeVisual(sprite.ptr);
    sprite = (Visual2dSprite*)0;
}

void CountdownDisplay::reset() {}

void CountdownDisplay::update(s32 frames) {
    if (shown == 0) {
        return;
    }
    if (step == 0) {
        goFrames -= frames;
        if (goFrames <= 0) {
            step = -1;
            func_set(0);
        }
    }
    HudTimerView* q = (HudTimerView*)raceHud->unk_128;
    if (q->dashesFlag == 0) {
        return;
    }
    func_set(1);
    s32 v = q->seconds;
    if (v > 0x2000) {
        step = 3;
        sprite->setCell(12);
        return;
    }
    if (v > 0x1000) {
        step = 2;
        sprite->setCell(11);
        return;
    }
    if (v > 0) {
        step = 1;
        sprite->setCell(10);
        return;
    }
    if (v == 0) {
        step = 0;
        goFrames = 60;
        sprite->setCell(13);
    }
}

void CountdownDisplay::setShown(u8 shown_) {
    shown = shown_;
    if (shown_ == 0) {
        func_set(0);
    }
}

