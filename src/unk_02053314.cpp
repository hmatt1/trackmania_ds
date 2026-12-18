// 0x02053314..0x0205383c (.text), 0x020dd8e8..0x020dd980 (.data), DTCM 0x027e0504 (.bss, since 2026-12-10,
// docs/2026-12-10_dtcm_notes.md): one translation unit, Thumb.
//
// PadTouchInput implements Input (src/unk_020e54c0.h; NitroMain makes it, 0x020030ee, and calls
// initTouchPanel): the buttons from PAD_Read (keys this frame, prevKeys the last, ignoredKeys buttons held back until
// released) and the touch panel, sampled once a frame (mode 1) or automatically (mode 2: autoSampleCount samples a frame into
// autoSamples, the calibrated points of this frame into touchPoints, touchPointCount of them). The object's functions come in the
// reverse of their order here, then the copies of the base classes' destructors.
#include <nitro.h>

#include "unk_020e54c0.h"

// EVIDENCE: implements Input with PAD_Read/PAD_DetectFold and the TP_* touch-panel calls (TP_Init,
//   TP_RequestCalibratedSampling, TP_RequestAutoSamplingStart). Was Unk_02053780.
struct PadTouchInput : Input {
    u16 keys;  // EVIDENCE: PAD_Read this frame (vf7 getKeys). Was unk_04.
    u16 prevKeys;  // EVIDENCE: keys of the last frame (getPreviousKeys). Was unk_06.
    u16 ignoredKeys;  // EVIDENCE: keys masked out until released (ignoreUntilReleased). Was unk_08.
    s32 touchMode;  // EVIDENCE: 0 none, 1 one sample a frame, 2 auto sampling (setTouchMode). Was unk_0C.
    TPData* autoSamples;  // EVIDENCE: TP_RequestAutoSamplingStart's buffer. Was unk_10.
    s32 autoSampleCount;  // EVIDENCE: samples a frame. Was unk_14.
    TPData* touchPoints;  // EVIDENCE: TP_GetCalibratedPoint's results. Was unk_18.
    s32 touchPointCount;  // EVIDENCE: the number of them (getTouchPointCount). Was unk_1C.
    u8 touching;  // EVIDENCE: a valid touch this frame (isTouching). Was unk_20.
    u8 wasTouching;  // EVIDENCE: touching of the last frame. Was unk_21.
    u32 touchX;  // EVIDENCE: the mode-1 sample's x. Was unk_24.
    u32 touchY;  // EVIDENCE: its y. Was unk_28.

    PadTouchInput();
    virtual ~PadTouchInput();
    virtual BOOL isHeld(int mask);
    virtual void ignoreUntilReleased(int mask);
    virtual BOOL isPressed(int mask);
    virtual BOOL isReleased(int mask);
    virtual u16 getPreviousKeys();
    virtual u16 getKeys();
    virtual void setTouchMode(int touchMode_, int autoSampleCount_);
    virtual u8 isTouching();
    virtual void getTouchPoint(int touchPointIndex, s32* x, s32* y);
    virtual s32 getTouchPointCount();
    virtual BOOL isTouchStarted();
    virtual BOOL isTouchEnded();
    virtual void update();
    BOOL initTouchPanel();
};

// The PadTouchInput NitroMain makes (src/unk_02003000.cpp, 0x0200338c).
// REVISIT: that this object defines it is read from the DTCM order, not shown: it stands between
// unk_02046e5c's .dtcm.bss (not that object's: its 0x54-byte item sorts last) and unk_02060e30's pool, so any object
// from this one to unk_02060e30.o could hold it; only NitroMain refers to it, and each choice links to the same
// bytes. This object is the one right after unk_02046e5c.o, and NitroMain's other DTCM pointers stand with their
// classes' files too (docs/2026-12-10_dtcm_notes.md); only the original's source or map would decide.
#include <nitro/dtcm_begin.h>
// EVIDENCE: the PadTouchInput NitroMain makes (Unk_027e0504_get) and updates each frame. Was data_027e0504.
PadTouchInput* padTouchInput;
#include <nitro/dtcm_end.h>

PadTouchInput::PadTouchInput()
    : keys(0), prevKeys(0), ignoredKeys(0), touchMode(0), autoSamples(0), autoSampleCount(0), touchPoints(0), touchPointCount(0), touching(0), wasTouching(0),
      touchX(0), touchY(0) {}

PadTouchInput::~PadTouchInput() {
    delete[] autoSamples;
    delete[] touchPoints;
}

// EVIDENCE: TP_Init and TP_SetCalibrateParam from TP_GetUserInfo, after a first PAD_Read. Was func_020536c0.
BOOL PadTouchInput::initTouchPanel() {
    TPCalibrateParam param;
    OS_WaitVBlankIntr();
    keys = PAD_Read();
    MI_CpuClearFast(&param, sizeof(param));
    TP_Init();
    if (TP_GetUserInfo(&param)) {
        TP_SetCalibrateParam(&param);
    }
    return TRUE;
}

