// SavedTrackScreen (0x020c70c0..0x020ca350, .data 0x020e42b0..0x020e443c, .bss 0x020ffd50..0x020ffd88, __sinit
// 0x020d425c), linked: the base of
// the save and load screens (src/menus/save_ghost_screen.cpp, src/menus/save_track_screen.cpp, src/menus/load_track_screen.cpp); see
// docs/2026-12-07_object_020c70c0_notes.md.
//
// One translation unit: the class's inline functions are ARM copies first (src/menus/saved_track_screen.h defines the class between
// nitro/code32.h and nitro/codereset.h: D1, vf10, vf19, vf20, vf29, D0), then its Thumb functions in the reverse of their
// order here, then the copies of std::sort for its items (with plain and with reverse iterators). The two orders take
// their items by value (the item's member types, src/menus/menu_screen.h, are what the ROM's copies need).
// Names are placeholders except where the code shows what a thing is.
#include <nitro/types.h>
#include <string.h>
#include <nitro/fx/fx.h>

#define UNK_020C846C_OWN
#include "menus/saved_track_screen.h"
#include "application.h"
#include "visual.h"
#include "graphics_manager.h"
#include "race_setup.h"

// ---- what the unit uses from elsewhere (dsd's names) ----

extern "C" {
TextNode* makeText(UiFactory* self, const char* text, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);
MenuNode* makeEntryNode(UiFactory* self, u32 kind, const FxVec2& pos);
MenuNode* makeSilentButton(UiFactory* self, u32 kind, u32 id, u32 keys, const FxVec2& pos);
void setNodeSpriteEntry(NodeSprite* self, const UiSpriteEntry* entry);
UiSpriteEntry* getSpriteEntry(UiFactory* self, u32 spriteIndex);
// NOTE: 0x0208f868 (toNodePtr): see the REVISIT at PtrFrom in src/menus/ui_nodes.h.
Ptr<MenuNode> toNodePtr(MenuNode* text);
int compareStrings(const char* a, const char* b);
u32 layerGetVisualCount(Layer* self);
RefPtr<Visual>* layerGetVisuals(Layer* self);
}

// A text by its name (textTable's).
// Was func_020c846c_text: SavedTrackScreen::SavedTrackScreen's text-by-name helper (textTableGetText).
inline const char* SavedTrackScreen_text(const char* name) {
    TextTable* textTable_ = textTable;
    return textTableGetText(textTable_, textTableFindId(textTable_, name));
}

// ---- the unit ----

// Places of the screen's nodes and texts, built by the file's __sinit (0x020d425c) in this order (data_020ffd70 is used
// by nothing else).
// REVISIT: the three s_pad_* are unused; only here so mwcc's size sort gives the ROM's .bss order (50 .. 80). Found
// with a simulator of the sort (no one or two items do it); stand-ins for something the original file had.
static u8 s_pad_020c70c0_0[24];
// EVIDENCE: SavedTrackScreen::makeMenus's sortButton (0x1f4, the order). Was data_020ffd78.
static FxVec2 savedTrackSortButtonPos(0x58000, 0xa3000);
static FxVec2 data_020ffd70(0x73000, 0xa3000);
// EVIDENCE: SavedTrackScreen::makeMenus's filterButton (0x1f6, the environment filter). Was data_020ffd68.
static FxVec2 savedTrackFilterButtonPos(0x8a000, 0xa3000);
static u8 s_pad_020c70c0_1[16];
// EVIDENCE: where SavedTrackScreen::makeMenus puts the entry node 0x9f between its two buttons. Was data_020ffd50.
static FxVec2 savedTrackSprite9fPos(0x80000, 0xa3000);
// EVIDENCE: SavedTrackScreen::makeMenus's blocksText. Was data_020ffd80.
static FxVec2 savedTrackBlocksTextPos(0xf7000, 0x91000);
// EVIDENCE: SavedTrackScreen::makeMenus's environmentText. Was data_020ffd60.
static FxVec2 savedTrackEnvironmentTextPos(0xf7000, 0xa0000);
static u8 s_pad_020c70c0_2[16];
// EVIDENCE: SavedTrackScreen::makeMenus's dateText. Was data_020ffd58.
static FxVec2 savedTrackDateTextPos(0xf7000, 0xaf000);

SavedTrackScreen::SavedTrackScreen(u32 index_)
    : MenuScreen(index_), hasBlankSlot(0), sortOrder(0), envFilter(0), chosenEntry(-1), chosenKind(2), blankSlotState(0x74), itemState(0x77),
      unk_D0(0x98), cancelled(0), filterEnabled(1) {
    setCellPalettes = 0;
    fadeInAllPlanes = 1;
}

