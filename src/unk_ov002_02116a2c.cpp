// Overlay 2, 0x02116a2c..0x0211a91c (.text), 0x0212b754..0x0212b760 (.rodata), 0x0212d4bc..0x0212d5f4 (.data),
// 0x0212e5bc..0x0212e5c0 (.bss): one translation unit, ARM code except 0x021188bc, 0x02118b68 and 0x02118e4c (Thumb).
//
// CarAudio (carAudio, 0x318 bytes, made on first use by its callers): the cars' engine and
// skid sounds. Each car near the player (a std::vector of CarSound) plays an idle and a revving sound
// placed in the world, with a Doppler pitch (0x02116a2c); the player's car plays three engine sounds whose volumes
// follow its rpm through the ranges read from the script "config/caraudio" (0x02118e4c). The functions come in the
// reverse of their order here, then the copies of std::sort and std::vector for the items.
// Names are placeholders except where the code shows what a thing is.
//
// Linked (2026-12-14). Every function, the data and the template copies match as C (0x02117790 since 2026-12-16).
// dsd's 0x02119e10 and 0x0211a188 (4 bytes each) are the last instruction of the two __partition_const_ref copies
// before them (0x378 bytes each here).
#include <nitro/types.h>
#include <nitro/fx/fx.h>
#include <nitro/fx/fx_cp.h>
#include <nitro/fx/fx_vec.h>
#include <nitro/fx/fx_mtx43.h>
#include <stdio.h>
#include <algorithm>
#include <utility>
#include <vector>

// The object has no -1 temporaries (src/unk_020069b8.h).
#define UNK_020069B8_NO_FUNC_02044DB4
#include "unk_020069b8.h"
#include "unk_02053a78.h"
#include "unk_02060a0c.h"

// ---- what the unit uses from elsewhere (dsd's names) ----

typedef NameId<SoundNames> Unk_ov002_02119484_Name;

// The world sounds (src/unk_02063748.cpp); only the slots called here.
struct WorldSoundsBase {
    virtual void vf0();
    virtual void vf1();
    virtual void setListener(const MtxFx43* matrix);
    virtual void setListenerFromCamera(const MtxFx43* cameraMatrix);
    virtual void playAtXyz();
    virtual void playAtMatrix();
    virtual u32 playAt(const Unk_ov002_02119484_Name& name, const VecFx32* pos, s32 minDistance, s32 maxDistance, u8 loop);
    virtual void playWaveAt();
    virtual u32 stop(u32 handle, int fade);
    virtual void stopAll(int fade);
    virtual void setPositionXyz();
    virtual void setPositionMatrix();
    virtual void setPosition(u32 handle, const VecFx32* position);
    virtual void setVolume(u32 handle, int volume);
    virtual void setPitch(u32 handle, int pitch);
    virtual BOOL isValid(u32 handle);
    virtual u32 noHandle();
};

// The sound names (src/unk_0203d16c.cpp's SoundEffectNames, 0x68 bytes, made on first use).
struct SoundEffectNames {
    u8 unk_00[0x10];
    Unk_ov002_02119484_Name collisionMetal1;  // See src/unk_0203ddb0.cpp ("COLLISION_METAL_1"). Was unk_10.
    Unk_ov002_02119484_Name collisionMetal2;  // See src/unk_0203ddb0.cpp ("COLLISION_METAL_2"). Was unk_14.
    Unk_ov002_02119484_Name collisionMetal3;  // See src/unk_0203ddb0.cpp ("COLLISION_METAL_3"). Was unk_18.
    Unk_ov002_02119484_Name collisionWood1;  // See src/unk_0203ddb0.cpp ("COLLISION_WOOD_1"). Was unk_1C.
    u8 unk_20[0x60 - 0x20];
    Unk_ov002_02119484_Name horn;  // See src/unk_0203ddb0.cpp ("HORN"). Was unk_60.
    u8 unk_64[4];

    SoundEffectNames();
};

// EVIDENCE: a view of PlayerCar (rpm, gear). Was Unk_ov002_02119484_CarData.
struct PlayerCarView {
    u8 unk_000[0x284];
    fx32 rpm;  // See src/unk_ov002_0210bdfc.cpp (PlayerCar). Was unk_284.
    s32 gear;  // See src/unk_ov002_0210bdfc.cpp (PlayerCar). Was unk_288.
};

// A player (src/unk_027e0bb4.h).
// EVIDENCE: a view of Player (vehicleName, car, index, speed, active). Was Unk_ov002_02119484_Player.
struct PlayerView {
    void* vtable;
    Unk_020069b8 vehicleName;  // EVIDENCE: Player::vehicleName; carAudioLoad passes it to carAudioLoadParams. Was unk_04.
    u8 unk_08[0x4c - 0x08];
    PlayerCarView* car;  // EVIDENCE: Player::car (its rpm and gear at 0x284/0x288: PlayerCar::rpm, gear). Was unk_4C.
    u32 index;  // EVIDENCE: Player::index. Was unk_50.
    u8 unk_54[0xa0 - 0x54];
    fx32 speed;  // EVIDENCE: Player::speed. Was unk_A0.
    u8 unk_A4[0xac - 0xa4];
    u8 active;  // See src/unk_ov002_02110e00.h. Was unk_AC.
};

// The players (src/unk_ov002_0211fa40.cpp's PlayerManager); only its players vector.
// EVIDENCE: a view of PlayerManager (players). Was Unk_ov002_02119484_Players.
struct PlayerManagerView {
    std::vector<PlayerView*> players;  // See src/unk_ov002_0211fa40.cpp. Was unk_00.
};

// The vehicles' settings (src/unk_020a863c.cpp); only gearSpeed and gearTime are read here.
// EVIDENCE: what VehicleConfig::getCarParams returns (CarParams, src/unk_020ffca8_car.h) as this file reads it: only
//   gearSpeed and gearTime at 0xc4. A view of its own (not CarParams) so the unit's code stays as it is. Was
//   Unk_ov002_02119484_VehicleData.
struct CarAudioVehicleView {
    u8 unk_00[0xc4];
    fx32 gearSpeed[6];
    fx32 gearTime[6];
};

