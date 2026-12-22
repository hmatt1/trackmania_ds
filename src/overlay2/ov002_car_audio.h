// CarAudio (carAudio, 0x318 bytes, made on first use by its callers): the cars' engine and skid sounds, and the
// types it holds. src/overlay2/ov002_car_audio.cpp has its functions (carAudio*, C linkage) and says what it is.
#ifndef OV002_CAR_AUDIO_H
#define OV002_CAR_AUDIO_H

#include <nitro/types.h>
#include <vector>

#include "name_table.h"
#include "fx_vec3.h"

typedef NameId<SoundNames> SoundNameId;

// A sound placed in the world, played as one or more handles (one per 127 of volume).
// EVIDENCE: carAudioPlay plays name at a position (the world sounds' playAt) with one handle per 127 of vol; stop
//   silences and releases them. Was Unk_ov002_02119484_Voice.
struct CarAudioVoice {
    SoundNameId name;
    u32 h[2];
    u8 loop : 1;
    s32 vol;
    FxVec3 pos;

    CarAudioVoice();  // defined in src/overlay2/ov002_car_audio.cpp (it needs the world sounds)
    void stop();
};

// A car near the player (0x6c bytes).
// EVIDENCE: one car's sound state, CarAudio::cars: carAudioLoad sizes the list from the players, the last entry is
//   the local player's (playerCar); carAudioUpdateRpm, carAudioUpdateDoppler and carAudioUpdateCar fill and play it.
//   Was Unk_ov002_02119484_Car.
struct CarSound {
    s32 playerIndex;  // EVIDENCE: the index of the player this car is (carAudioUpdate fills it with the nearest players). Was unk_00.
    s32 rpm;  // EVIDENCE: carAudioUpdateRpm; compared with the EngineSoundRanges' rpms. Was unk_04.
    s32 gear;  // EVIDENCE: carAudioUpdateRpm: the car's gear (the others' 0..6 from their speed, the player's from its car). Was unk_08.
    s32 dopplerPitch;  // EVIDENCE: carAudioUpdateDoppler; added to the sounds' pitch. Was unk_0C.
    FxVec3 position;  // EVIDENCE: the car's position, where its sounds play. Was unk_10.
    // REVISIT: the sounds and what follows in a struct of their own: the items' copy constructor then calls the
    // sounds' (as in the ROM) instead of inlining it, and stores the rest through the struct's address.
    struct Sounds {
        CarAudioVoice v[2];  // idle, revving
        fx32 smoothedSpeed;  // EVIDENCE: carAudioUpdateRpm moves it 41/4096 of the way to the car's player's speed each call; picks the other cars' gear (gearSpeed). Was unk_40.
        u8 idling;  // EVIDENCE: carAudioUpdateRpm sets it when the gear is 0; carAudioUpdateCar then plays the idle sound and lowers revVolume, else the revving one. Was unk_44.
        s32 revVolume;  // EVIDENCE: the revving sound's volume (carAudioUpdateCar: up 1 a frame to volume while revving, down while idling; the idle sound gets volume - revVolume / 2). Was unk_48.
        s32 unk_4C;

        void setNames(const char* idle, const char* rev) {
            v[0].name.assign(idle);
            v[1].name.assign(rev);
        }
    } sounds;  // EVIDENCE: the idle and revving sounds (v: setNames) and their state (carAudioUpdateCar). Was unk_1C.
};

// One engine sound's volume ranges (0x14 bytes).
// EVIDENCE: carAudioLoadParams reads "MaxVolume", "StartRPM", "SustainRPM", "DecayRPM", "ReleaseRPM" into it from
//   "config/caraudio"'s "Idle", "RevLow" and "RevMed" tables. Was Unk_ov002_02119484_Range.
struct EngineSoundRange {
    s32 maxVolume;
    s32 startRpm;
    s32 sustainRpm;
    s32 decayRpm;
    s32 releaseRpm;

    EngineSoundRange& operator=(const EngineSoundRange& o) {
        maxVolume = o.maxVolume;
        startRpm = o.startRpm;
        sustainRpm = o.sustainRpm;
        decayRpm = o.decayRpm;
        releaseRpm = o.releaseRpm;
        return *this;
    }
};

