// Notes: docs/2026-12-08_object_020b8b00_notes.md.
//
// 0x020b8b00..0x020bc444 (.text), .rodata 0x020db554..0x020db574, .data 0x020e3124..0x020e324c, .bss
// 0x020ffd24..0x020ffd2c, __sinit 0x020d41e8: the object of the
// base screen class MenuScreen (src/unk_020bb914.h). Its small virtual functions are ARM copies at the start, then
// its own functions (Thumb, with ARM getters) in the reverse of their order here, then the std::vector copies of its
// two vectors (0x020bba1c..0x020bc444).
// Names are placeholders except where the code shows what a thing is.
#define UNK_020BB914_OWN 1
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include <vector>

#include "unk_0203df5c.h"
#include "unk_020578d4.h"
#include "unk_02047bfc.h"
#include "unk_0208a960.h"
#include "unk_02042750.h"
#include "unk_020f35d0.h"
#include "unk_020ffc44.h"
#include "unk_020ffc58.h"
#include "unk_02042aa4.h"
#include "unk_020935ac.h"
#include "unk_020ffbe0.h"
#include "unk_02046e5c.h"

struct MenuItem;

struct MenuItemNodes;  // the second vector's element (src/unk_020bb914.h)

// REVISIT: the full layout, only for this object (src/unk_020bb914.h keeps byte arrays for the derived files).
#define UNK_020BB914_OWN_FIELDS                                                                                      \
    Unk_Ptr<MenuNode> unk_1C;                                                                                    \
    Unk_Ptr<MenuNode> unk_20;                                                                                    \
    Unk_Ptr<MenuNode> unk_24; /* the race result screens hide them (0x0208c4d8) */                               \
    Unk_Ptr<MenuNode> unk_28;                                                                                    \
    MenuItemLayout unk_2C;                                                                                          \
    std::vector<MenuItem> unk_64;                                                                                \
    std::vector<MenuItemNodes> unk_70;                                                                             \
    u8 unk_7C;                                                                                                       \
    Unk_Ptr<Menu> unk_80;                                                                                    \
    Unk_Ptr<Menu> unk_84;                                                                                    \
    RefPtr<Visual2dMap> unk_88;                                                                             \
    RefPtr<Visual2dMap> unk_8C;                                                                             \
    u32 unk_90;                                                                                                      \
    u32 unk_94;                                                                                                      \
    u8 unk_98;                                                                                                       \
    s32 unk_9C;                                                                                                      \
    u32 unk_A0;                                                                                                      \
    u8 unk_A4;                                                                                                       \
    s32 unk_A8;                                                                                                      \
    s32 unk_AC;                                                                                                      \
    RefPtr<Layer> unk_B0;                                                                             \
                                                                                                                     \
    void freeBackgrounds();                                                                                            \
    void makeBackgrounds(int side);                                                                                    \
    void makeABButtons(Unk_Ptr<Menu> a, Unk_Ptr<Menu> b);                                            \
    MenuItemNodes makeItemNode(u32 i, const Unk_Vec2* pos);                                                       \
    void addItemSprites(MenuItemNodes* r, u32 i);

#include "unk_020bb914.h"

// ---- what the unit uses from elsewhere (dsd's names) ----

struct RaceTrack {
    u8 unk_00[8];
    s32 unk_08;
};

struct CarAudio {
    u8 unk_00[0x318];
    CarAudio();
};

extern "C" {
extern RaceTrack* raceTrack;
extern CarAudio* carAudio;
extern Application* application;

void carAudioFadeOut(CarAudio* p, s32 id);
void audioManagerFadeOutAll(AudioManager* p, s32 id);
void audioManagerUpdate(AudioManager* p);
void saveScreenStart(s32 a, s32 b, s32 c, s32 d);

struct UiSpriteTable;
extern UiSpriteTable* uiSpriteTable;
MenuNode* makeFittedText(UiSpriteTable* p, const char* s);
MenuNode* makeDownButton(UiSpriteTable* p, int i);
MenuNode* makeUpButton(UiSpriteTable* p, int i);
MenuNode* makeBButton(UiSpriteTable* p, int i);
MenuNode* makeAButton(UiSpriteTable* p, int i);
Unk_Ptr<Font> getFont(UiFactory* m, int i);
UiSpriteEntry* getSpriteEntry(UiFactory* m, u32 i);
TextNode* makeText(UiFactory* m, const char* s, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);
MenuNode* makeEntryNode(UiFactory* m, u32 kind, const Unk_Vec2& pos);
void setNodeSpriteEntry(NodeSprite* g, const UiSpriteEntry* e);
void cyclePalette(MenuScreen* p);
Unk_Ptr<MenuNode> func_0208f868(MenuNode* p);
}

