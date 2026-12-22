// Overlay 3, 0x02115570..0x02115fec (.text, ARM), 0x02124dd8..0x02124de8 (.data: the vtable), DTCM .bss 0x027e0bfc
// (backgroundFader).
//
// The backgrounds' cross-fader: BackgroundFader (backgroundFader, made by src/core/front_end_mode.cpp), two parts (the main and
// the sub screen's backgrounds), each with the shown background (an Visual2dMap on layer 0), the one fading in, the
// time left and the step. fadeToBackground fades a part to another background (showBackground sets one at
// once), updateBackgroundFades runs the fades every frame (blending the two BG layers through the graphics manager's
// setBlendAlpha), removeBackgrounds takes a part's backgrounds off the layer.
// See docs/2026-12-10_object_ov003_02115570_notes.md. Names are placeholders except where the code shows what a thing
// is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "ref_counted.h"
#include "name_table.h"
#include "application.h"
#include "graphics_manager.h"
#include "visual2d_map.h"

#include <nitro/code32.h>

// ---- what the unit uses from elsewhere (dsd's names) ----

// src/menus/menu_screen.cpp
void setMapPalette(Visual2dMap* self, const Visual2dMap::H& paletteName);

// ---- the unit ----

// A screen's backgrounds.
// EVIDENCE: one screen's part of the BackgroundFader: the background shown, the one fading in, the fade left and its
//   step, and its two BG layers. Was Unk_027e0bfc_Bg.
struct BackgroundFaderScreen {
    RefPtr<Visual2dMap> shown;  // shown  // EVIDENCE: the background shown. Was unk_00.
    RefPtr<Visual2dMap> incoming;  // fading in  // EVIDENCE: the one fading in. Was unk_04.
    fx32 fadeLeft;                          // the fade left (100 at the start)  // EVIDENCE: 100 at the start of a fade, down to 0. Was unk_08.
    fx32 fadeStep;                          // its step a frame  // EVIDENCE: 100 / frames. Was unk_0C.
    u32 bgLayerA;                           // the BG layers the two use  // EVIDENCE: 2 main, 6 sub (the constructor). Was unk_10.
    u32 bgLayerB;  // EVIDENCE: 3 main, 7 sub. Was unk_14.
};

// EVIDENCE: cross-fades the overlay 3 menus' backgrounds: per screen a background shown and one fading in, blended
//   through the graphics manager's setBlendAlpha each frame (updateBackgroundFades). Was Unk_027e0bfc.
struct BackgroundFader {
    BackgroundFaderScreen screens[2];  // EVIDENCE: [0] main, [1] sub (setBlendAlpha's last argument). Was unk_04.
    u32 displayMode;  // EVIDENCE: graphicsManager->getDisplayMode() when showBackground last set a background; the same one is kept only in the same mode. Was unk_34.

    BackgroundFader();
    virtual ~BackgroundFader();
};

extern "C" {
void updateBackgroundFades(BackgroundFader* self);
void fadeToBackground(BackgroundFader* self, BackgroundFaderScreen* bg, const Visual2dMap::H& key, int frames);
void setMapChars(Visual2dMap* self, const Visual2dMap::H& charsName);
// REVISIT: not inlined in the ROM (as setMapPalette); auto_inline off keeps them out of line.
#pragma auto_inline off
void setMapScreen(Visual2dMap* self, const Visual2dMap::H& screenName);
void removeBackgrounds(BackgroundFader* self, BackgroundFaderScreen* bg);
void showBackground(BackgroundFader* self, BackgroundFaderScreen* bg, const Visual2dMap::H& key, int layer);
#pragma auto_inline reset
}