struct VehicleConfig {
    const CarAudioVehicleView* getCarParams(const Unk_020069b8& name);
};

extern "C" {
extern WorldSoundsBase* worldSounds;
extern SoundEffectNames* soundEffectNames;
extern VehicleConfig* vehicleConfig;
extern PlayerManagerView* playerManager;

PlayerView* playerManagerGetLocalPlayer(PlayerManagerView* self);
MtxFx43* getPlayerCarMatrix(PlayerView* self);
}

static inline SoundEffectNames* soundEffectNamesGetInstance() {
    if (soundEffectNames == 0) {
        soundEffectNames = new SoundEffectNames();
    }
    return soundEffectNames;
}

#include <nitro/code32.h>

// The game's vector (each file that uses it has its own copy).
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
    FxVec3& operator=(const FxVec3& o) {
        x = o.x;
        y = o.y;
        z = o.z;
        return *this;
    }
    fx32 dot(const VecFx32& other) const {
        return FX32_CAST(((s64)x * other.x + (s64)y * other.y + (s64)z * other.z + 0x800LL) >> FX32_SHIFT);
    }
    FxVec3& normalize() {
        if (x == 0 && y == 0 && z == 0) {
            x = 0;
            y = 0;
            z = FX32_ONE;
        } else {
            VEC_Normalize(this, this);
        }
        return *this;
    }
};

#define POS(mtx) (*(const VecFx32*)(mtx).m[3])

// ---- the unit ----

// A sound placed in the world, played as one or more handles (one per 127 of volume).
// EVIDENCE: carAudioPlay plays name at a position (the world sounds' playAt) with one handle per 127 of vol; stop
//   silences and releases them. Was Unk_ov002_02119484_Voice.
struct CarAudioVoice {
    Unk_ov002_02119484_Name name;
    u32 h[2];
    u8 loop : 1;
    s32 vol;
    FxVec3 pos;

    CarAudioVoice() {
        loop = 0;
        vol = 0;
        pos.x = 0;
        pos.y = 0;
        pos.z = 0;
        u32 none = worldSounds->noHandle();
        for (int i = 0; i < 2; i++) {
            h[i] = none;
        }
    }

