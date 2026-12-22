// Application (application): the singleton src/core/application.cpp has the functions of, with its base and the
// classes of its members. The inline functions here (and the template copies the classes need) are ARM code in the
// ROM: the classes are read in ARM mode.
#ifndef UNK_0203DF5C_H
#define UNK_0203DF5C_H

#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include <vector>

#include "ref_counted.h"
#include "name_table.h"
#include "random_generators.h"

struct Visual;  // src/graphics/visual.h

#include <nitro/code32.h>

// A camera: the ITCM code (GraphicsManager::setupCamera) makes the projection from aspect..farClip, fovSin/fovCos
// (NNS_G3dGlbPerspectiveW's aspect, near, far, sine and cosine of the field of view) and the view from matrix (rows 1
// and 3 are the up vector and the position, row 2 + row 3 the target), and writes sidePlaneNormals from fov and a layer's slope.
// EVIDENCE: the projection's parameters and the view matrix, as above (src/graphics/graphics_manager.cpp setupCamera, 0x01ff8484); the
//   layers hold one each (Layer::camera). Was Unk_020538ec.
struct Camera : virtual RefCounted {
    fx32 aspect;    // EVIDENCE: NNS_G3dGlbPerspectiveW's aspect; 0x1555 (4/3) by default. Was unk_04.
    fx32 nearClip;  // EVIDENCE: its near plane; 0x19a (0.1) by default. Was unk_08.
    fx32 farClip;   // EVIDENCE: its far plane; 0x190000 (400) by default. Was unk_0C.
    // EVIDENCE: the normals of the left and right side planes of the view (setupCamera turns the x axis by +-half the
    //   horizontal field of view, then by matrix); sbc_tm.c's drawRenderObj skips a model whose bounding sphere is
    //   behind either (its TMCamera view). Was unk_10.
    VecFx32 sidePlaneNormals[2];
    MtxFx43 matrix;  // EVIDENCE: the view: GraphicsManager::setupCamera builds the look-at from its rows. Was unk_28.
    s32 fov;         // EVIDENCE: the field of view in fx32 degrees (0x3c000: 60), set by setFov. Was unk_58.
    fx32 fovSin;     // EVIDENCE: the sine of fov / 2, NNS_G3dGlbPerspectiveW's fovySin. Was unk_5C.
    fx32 fovCos;     // EVIDENCE: the cosine of fov / 2, its fovyCos. Was unk_60.
    Camera();
    // EVIDENCE: sets fov and its half angle's sine and cosine; the camera managers pass their blended FOV
    //   (src/overlay2/ov002_camera_manager.cpp). Was func_0205383c.
    void setFov(s32 fov_);
};

// A layer of things to draw: elements (layerGetVisuals, layerGetVisualCount: their array and count; sortVisuals sorts them
// by their unk_08), with its camera and viewport (viewportX1..viewportY2; the ITCM frame code puts them in
// NNS_G3dGlb.prmViewPort). Every layer is in layerList's list. src/graphics/layer.cpp has its functions.
// EVIDENCE: the frame code draws each layer's elements with its camera and viewport, as above (src/graphics/graphics_manager.cpp
//   GraphicsManager::drawFrame). Was Unk_02057d90.
struct Layer : virtual RefCounted {
    // EVIDENCE: the things drawn (addVisual adds). Was unk_04.
    std::vector<RefPtr<Visual> > elements;
    s32 layerNo;  // EVIDENCE: the layer's number (0 for layer0, 1 for layer1); the constructor's second argument. Was unk_10.
    s32 viewportX1;  // EVIDENCE: prmViewPort's bits 0-7 (0 by default). Was unk_14.
    s32 viewportY1;  // EVIDENCE: prmViewPort's bits 8-15 (0). Was unk_18.
    s32 viewportX2;  // EVIDENCE: prmViewPort's bits 16-23 (255). Was unk_1C.
    s32 viewportY2;  // EVIDENCE: prmViewPort's bits 24-31 (191). Was unk_20.
    s32 sortToggle;  // EVIDENCE: sortVisualsStep's bit 0 picks the half it bubble-passes (clear: first half, set: second half); it flips each call. Was unk_24.
    RefPtr<Camera> camera;  // EVIDENCE: given to GraphicsManager::setupCamera for the projection and view. Was unk_28.
    u8 visible;  // EVIDENCE: gates drawing (GraphicsManager skips layers where it is clear); the save screen saves and restores it. Was unk_2C.
    Layer(const NameId<LayerNames>& name, int a, u32 capacity);
    virtual ~Layer();
    void sortVisuals();
    void removeVisual(Visual* visual);
    void addVisual(Visual* visual);
    void sortVisualsStep();  // ITCM, src/graphics/layer.cpp
    void setCamera(Camera* camera_) { camera = camera_; }  // EVIDENCE: sets camera. Was setUnk28.
};


// NOTE: what Application::getArchive gives when hrzArchiveSource's first word is set; NitroMain mounts it as the
//   archive "HRZ" (the file system's mountArchive, NNS_FndMountArchive). Nothing in the source sets it.
// Was Unk_020f35e4.
struct HrzArchiveSource {
    s32 isActive;  // Was unk_00.
};

