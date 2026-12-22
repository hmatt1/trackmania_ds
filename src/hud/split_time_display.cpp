// 0x020cdfec..0x020ce8c4 (.text), 0x020e4cf4..0x020e4d30 (.data): one translation unit, Thumb code except for the
// four ARM functions at its start (defined last here, between nitro/code32.h and nitro/codereset.h).
//
// SplitTimeDisplay: a time shown with nine sprites (Visual2dSprite) of the cell "HUD/Cell/SplitTimeSprites", only used by
// overlay 2's code. sprites[1], [2] are the minutes' digits, [4], [5] the seconds', [7], [8] the hundredths', [3] and
// [6] the separators and [0] a sign (frames: digit d is digitFrame + d, the separators separatorFrame, the sign
// signFrame, which hides it when 37). redraw shows timeValue (fx32 seconds, from 0 to 0x176ffd7) so. createSprites
// makes the sprites at a position and adds them to the first layer (application's), setLayer moves them to another
// layer, removeSprites takes them out and lets go of them.
// Names are placeholders except where the code shows what a thing is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "menus/ui_nodes.h"
#include "graphics_manager.h"

// The cells: splitTimeCellName has the sprites, splitTimePaletteName the palette.
// REVISIT: the names are one object, defined after the two pointers, for the ROM's order in .data (the two pointers,
// the sprites' name, the palette's, with no padding between the names): as string literals the names come in the
// order the pointers are defined, and the ROM has them the other way round.
// EVIDENCE: splitTimeCellNames: the split time's cell and palette names ("HUD/Cell/SplitTimeSprites", "HUD/Cell/HUD_UI_palette"). Was Unk_020e4cfc.
struct SplitTimeCellNames {
    char cellName[26];  // EVIDENCE: the split time's cell/sprite name ("HUD/Cell/SplitTimeSprites"). Was unk_00.
    char paletteName[24];  // EVIDENCE: the split time's palette name ("HUD/Cell/HUD_UI_palette"). Was unk_1A.
};
extern "C" {
extern SplitTimeCellNames splitTimeCellNames;
// EVIDENCE: points to splitTimeCellNames' "HUD/Cell/HUD_UI_palette"; SplitTimeDisplay's palette. Was data_020e4cf4.
const char* splitTimePaletteName = splitTimeCellNames.paletteName;
// EVIDENCE: points to splitTimeCellNames' "HUD/Cell/SplitTimeSprites"; SplitTimeDisplay's cell. Was data_020e4cf8.
const char* splitTimeCellName = splitTimeCellNames.cellName;
// EVIDENCE: the two names splitTimeCellName and splitTimePaletteName point into. Was data_020e4cfc.
SplitTimeCellNames splitTimeCellNames = {"HUD/Cell/SplitTimeSprites", "HUD/Cell/HUD_UI_palette"};
}

// EVIDENCE: the split times: RaceHud's splitTime and splitDiff (raceHudShowSplitGhost / raceHudShowSplitHotSeat set
//   the race clock at a checkpoint in one and the difference to the ghost's time in the other), "mm'ss"hh" from the
//   "HUD/Cell/SplitTimeSprites" cells. Was Unk_020ce7e4.
struct SplitTimeDisplay {
    typedef NameId<SpriteNames> H;

    RefPtr<Visual2dSprite> sprites[9];  // EVIDENCE: the sign, digits and separators (see above). Was unk_00.
    RefPtr<Visual> unk_24;
    RefPtr<Layer> currentLayer;  // the layer the sprites are in. EVIDENCE: set by createSprites / setLayer. Was unk_28.
    fx32 timeValue;      // the time shown. EVIDENCE: setTime; redraw draws it. Was unk_2C.
    u8 countingDown;  // EVIDENCE: with timeValue the layout of HudTimer's Timer (seconds, countingDown); reset sets it 1 when countDownOnReset, else 0 (as Timer::countDown/countUp). Not read in this unit. Was unk_30.
    s32 digitFrame;      // the digits' first frame. EVIDENCE: redraw adds the digit to it. Was unk_34.
    s32 separatorFrame;  // the separators' frame. EVIDENCE: sprites [3] and [6] (redraw). Was unk_38.
    s32 signFrame;       // the sign's frame (37: hidden). EVIDENCE: sprite [0] (redraw). Was unk_3C.
    u8 shown;            // EVIDENCE: setShown's value. Was unk_40.
    u8 unk_41;
    s32 unk_44;  // when not 0, setting the time or the frames does not redraw
    s32 unk_48;
    s32 palette;         // EVIDENCE: redraw gives it to every sprite's paletteOffset. Was unk_4C.
    u8 countDownOnReset;  // EVIDENCE: createSprites' countDown_; reset sets countingDown from it (HudTimer::dashes' place, but nothing here draws dashes). Was unk_50.
    s32 resetTime;       // EVIDENCE: the time reset puts back (createSprites' last argument). Was unk_54.

