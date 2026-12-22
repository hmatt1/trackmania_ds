// Overlay 3, 0x0210afb4..0x0210c0b0 (.text), 0x02124100..0x02124170 (.data): one translation unit, Thumb code but the
// copies of the class's inline destructor and vf25 (ARM).
//
// ScrollingTextScreen (src/overlay3/scrolling_text_base.h), the base of the credits (src/overlay3/credits.cpp): a screen of
// texts that scroll up. enter sets the graphics manager's mode 4 (the old one kept in savedDisplayMode, put back by leave) and puts
// three sprites of the cells vf21 names on the screens; vf8 makes the texts (ScrollingTextScreen::makeTextTree, through vf15), the
// up and down arrows (nodes 1008 and 1009, when vf16 says so), a third node and the backgrounds vf18..vf20 name;
// vf7 scrolls the texts (faster up or down with the keys 0x40/0x80), puts those that come into view into the tree
// and takes out those that leave it, calls vf25 when the last one has gone by, vf23/vf24 for the arrows, and leaves
// for vf17's state on node 1001; vf9 takes everything down again.
// The object starts with the ARM copies of the inline destructor (D1), vf25 and D0 (those of vf16, vf23 and vf24 are
// the credits' object's, linked first), then its Thumb functions in the reverse of their order here, then the copy of
// freeVector (0x0210c084, before the share host menu's object).
// See docs/2026-12-10_object_ov003_0210afb4_notes.md. Names are placeholders except where the code shows what a thing
// is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "menus/ui_nodes.h"
#include "application.h"
#include "graphics_manager.h"
#include "visual2d_map.h"
#include "input.h"
#include "brightness_fade.h"

#include <nitro/code32.h>
#include "scrolling_text_base.h"
#include <nitro/codereset.h>

// ---- what the unit uses from elsewhere (dsd's names) ----

struct UiSpriteTable;

// REVISIT: only what is used here (src/core/front_end_mode.cpp creates it; as src/menus/shop_block_list_screen.cpp has it).
struct BackgroundFaderScreen {
    u8 unk_00[0x18];
};

struct BackgroundFader {
    u8 unk_00[0x04];
    BackgroundFaderScreen screens[2];  // See src/overlay3/background_crossfader.cpp. Was unk_04, unk_1C.
};

extern "C" {
extern UiSpriteTable* uiSpriteTable;
extern BackgroundFader* backgroundFader;

MenuNode* makeButton(UiFactory* self, u32 kind, u32 id, u32 keys, const FxVec2& pos);
MenuNode* makeBButton(UiSpriteTable* self, u32 kind);
UiSpriteEntry* getSpriteEntry(UiFactory* self, u32 spriteIndex);

// backgroundFader's functions (overlay 3, ARM)
void removeBackgrounds(BackgroundFader* self, BackgroundFaderScreen* bg);
}

// ---- the unit ----

// Gives a vector's memory back. REVISIT: as src/menus/menu_screen.cpp's helper (a guess there too); defined here again,
// as a template its copy for the texts' vector is this object's (0x0210c084).
// NOTE: the name stays freeVector: symbols.txt mangles its instantiations (_Z14Unk_freeVectorI...Ev) at fixed addresses.
template <class T>
void freeVector(std::vector<T>& v) {
    std::vector<T>().swap(v);
}

ScrollingTextScreen::ScrollingTextScreen(u32 index_) : FrontEndScreen(index_), unk_58(0), scrollY(0), savedDisplayMode(-1) {}

