// Notes: docs/2026-12-08_object_020b8b00_notes.md.
//
// 0x020b8b00..0x020bc444 (.text), .rodata 0x020db554..0x020db574, .data 0x020e3124..0x020e324c, .bss
// 0x020ffd24..0x020ffd2c, __sinit 0x020d41e8: the object of the
// base screen class MenuScreen (src/menus/menu_screen.h). Its small virtual functions are ARM copies at the start, then
// its own functions (Thumb, with ARM getters) in the reverse of their order here, then the std::vector copies of its
// two vectors (0x020bba1c..0x020bc444).
// Names are placeholders except where the code shows what a thing is.
#define UNK_020BB914_OWN 1
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include <vector>

#include "application.h"
#include "visual.h"
#include "visual2d_map.h"
#include "menus/ui_nodes.h"
#include "game_state.h"
#include "audio_manager.h"
#include "brightness_fade.h"
#include "race_setup.h"
#include "state_machine.h"
#include "race_state_machine.h"
#include "menus/text_table.h"
#include "graphics_manager.h"

struct MenuItem;

struct MenuItemNodes;  // the second vector's element (src/menus/menu_screen.h)

// REVISIT: the full layout, only for this object (src/menus/menu_screen.h keeps byte arrays for the derived files).
#define UNK_020BB914_OWN_FIELDS                                                                                      \
    Ptr<MenuNode> upArrow;    /* EVIDENCE: makeUpButton (sprites 38/40). Was unk_1C. */                          \
    Ptr<MenuNode> downArrow;  /* EVIDENCE: makeDownButton (sprites 39/41). Was unk_20. */                        \
    Ptr<MenuNode> aButton;    /* EVIDENCE: makeAButton (makeABButtons); the race result screens hide it. Was unk_24. */\
    Ptr<MenuNode> bButton;    /* EVIDENCE: makeBButton (makeABButtons). Was unk_28. */                           \
    MenuItemLayout layout;        /* EVIDENCE: makeItems' second argument (makeMenus). Was unk_2C. */                \
    std::vector<MenuItem> menuItems;     /* EVIDENCE: makeItems' first argument. Was unk_64. */                      \
    std::vector<MenuItemNodes> itemRows; /* EVIDENCE: makeItemNode's rows, one per item shown. Was unk_70. */        \
    u8 fadeInAllPlanes;           /* EVIDENCE: enter fades in planes 63/63 (else 1/2). Was unk_7C. */                \
    Ptr<Menu> titleMenu;      /* EVIDENCE: getTitleMenu returns it. Was unk_80. */                               \
    Ptr<Menu> itemMenu;       /* EVIDENCE: getItemMenu returns it. Was unk_84. */                                \
    RefPtr<Visual2dMap> bottomBackground; /* EVIDENCE: makeBackgrounds: bottomScreenBackground. Was unk_88. */       \
    RefPtr<Visual2dMap> topBackground;    /* EVIDENCE: makeBackgrounds: topScreenBackground. Was unk_8C. */          \
    u32 itemFont;                 /* EVIDENCE: the font makeText/getFont use for the items. Was unk_90. */           \
    u32 leaving;                  /* EVIDENCE: goTo sets 1; update then waits for the fades. Was unk_94. */          \
    u8 menusAtLoad;               /* EVIDENCE: load/unload make/free the menus (not enter/leave). Was unk_98. */     \
    s32 nextScreen;               /* EVIDENCE: goTo's nextScreen_, update switches to it. Was unk_9C. */                     \
    u32 nextHow;                  /* EVIDENCE: goTo's how: 0 setNextState, 1/2 switchMode. Was unk_A0. */              \
    u8 unk_A4;                                                                                                       \
    s32 paletteTimer;             /* EVIDENCE: cyclePalette steps every fourth frame. Was unk_A8. */                 \
    s32 paletteStep;              /* EVIDENCE: cyclePalette's colour (0..15). Was unk_AC. */                         \
    RefPtr<Layer> screenLayer;    /* EVIDENCE: enter: application->getLayer(0). Was unk_B0. */                       \
                                                                                                                     \
    void freeBackgrounds();                                                                                          \
    void makeBackgrounds(int side);                                                                                  \
    void makeABButtons(Ptr<Menu> titleMenu_, Ptr<Menu> itemMenu_);                                            \
    MenuItemNodes makeItemNode(u32 menuItemIndex, const FxVec2* pos);                                              \
    void addItemSprites(MenuItemNodes* r, u32 i);

