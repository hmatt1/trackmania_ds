// 0x0205383c..0x02053a68 (.text), 0x020dd980..0x020dd9a8 (.data): one translation unit, Thumb.
//
// The camera's functions (Camera, src/core/application.h): its constructor and setFov, which sets fov
// and from it unk_5C and unk_60 (the sine and cosine of half of unk_58 in degrees; the ITCM code gives unk_5C/unk_60
// to the projection as the field of view's sine and cosine). The object's functions come in the reverse of their
// order here, then the copies of the destructors (the class has no destructor of its own; the virtual base's is
// virtual) and their virtual base thunks.
#include <nitro.h>

#include "application.h"

// An angle in fx32 radians as an FX_SinIdx/FX_CosIdx index (0x6488: 2 pi), as in src/graphics/graphics_manager.cpp but with a
// bool: with BOOL the sine's and the cosine's copies share the sign test (the ROM makes it twice).
static inline int radiansToSinIdx(fx32 rad) {
    bool neg = rad < 0;
    if (neg) {
        rad = -rad;
    }
    rad = FX_ModS32(rad, 0x6488);
    if (neg) {
        rad = 0x6488 - rad;
    }
    return rad * 0xffff / 0x6488;
}

Camera::Camera() : aspect(0x1555), nearClip(0x19a), farClip(0x190000) {
    MTX_Identity43(&matrix);
    setFov(0x3c000);
}

void Camera::setFov(s32 fov_) {
    fov = fov_;
    fx32 half = (fx32)(((fx64)(fov / 360) * 0x6488 + 0x800) >> 12) / 2;
    fovSin = FX_SinIdx(radiansToSinIdx(half));
    fovCos = FX_CosIdx(radiansToSinIdx(half));
}
