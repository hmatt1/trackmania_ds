// Overlay 3, 0x0210f570..0x02111904 (.text), 0x02121abc..0x02121aec (.init), 0x02121c30..0x02121c34 (.ctor),
// 0x02124ac0..0x02124b64 (.data), 0x02126e60..0x02126e70 (.bss): one translation unit, Thumb code.
//
// FrontEndMenuScreen, the base of overlay 3's list screens (src/overlay3/front_end_menu_item.h), the twin of the second half of
// the main module's MenuScreen (src/menus/menu_screen.cpp; its fields are 0x40 further on there): vf8 fills the items
// (vf25 of the derived class) and makes their nodes (vf26, frontEndMenuScreenMakeItemNode, frontEndMenuScreenAddItemSprites), the arrows and
// two sprites; vf7 follows the pad, scrolls the nodes when the current item leaves the ones shown and calls vf13 for
// the chosen item; vf5 frees what vf8 made. The object's functions come out in the reverse of their order here, then
// the copies of the two vectors' templates. See docs/2026-12-10_object_ov003_0210f570_notes.md. Names are
// placeholders except where the code shows what a thing is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "application.h"
#include "menus/ui_nodes.h"
#include "menus/string_helpers.h"
#include "state_machine.h"
#include "menus/text_table.h"

#include <nitro/code32.h>
#include "front_end_menu_item.h"
#include <nitro/codereset.h>

// ---- what the unit uses from elsewhere (dsd's names) ----

extern "C" {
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
// NOTE: 0x0208f868 (toNodePtr): see the REVISIT at PtrFrom in src/menus/ui_nodes.h.
Ptr<MenuNode> toNodePtr(MenuNode* text);

// FrontEndScreen's palette cycle (src/overlay3/front_end_screen.cpp).
void frontEndCyclePalette(FrontEndScreen* self);

// REVISIT: non-virtual functions of FrontEndMenuScreen with C names (the saved tracks' list,
// src/overlay3/saved_tracks_list.cpp, calls the first three); their real form is not known. As the twin's clearItems,
// updateScrollArrows, makeItemNode and addItemSprites.
void frontEndMenuScreenClearItems(FrontEndMenuScreen* self);
void frontEndMenuScreenUpdateScrollArrows(FrontEndMenuScreen* self);
void frontEndMenuScreenUpdateABButtons(FrontEndMenuScreen* self);
FrontEndMenuItemNodes frontEndMenuScreenMakeItemNode(FrontEndMenuScreen* self, u32 menuItemIndex, const FxVec2* pos);
void frontEndMenuScreenAddItemSprites(FrontEndMenuScreen* self, FrontEndMenuItemNodes* nodes, u32 menuItemIndex);
}

// ---- the unit ----

// Gives a vector's memory back. REVISIT: a guess at a helper, as in src/menus/menu_screen.cpp.
// NOTE: the name stays freeVector: symbols.txt mangles its instantiations (_Z14Unk_freeVectorI...Ev) at fixed addresses.
template <class T>
void freeVector(std::vector<T>& v) {
    std::vector<T>().swap(v);
}

// The text of a name.
static inline const char* getTextByName(const char* name) {
    TextTable* textTable_ = textTable;
    return textTableGetText(textTable_, textTableFindId(textTable_, name));
}

// The place of an item's second sprite (unk_18), and the default place of the sprite 0x82 every item has (makeMenus
// copies it into layout.rowSpritePos). REVISIT: the values round as (fx32)(x * 4096.0 + 0.5), not as FX32_CONST.
// EVIDENCE: FrontEndMenuScreen's default layout.rowSpritePos (makeMenus), where each row's sprite 0x82 goes. Was
//   data_ov003_02126e68.
static FxVec2 frontEndRowSpritePos((fx32)(-28 * 4096.0 + 0.5), FX32_CONST(1));
// EVIDENCE: where FrontEndMenuScreen's addItemSprites puts an item's sprite2 (x less the row's x). Was
//   data_ov003_02126e60.
static FxVec2 frontEndItemSprite2Pos(FX32_CONST(231), (fx32)(-3 * 4096.0 + 0.5));
// REVISIT: unused (the link drops it); it only steers the size sort's heapsort to the ROM's .bss order, 0x02126e60
// before 0x02126e68, which the __sinit builds the other way round (docs/2026-11-30_mwcc_compiler_behaviour.md, "The
// .bss order is the size sort's heapsort"). Any one item here does it.
static int unusedBss0;  // Was Unk_ov003_0210f570_unused.

