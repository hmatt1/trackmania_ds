// Overlay 3, 0x02111904..0x02112aa8 (.text), 0x0212189c..0x021218bc (.rodata), 0x02121aec..0x02121b18 (.init),
// 0x02121c34..0x02121c38 (.ctor), 0x02124b64..0x02124c28 (.data), 0x02126e70..0x02126e80 (.bss): one translation
// unit, Thumb code but the copy of the inline vf7 (ARM).
//
// FrontEndScreen, the base of overlay 3's screens (src/unk_ov003_0211fbb0.h), the twin of the first half of the
// main module's MenuScreen (src/unk_020b8b00.cpp): the two menus (unk_40, unk_44) made in vf3 (or in vf2 when they
// are kept, unk_21) and filled by vf8, the back button (makeBackButton), the top and bottom backgrounds through
// the cross-fader (backgroundFader), the fades and the choice of the next screen (vf13, then vf4 once the fades are
// done), the top backgrounds' cycle (vf14), the palette cycle (frontEndCyclePalette) and the three counts
// (drawMedalCounts). The object starts with the copies of the class's inline virtual functions (vf7..vf12, ARM;
// the link keeps vf7's, the others are earlier objects'), then its functions in the reverse of their order here.
// See docs/2026-12-10_object_ov003_02111904_notes.md. Names are placeholders except where the code shows what a thing
// is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "unk_0203df5c.h"
#include "unk_0208a960.h"
#include "unk_0208a344.h"
#include "unk_02042aa4.h"
#include "unk_020416bc.h"
#include "unk_02046e5c.h"
#include "unk_020935ac.h"
#include "unk_020e54c0.h"
#include "unk_020f35d0.h"
#include "unk_020ffc44.h"

#include <nitro/code32.h>
#include "unk_ov003_0211fbb0.h"
#include <nitro/codereset.h>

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

extern "C" {
extern BackgroundFader* backgroundFader;

// the cross-fader's (overlay 3, ARM)
void updateBackgroundFades(BackgroundFader* o);
void fadeToBackground(BackgroundFader* o, BackgroundFaderScreen* bg, const NameId<MapNames>& key, int frames);
void removeBackgrounds(BackgroundFader* o, BackgroundFaderScreen* bg);
void showBackground(BackgroundFader* o, BackgroundFaderScreen* bg, const NameId<MapNames>& key, int layer);

// the music (src/unk_0203d16c.cpp): plays a track, fading over the time given.
void audioManagerPlayMusic(AudioManager* p, s32 track, fx32 fadeSeconds);
void audioManagerUpdate(AudioManager* p);

MenuNode* makeEntryNode(UiFactory* m, u32 kind, const Unk_Vec2& pos);
UiSpriteEntry* getSpriteEntry(UiFactory* m, u32 i);
TextNode* makeText(UiFactory* m, const char* s, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);
Unk_Ptr<MenuNode> func_0208f868(MenuNode* p);

void makeBackButton(FrontEndScreen* p);
void frontEndCyclePalette(FrontEndScreen* p);
void drawMedalCounts(FrontEndScreen* p, Unk_Ptr<Menu> b, u32 x, u32 y, u32 z, Unk_Vec2* pos);
}

// ---- the unit ----

// The colours frontEndCyclePalette cycles through (.rodata 0x0212189c), as the main module's 0x020db554.
static const u16 data_ov003_0212189c[16] = {0x7c00, 0x7c80, 0x7d00, 0x7d80, 0x7e00, 0x7e80, 0x7f00, 0x7f80,
                                            0x7fe0, 0x7f80, 0x7f00, 0x7e80, 0x7e00, 0x7d80, 0x7d00, 0x7c80};

// The cell file of both screens' sprites (vf3).
const char* data_ov003_02124b64 = "FE/Cell/FrontEnd";

// The top backgrounds vf14 cycles through.
const char* data_ov003_02124b68[3] = {"FrontEnd/Screen/ConceptTopBG", "Frontend/Screen/MainMenuTop2BG",
                                      "Frontend/Screen/MainMenuTop3BG"};

// REVISIT: built by the file's __sinit and read by nothing in the ROM.
static Unk_Vec2 data_ov003_02126e70(FX32_CONST(256), 0);
// The back button's place (the constructor's unk_24).
static Unk_Vec2 data_ov003_02126e78(FX32_CONST(120), FX32_CONST(172));

