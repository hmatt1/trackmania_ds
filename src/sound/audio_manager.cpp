// 0x0203d16c..0x0203ddb0 (.text), 0x020dcf7c..0x020dcff8 (.data), 0x020f35d0..0x020f35dc (.bss):
// The game's sound layer (AudioManager, singleton audioManager). Thumb code, except Application::getLayer
// (inlined from unk_0203df5c.h, which is ARM).
#include <nitro/types.h>
#include <nitro/fx/fx.h>
#include <stdio.h>

#define UNK_020069B8_NO_FUNC_02044DB4
#include "name_table.h"
#include "application.h"
#include "audio_manager.h"
#include "player_manager.h"

typedef NameId<SoundNames> SoundName;

// EVIDENCE: a volume fade over frames (fadingIn, framesLeft, frames), two in AudioManagerImpl. Was Unk_020f35d0_Fade.
struct VolumeFade {
    u8 fadingIn;  // EVIDENCE: 1 fades the volume up to 127 (audioManagerFadeIn), 0 down to 0 (audioManagerFadeOut). Was unk_00.
    s32 framesLeft;  // EVIDENCE: counts down each frame in audioManagerUpdate; the volume is worked out from it. Was unk_04.
    s32 frames;  // EVIDENCE: seconds * 60 (audioManagerFadeOut/audioManagerFadeIn); 0 when no fade runs. Was unk_08.
};

// EVIDENCE: AudioManager's fields (src/sound/audio_manager.h has it as bytes). Was Unk_020f35d0_Impl.
struct AudioManagerImpl {
    s32 loadedSounds;  // EVIDENCE: which sound set is loaded: 1 the menus' (audioManagerLoadMenuSounds), 3 the editor's (audioManagerLoadEditorSounds), 4 a race's (audioManagerLoadRaceSounds), 0 none (audioManagerUnloadSounds). Was unk_00.
    s32 musicTrack;  // EVIDENCE: the track audioManagerPlayMusic plays (1 "SEQARC_FrontEndMusic", 2 Desert, 3 Rally, 4 Stadium music), 0 none. Was unk_04.
    s32 musicHandle;  // EVIDENCE: the handle of the music (or ambient) the sound system plays; stopped through its stop slot. Was unk_08.
    s32 loadedHeapSize;  // EVIDENCE: the heap size (the global soundHeapSize) the archive "audio/sound_data.sdat" was loaded with; the constructor reloads only when they differ. Was unk_0C, then archiveSize.
    u8 musicOn;  // EVIDENCE: no music track starts while 0 (audioManagerPlayMusic, audioManagerLoadRaceSounds); audioManagerSetMusicOn sets it. Was unk_10.
    u8 ambientOn;  // EVIDENCE: the editor test drive plays "AMBIENT" only while set (audioManagerLoadRaceSounds); audioManagerSetAmbientOn sets it. Was unk_11.
    u8 soundsOn;  // EVIDENCE: copied to UiFactory::soundsOn; 0 fades the sound effects' volume out (audioManagerSetSoundsOn). Was unk_12.
    u8 unk_13;
    VolumeFade sfxFade;  // EVIDENCE: drives the sound system's setSfxVolume (audioManagerUpdate). Was unk_14.
    VolumeFade musicFade;  // EVIDENCE: drives the sound system's setMusicVolume (audioManagerUpdate). Was unk_20.
    u8 stopMusicAfterFade;  // EVIDENCE: when set, the music is stopped once musicFade reaches 0 (audioManagerUpdate); audioManagerFadeOutAll sets it. Was unk_2C.
    // EVIDENCE: two readers: while set, audioManagerUnloadSounds unloads everything (while clear only CarAudio, the
    //   race's sets stay loaded), and audioManagerFadeOutAll fades only the effects and leaves the music playing (while
    //   clear it fades the music too and stops it, stopMusicAfterFade). The menu/editor sets and the test drive's set it,
    //   a race's load clears it, and the screens leaving a race set it (PauseScreen Quit, the result screens; cleared
    //   only for the same track again, src/menus/menu_screen.cpp). Workbench session 20261217-143041 f10819 Quick Race:
    //   audioManagerLoadRaceSounds 0; f11371 pause Quit: PauseScreen::runConfirmedItem 1. Named for the first reader;
    //   NOTE: no name found that fits both (set = "leaving the race's sounds": full unload, menu music kept).
    //   src/sound/audio_manager.h has it as AudioManager::fullUnload. Was unk_2D.
    u8 fullUnload;
    u8 unk_2E[2];
};

