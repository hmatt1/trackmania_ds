// Overlay 3, 0x02115570..0x02115fec (.text, ARM), 0x02124dd8..0x02124de8 (.data: the vtable), DTCM .bss 0x027e0bfc
// (data_027e0bfc).
//
// The backgrounds' cross-fader: Unk_027e0bfc (data_027e0bfc, made by src/unk_02092e38.cpp), two parts (the main and
// the sub screen's backgrounds), each with the shown background (an Unk_02047bfc on layer 0), the one fading in, the
// time left and the step. func_ov003_02115794 fades a part to another background (func_ov003_02115b94 sets one at
// once), func_ov003_02115570 runs the fades every frame (blending the two BG layers through the graphics manager's
// vf45), func_ov003_021159f8 takes a part's backgrounds off the layer.
// See docs/2026-12-10_object_ov003_02115570_notes.md. Names are placeholders except where the code shows what a thing
// is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "unk_020065f0.h"
#include "unk_020069b8.h"
#include "unk_0203df5c.h"
#include "unk_02046e5c.h"
#include "unk_02047bfc.h"

#include <nitro/code32.h>

// ---- what the unit uses from elsewhere (dsd's names) ----

// src/unk_020b8b00.cpp
void func_020baafc(Unk_02047bfc* e, const Unk_02047bfc::H& h);

// ---- the unit ----

// A screen's backgrounds.
struct Unk_027e0bfc_Bg {
    Unk_0203fb84_T<Unk_02047bfc> unk_00;  // shown
    Unk_0203fb84_T<Unk_02047bfc> unk_04;  // fading in
    fx32 unk_08;                          // the fade left (100 at the start)
    fx32 unk_0C;                          // its step a frame
    u32 unk_10;                           // the BG layers the two use
    u32 unk_14;
};

struct Unk_027e0bfc {
    Unk_027e0bfc_Bg unk_04[2];
    u32 unk_34;  // the graphics manager's vf3 when the backgrounds were last set

    Unk_027e0bfc();
    virtual ~Unk_027e0bfc();
};

extern "C" {
void func_ov003_02115570(Unk_027e0bfc* o);
void func_ov003_02115794(Unk_027e0bfc* o, Unk_027e0bfc_Bg* bg, const Unk_02047bfc::H& key, int frames);
void func_ov003_021159b8(Unk_02047bfc* e, const Unk_02047bfc::H& h);
// REVISIT: not inlined in the ROM (as func_020baafc); auto_inline off keeps them out of line.
#pragma auto_inline off
void func_ov003_021159d8(Unk_02047bfc* e, const Unk_02047bfc::H& h);
void func_ov003_021159f8(Unk_027e0bfc* o, Unk_027e0bfc_Bg* bg);
void func_ov003_02115b94(Unk_027e0bfc* o, Unk_027e0bfc_Bg* bg, const Unk_02047bfc::H& key, int layer);
#pragma auto_inline reset
}

// The one Unk_027e0bfc (src/unk_02092e38.cpp makes and deletes it), in DTCM.
// REVISIT: that this object defines it is read from the DTCM order and the constructor's place (docs/
// 2026-12-10_dtcm_notes.md), not shown.
#include <nitro/dtcm_begin.h>
Unk_027e0bfc* data_027e0bfc;
#include <nitro/dtcm_end.h>

// The functions come out in the reverse of their order here (the constructor's and destructor's copies last).

Unk_027e0bfc::Unk_027e0bfc() : unk_34(-1) {
    unk_04[0].unk_10 = 2;
    unk_04[0].unk_14 = 3;
    unk_04[0].unk_08 = 0;
    unk_04[0].unk_0C = 0;
    unk_04[1].unk_10 = 6;
    unk_04[1].unk_14 = 7;
    unk_04[1].unk_08 = 0;
    unk_04[1].unk_0C = 0;
}

Unk_027e0bfc::~Unk_027e0bfc() {
    func_ov003_021159f8(this, &unk_04[0]);
    func_ov003_021159f8(this, &unk_04[1]);
}

// REVISIT: match only: the layer is held in a one-field struct. As a plain u32 the compiler gives o and n r5 and
// layer and the new element r4 (the ROM has them the other way round); every other shape tried (see
// docs/2026-11-30_mwcc_compiler_behaviour.md, 2026-12-16) left them so or merged n into layer's register.
struct Unk_027e0bfc_Layer {
    u32 v;
};