// ---- the unit ----

// Gives a vector's memory back. REVISIT: a guess at a helper; its copies are with the vector's (0x020bba1c, 0x020bba3c).
template <class T>
void Unk_freeVector(std::vector<T>& v) {
    std::vector<T>().swap(v);
}

// The colours cyclePalette cycles through (.rodata 0x020db554).
static const u16 data_020db554[16] = {0x7c00, 0x7c80, 0x7d00, 0x7d80, 0x7e00, 0x7e80, 0x7f00, 0x7f80,
                                      0x7fe0, 0x7f80, 0x7f00, 0x7e80, 0x7e00, 0x7d80, 0x7d00, 0x7c80};

// The place of a row's kind 130 node (addItemSprites); built by the file's __sinit (0x020d41e8).
static Unk_Vec2 data_020ffd24(-0x1bfff, 0x1000);

// The text of a name.
static inline const char* Unk_textOf(const char* name) {
    TextTable* t = textTable;
    return textTableGetText(t, textTableFindId(t, name));
}

MenuItem::MenuItem(const char* name, s32 a, s32 b, u8 c)
    : unk_00(Unk_textOf(name)), unk_04((MenuItemTarget)a), unk_08(b), unk_0C(c),
      unk_10(-1), unk_14(0), unk_18(0), unk_28(0, 0), unk_30(0), unk_34(0, 0), unk_3C(0), unk_40(0, 0) {}

MenuItem::MenuItem(char* text, s32 a, s32 b, u8 c)
    : unk_00(text), unk_04((MenuItemTarget)a), unk_08(b), unk_0C(c), unk_10(-1), unk_14(0), unk_18(0), unk_28(0, 0),
      unk_30(0), unk_34(0, 0), unk_3C(0), unk_40(0, 0) {}

MenuScreen::MenuScreen(u32 index)
    : GameState(index, 2), selected(0), prevScreen(0x98), unk_18(0), unk_19(0), unk_1A(0), unk_1B(0), unk_7C(0),
      unk_94(0), unk_98(0), unk_9C(0x98), unk_A0(0), unk_A4(0) {}

MenuScreen::~MenuScreen() {}

void MenuScreen::load(u32 flags) {
    GameState::load(flags);
    if ((flags & 2) && unk_98) {
        makeBackgrounds(0);
        unk_80 = new Menu();
        unk_84 = new Menu();
        makeMenus(unk_80, unk_84);
    }
}

void MenuScreen::unload(u32 flags) {
    GameState::unload(flags);
    if ((flags & 2) && unk_98) {
        freeMenus(unk_80, unk_84);
        freeBackgrounds();
        unk_80 = (Menu*)0;
        unk_84 = (Menu*)0;
    }
}

void MenuScreen::enter(int arg) {
    if (arg != 81 && arg != 117) {
        prevScreen = arg;
    }
    if (unk_7C) {
        brightnessFadeToNormal(brightnessFade, 63, 63, 246);
    } else {
        brightnessFadeToNormal(brightnessFade, 1, 2, 0x4cd);
    }
    unk_B0 = application->getLayer(0);
    if (arg == 86 || unk_18) {
        graphicsManager->setSpritePalette(NameId<SpriteNames>(topScreenCells()), 1);
        graphicsManager->setSpritePalette(NameId<SpriteNames>(bottomScreenCells()), 0);
    }
    if (unk_98) {
        unk_80.ptr->attachToLayer(unk_B0, 0);
        unk_84.ptr->attachToLayer(unk_B0, 1);
    } else {
        s32 mode = raceSetup->mode;
        if (mode == 6 || mode == 7) {
            unk_19 = 1;
            makeBackgrounds(1);
            unk_84 = new Menu(unk_B0, 0);
            unk_80 = new Menu(unk_B0, 1);
        } else {
            unk_19 = 0;
            makeBackgrounds(0);
            unk_80 = new Menu(unk_B0, 0);
            unk_84 = new Menu(unk_B0, 1);
        }
        makeMenus(unk_80, unk_84);
    }
    unk_94 = 0;
    unk_9C = 0x98;
    unk_A8 = 0;
    unk_AC = 0;
}