struct SoundBankNames {
    SoundName driving;  // See src/sound/sound_bank_names.cpp ("SEQARC_DRIVING"). Was unk_00.
    SoundName menuBasic;  // See src/sound/sound_bank_names.cpp ("SEQARC_MENU_BASIC"). Was unk_04.
    SoundName menu;  // See src/sound/sound_bank_names.cpp ("SEQARC_MENU"). Was unk_08.
    SoundName editor;  // See src/sound/sound_bank_names.cpp ("SEQARC_EDITOR"). Was unk_0C.
    SoundName stadium;  // See src/sound/sound_bank_names.cpp ("SEQARC_STADIUM"). Was unk_10.
    SoundName rally;  // See src/sound/sound_bank_names.cpp ("SEQARC_RALLY"). Was unk_14.
    SoundName desert;  // See src/sound/sound_bank_names.cpp ("SEQARC_DESERT"). Was unk_18.
    SoundName carStadium;  // See src/sound/sound_bank_names.cpp ("SEQARC_CAR_STADIUM"). Was unk_1C.
    SoundName carRally;  // See src/sound/sound_bank_names.cpp ("SEQARC_CAR_RALLY"). Was unk_20.
    SoundName carDesert;  // See src/sound/sound_bank_names.cpp ("SEQARC_CAR_DESERT"). Was unk_24.
    SoundName horn0;  // See src/sound/sound_bank_names.cpp ("SEQARC_HORN_00"). Was unk_28.
    SoundName horn1;  // See src/sound/sound_bank_names.cpp ("SEQARC_HORN_01"). Was unk_2C.
    SoundName horn2;  // See src/sound/sound_bank_names.cpp ("SEQARC_HORN_02"). Was unk_30.
    SoundName horn3;  // See src/sound/sound_bank_names.cpp ("SEQARC_HORN_03"). Was unk_34.
    SoundName horn4;  // See src/sound/sound_bank_names.cpp ("SEQARC_HORN_04"). Was unk_38.
    SoundName horn5;  // See src/sound/sound_bank_names.cpp ("SEQARC_HORN_05"). Was unk_3C.
    SoundName horn6;  // See src/sound/sound_bank_names.cpp ("SEQARC_HORN_06"). Was unk_40.
    SoundName horn7;  // See src/sound/sound_bank_names.cpp ("SEQARC_HORN_07"). Was unk_44.
    SoundName ambientStadium;  // See src/sound/sound_bank_names.cpp ("SEQARC_AMB_STADIUM"). Was unk_48.
    SoundName ambientDesert;  // See src/sound/sound_bank_names.cpp ("SEQARC_AMB_DESERT"). Was unk_4C.
    SoundName ambientRally;  // See src/sound/sound_bank_names.cpp ("SEQARC_AMB_RALLY"). Was unk_50.

    SoundBankNames();
};

struct SoundEffectNames {
    u8 unk_00[0x20];
    SoundName menuMove;  // See src/sound/sound_effect_names.cpp ("MENU_MOVE"). Was unk_20.
    SoundName menuSelect;  // See src/sound/sound_effect_names.cpp ("MENU_SELECT"). Was unk_24.
    SoundName menuBack;  // See src/sound/sound_effect_names.cpp ("MENU_BACK"). Was unk_28.
    u8 unk_2C[0x38];
    SoundName ambient;  // See src/sound/sound_effect_names.cpp ("AMBIENT"). Was unk_64.