void PadTouchInput::update() {
    prevKeys = keys;
    keys = PAD_DetectFold() ? 0 : PAD_Read();
    wasTouching = touching;
    if ((keys & PAD_KEY_UP) && (keys & PAD_KEY_DOWN) && (prevKeys & PAD_KEY_UP) && !(prevKeys & PAD_KEY_DOWN)) {
        keys &= ~PAD_KEY_DOWN;
    }
    if ((keys & PAD_KEY_UP) && (keys & PAD_KEY_DOWN) && !(prevKeys & PAD_KEY_UP) && (prevKeys & PAD_KEY_DOWN)) {
        keys &= ~PAD_KEY_UP;
    }
    if ((keys & PAD_KEY_UP) && (keys & PAD_KEY_DOWN) && !(prevKeys & PAD_KEY_UP) && !(prevKeys & PAD_KEY_DOWN)) {
        keys &= ~(PAD_KEY_UP | PAD_KEY_DOWN);
    }
    if ((keys & PAD_KEY_LEFT) && (keys & PAD_KEY_RIGHT) && (prevKeys & PAD_KEY_LEFT) && !(prevKeys & PAD_KEY_RIGHT)) {
        keys &= ~PAD_KEY_RIGHT;
    }
    if ((keys & PAD_KEY_LEFT) && (keys & PAD_KEY_RIGHT) && !(prevKeys & PAD_KEY_LEFT) && (prevKeys & PAD_KEY_RIGHT)) {
        keys &= ~PAD_KEY_LEFT;
    }
    if ((keys & PAD_KEY_LEFT) && (keys & PAD_KEY_RIGHT) && !(prevKeys & PAD_KEY_LEFT) && !(prevKeys & PAD_KEY_RIGHT)) {
        keys &= ~(PAD_KEY_LEFT | PAD_KEY_RIGHT);
    }
    if (ignoredKeys != 0) {
        for (u32 bit = 1; bit < 0x10000; bit <<= 1) {
            if (ignoredKeys & bit) {
                if (keys & bit) {
                    keys &= ~bit;
                } else {
                    ignoredKeys &= ~bit;
                }
            }
        }
    }
    touchPointCount = 0;
    touching = 0;
    switch (touchMode) {
    case 0:
        break;
    case 1: {
        TPData touch;
        TP_RequestCalibratedSampling(&touch);
        if (touch.touch && touch.validity == 0) {
            touchX = touch.x;
            touchY = touch.y;
            touchPointCount = 1;
            touching = 1;
        }
        break;
    }
    case 2: {
        u16 last = TP_GetLatestIndexInAuto();
        for (int i = 0; i < autoSampleCount; i++) {
            int j = i + (last - autoSampleCount) + 1;
            if (j < 0) {
                j += autoSampleCount + 1;
            }
            TPData* raw = &autoSamples[j];
            if (raw->touch) {
                if (raw->validity == 0) {
                    TP_GetCalibratedPoint(&touchPoints[touchPointCount], raw);
                    touchPointCount++;
                    touching = 1;
                }
            } else {
                touching = 0;
            }
        }
        break;
    }
    }
}

BOOL PadTouchInput::isHeld(int mask) {
    if (keys & mask) {
        return TRUE;
    }
    return FALSE;
}

void PadTouchInput::ignoreUntilReleased(int mask) {
    ignoredKeys |= mask;
}

BOOL PadTouchInput::isPressed(int mask) {
    if (((keys & mask) != 0) & ((prevKeys & mask) == 0)) {
        return TRUE;
    }
    return FALSE;
}

BOOL PadTouchInput::isReleased(int mask) {
    if (!(keys & mask) && (prevKeys & mask)) {
        return TRUE;
    }
    return FALSE;
}

u16 PadTouchInput::getPreviousKeys() {
    return prevKeys;
}

u16 PadTouchInput::getKeys() {
    return keys;
}

void PadTouchInput::setTouchMode(int touchMode_, int autoSampleCount_) {
    if (touchMode_ == 2) {
        if (touchMode == 2) {
            return;
        }
        autoSampleCount = autoSampleCount_;
        delete[] autoSamples;
        delete[] touchPoints;
        autoSamples = new TPData[autoSampleCount + 1];
        touchPoints = new TPData[autoSampleCount];
        if (TP_RequestAutoSamplingStart(0, (u16)autoSampleCount, autoSamples, (u16)(autoSampleCount + 1))) {
            return;
        }
    } else {
        delete[] autoSamples;
        delete[] touchPoints;
        autoSamples = 0;
        touchPoints = 0;
        if (touchMode == 2) {
            TP_RequestAutoSamplingStop();
        }
    }
    touchMode = touchMode_;
}

u8 PadTouchInput::isTouching() {
    return touching;
}

void PadTouchInput::getTouchPoint(int touchPointIndex, s32* x, s32* y) {
    switch (touchMode) {
    case 0:
        *x = -1;
        *y = -1;
        break;
    case 1:
        *x = touchX;
        *y = touchY;
        break;
    case 2:
        if (touchPointIndex < touchPointCount) {
            const TPData& touchPoint = touchPoints[touchPointIndex];
            *x = touchPoint.x;
            *y = touchPoint.y;
        }
        break;
    }
}

BOOL PadTouchInput::isTouchStarted() {
    if (touching && !wasTouching) {
        return TRUE;
    }
    return FALSE;
}

BOOL PadTouchInput::isTouchEnded() {
    if (!touching && wasTouching) {
        return TRUE;
    }
    return FALSE;
}

s32 PadTouchInput::getTouchPointCount() {
    return touchPointCount;
}
