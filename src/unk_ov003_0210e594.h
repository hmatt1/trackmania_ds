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
    u32 unk_10;                            // the graphics manager's vf3 before vf3, given back by vf5
    RefPtr<Visual3d> unk_14;     // the car's model
    RefPtr<Layer> unk_18;   // the layer it is on
    std::string unk_1C;                    // its path
    Unk_020069b8 unk_28;                   // the car's name
    s32 unk_2C;
    s32 unk_30;
    s32 unk_34;
    u8 unk_38[4];
    u8 unk_3C;
    u8 unk_3D;  // a car is asked for: loaded by vf4 when the fade is over
    u8 unk_3E;  // the next car is the first (loaded at once)
    u8 unk_3F;  // vf3 has called the graphics manager's vf40 (loadCarModel does not)

    CarViewerScreen(u32 index);
    virtual ~CarViewerScreen();
    virtual void enter(int arg);
    virtual void update(int arg);
    virtual void leave(int arg);
    // EVIDENCE: called right after loadCarModel (requestCar at once, update after the fade); empty here,
    //   VehicleSelectScreen writes the car's name and colour. Was vf7.
    virtual void onCarLoaded();
    // EVIDENCE: update calls it once fadeOut was asked for (unk_3C) and the brightness fade is over; empty here,
    //   VehicleSelectScreen goes to its next screen. Was vf8.
    virtual void onFadedOut();

    // EVIDENCE: sets unk_3C (onFadedOut follows), fades to white (brightnessFadeToWhite) and, when fade, the music
    //   out; VehicleSelectScreen calls it when leaving. Was func_0210de8c.
    void fadeOut(BOOL fade);
    void requestCar(const Unk_020069b8& name, s32 a, s32 b);
    void loadCarModel(Unk_020069b8& name, s32 a, s32 b);
};

#endif