#include "menus/menu_screen.h"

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

void carAudioFadeOut(CarAudio* self, s32 id);
void audioManagerFadeOutAll(AudioManager* p, s32 id);
void audioManagerUpdate(AudioManager* p);
void saveScreenStart(s32 a, s32 b, s32 c, s32 d);

struct UiSpriteTable;
extern UiSpriteTable* uiSpriteTable;
MenuNode* makeFittedText(UiSpriteTable* self, const char* text_);
MenuNode* makeDownButton(UiSpriteTable* self, int kind);
MenuNode* makeUpButton(UiSpriteTable* self, int kind);
MenuNode* makeBButton(UiSpriteTable* self, int kind);
MenuNode* makeAButton(UiSpriteTable* self, int kind);
Ptr<Font> getFont(UiFactory* self, int fontIndex);
UiSpriteEntry* getSpriteEntry(UiFactory* self, u32 spriteIndex);
TextNode* makeText(UiFactory* self, const char* text, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);
MenuNode* makeEntryNode(UiFactory* self, u32 kind, const FxVec2& pos);
void setNodeSpriteEntry(NodeSprite* self, const UiSpriteEntry* entry);
void cyclePalette(MenuScreen* self);
Ptr<MenuNode> toNodePtr(MenuNode* text);
}

// ---- the unit ----

// Gives a vector's memory back. REVISIT: a guess at a helper; its copies are with the vector's (0x020bba1c, 0x020bba3c).
// NOTE: the name stays freeVector: symbols.txt mangles its instantiations (_Z14Unk_freeVectorI...Ev) at fixed addresses.
template <class T>
void freeVector(std::vector<T>& v) {
    std::vector<T>().swap(v);
}

// The colours cyclePalette cycles through (.rodata 0x020db554).
// EVIDENCE: the 16 colours cyclePalette (MenuScreen) steps through into three BG palette entries. Was data_020db554.
static const u16 menuCycleColors[16] = {0x7c00, 0x7c80, 0x7d00, 0x7d80, 0x7e00, 0x7e80, 0x7f00, 0x7f80,
                                      0x7fe0, 0x7f80, 0x7f00, 0x7e80, 0x7e00, 0x7d80, 0x7d00, 0x7c80};

// The place of a row's kind 130 node (addItemSprites); built by the file's __sinit (0x020d41e8).
// EVIDENCE: where MenuScreen::addItemSprites puts each row's sprite 130 (0x82). Was data_020ffd24.
static FxVec2 menuRowSpritePos(-0x1bfff, 0x1000);

// The text of a name.
static inline const char* getTextByName(const char* name) {
    TextTable* textTable_ = textTable;
    return textTableGetText(textTable_, textTableFindId(textTable_, name));
}

MenuItem::MenuItem(const char* name, s32 target_, s32 fade_, u8 changesMode_)
    : text(getTextByName(name)), target((MenuItemTarget)target_), fade(fade_), changesMode(changesMode_),
      entryIndex(-1), entryFlags(0), hasExtraText(0), extraTextPos(0, 0), sprite(0), spritePos(0, 0), sprite2(0), sprite2Pos(0, 0) {}

MenuItem::MenuItem(char* text_, s32 target_, s32 fade_, u8 changesMode_)
    : text(text_), target((MenuItemTarget)target_), fade(fade_), changesMode(changesMode_), entryIndex(-1), entryFlags(0), hasExtraText(0), extraTextPos(0, 0),
      sprite(0), spritePos(0, 0), sprite2(0), sprite2Pos(0, 0) {}

MenuScreen::MenuScreen(u32 index_)
    : GameState(index_, 2), selected(0), prevScreen(0x98), setCellPalettes(0), screensSwapped(0), saveOnLeave(0), useAltAButtonSprite(0), fadeInAllPlanes(0),
      leaving(0), menusAtLoad(0), nextScreen(0x98), nextHow(0), unk_A4(0) {}

MenuScreen::~MenuScreen() {}

void MenuScreen::load(u32 flags) {
    GameState::load(flags);
    if ((flags & 2) && menusAtLoad) {
        makeBackgrounds(0);
        titleMenu = new Menu();
        itemMenu = new Menu();
        makeMenus(titleMenu, itemMenu);
    }
}