// The abstract base of Application (0x020dd174 is its vtable). It is defined before FileStream: the order of
// the two classes decides the order of their vtables in .data and of their functions' copies.
// EVIDENCE: Application's base: its slots are the ones NitroMain calls (start once, runFrames each frame, getArchive,
//   vf3). Was Unk_020dd174.
struct ApplicationBase {
    virtual void start() = 0;  // EVIDENCE: see Application::start. Was vf0.
    virtual void runFrames(u32 frames) = 0;  // EVIDENCE: see Application::runFrames. Was vf1.
    virtual HrzArchiveSource* getArchive() { return 0; }  // EVIDENCE: see Application::getArchive. Was vf2.
    virtual u8 vf3() = 0;
    virtual ~ApplicationBase() {}
};

#include <nitro/codereset.h>

// EVIDENCE: the program's root object: NitroMain (src/core/nitro_main.cpp) creates it last of the singletons, calls its
//   start once (loads overlays 1 and 3, reserves the tag tables, creates the game's singletons, reads the region from
//   "raw:sku.bin", sets the first state) and its runFrames once a frame with the frames elapsed (runs stateMachine's
//   current state that often). Was Unk_020f35e0.
//   Its partial views, replaced by it (V3): Was Unk_020f35e0_View.
struct Application : ApplicationBase {
    // EVIDENCE: getLayer(0); setLayers sets it (by default a new Layer with the shared Camera). Was unk_04.
    RefPtr<Layer> layer0;
    RefPtr<Layer> layer1;  // EVIDENCE: getLayer(1) (any index but 0); as layer0. Was unk_08.
    // EVIDENCE: a Mersenne Twister (MersenneTwister, src/core/random_generators.h), seeded with twisterSeed by seedRandom. Was unk_0C.
    MersenneTwister twister;
    // EVIDENCE: the small random generator (SmallRandom) seeded with randomSeed by seedRandom; the game's random
    //   choices read it (SmallRandom::next: src/race/race_setup.cpp, overlays 2 and 3). Was unk_20.
    SmallRandom random;
    // EVIDENCE: runFrames counts the calls that would run more than one update; past 25 it is set to -1 and every
    //   call runs one update from then on. Was unk_24.
    s32 slowFrames;
    // EVIDENCE: runFrames adds 1 per state update; raceTrackResetToStart sets it to 0 (after seedRandom) and
    //   src/race/race_setup.cpp seeds a Mersenne Twister with it. Was unk_28.
    u32 updateCount;
    u32 lastFrames;  // EVIDENCE: runFrames keeps its frames argument here (the next call tests it for 1). Was unk_2C.
    u8 loadingScreenShown;  // EVIDENCE: showLoadingScreen(TRUE) sets it (and returns early while it is set), FALSE clears it. Was unk_30.
    u32 randomSeed;   // EVIDENCE: random's seed: newRandomSeeds sets it from OS_GetTick, seedRandom uses it. Was unk_34.
    u32 twisterSeed;  // EVIDENCE: twister's seed: as randomSeed. Was unk_38.
    // EVIDENCE: bit 0 overlay 3 is loaded, bit 1 overlay 2 (start, switchToOverlay2/3); StateMachine::loadAll and
    //   unloadAll and it with each state's mask (stateMasks). Was unk_3C.
    u32 loadedOverlays;
    s32 region;  // EVIDENCE: readRegion: 0 for "eu", 1 for "us" in "raw:sku.bin" (0 otherwise); 1 by default. Was unk_40.
    // NOTE: vf3 gives it. Set by NetworkRace::enter, cleared by FrontEndMode::enter. While set runFrames runs 2 or 3
    //   updates a call (else 1 to 3) and NitroMain waits a further VBlank when no frame has passed. Was unk_44.
    u8 multiUpdate;

    Application();
    virtual void start();
    virtual void runFrames(u32 frames);
    virtual HrzArchiveSource* getArchive();
    virtual u8 vf3();
    virtual ~Application();

    static Application* getInstance();

    void readRegion();
    s32 getRegion();
    void switchToOverlay3();
    void switchToOverlay2();
    void seedRandom();
    void newRandomSeeds();
    void showLoadingScreen(BOOL show, int mode, u8 flag);
    void setLayers(BOOL checkEmpty, Layer* layer0_, Layer* layer1_);
    void releaseLayers();

    RefPtr<Layer> getLayer(s32 idx);
};

extern "C" Application* application;

#include <nitro/code32.h>
inline Application::Application()
    : twister(0), slowFrames(0), updateCount(0), loadingScreenShown(0), randomSeed(0), twisterSeed(0), region(0), multiUpdate(0) {
    region = 1;
    newRandomSeeds();
}
inline u8 Application::vf3() { return multiUpdate; }
// EVIDENCE: gives layer0 for 0, else layer1; the 3D code takes its camera from getLayer(0) (camera->matrix) and adds
//   elements to it. Was func_0203dc64.
inline RefPtr<Layer> Application::getLayer(s32 idx) {
    if (idx != 0) {
        return layer1;
    }
    return layer0;
}
#include <nitro/codereset.h>

#endif
