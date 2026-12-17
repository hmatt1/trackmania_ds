// Overlay 3, 0x0211bf74..0x0211c938 (.text), 0x021265a8..0x021266bc (.data): one translation unit, Thumb.
//
// SplashScreen, the splash screens (one of the classes 0x02042b70 creates, src/unk_02042a10.cpp), derived
// from GameState directly. Its constructor fills a vector of records (a picture or a video for each screen, the
// time shown, whether a press skips it) by the region (application's getRegion); vf4 runs them, fading the
// screens' brightness (brightnessFade) between them and the backgrounds through the cross-fader (backgroundFader), and
// goes on to 1 after the last. The vector's out-of-line members (MSL) follow the constructor. The functions come in
// the reverse of their order here.
// See docs/2026-12-10_object_ov003_0211bf74_notes.md. Names are placeholders except where the code shows what a thing
// is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>
#include <vector>

#include "unk_02042750.h"
#include "unk_02042aa4.h"
#include "unk_0203df5c.h"
#include "unk_020069b8.h"
#include "unk_02046e5c.h"
#include "unk_020e54c0.h"
#include "unk_020fc1b4.h"
#include "unk_020ffc44.h"

// ---- what the unit uses from elsewhere (dsd's names) ----

// REVISIT: the cross-fader backgroundFader (overlay 3, draft docs/drafts/unk_ov003_02115570.cpp.txt), only what this
// unit uses: its two parts' backgrounds (0x18 bytes each, unk_08 the fade left).
struct BackgroundFaderScreen {
    u8 unk_00[0x08];
    s32 unk_08;
    u8 unk_0C[0x18 - 0x0C];
};
struct BackgroundFader {
    virtual ~BackgroundFader();
    BackgroundFaderScreen unk_04[2];
};

// src/unk_020437a0.cpp: a timer (fx32 seconds) and its direction.
struct Unk_020437a0 {
    fx32 unk_00;
    u8 unk_04;
    void func_020437a0(u32 a);
};

// REVISIT: videoPlayer (src/unk_020fc1b4.h, the video player) as this unit calls its open: with two more arguments
// (0, 0) than the header has. Only open goes through this view; play through the header's class (with the view's play
// the two spilled pointers swap stack slots).
struct Unk_ov003_0211bf74_Video {
    virtual void vf0();
    virtual void vf1();
    virtual int open(const char* path, int a, int b);
};

extern "C" {
extern BackgroundFader* backgroundFader;

// the cross-fader's (overlay 3, ARM)
void updateBackgroundFades(BackgroundFader* o);
void fadeToBackground(BackgroundFader* o, BackgroundFaderScreen* bg, const NameId<MapNames>& key, int frames);
void removeBackgrounds(BackgroundFader* o, BackgroundFaderScreen* bg);
void showBackground(BackgroundFader* o, BackgroundFaderScreen* bg, const NameId<MapNames>& key, int layer);
}

// ---- the unit ----

// A splash screen.
struct Unk_ov003_0211bf74_Rec {
    const char* unk_00;  // the main screen's background, or the video when unk_0C ("": none)
    const char* unk_04;  // the sub screen's background ("": none)
    fx32 unk_08;         // the time after which a press skips it
    u8 unk_0C;           // a video
    u8 unk_0D;           // a press skips it

    Unk_ov003_0211bf74_Rec(const char* a, const char* b, fx32 t, u8 video, u8 skip)
        : unk_00(a), unk_04(b), unk_08(t), unk_0C(video), unk_0D(skip) {}
};

// EVIDENCE: SplashScreen: the splash screens ("LBNintendo/Screen/LBNintendo", "Focus/Screen/FocusSplash",
//   "Focus/Screen/Nadeo", "Firebrand/Screen/Firebrand", by region), shown one after another, then state 1
//   (FrontEndEntryState). Was Unk_ov003_0211c330.
struct SplashScreen : GameState {
    typedef Unk_ov003_0211bf74_Rec Rec;

    s32 unk_10;  // 0: fading in, 1: shown, 2: fading out
    std::vector<Rec> unk_14;
    u32 unk_20;          // the screen shown
    u8 unk_24;           // a video is playing
    Unk_020437a0 unk_28;  // the time shown

    SplashScreen();
    virtual ~SplashScreen();
    virtual void enter(int arg);
    virtual void update(int arg);
    virtual void leave(int arg);
    void func_0211c0a4(BOOL last);
    void func_0211bf74(const Rec* rec, BOOL fade);
};