void MenuScreen::unload(u32 flags) {
    GameState::unload(flags);
    if ((flags & 2) && menusAtLoad) {
        freeMenus(titleMenu, itemMenu);
        freeBackgrounds();
        titleMenu = (Menu*)0;
        itemMenu = (Menu*)0;
    }
}

void MenuScreen::enter(int prevState) {
    if (prevState != 81 && prevState != 117) {
        prevScreen = prevState;
    }
    if (fadeInAllPlanes) {
        brightnessFadeToNormal(brightnessFade, 63, 63, 246);
    } else {
        brightnessFadeToNormal(brightnessFade, 1, 2, 0x4cd);
    }
    screenLayer = application->getLayer(0);
    if (prevState == 86 || setCellPalettes) {
        graphicsManager->setSpritePalette(NameId<SpriteNames>(topScreenCells()), 1);
        graphicsManager->setSpritePalette(NameId<SpriteNames>(bottomScreenCells()), 0);
    }
    if (menusAtLoad) {
        titleMenu.ptr->attachToLayer(screenLayer, 0);
        itemMenu.ptr->attachToLayer(screenLayer, 1);
    } else {
        s32 mode = raceSetup->mode;
        if (mode == 6 || mode == 7) {
            screensSwapped = 1;
            makeBackgrounds(1);
            itemMenu = new Menu(screenLayer, 0);
            titleMenu = new Menu(screenLayer, 1);
        } else {
            screensSwapped = 0;
            makeBackgrounds(0);
            titleMenu = new Menu(screenLayer, 0);
            itemMenu = new Menu(screenLayer, 1);
        }
        makeMenus(titleMenu, itemMenu);
    }
    leaving = 0;
    nextScreen = 0x98;
    paletteTimer = 0;
    paletteStep = 0;
}

void MenuScreen::leave(int nextState) {
    if (menusAtLoad) {
        titleMenu.ptr->moveOut();
        itemMenu.ptr->moveOut();
        titleMenu.ptr->detachFromLayer();
        itemMenu.ptr->detachFromLayer();
    } else {
        freeMenus(titleMenu, itemMenu);
        freeBackgrounds();
        titleMenu = (Menu*)0;
        itemMenu = (Menu*)0;
    }
    menuItems.clear();
    freeVector(menuItems);
    itemRows.clear();
    freeVector(itemRows);
    upArrow = (MenuNode*)0;
    downArrow = (MenuNode*)0;
    aButton = (MenuNode*)0;
    bButton = (MenuNode*)0;
    screenLayer = (Layer*)0;
    if (nextState == 86) {
        graphicsManager->clearSpritePalette(0);
        graphicsManager->clearSpritePalette(1);
    }
}

#include <nitro/code32.h>
// Sets an element's second picture and a flag (ARM).
// EVIDENCE: sets the map's paletteName (and the flag hasPalette the named constructor also sets); makeBackgrounds
//   passes bottomScreenPalette/topScreenPalette. Was func_020baafc.
// REVISIT: not inlined in the ROM; auto_inline off keeps it out of line.
#pragma auto_inline off
void setMapPalette(Visual2dMap* self, const Visual2dMap::H& paletteName) {
    self->paletteName = paletteName;
    self->hasPalette = 1;
}
#pragma auto_inline reset
#include <nitro/codereset.h>

// EVIDENCE: makeBackgrounds: makes the BG elements named by bottomScreenBackground/Palette and
//   topScreenBackground/Palette (BG layers 6 and 2, swapped when side is 1). Was func_020ba8c8.
void MenuScreen::makeBackgrounds(int side) {
    if (bottomBackground.ptr == 0 && bottomScreenBackground() && bottomScreenPalette()) {
        Visual2dMap::H h;
        bottomBackground = new (mapPool) Visual2dMap(Visual2dMap::H(bottomScreenBackground()));
        setMapPalette(bottomBackground.ptr, Visual2dMap::H(bottomScreenPalette()));
        if (side == 0) {
            bottomBackground.ptr->bgLayer = 6;
        } else {
            bottomBackground.ptr->bgLayer = 2;
        }
        bottomBackground.ptr->setBgPalette(0, 1);
        bottomBackground.ptr->visible = 1;
        screenLayer.ptr->addVisual(bottomBackground.ptr);
    }
    if (topBackground.ptr == 0 && topScreenBackground() && topScreenPalette()) {
        Visual2dMap::H h;
        topBackground = new (mapPool) Visual2dMap(Visual2dMap::H(topScreenBackground()));
        setMapPalette(topBackground.ptr, Visual2dMap::H(topScreenPalette()));
        if (side == 0) {
            topBackground.ptr->bgLayer = 2;
        } else {
            topBackground.ptr->bgLayer = 6;
        }
        topBackground.ptr->setBgPalette(0, 1);
        topBackground.ptr->visible = 1;
        screenLayer.ptr->addVisual(topBackground.ptr);
    }
}