    void stop() {
        WorldSoundsBase* snd = worldSounds;
        int volume = 0;
        int fade = 0;
        for (int i = 0; i < 2; i++) {
            if (snd->isValid(h[i])) {
                snd->setVolume(h[i], volume);
                h[i] = snd->stop(h[i], fade);
            }
        }
        loop = 0;
    }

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

typedef CarAudio Self;
typedef CarSound Car;
typedef CarAudioVoice Voice;

extern "C" {
void carAudioUpdateDoppler(Self* self, Car* car);
void carAudioStopAll(Self* self);
void carAudioFadeOut(Self* self, int frames);
void carAudioFadeIn(Self* self, int frames);
void carAudioPlayHorn(Self* self);
void carAudioPlayBoundsHit(Self* self);
void carAudioPlayCollision(Self* self, s32 collisionVoiceIndex, const VecFx32* offset, fx32 speed, fx32 dot);
void carAudioPlay(Self* self, const VecFx32* pos, Voice* voice, u8 loop);
void carAudioUpdateCar(Self* self, u32 carIndex);
void carAudioUpdateEngine(Self* self, PlayerView* player, EngineSound* engine);
void carAudioUpdateRpm(Self* self, PlayerView* player, BOOL own, Car* car);
void carAudioUpdateSkids(Self* self, BOOL sliding, BOOL onTarmac, BOOL offTarmac);
void carAudioSetRpmFromSpeed(Self* self, u8 rpmFromSpeed);
void carAudioReset(Self* self);
void carAudioUpdate(Self* self, const MtxFx43* mtx);
void carAudioUnload(Self* self);
void carAudioLoad(Self* self);
void carAudioLoadParams(Self* self, EngineSound* engine, Unk_020069b8* name);
s32 carAudioScaleRpm(fx32 rpm, s32 maxRpm);
}

// EVIDENCE: the one CarAudio, made on first use by its callers. Was data_ov002_0212e5bc.
CarAudio* carAudio;

// The skid sounds' names, copied by 0x02118b68.
// EVIDENCE: the skid sounds' names, copied by 0x02118b68. Was Unk_ov002_02119484_SkidNames.
struct SkidSoundNames {
    const char* n[2];
};
static const SkidSoundNames s_skidNames = {{"SKID_TARMAC", "SKID_DIRT"}};

// REVISIT: unused names whose strings are in the ROM's string pool (in this order, after the skids'); the arrays
// themselves are not in the ROM (nothing refers to them, so the link drops them).
static const char* const s_gearNames[6] = {"FIRST", "SECOND", "THIRD", "FOURTH", "FIFTH", "SIXTH"};
static const char* const s_soundNames[4] = {"idle", "low", "med", "high"};
static const char* const s_stageNames[4] = {"start", "sustain", "decay", "release"};
static const char* const s_paramNames[5] = {"MaxVolume", "StartRPM", "SustainRPM", "DecayRPM", "ReleaseRPM"};

// EVIDENCE: 2: CarAudio's load sizes cars to at most this (fewer with fewer players). Was data_ov002_0212d4bc.
static int maxCarSounds = 2;
// EVIDENCE: 1: CarAudio's update gives sounds to at most this many other cars, nearest first. Was data_ov002_0212b75c.
static const int maxOtherCarSounds = 1;

// REVISIT: not inlined into 0x02118e4c in the ROM.
#pragma auto_inline off
// EVIDENCE: a "config/caraudio" rpm (0..1024) as a part of MaxRPM; carAudioLoadParams applies it to every *RPM key.
//   Was func_ov002_02119598.
s32 carAudioScaleRpm(fx32 rpm, s32 maxRpm) {
    return FX_Mul(FX_Div(rpm, 0x400000), (fx32)((maxRpm << FX32_SHIFT) + 0.5)) >> FX32_SHIFT;
}
#pragma auto_inline reset

CarAudio::CarAudio()
    : volume(127), targetVolume(127), fadeStep(0), rpmFromSpeed(0), unk_0D(0), playerCar(0), minDistance(5), maxDistance(100), unk_314(-1) {}

// NOTE: once declared by its callers as extern "C" func_ov002_02119420; src/unk_0203d16c.cpp's CarAudio now declares
// it as this destructor.
CarAudio::~CarAudio() {
    carAudioUnload(this);
}

#include <nitro/codereset.h>

// EVIDENCE: reads the vehicle's entry of "config/caraudio"'s "AudioParams" (MaxRPM, ReverseGear, Gears or one
//   Idle/RevLow/RevMed set) and CarParams' gear speeds and times. Was func_ov002_02118e4c.
void carAudioLoadParams(Self* self, EngineSound* engine, Unk_020069b8* name) {
    engine->v[0].name.assign("CAR_IDLE");
    engine->v[1].name.assign("CAR_LOW");
    engine->v[2].name.assign("CAR_MED");
    for (int gearIndex = 0; gearIndex < 6; gearIndex++) {
        for (int i = 0; i < 3; i++) {
            engine->g[gearIndex].r[i].maxVolume = 0;
            engine->g[gearIndex].r[i].startRpm = 0;
            engine->g[gearIndex].r[i].sustainRpm = 0;
            engine->g[gearIndex].r[i].decayRpm = 10000;
            engine->g[gearIndex].r[i].releaseRpm = 10000;
        }
    }
    const CarAudioVehicleView* car = vehicleConfig->getCarParams(*name);
    for (int i = 0; i < 6; i++) {
        self->gearSpeed[i] = car->gearSpeed[i];
        self->gearTime[i] = car->gearTime[i];
    }
    LuaScriptPtr obj = ScriptLoader::getInstance()->load(ScriptName("config/caraudio"));
    LuaRef params = obj->getGlobal("AudioParams");
    for (LuaRef key = params.first(); key.type != 0; key = params.next(key)) {
        LuaRef val = params.get(key);
        BOOL other = Unk_020069b8(key.toString()) != *name;
        if (other) {
            continue;
        }
        engine->maxRpm = val.getNumber("MaxRPM") >> FX32_SHIFT;
        engine->reverseGear = (val.getNumber("ReverseGear") >> FX32_SHIFT) - 1;
        LuaRef gears = val.get("Gears");
        if (gears.type != 0) {
            u32 n = gears.count();
            u32 i;
            for (i = 0; i < n; i++) {
                LuaRef gear = gears.get((int)i);
                {
                    LuaRef idle = gear.get("Idle");
                    name->c_str();
                    s32 maxRpm = engine->maxRpm;
                    engine->g[i].r[0].maxVolume = idle.getNumber("MaxVolume") >> FX32_SHIFT;
                    engine->g[i].r[0].startRpm = carAudioScaleRpm(idle.getNumber("StartRPM"), maxRpm);
                    engine->g[i].r[0].sustainRpm = carAudioScaleRpm(idle.getNumber("SustainRPM"), maxRpm);
                    engine->g[i].r[0].decayRpm = carAudioScaleRpm(idle.getNumber("DecayRPM"), maxRpm);
                    engine->g[i].r[0].releaseRpm = carAudioScaleRpm(idle.getNumber("ReleaseRPM"), maxRpm);
                }
                {
                    LuaRef low = gear.get("RevLow");
                    name->c_str();
                    s32 maxRpm = engine->maxRpm;
                    engine->g[i].r[1].maxVolume = low.getNumber("MaxVolume") >> FX32_SHIFT;
                    engine->g[i].r[1].startRpm = carAudioScaleRpm(low.getNumber("StartRPM"), maxRpm);
                    engine->g[i].r[1].sustainRpm = carAudioScaleRpm(low.getNumber("SustainRPM"), maxRpm);
                    engine->g[i].r[1].decayRpm = carAudioScaleRpm(low.getNumber("DecayRPM"), maxRpm);
                    engine->g[i].r[1].releaseRpm = carAudioScaleRpm(low.getNumber("ReleaseRPM"), maxRpm);
                }
                {
                    LuaRef med = gear.get("RevMed");
                    name->c_str();
                    s32 maxRpm = engine->maxRpm;
                    engine->g[i].r[2].maxVolume = med.getNumber("MaxVolume") >> FX32_SHIFT;
                    engine->g[i].r[2].startRpm = carAudioScaleRpm(med.getNumber("StartRPM"), maxRpm);
                    engine->g[i].r[2].sustainRpm = carAudioScaleRpm(med.getNumber("SustainRPM"), maxRpm);
                    engine->g[i].r[2].decayRpm = carAudioScaleRpm(med.getNumber("DecayRPM"), maxRpm);
                    engine->g[i].r[2].releaseRpm = carAudioScaleRpm(med.getNumber("ReleaseRPM"), maxRpm);
                }
            }
            for (u32 j = n; j < 6; j++) {
                engine->g[j] = engine->g[n - 1];
            }
        } else {
            {
                LuaRef idle = val.get("Idle");
                name->c_str();
                s32 maxRpm = engine->maxRpm;
                engine->g[0].r[0].maxVolume = idle.getNumber("MaxVolume") >> FX32_SHIFT;
                engine->g[0].r[0].startRpm = carAudioScaleRpm(idle.getNumber("StartRPM"), maxRpm);
                engine->g[0].r[0].sustainRpm = carAudioScaleRpm(idle.getNumber("SustainRPM"), maxRpm);
                engine->g[0].r[0].decayRpm = carAudioScaleRpm(idle.getNumber("DecayRPM"), maxRpm);
                engine->g[0].r[0].releaseRpm = carAudioScaleRpm(idle.getNumber("ReleaseRPM"), maxRpm);
            }
            {
                LuaRef low = val.get("RevLow");
                name->c_str();
                s32 maxRpm = engine->maxRpm;
                engine->g[0].r[1].maxVolume = low.getNumber("MaxVolume") >> FX32_SHIFT;
                engine->g[0].r[1].startRpm = carAudioScaleRpm(low.getNumber("StartRPM"), maxRpm);
                engine->g[0].r[1].sustainRpm = carAudioScaleRpm(low.getNumber("SustainRPM"), maxRpm);
                engine->g[0].r[1].decayRpm = carAudioScaleRpm(low.getNumber("DecayRPM"), maxRpm);
                engine->g[0].r[1].releaseRpm = carAudioScaleRpm(low.getNumber("ReleaseRPM"), maxRpm);
            }
            {
                LuaRef med = val.get("RevMed");
                name->c_str();
                s32 maxRpm = engine->maxRpm;
                engine->g[0].r[2].maxVolume = med.getNumber("MaxVolume") >> FX32_SHIFT;
                engine->g[0].r[2].startRpm = carAudioScaleRpm(med.getNumber("StartRPM"), maxRpm);
                engine->g[0].r[2].sustainRpm = carAudioScaleRpm(med.getNumber("SustainRPM"), maxRpm);
                engine->g[0].r[2].decayRpm = carAudioScaleRpm(med.getNumber("DecayRPM"), maxRpm);
                engine->g[0].r[2].releaseRpm = carAudioScaleRpm(med.getNumber("ReleaseRPM"), maxRpm);
            }
            for (int j = 1; j < 6; j++) {
                engine->g[j] = engine->g[0];
            }
        }
    }
}

// EVIDENCE: sets up the cars' sounds for the race's players, the local player's engine (carAudioLoadParams with its
//   vehicle) and the skid and other sound names; main's sound object (src/unk_0203d16c.cpp) calls it when the race's
//   sounds load. Was func_ov002_02118b68.
void carAudioLoad(Self* self) {
    // REVISIT: declarations in this order and j outside its loop for the ROM's stack slots; the vehicle's name in a
    // struct of one (the struct locals' slots come after the scalars', so it goes below names as in the ROM).
    SoundEffectNames* names;
    PlayerView* own;
    int j;
    struct {
        Unk_020069b8* p;
    } name;
    names = soundEffectNamesGetInstance();
    PlayerManagerView* players = playerManager;
    own = playerManagerGetLocalPlayer(players);
    self->cars.resize(std::min(maxCarSounds, (int)players->players.size()));
    name.p = &own->vehicleName;
    for (u32 i = 0; i < self->cars.size(); i++) {
        Car* car = &self->cars[i];
        car->playerIndex = -1;
        car->rpm = 0;
        car->gear = 0;
        car->dopplerPitch = 0;
        car->position.x = 0;
        car->position.y = 0;
        car->position.z = 0;
        car->sounds.smoothedSpeed = 0;
        car->sounds.idling = 1;
        car->sounds.revVolume = 0;
        car->sounds.unk_4C = 0;
        car->sounds.setNames("CAR_IDLE", "CAR_MED");
        if (i != self->cars.size() - 1) {
            carAudioPlay(self, &car->position, &car->sounds.v[0], TRUE);
        }
    }
    self->playerCar = &self->cars[self->cars.size() - 1];
    self->playerCar->playerIndex = own->index;
    carAudioLoadParams(self, &self->engine, name.p);
    SkidSoundNames skids = s_skidNames;
    for (j = 0; j < 2; j++) {
        char buf[0x100];
        snprintf(buf, sizeof(buf), "%s", skids.n[j]);
        self->skids[j].name.assign(buf);
    }
    self->collisionVoices[0].name = names->collisionMetal1;
    self->collisionVoices[0].vol = 0;
    self->collisionVoices[1].name = names->collisionMetal2;
    self->collisionVoices[1].vol = 0;
    self->collisionVoices[2].name = names->collisionMetal3;
    self->collisionVoices[2].vol = 0;
    self->collisionVoices[3].name = names->collisionWood1;
    self->collisionVoices[3].vol = 0;
    self->unk_314 = -1;
    self->hornVoice.name = names->horn;
    self->hornVoice.vol = 0;
}

// EVIDENCE: stops every sound and empties the cars; the destructor and main's sound object call it. Was
//   func_ov002_021188bc.
void carAudioUnload(Self* self) {
    for (u32 k = 0; k < self->cars.size(); k++) {
        Car& car = self->cars[k];
        for (u32 i = 0; i < 2; i++) {
            car.sounds.v[i].stop();
        }
    }
    self->cars.clear();
    for (u32 i = 0; i < 3; i++) {
        self->engine.v[i].stop();
    }
    for (int i = 0; i < 2; i++) {
        self->skids[i].stop();
    }
    for (int i = 0; i < 4; i++) {
        self->collisionVoices[i].stop();
    }
    self->hornVoice.stop();
    self->playerCar = 0;
}

#include <nitro/code32.h>

// EVIDENCE: main's sound object calls it every frame with the listener's matrix: the fade, the nearest cars'
//   sounds, the player's engine, the skids. Was func_ov002_02118114.
void carAudioUpdate(Self* self, const MtxFx43* mtx) {
    WorldSoundsBase* snd = worldSounds;
    snd->setListenerFromCamera(mtx);
    self->listener.x = mtx->m[3][0];
    self->listener.y = mtx->m[3][1];
    self->listener.z = mtx->m[3][2];
    if (self->fadeStep != 0) {
        if (self->targetVolume > self->volume) {
            self->volume += self->fadeStep;
            if (self->volume > self->targetVolume) {
                self->volume = self->targetVolume;
            }
        } else {
            self->volume -= self->fadeStep;
            if (self->volume < self->targetVolume) {
                self->volume = self->targetVolume;
            }
        }
        if (self->volume == self->targetVolume) {
            self->fadeStep = 0;
        }
    }
    PlayerManagerView* players = playerManager;
    PlayerView* own = playerManagerGetLocalPlayer(players);
    u32 ownIndex = own->index;
    std::pair<fx64, int> dist[8];
    u32 n = players->players.size();
    for (u32 i = 0; i < n; i++) {
        const VecFx32& carPos = POS(*getPlayerCarMatrix(players->players[i]));
        FxVec3 toCar(carPos.x - self->listener.x, carPos.y - self->listener.y, carPos.z - self->listener.z);
        fx64 sum = 0;
        sum += ((fx64)toCar.x * toCar.x + 0x800LL) >> FX32_SHIFT;
        sum += ((fx64)toCar.y * toCar.y + 0x800LL) >> FX32_SHIFT;
        sum += ((fx64)toCar.z * toCar.z + 0x800LL) >> FX32_SHIFT;
        dist[i] = std::make_pair(sum, (int)i);
    }
    std::sort(dist, dist + n);
    int last = n - 1;
    int max = std::min(maxOtherCarSounds, last);
    u32 count = 0;
    Car* nextCar = &self->cars[0];
    for (u32 i = 0; i < n; i++) {
        u32 idx = dist[i].second;
        if (ownIndex != idx && players->players[idx]->active) {
            (nextCar++)->playerIndex = idx;
            count++;
        }
        if (nextCar == &self->cars[0] + max) {
            break;
        }
    }
    for (u32 i = 0; i < count; i++) {
        Car* car = &self->cars[i];
        const VecFx32& carPos = POS(*getPlayerCarMatrix(players->players[car->playerIndex]));
        car->position.x = carPos.x;
        car->position.y = carPos.y;
        car->position.z = carPos.z;
        carAudioUpdateCar(self, i);
    }
    for (u32 i = count; i < maxOtherCarSounds; i++) {
        Car* car = &self->cars[i];
        if (snd->isValid(car->sounds.v[0].h[0])) {
            car->sounds.v[1].stop();
        }
        if (snd->isValid(car->sounds.v[1].h[0])) {
            car->sounds.v[1].stop();
        }
    }
    const MtxFx43* ownMatrix = getPlayerCarMatrix(own);
    self->playerCar->position = FxVec3(ownMatrix->m[3][0] + FX_Mul(ownMatrix->m[2][0], 0x19a), ownMatrix->m[3][1] + FX_Mul(ownMatrix->m[2][1], 0x19a),
                                            ownMatrix->m[3][2] + FX_Mul(ownMatrix->m[2][2], 0x19a));
    carAudioUpdateEngine(self, own, &self->engine);
    for (int i = 0; i < 2; i++) {
        Car* car = self->playerCar;
        WorldSoundsBase* worldSounds_ = worldSounds;
        for (int j = 0; j < 2; j++) {
            if (worldSounds_->isValid(self->skids[i].h[j])) {
                if (self->skids[i].vol >= self->volume) {
                    worldSounds_->setVolume(self->skids[i].h[j], self->volume);
                }
                FxVec3 soundPos(car->position.x + self->skids[i].pos.x, car->position.y + self->skids[i].pos.y, car->position.z + self->skids[i].pos.z);
                worldSounds_->setPosition(self->skids[i].h[j], &soundPos);
            }
        }
    }
    for (int i = 0; i < 4; i++) {
        Car* car = self->playerCar;
        WorldSoundsBase* worldSounds_ = worldSounds;
        for (int j = 0; j < 2; j++) {
            if (worldSounds_->isValid(self->collisionVoices[i].h[j])) {
                if (self->collisionVoices[i].vol >= self->volume) {
                    worldSounds_->setVolume(self->collisionVoices[i].h[j], self->volume);
                }
                FxVec3 soundPos(car->position.x + self->collisionVoices[i].pos.x, car->position.y + self->collisionVoices[i].pos.y, car->position.z + self->collisionVoices[i].pos.z);
                worldSounds_->setPosition(self->collisionVoices[i].h[j], &soundPos);
            }
        }
    }
    {
        Car* car = self->playerCar;
        WorldSoundsBase* worldSounds_ = worldSounds;
        for (int j = 0; j < 2; j++) {
            if (worldSounds_->isValid(self->hornVoice.h[j])) {
                if (self->hornVoice.vol >= self->volume) {
                    worldSounds_->setVolume(self->hornVoice.h[j], self->volume);
                }
                FxVec3 soundPos(car->position.x + self->hornVoice.pos.x, car->position.y + self->hornVoice.pos.y, car->position.z + self->hornVoice.pos.z);
                worldSounds_->setPosition(self->hornVoice.h[j], &soundPos);
            }
        }
    }
}

// EVIDENCE: stops every sound and puts the volume and the cars back; raceTrackRestart and raceTrackResetToStart call
//   it. Was func_ov002_02118028.
void carAudioReset(Self* self) {
    carAudioStopAll(self);
    self->volume = 127;
    self->targetVolume = 127;
    self->fadeStep = 0;
    self->rpmFromSpeed = 0;
    self->unk_0D = 0;
    self->minDistance = 5;
    self->maxDistance = 100;
    self->unk_314 = -1;
    for (u32 i = 0; i < self->cars.size(); i++) {
        Car* car = &self->cars[i];
        car->playerIndex = -1;
        car->rpm = 0;
        car->gear = 0;
        car->dopplerPitch = 0;
        car->position.x = 0;
        car->position.y = 0;
        car->position.z = 0;
        car->sounds.smoothedSpeed = 0;
        car->sounds.idling = 1;
        car->sounds.revVolume = 0;
        car->sounds.unk_4C = 0;
        if (i != self->cars.size() - 1) {
            carAudioPlay(self, &car->position, &car->sounds.v[0], TRUE);
        }
    }
    self->playerCar->playerIndex = playerManagerGetLocalPlayer(playerManager)->index;
}

// EVIDENCE: sets rpmFromSpeed; LocalPlayer::reset passes 0. Was func_ov002_02118020.
void carAudioSetRpmFromSpeed(Self* self, u8 rpmFromSpeed) {
    self->rpmFromSpeed = rpmFromSpeed;
}

// REVISIT: the world sounds read through an inline getter here only (the ROM's registers; a plain read of
// worldSounds gives the same code with three registers rotated).
static inline WorldSoundsBase* worldSoundsGetInstance() {
    return worldSounds;
}

// EVIDENCE: LocalPlayer::update passes whether the car slides on the ground and its wheels' surfaces; it fades
//   skids[0] (tarmac) and skids[1] (dirt) in or out. Was func_ov002_02117d08.
void carAudioUpdateSkids(Self* self, BOOL sliding, BOOL onTarmac, BOOL offTarmac) {
    WorldSoundsBase* snd = worldSoundsGetInstance();
    if (sliding) {
        if (onTarmac) {
            self->skids[0].vol += 18;
            if (self->skids[0].vol > self->volume) {
                self->skids[0].vol = self->volume;
            }
            if (!snd->isValid(self->skids[0].h[0])) {
                self->skids[0].vol = 0;
                carAudioPlay(self, &self->playerCar->position, &self->skids[0], TRUE);
            } else {
                snd->setVolume(self->skids[0].h[0], self->skids[0].vol);
            }
        }
        if (offTarmac) {
            self->skids[1].vol += 18;
            if (self->skids[1].vol > self->volume >> 2) {
                self->skids[1].vol = self->volume >> 2;
            }
            if (!snd->isValid(self->skids[1].h[0])) {
                self->skids[1].vol = 0;
                carAudioPlay(self, &self->playerCar->position, &self->skids[1], TRUE);
            } else {
                snd->setVolume(self->skids[1].h[0], self->skids[1].vol);
            }
        }
    }
    if (!sliding || !onTarmac) {
        if (snd->isValid(self->skids[0].h[0])) {
            self->skids[0].vol -= 18;
            if (self->skids[0].vol <= 0) {
                self->skids[0].stop();
                self->skids[0].vol = 0;
            } else {
                snd->setVolume(self->skids[0].h[0], self->skids[0].vol);
            }
        }
    }
    if (!sliding || !offTarmac) {
        if (snd->isValid(self->skids[1].h[0])) {
            self->skids[1].vol -= 18;
            if (self->skids[1].vol <= 0) {
                self->skids[1].stop();
                self->skids[1].vol = 0;
            } else {
                snd->setVolume(self->skids[1].h[0], self->skids[1].vol);
            }
        }
    }
}

// EVIDENCE: the car's rpm and gear: the player's from its car (rpm, gear), the others' made up from their speed and
//   gearSpeed. Was func_ov002_02117b60.
void carAudioUpdateRpm(Self* self, PlayerView* player, BOOL own, Car* car) {
    if (own) {
        car->rpm = player->car->rpm >> FX32_SHIFT;
        car->gear = player->car->gear;
        return;
    }
    fx32 smoothed = car->sounds.smoothedSpeed + FX_Mul(player->speed - car->sounds.smoothedSpeed, 41);
    car->sounds.smoothedSpeed = smoothed;
    if (smoothed < 0x19a) {
        car->gear = 0;
        car->rpm = 7000;
    } else {
        car->gear = 6;
        for (int i = 0; i < 6; i++) {
            if (smoothed < self->gearSpeed[i]) {
                car->gear = i + 1;
                break;
            }
        }
        s32 gear = car->gear;
        // REVISIT: unsigned indexes (the ROM does not fold the -1 and -2 into the offset).
        fx32 hi = self->gearSpeed[(u32)(gear - 1)];
        fx32 lo = gear == 1 ? 0 : self->gearSpeed[(u32)(gear - 2)];
        fx32 fraction = hi - lo == 0 ? 0 : FX_Div(smoothed - lo, hi - lo);
        s32 target = (FX_Mul(fraction, 2000 << FX32_SHIFT) + (7000 << FX32_SHIFT)) >> FX32_SHIFT;
        fx32 k = 0x800;
        if (car->gear > 1 && target <= car->rpm) {
            k = 0x333;
        }
        car->rpm = car->rpm + FX_Mul(target - car->rpm, k);
    }
    car->rpm = car->rpm < 800 ? 800 : car->rpm - 800;
    car->sounds.unk_4C = car->gear;
    car->sounds.idling = car->sounds.unk_4C == 0;
}

// Plays the player's engine: the three ranges' sounds follow the rpm (the gear's ranges), placed at the car.
// REVISIT: the car's first if/else reads self->playerCar itself, not `car` (the same code). With `car` there the car
// and the range pointer (the compiler's induction variable for engine->g[gear].r[i]) swap r7/r8; with a getter for
// the car it comes out the same. Found 2026-12-16 among ~1,800 variants (docs/2026-11-30_mwcc_compiler_behaviour.md).
// EVIDENCE: plays the local player's engine sounds by rpm within the gear's EngineSoundRanges. Was
//   func_ov002_02117790.
void carAudioUpdateEngine(Self* self, PlayerView* player, EngineSound* engine) {
    s32 rpm;
    WorldSoundsBase* snd = worldSounds;
    Car* car = self->playerCar;
    if (!self->unk_0D) {
        self->playerCar->dopplerPitch = 0;
    } else {
        carAudioUpdateDoppler(self, self->playerCar);
    }
    carAudioUpdateRpm(self, player, self->rpmFromSpeed == 0, car);
    s32 gear = engine->reverseGear;
    s32 carGear = car->gear;
    if (carGear >= 0) {
        if (carGear > 0) {
            carGear--;
        }
        if (carGear >= 6) {
            carGear = 5;
        }
        gear = carGear;
    }
    rpm = engine->maxRpm;
    if (car->rpm <= rpm) {
        rpm = car->rpm;
    }
    for (u32 i = 0; i < 3; i++) {
        EngineSoundRange* range = &engine->g[gear].r[i];
        Voice* voice = &engine->v[i];
        if (rpm > range->releaseRpm || rpm < range->startRpm) {
            voice->vol = 0;
            voice->stop();
        } else if (!snd->isValid(voice->h[0])) {
            carAudioPlay(self, &self->playerCar->position, voice, TRUE);
        }
        if (snd->isValid(voice->h[0])) {
            if (rpm < range->sustainRpm) {
                s32 vol = range->maxVolume * (rpm - range->startRpm) / (range->sustainRpm - range->startRpm);
                if (vol > self->volume) {
                    vol = self->volume;
                }
                snd->setVolume(voice->h[0], vol);
                voice->vol = vol;
            } else if (rpm > range->decayRpm) {
                s32 vol = range->maxVolume * (range->releaseRpm - rpm) / (range->releaseRpm - range->decayRpm);
                if (vol > self->volume) {
                    vol = self->volume;
                }
                snd->setVolume(voice->h[0], vol);
                voice->vol = vol;
            } else if (range->maxVolume > self->volume) {
                if (voice->vol != self->volume) {
                    snd->setVolume(voice->h[0], self->volume);
                }
                voice->vol = self->volume;
            } else {
                if (voice->vol != range->maxVolume) {
                    snd->setVolume(voice->h[0], range->maxVolume);
                }
                voice->vol = range->maxVolume;
            }
            snd->setPitch(voice->h[0], voice->vol * 3 + self->playerCar->dopplerPitch);
        }
        WorldSoundsBase* worldSounds_ = worldSounds;
        for (int j = 0; j < 2; j++) {
            if (worldSounds_->isValid(voice->h[j])) {
                if (voice->vol >= self->volume) {
                    worldSounds_->setVolume(voice->h[j], self->volume);
                }
                FxVec3 soundPos(car->position.x + voice->pos.x, car->position.y + voice->pos.y, car->position.z + voice->pos.z);
                worldSounds_->setPosition(voice->h[j], &soundPos);
            }
        }
    }
}

// EVIDENCE: plays car carIndex's idle or revving sound by its rpm, with its Doppler pitch. Was func_ov002_0211730c.
void carAudioUpdateCar(Self* self, u32 carIndex) {
    Car* car = &self->cars[carIndex];
    WorldSoundsBase* snd = worldSounds;
    carAudioUpdateRpm(self, playerManager->players[car->playerIndex], FALSE, car);
    carAudioUpdateDoppler(self, car);
    if (car->sounds.idling) {
        if (car->sounds.revVolume == 0 && snd->isValid(car->sounds.v[1].h[0])) {
            car->sounds.v[1].stop();
        }
        if (!snd->isValid(car->sounds.v[0].h[0])) {
            carAudioPlay(self, &car->position, &car->sounds.v[0], TRUE);
            snd->setPitch(car->sounds.v[1].h[0], car->dopplerPitch);
        }
        if (car->sounds.revVolume != 0) {
            car->sounds.revVolume--;
            if (car->sounds.revVolume < 0) {
                car->sounds.revVolume = 0;
            }
        }
    } else {
        s32 pitch = car->rpm * 800 / 8200 - 500;
        if (pitch > 300) {
            pitch = 300;
        }
        if (snd->isValid(car->sounds.v[1].h[0])) {
            snd->setPitch(car->sounds.v[1].h[0], pitch + car->dopplerPitch);
        } else {
            carAudioPlay(self, &car->position, &car->sounds.v[1], TRUE);
        }
        if (car->sounds.revVolume != self->volume) {
            car->sounds.revVolume++;
            if (car->sounds.revVolume > self->volume) {
                car->sounds.revVolume = self->volume;
            }
        }
    }
    for (int k = 0; k < 2; k++) {
        WorldSoundsBase* sounds = worldSounds;
        for (int j = 0; j < 2; j++) {
            if (sounds->isValid(car->sounds.v[k].h[j])) {
                if (car->sounds.v[k].vol >= self->volume) {
                    sounds->setVolume(car->sounds.v[k].h[j], self->volume);
                }
                FxVec3 position(car->position.x + car->sounds.v[k].pos.x, car->position.y + car->sounds.v[k].pos.y,
                                   car->position.z + car->sounds.v[k].pos.z);
                sounds->setPosition(car->sounds.v[k].h[j], &position);
            }
        }
    }
    snd->setVolume(car->sounds.v[1].h[0], FX_Mul(car->sounds.revVolume, FX32_ONE));
    if (!snd->isValid(car->sounds.v[0].h[0])) {
        return;
    }
    snd->setVolume(car->sounds.v[0].h[0], FX_Mul(self->volume - car->sounds.revVolume / 2, FX32_ONE));
    snd->setPitch(car->sounds.v[0].h[0], car->dopplerPitch);
    if (car->sounds.revVolume != self->volume) {
        return;
    }
    if (!snd->isValid(car->sounds.v[0].h[0])) {
        return;
    }
    car->sounds.v[0].stop();
}

// EVIDENCE: starts voice at pos (the world sounds' playAt), one handle per 127 of volume. Was func_ov002_021171c4.
void carAudioPlay(Self* self, const VecFx32* pos, Voice* voice, u8 loop) {
    WorldSoundsBase* snd = worldSounds;
    voice->loop = loop;
    // REVISIT: n declared before vol (the ROM's registers).
    int n;
    s32 vol = voice->vol;
    if (vol > 127) {
        n = vol / 127;
        for (int i = 0; i < n; i++) {
            int full = 127;
            voice->h[i] = snd->playAt(voice->name, pos, self->minDistance, self->maxDistance, loop);
            if (vol > 127) {
                snd->setVolume(voice->h[i], full);
                vol -= 127;
            } else {
                snd->setVolume(voice->h[i], vol);
            }
        }
        return;
    }
    voice->h[0] = snd->playAt(voice->name, pos, self->minDistance, self->maxDistance, loop);
    snd->setVolume(voice->h[0], voice->vol);
}

// EVIDENCE: plays collision voice collisionVoiceIndex (LocalPlayer::update picks it at random when CarPhysics collided is set),
//   louder with the speed and the angle; the voices are the "COLLISION_*" sounds. offset (the voice's pos) is the
//   collision point less the car's position, times 5 (LocalPlayer::update). Was carAudioPlayCollision.
void carAudioPlayCollision(Self* self, s32 collisionVoiceIndex, const VecFx32* offset, fx32 speed, fx32 dot) {
    WorldSoundsBase* snd = worldSounds;
    fx32 absDot;
    fx32 k;
    if (snd->isValid(self->collisionVoices[collisionVoiceIndex].h[0])) {
        return;
    }
    absDot = dot < 0 ? -dot : dot;
    k = FX_Mul(speed, 51);
    s32 vol = (FX_Mul(absDot, 0x3f8000) >> FX32_SHIFT) * (FX_Mul(k, 0x3f8000) >> FX32_SHIFT) / 127;
    if (vol < 32) {
        vol = 32;
    } else if (vol > 254) {
        vol = 254;
    }
    Voice& collisionVoice = self->collisionVoices[collisionVoiceIndex];
    collisionVoice.vol = vol;
    if (collisionVoice.vol > self->volume) {
        collisionVoice.vol = self->volume;
    }
    carAudioPlay(self, &self->playerCar->position, &collisionVoice, FALSE);
    collisionVoice.pos.x = offset->x;
    collisionVoice.pos.y = offset->y;
    collisionVoice.pos.z = offset->z;
    s32 pitch = FX_Mul(k, 600 << FX32_SHIFT) >> FX32_SHIFT;
    if (pitch > 600 << FX32_SHIFT) {
        pitch = 600 << FX32_SHIFT;
    }
    // REVISIT: a do/while (a for loop gives the sound manager, `speed` and `k` other registers: r7/r9/r8 against
    // the ROM's r9/r7/r8).
    int i = 0;
    do {
        if (snd->isValid(collisionVoice.h[i])) {
            snd->setPitch(collisionVoice.h[i], pitch);
        }
    } while (++i < 2);
}

// EVIDENCE: plays collision voice 0 ("COLLISION_METAL1") at full volume; LocalPlayer::update calls it when
//   CarPhysics atBounds and the car moved fast, with carRumbleOnImpact. Was func_ov002_02116f7c.
void carAudioPlayBoundsHit(Self* self) {
    WorldSoundsBase* snd = worldSounds;
    Voice& collisionVoice = self->collisionVoices[0];
    if (snd->isValid(collisionVoice.h[0])) {
        return;
    }
    collisionVoice.vol = 254;
    if (collisionVoice.vol > self->volume) {
        collisionVoice.vol = self->volume;
    }
    carAudioPlay(self, &self->playerCar->position, &collisionVoice, FALSE);
    collisionVoice.pos.x = 0;
    collisionVoice.pos.y = 0;
    collisionVoice.pos.z = 0;
}

// EVIDENCE: plays hornVoice (the sound "HORN", src/unk_0203ddb0.cpp) at the player's car unless it is still
//   playing; updateRace calls it when raceTrack's hornKey (0x100, PAD_BUTTON_R) is pressed. Was func_ov002_02116f0c.
//   Workbench session 20261217-122327 (StadiumA1, R pressed from f7528): called once at f7528 from updateRace
//   (site 0x01fffde4, r1 still 0x100: the key), then WorldSounds::isValid and carAudioPlay; L pressed at f7538..7542
//   did not call it. The horn sound itself was not listened to.
void carAudioPlayHorn(Self* self) {
    WorldSoundsBase* snd = worldSounds;
    Voice& hornVoice = self->hornVoice;
    if (snd->isValid(hornVoice.h[0])) {
        return;
    }
    hornVoice.vol = 127;
    if (hornVoice.vol > self->volume) {
        hornVoice.vol = self->volume;
    }
    carAudioPlay(self, &self->playerCar->position, &hornVoice, FALSE);
}

// EVIDENCE: the volume goes to 127 over frames frames (fadeStep); RaceState (src/unk_020052cc.cpp) calls it. Was
//   func_ov002_02116ee4.
void carAudioFadeIn(Self* self, int frames) {
    self->targetVolume = 127;
    if (frames == 0) {
        self->fadeStep = 127;
        return;
    }
    self->fadeStep = 127 / frames;
}

// EVIDENCE: the volume goes to 0 over frames frames (fadeStep). Was
//   func_ov002_02116eb4.
void carAudioFadeOut(Self* self, int frames) {
    self->targetVolume = 0;
    if (frames == 0) {
        self->fadeStep = 127;
        return;
    }
    self->fadeStep = 127 / frames;
}

// EVIDENCE: stops every voice (skids, the four at 0x23c, the engine, the cars'). Was func_ov002_02116b74.
void carAudioStopAll(Self* self) {
    for (int i = 0; i < 2; i++) {
        self->skids[i].stop();
    }
    for (int i = 0; i < 4; i++) {
        self->collisionVoices[i].stop();
    }
    for (int i = 0; i < 3; i++) {
        self->engine.v[i].stop();
    }
    for (u32 k = 0; k < self->cars.size(); k++) {
        for (int i = 0; i < 2; i++) {
            self->cars[k].sounds.v[i].stop();
        }
    }
}

// EVIDENCE: the car's dopplerPitch from its speed along the line to the listener (0x157000 = the speed of sound
//   in the formula). Was func_ov002_02116a2c.
void carAudioUpdateDoppler(Self* self, Car* car) {
    PlayerManagerView* players = playerManager;
    fx32 base = self->unk_0D ? 0 : playerManagerGetLocalPlayer(players)->speed;
    PlayerView* player = players->players[car->playerIndex];
    fx32 rel = player->speed - base;
    const VecFx32& pos = POS(*getPlayerCarMatrix(player));
    FxVec3 toListener(self->listener.x - pos.x, self->listener.y - pos.y, self->listener.z - pos.z);
    toListener.normalize();
    FxVec3 dir(toListener);
    const FxVec3& fwd = *(const FxVec3*)getPlayerCarMatrix(player)->m[2];
    fx32 approach = FX_Mul(rel, fwd.dot(dir));
    fx32 den = 0x157000 - approach;
    fx32 ratio = den == 0 ? 0 : FX_Div(0x157000, den);
    car->dopplerPitch = (ratio - FX32_ONE) >> 2;
}
