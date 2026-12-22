// Overlay 2, 0x0211e660..0x0211e7ac (.text), 0x0212d900..0x0212d92c (.data): one translation unit, all ARM code.
//
// SoundSourceHandler ("SoundSource" handler): reads "Sample" and "MinDistance" properties, computes max distance from
// VEC_Mag(r0), and registers a 3D world sound with worldSounds.
#include <nitro/types.h>
#include <nitro/fx/fx.h>
#include <nitro/fx/fx_vec.h>

#include "name_table.h"
#include "lua_ref.h"

#include <nitro/code32.h>

struct WorldSoundsBase {
    virtual ~WorldSoundsBase() {}
    virtual void setListener() = 0;
    virtual void setListenerFromCamera() = 0;
    virtual void playAtXyz() = 0;
    virtual void playAtMatrix() = 0;
    virtual void playAt(const NameId<SoundNames>& name, const VecFx32* pos, s32 minDistance, s32 maxDistance,
                     BOOL loop) = 0;
};

extern WorldSoundsBase* worldSounds;

struct TrackObjectHandler {
    u8 unk_04;
    TrackObjectHandler() : unk_04(1) {}
    virtual ~TrackObjectHandler() {}
    // NOTE: returns 0 (FALSE) on success and nonzero on failure: every override returns FALSE after making its
    //   object; CameraTriggerHandler::create returns TRUE only when it made no trigger (src/collision/camera_trigger_handler.cpp).
    virtual BOOL create(const char* name, const VecFx32* pos, const VecFx32* axisX, const VecFx32* axisY, const VecFx32* axisZ,
                     LuaRef* table) = 0;
};

// EVIDENCE: overlay 2 registers it as the handler of the track's "SoundSource" objects (src/overlay2/ov002_track_object_handlers_data.cpp);
//   create reads "Sample" and "MinDistance" and plays the sample in the world at the object's position. Was
//   Unk_ov002_0211e76c.
struct SoundSourceHandler : TrackObjectHandler {
    NameId<SoundNames> noSample;  // EVIDENCE: "NONE"; create plays nothing when "Sample" is it. Was unk_08.

    SoundSourceHandler();
    virtual ~SoundSourceHandler() {}
    virtual BOOL create(const char* name, const VecFx32* pos, const VecFx32* axisX, const VecFx32* axisY, const VecFx32* axisZ,
                     LuaRef* table);
};

SoundSourceHandler::SoundSourceHandler() : noSample("NONE") {}

BOOL SoundSourceHandler::create(const char* name, const VecFx32* pos, const VecFx32* axisX, const VecFx32* axisY,
                             const VecFx32* axisZ, LuaRef* table) {
    NameId<SoundNames> sample(table->getString("Sample"));
    if (sample.id != noSample.id) {
        fx32 minDist = table->getNumber("MinDistance");
        s32 maxDist = VEC_Mag(axisX) >> 12;
        worldSounds->playAt(sample, pos, minDist >> 12, maxDist, TRUE);
    }
    return FALSE;
}
