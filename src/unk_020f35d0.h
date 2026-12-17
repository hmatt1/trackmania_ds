// audioManager: an object created by Application::start (0x30 bytes); its functions are elsewhere.
#ifndef UNK_020F35D0_H
#define UNK_020F35D0_H

#include <nitro/types.h>

// EVIDENCE: the game's sound layer above SoundSystemBase: loads the "audio/sound_data.sdat" archive, the menus',
//   editor's and race's "SEQARC_*" sets, plays the "SEQARC_*Music" tracks, fades the music and effect volumes and
//   keeps the options' music/sounds switches (src/unk_0203d16c.cpp, its fields in AudioManagerImpl there).
//   Was Unk_020f35d0.
// NOTE: unk_2C[1] (AudioManagerImpl::unk_2D) is set to 1 for the menu, editor and editor test drive sets, 0 for a
//   race's; audioManagerUnloadSounds does a full unload only when it is set (callers set it first), and
//   audioManagerFadeOutAll fades the music only when it is clear. What it means is not known.
struct AudioManager {
    u8 unk_00[0x14];
    u8 unk_14[0xc];
    u8 unk_20[0xc];
    u8 unk_2C[4];

    AudioManager();
    // EVIDENCE: soundSystem->play of the name; the screens pass SoundEffectNames' "MENU_SELECT", "MENU_ERROR", ...
    //   Was func_0203d16c.
    void playSound(void* a);
};

extern "C" AudioManager* audioManager;

#endif