    SoundEffectNames();
};

struct CarAudio {
    u8 unk_00[0x318];
    CarAudio();
    ~CarAudio();
};

struct UiFactory {
    u8 unk_00[0x20];
    u8 soundsOn;
    u8 unk_21[3];
    SoundName selectSound;
    SoundName backSound;
    SoundName moveSound;
};

struct WorldSoundsBase {
    virtual void vf00();
    virtual void vf04();
    virtual void setListener();
    virtual void setListenerFromCamera();
    virtual void playAtXyz();
    virtual void playAtMatrix();
    virtual void playAt();
    virtual void playWaveAt();
    virtual void stop();
    virtual void stopAll(s32 fade);
};

struct SoundSystemBase {
    virtual void vf00();
    virtual void vf04();
    virtual void loadArchive(const char* path, s32 heapSize);
    virtual void loadArchiveFromMemory();
    virtual void unloadArchive();
    virtual void load(const SoundName* name);
    virtual void unloadLast();
    virtual void unloadAll();
    virtual s32 play(void* name);
    virtual void playStream();
    virtual s32 playSequence(const SoundName* name, s32 fade);
    virtual void playWave();
    virtual s32 stop(s32 handle, s32 fade);
    virtual void stopAll(s32 fade);
    virtual void pauseAll();
    virtual void resumeAll();
    virtual void setPan();
    virtual void setVolume();
    virtual void setPitch();
    virtual void setTempo();
    virtual void isPlaying();
    virtual BOOL isValid(s32 handle);
    virtual s32 noHandle();
    virtual void setSoundMode(s32 type);
    virtual void getSoundMode();
    virtual void setSfxVolume(s32 volume);
    virtual s32 getSfxVolume();
    virtual void setMusicVolume(s32 volume);
    virtual s32 getMusicVolume();
};

extern "C" {
// EVIDENCE: the heap size the constructor gives soundSystem->loadArchive with soundArchivePath. Was data_020dcf80.
s32 soundHeapSize = 0x67c28;
// EVIDENCE: "audio/sound_data.sdat", the sound archive the constructor loads. Was data_020dcf7c.
const char* soundArchivePath = "audio/sound_data.sdat";

// REVISIT: declaration order for .bss layout (0x020f35d0, 0x020f35d4, 0x020f35d8).
// EVIDENCE: SoundSystemBase's singleton (SoundSystemHolder sets it). Was data_020f35d8.
SoundSystemBase* soundSystem;
// EVIDENCE: AudioManager's singleton (Application::start makes it, src/core/application.cpp). Was data_020f35d0.
AudioManager* audioManager;
// EVIDENCE: WorldSoundsBase's singleton (WorldSoundsHolder sets it). Was data_020f35d4.
WorldSoundsBase* worldSounds;

extern SoundBankNames* soundBankNames;
extern SoundEffectNames* soundEffectNames;
extern UiFactory* uiFactory;
extern CarAudio* carAudio;

void carAudioUpdate(CarAudio* self, MtxFx43* mtx);
void carAudioUnload(CarAudio* self);
void carAudioLoad(CarAudio* self);

void audioManagerPlayMusic(AudioManagerImpl* self, s32 track, fx32 fadeSeconds);
void audioManagerFadeOut(AudioManagerImpl* self, VolumeFade* fade, fx32 seconds);
void audioManagerFadeIn(AudioManagerImpl* self, void* fade, fx32 seconds);
}

static inline SoundBankNames* soundBankNamesGetInstance() {
    if (soundBankNames == 0) {
        soundBankNames = new SoundBankNames();
    }
    return soundBankNames;
}

static inline SoundEffectNames* soundEffectNamesGetInstance() {
    if (soundEffectNames == 0) {
        soundEffectNames = new SoundEffectNames();
    }
    return soundEffectNames;
}

static inline CarAudio* carAudioGetInstance() {
    if (carAudio == 0) {
        carAudio = new CarAudio();
    }
    return carAudio;
}