void ScrollingTextScreen::enter(int prevState) {
    BackgroundFader* backgroundFader_ = backgroundFader;
    removeBackgrounds(backgroundFader_, &backgroundFader_->screens[0]);
    removeBackgrounds(backgroundFader_, &backgroundFader_->screens[1]);
    GraphicsManagerBase* graphicsManager_ = graphicsManager;
    savedDisplayMode = graphicsManager_->getDisplayMode();
    if (savedDisplayMode != 4) {
        graphicsManager_->setDisplayMode(4);
    }
    FrontEndScreen::enter(prevState);
    SpriteNameId cells(spriteCells());
    graphicsManager_->clearBitmap(1);
    {
        UiSpriteEntry* spriteEntry = getSpriteEntry(uiFactory, 0x1c);
        RefPtr<Visual2dSprite> sprite = new (spritePool) Visual2dSprite(spriteEntry->cellsName, cells, 1, 1, spriteEntry->idleCell);
        sprite->screen = 1;
        sprite->visible = 1;
        // REVISIT: vf60's second parameter is a u32 in src/graphics/graphics_manager.h; here it is a position.
        graphicsManager_->drawSpriteToBitmap(sprite, (u32)&FxVec2(0, FX32_CONST(162)), -1);
    }
    {
        UiSpriteEntry* spriteEntry = getSpriteEntry(uiFactory, 0x1d);
        RefPtr<Visual2dSprite> sprite = new (spritePool) Visual2dSprite(spriteEntry->cellsName, cells, 1, 1, spriteEntry->idleCell);
        sprite->screen = 1;
        sprite->visible = 1;
        graphicsManager_->drawSpriteToBitmap(sprite, (u32)&FxVec2(0, 0), -1);
    }
    {
        UiSpriteEntry* spriteEntry = getSpriteEntry(uiFactory, 0x19);
        RefPtr<Visual2dSprite> sprite = new (spritePool) Visual2dSprite(spriteEntry->cellsName, cells, 1, 0, spriteEntry->idleCell);
        sprite->screen = 1;
        sprite->visible = 1;
        graphicsManager_->drawSpriteToBitmap(sprite, (u32)&FxVec2(0, FX32_CONST(162)), -1);
    }
    graphicsManager_->setSpritePalette(cells, 0);
    graphicsManager_->setSpritePalette(cells, 1);
    unk_58 = 0;
    scrollY = 0;
}

void ScrollingTextScreen::leave(int nextState) {
    GraphicsManagerBase* graphicsManager_ = graphicsManager;
    graphicsManager_->clearSpritePalette(0);
    graphicsManager_->clearSpritePalette(1);
    graphicsManager_->clearBitmap(1);
    FrontEndScreen::leave(nextState);
    if (savedDisplayMode != 4) {
        graphicsManager_->setDisplayMode(savedDisplayMode);
    }
}

void ScrollingTextScreen::updateScreen(int frames) {
    textTree->update();
    getTitleMenu()->update();
    s32 key = getItemMenu()->update();
    if (unk_58 != 0) {
        if (brightnessFade->fading == 0) {
            makeTextTree();
            brightnessFadeToNormal(brightnessFade, 0x3f, 0x3f, 0x1ec);
            unk_58 = 0;
        }
    } else if (brightnessFade->fading == 0) {
        Input* in = inputDevice;
        fx32 old = scrollY;
        if (in->isHeld(0x40)) {
            scrollY -= 0x666c;
        } else if (in->isHeld(0x80)) {
            scrollY += 0x666c;
        } else {
            scrollY += 0x889;
        }
        textTree->scrollTo(0, scrollY);
        if (textNodes.size() != 0 && textNodes.back()->pos.y - scrollY < -FX32_CONST(30)) {
            onScrolledToEnd();
            scrollY = 0;
        } else if (scrollY < 0) {
            scrollY = 0;
        }
        for (u32 i = 0; i < textNodes.size(); i++) {
            // REVISIT: both read through the element before the node is named: the ROM loads scrollY first, then the
            // node (named first, the registers come out the other way round).
            fx32 now = textNodes[i]->pos.y - scrollY;
            fx32 before = textNodes[i]->pos.y - old;
            MenuNode* node = textNodes[i].ptr;
            if (old < scrollY) {
                if (before >= -FX32_CONST(30) && now < -FX32_CONST(30)) {
                    textTree->removeNode(node);
                }
                if (before >= FX32_CONST(414) && now < FX32_CONST(414)) {
                    textTree->addNode(textNodes[i]);
                }
            } else {
                if (before <= -FX32_CONST(30) && now > -FX32_CONST(30)) {
                    textTree->addNode(node);
                }
                if (before <= FX32_CONST(414) && now > FX32_CONST(414)) {
                    textTree->removeNode(textNodes[i]);
                }
            }
        }
        if (key == 1008) {
            onArrowUp();
            return;
        }
        if (key == 1009) {
            onArrowDown();
            return;
        }
        if (key == 1001) {
            UiSpriteEntry* entry = getSpriteEntry(uiFactory, 0x19);
            RefPtr<Visual2dSprite> sprite =
                new (spritePool) Visual2dSprite(entry->cellsName, SpriteNameId(spriteCells()), 1, 0, entry->pressedCell);
            sprite->screen = 1;
            sprite->visible = 1;
            graphicsManager->drawSpriteToBitmap(sprite, (u32)&FxVec2(0, FX32_CONST(162)), -1);
            goTo(backScreen(), 2, 0, 0, 1);
        }
    }
}