// EVIDENCE: one entry of a vehicle's "Gears" table in "config/caraudio": its three ranges. Was
//   Unk_ov002_02119484_Gear.
struct EngineSoundGear {
    EngineSoundRange r[3];  // Idle, RevLow, RevMed
};

// The player's engine (0x1d0 bytes).
// EVIDENCE: the local player's engine sounds ("CAR_IDLE", "CAR_LOW", "CAR_MED") and, per gear, their ranges, all
//   from "config/caraudio" (carAudioLoadParams); carAudioUpdateEngine plays them. Was Unk_ov002_02119484_Engine.
struct EngineSound {
    CarAudioVoice v[3];
    EngineSoundGear g[6];
    s32 maxRpm;  // EVIDENCE: "MaxRPM" (carAudioLoadParams). Was unk_1C8.
    s32 reverseGear;  // EVIDENCE: "ReverseGear" - 1. Was unk_1CC.
};

// EVIDENCE: the cars' sounds: carAudioLoad reads the vehicle's "config/caraudio" entry ("AudioParams") and the skid
//   names "SKID_TARMAC"/"SKID_DIRT"; carAudioUpdate (each frame, from main's sound object) plays the engines with a
//   Doppler pitch and the skids. Was Unk_ov002_02119484.
struct CarAudio {
    s32 volume;  // EVIDENCE: the volume every sound is capped at (127; the fades move it). Was unk_00.
    s32 targetVolume;  // EVIDENCE: carAudioFadeIn sets 127, carAudioFadeOut 0; carAudioUpdate moves volume to it. Was unk_04.
    s32 fadeStep;  // EVIDENCE: 127 / the fade's frames; 0 when done. Was unk_08.
    u8 rpmFromSpeed;  // EVIDENCE: clear: carAudioUpdateEngine gives carAudioUpdateRpm own (the player's rpm and gear from its car); set: made up from the speed like the other cars'. Was unk_0C.
    // NOTE: set: carAudioUpdateEngine gives the player's own car a Doppler pitch too, and carAudioUpdateDoppler takes
    //   the listener as still (no local player's speed subtracted), as if the listener were off the car. Only
    //   carAudioReset writes it (0); nothing found sets it.
    u8 unk_0D;
    FxVec3 listener;  // EVIDENCE: carAudioUpdate's matrix position (the world sounds' setListenerFromCamera). Was unk_10.
    std::vector<CarSound> cars;  // EVIDENCE: the CarSounds (carAudioLoad). Was unk_1C.
    CarSound* playerCar;  // the player's
    EngineSound engine;  // EVIDENCE: the local player's engine (carAudioLoadParams, carAudioUpdateEngine). Was unk_2C.
    CarAudioVoice skids[2];  // EVIDENCE: "SKID_TARMAC", "SKID_DIRT" (carAudioUpdateSkids). Was unk_1FC.
    // EVIDENCE: named "COLLISION_METAL1".."3" and "COLLISION_WOOD1" (the sound names' collisionMetal1..collisionWood1).
    //   Was unk_23C.
    CarAudioVoice collisionVoices[4];
    CarAudioVoice hornVoice;  // EVIDENCE: its name is the sound names' horn ("HORN"); carAudioPlayHorn plays it. Was unk_2BC.
    fx32 gearSpeed[6];  // EVIDENCE: CarParams gearSpeed; carAudioUpdateRpm picks the other cars' gear by it. Was unk_2DC.
    fx32 gearTime[6];  // EVIDENCE: CarParams gearTime. Was unk_2F4.
    s32 minDistance;  // EVIDENCE: the min distance carAudioPlay passes to the world sounds' playAt (5). Was unk_30C.
    s32 maxDistance;  // EVIDENCE: the max distance carAudioPlay passes to the world sounds' playAt (100). Was unk_310.
    s32 unk_314;  // NOTE: only ever set to -1 (constructor, carAudioLoad, carAudioReset); nothing reads it (session 20261217-143328 f15680: the constructor's -1)

    CarAudio();
    ~CarAudio();
};

#include "ov002_car_audio_decls.h"

#endif
