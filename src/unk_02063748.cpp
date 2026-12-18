// 0x02063748..0x0206472c (.text), 0x020dee88..0x020def34 (.data), DTCM 0x027e0060..0x027e0128 (.data) and
// 0x027e088c (.bss, since 2026-12-10, docs/2026-12-10_dtcm_notes.md): one translation unit, Thumb.
//
// The object behind worldSounds: 64 sounds placed in the world, each played through the sound object
// (soundSystem, src/unk_02060e30.cpp) with its volume and pan worked out each frame from where it is relative to
// a listener matrix (listener). They are slots of the same pool template the sound object uses (SlotPool,
// src/unk_027e050c.h), here of 64 entries with a constructor; ids are (serial, slot, type 3). The interface
// WorldSoundsBase has all its slots pure; WorldSoundsHolder under it keeps worldSounds pointing at the one object, as
// SoundSystemHolder does for the sound object. The object's functions come in the reverse of their order here, then
// the copies of the inline functions and templates they need.
// Names are placeholders except where an EVIDENCE comment gives the reason for one.
#include <nitro.h>

// The object has no -1 temporaries (src/unk_020069b8.h).
#define UNK_020069B8_NO_FUNC_02044DB4

// ---- WorldSoundsHolder (vtable 0x020def2c): keeps worldSounds pointing at the object while it lives ----
// REVISIT: defined before the sound object's headers (so before the pool's template) only because that gives the
// ROM's order of the copies (its D1 after the pool's first members), as SoundSystemHolder in src/unk_027e050c.h; where
// the original had it is not known.

struct WorldSoundsBase;
extern WorldSoundsBase* worldSounds;

// EVIDENCE: sets worldSounds to the object in its constructor and clears it in its destructor (WorldSoundsHolder<WorldSoundsBase>, vtable 0x020def24), as the other *Holder templates. Was Unk_020def2c_T.
template <class T>
struct WorldSoundsHolder {
    WorldSoundsHolder() { worldSounds = (T*)this; }
    virtual ~WorldSoundsHolder() { worldSounds = 0; }
};

#include "unk_020ded30.h"
#include "unk_020567e0.h"

// The sound object (soundSystem is the same object through its interface).
extern SoundSystem* soundSystemObject;

// ---- the placed sounds ----

// An id: a serial number, the slot and the type (3).
// EVIDENCE: what playAtXyz returns and the other slots take as the handle of a WorldSound. Was Unk_02063748_Id.
struct WorldSoundId {
    s32 serial : 21;
    s32 slot : 8;
    s32 type : 3;

    bool operator==(const WorldSoundId& o) const { return *(u32*)this == *(u32*)&o; }
};

// A placed sound (0x34 bytes): its links in the pool's lists, then the sound.
// EVIDENCE: a sound at a position whose volume and pan follow the listener (updateVolumes). Was Unk_02063748_E.
struct WorldSound {
    u32 next;
    u32 prev;
    FxVec3 position;  // EVIDENCE: the position playAtXyz/setPositionXyz set (zero when made); the distance to the listener is from it. Was unk_08.
    Unk_02060e30_Name name;  // EVIDENCE: the name playAtXyz/playWaveAt are given. Was unk_14.
    s32 minDistance;  // EVIDENCE: nearer than this: full volume (updateVolumes). Was unk_18.
    s32 maxDistance;  // EVIDENCE: farther than this: silent, a non-loop sound stopped (updateVolumes). Was unk_1C.
    fx32 falloff;  // EVIDENCE: 0x40000000 / (maxDistance - minDistance), the volume's slope. Was unk_20.
    u32 handle;  // EVIDENCE: the sound system's handle of the play. Was unk_24.
    WorldSoundId id;  // EVIDENCE: the id playAtXyz returns as the handle. Was unk_28.
    u8 loop : 1;  // EVIDENCE: playAtXyz's flag (SoundSourceHandler passes TRUE): kept and restarted when in reach again, else stopped once done. Was unk_2C_0.
    u8 unk_2C_1 : 1;
    u8 isWave : 1;  // EVIDENCE: set by playWaveAt; started with the sound system's playWave (startAudible). Was unk_2C_2.
    s8 volume;  // EVIDENCE: setVolume clamps it to 0..127. Was unk_2D.
    s8 heardVolume;  // EVIDENCE: volume less the distance's falloff, set with setVolume each frame. Was unk_2E.
    s8 pan;  // EVIDENCE: given to the sound system's setPan each frame. Was unk_2F.
    u32 waveIndex;  // EVIDENCE: playWaveAt's index, given to playWave. Was unk_30.