void SavedTrackScreen::enter(int prevState) {
    if (prevState != blankSlotState && prevState != itemState && prevState != 0x51 && prevState != 0x55 && prevState != 0x97) {
        unk_D0 = prevState;
    }
    if (prevState == 0x56 || prevState == 0x55 || prevState == 0x97) {
        GraphicsManagerBase* graphicsManager_ = graphicsManager;
        saveLayers();
        graphicsManager_->setWaitForVBlank(1);
    }
    sortOrder = 0;
    envFilter = 0;
    MenuScreen::enter(prevState);
    cancelled = 0;
}

void SavedTrackScreen::leave(int nextState) {
    sortButton = (MenuNode*)0;
    filterButton = (MenuNode*)0;
    blocksText = (TextNode*)0;
    dateText = (TextNode*)0;
    environmentText = (TextNode*)0;
    MenuScreen::leave(nextState);
    if (nextState == 0x55 || nextState == 0x56) {
        GraphicsManagerBase* graphicsManager_ = graphicsManager;
        restoreLayers();
        graphicsManager_->setWaitForVBlank(0);
    }
}

void SavedTrackScreen::saveLayers() {
    savedLayer0 = application->getLayer(0);
    savedLayer0.ptr->visible = 0;
    savedLayer1 = application->getLayer(1);
    savedLayer1.ptr->visible = 0;
    application->setLayers(0, 0, 0);
    s32 n = layerGetVisualCount(savedLayer0.ptr);
    for (s32 i = 0; i < n; i++) {
        Visual* visual = layerGetVisuals(savedLayer0.ptr)[i].ptr;
        if (visual->visualType == 2 || visual->visualType == 3) {
            delete visual->context;
            visual->context = 0;
        }
    }
}

// REVISIT: called only from leave, which the ROM does not inline it into (as with the sprite setters in
// src/core/application.cpp: more source than code, or another caller the link dropped).
#pragma auto_inline off
void SavedTrackScreen::restoreLayers() {
    application->releaseLayers();
    application->setLayers(0, savedLayer0.ptr, savedLayer1.ptr);
    savedLayer0.ptr->visible = 1;
    savedLayer0 = (Layer*)0;
    savedLayer1.ptr->visible = 1;
    savedLayer1 = (Layer*)0;
}
#pragma auto_inline reset

BOOL SavedTrackScreen::onItemChosen(u32 itemIndex) {
    if (hasBlankSlot != 0 && itemIndex == 0) {
        chosenEntry = blankSlotEntry();
    } else {
        chosenEntry = menuItems[itemIndex].entryIndex;
    }
    if (hasBlankSlot != 0 && itemIndex == 0) {
        chosenKind = 2;
    } else if ((menuItems[itemIndex].entryFlags & 3) == 1) {
        chosenKind = 0;
    } else {
        chosenKind = 1;
    }
    return 1;
}

void SavedTrackScreen::makeMenus(Ptr<Menu> titleMenu_, Ptr<Menu> itemMenu_) {
    MenuScreen::makeMenus(titleMenu_, itemMenu_);
    UiFactory* uiFactory_ = uiFactory;
    sortButton = makeSilentButton(uiFactory_, 0x9c, 0x1f4, 0, savedTrackSortButtonPos);
    itemMenu_.ptr->addNode(sortButton);
    itemMenu_.ptr->addNode(makeEntryNode(uiFactory, 0x9f, savedTrackSprite9fPos));
    filterButton = makeSilentButton(uiFactory_, 0x95, 0x1f6, 0, savedTrackFilterButtonPos);
    itemMenu_.ptr->addNode(filterButton);
    u32 k = (envFilter >> 2) & 7;
    if (k == 0) {
        setNodeSpriteEntry(&filterButton->sprites[0], getSpriteEntry(uiFactory, 0x95));
    } else if (k == 6) {
        setNodeSpriteEntry(&filterButton->sprites[0], getSpriteEntry(uiFactory, 0x98));
    } else if (k == 5) {
        setNodeSpriteEntry(&filterButton->sprites[0], getSpriteEntry(uiFactory, 0x97));
    } else if (k == 3) {
        setNodeSpriteEntry(&filterButton->sprites[0], getSpriteEntry(uiFactory, 0x96));
    }
    blocksText = makeText(uiFactory_, "", savedTrackBlocksTextPos.x, savedTrackBlocksTextPos.y, 0, 2, 0, 0xfc000);
    environmentText = makeText(uiFactory_, "", savedTrackEnvironmentTextPos.x, savedTrackEnvironmentTextPos.y, 0, 2, 0, 0xfc000);
    dateText = makeText(uiFactory_, "", savedTrackDateTextPos.x, savedTrackDateTextPos.y, 0, 2, 0, 0xfc000);
    titleMenu_.ptr->addNode(toNodePtr(blocksText.ptr));
    titleMenu_.ptr->addNode(toNodePtr(dateText.ptr));
    titleMenu_.ptr->addNode(toNodePtr(environmentText.ptr));
    showItemDetails(selected);
}

