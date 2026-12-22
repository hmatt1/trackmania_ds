// Overlay 3, 0x02111904..0x02112aa8 (.text), 0x0212189c..0x021218bc (.rodata), 0x02121aec..0x02121b18 (.init),
// 0x02121c34..0x02121c38 (.ctor), 0x02124b64..0x02124c28 (.data), 0x02126e70..0x02126e80 (.bss): one translation
// unit, Thumb code but the copy of the inline vf7 (ARM).
//
// FrontEndScreen, the base of overlay 3's screens (src/overlay3/front_end_menu_item.h), the twin of the first half of the
// main module's MenuScreen (src/menus/menu_screen.cpp): the two menus (titleMenu, itemMenu) made in enter (or in load
// when they are kept, menusAtLoad) and filled by vf8, the link icon (makeLinkIcon), the top and bottom backgrounds through
// the cross-fader (backgroundFader), the fades and the choice of the next screen (vf13, then vf4 once the fades are
// done), the top backgrounds' cycle (vf14), the palette cycle (frontEndCyclePalette) and the three counts
// (drawMedalCounts). The object starts with the copies of the class's inline virtual functions (vf7..vf12, ARM;
// the link keeps vf7's, the others are earlier objects'), then its functions in the reverse of their order here.
// See docs/2026-12-10_object_ov003_02111904_notes.md. Names are placeholders except where the code shows what a thing
// is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "application.h"
#include "menus/ui_nodes.h"
#include "menus/string_helpers.h"
#include "state_machine.h"
#include "network_link.h"
#include "graphics_manager.h"
#include "race_state_machine.h"
#include "input.h"
#include "audio_manager.h"
#include "brightness_fade.h"

#include <nitro/code32.h>
#include "front_end_menu_item.h"
#include <nitro/codereset.h>

// ---- what the unit uses from elsewhere (dsd's names) ----

// REVISIT: the cross-fader backgroundFader (overlay 3, draft docs/drafts/unk_ov003_02115570.cpp.txt), only what this
// unit uses: its two parts' backgrounds (0x18 bytes each, unk_08 the fade left).
struct BackgroundFaderScreen {
    u8 unk_00[0x08];
    s32 fadeLeft;  // See src/overlay3/background_crossfader.cpp. Was unk_08.
    u8 unk_0C[0x18 - 0x0C];
};
struct BackgroundFader {
    virtual ~BackgroundFader();
    BackgroundFaderScreen screens[2];  // See src/overlay3/background_crossfader.cpp. Was unk_04.
};

extern "C" {
extern BackgroundFader* backgroundFader;

// the cross-fader's (overlay 3, ARM)
void updateBackgroundFades(BackgroundFader* self);
void fadeToBackground(BackgroundFader* self, BackgroundFaderScreen* bg, const NameId<MapNames>& key, int frames);
void removeBackgrounds(BackgroundFader* self, BackgroundFaderScreen* bg);
void showBackground(BackgroundFader* self, BackgroundFaderScreen* bg, const NameId<MapNames>& key, int layer);

// the music (src/sound/audio_manager.cpp): plays a track, fading over the time given.
void audioManagerPlayMusic(AudioManager* p, s32 track, fx32 fadeSeconds);
void audioManagerUpdate(AudioManager* p);

MenuNode* makeEntryNode(UiFactory* self, u32 kind, const FxVec2& pos);
UiSpriteEntry* getSpriteEntry(UiFactory* self, u32 spriteIndex);
TextNode* makeText(UiFactory* self, const char* text, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);
Ptr<MenuNode> toNodePtr(MenuNode* text);

void makeLinkIcon(FrontEndScreen* self);
void frontEndCyclePalette(FrontEndScreen* self);
void drawMedalCounts(FrontEndScreen* self, Ptr<Menu> menu, u32 bronze, u32 silver, u32 gold, FxVec2* pos);
}

// ---- the unit ----