// EVIDENCE: freeBackgrounds: takes the two BG elements out of the layer. Was func_020ba7d4.
void MenuScreen::freeBackgrounds() {
    RefPtr<Layer> layer = application->getLayer(0);
    if (bottomBackground.ptr != 0) {
        layer.ptr->removeVisual(bottomBackground.ptr);
    }
    bottomBackground = (Visual2dMap*)0;
    if (topBackground.ptr != 0) {
        layer.ptr->removeVisual(topBackground.ptr);
    }
    topBackground = (Visual2dMap*)0;
}

// REVISIT: the save's track read first (a one-pass loop makes it a load the compiler places before the other side of
// the comparison; docs/2026-11-30_mwcc_compiler_behaviour.md, "Argument before the object").
static inline s32 getRaceEnvironment() {
    for (int i = 0; i < 1; i++) {
        return raceSetup->environment;
    }
    return 0;
}

void MenuScreen::update(int frames) {
    AudioManager* audio = audioManager;
    audioManagerUpdate(audio);
    switch (leaving) {
    case 0:
        updateScreen(frames);
        return;
    case 1:
        break;
    default:
        return;
    }
    titleMenu.ptr->update();
    itemMenu.ptr->update();
    // REVISIT: the two fades' "running" words (0x1C, 0x28) through the header's byte arrays.
    if (brightnessFade->fading != 0 || *(s32*)&audio->sfxFade[8] != 0 || *(s32*)&audio->musicFade[8] != 0 ||
        titleMenu.ptr->root.ptr->isAnyMoving() || itemMenu.ptr->root.ptr->isAnyMoving()) {
        return;
    }
    switch (nextHow) {
    case 0:
        stateMachine->setNextState(nextScreen);
        break;
    case 1: {
        // REVISIT: four flags set up front and cleared one after the other (an || chain gives other code).
        BOOL d = TRUE;
        BOOL c = TRUE;
        BOOL b = TRUE;
        BOOL a = TRUE;
        s32 mode;
        if (getRaceEnvironment() == raceTrack->unk_08 && nextScreen != 89) {
            a = FALSE;
        }
        if (!a && nextScreen != 39) {
            b = FALSE;
        }
        if (!b && nextScreen != 86) {
            c = FALSE;
        }
        if (!c && nextScreen != 90) {
            d = FALSE;
        }
        audioManager->fullUnload = d;
        mode = 1;
        if (nextScreen == 62) {
            mode = 3;
            audioManager->fullUnload = 1;
        }
        if (saveOnLeave) {
            saveOnLeave = 0;
            saveScreenStart(nextScreen, 1, 1, mode);
        } else {
            switchMode(mode, nextScreen, 1);
        }
        break;
    }
    case 2:
        audioManager->fullUnload = 1;
        if (saveOnLeave) {
            saveOnLeave = 0;
            saveScreenStart(nextScreen, 1, 1, 0);
        } else {
            switchMode(0, nextScreen, 1);
        }
        break;
    }
}

void MenuScreen::goTo(u32 nextScreen_, s32 fade, s32 fadeOutSound, s32 how, s32 slideMenusOut) {
    if (fade == 2) {
        brightnessFadeToWhite(brightnessFade, 63, 63, 246);
    } else if (fade == 1) {
        brightnessFadeToBlack(brightnessFade, 63, 63, 246);
    }
    if (fadeOutSound != 0 || (fade == 2 && how == 1 && (nextScreen_ == 86 || nextScreen_ == 90 || nextScreen_ == 39))) {
        if (carAudio == 0) {
            carAudio = new CarAudio();
        }
        carAudioFadeOut(carAudio, 0x333);
        audioManagerFadeOutAll(audioManager, 0x333);
    }
    nextScreen = nextScreen_;
    nextHow = how;
    leaving = 1;
}