// The one BackgroundFader (src/core/front_end_mode.cpp makes and deletes it), in DTCM.
// REVISIT: that this object defines it is read from the DTCM order and the constructor's place (docs/
// 2026-12-10_dtcm_notes.md), not shown: any object linked after overlay 3's language select (its 0x18- and 0x28-byte
// arrays end at 0x027e0bfc) and up to menuState's could hold it, among them its creator src/core/front_end_mode.cpp (if
// linked there) and the overlay 3 screens that use it (FrontEndScreen, SplashScreen, the shop lists, ...). Each
// choice links to the same bytes; only the original's source or map would decide.
#include <nitro/dtcm_begin.h>
// EVIDENCE: the one BackgroundFader (src/core/front_end_mode.cpp makes and deletes it). Was data_027e0bfc.
BackgroundFader* backgroundFader;
#include <nitro/dtcm_end.h>

// The functions come out in the reverse of their order here (the constructor's and destructor's copies last).

BackgroundFader::BackgroundFader() : displayMode(-1) {
    screens[0].bgLayerA = 2;
    screens[0].bgLayerB = 3;
    screens[0].fadeLeft = 0;
    screens[0].fadeStep = 0;
    screens[1].bgLayerA = 6;
    screens[1].bgLayerB = 7;
    screens[1].fadeLeft = 0;
    screens[1].fadeStep = 0;
}

BackgroundFader::~BackgroundFader() {
    removeBackgrounds(this, &screens[0]);
    removeBackgrounds(this, &screens[1]);
}

// REVISIT: match only: the layer is held in a one-field struct. As a plain u32 the compiler gives o and n r5 and
// layer and the new element r4 (the ROM has them the other way round); every other shape tried (see
// docs/2026-11-30_mwcc_compiler_behaviour.md, 2026-12-16) left them so or merged n into layer's register.
struct LayerBox {
    u32 v;
};

// Shows a background on a part at once (on the layer given, or else the other of the part's two).
// EVIDENCE: shows a background on a screen at once (on the layer given, or the other of its two), dropping any fade.
//   Was func_ov003_02115b94.
void showBackground(BackgroundFader* self, BackgroundFaderScreen* bg, const Visual2dMap::H& key, int layer) {
    u32 mode = graphicsManager->getDisplayMode();
    if (bg->shown.ptr != 0 && bg->shown->screenName == key && self->displayMode == mode && layer == -1) {
        bg->shown->visible = 1;
        return;
    }
    self->displayMode = mode;
    RefPtr<Layer> mainLayer = application->getLayer(0);
    if (bg->shown.ptr != 0) {
        mainLayer->removeVisual(bg->shown);
    }
    if (bg->incoming.ptr != 0) {
        mainLayer->removeVisual(bg->incoming);
        bg->incoming = (Visual2dMap*)0;
        bg->fadeLeft = 0;
        bg->fadeStep = 0;
    }
    LayerBox n;
    n.v = bg->bgLayerB;
    if (bg->shown.ptr != 0) {
        if ((int)bg->shown->bgLayer < 4) {
            n.v = 3;
        } else {
            n.v = 7;
        }
    }
    if (layer != -1) {
        n.v = layer;
    }
    bg->shown = new (mapPool) Visual2dMap();
    bg->shown->bgLayer = n.v;
    setMapScreen(bg->shown, key);
    setMapChars(bg->shown, key);
    setMapPalette(bg->shown, key);
    mainLayer->addVisual(bg->shown);
    bg->fadeLeft = 0;
}

// EVIDENCE: takes a screen's two backgrounds off the layer. Was func_ov003_021159f8.
void removeBackgrounds(BackgroundFader* self, BackgroundFaderScreen* bg) {
    RefPtr<Layer> layer = application->getLayer(0);
    if (bg->shown.ptr != 0) {
        layer->removeVisual(bg->shown);
    }
    bg->shown = (Visual2dMap*)0;
    if (bg->incoming.ptr != 0) {
        layer->removeVisual(bg->incoming);
    }
    bg->incoming = (Visual2dMap*)0;
    bg->fadeLeft = 0;
}