SplashScreen::SplashScreen() : GameState(2, 1), unk_10(0) {
    unk_20 = 0;
    unk_24 = 0;
    unk_28.unk_00 = 0;
    unk_28.unk_04 = 0;
    switch (application->getRegion()) {
    case 0:
        unk_14.push_back(Rec("LBNintendo/Screen/LBNintendo", "", FX32_CONST(1.5), 0, 0));
        unk_14.push_back(Rec("Focus/Screen/FocusSplash", "Focus/Screen/Nadeo", FX32_CONST(0.5), 0, 1));
        unk_14.push_back(Rec("Firebrand/Screen/Firebrand", "Firebrand/Screen/OctaneEngine",
                                                FX32_CONST(0.5), 0, 1));
        break;
    case 1:
        unk_14.push_back(Rec("LBNintendo/Screen/LBNintendo", "", FX32_CONST(1.5), 0, 0));
        unk_14.push_back(Rec("Focus/Screen/FocusSplash", "Focus/Screen/Nadeo", FX32_CONST(0.5), 0, 1));
        unk_14.push_back(Rec("Frontend/Screen/AtlusLogoBG", "Frontend/Screen/LegalBottomBG",
                                                FX32_CONST(1.5), 0, 1));
        unk_14.push_back(Rec("Firebrand/Screen/Firebrand", "Firebrand/Screen/OctaneEngine",
                                                FX32_CONST(0.5), 0, 1));
        break;
    }
}

SplashScreen::~SplashScreen() {}

void SplashScreen::enter(int arg) {
    func_0211bf74(&unk_14[unk_20], FALSE);
    brightnessFadeToNormal(brightnessFade, 0x3f, 0x3f, 0xf6);
    unk_10 = 0;
}

void SplashScreen::update(int arg) {
    BackgroundFader* f = backgroundFader;
    updateBackgroundFades(f);
    switch (unk_10) {
    case 0:
        if (!brightnessFade->fading && f->unk_04[0].unk_08 <= 0 && f->unk_04[1].unk_08 <= 0) {
            unk_10 = 1;
        }
        break;
    case 1:
        unk_28.func_020437a0(1);
        if (inputDevice->isPressed(1) || inputDevice->isTouchStarted()) {
            Rec* rec = &unk_14[unk_20];
            if (rec->unk_0D && unk_28.unk_00 >= rec->unk_08) {
                if (unk_20 + 1 >= unk_14.size() || unk_14[unk_20 + 1].unk_0C || unk_24) {
                    brightnessFadeToWhite(brightnessFade, 0x3f, 0x3f, 0xf6);
                    unk_10 = 2;
                } else {
                    func_0211c0a4(FALSE);
                }
            }
        }
        if (unk_24 && !videoPlayer->isPlaying()) {
            brightnessFadeToWhite(brightnessFade, 0x3f, 0x3f, 0xf6);
            unk_10 = 2;
            return;
        }
        if (!unk_24 && unk_28.unk_00 >= FX32_CONST(2)) {
            if (unk_20 + 1 >= unk_14.size() || unk_14[unk_20 + 1].unk_0C) {
                brightnessFadeToWhite(brightnessFade, 0x3f, 0x3f, 0xf6);
                unk_10 = 2;
                return;
            }
            func_0211c0a4(FALSE);
            return;
        }
        break;
    case 2:
        if (!brightnessFade->fading) {
            func_0211c0a4(TRUE);
        }
        break;
    }
}

void SplashScreen::leave(int arg) {
    graphicsManager->releaseAllMaps();
}

void SplashScreen::func_0211c0a4(BOOL last) {
    unk_28.unk_00 = 0;
    if (unk_24) {
        videoPlayer->stop();
    }
    u32 size = unk_14.size();  // REVISIT: read before the increment, as in the ROM
    if (++unk_20 >= size) {
        if (!last) {
            brightnessFadeToWhite(brightnessFade, 0x3f, 0x3f, 0xf6);
            unk_10 = 2;
            return;
        }
        videoPlayer->stop();
        graphicsManager->setDisplayMode(4);
        stateMachine->setNextState(1);
        return;
    }
    func_0211bf74(&unk_14[unk_20], last == FALSE);
    brightnessFadeToNormal(brightnessFade, 0x3f, 0x3f, 0xf6);
    unk_10 = 0;
}

void SplashScreen::func_0211bf74(const Rec* rec, BOOL fade) {
    GraphicsManagerBase* g = graphicsManager;
    BackgroundFader* f = backgroundFader;
    g->releaseAllMaps();
    if (rec->unk_0C && !unk_24) {
        g->setDisplayMode(7);
    } else if (unk_24 && !rec->unk_0C) {
        g->setDisplayMode(4);
    }
    unk_24 = rec->unk_0C;
    if (rec->unk_0C && rec->unk_00 != 0) {
        VideoPlayerBase* v = videoPlayer;
        ((Unk_ov003_0211bf74_Video*)v)->open(rec->unk_00, 0, 0);
        v->play();
    } else if (rec->unk_00 != "") {
        if (fade) {
            fadeToBackground(f, &f->unk_04[0], NameId<MapNames>(rec->unk_00), 0x13);
        } else {
            showBackground(f, &f->unk_04[0], NameId<MapNames>(rec->unk_00), -1);
        }
    } else {
        removeBackgrounds(f, &f->unk_04[0]);
    }
    if (rec->unk_04 != "") {
        if (fade) {
            fadeToBackground(f, &f->unk_04[1], NameId<MapNames>(rec->unk_04), 0x13);
        } else {
            showBackground(f, &f->unk_04[1], NameId<MapNames>(rec->unk_04), -1);
        }
    } else {
        removeBackgrounds(f, &f->unk_04[1]);
    }
}