void MenuScreen::leave(int arg) {
    if (unk_98) {
        unk_80.ptr->moveOut();
        unk_84.ptr->moveOut();
        unk_80.ptr->detachFromLayer();
        unk_84.ptr->detachFromLayer();
    } else {
        freeMenus(unk_80, unk_84);
        freeBackgrounds();
        unk_80 = (Menu*)0;
        unk_84 = (Menu*)0;
    }
    unk_64.clear();
    Unk_freeVector(unk_64);
    unk_70.clear();
    Unk_freeVector(unk_70);
    unk_1C = (MenuNode*)0;
    unk_20 = (MenuNode*)0;
    unk_24 = (MenuNode*)0;
    unk_28 = (MenuNode*)0;
    unk_B0 = (Layer*)0;
    if (arg == 86) {
        graphicsManager->clearSpritePalette(0);
        graphicsManager->clearSpritePalette(1);
    }
}

#include <nitro/code32.h>
// Sets an element's second picture and a flag (ARM).
// EVIDENCE: sets the map's paletteName (and the flag unk_6D_4 the named constructor also sets); makeBackgrounds
//   passes bottomScreenPalette/topScreenPalette. Was func_020baafc.
// REVISIT: not inlined in the ROM; auto_inline off keeps it out of line.
#pragma auto_inline off
void setMapPalette(Visual2dMap* e, const Visual2dMap::H& h) {
    e->paletteName = h;
    e->unk_6D_4 = 1;
}
#pragma auto_inline reset
#include <nitro/codereset.h>

// EVIDENCE: makeBackgrounds: makes the BG elements named by bottomScreenBackground/Palette and
//   topScreenBackground/Palette (BG layers 6 and 2, swapped when side is 1). Was func_020ba8c8.
void MenuScreen::makeBackgrounds(int side) {
    if (unk_88.ptr == 0 && bottomScreenBackground() && bottomScreenPalette()) {
        Visual2dMap::H h;
        unk_88 = new (mapPool) Visual2dMap(Visual2dMap::H(bottomScreenBackground()));
        setMapPalette(unk_88.ptr, Visual2dMap::H(bottomScreenPalette()));
        if (side == 0) {
            unk_88.ptr->unk_34 = 6;
        } else {
            unk_88.ptr->unk_34 = 2;
        }
        unk_88.ptr->func_02070a04(0, 1);
        unk_88.ptr->unk_10 = 1;
        unk_B0.ptr->func_02057ba4(unk_88.ptr);
    }
    if (unk_8C.ptr == 0 && topScreenBackground() && topScreenPalette()) {
        Visual2dMap::H h;
        unk_8C = new (mapPool) Visual2dMap(Visual2dMap::H(topScreenBackground()));
        setMapPalette(unk_8C.ptr, Visual2dMap::H(topScreenPalette()));
        if (side == 0) {
            unk_8C.ptr->unk_34 = 2;
        } else {
            unk_8C.ptr->unk_34 = 6;
        }
        unk_8C.ptr->func_02070a04(0, 1);
        unk_8C.ptr->unk_10 = 1;
        unk_B0.ptr->func_02057ba4(unk_8C.ptr);
    }
}

// EVIDENCE: freeBackgrounds: takes the two BG elements out of the layer. Was func_020ba7d4.
void MenuScreen::freeBackgrounds() {
    RefPtr<Layer> layer = application->getLayer(0);
    if (unk_88.ptr != 0) {
        layer.ptr->func_02057a10(unk_88.ptr);
    }
    unk_88 = (Visual2dMap*)0;
    if (unk_8C.ptr != 0) {
        layer.ptr->func_02057a10(unk_8C.ptr);
    }
    unk_8C = (Visual2dMap*)0;
}

