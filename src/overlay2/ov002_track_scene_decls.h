// The track scene's global and C functions (trackScene*, src/overlay2/ov002_track_scene.cpp). Light: the class is only
// named here (src/overlay2/ov002_track_scene.h has TrackScene, and includes this file).
// REVISIT: trackSceneSetStartModel is not here: its definition takes the owner's Visual3dView*, its callers pass a
//   Visual3d* (their local declarations stay until the view goes).
#ifndef OV002_TRACK_SCENE_DECLS_H
#define OV002_TRACK_SCENE_DECLS_H

#include <nitro/types.h>
#include <nitro/fx/fx.h>

struct TrackScene;

extern "C" {
extern TrackScene* trackScene;

s32 trackSceneGetSurface(TrackScene* self, u32 idx);
void trackSceneLoad(TrackScene* self);
void trackSceneSetLights(TrackScene* self);
void func_ov002_02122338(TrackScene* self);
void trackSceneUnload(TrackScene* self);
void trackSceneUpdate(TrackScene* self);
void trackSceneUpdateSky(TrackScene* self, const VecFx32* pos);
void trackSceneCreateStadiumBackdrop(TrackScene* self);
void trackSceneCreateDesertBackdrop(TrackScene* self);
void trackSceneCreateRallyBackdrop(TrackScene* self);
void trackSceneLoadConfig(TrackScene* self);
void trackSceneSetStartPoint(TrackScene* self, VecFx32* startPos, VecFx32* startDir);
}

#endif