FrontEndMenuItem::FrontEndMenuItem(const char* name, u32 target_, u32 fade_, u32 sprite2_, u8 changesMode_, s32 entryIndex_)
    : text((u32)getTextByName(name)), target((FrontEndMenuItemTarget)target_), fade(fade_), changesMode(changesMode_), entryIndex(entryIndex_), unk_14(0),
      sprite2(sprite2_), hasExtraText(0), extraTextPos(0, 0), sprite(0), spritePos(0, 0) {}

FrontEndMenuItem::FrontEndMenuItem(char* name, u32 target_, u32 fade_, u32 sprite2_, u8 changesMode_, s32 entryIndex_)
    : text((u32)name), target((FrontEndMenuItemTarget)target_), fade(fade_), changesMode(changesMode_), entryIndex(entryIndex_), unk_14(0), sprite2(sprite2_),
      hasExtraText(0), extraTextPos(0, 0), sprite(0), spritePos(0, 0) {}

FrontEndMenuScreen::FrontEndMenuScreen(u32 index_)
    : FrontEndScreen(index_), useWidestText(0), selected(0), startItem(0), itemFont(1), widestText(0), unk_D4(0), unk_D8(0),
      unk_DC(0), unk_E0(0), unk_E4(0) {}

FrontEndMenuScreen::~FrontEndMenuScreen() {}

void FrontEndMenuScreen::enter(int prevState) {
    FrontEndScreen::enter(prevState);
    unk_D4 = 0;
    unk_D8 = 0;
    unk_DC = 1;
    unk_E0 = 0;
    unk_E4 = 0;
}

void FrontEndMenuScreen::leave(int nextState) {
    FrontEndScreen::leave(nextState);
    menuItems.clear();
    freeVector(menuItems);
    itemRows.clear();
    freeVector(itemRows);
    aButton = (MenuNode*)0;
    bButton = (MenuNode*)0;
    upArrow = (MenuNode*)0;
    downArrow = (MenuNode*)0;
}

// REVISIT: the number of a menu's selected node (-1: none); a helper for the temporary's place on the stack, as in
// src/menus/menu_screen.cpp.
static inline s32 getSelectedNodeId(Menu* self) {
    MenuNodeSelectedPtr<MenuNode> selectedNode = self->getSelectedNode();
    return selectedNode.ptr != 0 ? (s32)selectedNode.ptr->id : -1;
}

void FrontEndMenuScreen::updateScreen(int frames) {
    getTitleMenu().ptr->update();
    Ptr<Menu> menu = getItemMenu();
    s32 old = selected;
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
            FrontEndMenuItem* item = &menuItems[selected];
            if (item->target != 152 && item->target != 149) {
                if (!onItemChosen(selected)) {
                    break;
                }
                s32 mode = 0;
                if (item->changesMode) {
                    mode = 1;
                }
                goTo(item->target, item->fade, 0, mode, 1);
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
    case 1002:
        vf19();
        break;
    case 1003:
        vf20();
        break;
    case 1004:
        onLButton();
        break;
    case 1005:
        onRButton();
        break;
    case 1006:
        selected--;
        if (layout.wraps == 1) {
            if (selected < 0) {
                selected = menuItems.size() - 1;
            }
        } else if (selected < 0) {
            selected = 0;
        }
        menu->selectNodeById(selected);
        break;
    case 1007:
        selected++;
        if (layout.wraps == 1) {
            if (selected >= menuItems.size()) {
                selected = 0;
            }
        } else if (selected >= menuItems.size()) {
            selected = menuItems.size() - 1;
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
                if (useWidestText) {
                    w = widestText;
                }
                itemRows[j].node.ptr->moveTo(layout.itemRightX - w, layout.firstY + (j - 1) * step, 1);
                itemRows[j - 1] = itemRows[j];
            }
            FrontEndMenuItemNodes rowNodes =
                frontEndMenuScreenMakeItemNode(this, itemRows[layout.shownCount - 2].node.ptr->id + 1,
                                    &FxVec2(layout.itemRightX, layout.firstY + (layout.shownCount - 1) * step));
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
                if (useWidestText) {
                    w = widestText;
                }
                itemRows[j].node.ptr->moveTo(layout.itemRightX - w, layout.firstY + (j + 1) * step, 1);
                itemRows[j + 1] = itemRows[j];
            }
            FrontEndMenuItemNodes rowNodes = frontEndMenuScreenMakeItemNode(this, itemRows[1].node.ptr->id - 1,
                                                          &FxVec2(layout.itemRightX, layout.firstY));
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
        frontEndMenuScreenUpdateScrollArrows(this);
        onSelectionChanged(selected);
    }
    frontEndCyclePalette(this);
}