static inline void destroyCarAudio() {  // Was Unk_ov002_02119484_destroy.
    carAudioUnload(carAudioGetInstance());
    CarAudio* carAudio_ = carAudio;
    delete carAudio_;
    carAudio = 0;
}

AudioManager::AudioManager() {
    AudioManagerImpl* self = (AudioManagerImpl*)this;
    self->loadedSounds = 0;
    self->musicTrack = 0;
    self->musicHandle = soundSystem->noHandle();
    self->loadedHeapSize = 0;
    self->musicOn = 1;
    self->ambientOn = 1;
    self->soundsOn = 1;
    self->stopMusicAfterFade = 0;
    self->fullUnload = 0;
    self->sfxFade.fadingIn = 0;
    self->sfxFade.framesLeft = 0;
    self->sfxFade.frames = 0;
    self->musicFade.fadingIn = 0;
    self->musicFade.framesLeft = 0;
    self->musicFade.frames = 0;

    SoundEffectNames* sfx = soundEffectNamesGetInstance();
    soundBankNamesGetInstance();
    UiFactory* uiFactory_ = uiFactory;
    uiFactory_->selectSound = sfx->menuSelect;
    uiFactory_->backSound = sfx->menuBack;
    uiFactory_->moveSound = sfx->menuMove;

    s32 heapSize = soundHeapSize;
    if (self->loadedHeapSize != heapSize) {
        SoundSystemBase* drv = soundSystem;
        drv->unloadArchive();
        if (heapSize != 0) {
            drv->loadArchive(soundArchivePath, heapSize);
        }
        self->loadedHeapSize = heapSize;
    }
}

// EVIDENCE: runs the two volume fades and, with a race's set loaded, updates CarAudio from the camera. Was func_0203dae4.
extern "C" void audioManagerUpdate(AudioManagerImpl* self) {
    VolumeFade* fades[2];
    fades[0] = &self->sfxFade;
    fades[1] = &self->musicFade;
    SoundSystemBase* drv = soundSystem;
    for (int i = 0; i < 2; i++) {
        VolumeFade* fade = fades[i];
        if (fade->frames != 0) {
            s32 vol;
            if (fade->fadingIn != 0) {
                vol = ((fade->frames - fade->framesLeft) * 127) / fade->frames;
                fade->framesLeft--;
                if (fade->framesLeft == 0) {
                    fade->frames = 0;
                    vol = 127;
                }
            } else {
                vol = (fade->framesLeft * 127) / fade->frames;
                fade->framesLeft--;
                if (fade->framesLeft == 0) {
                    fade->frames = 0;
                    vol = 0;
                    if (self->stopMusicAfterFade != 0 && i == 1) {
                        SoundSystemBase* drv2 = soundSystem;
                        if (drv2->isValid(self->musicHandle)) {
                            self->musicHandle = drv2->stop(self->musicHandle, 0);
                            drv2->unloadLast();
                            self->musicTrack = 0;
                        }
                        self->stopMusicAfterFade = 0;
                    }
                }
            }
            if (i == 0) {
                drv->setSfxVolume(vol);
            } else {
                drv->setMusicVolume(vol);
            }
        }
    }

    if (self->loadedSounds == 4) {
        MtxFx43* mtx = &application->getLayer(0)->camera->matrix;
        carAudioUpdate(carAudioGetInstance(), mtx);
    }
}

// EVIDENCE: fades the effects out over the seconds, and, while fullUnload is clear (a race's sounds loaded), the
//   music too, then stops it. Was func_0203da28.
extern "C" void audioManagerFadeOutAll(AudioManagerImpl* self, fx32 seconds) {
    audioManagerFadeOut(self, &self->sfxFade, seconds);
    if (self->fullUnload == 0) {
        audioManagerFadeOut(self, &self->musicFade, seconds);
        self->stopMusicAfterFade = 1;
    }
}