    WorldSound();
    ~WorldSound();
};

typedef SlotPool<WorldSound, 64> Unk_02063748_Pool;

// An id as the handle the functions take.
// REVISIT: updateVolumes passes its ids to stop through this, by value, only because the ROM copies the id to a
// stack temporary for each call; the original may have stored handles, not ids.
static inline u32 Unk_02063748_handle(WorldSoundId id) {
    return *(u32*)&id;
}

// ---- WorldSoundsBase (vtable 0x020deee0), on WorldSoundsHolder ----
// EVIDENCE: the interface behind the global worldSounds: sounds placed at a position (playAt..), heard from a
//   listener matrix; SoundSourceHandler ("SoundSource" track objects) and CarAudio play through it. Slot names: each
//   one's code in WorldSounds below. Was Unk_020f35d4.

struct WorldSoundsBase : WorldSoundsHolder<WorldSoundsBase> {
    virtual void setListener(const MtxFx43* matrix) = 0;  // EVIDENCE: copies the matrix into listener. Was vf2.
    virtual void setListenerFromCamera(const MtxFx43* cameraMatrix) = 0;  // EVIDENCE: inverts a camera matrix into listener (carAudioUpdate passes the race camera's). Was vf3.
    virtual u32 playAtXyz(const Unk_02060e30_Name& name, fx32 x, fx32 y, fx32 z, s32 minDistance, s32 maxDistance, u8 loop) = 0;  // EVIDENCE: takes a free slot for the name at x, y, z with a min/max distance; returns its id. Was vf4.
    virtual u32 playAtMatrix(const Unk_02060e30_Name& name, const MtxFx43* matrix, s32 min, s32 max, u8 flag) = 0;  // EVIDENCE: playAtXyz at the matrix's translation. Was vf5.
    virtual u32 playAt(const Unk_02060e30_Name& name, const VecFx32* pos, s32 minDistance, s32 maxDistance, u8 loop) = 0;  // EVIDENCE: playAtXyz at the vector; SoundSourceHandler plays a track's "Sample" with it, CarAudio its engine sounds. Was vf6.
    virtual u32 playWaveAt(const Unk_02060e30_Name& name, u32 index, const VecFx32* position, s32 min, s32 max) = 0;  // EVIDENCE: as playAtXyz, played with the sound system's playWave(index). Was vf7.
    virtual u32 stop(u32 handle, int fade) = 0;  // EVIDENCE: the sound system's stop of the sound's handle, the slot freed. Was vf8.
    virtual void stopAll(int fade) = 0;  // EVIDENCE: stops and frees every slot. Was vf9.
    virtual void setPositionXyz(u32 handle, fx32 x, fx32 y, fx32 z) = 0;  // EVIDENCE: sets the slot's position. Was vf10.
    virtual void setPositionMatrix(u32 handle, const MtxFx43* matrix) = 0;  // EVIDENCE: setPositionXyz with the matrix's translation. Was vf11.
    virtual void setPosition(u32 handle, const VecFx32* position) = 0;  // EVIDENCE: setPositionXyz with the vector. Was vf12.
    virtual void setVolume(u32 handle, int volume) = 0;  // EVIDENCE: the slot's volume, clamped to 0..127 (the sound system's setVolume for other ids). Was vf13.
    virtual void setPitch(u32 handle, int pitch) = 0;  // EVIDENCE: the sound system's setPitch of the slot's handle. Was vf14.
    virtual BOOL isValid(u32 handle) = 0;  // EVIDENCE: whether an id is still its slot's (the sound system's isValid for other ids). Was vf15.
    virtual u32 noHandle() = 0;  // EVIDENCE: the sound system's noHandle. Was vf16.
};