// The menu results MenuScreen::updateScreen does not handle: the sort (0x1f4) and filter (0x1f6) buttons; the rest
// (-1 among them) do nothing. Was onButton (see src/menus/menu_screen.h).
void SavedTrackScreen::onOtherResult(s32 result) {
    switch (result) {
    case 0x1f4:
        sortOrder++;
        if (sortOrder >= 3) {
            sortOrder = 0;
        }
        if (sortOrder == 0) {
            setNodeSpriteEntry(&sortButton->sprites[0], getSpriteEntry(uiFactory, 0x9c));
        } else if (sortOrder == 1) {
            setNodeSpriteEntry(&sortButton->sprites[0], getSpriteEntry(uiFactory, 0x9d));
        } else if (sortOrder == 2) {
            setNodeSpriteEntry(&sortButton->sprites[0], getSpriteEntry(uiFactory, 0x9e));
        }
        clearItems();
        makeItems(&menuItems, (MenuItemLayout*)unk_2C);
        makeItemNodes(getTitleMenu(), getItemMenu());
        updateScrollArrows();
        onItemsMade();
        showItemDetails(selected);
        break;
    case 0x1f5:
        break;
    case 0x1f6:
        if (filterEnabled != 0) {
            s32 k = (envFilter >> 2) & 7;
            // REVISIT: <= 0 for the ROM's bgt; 0 is the lowest k can be.
            if (k <= 0) {
                k = 6;
            } else if (k == 6) {
                k = 5;
            } else if (k == 5) {
                k = 3;
            } else if (k == 3) {
                k = 0;
            }
            envFilter = (envFilter | 0x1c) & (k << 2);
            if (k == 0) {
                setNodeSpriteEntry(&filterButton->sprites[0], getSpriteEntry(uiFactory, 0x95));
            } else if (k == 6) {
                setNodeSpriteEntry(&filterButton->sprites[0], getSpriteEntry(uiFactory, 0x98));
            } else if (k == 5) {
                setNodeSpriteEntry(&filterButton->sprites[0], getSpriteEntry(uiFactory, 0x97));
            } else if (k == 3) {
                setNodeSpriteEntry(&filterButton->sprites[0], getSpriteEntry(uiFactory, 0x96));
            }
            clearItems();
            makeItems(&menuItems, (MenuItemLayout*)unk_2C);
            makeItemNodes(getTitleMenu(), getItemMenu());
            updateScrollArrows();
            onItemsMade();
            showItemDetails(selected);
        }
        break;
    }
}

void SavedTrackScreen::onSelectionChanged(u32 itemIndex) {
    showItemDetails(itemIndex);
}

void SavedTrackScreen::onItemsMade() {
    if (aButton != 0) {
        if (menuItems.size() == 0) {
            aButton->showDisabledCells();
            aButton->inputEnabled = 0;
        } else {
            aButton->showIdleCells();
            aButton->inputEnabled = 1;
        }
    }
}

void SavedTrackScreen::showItemDetails(u32 menuItemIndex) {
    if (menuItems.size() == 0 || itemRows.size() == 0 || menuItemIndex >= menuItems.size() || (hasBlankSlot != 0 && menuItemIndex == 0)) {
        blocksText->setText("");
        dateText->setText("");
        environmentText->setText("");
        return;
    }
    // REVISIT: `&menuItems[menuItemIndex]` takes other registers for `this` and `menuItemIndex` (16 bytes in 5 runs); `&menuItems.front() + i`
    // matches too.
    MenuItem* item = &menuItems[0] + menuItemIndex;
    TextTable* textTable_ = textTable;
    u32 kind = (item->entryFlags >> 2) & 7;
    u8 platform = 0;
    char blocks[0x100];
    char date[0x100];
    if ((item->entryFlags & 3) == 1) {
        TrackInfo info;
        savedTracks->getInfo(item->entryIndex, &info);
        s32 day = info.day;
        s32 month = info.month;
        if (application->getRegion() == 1) {
            day = info.month;
            month = info.day;
        }
        formatString(date, 0x100, "%s %02u/%02u/%02u - %02u:%02u",
                      textTableGetText(textTable_, textTableFindId(textTable_, "CustomDataLastUpdate")), day, month, info.year, info.hour,
                      info.minute);
        platform = info.isPlatform;
    }
    const char* envName;
    char envText[0x100];
    if (kind == 1) {
        envName = "StadiumEnvironment";
    } else if (kind == 2) {
        envName = "DesertEnvironment";
    } else {
        envName = "RallyEnvironment";
    }
    const char* modeName;
    if (platform == 0) {
        modeName = "RaceMode";
    } else {
        modeName = "PlatformMode";
    }
    const char* mode = textTableGetText(textTable_, textTableFindId(textTable_, modeName));
    formatString(envText, 0x100, "%s >> %s", textTableGetText(textTable_, textTableFindId(textTable_, envName)), mode);
    const char* label = textTableGetText(textTable_, textTableFindId(textTable_, "CustomDataBlocks"));
    formatString(blocks, 0x100, "%s (%u %s)", item->text, savedTracks->getPieceCount(item->entryIndex), label);
    blocksText->setText(blocks);
    dateText->setText(date);
    environmentText->setText(envText);
}

