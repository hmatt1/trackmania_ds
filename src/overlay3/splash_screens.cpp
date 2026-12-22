// Overlay 3, 0x0211bf74..0x0211c938 (.text), 0x021265a8..0x021266bc (.data): one translation unit, Thumb.
//
// SplashScreen, the splash screens (one of the classes 0x02042b70 creates, src/core/state_machine_states.cpp), derived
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

#include "game_state.h"
#include "state_machine.h"
#include "application.h"
#include "name_table.h"
#include "graphics_manager.h"
#include "input.h"
#include "video_player.h"
#include "brightness_fade.h"

// ---- what the unit uses from elsewhere (dsd's names) ----

// REVISIT: the cross-fader backgroundFader (overlay 3, draft docs/drafts/unk_ov003_02115570.cpp.txt), only what this
// unit uses: its two parts' backgrounds (0x18 bytes each, fadeLeft the fade left).
struct BackgroundFaderScreen {
    u8 unk_00[0x08];
    s32 fadeLeft;  // See src/overlay3/background_crossfader.cpp. Was unk_08.
    u8 unk_0C[0x18 - 0x0C];
};
struct BackgroundFader {
    virtual ~BackgroundFader();
    BackgroundFaderScreen screens[2];  // See src/overlay3/background_crossfader.cpp. Was unk_04.
};

// src/core/startup_globals.cpp: a timer (fx32 seconds) and its direction.
struct Timer {
    fx32 seconds;  // EVIDENCE: fx32 seconds, moved by frames * frameTime (advanceFrames). Was unk_00.
    u8 countingDown;  // EVIDENCE: set: advanceFrames takes the time off (not below 0), else adds it. Was unk_04.
    void advanceFrames(u32 frames);
};

// REVISIT: videoPlayer (src/graphics/video_player.h, the video player) as this unit calls its open: with two more arguments
// (0, 0) than the header has. Only open goes through this view; play through the header's class (with the view's play
// the two spilled pointers swap stack slots).
// EVIDENCE: a view of VideoPlayer (videoPlayer; slot 2 open). Was Unk_ov003_0211bf74_Video.
struct VideoPlayerView {
    virtual void vf0();
    virtual void vf1();
    virtual int open(const char* path, int a, int b);
};

extern "C" {
extern BackgroundFader* backgroundFader;

// the cross-fader's (overlay 3, ARM)
void updateBackgroundFades(BackgroundFader* self);
void fadeToBackground(BackgroundFader* self, BackgroundFaderScreen* bg, const NameId<MapNames>& key, int frames);
void removeBackgrounds(BackgroundFader* self, BackgroundFaderScreen* bg);
void showBackground(BackgroundFader* self, BackgroundFaderScreen* bg, const NameId<MapNames>& key, int layer);
}

// ---- the unit ----

// A splash screen.
// EVIDENCE: one splash screen of SplashScreen::pages (a background pair or a video, e.g. "Focus/Screen/FocusSplash" +
//   "Focus/Screen/Nadeo"), shown by showPage. Was Unk_ov003_0211bf74_Rec.
struct SplashPage {
    const char* image;  // EVIDENCE: the main screen's background (showBackground/fadeToBackground [0]), or the video videoPlayer opens when isVideo ("": none). Was unk_00.
    const char* subImage;  // EVIDENCE: the sub screen's background (the fader's [1]; "": none). Was unk_04.
    fx32 skipAfter;  // EVIDENCE: the time shown after which a press skips it (update compares the timer). Was unk_08.
    u8 isVideo;  // EVIDENCE: image is a video (display mode 7, videoPlayer open/play). Was unk_0C.
    u8 skippable;  // EVIDENCE: a press (button 1 or a touch) skips it. Was unk_0D.

    SplashPage(const char* image_, const char* subImage_, fx32 skipAfter_, u8 video, u8 skip)
        : image(image_), subImage(subImage_), skipAfter(skipAfter_), isVideo(video), skippable(skip) {}
};

// EVIDENCE: SplashScreen: the splash screens ("LBNintendo/Screen/LBNintendo", "Focus/Screen/FocusSplash",
//   "Focus/Screen/Nadeo", "Firebrand/Screen/Firebrand", by region), shown one after another, then state 1
//   (FrontEndEntryState). Was Unk_ov003_0211c330.
struct SplashScreen : GameState {
    typedef SplashPage Rec;

    s32 phase;  // EVIDENCE: 0 fading in, 1 shown, 2 fading out (update's switch). Was unk_10.
    std::vector<Rec> pages;  // EVIDENCE: the splash screens to show, filled by region in the constructor. Was unk_14.
    u32 current;  // EVIDENCE: the index in pages shown (nextPage increments it). Was unk_20.
    u8 videoPlaying;  // EVIDENCE: the page shown is a video (copied from isVideo; stops videoPlayer). Was unk_24.
    Timer shownTime;  // EVIDENCE: the time the page has been shown (reset by nextPage, compared to 2 s / skipAfter). Was unk_28.

    SplashScreen();
    virtual ~SplashScreen();
    virtual void enter(int prevState);
    virtual void update(int frames);
    virtual void leave(int nextState);
    void nextPage(BOOL afterFadeOut);
    void showPage(const Rec* rec, BOOL fade);
};