// EVIDENCE: starts a fade up to 127 (the sound system's set/getSfxVolume or Music volume). Was func_0203d9a0.
extern "C" void audioManagerFadeIn(AudioManagerImpl* self, void* fadePtr, fx32 seconds) {
    VolumeFade* fade = (VolumeFade*)fadePtr;
    SoundSystemBase* drv = soundSystem;
    if (seconds == 0) {
        if (fade == &self->sfxFade) {
            drv->setSfxVolume(127);
        } else {
            drv->setMusicVolume(127);
        }
        fade->framesLeft = 0;
        fade->frames = 0;
    } else {
        s32 vol;
        if (fade == &self->sfxFade) {
            vol = drv->getSfxVolume();
        } else {
            vol = drv->getMusicVolume();
        }
        if (vol != 127) {
            fade->frames = FX_Whole(FX_MulInline(seconds, FX32_CONST(60.0f)));
            fade->framesLeft = fade->frames;
            fade->fadingIn = 1;
        }
    }
}

// EVIDENCE: starts a fade down to 0, or sets 0 at once. Was func_0203d93c.
extern "C" void audioManagerFadeOut(AudioManagerImpl* self, VolumeFade* fade, fx32 seconds) {
    if (seconds == 0) {
        SoundSystemBase* drv = soundSystem;
        if (fade == &self->sfxFade) {
            drv->setSfxVolume(0);
        } else {
            drv->setMusicVolume(0);
        }
        fade->framesLeft = 0;
        fade->frames = 0;
    } else {
        fade->frames = FX_Whole(FX_MulInline(seconds, FX32_CONST(60.0f)));
        fade->framesLeft = fade->frames;
        fade->fadingIn = 0;
    }
}

extern "C" void func_0203d938() {}
extern "C" void func_0203d934() {}
extern "C" void func_0203d930() {}

// EVIDENCE: unloads all, loads "SEQARC_MENU_BASIC" and "SEQARC_MENU". Was func_0203d86c.
extern "C" void audioManagerLoadMenuSounds(AudioManagerImpl* self) {
    if (self->loadedSounds == 1) {
        return;
    }

    SoundSystemBase* drv = soundSystem;
    drv->stopAll(0);
    drv->unloadAll();
    drv->load(&soundBankNamesGetInstance()->menuBasic);
    drv->load(&soundBankNamesGetInstance()->menu);

    self->sfxFade.fadingIn = 0;
    self->sfxFade.framesLeft = 0;
    self->sfxFade.frames = 0;
    self->musicFade.fadingIn = 0;
    self->musicFade.framesLeft = 0;
    self->musicFade.frames = 0;
    self->stopMusicAfterFade = 0;
    drv->setSfxVolume(127);
    drv->setMusicVolume(127);

    self->musicTrack = 0;
    self->musicHandle = drv->noHandle();
    self->fullUnload = 1;
    self->loadedSounds = 1;
}

// EVIDENCE: unloads all, loads "SEQARC_MENU_BASIC", "SEQARC_MENU" and "SEQARC_EDITOR". Was func_0203d780.
extern "C" void audioManagerLoadEditorSounds(AudioManagerImpl* self) {
    if (self->loadedSounds == 3) {
        return;
    }

    SoundSystemBase* drv = soundSystem;
    drv->stopAll(0);
    drv->unloadAll();
    drv->load(&soundBankNamesGetInstance()->menuBasic);
    drv->load(&soundBankNamesGetInstance()->menu);
    drv->load(&soundBankNamesGetInstance()->editor);

    self->sfxFade.fadingIn = 0;
    self->sfxFade.framesLeft = 0;
    self->sfxFade.frames = 0;
    self->musicFade.fadingIn = 0;
    self->musicFade.framesLeft = 0;
    self->musicFade.frames = 0;
    self->stopMusicAfterFade = 0;
    drv->setSfxVolume(127);
    drv->setMusicVolume(127);

    self->musicTrack = 0;
    self->musicHandle = drv->noHandle();
    self->fullUnload = 1;
    self->loadedSounds = 3;
}