// ---- WorldSounds (vtable 0x020dee90) ----
// EVIDENCE: the one WorldSoundsBase NitroMain makes and updates each frame: 64 WorldSound slots. Was Unk_020dee90.

struct WorldSounds : WorldSoundsBase {
    s32 playingCount;  // EVIDENCE: up when a sound starts, down when one stops; at most 8 start (startAudible). Was unk_04.
    Unk_02063748_Pool sounds;  // EVIDENCE: the pool of 64 placed sounds. Was unk_08.
    u32 nextSerial;  // EVIDENCE: the serial of the next sound's id (alloc). Was unk_D08.
    MtxFx43 listener;  // EVIDENCE: setListener copies it; setListenerFromCamera inverts a camera matrix into it. Was unk_D0C.

    WorldSounds();
    virtual ~WorldSounds();
    virtual void setListener(const MtxFx43* matrix);
    virtual void setListenerFromCamera(const MtxFx43* cameraMatrix);
    virtual u32 playAtXyz(const Unk_02060e30_Name& name, fx32 x, fx32 y, fx32 z, s32 minDistance, s32 maxDistance, u8 loop);
    virtual u32 playAtMatrix(const Unk_02060e30_Name& name, const MtxFx43* matrix, s32 min, s32 max, u8 flag);
    virtual u32 playAt(const Unk_02060e30_Name& name, const VecFx32* pos, s32 minDistance, s32 maxDistance, u8 loop);
    virtual u32 playWaveAt(const Unk_02060e30_Name& name, u32 index, const VecFx32* position, s32 min, s32 max);
    virtual u32 stop(u32 handle, int fade);
    virtual void stopAll(int fade);
    virtual void setPositionXyz(u32 handle, fx32 x, fx32 y, fx32 z);
    virtual void setPositionMatrix(u32 handle, const MtxFx43* matrix);
    virtual void setPosition(u32 handle, const VecFx32* position);
    virtual void setVolume(u32 handle, int volume);
    virtual void setPitch(u32 handle, int pitch);
    virtual BOOL isValid(u32 handle);
    virtual u32 noHandle();
    virtual void update();  // EVIDENCE: NitroMain calls it each frame; updateVolumes, sort, startAudible. Was vf17.

    void updateVolumes();  // EVIDENCE: each sound's heard volume and pan from the listener; out of reach stopped. Was func_0206400c.
    void startAudible();  // EVIDENCE: starts the sounds with a heard volume (8 at most), sets volume and pan. Was func_02063ea8.

    // A free slot moved to the playing list with a new id, or 0.
    WorldSound* alloc() {
        WorldSound* sound;
        if (!sounds.isFull()) {
            sound = 0;
        } else {
            u32 i = sounds.nextOf(0);
            sounds.moveToList(1, i);
            sound = &sounds.nodes[i];
            sound->id.type = 3;
            sound->id.slot = i;
            sound->id.serial = nextSerial;
            nextSerial = (nextSerial + 1) & 0xfffff;
            if (nextSerial == 0) {
                nextSerial = (nextSerial + 1) & 0xfffff;
            }
        }
        return sound;
    }
};