    SplitTimeDisplay();
    ~SplitTimeDisplay();
    void createSprites(const FxVec2& pos, int screen, int unused, u8 countDown_, int resetTime_, u8 unused2);  // EVIDENCE: makes the nine sprites at
                                                                               //   pos (RaceHud::load). Was func_020ce538.
                                                                               //   unused and unused2 (HudTimer's smallFont) are not read.
    void removeSprites();       // EVIDENCE: takes them out of currentLayer (RaceHud::unload). Was func_020ce434.
    void setLayer(const RefPtr<Layer>& layer);  // EVIDENCE: moves the sprites to layer. Was func_020ce38c.
    void reset();               // EVIDENCE: the first frames back, timeValue = resetTime (raceHudReset). Was func_020ce338.
    void setShown(u8 shown_);        // EVIDENCE: shows or hides the sprites. Was func_020ce2fc.
    static void getSize(FxVec2* pos);  // EVIDENCE: (80, 11); RaceHud::load centres the two with its x. Was func_020ce2e8.
    void setAhead();            // EVIDENCE: frames 0.., 10, 12; raceHudShowSplit* use it when the time is not
                                //   behind the ghost's (difference <= 0). Was func_020ce2ac.
                                //   Workbench session 20261217-124502 (StadiumA1 against the bronze target ghost):
                                //   ran once from raceHudShowSplitGhost at the checkpoint, f11455; the difference
                                //   was drawn in cyan with a minus sign ("-00:01:74", shot sa6 at f11541).
    void setBehind();           // EVIDENCE: frames 13.., 23, 24; used when the difference is > 0. Was func_020ce270.
                                //   Workbench session 20261123-000950: ran from raceHudShowSplitGhost at both
                                //   checkpoints and the finish (f5560, f5781, f6010) of a race against a ghost.
                                //   Sessions 20261217-124638 (f8030) and -124749 (3 calls, f8030..8676, the finish
                                //   at f8676) against the gold target: also from raceHudShowSplitGhost; recording
                                //   R1 saw the difference in red with a plus sign.
    void setTime(fx32 timeValue_);       // EVIDENCE: sets timeValue and redraws. Was func_020ce248.
    void redraw();              // EVIDENCE: sets the nine sprites' frames from timeValue. Was func_020cdfec.
};

SplitTimeDisplay::SplitTimeDisplay()
    : unk_24((Visual*)0), timeValue(0), countingDown(0), digitFrame(26), separatorFrame(36), signFrame(37), shown(0), unk_41(0), unk_44(0),
      unk_48(0), palette(0), countDownOnReset(0), resetTime(0) {
    {
        H h(splitTimeCellName);
        graphicsManager->loadSprite(h);
    }
    for (int i = 0; i < 9; i++) {
        sprites[i] = (Visual2dSprite*)0;
    }
}

SplitTimeDisplay::~SplitTimeDisplay() {
    if (currentLayer.ptr != 0) {
        setLayer(RefPtr<Layer>((Layer*)0));
    }
}

void SplitTimeDisplay::createSprites(const FxVec2& pos, int screen, int unused, u8 countDown_, int resetTime_, u8 unused2) {
    int flag = screen ? 1 : 0;
    RefPtr<Layer> layer = application->getLayer(0);
    fx32 x = pos.x;
    fx32 y = pos.y;
    H palette_(splitTimePaletteName);
    H cell(splitTimeCellName);
    for (int i = 0; i < 9; i++) {
        RefPtr<Visual2dSprite> sprite = new (spritePool) Visual2dSprite();
        sprites[i] = sprite;
        sprite->setCellsName(cell);
        sprite->setCharsName(cell);
        sprite->setPaletteName(palette_);
        sprite->setPos(x, y);
        sprite->screen = flag;
        if (i == 3 || i == 6) {
            sprite->setCell(separatorFrame);
            x += 0x5000;
        } else {
            sprite->setCell(digitFrame);
            x += 0xa000;
        }
        sprite->visible = 1;
        if (layer.ptr != 0) {
            layer->addVisual(sprite.ptr);
        }
    }
    currentLayer = layer;
    shown = 1;
    unk_41 = 0;
    countDownOnReset = countDown_;
    resetTime = resetTime_;
}

