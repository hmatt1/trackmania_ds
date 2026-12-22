// BackgroundFader (backgroundFader, overlay 3, made by src/core/front_end_mode.cpp) and its two parts
// (BackgroundFaderScreen): the menus' background cross-fader. src/overlay3/background_crossfader.cpp has its functions
// and says what it is.
#ifndef BACKGROUND_CROSSFADER_H
#define BACKGROUND_CROSSFADER_H

#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "ref_counted.h"

struct Visual2dMap;  // src/graphics/visual2d_map.h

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
    BackgroundFaderScreen screens[2];  // EVIDENCE: [0] main, [1] sub (setBlendAlpha's last argument). Was unk_04, unk_1C.
    u32 displayMode;  // EVIDENCE: graphicsManager->getDisplayMode() when showBackground last set a background; the same one is kept only in the same mode. Was unk_34.

    BackgroundFader();
    virtual ~BackgroundFader();
};

struct MapNames;
template <class T>
struct NameId;

// The one BackgroundFader and its functions (key: a Visual2dMap::H, the map's name; layer: the BG layer of the part
// shown; frames: the fade's length).
extern "C" {
extern BackgroundFader* backgroundFader;

void showBackground(BackgroundFader* self, BackgroundFaderScreen* bg, const NameId<MapNames>& key, int layer);
void fadeToBackground(BackgroundFader* self, BackgroundFaderScreen* bg, const NameId<MapNames>& key, int frames);
void removeBackgrounds(BackgroundFader* self, BackgroundFaderScreen* bg);
void updateBackgroundFades(BackgroundFader* self);
}

#endif