// REVISIT: the save's track read first (a one-pass loop makes it a load the compiler places before the other side of
// the comparison; docs/2026-11-30_mwcc_compiler_behaviour.md, "Argument before the object").
static inline s32 Unk_020ffc58_getUnk20() {
    for (int i = 0; i < 1; i++) {
        return raceSetup->environment;
    }
    return 0;
}

void MenuScreen::update(int arg) {
    AudioManager* g = audioManager;
    audioManagerUpdate(g);
    switch (unk_94) {
    case 0:
        updateScreen(arg);
        return;
    case 1:
        break;
    default:
        return;
    }
    unk_80.ptr->update();
    unk_84.ptr->update();
    // REVISIT: the two fades' "running" words (0x1C, 0x28) through the header's byte arrays.
    if (brightnessFade->fading != 0 || *(s32*)&g->unk_14[8] != 0 || *(s32*)&g->unk_20[8] != 0 ||
        unk_80.ptr->root.ptr->isAnyMoving() || unk_84.ptr->root.ptr->isAnyMoving()) {
        return;
    }
    switch (unk_A0) {
    case 0:
        stateMachine->setNextState(unk_9C);
        break;
    case 1: {
        // REVISIT: four flags set up front and cleared one after the other (an || chain gives other code).
        BOOL d = TRUE;
        BOOL c = TRUE;
        BOOL b = TRUE;
        BOOL a = TRUE;
        s32 mode;
        if (Unk_020ffc58_getUnk20() == raceTrack->unk_08 && unk_9C != 89) {
            a = FALSE;
        }
        if (!a && unk_9C != 39) {
            b = FALSE;
        }
        if (!b && unk_9C != 86) {
            c = FALSE;
        }
        if (!c && unk_9C != 90) {
            d = FALSE;
        }
        audioManager->unk_2C[1] = d;
        mode = 1;
        if (unk_9C == 62) {
            mode = 3;
            audioManager->unk_2C[1] = 1;
        }
        if (unk_1A) {
            unk_1A = 0;
            saveScreenStart(unk_9C, 1, 1, mode);
        } else {
            switchMode(mode, unk_9C, 1);
        }
        break;
    }
    case 2:
        audioManager->unk_2C[1] = 1;
        if (unk_1A) {
            unk_1A = 0;
            saveScreenStart(unk_9C, 1, 1, 0);
        } else {
            switchMode(0, unk_9C, 1);
        }
        break;
    }
}

void MenuScreen::goTo(u32 a, s32 b, s32 c, s32 d, s32 e) {
    if (b == 2) {
        brightnessFadeToWhite(brightnessFade, 63, 63, 246);
    } else if (b == 1) {
        brightnessFadeToBlack(brightnessFade, 63, 63, 246);
    }
    if (c != 0 || (b == 2 && d == 1 && (a == 86 || a == 90 || a == 39))) {
        if (carAudio == 0) {
            carAudio = new CarAudio();
        }
        carAudioFadeOut(carAudio, 0x333);
        audioManagerFadeOutAll(audioManager, 0x333);
    }
    unk_9C = a;
    unk_A0 = d;
    unk_94 = 1;
}

// REVISIT: the number of a menu's selected node (-1: none); a helper for the temporary's place on the stack.
static inline s32 Unk_selectedOf(Menu* m) {
    Unk_020ba574_Ptr<MenuNode> p = m->getSelectedNode();
    return p.ptr != 0 ? (s32)p.ptr->id : -1;
}