#include <nitro/dtcm_begin.h>
// EVIDENCE: WorldSounds' update: the pan (doubled, signed by the side) of a sound by its angle step k (0..64). Was
//   data_027e0060.
u8 worldSoundPanByAngle[65] = {
    0x00, 0x01, 0x02, 0x02, 0x03, 0x04, 0x05, 0x06, 0x06, 0x07, 0x08, 0x09, 0x09, 0x0a, 0x0b, 0x0c,
    0x0d, 0x0e, 0x0e, 0x0f, 0x10, 0x11, 0x12, 0x13, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1a,
    0x1a, 0x1b, 0x1c, 0x1d, 0x1e, 0x1f, 0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27, 0x29, 0x2a,
    0x2b, 0x2c, 0x2d, 0x2e, 0x2f, 0x31, 0x32, 0x33, 0x35, 0x36, 0x37, 0x39, 0x3a, 0x3b, 0x3d, 0x3e,
    0x3f,
};
// EVIDENCE: WorldSounds' update: the fx32 volume factor (1.0 down to 0.71) of a sound by the same angle step. Was
//   data_027e00a4.
u16 worldSoundVolumeByAngle[65] = {
    0x1000, 0x0ff2, 0x0fe5, 0x0fd6, 0x0fc8, 0x0fb9, 0x0faa, 0x0f9c, 0x0f8b, 0x0f7c, 0x0f6c, 0x0f5e, 0x0f4f,
    0x0f3f, 0x0f2e, 0x0f1e, 0x0f0d, 0x0efd, 0x0eec, 0x0edb, 0x0eca, 0x0eb9, 0x0ea7, 0x0e95, 0x0e83, 0x0e72,
    0x0e5f, 0x0e4d, 0x0e3b, 0x0e28, 0x0e16, 0x0e03, 0x0df0, 0x0ddd, 0x0dca, 0x0db7, 0x0da2, 0x0d8f, 0x0d7c,
    0x0d67, 0x0d53, 0x0d3f, 0x0d2b, 0x0d15, 0x0d02, 0x0ced, 0x0cd9, 0x0cc3, 0x0caf, 0x0c9a, 0x0c85, 0x0c6f,
    0x0c59, 0x0c44, 0x0c2e, 0x0c18, 0x0c02, 0x0bed, 0x0bd7, 0x0bc0, 0x0baa, 0x0b93, 0x0b7e, 0x0b67, 0x0b50,
};
// The WorldSounds NitroMain makes (src/unk_02003000.cpp, 0x020033a8) and calls each frame.
// REVISIT: that this object defines it is read from the DTCM order, not shown: it stands right after
// unk_02060e30's .dtcm.bss (not that object's: its 0x380-byte pool sorts last), where this object's would, but any
// object from this one to unk_02071d9c.o (whose three DTCM words are 4 bytes too) could hold it; only NitroMain
// refers to it, and each choice links to the same bytes. NitroMain's other DTCM pointers stand with their classes'
// files too (docs/2026-12-10_dtcm_notes.md); only the original's source or map would decide.
// EVIDENCE: NitroMain's pointer to the WorldSounds it creates (as the class; worldSounds is the same object as
//   WorldSoundsBase); NitroMain calls its update every frame. Was data_027e088c.
WorldSounds* worldSoundsObject;
#include <nitro/dtcm_end.h>

WorldSound::WorldSound() : position(0, 0, 0), minDistance(0), maxDistance(0), falloff(0), handle(0) {
    loop = 0;
    unk_2C_1 = 0;
    isWave = 0;
    volume = 0;
    heardVolume = 0;
    pan = 0;
    waveIndex = 0;
    handle = soundSystem->noHandle();
    id.slot = 0xfe;
}

WorldSounds::WorldSounds() {
    nextSerial = 0;
    if (nextSerial == 0) {
        nextSerial++;
    }
    playingCount = 0;
    MTX_Identity43(&listener);
}

WorldSounds::~WorldSounds() {
    stopAll(0);
}

WorldSound::~WorldSound() {}

// The pool's order for update: the louder first.
// EVIDENCE: b's heardVolume - a's (update sorts the playing list by it). Was func_02064254.
static int compareHeardVolume(WorldSound* a, WorldSound* b) {
    return b->heardVolume - a->heardVolume;
}

void WorldSounds::update() {
    if (soundSystemObject->paused == 0) {
        updateVolumes();
        sounds.sortList(1, compareHeardVolume);
        startAudible();
    }
}