FrontEndScreen::FrontEndScreen(u32 index)
    : GameState(index, 1), prevScreen(0x98), leaving(0), nextHow(0), nextScreen(0x98), unk_20(0), unk_21(0),
      unk_24(data_ov003_02126e78), unk_2C(0), unk_2D(0), unk_2E(1), unk_2F(0), unk_30(1), unk_31(0), unk_32(0),
      unk_34(0), unk_38(0), unk_3C(0), unk_50(0), unk_54(0) {}

FrontEndScreen::~FrontEndScreen() {}

void FrontEndScreen::load(u32 flags) {
    GameState::load(flags);
    if ((flags & 1) && unk_21) {
        unk_40 = new Menu();
        unk_44 = new Menu();
        makeMenus(unk_40, unk_44);
        makeBackButton(this);
    }
}

void FrontEndScreen::unload(u32 flags) {
    GameState::unload(flags);
    if ((flags & 1) && unk_21) {
        freeMenus(unk_40, unk_44);
        unk_48 = (MenuNode*)0;
        unk_4C = (MenuNode*)0;
        unk_40 = (Menu*)0;
        unk_44 = (Menu*)0;
    }
}

void FrontEndScreen::enter(int arg) {
    leaving = 0;
    nextScreen = 0x98;
    prevScreen = arg;
    unk_50 = 0;
    unk_54 = 0;
    AudioManager* g = audioManager;
    // REVISIT: the music's track playing (0: none) through the header's bytes.
    if (*(s32*)&g->unk_00[4] == 0) {
        audioManagerPlayMusic(g, musicTrack(), FX32_CONST(0.75));
    }
    BrightnessFade* s = brightnessFade;
    brightnessFadeToNormal(s, 63, 63, 246);
    RefPtr<Layer> layer = application->getLayer(0);
    const char* top = topScreenBackground();
    const char* bottom = bottomScreenBackground();
    BackgroundFader* f = backgroundFader;
    if (graphicsManager->isMainOnBottom()) {
        const char* t = top;
        top = bottom;
        bottom = t;
    }
    if (top != 0 && *top != 0) {
        if (s->fading == 0 && s->mainBrightness == s->mainTarget) {
            fadeToBackground(f, &f->unk_04[0], NameId<MapNames>(top), 9);
        } else {
            showBackground(f, &f->unk_04[0], NameId<MapNames>(top), -1);
        }
    }
    if (bottom != 0 && *bottom != 0) {
        if (s->fading == 0 && s->subBrightness == s->subTarget) {
            fadeToBackground(f, &f->unk_04[1], NameId<MapNames>(bottom), 9);
        } else {
            showBackground(f, &f->unk_04[1], NameId<MapNames>(bottom), -1);
        }
    }
    graphicsManager->setSpritePalette(NameId<SpriteNames>(data_ov003_02124b64), 1);
    graphicsManager->setSpritePalette(NameId<SpriteNames>(data_ov003_02124b64), 0);
    if (unk_21) {
        unk_40.ptr->attachToLayer(layer, 0);
        unk_44.ptr->attachToLayer(layer, 1);
    } else {
        unk_40 = new Menu(layer, 0);
        unk_44 = new Menu(layer, 1);
        makeMenus(unk_40, unk_44);
        makeBackButton(this);
    }
    unk_40.ptr->slideIn(12);
    unk_44.ptr->slideIn(12);
}