// The colours frontEndCyclePalette cycles through (.rodata 0x0212189c), as the main module's 0x020db554.
// EVIDENCE: the 16 colours frontEndCyclePalette (FrontEndScreen) steps through, as menuCycleColors. Was
//   data_ov003_0212189c.
static const u16 frontEndCycleColors[16] = {0x7c00, 0x7c80, 0x7d00, 0x7d80, 0x7e00, 0x7e80, 0x7f00, 0x7f80,
                                            0x7fe0, 0x7f80, 0x7f00, 0x7e80, 0x7e00, 0x7d80, 0x7d00, 0x7c80};

// The cell file of both screens' sprites (vf3).
// EVIDENCE: "FE/Cell/FrontEnd": FrontEndScreen's sprite palette on both screens (vf3). Was data_ov003_02124b64.
const char* frontEndCellName = "FE/Cell/FrontEnd";

// The top backgrounds vf14 cycles through.
// EVIDENCE: the three top backgrounds cycleTopBackground cycles through (topBackgroundIndex). Was data_ov003_02124b68.
const char* topBackgroundNames[3] = {"FrontEnd/Screen/ConceptTopBG", "Frontend/Screen/MainMenuTop2BG",
                                      "Frontend/Screen/MainMenuTop3BG"};

// REVISIT: built by the file's __sinit and read by nothing in the ROM.
static FxVec2 data_ov003_02126e70(FX32_CONST(256), 0);
// The link icon's place (the constructor's linkIconPos).
// EVIDENCE: FrontEndScreen's constructor sets linkIconPos to it. Was data_ov003_02126e78.
static FxVec2 defaultLinkIconPos(FX32_CONST(120), FX32_CONST(172));

FrontEndScreen::FrontEndScreen(u32 index_)
    : GameState(index_, 1), prevScreen(0x98), leaving(0), nextHow(0), nextScreen(0x98), cyclesTopBackground(0), menusAtLoad(0),
      linkIconPos(defaultLinkIconPos), linkIconCell(0), linkIconInItemMenu(0), unk_2E(1), linkIconAlways(0), linkIconVisible(1), hasWaitIcon(0), waitIconVisible(0),
      waitIconTimer(0), topCycleTimer(0), topBackgroundIndex(0), paletteTimer(0), paletteStep(0) {}

FrontEndScreen::~FrontEndScreen() {}

void FrontEndScreen::load(u32 flags) {
    GameState::load(flags);
    if ((flags & 1) && menusAtLoad) {
        titleMenu = new Menu();
        itemMenu = new Menu();
        makeMenus(titleMenu, itemMenu);
        makeLinkIcon(this);
    }
}

void FrontEndScreen::unload(u32 flags) {
    GameState::unload(flags);
    if ((flags & 1) && menusAtLoad) {
        freeMenus(titleMenu, itemMenu);
        linkIcon = (MenuNode*)0;
        waitIcon = (MenuNode*)0;
        titleMenu = (Menu*)0;
        itemMenu = (Menu*)0;
    }
}

void FrontEndScreen::enter(int prevState) {
    leaving = 0;
    nextScreen = 0x98;
    prevScreen = prevState;
    paletteTimer = 0;
    paletteStep = 0;
    AudioManager* audioManager_ = audioManager;
    // REVISIT: the music's track playing (0: none) through the header's bytes.
    if (*(s32*)&audioManager_->unk_00[4] == 0) {
        audioManagerPlayMusic(audioManager_, musicTrack(), FX32_CONST(0.75));
    }
    BrightnessFade* brightnessFade_ = brightnessFade;
    brightnessFadeToNormal(brightnessFade_, 63, 63, 246);
    RefPtr<Layer> layer = application->getLayer(0);
    const char* top = topScreenBackground();
    const char* bottom = bottomScreenBackground();
    BackgroundFader* backgroundFader_ = backgroundFader;
    if (graphicsManager->isMainOnBottom()) {
        const char* top_ = top;
        top = bottom;
        bottom = top_;
    }
    if (top != 0 && *top != 0) {
        if (brightnessFade_->fading == 0 && brightnessFade_->mainBrightness == brightnessFade_->mainTarget) {
            fadeToBackground(backgroundFader_, &backgroundFader_->screens[0], NameId<MapNames>(top), 9);
        } else {
            showBackground(backgroundFader_, &backgroundFader_->screens[0], NameId<MapNames>(top), -1);
        }
    }
    if (bottom != 0 && *bottom != 0) {
        if (brightnessFade_->fading == 0 && brightnessFade_->subBrightness == brightnessFade_->subTarget) {
            fadeToBackground(backgroundFader_, &backgroundFader_->screens[1], NameId<MapNames>(bottom), 9);
        } else {
            showBackground(backgroundFader_, &backgroundFader_->screens[1], NameId<MapNames>(bottom), -1);
        }
    }
    graphicsManager->setSpritePalette(NameId<SpriteNames>(frontEndCellName), 1);
    graphicsManager->setSpritePalette(NameId<SpriteNames>(frontEndCellName), 0);
    if (menusAtLoad) {
        titleMenu.ptr->attachToLayer(layer, 0);
        itemMenu.ptr->attachToLayer(layer, 1);
    } else {
        titleMenu = new Menu(layer, 0);
        itemMenu = new Menu(layer, 1);
        makeMenus(titleMenu, itemMenu);
        makeLinkIcon(this);
    }
    titleMenu.ptr->slideIn(12);
    itemMenu.ptr->slideIn(12);
}