SplashScreen::SplashScreen() : GameState(2, 1), phase(0) {
    current = 0;
    videoPlaying = 0;
    shownTime.seconds = 0;
    shownTime.countingDown = 0;
    switch (application->getRegion()) {
    case 0:
        pages.push_back(Rec("LBNintendo/Screen/LBNintendo", "", FX32_CONST(1.5), 0, 0));
        pages.push_back(Rec("Focus/Screen/FocusSplash", "Focus/Screen/Nadeo", FX32_CONST(0.5), 0, 1));
        pages.push_back(Rec("Firebrand/Screen/Firebrand", "Firebrand/Screen/OctaneEngine",
                                                FX32_CONST(0.5), 0, 1));
        break;
    case 1:
        pages.push_back(Rec("LBNintendo/Screen/LBNintendo", "", FX32_CONST(1.5), 0, 0));
        pages.push_back(Rec("Focus/Screen/FocusSplash", "Focus/Screen/Nadeo", FX32_CONST(0.5), 0, 1));
        pages.push_back(Rec("Frontend/Screen/AtlusLogoBG", "Frontend/Screen/LegalBottomBG",
                                                FX32_CONST(1.5), 0, 1));
        pages.push_back(Rec("Firebrand/Screen/Firebrand", "Firebrand/Screen/OctaneEngine",
                                                FX32_CONST(0.5), 0, 1));
        break;
    }
}

SplashScreen::~SplashScreen() {}

void SplashScreen::enter(int prevState) {
    showPage(&pages[current], FALSE);
    brightnessFadeToNormal(brightnessFade, 0x3f, 0x3f, 0xf6);
    phase = 0;
}

void SplashScreen::update(int frames) {
    BackgroundFader* backgroundFader_ = backgroundFader;
    updateBackgroundFades(backgroundFader_);
    switch (phase) {
    case 0:
        if (!brightnessFade->fading && backgroundFader_->screens[0].fadeLeft <= 0 && backgroundFader_->screens[1].fadeLeft <= 0) {
            phase = 1;
        }
        break;
    case 1:
        shownTime.advanceFrames(1);
        if (inputDevice->isPressed(1) || inputDevice->isTouchStarted()) {
            Rec* rec = &pages[current];
            if (rec->skippable && shownTime.seconds >= rec->skipAfter) {
                if (current + 1 >= pages.size() || pages[current + 1].isVideo || videoPlaying) {
                    brightnessFadeToWhite(brightnessFade, 0x3f, 0x3f, 0xf6);
                    phase = 2;
                } else {
                    nextPage(FALSE);
                }
            }
        }
        if (videoPlaying && !videoPlayer->isPlaying()) {
            brightnessFadeToWhite(brightnessFade, 0x3f, 0x3f, 0xf6);
            phase = 2;
            return;
        }
        if (!videoPlaying && shownTime.seconds >= FX32_CONST(2)) {
            if (current + 1 >= pages.size() || pages[current + 1].isVideo) {
                brightnessFadeToWhite(brightnessFade, 0x3f, 0x3f, 0xf6);
                phase = 2;
                return;
            }
            nextPage(FALSE);
            return;
        }
        break;
    case 2:
        if (!brightnessFade->fading) {
            nextPage(TRUE);
        }
        break;
    }
}

void SplashScreen::leave(int nextState) {
    graphicsManager->releaseAllMaps();
}

// EVIDENCE: goes to the next page (current++, showPage, fade in); after the last, state 1. Was func_0211c0a4.
//   afterFadeOut: TRUE only from phase 2 once the fade to white is over (then the page is shown without a background
//   fade, and past the last page goes to state 1 instead of starting that fade). Was last.
void SplashScreen::nextPage(BOOL afterFadeOut) {
    shownTime.seconds = 0;
    if (videoPlaying) {
        videoPlayer->stop();
    }
    u32 size = pages.size();  // REVISIT: read before the increment, as in the ROM
    if (++current >= size) {
        if (!afterFadeOut) {
            brightnessFadeToWhite(brightnessFade, 0x3f, 0x3f, 0xf6);
            phase = 2;
            return;
        }
        videoPlayer->stop();
        graphicsManager->setDisplayMode(4);
        stateMachine->setNextState(1);
        return;
    }
    showPage(&pages[current], afterFadeOut == FALSE);
    brightnessFadeToNormal(brightnessFade, 0x3f, 0x3f, 0xf6);
    phase = 0;
}

// EVIDENCE: shows a page: opens and plays its video, or shows (fade: fades to) its two backgrounds. Was
//   func_0211bf74.
void SplashScreen::showPage(const Rec* rec, BOOL fade) {
    GraphicsManagerBase* graphicsManager_ = graphicsManager;
    BackgroundFader* backgroundFader_ = backgroundFader;
    graphicsManager_->releaseAllMaps();
    if (rec->isVideo && !videoPlaying) {
        graphicsManager_->setDisplayMode(7);
    } else if (videoPlaying && !rec->isVideo) {
        graphicsManager_->setDisplayMode(4);
    }
    videoPlaying = rec->isVideo;
    if (rec->isVideo && rec->image != 0) {
        VideoPlayerBase* videoPlayer_ = videoPlayer;
        ((VideoPlayerView*)videoPlayer_)->open(rec->image, 0, 0);
        videoPlayer_->play();
    } else if (rec->image != "") {
        if (fade) {
            fadeToBackground(backgroundFader_, &backgroundFader_->screens[0], NameId<MapNames>(rec->image), 0x13);
        } else {
            showBackground(backgroundFader_, &backgroundFader_->screens[0], NameId<MapNames>(rec->image), -1);
        }
    } else {
        removeBackgrounds(backgroundFader_, &backgroundFader_->screens[0]);
    }
    if (rec->subImage != "") {
        if (fade) {
            fadeToBackground(backgroundFader_, &backgroundFader_->screens[1], NameId<MapNames>(rec->subImage), 0x13);
        } else {
            showBackground(backgroundFader_, &backgroundFader_->screens[1], NameId<MapNames>(rec->subImage), -1);
        }
    } else {
        removeBackgrounds(backgroundFader_, &backgroundFader_->screens[1]);
    }
}