// EVIDENCE: loads "SEQARC_DRIVING", the environment's and horn's sets and "SEQARC_CAR_<vehicle>", starts the environment's music (or, in the editor test drive, "AMBIENT"), loads CarAudio; the race's load calls it. Was func_0203d44c.
extern "C" void audioManagerLoadRaceSounds(AudioManagerImpl* self, s32 env, s32 horn, s32 soundMode) {
    if (self->loadedSounds == 4) {
        carAudioLoad(carAudioGetInstance());
        return;
    }

    soundSystem->setSoundMode(soundMode);
    SoundSystemBase* drv = soundSystem;
    SoundBankNames* banks = soundBankNamesGetInstance();
    drv->unloadAll();
    drv->load(&banks->menuBasic);
    drv->load(&banks->driving);

    switch (env) {
        case 0:
        case 3:
            drv->load(&banks->stadium);
            break;
        case 2:
        case 5:
            drv->load(&banks->rally);
            break;
        case 1:
        case 4:
            drv->load(&banks->desert);
            break;
    }

    switch (horn) {
        case 0:
            drv->load(&banks->horn0);
            break;
        case 1:
            drv->load(&banks->horn1);
            break;
        case 2:
            drv->load(&banks->horn2);
            break;
        case 3:
            drv->load(&banks->horn3);
            break;
        case 4:
            drv->load(&banks->horn4);
            break;
        case 5:
            drv->load(&banks->horn5);
            break;
        case 6:
            drv->load(&banks->horn6);
            break;
        case 7:
            drv->load(&banks->horn7);
            break;
    }

    SoundName name;
    if (env == 3 || env == 4 || env == 5) {
        drv->load(&soundBankNamesGetInstance()->editor);
        drv->load(&soundBankNamesGetInstance()->menu);
        if (self->ambientOn != 0) {
            switch (env) {
                case 3:
                    drv->load(&banks->ambientStadium);
                    break;
                case 4:
                    drv->load(&banks->ambientDesert);
                    break;
                case 5:
                    drv->load(&banks->ambientRally);
                    break;
            }
            name = soundEffectNamesGetInstance()->ambient;
            self->musicHandle = drv->play(&name);
        }
    } else if (self->musicOn != 0) {
        switch (env) {
            case 0:
                name.assign("SEQARC_StadiumMusic");
                break;
            case 2:
                name.assign("SEQARC_RallyMusic");
                break;
            case 1:
                name.assign("SEQARC_DesertMusic");
                break;
        }
        drv->load(&name);
        self->musicHandle = drv->playSequence(&name, 0);
    }

    self->sfxFade.fadingIn = 0;
    self->sfxFade.framesLeft = 0;
    self->sfxFade.frames = 0;
    self->musicFade.fadingIn = 0;
    self->musicFade.framesLeft = 0;
    self->musicFade.frames = 0;
    self->stopMusicAfterFade = 0;
    drv->setSfxVolume(127);
    drv->setMusicVolume(127);

    char buf[0x100];
    snprintf(buf, 0x100, "SEQARC_CAR_%s", ((VehicleNameId*)playerManagerGetLocalPlayer(playerManager)->unk_04)->c_str());
    {
        SoundName carBank(buf);
        drv->load(&carBank);
    }

    self->fullUnload = (env == 3 || env == 4 || env == 5) ? 1 : 0;
    carAudioLoad(carAudioGetInstance());
    self->loadedSounds = 4;
}

// EVIDENCE: destroys CarAudio, stops the music and every sound (world sounds too), unloads all. Was func_0203d350.
extern "C" void audioManagerUnloadSounds(AudioManagerImpl* self) {
    if (self->fullUnload == 0) {
        destroyCarAudio();
        return;
    }

    SoundSystemBase* drv = soundSystem;
    WorldSoundsBase* drv2 = worldSounds;
    drv->resumeAll();
    if (self->loadedSounds == 4) {
        destroyCarAudio();
    }
    if (drv->isValid(self->musicHandle)) {
        self->musicHandle = drv->stop(self->musicHandle, 0);
    }
    drv2->stopAll(0);
    drv->stopAll(0);
    drv->unloadAll();
    self->loadedSounds = 0;
    self->musicTrack = 0;
    drv->setSoundMode(0);
}

