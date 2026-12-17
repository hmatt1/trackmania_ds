// Overlay 3's class ShopSkinListScreen (vtable 0x021268ac): the shop's skin lists (0x81..0x83, overlay 3's 0x02118bf0,
// 0x02118df8, 0x02119000 derive from it), on the shop lists' base ShopListScreen. It shows the model of the skin
// of item i of the car unk_E8 on the top screen ("cars/<name>/<skin>/lod<lod>shop") and turns the camera around it.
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
//   of item i's skin of the car unk_E8 ("cars/%s/%d/lod%dshop", "cars/%s/lwheel") and turns the camera around it.
//   Was Unk_ov003_0211e1b0.
struct ShopSkinListScreen : ShopListScreen {
    s32 unk_E8;                            // the car (0..2): its name in unk_108, its camera in the .rodata table
    s32 unk_EC;                            // the skin shown (the item's number + 6)
    u32 unk_F0;                            // the graphics manager's vf3 before vf3, given back by vf5
    Unk_0203fb84_T<elVisual3d> unk_F4;     // the skin's model
    Unk_0203fb84_T<Unk_02057d90> unk_F8;   // the layer it is on
    std::string unk_FC;                    // its path
    std::vector<Unk_020069b8> unk_108;     // the cars' names (data_020ffc58's)
    Unk_020069b8 unk_114;                  // the car asked for
    s32 unk_118;                           // its lod
    s32 unk_11C;                           // the car loaded (vf3: 2)
    u8 unk_120;                            // a skin is asked for: loaded by func_0211d634 when the fade is over
    u8 unk_121;                            // the next skin is the first (loaded at once)
    s32 unk_124;                           // the camera's func_0205383c
    fx32 unk_128;                          // the camera's angle around the car
    fx32 unk_12C;                          // its height, going to unk_130
    fx32 unk_130;

    ShopSkinListScreen(u32 index);
    // REVISIT: inline for its ARM copies (D1, D0 at the start of the object).
    virtual ~ShopSkinListScreen() {}
    virtual void enter(int arg);
    virtual void update(int arg);
    virtual void leave(int arg);
    virtual void makeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b);
    // Inline (no backgrounds' names): their copies are overlay 3's 0x021189f8 and 0x02118a00, in the object of the
    // derived lists (0x021189d4), which the link keeps; this unit's copies are dropped.
    virtual const char* topScreenBackground() { return 0; }
    virtual const char* bottomScreenBackground() { return 0; }
    virtual void onSelectionChanged(int i);

    void func_0211d634();
    void func_0211d940(Unk_020069b8& name, s32 lod, s32 skin);
};

#endif