// Shows a background on a part at once (on the layer given, or else the other of the part's two).
void func_ov003_02115b94(Unk_027e0bfc* o, Unk_027e0bfc_Bg* bg, const Unk_02047bfc::H& key, int layer) {
    u32 mode = data_020e54c4->vf3();
    if (bg->unk_00.ptr != 0 && bg->unk_00->unk_38 == key && o->unk_34 == mode && layer == -1) {
        bg->unk_00->unk_10 = 1;
        return;
    }
    o->unk_34 = mode;
    Unk_0203fb84_T<Unk_02057d90> l = data_020f35e0->func_0203dc64(0);
    if (bg->unk_00.ptr != 0) {
        l->func_02057a10(bg->unk_00);
    }
    if (bg->unk_04.ptr != 0) {
        l->func_02057a10(bg->unk_04);
        bg->unk_04 = (Unk_02047bfc*)0;
        bg->unk_08 = 0;
        bg->unk_0C = 0;
    }
    Unk_027e0bfc_Layer n;
    n.v = bg->unk_14;
    if (bg->unk_00.ptr != 0) {
        if ((int)bg->unk_00->unk_34 < 4) {
            n.v = 3;
        } else {
            n.v = 7;
        }
    }
    if (layer != -1) {
        n.v = layer;
    }
    bg->unk_00 = new (data_020fbf2c) Unk_02047bfc();
    bg->unk_00->unk_34 = n.v;
    func_ov003_021159d8(bg->unk_00, key);
    func_ov003_021159b8(bg->unk_00, key);
    func_020baafc(bg->unk_00, key);
    l->func_02057ba4(bg->unk_00);
    bg->unk_08 = 0;
}

void func_ov003_021159f8(Unk_027e0bfc* o, Unk_027e0bfc_Bg* bg) {
    Unk_0203fb84_T<Unk_02057d90> l = data_020f35e0->func_0203dc64(0);
    if (bg->unk_00.ptr != 0) {
        l->func_02057a10(bg->unk_00);
    }
    bg->unk_00 = (Unk_02047bfc*)0;
    if (bg->unk_04.ptr != 0) {
        l->func_02057a10(bg->unk_04);
    }
    bg->unk_04 = (Unk_02047bfc*)0;
    bg->unk_08 = 0;
}

// REVISIT: not inlined in the ROM (as func_020baafc); auto_inline off keeps them out of line.
#pragma auto_inline off
void func_ov003_021159d8(Unk_02047bfc* e, const Unk_02047bfc::H& h) {
    e->unk_38 = h;
    e->unk_6D_2 = 1;
}

void func_ov003_021159b8(Unk_02047bfc* e, const Unk_02047bfc::H& h) {
    e->unk_3C = h;
    e->unk_6D_3 = 1;
}
#pragma auto_inline reset

// Fades a part to another background over the frames given (at once if it has none yet; again from the start if a
// fade runs).
void func_ov003_02115794(Unk_027e0bfc* o, Unk_027e0bfc_Bg* bg, const Unk_02047bfc::H& key, int frames) {
    if (bg->unk_00.ptr == 0) {
        func_ov003_02115b94(o, bg, key, -1);
        return;
    }
    if (bg->unk_04.ptr != 0) {
        func_ov003_021159f8(o, bg);
        func_ov003_02115b94(o, bg, key, -1);
        return;
    }
    if (key == bg->unk_00->unk_38) {
        return;
    }
    u32 n = bg->unk_10;
    if (n == bg->unk_00->unk_34) {
        n = bg->unk_14;
    }
    bg->unk_04 = new (data_020fbf2c) Unk_02047bfc();
    bg->unk_04->unk_34 = n;
    func_ov003_021159d8(bg->unk_04, key);
    func_ov003_021159b8(bg->unk_04, key);
    func_020baafc(bg->unk_04, key);
    data_020f35e0->func_0203dc64(0)->func_02057ba4(bg->unk_04);
    bg->unk_08 = FX32_CONST(100);
    bg->unk_0C = FX32_CONST(100) / frames;
    // The new layer at 100, the old at 0 (the graphics manager's blend).
    s32 a;
    s32 b;
    // REVISIT: volatile load forces MWCC to load bg->unk_00->unk_34 before bg->unk_10 while emitting `cmp l, cur`.
    u32 cur = *(volatile u32*)&bg->unk_00->unk_34;
    if (bg->unk_10 == cur) {
        b = 0;
        a = 100;
    } else {
        b = 100;
        a = 0;
    }
    data_020e54c4->vf45(12, 12, a, b, bg == &o->unk_04[1]);
}

// Runs the fades: when one ends, the background faded in is the one shown.
void func_ov003_02115570(Unk_027e0bfc* o) {
    for (int i = 0; i < 2; i++) {
        Unk_027e0bfc_Bg* bg = &o->unk_04[i];
        if (bg->unk_08 > 0) {
            bg->unk_08 -= bg->unk_0C;
            if (bg->unk_08 < 0) {
                bg->unk_08 = 0;
            }
            // The layer shown gets what is left of the fade, the other the rest.
            s32 a;
            s32 b;
            // REVISIT: volatile load forces MWCC to load bg->unk_00->unk_34 before bg->unk_10 while emitting `cmp l, cur`.
            u32 cur = *(volatile u32*)&bg->unk_00->unk_34;
            if (bg->unk_10 == cur) {
                a = bg->unk_08 >> FX32_SHIFT;
                b = 100 - a;
            } else {
                b = bg->unk_08 >> FX32_SHIFT;
                a = 100 - b;
            }
            data_020e54c4->vf45(12, 12, a, b, i == 1);
            if (bg->unk_08 == 0) {
                data_020f35e0->func_0203dc64(0)->func_02057a10(bg->unk_00);
                bg->unk_00 = bg->unk_04;
                bg->unk_04 = (Unk_02047bfc*)0;
            }
        }
    }
}