void FrontEndScreen::update(int frames) {
    AudioManager* audio = audioManager;
    audioManagerUpdate(audio);
    updateBackgroundFades(backgroundFader);
    if (linkIcon.ptr != 0) {
        u8 cell = linkIconCell + networkLink->getLinkLevel();
        NodeSprite* icon = &linkIcon.ptr->sprites[0];
        icon->idleCell = cell;
        icon->selectedCell = cell;
        icon->pressedCell = cell;
        Visual2dSprite* sp = icon->sprite.ptr;
        if (sp != 0) {
            sp->animated = 0;
            sp->cell = cell;
            icon->sprite.ptr->visible = linkIconVisible;
        }
    }
    if (waitIcon.ptr != 0) {
        NodeSprite* icon = &waitIcon.ptr->sprites[0];
        int frame = icon->sprite.ptr->cell;
        if (++waitIconTimer > 12) {
            if (++frame > 2) {
                frame = 0;
            }
            waitIconTimer = 0;
        }
        Visual2dSprite* sp = icon->sprite.ptr;
        sp->animated = 0;
        sp->cell = frame;
        waitIcon.ptr->setVisible(waitIconVisible);
    }
    Input* in = inputDevice;
    GraphicsManagerBase* gfx = graphicsManager;
    if (in->isHeld(0x200) || in->isHeld(0x100)) {
        gfx->setScrollingTextSpeed(4);
    } else {
        gfx->setScrollingTextSpeed(1);
    }
    switch (leaving) {
    case 0:
        updateScreen(frames);
        break;
    case 1:
        titleMenu.ptr->update();
        itemMenu.ptr->update();
        // REVISIT: the two fades' "running" words (0x1C, 0x28) through the header's byte arrays, as the twin.
        if (brightnessFade->fading == 0 && *(s32*)&audio->sfxFade[8] == 0 && *(s32*)&audio->musicFade[8] == 0 &&
            !titleMenu.ptr->root.ptr->isAnyMoving() && !itemMenu.ptr->root.ptr->isAnyMoving() &&
            backgroundFader->screens[0].fadeLeft <= 0 && backgroundFader->screens[1].fadeLeft <= 0) {
            switch (nextHow) {
            case 0:
                stateMachine->setNextState(nextScreen);
                break;
            case 1:
                switchMode(1, nextScreen, 1);
                break;
            case 2:
                switchMode(0, nextScreen, 1);
                break;
            }
        }

        break;
    }    if (cyclesTopBackground) {
        cycleTopBackground();
    }
}

