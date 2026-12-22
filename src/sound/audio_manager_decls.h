// The audio manager's C functions (audioManager*, src/sound/audio_manager.cpp) as the other units call them: on the
// public AudioManager (src/sound/audio_manager.h). Light: the class is only named here.
// NOTE: the owner defines them on its own AudioManagerImpl (the same object) and does not include this file.
#ifndef AUDIO_MANAGER_DECLS_H
#define AUDIO_MANAGER_DECLS_H

#include <nitro/types.h>
#include <nitro/fx/fx.h>

struct AudioManager;

extern "C" {
void audioManagerUpdate(AudioManager* self);
void audioManagerFadeOutAll(AudioManager* self, fx32 seconds);
// fade: one of its VolumeFades (sfxFade, musicFade)
void audioManagerFadeIn(AudioManager* self, void* fade, fx32 seconds);
void audioManagerFadeOut(AudioManager* self, void* fade, fx32 seconds);
void func_0203d938(AudioManager* self);
void func_0203d934(AudioManager* self);
void func_0203d930(AudioManager* self);
void audioManagerLoadMenuSounds(AudioManager* self);
void audioManagerLoadEditorSounds(AudioManager* self);
void audioManagerLoadRaceSounds(AudioManager* self, s32 env, s32 horn, s32 soundMode);
void audioManagerUnloadSounds(AudioManager* self);
void audioManagerSetMusicOn(AudioManager* self, u8 enable, fx32 fadeSeconds, s32 track);
void audioManagerSetAmbientOn(AudioManager* self, u8 enable);
void audioManagerSetSoundsOn(AudioManager* self, u8 enable, fx32 fadeSeconds);
void audioManagerPlayMusic(AudioManager* self, s32 track, fx32 fadeSeconds);
}

#endif
