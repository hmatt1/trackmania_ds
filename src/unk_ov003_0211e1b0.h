// Overlay 3's class ShopSkinListScreen (vtable 0x021268ac): the shop's skin lists (0x81..0x83, overlay 3's 0x02118bf0,
// 0x02118df8, 0x02119000 derive from it), on the shop lists' base ShopListScreen. It shows the model of the skin
// of item i of the car (car) on the top screen ("cars/<name>/<skin>/lod<lod>shop") and turns the camera around it.
// Its own functions and the copies of its inline destructor (ARM) are src/unk_ov003_0211d3f4.cpp.
// Include it inside a code32 block (the inline functions are ARM code), after "unk_ov003_0211fbb0.h".
// Names are placeholders except where the code shows what a thing is.
#ifndef UNK_OV003_0211E1B0_H
#define UNK_OV003_0211E1B0_H

#include <nitro/types.h>
#include <string>
#include <vector>

#include "unk_020065f0.h"
#include "unk_020069b8.h"
#include "unk_020559dc.h"
#include "unk_0203df5c.h"

// constructor 0x0211e1b0 (its argument is the index, as GameState's)
// EVIDENCE: ShopSkinListScreen: the base of the shop's skin lists (0x81..0x83), on ShopListScreen: shows the model
//   of item i's skin of the car (car) ("cars/%s/%d/lod%dshop", "cars/%s/lwheel") and turns the camera around it.
//   Was Unk_ov003_0211e1b0.
struct ShopSkinListScreen : ShopListScreen {
    s32 car;  // EVIDENCE: the derived lists set 0..2; the index into carNames and the per-car camera table skinViewCameras, as SkinShopEntry::car. Was unk_E8.
    s32 skin;  // EVIDENCE: onSelectionChanged: the item's number + 6, loadSkinModel's skin ("cars/%s/%d/lod%dshop"). Was unk_EC.
    u32 savedDisplayMode;  // EVIDENCE: enter keeps getDisplayMode() before setDisplayMode(1), leave gives it back. Was unk_F0.
    RefPtr<Visual3d> model;  // EVIDENCE: the skin's Visual3d (loadSkinModel makes it, adds it to layer). Was unk_F4.
    RefPtr<Layer> layer;  // EVIDENCE: application->getLayer(0), which the model is added to / removed from. Was unk_F8.
    std::string modelPath;  // EVIDENCE: loadSkinModel's "cars/%s/%d/lod%dshop" path. Was unk_FC.
    std::vector<Unk_020069b8> carNames;  // EVIDENCE: enter pushes raceSetupGetEnvironmentName(raceSetup, 0..2); onSelectionChanged passes carNames[car]. Was unk_108.
    Unk_020069b8 requestedCar;  // EVIDENCE: the name the request stores; updateSkinView loads it (loadSkinModel's name). Was unk_114.
    s32 requestedLod;  // EVIDENCE: the lod the request stores (loadSkinModel's lod; 0 from enter). Was unk_118.
    // EVIDENCE: the car of the skin model updateSkinView last loaded (set to car after loadSkinModel); 2 from enter;
    //   nothing here reads it. Workbench session 20261217-143041 f12557 enter 2, f12627 updateSkinView 0 (Stadium
    //   skins), f12811 enter 2 (Desert). Was unk_11C.
    s32 loadedCar;
    u8 loadPending;  // EVIDENCE: set by the request after starting a fade; updateSkinView loads the skin when the fade is over and clears it. Was unk_120.
    u8 firstLoad;  // EVIDENCE: set by enter; the request loads at once (no fade) while set, then clears it. Was unk_121.
    s32 fov;  // EVIDENCE: updateSkinView passes it to the camera's setFov (0x37000). Was unk_124.
    fx32 cameraAngle;  // EVIDENCE: the camera's angle around the car (MTX_RotY43 of the eye), +41 a frame, wrapped at 0x6488. Was unk_128.
    fx32 cameraHeight;  // EVIDENCE: the eye's height (+ 0x1333), eased towards targetHeight. Was unk_12C.
    fx32 targetHeight;  // EVIDENCE: the height cameraHeight eases to (at least 0x800). Was unk_130.

    ShopSkinListScreen(u32 index_);
    // NOTE: inline for its ARM copies (D1, D0 at the start of the object):
    // docs/2026-11-30_mwcc_compiler_behaviour.md, "Copies of a vtable's inline functions".
    virtual ~ShopSkinListScreen() {}
    virtual void enter(int prevState);
    virtual void update(int frames);
    virtual void leave(int nextState);
    virtual void makeMenus(Unk_Ptr<Menu> titleMenu_, Unk_Ptr<Menu> itemMenu_);
    // Inline (no backgrounds' names): their copies are overlay 3's 0x021189f8 and 0x02118a00, in the object of the
    // derived lists (0x021189d4), which the link keeps; this unit's copies are dropped.
    virtual const char* topScreenBackground() { return 0; }
    virtual const char* bottomScreenBackground() { return 0; }
    virtual void onSelectionChanged(int itemIndex);

    void updateSkinView();
    void loadSkinModel(Unk_020069b8& name, s32 lod, s32 skin_);
};

#endif