// Each playing sound's volume and pan from where it is; the ones out of reach stopped.
void WorldSounds::updateVolumes() {
    SoundSystemBase* snd = soundSystem;
    u32 i;
    BOOL stop_;
    BOOL update_;
    BOOL restart;
    s32 vol;
    fx32 slope;
    WorldSoundId id;
    VecFx32 pos;
    u32 next;
    for (i = sounds.nextOf(1); i != 1; i = next) {
        next = sounds.nodes[i].next;
        WorldSound* sound = &sounds.nodes[i];
        id = sound->id;
        if (!sound->loop && !sound->unk_2C_1 && !snd->isPlaying(sound->handle)) {
            this->stop(Unk_02063748_handle(id), 0);
            playingCount--;
        } else {
            pos.x = sound->position.x;
            pos.y = sound->position.y;
            pos.z = sound->position.z;
            MTX_MultVec43(&pos, &listener, &pos);
            s32 distance = VEC_Mag(&pos) >> FX32_SHIFT;
            s32 max = sound->maxDistance;
            slope = sound->falloff;
            s32 min = sound->minDistance;
            vol = sound->volume;
            if (distance > min) {
                if (distance >= max) {
                    vol = 0;
                } else {
                    fx64 drop = (fx64)vol * (distance - min);
                    vol -= (s32)(drop * slope >> 30);
                }
            }
            stop_ = FALSE;
            update_ = FALSE;
            restart = FALSE;
            if (!sound->loop) {
                if (distance >= max) {
                    stop_ = TRUE;
                } else {
                    update_ = TRUE;
                }
            } else if (snd->isValid(sound->handle)) {
                if (!snd->isPlaying(sound->handle) || distance >= max) {
                    restart = TRUE;
                } else {
                    update_ = TRUE;
                }
            } else if (distance < max) {
                update_ = TRUE;
            }
            if (stop_) {
                this->stop(Unk_02063748_handle(id), 0);
            } else if (restart) {
                sound->handle = snd->stop(sound->handle, 0);
                sound->heardVolume = 0;
                sound->unk_2C_1 = 0;
                playingCount--;
            } else if (update_) {
                fx32 z = pos.z;
                fx32 x = pos.x;
                if (z < 0) {
                    z = -z;
                }
                x = -x;
                s32 stereoPan = FX_CosIdx(FX_Atan2Idx(z, x)) * 127 >> FX32_SHIFT;
                s32 k;
                if (stereoPan >= 0) {
                    k = stereoPan >> 1;
                } else {
                    k = -stereoPan >> 1;
                }
                s32 v = (fx32)(((fx64)(vol << FX32_SHIFT) * worldSoundVolumeByAngle[k] + 0x800) >> FX32_SHIFT) >> FX32_SHIFT;
                s32 pan;
                if (stereoPan >= 0) {
                    pan = worldSoundPanByAngle[k] << 1;
                } else {
                    pan = -worldSoundPanByAngle[k] << 1;
                }
                sound->heardVolume = v;
                sound->pan = pan;
                sound->unk_2C_1 = 0;
            }
        }
    }
}

// The sounds that should be heard started (at most 8 at once: past that, one playing is stopped for it), and the
// volume and pan of those playing set.
void WorldSounds::startAudible() {
    SoundSystemBase* snd = soundSystem;
    u32 next;
    for (u32 i = sounds.nextOf(1); i != 1; i = next) {
        next = sounds.nodes[i].next;
        WorldSound* sound = &sounds.nodes[i];
        u32 handle = sound->handle;
        BOOL had = handle != snd->noHandle();
        if (sound->heardVolume > 0 && !snd->isPlaying(handle)) {
            if (playingCount < 8) {
                if (sound->isWave) {
                    sound->handle = snd->playWave(sound->name, sound->waveIndex);
                } else {
                    sound->handle = snd->play(sound->name);
                }
                if (snd->isValid(sound->handle) && !had) {
                    playingCount++;
                }
            } else {
                for (u32 j = sounds.prevOf(1); j != 1; j = sounds.nodes[j].prev) {
                    if (snd->isPlaying(sound->handle)) {
                        sound->handle = snd->stop(sound->handle, 0);
                        if (sound->isWave) {
                            sound->handle = snd->playWave(sound->name, sound->waveIndex);
                        } else {
                            sound->handle = snd->play(sound->name);
                        }
                        if (!snd->isValid(sound->handle)) {
                            playingCount--;
                        }
                        break;
                    }
                }
            }
        }
        if (snd->isPlaying(sound->handle)) {
            snd->setPan(sound->handle, sound->pan);
            setVolume(sound->handle, sound->heardVolume);
        }
    }
}