void FrontEndScreen::leave(int nextState) {
    graphicsManager->clearSpritePalette(0);
    graphicsManager->clearSpritePalette(1);
    if (menusAtLoad) {
        titleMenu.ptr->moveOut();
        itemMenu.ptr->moveOut();
        titleMenu.ptr->detachFromLayer();
        itemMenu.ptr->detachFromLayer();
    } else {
        freeMenus(titleMenu, itemMenu);
        linkIcon = (MenuNode*)0;
        waitIcon = (MenuNode*)0;
        titleMenu = (Menu*)0;
        itemMenu = (Menu*)0;
    }
    if (nextState == 0x55) {
        BackgroundFader* backgroundFader_ = backgroundFader;
        removeBackgrounds(backgroundFader_, &backgroundFader_->screens[0]);
        removeBackgrounds(backgroundFader_, &backgroundFader_->screens[1]);
    }
    if (nextState == 0x5b) {
        BackgroundFader* backgroundFader_ = backgroundFader;
        removeBackgrounds(backgroundFader_, &backgroundFader_->screens[0]);
        removeBackgrounds(backgroundFader_, &backgroundFader_->screens[1]);
    }
    topBackgroundIndex = 0;
    topCycleTimer = 0;
    graphicsManager->releaseAllMaps();
}

void FrontEndScreen::goTo(s32 nextScreen_, int fade, int fadeOutSound, int how, u8 slideMenusOut) {
    if (fade == 2) {
        brightnessFadeToWhite(brightnessFade, 63, 63, 246);
    } else if (fade == 1) {
        brightnessFadeToBlack(brightnessFade, 63, 63, 246);
    }
    if (slideMenusOut) {
        titleMenu.ptr->slideOut(12);
        itemMenu.ptr->slideOut(12);
    }
    nextScreen = nextScreen_;
    nextHow = how;
    leaving = 1;
}

// The link icon (kind 3, 7, 11 or 15 by the network layer's backend and unk_2E) and the wait icon (sprite entry 0xa1).
// EVIDENCE: makeLinkIcon: makes the wireless link icon's sprite node (linkIcon) at linkIconPos in one of the two menus
//   (FrontEndScreen::update sets its cell to base + networkLink->getLinkLevel()), called by load/enter right after
//   makeMenus. Sessions: on every network screen (NetworkLobbyScreen, NetworkGameSetupScreen, SendTrackScreen,
//   ReceiveTrackScreen) it wrote linkIcon, linkIconCell (6, entry 7's cell) and, with hasWaitIcon, waitIcon
//   (20261217-181048 f52892, -180351 f25453, -181629 f93071, -181630 f23821). Was makeBackButton (F5), func_ov003_02111ccc.
void makeLinkIcon(FrontEndScreen* self) {
    UiFactory* uiFactory_ = uiFactory;
    NetworkLink* n = networkLink;
    if (n->isConnected() || self->linkIconAlways) {
        u32 kind;
        if (n->useWifi != 0) {
            if (self->unk_2E != 0) {
                kind = 15;
            } else {
                kind = 11;
            }
        } else if (self->unk_2E != 0) {
            kind = 7;
        } else {
            kind = 3;
        }
        self->linkIcon = makeEntryNode(uiFactory_, kind, self->linkIconPos);
        if (self->linkIconInItemMenu != 0) {
            self->itemMenu.ptr->addNode(self->linkIcon);
        } else {
            self->titleMenu.ptr->addNode(self->linkIcon);
        }
        self->linkIconCell = getSpriteEntry(uiFactory_, kind)->selectedCell;
    }
    if (self->hasWaitIcon) {
        self->waitIcon = makeEntryNode(uiFactory_, 0xa1, FxVec2(FX32_CONST(116), FX32_CONST(163)));
        self->itemMenu.ptr->addNode(self->waitIcon);
        self->waitIcon.ptr->setVisible(self->waitIconVisible);
    }
}

void FrontEndScreen::cycleTopBackground() {
    if (++topCycleTimer >= 1000) {
        if (++topBackgroundIndex >= 3) {
            topBackgroundIndex = 0;
        }
        BackgroundFader* backgroundFader_ = backgroundFader;
        const char* top = topBackgroundNames[topBackgroundIndex];
        if (top != 0 && *top != 0) {
            if (brightnessFade->mainBrightness == brightnessFade->mainTarget) {
                fadeToBackground(backgroundFader_, &backgroundFader_->screens[0], NameId<MapNames>(top), 9);
            } else {
                showBackground(backgroundFader_, &backgroundFader_->screens[0], NameId<MapNames>(top), -1);
            }
        }
        topCycleTimer = 0;
    }
}