void SavedTrackScreen::addEntry(MenuItems* items, int kind, int slotIndex) {
    SavedTracks* savedTracks_ = savedTracks;
    u32 flags = 0;
    if (kind == 0) {
        flags = ((1 << savedTracks_->getEnvironment(slotIndex)) << 2) | 1;
    } else if (kind == 1) {
        // REVISIT: the one-pass loop stands for whatever made the ROM load the environment before the 1 (see "Argument
        // before the object" in docs/2026-11-30_mwcc_compiler_behaviour.md).
        s32 env;
        for (int k = 0; k < 1; k++) {
            env = raceSetup->environment;
        }
        flags = ((1 << env) << 2) | 2;
    }
    if ((envFilter & flags) == 0 && kind == 0) {
        TrackInfo info;
        savedTracks_->getInfo(slotIndex, &info);
        memcpy(entryNames[slotIndex].unk_00, info.trackName, 12);
        MenuItem item(nameOf(slotIndex), itemState, 2, 0);
        item.entryIndex = slotIndex;
        item.entryFlags = flags;
        item.spritePos.x = 0x14000;
        item.spritePos.y = 0;
        items->push_back(item);
    }
}

void SavedTrackScreen::makeItems(MenuItems* items, MenuItemLayout* layout_) {
    layout_->shownCount = 3;
    layout_->firstY = 0x2b000;
    layout_->itemStep = 0x23000;
    layout_->wraps = 0;
    layout_->backScreen = 0x56;
    layout_->backFade = 2;
    layout_->hasBack = 1;
    if (hasBlankSlot != 0) {
        items->push_back(MenuItem("CustomDataBlankSlot", blankSlotState, 2, 0));
    }
    s32 n = savedTracks->savedCount();
    for (s32 i = 0; i < n; i++) {
        addEntry(items, 0, i);
    }
    // REVISIT: the items as the std::vector they are (src/menus/menu_screen.h declares them as a struct).
    MenuItemVec& itemList = *(MenuItemVec*)items;
    MenuItemVec::iterator first = itemList.begin();
    MenuItemVec::reverse_iterator last = itemList.rend();
    if (hasBlankSlot != 0) {
        first = itemList.begin() + 1;
        last = itemList.rend() - 1;
    }
    if (sortOrder == 0) {
        std::sort(first, itemList.end(), compareSavedTracksByName);
    } else if (sortOrder == 1) {
        std::sort(itemList.rbegin(), last, compareSavedTracksByName);
    } else if (sortOrder == 2) {
        std::sort(first, itemList.end(), compareSavedTracksByDate);
    }
}

bool compareSavedTracksByName(MenuItem a, MenuItem b) {
    if (compareStrings(a.text, b.text) < 0) {
        return 1;
    }
    return 0;
}

bool compareSavedTracksByDate(MenuItem a, MenuItem b) {
    SavedTracks* savedTracks_ = savedTracks;
    TrackInfo ra;
    savedTracks_->getInfo(a.entryIndex, &ra);
    TrackInfo rb;
    savedTracks_->getInfo(b.entryIndex, &rb);
    if (ra.year > rb.year) {
        return 1;
    }
    if (ra.year < rb.year) {
        return 0;
    }
    if (ra.month > rb.month) {
        return 1;
    }
    if (ra.month < rb.month) {
        return 0;
    }
    if (ra.day > rb.day) {
        return 1;
    }
    if (ra.day < rb.day) {
        return 0;
    }
    if (ra.hour > rb.hour) {
        return 1;
    }
    if (ra.hour < rb.hour) {
        return 0;
    }
    if (ra.minute > rb.minute) {
        return 1;
    }
    if (ra.minute < rb.minute) {
        return 0;
    }
    if (ra.second > rb.second) {
        return 1;
    }
    if (ra.second < rb.second) {
        return 0;
    }
    return 1;
}