// EVIDENCE: sets musicOn and stops or starts the music track; callers pass a save tables' record byte. Was func_0203d324.
extern "C" void audioManagerSetMusicOn(AudioManagerImpl* self, u8 enable, fx32 fadeSeconds, s32 track) {
    if (self->musicOn != enable) {
        self->musicOn = enable;
        if (self->musicOn == 0 && self->musicTrack != 0) {
            audioManagerPlayMusic(self, 0, fadeSeconds);
        } else if (self->musicOn != 0) {
            audioManagerPlayMusic(self, track, fadeSeconds);
        }
    }
}

// EVIDENCE: sets ambientOn; callers pass a save tables' record byte. Was func_0203d318.
extern "C" void audioManagerSetAmbientOn(AudioManagerImpl* self, u8 enable) {
    if (self->ambientOn != enable) {
        self->ambientOn = enable;
    }
}

// EVIDENCE: sets soundsOn (and UiFactory::soundsOn), fading the effects out or in. Was func_0203d2a0.
extern "C" void audioManagerSetSoundsOn(AudioManagerImpl* self, u8 enable, fx32 fadeSeconds) {
    if (self->soundsOn != enable) {
        self->soundsOn = enable;
        uiFactory->soundsOn = self->soundsOn;
        if (self->soundsOn == 0) {
            if (fadeSeconds == 0) {
                soundSystem->setSfxVolume(0);
                self->sfxFade.framesLeft = 0;
                self->sfxFade.frames = 0;
            } else {
                self->sfxFade.frames = FX_Whole(FX_MulInline(fadeSeconds, FX32_CONST(60.0f)));
                self->sfxFade.framesLeft = self->sfxFade.frames;
                self->sfxFade.fadingIn = 0;
            }
        } else if (self->soundsOn != 0) {
            audioManagerFadeIn(self, &self->sfxFade, fadeSeconds);
        }
    }
}

// EVIDENCE: plays track 1..4 ("SEQARC_FrontEndMusic", Desert, Rally, Stadium music), 0 stops it. Was func_0203d184.
extern "C" void audioManagerPlayMusic(AudioManagerImpl* self, s32 track, fx32 fadeSeconds) {
    SoundSystemBase* drv = soundSystem;
    if (self->musicTrack == track && drv->isValid(self->musicHandle)) {
        if (soundSystem->getMusicVolume() != 127) {
            audioManagerFadeIn(self, &self->sfxFade, fadeSeconds);
            audioManagerFadeIn(self, &self->musicFade, fadeSeconds);
        }
        return;
    }

    if (drv->isValid(self->musicHandle)) {
        self->musicHandle = drv->stop(self->musicHandle, 0);
        drv->unloadLast();
        self->musicTrack = 0;
    }

    SoundName name;
    if (self->musicOn != 0) {
        switch (track) {
            case 1:
                name.assign("SEQARC_FrontEndMusic");
                break;
            case 2:
                name.assign("SEQARC_DesertMusic");
                break;
            case 3:
                name.assign("SEQARC_RallyMusic");
                break;
            case 4:
                name.assign("SEQARC_StadiumMusic");
                break;
            case 0:
                break;
        }
        if (name.id >= 0) {
            drv->load(&name);
            self->musicHandle = drv->playSequence(&name, 0);
        }
        audioManagerFadeIn(self, &self->sfxFade, fadeSeconds);
        audioManagerFadeIn(self, &self->musicFade, fadeSeconds);
        self->musicTrack = track;
        self->stopMusicAfterFade = 0;
    }
}

void AudioManager::playSound(void* name) {
    soundSystem->play(name);
}