// EVIDENCE: the twin of MenuScreen::updateScrollArrows (the up/down arrows unk_C8/unk_CC lit or dim by the
//   selection). Was func_ov003_021103a0.
void frontEndMenuScreenUpdateScrollArrows(FrontEndMenuScreen* self) {
    if (self->upArrow.ptr != 0) {
        if (self->itemRows.size() != 0 && self->selected != 0) {
            setNodeSpriteEntry(&self->upArrow.ptr->sprites[0], getSpriteEntry(uiFactory, 0x22));
        } else {
            setNodeSpriteEntry(&self->upArrow.ptr->sprites[0], getSpriteEntry(uiFactory, 0x24));
        }
    }
    if (self->downArrow.ptr != 0) {
        if (self->itemRows.size() != 0 && self->selected < self->menuItems.size() - 1) {
            setNodeSpriteEntry(&self->downArrow.ptr->sprites[0], getSpriteEntry(uiFactory, 0x23));
        } else {
            setNodeSpriteEntry(&self->downArrow.ptr->sprites[0], getSpriteEntry(uiFactory, 0x25));
        }
    }
}

// EVIDENCE: greys out (showDisabledCells, input off) the A button (unk_C0) when there are no items and the B
//   button (unk_C4) when there is no back target, else shows them enabled; makeMenus makes both buttons, then
//   calls it. Was func_ov003_02110324.
void frontEndMenuScreenUpdateABButtons(FrontEndMenuScreen* self) {
    if (self->aButton.ptr != 0) {
        if (self->menuItems.size() == 0) {
            self->aButton.ptr->showDisabledCells();
            self->aButton.ptr->inputEnabled = 0;
        } else {
            self->aButton.ptr->showIdleCells();
            self->aButton.ptr->inputEnabled = 1;
        }
    }
    if (self->bButton.ptr != 0) {
        // REVISIT: the ROM makes a 0/1 of the second test and compares it with 1; this form gives it, the original's
        // is not known.
        if (self->layout.hasBack == 0 || (self->layout.backScreen == 0 ? 1 : 0) == 1) {
            self->bButton.ptr->showDisabledCells();
            self->bButton.ptr->inputEnabled = 0;
        } else {
            self->bButton.ptr->showIdleCells();
            self->bButton.ptr->inputEnabled = 1;
        }
    }
}