void MenuScreen::updateScreen(int arg) {
    func_020ba594().ptr->update();
    Unk_Ptr<Menu> t = getItemMenu();
    u32 old = selected;
    s32 sel = Unk_selectedOf(t.get());
    if (sel >= 0 && sel < unk_64.size()) {
        selected = sel;
    }
    s32 r = t->update();
    switch (r) {
    case 1000:
        if (unk_64.size() == 0) {
            onConfirmNoItem();
        } else {
            MenuItem* e = &unk_64[selected];
            if (e->unk_04 != 152) {
                if (!onItemChosen(selected)) {
                    break;
                }
                s32 kind = 0;
                if (e->unk_0C) {
                    switch (e->unk_04) {
                    case 5:
                    case 100:
                    case 101:
                    case 102:
                    case 104:
                        kind = 2;
                        break;
                    default:
                        kind = 1;
                        break;
                    }
                }
                goTo(e->unk_04, e->unk_08, 0, kind, 1);
                return;
            } else {
                onConfirmNoItem();
            }
        }
        break;
    case 1001:
        if (onBack()) {
            goTo(unk_2C.unk_04, unk_2C.unk_0C, 0, 0, 1);
        }
        break;
    case 1006:
        selected--;
        if ((s32)selected < 0) {
            selected = unk_64.size() - 1;
        }
        t->selectNodeById(selected);
        break;
    case 1007:
        selected++;
        if (selected >= unk_64.size()) {
            selected = 0;
        }
        t->selectNodeById(selected);
        break;
    default:
        if (r >= 0 && r < unk_64.size()) {
            chooseItem(r);
        } else {
            onButton(r);
        }
        break;
    }
    u32 n = unk_2C.unk_10;
    if (unk_64.size() > n) {
        BOOL moved = FALSE;
        fx32 step = (0x90000 - unk_2C.unk_18) / n;
        if (unk_2C.unk_1C != 0) {
            step = unk_2C.unk_1C;
        }
        if (sel == unk_70[n - 1].unk_00.ptr->id &&
            unk_70[unk_70.size() - 1].unk_00.ptr->id < unk_64.size() - 1) {
            getItemMenu().ptr->removeNode(unk_70[0].unk_00);
            for (u32 j = 1; j < unk_70.size(); j++) {
                unk_70[j].unk_00.ptr->moveDelay = 0;
                s32 w = func_0208f868(unk_70[j].unk_04.ptr).ptr->size.x;
                unk_70[j].unk_00.ptr->moveTo(unk_2C.unk_20 - w, unk_2C.unk_18 + (j - 1) * step, 4);
                unk_70[j - 1] = unk_70[j];
                unk_70[j - 1].unk_08.ptr->setVisible(1);
            }
            MenuItemNodes e = makeItemNode(unk_70[unk_2C.unk_10 - 2].unk_00.ptr->id + 1,
                                              &Unk_Vec2(unk_2C.unk_20, unk_2C.unk_18 + (unk_2C.unk_10 - 1) * step));
            e.unk_08.ptr->setVisible(0);
            getItemMenu().ptr->addNode(e.unk_00);
            unk_70[unk_2C.unk_10 - 1] = e;
            moved = TRUE;
        }
        s32 first = unk_70[0].unk_00.ptr->id;
        if (sel == first && first > 0) {
            getItemMenu().ptr->removeNode(unk_70[unk_70.size() - 1].unk_00);
            for (int j = unk_70.size() - 2; j >= 0; j--) {
                unk_70[j].unk_00.ptr->moveDelay = 0;
                s32 w = func_0208f868(unk_70[j].unk_04.ptr).ptr->size.x;
                unk_70[j].unk_00.ptr->moveTo(unk_2C.unk_20 - w, unk_2C.unk_18 + (j + 1) * step, 4);
                unk_70[j + 1] = unk_70[j];
                unk_70[j + 1].unk_08.ptr->setVisible(1);
            }
            unk_70[unk_70.size() - 1].unk_08.ptr->setVisible(0);
            MenuItemNodes e = makeItemNode(unk_70[1].unk_00.ptr->id - 1, &Unk_Vec2(unk_2C.unk_20, unk_2C.unk_18));
            getItemMenu().ptr->addNode(e.unk_00);
            unk_70[0] = e;
            moved = TRUE;
        }
        if (moved) {
            s32 k = 0;
            for (u32 j = 0; j < unk_70.size(); j++) {
                unk_70[j].unk_00.ptr->moveDelay = k;
                k += 4;
            }
        }
    }
    if (old != selected) {
        updateScrollArrows();
        onSelectionChanged(selected);
    }
    cyclePalette(this);
}

