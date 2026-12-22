// audioManager: an object created by Application::start (0x30 bytes); its functions are elsewhere.
#ifndef UNK_020F35D0_H
#define UNK_020F35D0_H

#include <nitro/types.h>

// EVIDENCE: the game's sound layer above SoundSystemBase: loads the "audio/sound_data.sdat" archive, the menus',
//   editor's and race's "SEQARC_*" sets, plays the "SEQARC_*Music" tracks, fades the music and effect volumes and
//   keeps the options' music/sounds switches (src/sound/audio_manager.cpp, its fields in AudioManagerImpl there).
//   Was Unk_020f35d0.
// The fields below are AudioManagerImpl's (src/sound/audio_manager.cpp), as bytes where only their address is passed.
struct AudioManager {
    u8 unk_00[0x14];
    u8 sfxFade[0xc];  // EVIDENCE: AudioManagerImpl::sfxFade (a VolumeFade; RaceState::enter fades it in). Was unk_14.
    u8 musicFade[0xc];  // EVIDENCE: AudioManagerImpl::musicFade (a VolumeFade). Was unk_20.
    u8 stopMusicAfterFade;  // EVIDENCE: AudioManagerImpl::stopMusicAfterFade. Was unk_2C[0].
    // EVIDENCE: AudioManagerImpl::fullUnload: 1 for the menu, editor and editor test drive sets, 0 for a race's;
    //   audioManagerUnloadSounds does a full unload only while it is set (the screens leaving a race set it first),
    //   and audioManagerFadeOutAll fades and stops the music only while it is clear. Was unk_2C[1].
    u8 fullUnload;
    u8 unk_2E[2];

    AudioManager();
    // EVIDENCE: soundSystem->play of the name; the screens pass SoundEffectNames' "MENU_SELECT", "MENU_ERROR", ...
    //   Was func_0203d16c.
    void playSound(void* name);
};

extern "C" AudioManager* audioManager;

#endif