// The three counts (bronze, silver, gold) after the sprites 0x85, 0x86 and 0x87 at pos.
// REVISIT: a non-virtual function of FrontEndScreen (self is not read); its real form is not known. The casts
// stand for whatever kept the second and third counts' x + 43 - width apart from the - 2 (written out, mwcc folds the
// two constants; the ROM loads 0x2b000 and 0x2000 apart). The screens that declare it point here.
// EVIDENCE: drawMedalCounts: the callers (challenge, difficulty, environment, statistics and profile screens) pass
//   the profile record's getMedalCount(2..0, mode) (its medal counts, unk_5C), each drawn as "%d" after one of the
//   sprites 0x85..0x87. Was func_ov003_02111978.
void drawMedalCounts(FrontEndScreen* self, Ptr<Menu> menu, u32 bronze, u32 silver, u32 gold, FxVec2* pos) {
    char buf[4];
    UiFactory* uiFactory_ = uiFactory;
    fx32 px = pos->x;
    fx32 py = pos->y;
    menu.ptr->addNode(makeEntryNode(uiFactory_, 0x85, FxVec2(px, py)));
    formatString(buf, 4, "%d", bronze);
    Ptr<TextNode> text = makeText(uiFactory_, buf, px, py - 0x4fff, 0, 0, 0, FX32_CONST(252));
    text.ptr->setPos(px - text.ptr->size.x - FX32_CONST(2), py - 0x4fff);
    menu.ptr->addNode(toNodePtr(text.ptr));
    menu.ptr->addNode(makeEntryNode(uiFactory_, 0x86, FxVec2(px + FX32_CONST(43), py)));
    formatString(buf, 4, "%d", silver);
    text = makeText(uiFactory_, buf, px + FX32_CONST(43), py - 0x4fff, 0, 0, 0, FX32_CONST(252));
    text.ptr->setPos((fx32)(px + FX32_CONST(43) - text.ptr->size.x) - FX32_CONST(2), py - 0x4fff);
    menu.ptr->addNode(toNodePtr(text.ptr));
    menu.ptr->addNode(makeEntryNode(uiFactory_, 0x87, FxVec2(px + FX32_CONST(86), py)));
    formatString(buf, 4, "%d", gold);
    text = makeText(uiFactory_, buf, px + FX32_CONST(86), py - 0x4fff, 0, 0, 0, FX32_CONST(252));
    text.ptr->setPos((fx32)(px + FX32_CONST(86) - text.ptr->size.x) - FX32_CONST(2), py - 0x4fff);
    menu.ptr->addNode(toNodePtr(text.ptr));
}

// Every fourth call steps the cycle (paletteStep, 0..15) and writes three of its colours to the sub screen's OBJ palette
// (as the main module's cyclePalette, which can also choose the main screen's).
// REVISIT: a non-virtual function of FrontEndScreen (its object, Thumb); its real form is not known. The screens that
// declare it point here.
// EVIDENCE: the overlay's copy of cyclePalette (src/menus/menu_screen.cpp) on the sub screen's OBJ palette; the front-end
//   screens call it each frame. Was func_ov003_02111908.
void frontEndCyclePalette(FrontEndScreen* self) {
    self->paletteTimer++;
    if (self->paletteTimer >= 4) {
        self->paletteStep++;
        if (self->paletteStep >= 16) {
            self->paletteStep = 0;
        }
        s32 behind = self->paletteStep;
        s32 ahead = behind;
        for (int i = 0; i < 3; i++) {
            if (--behind < 0) {
                behind = 15;
            }
            if (++ahead >= 16) {
                ahead = 0;
            }
        }
        u16* pal = (u16*)0x5000600;
        pal[0xda / 2] = frontEndCycleColors[ahead];
        pal[0xdc / 2] = frontEndCycleColors[self->paletteStep];
        pal[0xde / 2] = frontEndCycleColors[behind];
        self->paletteTimer = 0;
    }
}