void FrontEndMenuScreen::makeMenus(Ptr<Menu> titleMenu_, Ptr<Menu> itemMenu_) {
    layout.title = -1;
    layout.backScreen = prevScreen;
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
    layout.rowSpritePos = frontEndRowSpritePos;
    menuItems.clear();
    makeItems(&menuItems, &layout);
    u32 i;
    TextTable* texts = textTable;
    UiFactory* factory;
    UiSpriteTable* sprites = uiSpriteTable;
    factory = uiFactory;
    if (layout.title != -1) {
        Ptr<MenuNode> title;
        title = makeFittedText(sprites, textTableGetText(texts, layout.title));
        titleMenu_.ptr->addNode(title);
    }
    selected = startItem;
    if (layout.fixedItemFont) {
        itemFont = 1;
    } else {
        s32 maxH = 0;
        for (i = 0; i < menuItems.size(); i++) {
            Ptr<TextNode> n = makeText(factory, (const char*)menuItems[i].text, layout.itemTextX, layout.itemTextY,
                                                    itemFont, layout.itemHAlign, 1, 0xd0000);
            if (n.ptr->size.y > maxH) {
                maxH = n.ptr->size.y;
            }
        }
        BOOL big = maxH > getFont(factory, itemFont).ptr->lineHeight * 2;
        if (big) {
            itemFont = 1;
        }
    }
    if (useWidestText) {
        widestText = 0;
        for (i = 0; i < menuItems.size(); i++) {
            Ptr<TextNode> n = makeText(factory, (const char*)menuItems[i].text, layout.itemTextX, layout.itemTextY,
                                                    itemFont, 0, 1, 0xd0000);
            if (n.ptr->size.x > widestText) {
                widestText = n.ptr->size.x;
            }
        }
    }
    makeItemNodes(titleMenu_, itemMenu_);
    if (itemRows.size() != 0 && selected != 0) {
        upArrow = makeUpButton(sprites, 0x22);
    } else {
        upArrow = makeUpButton(sprites, 0x24);
    }
    upArrow.ptr->selectSound = factory->moveSound;
    itemMenu_.ptr->addNode(upArrow);
    if (selected < menuItems.size() - 1 && menuItems.size() > layout.shownCount) {
        downArrow = makeDownButton(sprites, 0x23);
    } else {
        downArrow = makeDownButton(sprites, 0x25);
    }
    downArrow.ptr->selectSound = factory->moveSound;
    itemMenu_.ptr->addNode(downArrow);
    if (layout.wraps && menuItems.size() <= layout.shownCount) {
        upArrow.ptr->setVisible(0);
        downArrow.ptr->setVisible(0);
    }
    // REVISIT: the ROM passes copies (the fields' real type may differ from the parameters'), as in the twin.
    itemMenu_.ptr->setUpNode(Ptr<MenuNode>(upArrow));
    itemMenu_.ptr->setDownNode(Ptr<MenuNode>(downArrow));
    aButton = makeAButton(sprites, 0x17);
    aButton.ptr->moveDelay = 0;
    itemMenu_.ptr->addNode(aButton);
    bButton = makeBButton(sprites, 0x19);
    bButton.ptr->moveDelay = 0;
    itemMenu_.ptr->addNode(bButton);
    frontEndMenuScreenUpdateABButtons(this);
}

void FrontEndMenuScreen::goTo(s32 nextScreen_, int fade, int fadeOutSound, int how, u8 slideMenusOut) {
    if (itemFont == 3) {
        FrontEndMenuItemNodes* found = 0;
        for (u32 j = 0; j < itemRows.size(); j++) {
            if (selected == itemRows[j].node.ptr->id) {
                found = &itemRows[j];
            }
        }
        if (found) {
            found->text.ptr->setPaletteOffset(0);
        }
    }
    FrontEndScreen::goTo(nextScreen_, fade, fadeOutSound, how, slideMenusOut);
}

void FrontEndMenuScreen::chooseItem(int menuItemIndex) {
    if ((u32)menuItemIndex < menuItems.size()) {
        selected = menuItemIndex;
        FrontEndMenuItem* item = &menuItems.begin()[menuItemIndex];
        if (item->target != 0x98 && item->target != 0x95 && onItemChosen(menuItemIndex)) {
            s32 how = 0;
            if (item->changesMode != 0) {
                how = 1;
            }
            goTo(item->target, item->fade, 0, how, 1);
        }
    }
}

// EVIDENCE: the twin of MenuScreen::clearItems (takes the item rows out of the menu, empties both vectors).
//   Was func_ov003_0210fb18.
void frontEndMenuScreenClearItems(FrontEndMenuScreen* self) {
    Ptr<Menu> itemMenu = self->getItemMenu();
    for (u32 i = 0; i < self->itemRows.size(); i++) {
        itemMenu->removeNode(self->itemRows[i].node);
    }
    self->itemRows.clear();
    self->menuItems.clear();
    self->selected = 0;
}