void MenuScreen::updateScrollArrows() {
    if (unk_1C.ptr != 0) {
        if (unk_70.size() != 0 && selected != 0) {
            setNodeSpriteEntry(&unk_1C.ptr->sprites[0], getSpriteEntry(uiFactory, 38));
        } else {
            setNodeSpriteEntry(&unk_1C.ptr->sprites[0], getSpriteEntry(uiFactory, 40));
        }
    }
    if (unk_20.ptr != 0) {
        if (unk_70.size() != 0 && selected < unk_64.size() - 1) {
            setNodeSpriteEntry(&unk_20.ptr->sprites[0], getSpriteEntry(uiFactory, 39));
        } else {
            setNodeSpriteEntry(&unk_20.ptr->sprites[0], getSpriteEntry(uiFactory, 41));
        }
    }
}

void MenuScreen::makeMenus(Unk_Ptr<Menu> a, Unk_Ptr<Menu> b) {
    unk_2C.unk_00 = -1;
    unk_2C.unk_04 = 152;
    unk_2C.unk_08 = 0;
    unk_2C.unk_0C = 0;
    unk_2C.unk_10 = 4;
    unk_2C.unk_14 = 1;
    unk_2C.unk_18 = 0x14000;
    unk_2C.unk_1C = 0;
    unk_2C.unk_20 = 0xf7000;
    unk_2C.unk_28 = 0;
    unk_2C.unk_2C = 2;
    unk_2C.unk_30 = 0;
    unk_2C.unk_34 = 0;
    unk_2C.unk_24 = 1;
    unk_2C.unk_25 = 0;
    unk_64.clear();
    makeItems(&unk_64, &unk_2C);
    TextTable* t = textTable;
    UiFactory* m;
    UiSpriteTable* c = uiSpriteTable;
    m = uiFactory;
    if (unk_2C.unk_00 != -1) {
        a.ptr->addNode(makeFittedText(c, textTableGetText(t, unk_2C.unk_00)));
    }
    if (unk_2C.unk_25) {
        unk_90 = 1;
    } else {
        unk_90 = 1;
        s32 maxH = 0;
        for (u32 i = 0; i < unk_64.size(); i++) {
            Unk_Ptr<TextNode> n = makeText(m, unk_64[i].unk_00, unk_2C.unk_30, unk_2C.unk_34, unk_90,
                                                    unk_2C.unk_2C, 1, 0xd0000);
            if (n.ptr->size.y > maxH) {
                maxH = n.ptr->size.y;
            }
        }
        BOOL big = maxH > getFont(m, unk_90).ptr->lineHeight * 2;
        if (big) {
            unk_90 = 1;
        }
    }
    makeABButtons(a, b);
    onItemsMade();
    makeItemNodes(a, b);
    if (unk_70.size() != 0 && selected != 0) {
        unk_1C = makeUpButton(c, 38);
    } else {
        unk_1C = makeUpButton(c, 40);
    }
    unk_1C.ptr->setPos(0x78000, 0x12000);
    unk_1C.ptr->selectSound = m->moveSound;
    b.ptr->addNode(unk_1C);
    if (selected < unk_64.size() - 1 && unk_64.size() > unk_2C.unk_10) {
        unk_20 = makeDownButton(c, 39);
    } else {
        unk_20 = makeDownButton(c, 41);
    }
    unk_20.ptr->setPos(0x78000, 0x94000);
    unk_20.ptr->selectSound = m->moveSound;
    b.ptr->addNode(unk_20);
    if (unk_2C.unk_14 && unk_64.size() <= unk_2C.unk_10) {
        unk_1C.ptr->setVisible(0);
        unk_20.ptr->setVisible(0);
    }
    // REVISIT: the ROM passes copies (the fields' real type may differ from the parameters').
    b.ptr->setUpNode(Unk_Ptr<MenuNode>(unk_1C));
    b.ptr->setDownNode(Unk_Ptr<MenuNode>(unk_20));
    selected = 0;
}