// REVISIT: the number of a menu's selected node (-1: none); a helper for the temporary's place on the stack.
static inline s32 getSelectedNodeId(Menu* self) {
    MenuNodeSelectedPtr<MenuNode> selectedNode = self->getSelectedNode();
    return selectedNode.ptr != 0 ? (s32)selectedNode.ptr->id : -1;
}

void MenuScreen::updateScreen(int frames) {
    getTitleMenu().ptr->update();
    Ptr<Menu> menu = getItemMenu();
    u32 old = selected;
    s32 sel = getSelectedNodeId(menu.get());
    if (sel >= 0 && sel < menuItems.size()) {
        selected = sel;
    }
    s32 result = menu->update();
    switch (result) {
    case 1000:
        if (menuItems.size() == 0) {
            onConfirmNoTarget();
        } else {
            MenuItem* item = &menuItems[selected];
            if (item->target != 152) {
                if (!onItemChosen(selected)) {
                    break;
                }
                s32 how = 0;
                if (item->changesMode) {
                    switch (item->target) {
                    case 5:
                    case 100:
                    case 101:
                    case 102:
                    case 104:
                        how = 2;
                        break;
                    default:
                        how = 1;
                        break;
                    }
                }
                goTo(item->target, item->fade, 0, how, 1);
                return;
            } else {
                onConfirmNoTarget();
            }
        }
        break;
    case 1001:
        if (onBack()) {
            goTo(layout.backScreen, layout.backFade, 0, 0, 1);
        }
        break;
    case 1006:
        selected--;
        if ((s32)selected < 0) {
            selected = menuItems.size() - 1;
        }
        menu->selectNodeById(selected);
        break;
    case 1007:
        selected++;
        if (selected >= menuItems.size()) {
            selected = 0;
        }
        menu->selectNodeById(selected);
        break;
    default:
        if (result >= 0 && result < menuItems.size()) {
            chooseItem(result);
        } else {
            onOtherResult(result);
        }
        break;
    }
    u32 n = layout.shownCount;
    if (menuItems.size() > n) {
        BOOL moved = FALSE;
        fx32 step = (0x90000 - layout.firstY) / n;
        if (layout.itemStep != 0) {
            step = layout.itemStep;
        }
        if (sel == itemRows[n - 1].node.ptr->id &&
            itemRows[itemRows.size() - 1].node.ptr->id < menuItems.size() - 1) {
            getItemMenu().ptr->removeNode(itemRows[0].node);
            for (u32 j = 1; j < itemRows.size(); j++) {
                itemRows[j].node.ptr->moveDelay = 0;
                s32 w = toNodePtr(itemRows[j].text.ptr).ptr->size.x;
                itemRows[j].node.ptr->moveTo(layout.itemRightX - w, layout.firstY + (j - 1) * step, 4);
                itemRows[j - 1] = itemRows[j];
                itemRows[j - 1].entry148Sprite.ptr->setVisible(1);
            }
            MenuItemNodes rowNodes = makeItemNode(itemRows[layout.shownCount - 2].node.ptr->id + 1,
                                              &FxVec2(layout.itemRightX, layout.firstY + (layout.shownCount - 1) * step));
            rowNodes.entry148Sprite.ptr->setVisible(0);
            getItemMenu().ptr->addNode(rowNodes.node);
            itemRows[layout.shownCount - 1] = rowNodes;
            moved = TRUE;
        }
        s32 first = itemRows[0].node.ptr->id;
        if (sel == first && first > 0) {
            getItemMenu().ptr->removeNode(itemRows[itemRows.size() - 1].node);
            for (int j = itemRows.size() - 2; j >= 0; j--) {
                itemRows[j].node.ptr->moveDelay = 0;
                s32 w = toNodePtr(itemRows[j].text.ptr).ptr->size.x;
                itemRows[j].node.ptr->moveTo(layout.itemRightX - w, layout.firstY + (j + 1) * step, 4);
                itemRows[j + 1] = itemRows[j];
                itemRows[j + 1].entry148Sprite.ptr->setVisible(1);
            }
            itemRows[itemRows.size() - 1].entry148Sprite.ptr->setVisible(0);
            MenuItemNodes rowNodes = makeItemNode(itemRows[1].node.ptr->id - 1, &FxVec2(layout.itemRightX, layout.firstY));
            getItemMenu().ptr->addNode(rowNodes.node);
            itemRows[0] = rowNodes;
            moved = TRUE;
        }
        if (moved) {
            s32 k = 0;
            for (u32 j = 0; j < itemRows.size(); j++) {
                itemRows[j].node.ptr->moveDelay = k;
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
    if (upArrow.ptr != 0) {
        if (itemRows.size() != 0 && selected != 0) {
            setNodeSpriteEntry(&upArrow.ptr->sprites[0], getSpriteEntry(uiFactory, 38));
        } else {
            setNodeSpriteEntry(&upArrow.ptr->sprites[0], getSpriteEntry(uiFactory, 40));
        }
    }
    if (downArrow.ptr != 0) {
        if (itemRows.size() != 0 && selected < menuItems.size() - 1) {
            setNodeSpriteEntry(&downArrow.ptr->sprites[0], getSpriteEntry(uiFactory, 39));
        } else {
            setNodeSpriteEntry(&downArrow.ptr->sprites[0], getSpriteEntry(uiFactory, 41));
        }
    }
}

void MenuScreen::makeMenus(Ptr<Menu> titleMenu_, Ptr<Menu> itemMenu_) {
    layout.title = -1;
    layout.backScreen = 152;
    layout.hasBack = 0;
    layout.backFade = 0;
    layout.shownCount = 4;
    layout.wraps = 1;
    layout.firstY = 0x14000;
    layout.itemStep = 0;
    layout.itemRightX = 0xf7000;
    layout.unk_28 = 0;
    layout.itemHAlign = 2;
    layout.itemTextX = 0;
    layout.itemTextY = 0;
    layout.unk_24 = 1;
    layout.fixedItemFont = 0;
    menuItems.clear();
    makeItems(&menuItems, &layout);
    TextTable* texts = textTable;
    UiFactory* factory;
    UiSpriteTable* sprites = uiSpriteTable;
    factory = uiFactory;
    if (layout.title != -1) {
        titleMenu_.ptr->addNode(makeFittedText(sprites, textTableGetText(texts, layout.title)));
    }
    if (layout.fixedItemFont) {
        itemFont = 1;
    } else {
        itemFont = 1;
        s32 maxH = 0;
        for (u32 i = 0; i < menuItems.size(); i++) {
            Ptr<TextNode> n = makeText(factory, menuItems[i].text, layout.itemTextX, layout.itemTextY, itemFont,
                                                    layout.itemHAlign, 1, 0xd0000);
            if (n.ptr->size.y > maxH) {
                maxH = n.ptr->size.y;
            }
        }
        BOOL big = maxH > getFont(factory, itemFont).ptr->lineHeight * 2;
        if (big) {
            itemFont = 1;
        }
    }
    makeABButtons(titleMenu_, itemMenu_);
    onItemsMade();
    makeItemNodes(titleMenu_, itemMenu_);
    if (itemRows.size() != 0 && selected != 0) {
        upArrow = makeUpButton(sprites, 38);
    } else {
        upArrow = makeUpButton(sprites, 40);
    }
    upArrow.ptr->setPos(0x78000, 0x12000);
    upArrow.ptr->selectSound = factory->moveSound;
    itemMenu_.ptr->addNode(upArrow);
    if (selected < menuItems.size() - 1 && menuItems.size() > layout.shownCount) {
        downArrow = makeDownButton(sprites, 39);
    } else {
        downArrow = makeDownButton(sprites, 41);
    }
    downArrow.ptr->setPos(0x78000, 0x94000);
    downArrow.ptr->selectSound = factory->moveSound;
    itemMenu_.ptr->addNode(downArrow);
    if (layout.wraps && menuItems.size() <= layout.shownCount) {
        upArrow.ptr->setVisible(0);
        downArrow.ptr->setVisible(0);
    }
    // REVISIT: the ROM passes copies (the fields' real type may differ from the parameters').
    itemMenu_.ptr->setUpNode(Ptr<MenuNode>(upArrow));
    itemMenu_.ptr->setDownNode(Ptr<MenuNode>(downArrow));
    selected = 0;
}

// EVIDENCE: makes the A button (aButton, makeAButton: sprite 140, or 23/24 in modes 6/7) and, when the screen has a
//   back target (layout.hasBack, backScreen not 152), the B button (bButton, makeBButton), adding them to itemMenu_. Was func_020b952c.
void MenuScreen::makeABButtons(Ptr<Menu> titleMenu_, Ptr<Menu> itemMenu_) {
    UiSpriteTable* uiSpriteTable_ = uiSpriteTable;
    RaceSetup* raceSetup_ = raceSetup;
    switch (raceSetup_->mode) {
    case 6:
    case 7:
        if (useAltAButtonSprite) {
            aButton = makeAButton(uiSpriteTable_, 24);
        } else {
            aButton = makeAButton(uiSpriteTable_, 23);
        }
        break;
    default:
        aButton = makeAButton(uiSpriteTable_, 140);
        break;
    }
    itemMenu_.ptr->addNode(aButton);
    if (layout.hasBack && layout.backScreen != 152) {
        switch (raceSetup_->mode) {
        case 6:
        case 7:
            bButton = makeBButton(uiSpriteTable_, 25);
            break;
        default:
            bButton = makeBButton(uiSpriteTable_, 141);
            break;
        }
        itemMenu_.ptr->addNode(bButton);
    }
}

// 0x020b9448 is std::vector<MenuItem>::push_back: the derived classes' vf15 call it, and the link keeps this
// object's copy for all of them.
// REVISIT: nothing in this object's code in the ROM calls push_back, so this unused function stands in for whatever
// made the copy here (it places the copy and its helpers, 0x020b9448..0x020b9528, between the neighbours). The link
// drops it, as the ROM's link would have dropped an unused function of the original, so it is not in the ROM.
// Was func_020b9448_standin: std::__vec_deleter<MenuItem>::push_back stand-in — items->push_back(*item).
void MenuItem_push_back_standin(MenuItems* items, const MenuItem* item) {
    items->push_back(*item);
}


void MenuScreen::clearItems() {
    Ptr<Menu> itemMenu_ = getItemMenu();
    for (u32 i = 0; i < itemRows.size(); i++) {
        itemMenu_->removeNode(itemRows[i].node);
        itemRows[i].node = 0;
        itemRows[i].text = 0;
        itemRows[i].entry148Sprite = 0;
    }
    itemRows.clear();
    menuItems.clear();
    selected = 0;
}

void MenuScreen::makeItemNodes(Ptr<Menu> titleMenu_, Ptr<Menu> itemMenu_) {
    u32 n;
    fx32 y = layout.firstY;
    s32 k = 0;
    n = layout.shownCount;
    if (menuItems.size() <= n) {
        n = menuItems.size();
    }
    itemRows.reserve(n);
    fx32 step = (0x90000 - layout.firstY) / layout.shownCount;
    if (layout.itemStep != 0) {
        step = layout.itemStep;
    }
    for (u32 i = 0; i < n; i++) {
        FxVec2 pos;
        pos.x = layout.itemRightX;
        pos.y = y;
        MenuItemNodes nodes = makeItemNode(i, &pos);
        nodes.node.ptr->moveDelay = k;
        itemMenu_.ptr->addNode(nodes.node);
        itemRows.push_back(nodes);
        if (i == n - 1) {
            nodes.entry148Sprite.ptr->setVisible(0);
        }
        y += step;
        k += 4;
    }
}

// EVIDENCE: makeItemNode: makes item menuItemIndex's node, text and sprites at pos (makeItemNodes and the scrolling in
//   updateScreen). Was func_020b8f50.
MenuItemNodes MenuScreen::makeItemNode(u32 menuItemIndex, const FxVec2* pos) {
    MenuItemNodes nodes;
    MenuItem* menuItem = &menuItems[menuItemIndex];
    UiFactory* uiFactory_ = uiFactory;
    s32 lineHeight = getFont(uiFactory_, itemFont).ptr->lineHeight;
    nodes.text = makeText(uiFactory_, menuItem->text, 0, lineHeight / 2, itemFont, 0, 1, 0x100000);
    if (menuItem->target == 152 || menuItem->target == 149) {
        nodes.text.ptr->setPaletteOffset(1);
    }
    s32 w = toNodePtr(nodes.text.ptr).ptr->size.x;
    nodes.node = new MenuNode(pos->x - w, pos->y, w, lineHeight + 0x2000, menuItemIndex);
    nodes.node.ptr->addChild(toNodePtr(nodes.text.ptr));
    nodes.node.ptr->navMode = 1;
    nodes.node.ptr->navAxes = 2;
    nodes.node.ptr->moveSound = uiFactory_->moveSound;
    nodes.node.ptr->selectSound = uiFactory_->selectSound;
    nodes.node.ptr->wraps = menuItems.size() <= layout.shownCount && layout.wraps == 1;
    addItemSprites(&nodes, menuItemIndex);
    return nodes;
}

// EVIDENCE: adds item menuItemIndex's extra nodes to its row: the entry 148 and 130 sprites, the item's two optional sprite
//   entries (unk_30, unk_3C) and its optional second text (unk_18/unk_19); makeItemNode's last step. Was
//   func_020b8c88.
void MenuScreen::addItemSprites(MenuItemNodes* nodes, u32 menuItemIndex) {
    s32 half;
    fx32 y;
    fx32 nodeX;
    UiFactory* uiFactory_ = uiFactory;
    MenuItem* menuItem = &menuItems[menuItemIndex];
    half = getFont(uiFactory_, itemFont).ptr->lineHeight / 2;
    nodeX = nodes->node.ptr->pos.x;
    y = layout.itemStep - (layout.itemStep - getFont(uiFactory, itemFont).ptr->lineHeight) / 2 - 0x1000;
    s32 w = nodes->node.ptr->size.x;
    nodes->entry148Sprite = makeEntryNode(
        uiFactory, 148,
        FxVec2((0x100000 - layout.itemRightX) + (w - (fx32)((getSpriteEntry(uiFactory, 148)->width << 12) + 0.5)), y));
    nodes->node.ptr->addChild(nodes->entry148Sprite);
    nodes->node.ptr->addChild(makeEntryNode(uiFactory_, 130, menuRowSpritePos));
    if (menuItem->sprite != 0) {
        nodes->node.ptr->addChild(
            makeEntryNode(uiFactory_, menuItem->sprite, FxVec2(menuItem->spritePos.x - nodes->node.ptr->getPos().x, menuItem->spritePos.y)));
    }
    if (menuItem->sprite2 != 0) {
        nodes->node.ptr->addChild(
            makeEntryNode(uiFactory_, menuItem->sprite2, FxVec2(menuItem->sprite2Pos.x - nodes->node.ptr->getPos().x, menuItem->sprite2Pos.y)));
    }
    if (menuItem->hasExtraText) {
        // REVISIT: released as RefPtr does (no reload), not as Ptr.
        RefPtr<TextNode> text =
            makeText(uiFactory, menuItem->extraText, menuItem->extraTextPos.x - nodeX, half + menuItem->extraTextPos.y, 1, 0, 1, 0x100000);
        if (menuItem->target == 152 || menuItem->target == 149) {
            text.ptr->setPaletteOffset(1);
        }
        nodes->node.ptr->addChild(toNodePtr(text.ptr));
    }
}

// EVIDENCE: steps a 16-colour cycle (menuCycleColors) into three BG palette entries every fourth frame; updateScreen
//   calls it at its end. Was func_020b8be4.
// 0x020b8be4: every fourth call steps the cycle (paletteStep, 0..15) and writes three of its colours to the BG
// palette (sub screen when screensSwapped is set).
void cyclePalette(MenuScreen* self) {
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
        u16* pal = self->screensSwapped != 0 ? (u16*)0x5000200 : (u16*)0x5000600;
        pal[0xda / 2] = menuCycleColors[ahead];
        pal[0xdc / 2] = menuCycleColors[self->paletteStep];
        pal[0xde / 2] = menuCycleColors[behind];
        self->paletteTimer = 0;
    }
}

void MenuScreen::chooseItem(u32 menuItemIndex) {
    if (menuItemIndex < menuItems.size()) {
        selected = menuItemIndex;
        MenuItem* item = &menuItems.begin()[menuItemIndex];
        if (item->target != 0x98 && onItemChosen(menuItemIndex)) {
            s32 how = 0;
            if (item->changesMode != 0) {
                switch (item->target) {
                case 5:
                case 100:
                case 101:
                case 102:
                case 104:
                    how = 2;
                    break;
                default:
                    how = 1;
                    break;
                }
            }
            goTo(item->target, item->fade, 0, how, 1);
        }
    }
}

