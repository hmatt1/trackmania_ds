// Overlay 3's class CarViewerScreen (vtable 0x02124984): a screen that shows a car's model on the top screen, the
// base of the vehicle select (VehicleSelectScreen, src/unk_ov003_0210e5d0.cpp). Its own functions and the copies of
// its inline onCarLoaded and onFadedOut (ARM) are src/unk_ov003_0210de84.cpp.
// Names are placeholders except where the code shows what a thing is.
#ifndef UNK_OV003_0210E594_H
#define UNK_OV003_0210E594_H

#include <nitro/types.h>
#include <string>

#include "unk_020065f0.h"
#include "unk_020069b8.h"
#include "unk_020559dc.h"
#include "unk_0203df5c.h"
#include "unk_02042750.h"

// constructor 0x0210e594 (C2; its argument is the index, as GameState's)
// EVIDENCE: CarViewerScreen: the screen base that shows a car's model on the top screen ("cars/%s/%d/lod%d" into an
//   Visual3d, lights, camera): the base of VehicleSelectScreen. Was Unk_ov003_0210e594.
struct CarViewerScreen : GameState {
    u32 savedDisplayMode;  // EVIDENCE: enter keeps getDisplayMode() before setDisplayMode(1), leave gives it back. Was unk_10.
    RefPtr<Visual3d> model;  // EVIDENCE: the car's Visual3d (loadCarModel makes it, adds it to layer). Was unk_14.
    RefPtr<Layer> layer;  // EVIDENCE: application->getLayer(0), which the model is added to / removed from. Was unk_18.
    std::string modelPath;  // EVIDENCE: loadCarModel's "cars/%s/%d/lod%d" path. Was unk_1C.
    Unk_020069b8 requestedCar;  // EVIDENCE: requestCar's name; loadCarModel loads it. Was unk_28.
    s32 requestedLod;  // EVIDENCE: requestCar's a, the path's "lod%d". Was unk_2C.
    s32 unk_30;  // NOTE: 2 from enter; nothing here reads it.
    s32 requestedSkin;  // EVIDENCE: requestCar's b, the path's skin folder ("cars/%s/%d/..."). Was unk_34.
    u8 unk_38[4];
    u8 fadingOut;  // EVIDENCE: set by fadeOut; update calls onFadedOut once the brightness fade is over. Was unk_3C.
    u8 loadPending;  // EVIDENCE: set by requestCar after starting a fade; update loads the car when the fade is over and clears it. Was unk_3D.
    u8 firstLoad;  // EVIDENCE: set by enter; requestCar loads at once (no fade) while set, then clears it. Was unk_3E.
    u8 skipModelRelease;  // EVIDENCE: set by enter (and the constructor clears it); loadCarModel skips releaseAllModels while set, then clears it. Was unk_3F.

    CarViewerScreen(u32 index_);
    virtual ~CarViewerScreen();
    virtual void enter(int prevState);
    virtual void update(int frames);
    virtual void leave(int nextState);
    // EVIDENCE: called right after loadCarModel (requestCar at once, update after the fade); empty here,
    //   VehicleSelectScreen writes the car's name and colour. Was vf7.
    virtual void onCarLoaded();
    // EVIDENCE: update calls it once fadeOut was asked for (fadingOut) and the brightness fade is over; empty here,
    //   VehicleSelectScreen goes to its next screen. Was vf8.
    virtual void onFadedOut();

    // EVIDENCE: sets fadingOut (onFadedOut follows), fades to white (brightnessFadeToWhite) and, when fade, the music
    //   out; VehicleSelectScreen calls it when leaving. Was func_0210de8c.
    void fadeOut(BOOL fade);
    void requestCar(const Unk_020069b8& name, s32 requestedLod_, s32 requestedSkin_);
    void loadCarModel(Unk_020069b8& name, s32 lod, s32 skin);
};

#endif
