// The car audio's global and the C functions other units call (carAudio*, src/overlay2/ov002_car_audio.cpp). Light: the
// class is only named here (src/overlay2/ov002_car_audio.h has CarAudio, and includes this file).
#ifndef OV002_CAR_AUDIO_DECLS_H
#define OV002_CAR_AUDIO_DECLS_H

#include <nitro/types.h>
#include <nitro/fx/fx.h>

struct CarAudio;

extern "C" {
extern CarAudio* carAudio;

void carAudioStopAll(CarAudio* self);
void carAudioFadeOut(CarAudio* self, int frames);
void carAudioFadeIn(CarAudio* self, int frames);
void carAudioPlayHorn(CarAudio* self);
void carAudioPlayBoundsHit(CarAudio* self);
void carAudioPlayCollision(CarAudio* self, s32 collisionVoiceIndex, const VecFx32* offset, fx32 speed, fx32 dot);
void carAudioUpdateSkids(CarAudio* self, BOOL sliding, BOOL onTarmac, BOOL offTarmac);
void carAudioSetRpmFromSpeed(CarAudio* self, u8 rpmFromSpeed);
void carAudioReset(CarAudio* self);
void carAudioUpdate(CarAudio* self, const MtxFx43* mtx);
void carAudioUnload(CarAudio* self);
void carAudioLoad(CarAudio* self);
}

#endif