// EVIDENCE: makes the A button (unk_24, makeAButton: sprite 140, or 23/24 in modes 6/7) and, when the screen has a
//   back target (unk_2C.unk_08), the B button (unk_28, makeBButton), adding them to menu b. Was func_020b952c.
void MenuScreen::makeABButtons(Unk_Ptr<Menu> a, Unk_Ptr<Menu> b) {
    UiSpriteTable* c = uiSpriteTable;
    RaceSetup* s = raceSetup;
    switch (s->mode) {
    case 6:
    case 7:
        if (unk_1B) {
            unk_24 = makeAButton(c, 24);
        } else {
            unk_24 = makeAButton(c, 23);
        }
        break;
    default:
        unk_24 = makeAButton(c, 140);
        break;
    }
    b.ptr->addNode(unk_24);
    if (unk_2C.unk_08 && unk_2C.unk_04 != 152) {
        switch (s->mode) {
        case 6:
        case 7:
            unk_28 = makeBButton(c, 25);
            break;
        default:
            unk_28 = makeBButton(c, 141);
            break;
        }
        b.ptr->addNode(unk_28);
    }
}

// 0x020b9448 is std::vector<MenuItem>::push_back: the derived classes' vf15 call it, and the link keeps this
// object's copy for all of them.
// REVISIT: nothing in this object's code in the ROM calls push_back, so this unused function stands in for whatever
// made the copy here (it places the copy and its helpers, 0x020b9448..0x020b9528, between the neighbours). The link
// drops it, as the ROM's link would have dropped an unused function of the original, so it is not in the ROM.
void func_020b9448_standin(MenuItems* items, const MenuItem* item) {
    items->push_back(*item);
}


void MenuScreen::clearItems() {
    Unk_Ptr<Menu> t = getItemMenu();
    for (u32 i = 0; i < unk_70.size(); i++) {
        t->removeNode(unk_70[i].unk_00);
        unk_70[i].unk_00 = 0;
        unk_70[i].unk_04 = 0;
        unk_70[i].unk_08 = 0;
    }
    unk_70.clear();
    unk_64.clear();
    selected = 0;
}

void MenuScreen::makeItemNodes(Unk_Ptr<Menu> a, Unk_Ptr<Menu> b) {
    u32 n;
    fx32 y = unk_2C.unk_18;
    s32 k = 0;
    n = unk_2C.unk_10;
    if (unk_64.size() <= n) {
        n = unk_64.size();
    }
    unk_70.reserve(n);
    fx32 step = (0x90000 - unk_2C.unk_18) / unk_2C.unk_10;
    if (unk_2C.unk_1C != 0) {
        step = unk_2C.unk_1C;
    }
    for (u32 i = 0; i < n; i++) {
        Unk_Vec2 pos;
        pos.x = unk_2C.unk_20;
        pos.y = y;
        MenuItemNodes r = makeItemNode(i, &pos);
        r.unk_00.ptr->moveDelay = k;
        b.ptr->addNode(r.unk_00);
        unk_70.push_back(r);
        if (i == n - 1) {
            r.unk_08.ptr->setVisible(0);
        }
        y += step;
        k += 4;
    }
}

// EVIDENCE: makeItemNode: makes item i's node, text and sprites at pos (makeItemNodes and the scrolling in
//   updateScreen). Was func_020b8f50.
MenuItemNodes MenuScreen::makeItemNode(u32 i, const Unk_Vec2* pos) {
    MenuItemNodes r;
    MenuItem* e = &unk_64[i];
    UiFactory* m = uiFactory;
    s32 h = getFont(m, unk_90).ptr->lineHeight;
    r.unk_04 = makeText(m, e->unk_00, 0, h / 2, unk_90, 0, 1, 0x100000);
    if (e->unk_04 == 152 || e->unk_04 == 149) {
        r.unk_04.ptr->setPaletteOffset(1);
    }
    s32 w = func_0208f868(r.unk_04.ptr).ptr->size.x;
    r.unk_00 = new MenuNode(pos->x - w, pos->y, w, h + 0x2000, i);
    r.unk_00.ptr->addChild(func_0208f868(r.unk_04.ptr));
    r.unk_00.ptr->navMode = 1;
    r.unk_00.ptr->navAxes = 2;
    r.unk_00.ptr->moveSound = m->moveSound;
    r.unk_00.ptr->selectSound = m->selectSound;
    r.unk_00.ptr->unk_52 = unk_64.size() <= unk_2C.unk_10 && unk_2C.unk_14 == 1;
    addItemSprites(&r, i);
    return r;
}