void SplitTimeDisplay::removeSprites() {
    for (int i = 0; i < 9; i++) {
        if (sprites[i].ptr != 0) {
            if (currentLayer.ptr != 0) {
                currentLayer->removeVisual(sprites[i].ptr);
            }
            sprites[i] = (Visual2dSprite*)0;
        }
    }
    if (unk_24.ptr != 0 && currentLayer.ptr != 0) {
        currentLayer->removeVisual(unk_24.ptr);
    }
    unk_24 = (Visual*)0;
    currentLayer = (Layer*)0;
    shown = 0;
    unk_41 = 0;
}

void SplitTimeDisplay::setLayer(const RefPtr<Layer>& layer) {
    if (currentLayer.ptr == layer.ptr) {
        return;
    }
    if (currentLayer.ptr != 0) {
        for (int i = 0; i < 9; i++) {
            if (sprites[i].ptr != 0) {
                currentLayer->removeVisual(sprites[i].ptr);
            }
        }
        if (unk_24.ptr != 0) {
            currentLayer->removeVisual(unk_24.ptr);
        }
    }
    currentLayer = layer;
    if (currentLayer.ptr != 0) {
        for (int i = 0; i < 9; i++) {
            if (sprites[i].ptr != 0) {
                currentLayer->addVisual(sprites[i].ptr);
            }
        }
        if (unk_24.ptr != 0) {
            currentLayer->addVisual(unk_24.ptr);
        }
    }
}

void SplitTimeDisplay::reset() {
    digitFrame = 26;
    separatorFrame = 36;
    signFrame = 37;
    shown = 1;
    unk_41 = 0;
    unk_44 = 0;
    unk_48 = 0;
    if (countDownOnReset) {
        timeValue = resetTime;
        countingDown = 1;
    } else {
        timeValue = 0;
        countingDown = 0;
        timeValue = resetTime;
    }
    if (sprites[0].ptr != 0) {
        redraw();
    }
}

void SplitTimeDisplay::setShown(u8 shown_) {
    if (shown_ == 0 || unk_48 == 0) {
        for (int i = 0; i < 9; i++) {
            if (sprites[i].ptr != 0 && (i != 0 || signFrame != 37)) {
                sprites[i]->visible = shown_;
            }
        }
    }
    if (unk_24.ptr != 0) {
        unk_24->visible = shown_;
    }
    shown = shown_;
}

void SplitTimeDisplay::getSize(FxVec2* pos) {
    pos->x = 0x50000;
    pos->y = 0xb000;
}

#include <nitro/code32.h>

void SplitTimeDisplay::setAhead() {
    digitFrame = 0;
    separatorFrame = 10;
    signFrame = 12;
    if (unk_44 == 0) {
        redraw();
    }
}

void SplitTimeDisplay::setBehind() {
    digitFrame = 13;
    separatorFrame = 23;
    signFrame = 24;
    if (unk_44 == 0) {
        redraw();
    }
}

void SplitTimeDisplay::setTime(fx32 timeValue_) {
    timeValue = timeValue_;
    if (unk_44 == 0) {
        redraw();
    }
}

void SplitTimeDisplay::redraw() {
    fx32 time = timeValue;
    if (time < 0) {
        time = 0;
    } else if (time >= 0x176ffd7) {
        time = 0x176ffd7;
    }
    s32 seconds = time >> FX32_SHIFT;
    time -= seconds << FX32_SHIFT;
    s32 minutes = seconds / 60;
    seconds -= minutes * 60;
    s32 hundredths = FX_Mul(time, FX32_CONST(100)) >> FX32_SHIFT;
    sprites[0]->setCell(signFrame);
    sprites[1]->setCell(digitFrame + (minutes / 10 >= 10 ? 9 : minutes / 10));
    sprites[2]->setCell(digitFrame + minutes % 10);
    sprites[3]->setCell(separatorFrame);
    sprites[4]->setCell(digitFrame + seconds / 10);
    sprites[5]->setCell(digitFrame + seconds % 10);
    sprites[6]->setCell(separatorFrame);
    sprites[7]->setCell(digitFrame + hundredths / 10);
    sprites[8]->setCell(digitFrame + hundredths % 10);
    for (int i = 0; i < 9; i++) {
        sprites[i]->paletteOffset = palette;
    }
    if (sprites[0].ptr != 0) {
        sprites[0]->visible = (shown && signFrame != 37) ? 1 : 0;
    }
}

#include <nitro/codereset.h>