void WorldSounds::setListener(const MtxFx43* matrix) {
    MI_CpuCopyFast(matrix, &listener, sizeof(MtxFx43));
}

// The listener from a camera matrix: its inverse (the rotation transposed, the position turned back).
void WorldSounds::setListenerFromCamera(const MtxFx43* cameraMatrix) {
    listener._00 = cameraMatrix->_00;
    listener._01 = cameraMatrix->_10;
    listener._02 = cameraMatrix->_20;
    listener._10 = cameraMatrix->_01;
    listener._11 = cameraMatrix->_11;
    listener._12 = cameraMatrix->_21;
    listener._20 = cameraMatrix->_02;
    listener._21 = cameraMatrix->_12;
    listener._22 = cameraMatrix->_22;
    fx64 x = -cameraMatrix->_30;
    fx64 y = -cameraMatrix->_31;
    fx64 z = -cameraMatrix->_32;
    listener._30 = (fx32)((x * listener._00 + y * listener._10 + z * listener._20) >> FX32_SHIFT);
    listener._31 = (fx32)((x * listener._01 + y * listener._11 + z * listener._21) >> FX32_SHIFT);
    listener._32 = (fx32)((x * listener._02 + y * listener._12 + z * listener._22) >> FX32_SHIFT);
}

u32 WorldSounds::playAtXyz(const Unk_02060e30_Name& name, fx32 x, fx32 y, fx32 z, s32 minDistance, s32 maxDistance, u8 loop) {
    if (!sounds.isFull()) {
        return soundSystem->noHandle();
    }
    // REVISIT: zz (and reading it back from v.z) only so z gets a stack slot of its own before v, after x's and
    // y's homes, as in the ROM (a plain copy is propagated away). The original may have passed the position some
    // other way (three fields of a struct?).
    fx32 zz = z;
    VecFx32 v;
    v.x = x;
    v.y = y;
    v.z = zz;
    zz = v.z;
    MTX_MultVec43(&v, &listener, &v);
    s32 distance = VEC_Mag(&v) >> FX32_SHIFT;
    if (!loop && distance >= maxDistance) {
        return soundSystem->noHandle();
    }
    WorldSound* sound = alloc();
    if (sound == 0) {
        return soundSystem->noHandle();
    }
    sound->position.x = x;
    sound->position.y = y;
    sound->position.z = zz;
    sound->name = name;
    sound->minDistance = minDistance;
    sound->maxDistance = maxDistance;
    sound->handle = soundSystem->noHandle();
    sound->loop = loop;
    sound->volume = 0x7f;
    sound->unk_2C_1 = 1;
    sound->isWave = 0;
    sound->heardVolume = 0;
    if (maxDistance == minDistance) {
        sound->falloff = 0x40000000;
    } else {
        sound->falloff = FX_DivS32(0x40000000, maxDistance - minDistance);
    }
    return *(u32*)&sound->id;
}

u32 WorldSounds::playAtMatrix(const Unk_02060e30_Name& name, const MtxFx43* matrix, s32 min, s32 max, u8 flag) {
    return playAtXyz(name, matrix->_30, matrix->_31, matrix->_32, min, max, flag);
}

u32 WorldSounds::playAt(const Unk_02060e30_Name& name, const VecFx32* pos, s32 minDistance, s32 maxDistance, u8 loop) {
    return playAtXyz(name, pos->x, pos->y, pos->z, minDistance, maxDistance, loop);
}

u32 WorldSounds::playWaveAt(const Unk_02060e30_Name& name, u32 index, const VecFx32* position, s32 min, s32 max) {
    if (!sounds.isFull()) {
        return soundSystem->noHandle();
    }
    VecFx32 relPos;
    relPos.x = position->x;
    relPos.y = position->y;
    relPos.z = position->z;
    MTX_MultVec43(&relPos, &listener, &relPos);
    WorldSound* sound = alloc();
    if (sound == 0) {
        return soundSystem->noHandle();
    }
    sound->position.x = position->x;
    sound->position.y = position->y;
    sound->position.z = position->z;
    sound->name = name;
    sound->minDistance = min;
    sound->maxDistance = max;
    sound->handle = soundSystem->noHandle();
    sound->loop = 1;
    sound->volume = 0x7f;
    sound->unk_2C_1 = 1;
    sound->isWave = 1;
    sound->waveIndex = index;
    if (max == min) {
        sound->falloff = 0x40000000;
    } else {
        sound->falloff = FX_DivS32(0x40000000, max - min);
    }
    return *(u32*)&sound->id;
}