void FrontEndScreen::update(int arg) {
    AudioManager* g = audioManager;
    audioManagerUpdate(g);
    updateBackgroundFades(backgroundFader);
    if (unk_48.ptr != 0) {
        u8 v = unk_2C + networkLink->getLinkLevel();
        NodeSprite* c = &unk_48.ptr->sprites[0];
        c->idleCell = v;
        c->selectedCell = v;
        c->pressedCell = v;
        Visual2dSprite* sp = c->sprite.ptr;
        if (sp != 0) {
            sp->animated = 0;
            sp->cell = v;
            c->sprite.ptr->unk_10 = unk_30;
        }
    }
    if (unk_4C.ptr != 0) {
        NodeSprite* c = &unk_4C.ptr->sprites[0];
        int frame = c->sprite.ptr->cell;
        if (++unk_34 > 12) {
            if (++frame > 2) {
                frame = 0;
            }
            unk_34 = 0;
        }
        Visual2dSprite* sp = c->sprite.ptr;
        sp->animated = 0;
        sp->cell = frame;
        unk_4C.ptr->setVisible(unk_32);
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
        updateScreen(arg);
        break;
    case 1:
        unk_40.ptr->update();
        unk_44.ptr->update();
        // REVISIT: the two fades' "running" words (0x1C, 0x28) through the header's byte arrays, as the twin.
        if (brightnessFade->fading == 0 && *(s32*)&g->unk_14[8] == 0 && *(s32*)&g->unk_20[8] == 0 &&
            !unk_40.ptr->root.ptr->isAnyMoving() && !unk_44.ptr->root.ptr->isAnyMoving() &&
            backgroundFader->unk_04[0].unk_08 <= 0 && backgroundFader->unk_04[1].unk_08 <= 0) {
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
    }    if (unk_20) {
        cycleTopBackground();
    }
}

void FrontEndScreen::leave(int arg) {
    graphicsManager->clearSpritePalette(0);
    graphicsManager->clearSpritePalette(1);
    if (unk_21) {
        unk_40.ptr->moveOut();
        unk_44.ptr->moveOut();
        unk_40.ptr->detachFromLayer();
        unk_44.ptr->detachFromLayer();
    } else {
        freeMenus(unk_40, unk_44);
        unk_48 = (MenuNode*)0;
        unk_4C = (MenuNode*)0;
        unk_40 = (Menu*)0;
        unk_44 = (Menu*)0;
    }
    if (arg == 0x55) {
        BackgroundFader* f = backgroundFader;
        removeBackgrounds(f, &f->unk_04[0]);
        removeBackgrounds(f, &f->unk_04[1]);
    }
    if (arg == 0x5b) {
        BackgroundFader* f = backgroundFader;
        removeBackgrounds(f, &f->unk_04[0]);
        removeBackgrounds(f, &f->unk_04[1]);
    }
    unk_3C = 0;
    unk_38 = 0;
    graphicsManager->releaseAllMaps();
}

void FrontEndScreen::goTo(s32 a, int b, int c, int d, u8 e) {
    if (b == 2) {
        brightnessFadeToWhite(brightnessFade, 63, 63, 246);
    } else if (b == 1) {
        brightnessFadeToBlack(brightnessFade, 63, 63, 246);
    }
    if (e) {
        unk_40.ptr->slideOut(12);
        unk_44.ptr->slideOut(12);
    }
    nextScreen = a;
    nextHow = d;
    leaving = 1;
}

// The back button (kind 3, 7, 11 or 15 by the network layer's backend and unk_2E) and the second sprite (0xa1).
// EVIDENCE: makeBackButton: makes the back button's sprite node (unk_48) at unk_24 in one of the two menus, called
//   by load/enter right after makeMenus. Was func_ov003_02111ccc.
void makeBackButton(FrontEndScreen* p) {
    UiFactory* m = uiFactory;
    NetworkLink* n = networkLink;
    if (n->isConnected() || p->unk_2F) {
        u32 kind;
        if (n->unk_00 != 0) {
            if (p->unk_2E != 0) {
                kind = 15;
            } else {
                kind = 11;
            }
        } else if (p->unk_2E != 0) {
            kind = 7;
        } else {
            kind = 3;
        }
        p->unk_48 = makeEntryNode(m, kind, p->unk_24);
        if (p->unk_2D != 0) {
            p->unk_44.ptr->addNode(p->unk_48);
        } else {
            p->unk_40.ptr->addNode(p->unk_48);
        }
        p->unk_2C = getSpriteEntry(m, kind)->selectedCell;
    }
    if (p->unk_31) {
        p->unk_4C = makeEntryNode(m, 0xa1, Unk_Vec2(FX32_CONST(116), FX32_CONST(163)));
        p->unk_44.ptr->addNode(p->unk_4C);
        p->unk_4C.ptr->setVisible(p->unk_32);
    }
}

void FrontEndScreen::cycleTopBackground() {
    if (++unk_38 >= 1000) {
        if (++unk_3C >= 3) {
            unk_3C = 0;
        }
        BackgroundFader* f = backgroundFader;
        const char* top = data_ov003_02124b68[unk_3C];
        if (top != 0 && *top != 0) {
            if (brightnessFade->mainBrightness == brightnessFade->mainTarget) {
                fadeToBackground(f, &f->unk_04[0], NameId<MapNames>(top), 9);
            } else {
                showBackground(f, &f->unk_04[0], NameId<MapNames>(top), -1);
            }
        }
        unk_38 = 0;
    }
}

// The three counts (x, y, z) after the sprites 0x85, 0x86 and 0x87 at pos.
// REVISIT: a non-virtual function of FrontEndScreen (p is not read); its real form is not known. The casts
// stand for whatever kept the second and third counts' x + 43 - width apart from the - 2 (written out, mwcc folds the
// two constants; the ROM loads 0x2b000 and 0x2000 apart).
// EVIDENCE: drawMedalCounts: the callers (challenge, difficulty, environment, statistics and profile screens) pass
//   the profile record's getMedalCount(2..0, mode) (its medal counts, unk_5C), each drawn as "%d" after one of the
//   sprites 0x85..0x87. Was func_ov003_02111978.
void drawMedalCounts(FrontEndScreen* p, Unk_Ptr<Menu> b, u32 x, u32 y, u32 z, Unk_Vec2* pos) {
    char buf[4];
    UiFactory* m = uiFactory;
    fx32 px = pos->x;
    fx32 py = pos->y;
    b.ptr->addNode(makeEntryNode(m, 0x85, Unk_Vec2(px, py)));
    formatString(buf, 4, "%d", x);
    Unk_Ptr<TextNode> t = makeText(m, buf, px, py - 0x4fff, 0, 0, 0, FX32_CONST(252));
    t.ptr->setPos(px - t.ptr->size.x - FX32_CONST(2), py - 0x4fff);
    b.ptr->addNode(func_0208f868(t.ptr));
    b.ptr->addNode(makeEntryNode(m, 0x86, Unk_Vec2(px + FX32_CONST(43), py)));
    formatString(buf, 4, "%d", y);
    t = makeText(m, buf, px + FX32_CONST(43), py - 0x4fff, 0, 0, 0, FX32_CONST(252));
    t.ptr->setPos((fx32)(px + FX32_CONST(43) - t.ptr->size.x) - FX32_CONST(2), py - 0x4fff);
    b.ptr->addNode(func_0208f868(t.ptr));
    b.ptr->addNode(makeEntryNode(m, 0x87, Unk_Vec2(px + FX32_CONST(86), py)));
    formatString(buf, 4, "%d", z);
    t = makeText(m, buf, px + FX32_CONST(86), py - 0x4fff, 0, 0, 0, FX32_CONST(252));
    t.ptr->setPos((fx32)(px + FX32_CONST(86) - t.ptr->size.x) - FX32_CONST(2), py - 0x4fff);
    b.ptr->addNode(func_0208f868(t.ptr));
}

// Every fourth call steps the cycle (unk_54, 0..15) and writes three of its colours to the sub screen's OBJ palette
// (as the main module's cyclePalette, which can also choose the main screen's).
// EVIDENCE: the overlay's copy of cyclePalette (src/unk_020b8b00.cpp) on the sub screen's OBJ palette; the front-end
//   screens call it each frame. Was func_ov003_02111908.
void frontEndCyclePalette(FrontEndScreen* p) {
    p->unk_50++;
    if (p->unk_50 >= 4) {
        p->unk_54++;
        if (p->unk_54 >= 16) {
            p->unk_54 = 0;
        }
        s32 a = p->unk_54;
        s32 b = a;
        for (int i = 0; i < 3; i++) {
            if (--a < 0) {
                a = 15;
            }
            if (++b >= 16) {
                b = 0;
            }
        }
        u16* pal = (u16*)0x5000600;
        pal[0xda / 2] = data_ov003_0212189c[b];
        pal[0xdc / 2] = data_ov003_0212189c[p->unk_54];
        pal[0xde / 2] = data_ov003_0212189c[a];
        p->unk_50 = 0;
    }
}
