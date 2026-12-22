// HudTimer (84 bytes): the HUD's time counter (the race clock, the split times, the result screens' and panels'
// times). src/overlay2/ov002_hud_timer.cpp has its functions (HudTimer::*, hudTimer*) and says what it is.
#ifndef OV002_HUD_TIMER_H
#define OV002_HUD_TIMER_H

#include <nitro/types.h>

#include "ref_counted.h"
#include "visual2d_sprite.h"
#include "vec2.h"
#include "timer.h"

struct Layer;

// EVIDENCE: a time shown as eight digit sprites mm:ss:hh (updateDigits), the HUD's race clock (RaceHud::raceClock)
//   and the result screens' times. Was Unk_ov002_0210f04c.
struct HudTimer {
    typedef Visual2dSprite::H H;

    // EVIDENCE: mm:ss:hh, [2] and [5] the separators (createSprites makes eight; updateDigits sets their cells).
    //   Was unk_00.
    RefPtr<Visual2dSprite> digits[8];
    RefPtr<Visual2dSprite> unk_20;  // NOTE: shown, blinked and moved with the digits; nothing here makes it (session 20261217-143328: only the constructor's 0, for all three timers)
    RefPtr<Layer> currentLayer;  // EVIDENCE: the sprites' layer (createSprites, moveToLayer). Was unk_24.
    Timer time;  // EVIDENCE: the time the digits show (updateDigits: minutes, seconds, hundredths). Was unk_28.
    s32 digitCell;  // EVIDENCE: the digits' first cell (15): updateDigits adds the digit to it. Was unk_30.
    s32 separatorCell;  // EVIDENCE: the separators' cell (25): digits[2] and [5] (updateDigits). Was unk_34.
    u8 shown;    // EVIDENCE: setShown stores it. Was unk_38.
    u8 running;  // EVIDENCE: update moves the time on only while set; hudTimerStart/hudTimerStop. Was unk_39.
    // EVIDENCE: frames left until update puts digitCell/separatorCell back to 15/25 (counted down there; set by
    //   hudTimerResetCellsFor); Workbench session 20261217-143328 f13383..: HotSeatRace::restart sets 180 (the 3 s start
    //   countdown), update counts 0xb3, 0xb2, .. down. No code sets other cells, so nothing visible changes. Was unk_3C.
    s32 cellResetFrames;
    // EVIDENCE: while > 0, update counts it down and updateDigits is skipped (update, setTime, hudTimerResetCellsFor);
    //   only ever cleared in this ROM (constructor, hudTimerReset, hudTimerClearBlinkAndHold; session 20261217-143328 shows
    //   only the constructor's 0). Was unk_40.
    s32 redrawHoldFrames;
    s32 blinkFrames;  // EVIDENCE: hudTimerBlink sets it; update toggles the sprites every 10th frame. Was unk_44.
    s32 palette;  // EVIDENCE: updateDigits gives it to every sprite's paletteOffset. Was unk_48.
    // EVIDENCE: updateDigits shows cell 12 (a dash) in every digit while set. It also selects the countdown mode:
    //   hudTimerReset counts down from resetTime while set (else up), hudTimerSetCountDown sets it with
    //   Timer::countingDown (the start countdown; src/hud/countdown_display.cpp shows the 3-2-1 only while it is set)
    //   and hudTimerSetCountUp clears it; setDashes sets it alone for a missing record. Kept as dashes (no single name
    //   covers both uses). Was unk_4C.
    u8 dashes;
    s32 resetTime;  // EVIDENCE: the time hudTimerReset puts back (createSprites' resetTime_). Was unk_50.

    HudTimer();
    ~HudTimer();
    void updateDigits();
    void setTime(s32 seconds);
    void setDashes(int dashes_);
    void update(s32 frames);
    void setShown(u8 show);
    void moveToLayer(const RefPtr<Layer>& layer);
    void removeSprites();
    // dashes_ and resetTime_ are read as bytes from the stack (ldrb); unused is not read. The callers (src/hud/hud_parts.h,
    // src/hud/hot_seat_panel.cpp, src/menus/race_result_screens.cpp, src/hud/network_panel.cpp) still declare them int.
    void createSprites(const FxVec2& pos, int screen, int unused, u8 dashes_, int resetTime_, u8 smallFont);
};

#include "ov002_hud_timer_decls.h"

#endif
