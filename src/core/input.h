// inputDevice: an object defined in src/race/race_state.cpp's .bss, set by InputHolder's constructor and cleared
// by its destructor. Input is its interface (vtable 0x020dd92c: the destructors and 13 pure slots); the class
// src/core/pad_touch_input.cpp defines (PadTouchInput, vtable 0x020dd8e8) implements it with the pad and the touch panel.
#ifndef UNK_020E54C0_H
#define UNK_020E54C0_H

#include <nitro/types.h>

struct Input;

extern "C" Input* inputDevice;

// Vtable 0x020dd970: the destructors only. A class template: as a plain class its destructor's two copies come in
// the other order (src/core/pad_touch_input.cpp has the order).
// REVISIT: the template is only known to give the ROM's order of the destructor copies; check whether the original
// had a template base (other classes deriving from it would show it).
// EVIDENCE: sets inputDevice to the object in its constructor and clears it in its destructor (InputHolder<Input>, vtable 0x020dd970), as the other *Holder templates. Was Unk_020dd970_T.
template <class T>
struct InputHolder {
    InputHolder() { inputDevice = static_cast<T*>(this); }
    virtual ~InputHolder() { inputDevice = 0; }
};

// EVIDENCE: the interface of the game's buttons and touch panel: its one implementation, PadTouchInput, answers each
//   slot from PAD_Read's keys and TP_* samples (src/core/pad_touch_input.cpp); menus, the race and the camera ask it through
//   inputDevice. Was Unk_020e54c0.
//   Its partial views, replaced by it (V3): Was Unk_01fffa74_Keys.
struct Input : InputHolder<Input> {
    // EVIDENCE: PadTouchInput: (keys & arg) != 0, this frame's PAD_Read. Was vf2.
    virtual BOOL isHeld(int mask) = 0;
    // EVIDENCE: PadTouchInput: adds arg to the keys masked out of keys until they are released. Was vf3.
    virtual void ignoreUntilReleased(int mask) = 0;
    // EVIDENCE: PadTouchInput: down this frame and up the last. Was vf4.
    virtual BOOL isPressed(int mask) = 0;
    // EVIDENCE: PadTouchInput: up this frame and down the last. Was vf5.
    virtual BOOL isReleased(int mask) = 0;
    // EVIDENCE: PadTouchInput: the last frame's keys. Was vf6.
    virtual u16 getPreviousKeys() = 0;
    // EVIDENCE: PadTouchInput: this frame's keys. Was vf7.
    virtual u16 getKeys() = 0;
    // EVIDENCE: PadTouchInput: mode 2 starts TP_RequestAutoSamplingStart with autoSampleCount_ samples a frame, other modes stop it.
    //   Was vf8.
    virtual void setTouchMode(int touchMode_, int autoSampleCount_) = 0;
    // EVIDENCE: PadTouchInput: a valid touch was sampled this frame. Was vf9.
    virtual u8 isTouching() = 0;
    // EVIDENCE: PadTouchInput: the calibrated point touchPointIndex of this frame (-1, -1 with no sampling). Was vf10.
    virtual void getTouchPoint(int touchPointIndex, s32* x, s32* y) = 0;
    // EVIDENCE: PadTouchInput: the number of calibrated points of this frame. Was vf11.
    virtual s32 getTouchPointCount() = 0;
    // EVIDENCE: PadTouchInput: touching now and not the last frame. Was vf12.
    virtual BOOL isTouchStarted() = 0;
    // EVIDENCE: PadTouchInput: not touching now and touching the last frame. Was vf13.
    virtual BOOL isTouchEnded() = 0;
    // EVIDENCE: PadTouchInput: reads PAD_Read (0 when folded, PAD_DetectFold) and the touch panel once a frame;
    //   NitroMain calls it every frame. Was vf14.
    virtual void update() = 0;
};

#endif