void WorldSounds::setPositionXyz(u32 handle, fx32 x, fx32 y, fx32 z) {
    WorldSoundId id;
    *(u32*)&id = handle;
    s32 slot = id.slot;
    if (slot < 64) {
        WorldSound& sound = sounds.nodes[slot];
        sound.position.x = x;
        sound.position.y = y;
        sound.position.z = z;
    }
}

void WorldSounds::setPositionMatrix(u32 handle, const MtxFx43* matrix) {
    setPositionXyz(handle, matrix->_30, matrix->_31, matrix->_32);
}

void WorldSounds::setPosition(u32 handle, const VecFx32* position) {
    setPositionXyz(handle, position->x, position->y, position->z);
}

BOOL WorldSounds::isValid(u32 handle) {
    WorldSoundId id;
    *(u32*)&id = handle;
    if (id.type == 3) {
        s32 slot = id.slot;
        if (slot == 0xfe) {
            return FALSE;
        }
        if (slot >= 64) {
            return FALSE;
        }
        if (sounds.nodes[slot].id == id) {
            return TRUE;
        }
        return FALSE;
    }
    return soundSystem->isValid(handle);
}

u32 WorldSounds::stop(u32 handle, int fade) {
    if (!isValid(handle)) {
        return soundSystem->noHandle();
    }
    WorldSoundId id;
    *(u32*)&id = handle;
    if (id.type == 3) {
        s32 slot = id.slot;
        // REVISIT: the offset first, then added to the pool's address, in two statements, only so the
        // multiplication comes before the pool's address as in the ROM (sounds.nodes[slot] computes the address first).
        WorldSound* p = (WorldSound*)(slot * sizeof(WorldSound));
        p = (WorldSound*)((u32)&sounds + (u32)p);
        WorldSound& sound = *p;
        if (soundSystem->isValid(sound.handle)) {
            sound.handle = soundSystem->stop(sound.handle, fade);
            playingCount--;
        }
        sound.id.slot = 0xfe;
        sound.id.serial = 0;
        sounds.moveToList(0, slot);
        return soundSystem->noHandle();
    }
    return handle;
}

void WorldSounds::setVolume(u32 handle, int volume) {
    WorldSoundId id;
    *(u32*)&id = handle;
    if (id.type != 3) {
        soundSystem->setVolume(handle, volume);
        return;
    }
    s32 slot = id.slot;
    if (slot < 64) {
        WorldSound& sound = sounds.nodes[slot];
        sound.volume = Unk_MIN(Unk_MAX(volume, 0), 127);
    }
}

void WorldSounds::setPitch(u32 handle, int pitch) {
    WorldSoundId id;
    *(u32*)&id = handle;
    if (id.type == 3) {
        s32 slot = id.slot;
        if (slot < 64) {
            soundSystemObject->setPitch(sounds.nodes[slot].handle, pitch);
        }
    }
}

void WorldSounds::stopAll(int fade) {
    if (sounds.nextOf(1) != 1) {
        do {
            WorldSound& sound = sounds.nodes[sounds.nextOf(1)];
            if (soundSystem->isValid(sound.handle)) {
                sound.handle = soundSystem->stop(sound.handle, fade);
            }
            u32 i = sounds.nextOf(1);
            WorldSound& n = sounds.nodes[i];
            n.id.slot = 0xfe;
            n.id.serial = 0;
            sounds.moveToList(0, i);
        } while (sounds.nextOf(1) != 1);
    }
    playingCount = 0;
}

u32 WorldSounds::noHandle() {
    return soundSystemObject->noHandle();
}