void FrontEndMenuScreen::makeItemNodes(Ptr<Menu> titleMenu_, Ptr<Menu> itemMenu_) {
    u32 n = layout.shownCount;
    if (menuItems.size() <= n) {
        n = menuItems.size();
    }
    itemRows.reserve(n);
    fx32 y = layout.firstY;
    s32 k = 0;
    fx32 step = (0x90000 - layout.firstY) / layout.shownCount;
    if (layout.itemStep != 0) {
        step = layout.itemStep;
    }
    u32 start = 0;
    if (menuItems.size() > layout.shownCount && selected > n - 2) {
        start = menuItems.size() - n;
        if (selected <= start + 1) {
            start = selected - 1;
        }
    }
    u32 end = start + n;
    for (u32 i = start; i < end; i++) {
        FxVec2 pos;
        pos.x = layout.itemRightX;
        pos.y = y;
        FrontEndMenuItemNodes nodes = frontEndMenuScreenMakeItemNode(this, i, &pos);
        nodes.node.ptr->moveDelay = k;
        itemMenu_.ptr->addNode(nodes.node);
        itemRows.push_back(nodes);
        y += step;
        k += 4;
    }
    itemMenu_.ptr->selectNodeById(selected);
}

// EVIDENCE: the twin of MenuScreen::makeItemNode (item menuItemIndex's row node and text at pos). Was func_ov003_0210f76c.
FrontEndMenuItemNodes frontEndMenuScreenMakeItemNode(FrontEndMenuScreen* self, u32 menuItemIndex, const FxVec2* pos) {
    FrontEndMenuItemNodes nodes;
    FrontEndMenuItem* menuItem = &self->menuItems[menuItemIndex];
    UiFactory* uiFactory_ = uiFactory;
    s32 lineHeight = getFont(uiFactory_, self->itemFont).ptr->lineHeight;
    nodes.text = makeText(uiFactory_, (const char*)menuItem->text, 0, lineHeight / 2, self->itemFont, 0, 1, 0x100000);
    if (menuItem->target == 152 || menuItem->target == 149) {
        nodes.text.ptr->setPaletteOffset(1);
    }
    s32 w = toNodePtr(nodes.text.ptr).ptr->size.x;
    if (self->useWidestText) {
        w = self->widestText;
    }
    nodes.node = new MenuNode(pos->x - w, pos->y, w, lineHeight + 0x2000, menuItemIndex);
    nodes.node.ptr->addChild(toNodePtr(nodes.text.ptr));
    nodes.node.ptr->navMode = 1;
    nodes.node.ptr->navAxes = 2;
    nodes.node.ptr->moveSound = uiFactory_->moveSound;
    nodes.node.ptr->selectSound = uiFactory_->selectSound;
    nodes.node.ptr->wraps = self->menuItems.size() <= self->layout.shownCount && self->layout.wraps == 1;
    frontEndMenuScreenAddItemSprites(self, &nodes, menuItemIndex);
    return nodes;
}

// EVIDENCE: the twin of MenuScreen::addItemSprites (the row's entry 0x82 sprite, the item's optional sprites and
//   second text). Was func_ov003_0210f570.
void frontEndMenuScreenAddItemSprites(FrontEndMenuScreen* self, FrontEndMenuItemNodes* nodes, u32 menuItemIndex) {
    UiFactory* uiFactory_ = uiFactory;
    FrontEndMenuItem* menuItem = &self->menuItems[menuItemIndex];
    s32 half = getFont(uiFactory_, self->itemFont).ptr->lineHeight / 2;
    fx32 nodeX = nodes->node.ptr->pos.x;
    nodes->unk_08 = makeEntryNode(uiFactory_, 0x82, self->layout.rowSpritePos);
    nodes->node.ptr->addChild(nodes->unk_08);
    if (menuItem->sprite != 0) {
        nodes->node.ptr->addChild(makeEntryNode(uiFactory_, menuItem->sprite, FxVec2(menuItem->spritePos.x - nodeX, menuItem->spritePos.y)));
    }
    if (menuItem->sprite2 != 0) {
        nodes->node.ptr->addChild(
            makeEntryNode(uiFactory_, menuItem->sprite2, FxVec2(frontEndItemSprite2Pos.x - nodeX, frontEndItemSprite2Pos.y)));
    }
    if (menuItem->hasExtraText) {
        // REVISIT: released as RefPtr does (no reload), not as Ptr, as in the twin.
        RefPtr<TextNode> text = makeText(uiFactory, (const char*)menuItem->extraText, menuItem->extraTextPos.x - nodeX,
                                                       half + menuItem->extraTextPos.y, 1, 0, 1, 0x100000);
        if (menuItem->target == 152 || menuItem->target == 149) {
            text.ptr->setPaletteOffset(1);
        }
        nodes->node.ptr->addChild(toNodePtr(text.ptr));
    }
}