void ScrollingTextScreen::makeMenus(Ptr<Menu> titleMenu_, Ptr<Menu> itemMenu_) {
    UiFactory* uiFactory_ = uiFactory;
    UiSpriteTable* uiSpriteTable_ = uiSpriteTable;
    makeTextTree();
    if (showsArrows()) {
        upArrow = makeButton(uiFactory_, 0x15, 1008, 0x20, FxVec2(0, FX32_CONST(72)));
        upArrow->unk_50 = 0;
        upArrow->visitMask = 0x10000000;
        upArrow->selectSound = uiFactory_->moveSound;
        itemMenu_.ptr->addNode(upArrow);
        downArrow = makeButton(uiFactory_, 0x16, 1009, 0x10, FxVec2(FX32_CONST(240), FX32_CONST(72)));
        downArrow->unk_50 = 0;
        downArrow->visitMask = 0x20000000;
        downArrow->selectSound = uiFactory_->moveSound;
        itemMenu_.ptr->addNode(downArrow);
    }
    UiSpriteEntry* spriteEntry = getSpriteEntry(uiFactory, 0x19);
    // REVISIT: the height declared before the node and the node's pointer named: the ROM keeps the height in a stack
    // slot below the node's and stores both through one register (an FxSize2 assignment kept a pointer to unk_30).
    fx32 h;
    Ptr<MenuNode> n(makeBButton(uiSpriteTable_, 0));
    h = (fx32)(0.5 + spriteEntry->height * FX32_ONE);
    MenuNode* node = n.ptr;
    node->size.x = (fx32)(0.5 + spriteEntry->width * FX32_ONE);
    node->size.y = h;
    itemMenu_.ptr->addNode(n);
    RefPtr<Layer> layer = application->getLayer(0);
    topMap = new (mapPool) Visual2dMap(Visual2dMap::H(topBackground()));
    topMap->bgLayer = 3;
    layer->addVisual(topMap);
    overlayMap = new (mapPool) Visual2dMap(Visual2dMap::H(overlayBackground()));
    overlayMap->bgLayer = 2;
    layer->addVisual(overlayMap);
    bottomMap = new (mapPool) Visual2dMap(Visual2dMap::H(bottomBackground()));
    bottomMap->bgLayer = 7;
    layer->addVisual(bottomMap);
}

void ScrollingTextScreen::freeMenus(Ptr<Menu> titleMenu_, Ptr<Menu> itemMenu_) {
    RefPtr<Layer> layer = application->getLayer(0);
    if (overlayMap.ptr != 0) {
        layer->removeVisual(overlayMap);
    }
    overlayMap = (Visual2dMap*)0;
    if (topMap.ptr != 0) {
        layer->removeVisual(topMap);
    }
    topMap = (Visual2dMap*)0;
    if (bottomMap.ptr != 0) {
        layer->removeVisual(bottomMap);
    }
    bottomMap = (Visual2dMap*)0;
    textTree = (Menu*)0;
    upArrow = (MenuNode*)0;
    downArrow = (MenuNode*)0;
    freeVector(textNodes);
}

void ScrollingTextScreen::makeTextTree() {
    textTree = (Menu*)0;
    scrollY = 0;
    textNodes.clear();
    makeTexts(&textNodes);
    textTree = new Menu(application->getLayer(0), 2);
    for (u32 i = 0; i < textNodes.size(); i++) {
        textNodes[i]->depth = 100;
        MenuNode* textNode = textNodes[i].ptr;
        if (textNode->pos.y > -FX32_CONST(30) && textNode->pos.y < FX32_CONST(414)) {
            textTree->addNode(textNode);
        }
    }
}