// REVISIT: not inlined in the ROM (as setMapPalette); auto_inline off keeps them out of line.
#pragma auto_inline off
// EVIDENCE: sets the map's screenName and hasScreen (as setMapPalette for the palette). Was func_ov003_021159d8.
void setMapScreen(Visual2dMap* self, const Visual2dMap::H& screenName) {
    self->screenName = screenName;
    self->hasScreen = 1;
}

// EVIDENCE: sets the map's charsName and hasChars. Was func_ov003_021159b8.
void setMapChars(Visual2dMap* self, const Visual2dMap::H& charsName) {
    self->charsName = charsName;
    self->hasChars = 1;
}
#pragma auto_inline reset

// Fades a part to another background over the frames given (at once if it has none yet; again from the start if a
// fade runs).
// EVIDENCE: starts a cross-fade of a screen to another background over frames (at once when none is shown). Was
//   func_ov003_02115794.
void fadeToBackground(BackgroundFader* self, BackgroundFaderScreen* bg, const Visual2dMap::H& key, int frames) {
    if (bg->shown.ptr == 0) {
        showBackground(self, bg, key, -1);
        return;
    }
    if (bg->incoming.ptr != 0) {
        removeBackgrounds(self, bg);
        showBackground(self, bg, key, -1);
        return;
    }
    if (key == bg->shown->screenName) {
        return;
    }
    u32 n = bg->bgLayerA;
    if (n == bg->shown->bgLayer) {
        n = bg->bgLayerB;
    }
    bg->incoming = new (mapPool) Visual2dMap();
    bg->incoming->bgLayer = n;
    setMapScreen(bg->incoming, key);
    setMapChars(bg->incoming, key);
    setMapPalette(bg->incoming, key);
    application->getLayer(0)->addVisual(bg->incoming);
    bg->fadeLeft = FX32_CONST(100);
    bg->fadeStep = FX32_CONST(100) / frames;
    // The new layer at 100, the old at 0 (the graphics manager's blend).
    s32 ev1Percent;
    s32 ev2Percent;
    // REVISIT: volatile load forces MWCC to load bg->shown->bgLayer before bg->bgLayerA while emitting `cmp l, cur`.
    u32 cur = *(volatile u32*)&bg->shown->bgLayer;
    if (bg->bgLayerA == cur) {
        ev2Percent = 0;
        ev1Percent = 100;
    } else {
        ev2Percent = 100;
        ev1Percent = 0;
    }
    graphicsManager->setBlendAlpha(12, 12, ev1Percent, ev2Percent, bg == &self->screens[1]);
}

// Runs the fades: when one ends, the background faded in is the one shown.
// EVIDENCE: runs the fades one frame (setBlendAlpha blend of the two BG layers); at the end the incoming background is the
//   shown one. Was func_ov003_02115570.
void updateBackgroundFades(BackgroundFader* self) {
    for (int i = 0; i < 2; i++) {
        BackgroundFaderScreen* bg = &self->screens[i];
        if (bg->fadeLeft > 0) {
            bg->fadeLeft -= bg->fadeStep;
            if (bg->fadeLeft < 0) {
                bg->fadeLeft = 0;
            }
            // The layer shown gets what is left of the fade, the other the rest.
            s32 ev1Percent;
            s32 ev2Percent;
            // REVISIT: volatile load forces MWCC to load bg->shown->bgLayer before bg->bgLayerA while emitting `cmp l, cur`.
            u32 cur = *(volatile u32*)&bg->shown->bgLayer;
            if (bg->bgLayerA == cur) {
                ev1Percent = bg->fadeLeft >> FX32_SHIFT;
                ev2Percent = 100 - ev1Percent;
            } else {
                ev2Percent = bg->fadeLeft >> FX32_SHIFT;
                ev1Percent = 100 - ev2Percent;
            }
            graphicsManager->setBlendAlpha(12, 12, ev1Percent, ev2Percent, i == 1);
            if (bg->fadeLeft == 0) {
                application->getLayer(0)->removeVisual(bg->shown);
                bg->shown = bg->incoming;
                bg->incoming = (Visual2dMap*)0;
            }
        }
    }
}
