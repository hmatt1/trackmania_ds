// 0x020ac838..0x020aca90 (.text), 0x020e2b7c..0x020e2bb4 (.data, the vtable): one translation unit, ARM.
//
// PullBackCamera, the camera of kind 4 (src/unk_02097eb0.h; overlay 2's CameraManager makes it, with the constructor
// inlined, at ov002 0x0211e00a). setActive(TRUE) takes the matrix of the first layer's camera and, after a delay of
// 0x19a (delay, counted down by the frame's time), moves it back along its z row by pullBack, which grows by
// pullBackGrow each frame until it passes pullBackMax and then shrinks by pullBackShrink back to 0. update copies the
// result to the base's matrix. The functions come in the reverse of their order here, after the destructor's copies.
#include <nitro.h>

#include "unk_02097eb0.h"
#include "unk_0203df5c.h"

extern fx32 frameTime;

#include <nitro/code32.h>

// The game's vector (src/unk_020a58ac.h and src/unk_02098040.cpp have the same class).
// REVISIT: operator* is guessed: built by the constructor, whose arguments are evaluated z, y, x, it gives update's
// order of operations.
struct FxVec3 : VecFx32 {
    FxVec3() {}
    FxVec3(fx32 x_, fx32 y_, fx32 z_) {
        x = x_;
        y = y_;
        z = z_;
    }
    FxVec3(const FxVec3& other) {
        x = other.x;
        y = other.y;
        z = other.z;
    }
    FxVec3& operator-=(const FxVec3& o) {
        x -= o.x;
        y -= o.y;
        z -= o.z;
        return *this;
    }
    FxVec3 operator*(fx32 s) const {
        return FxVec3(FX_MulInline(x, s), FX_MulInline(y, s), FX_MulInline(z, s));
    }
};

// A matrix as four rows (src/unk_020a58ac.h's RowMtx43).
// EVIDENCE: the same four FxVec3 rows as RowMtx43 (src/unk_020567e0.cpp). Was Unk_020e2b7c_Mtx.
struct RowMtx43 {
    FxVec3 row0;
    FxVec3 row1;
    FxVec3 row2;
    FxVec3 row3;
};

// EVIDENCE: when switched to (setActive(TRUE)) it holds the view the scene's camera has and, after a delay, moves it
//   back along its z row, faster then slower; it does not follow the car. The race-end states (0x020a7a0c,
//   0x020b0cb0, 0x020b1070, 0x020b2570, 0x020b870c, ov002 0x0210a260, 0x02123a88) switch to kind 4 with switching
//   disabled. Was Unk_020e2b7c.
//   Workbench session 20261123-000950: RaceModeRace::update switched to it when the car crossed the finish line
//   (f6010, RaceState::onFinishLine the same frame); its update ran f6011..6109 while Chase1Camera was inactive, and
//   it was switched off again at f6128 (RaceResultScreen::startReplay -> raceTrackResetToStart).
//   Session 20261217-124749 (StadiumA1 against gold): the same, setActive(TRUE) at the finish f8676 (RaceModeRace::update
//   -> cameraManagerSwitchTo) and setActive(FALSE) at f8794 (RaceResultScreen::startReplay -> raceTrackResetWithHud).
struct PullBackCamera : CameraController {
    RowMtx43 heldMatrix;  // EVIDENCE: the scene camera's matrix copied by setActive(TRUE), moved by update. Was unk_68.
    s32 delay;  // EVIDENCE: 0x19a at the start, less the frame's time each frame before the move. Was unk_98.
    fx32 pullBack;  // EVIDENCE: how far the matrix moves along its z row this frame. Was unk_9C.
    fx32 pullBackMax;  // EVIDENCE: pullBack grows until it passes this (0x148). Was unk_A0.
    fx32 pullBackShrink;  // EVIDENCE: taken from pullBack each frame after the peak (4). Was unk_A4.
    fx32 pullBackGrow;  // EVIDENCE: added to pullBack each frame before the peak (0x14). Was unk_A8.
    u8 growing;  // EVIDENCE: set while pullBack grows. Was unk_AC.

    virtual ~PullBackCamera() {}
    virtual void setActive(BOOL on);
    virtual void reset();
    virtual void update(const CameraTarget* target, const VecFx32* vel, int flag);
    virtual int vf11();
};

void PullBackCamera::reset() {
    CameraController::reset();
    MTX_Identity43((MtxFx43*)&heldMatrix);
    delay = 0;
    pullBack = 0;
    pullBackShrink = 0;
    pullBackGrow = 0;
    pullBackMax = 0;
    growing = 1;
}

void PullBackCamera::update(const CameraTarget* target, const VecFx32* vel, int flag) {
    CameraController::update(target, vel, 0);
    if (delay > 0) {
        delay -= frameTime;
    } else {
        heldMatrix.row3 -= heldMatrix.row2 * pullBack;
        if (growing) {
            pullBack += pullBackGrow;
        } else {
            pullBack -= pullBackShrink;
        }
        if (pullBack > pullBackMax) {
            growing = 0;
        }
        if (pullBack < 0) {
            pullBack = 0;
        }
    }
    MI_CpuCopyFast(&heldMatrix, &matrix, sizeof(MtxFx43));
}

void PullBackCamera::setActive(BOOL on) {
    if (on) {
        delay = 0x19a;
        pullBack = 0;
        pullBackMax = 0x148;
        pullBackShrink = 4;
        pullBackGrow = 0x14;
        growing = 1;
        MI_CpuCopyFast(&application->getLayer(0)->camera->matrix, &heldMatrix, sizeof(MtxFx43));
    }
    CameraController::setActive(on);
}

int PullBackCamera::vf11() {
    return 0;
}

#include <nitro/codereset.h>