// EVIDENCE: adds item i's extra nodes to its row: the entry 148 and 130 sprites, the item's two optional sprite
//   entries (unk_30, unk_3C) and its optional second text (unk_18/unk_19); makeItemNode's last step. Was
//   func_020b8c88.
void MenuScreen::addItemSprites(MenuItemNodes* r, u32 i) {
    s32 half;
    fx32 y;
    fx32 x0;
    UiFactory* m = uiFactory;
    MenuItem* e = &unk_64[i];
    half = getFont(m, unk_90).ptr->lineHeight / 2;
    x0 = r->unk_00.ptr->pos.x;
    y = unk_2C.unk_1C - (unk_2C.unk_1C - getFont(uiFactory, unk_90).ptr->lineHeight) / 2 - 0x1000;
    s32 w = r->unk_00.ptr->size.x;
    r->unk_08 = makeEntryNode(
        uiFactory, 148,
        Unk_Vec2((0x100000 - unk_2C.unk_20) + (w - (fx32)((getSpriteEntry(uiFactory, 148)->width << 12) + 0.5)), y));
    r->unk_00.ptr->addChild(r->unk_08);
    r->unk_00.ptr->addChild(makeEntryNode(m, 130, data_020ffd24));
    if (e->unk_30 != 0) {
        r->unk_00.ptr->addChild(
            makeEntryNode(m, e->unk_30, Unk_Vec2(e->unk_34.x - r->unk_00.ptr->getPos().x, e->unk_34.y)));
    }
    if (e->unk_3C != 0) {
        r->unk_00.ptr->addChild(
            makeEntryNode(m, e->unk_3C, Unk_Vec2(e->unk_40.x - r->unk_00.ptr->getPos().x, e->unk_40.y)));
    }
    if (e->unk_18) {
        // REVISIT: released as RefPtr does (no reload), not as Unk_Ptr.
        RefPtr<TextNode> t =
            makeText(uiFactory, e->unk_19, e->unk_28.x - x0, half + e->unk_28.y, 1, 0, 1, 0x100000);
        if (e->unk_04 == 152 || e->unk_04 == 149) {
            t.ptr->setPaletteOffset(1);
        }
        r->unk_00.ptr->addChild(func_0208f868(t.ptr));
    }
}

// EVIDENCE: steps a 16-colour cycle (data_020db554) into three BG palette entries every fourth frame; updateScreen
//   calls it at its end. Was func_020b8be4.
// 0x020b8be4: every fourth call steps the cycle (unk_AC, 0..15) and writes three of its colours to the BG palette
// (sub screen when unk_19 is set).
void cyclePalette(MenuScreen* p) {
    p->unk_A8++;
    if (p->unk_A8 >= 4) {
        p->unk_AC++;
        if (p->unk_AC >= 16) {
            p->unk_AC = 0;
        }
        s32 a = p->unk_AC;
        s32 b = a;
        for (int i = 0; i < 3; i++) {
            if (--a < 0) {
                a = 15;
            }
            if (++b >= 16) {
                b = 0;
            }
        }
        u16* pal = p->unk_19 != 0 ? (u16*)0x5000200 : (u16*)0x5000600;
        pal[0xda / 2] = data_020db554[b];
        pal[0xdc / 2] = data_020db554[p->unk_AC];
        pal[0xde / 2] = data_020db554[a];
        p->unk_A8 = 0;
    }
}

void MenuScreen::chooseItem(u32 i) {
    if (i < unk_64.size()) {
        selected = i;
        MenuItem* e = &unk_64.begin()[i];
        if (e->unk_04 != 0x98 && onItemChosen(i)) {
            s32 mode = 0;
            if (e->unk_0C != 0) {
                switch (e->unk_04) {
                case 5:
                case 100:
                case 101:
                case 102:
                case 104:
                    mode = 2;
                    break;
                default:
                    mode = 1;
                    break;
                }
            }
            goTo(e->unk_04, e->unk_08, 0, mode, 1);
        }
    }
}
