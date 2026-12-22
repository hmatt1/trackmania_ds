// 0x0209f470..0x0209f724 (.text), 0x01ffeb58..0x01ffeddc (ITCM), 0x020e1c84..0x020e1d48 (.data): one translation
// unit, all ARM code.
//
// GroundParticles, a particle system (ParticleSystem, src/graphics/visual_particle.h) that has no particles: it draws 5 by 5
// textured quads in a plane whose height follows the camera of view 0's, in the color trackScene has at 0x5c. It is the first object in link order with a class derived from ParticleSystem, so the
// link keeps its copies of that class's destructors, their thunks, its vtable and the destructor of its vector.
// The functions come in the reverse of their order here. Names are placeholders except where the code shows what
// a thing is.
#include <nitro.h>

#include "visual_particle.h"
#include "application.h"
#include "graphics_manager.h"

#include <nitro/code32.h>

// ---- what the unit uses from elsewhere ----

// Four fx32, each FX32_ONE at first.
// EVIDENCE: trackScene's groundColor (four fx32, 1.0 each by default) that GroundParticles gives every quad (G3_Color). Was Unk_0209f5b8_Col.
struct GroundColor {
    fx32 r;
    fx32 g;
    fx32 b;
    fx32 a;
    GroundColor() : r(FX32_ONE), g(FX32_ONE), b(FX32_ONE), a(FX32_ONE) {}
};

// EVIDENCE: a partial view of TrackScene (src/overlay2/ov002_track_scene_manager_data.cpp). Was Unk_0209f470_027e0bb8.
// REVISIT: a view of trackScene (src/core/in_game_mode.cpp and others declare parts of the class; no header). The
// constructor loads the four words and then stores them, which only an inline function returning the value gives
// (an assignment of the member, or of a reference to it, loads and stores word by word).
struct TrackSceneView {
    u8 unk_00[0x5c];
    GroundColor groundColor;  // See src/overlay2/ov002_track_scene_manager_data.cpp (TrackScene). Was unk_5C.
    GroundColor getGroundColor() { return groundColor; }  // Was getUnk5C.
};
extern TrackSceneView* trackScene;

// ---- the unit ----

// EVIDENCE: TrackScene's load (trackSceneLoad, src/overlay2/ov002_track_scene_manager_data.cpp) makes it with "misc/<ground>/<ground>"
//   (raceSetupGetGroundName) as the system of its groundParticles element. NOTE: it has no particles of its own (it
//   draws 5 by 5 quads, see above); what the quads look like in game was not checked. Was Unk_0209f5b8.
//   Workbench sessions 20261123-000950, 20261210-141258/141300: made once by trackSceneLoad (f2563, f5065); its
//   hasCustomDraw, update and draw ran from drawVisualParticles every drawn frame of the race and the editor.
struct GroundParticles : ParticleSystem {
    GroundColor color;  // EVIDENCE: trackScene's groundColor (the constructor); draw gives it to every quad (G3_Color). Was unk_14.

    GroundParticles(const char* name);
    virtual ~GroundParticles();
    virtual void update(u32 frame);
    virtual BOOL hasCustomDraw();
    virtual void draw(VecFx32* right, VecFx32* up);
};

GroundParticles::GroundParticles(const char* name) {
    graphicsManager->loadModel(NameId<GraphicsNames>(name), 0);
    color = trackScene->getGroundColor();
}

GroundParticles::~GroundParticles() {}

BOOL GroundParticles::hasCustomDraw() {
    return TRUE;
}

#include <nitro/itcm_begin.h>

void GroundParticles::update(u32 frame) {}

void GroundParticles::draw(VecFx32* right, VecFx32* up) {
    G3_PolygonAttr(GX_LIGHTMASK_NONE, GX_POLYGONMODE_MODULATE, GX_CULL_NONE, 0, 31, GX_POLYGON_ATTR_MISC_FOG);
    // REVISIT: one variable and two compound assignments: "(y - 0x2666) >> 2" adds a negative literal, the ROM
    // subtracts a positive one.
    fx32 cameraY = application->getLayer(0)->camera->matrix.m[3][1];
    cameraY -= 0x2666;
    cameraY >>= 2;
    if (cameraY < 0) {
        cameraY = 0;
    }
    if (cameraY > 0x2000) {
        cameraY = 0x2000;
    }
    fx32 y = 0xf9a - cameraY;
    GXRgb rgb = GX_RGB(color.r / 132, color.g / 132, color.b / 132);
    G3_PopMtx(1);
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            G3_PushMtx();
            G3_Scale(0x10002, FX32_ONE, 0x10002);
            G3_Translate(i * 0xfffc - 0xc000, y, j * 0xfffc - 0xc000);
            G3_Begin(GX_BEGIN_QUADS);
            G3_Color(rgb);
            G3_TexCoord(0x900000, 0);
            G3_Vtx(-0x7ffe, -0xf32, 0x7ffe);
            G3_TexCoord(0x900000, 0x900000);
            G3_Vtx(-0x7ffe, -0xf32, -0x7ffe);
            G3_TexCoord(0, 0x900000);
            G3_Vtx(0x7ffe, -0xf32, -0x7ffe);
            G3_TexCoord(0, 0);
            G3_Vtx(0x7ffe, -0xf32, 0x7ffe);
            G3_End();
            G3_PopMtx(1);
        }
    }
    G3_PushMtx();
}

#include <nitro/itcm_end.h>
