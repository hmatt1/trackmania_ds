// Overlay 3, 0x0211ec74..0x021217ec (.text), 0x02126c74..0x02126de0 (.data), 0x02121b74..0x02121c14 (.init),
// 0x02121c48..0x02121c4c (.ctor), 0x02126ea0..0x02126f00 (.bss; the last 0x18 bytes are the section's alignment):
// one translation unit, Thumb code.
//
// FrontEndSavedTrackScreen (src/overlay3/front_end_menu_item.h), the list of the saved tracks that the load challenge screen
// (src/menus/load_challenge_screen.cpp) and the share host menu (src/overlay3/share_host_menu.cpp) derive from: the twin of the main
// module's SavedTrackScreen (src/menus/saved_track_screen.cpp). vf25 adds an item per record of savedTracks (addEntry; with
// validatedOnly only those whose isValidated is true; not the environments envFilter leaves out) and sorts them by name, by
// name backwards or by date (sortOrder). vf21 takes the bottom screen's two buttons: 0x1f4 changes the order, 0x1f6 the
// environment filter, and both fill the items again. vf28 shows the chosen track's name, date, environment and mode,
// and blocks. The object has its Thumb functions in the reverse of their order here, then the copies of std::sort for
// its items (with plain and with reverse iterators) and their helpers.
// See docs/2026-12-10_object_ov003_0211ec74_notes.md. Names are placeholders except where the code shows what a thing
// is.
#include <nitro/types.h>
#include <string.h>
#include <nitro/fx/fx.h>

#include "menus/ui_nodes.h"
#include "menus/string_helpers.h"
#include "application.h"
#include "save_tables.h"
#include "menus/text_table.h"
#include "race_setup.h"

#include <nitro/code32.h>
#include "front_end_menu_item.h"
#include <nitro/codereset.h>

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

// Non-virtual functions of FrontEndMenuScreen (src/overlay3/list_screen_base.cpp, which declares them the same way). What
// vf21 calls around vf25 and vf26 to fill the items again (as SavedTrackScreen::onOtherResult's clearItems, updateScrollArrows).
// REVISIT: C names; their real names (and whether they are members) are not known.
void frontEndMenuScreenClearItems(FrontEndMenuScreen* self);
void frontEndMenuScreenUpdateScrollArrows(FrontEndMenuScreen* self);
void frontEndMenuScreenUpdateABButtons(FrontEndMenuScreen* self);

// The two orders (0x0211ed3c: the names; 0x0211ec74: the saved dates, newest first). They take the items by value,
// as SavedTrackScreen's. REVISIT: C names, as their real names are not known.
// EVIDENCE: the two orders of makeItems: TrackInfo's year..second, newest first, and compareStrings of the names,
//   as the main module's compareSavedTracksByDate/ByName. Were func_ov003_0211ec74 / func_ov003_0211ed3c.
bool frontEndCompareSavedTracksByDate(FrontEndMenuItem a, FrontEndMenuItem b);
bool frontEndCompareSavedTracksByName(FrontEndMenuItem a, FrontEndMenuItem b);
}

// The places of the nodes (built by the file's __sinit in this order; 0x02126ed0 and 0x02126ea0 are not used).
// REVISIT: the unused statics (dropped by the link) only steer the size sort's heapsort to the ROM's .bss order
// (docs/2026-11-30_mwcc_compiler_behaviour.md, "The .bss order is the size sort's heapsort"); the fewest found are six.
static int unusedBss0[2];  // Was Unk_ov003_0211ec74_unused0.
// EVIDENCE: FrontEndSavedTrackScreen::makeMenus's sortButton (0x1f4). Was data_ov003_02126ed8.
static FxVec2 frontEndSavedTrackSortButtonPos(FX32_CONST(88), FX32_CONST(163));
static FxVec2 data_ov003_02126ed0(FX32_CONST(115), FX32_CONST(163));
static int unusedBss1[4];  // Was Unk_ov003_0211ec74_unused1.
// EVIDENCE: FrontEndSavedTrackScreen::makeMenus's filterButton (0x1f6). Was data_ov003_02126ea8.
static FxVec2 frontEndSavedTrackFilterButtonPos(FX32_CONST(138), FX32_CONST(163));
// EVIDENCE: FrontEndSavedTrackScreen::makeMenus's entry node 0x9f. Was data_ov003_02126ec0.
static FxVec2 frontEndSavedTrackSprite9fPos(FX32_CONST(128), FX32_CONST(163));
static FxVec2 data_ov003_02126ea0(FX32_CONST(152), FX32_CONST(163));
static int unusedBss2[2];  // Was Unk_ov003_0211ec74_unused2.
// EVIDENCE: FrontEndSavedTrackScreen::makeMenus's nameText. Was data_ov003_02126ee0.
static FxVec2 frontEndSavedTrackNameTextPos(FX32_CONST(247), FX32_CONST(130));
static int unusedBss3[6];  // Was Unk_ov003_0211ec74_unused3.
// EVIDENCE: FrontEndSavedTrackScreen::makeMenus's blocksText. Was data_ov003_02126ec8.
static FxVec2 frontEndSavedTrackBlocksTextPos(FX32_CONST(247), FX32_CONST(145));
static int unusedBss4[6];  // Was Unk_ov003_0211ec74_unused4.
// EVIDENCE: FrontEndSavedTrackScreen::makeMenus's environmentText. Was data_ov003_02126eb8.
static FxVec2 frontEndSavedTrackEnvironmentTextPos(FX32_CONST(247), FX32_CONST(160));
// EVIDENCE: FrontEndSavedTrackScreen::makeMenus's dateText. Was data_ov003_02126eb0.
static FxVec2 frontEndSavedTrackDateTextPos(FX32_CONST(247), FX32_CONST(175));
static int unusedBss5[2];  // Was Unk_ov003_0211ec74_unused5.

// A text by its name (textTable's).
inline const char* getTextByName(TextTable* self, const char* name) {
    return textTableGetText(self, textTableFindId(self, name));
}

// ---- the unit ----

FrontEndSavedTrackScreen::FrontEndSavedTrackScreen(u32 index_) : FrontEndMenuScreen(index_), validatedOnly(0), sortOrder(0), envFilter(0) {}

FrontEndSavedTrackScreen::~FrontEndSavedTrackScreen() {}

void FrontEndSavedTrackScreen::enter(int prevState) {
    FrontEndMenuScreen::enter(prevState);
    sortOrder = 0;
    envFilter = 0;
}

void FrontEndSavedTrackScreen::leave(int nextState) {
    sortButton = (MenuNode*)0;
    filterButton = (MenuNode*)0;
    nameText = (TextNode*)0;
    dateText = (TextNode*)0;
    environmentText = (TextNode*)0;
    blocksText = (TextNode*)0;
    FrontEndMenuScreen::leave(nextState);
}

void FrontEndSavedTrackScreen::makeMenus(Ptr<Menu> titleMenu_, Ptr<Menu> itemMenu_) {
    FrontEndMenuScreen::makeMenus(titleMenu_, itemMenu_);
    UiFactory* uiFactory_ = uiFactory;
    sortButton = makeSilentButton(uiFactory_, 0x9c, 0x1f4, 0, frontEndSavedTrackSortButtonPos);
    itemMenu_.ptr->addNode(sortButton);
    itemMenu_.ptr->addNode(makeEntryNode(uiFactory, 0x9f, frontEndSavedTrackSprite9fPos));
    filterButton = makeSilentButton(uiFactory_, 0x95, 0x1f6, 0, frontEndSavedTrackFilterButtonPos);
    itemMenu_.ptr->addNode(filterButton);
    nameText = makeText(uiFactory_, "", frontEndSavedTrackNameTextPos.x, frontEndSavedTrackNameTextPos.y, 0, 2, 0, 0xfc000);
    dateText = makeText(uiFactory_, "", frontEndSavedTrackDateTextPos.x, frontEndSavedTrackDateTextPos.y, 0, 2, 0, 0xfc000);
    environmentText = makeText(uiFactory_, "", frontEndSavedTrackEnvironmentTextPos.x, frontEndSavedTrackEnvironmentTextPos.y, 0, 2, 0, 0xfc000);
    blocksText = makeText(uiFactory_, "", frontEndSavedTrackBlocksTextPos.x, frontEndSavedTrackBlocksTextPos.y, 0, 2, 0, 0xfc000);
    titleMenu_.ptr->addNode(toNodePtr(nameText.ptr));
    titleMenu_.ptr->addNode(toNodePtr(dateText.ptr));
    titleMenu_.ptr->addNode(toNodePtr(environmentText.ptr));
    titleMenu_.ptr->addNode(toNodePtr(blocksText.ptr));
    showItemDetails(selected);
}

// The menu results FrontEndMenuScreen::updateScreen does not handle: the sort (0x1f4) and filter (0x1f6) buttons; the
// rest (-1 among them) do nothing. Was onButton (see src/overlay3/front_end_menu_item.h).
void FrontEndSavedTrackScreen::onOtherResult(s32 result) {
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
        frontEndMenuScreenClearItems(this);
        makeItems(&menuItems, &layout);
        makeItemNodes(getTitleMenu(), getItemMenu());
        frontEndMenuScreenUpdateScrollArrows(this);
        frontEndMenuScreenUpdateABButtons(this);
        showItemDetails(selected);
        break;
    case 0x1f5:
        break;
    case 0x1f6: {
        s32 k = (envFilter >> 2) & 7;
        // REVISIT: <= 0 for the ROM's bgt (as in SavedTrackScreen::onOtherResult); 0 is the lowest k can be.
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
        frontEndMenuScreenClearItems(this);
        makeItems(&menuItems, &layout);
        makeItemNodes(getTitleMenu(), getItemMenu());
        frontEndMenuScreenUpdateScrollArrows(this);
        frontEndMenuScreenUpdateABButtons(this);
        showItemDetails(selected);
        break;
    }
    }
}

void FrontEndSavedTrackScreen::onSelectionChanged(int itemIndex) {
    showItemDetails(itemIndex);
}

void FrontEndSavedTrackScreen::showItemDetails(u32 menuItemIndex) {
    if (menuItems.size() == 0 || itemRows.size() == 0 || menuItemIndex >= menuItems.size()) {
        nameText->setText("");
        dateText->setText("");
        environmentText->setText("");
        blocksText->setText("");
        return;
    }
    TextTable* textTable_ = textTable;
    FrontEndMenuItem* menuItem = &menuItems[menuItemIndex];
    s32 kind = (menuItem->unk_14 >> 2) & 7;
    u8 platform = 0;
    char blocks[0x100];
    char date[0x100];
    if ((menuItem->unk_14 & 3) == 1) {
        TrackInfo info;
        savedTracks->getInfo(menuItem->entryIndex, &info);
        s32 day = info.day;
        s32 month = info.month;
        if (application->getRegion() == 1) {
            day = info.month;
            month = info.day;
        }
        formatString(date, 0x100, "%s %02u/%02u/%02u - %02u:%02u",
                      getTextByName(textTable_, "LoadChallengeLastUpdate"), day, month, info.year, info.hour,
                      info.minute);
        u32 n = savedTracks->getPieceCount(menuItem->entryIndex);
        formatString(blocks, 0x100, "%s %u", getTextByName(textTable_, "LoadChallengeBlocks"), n);
        platform = info.isPlatform;
    }
    const char* envName;
    char envText[0x100];
    if (kind == 1) {
        envName = "TrackStadiumPrefix";
    } else if (kind == 2) {
        envName = "TrackDesertPrefix";
    } else if (kind == 4) {
        envName = "TrackRallyPrefix";
    } else {
        envName = "RallyEnvironment";
    }
    const char* modeName;
    if (platform == 0) {
        modeName = "TrackRacePrefix";
    } else if (platform == 1) {
        modeName = "TrackPlatformPrefix";
    } else {
        modeName = "PlatformMode";
    }
    const char* mode = getTextByName(textTable_, modeName);
    formatString(envText, 0x100, "%s >> %s", getTextByName(textTable_, envName), mode);
    nameText->setText((const char*)menuItem->text);
    dateText->setText(date);
    environmentText->setText(envText);
    blocksText->setText(blocks);
}

void FrontEndSavedTrackScreen::addEntry(FrontEndMenuItems* items, int kind, int slotIndex) {
    SavedTracks* savedTracks_ = savedTracks;
    s32 flags = 0;
    if (kind == 0) {
        TrackInfo info;
        savedTracks_->getInfo(slotIndex, &info);
        if (validatedOnly != 0 && !info.isValidated()) {
            return;
        }
        flags = ((1 << savedTracks_->getEnvironment(slotIndex)) << 2) | 1;
    } else if (kind == 1) {
        // REVISIT: the one-pass loop stands for whatever made the ROM load the constant 1 before the environment (as in
        // SavedTrackScreen::addEntry).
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
        FrontEndMenuItem item(nameOf(slotIndex), itemScreen(), 2, 0, 0, 0);
        item.entryIndex = slotIndex;
        item.unk_14 = flags;
        items->push_back(item);
    }
}

void FrontEndSavedTrackScreen::makeItems(FrontEndMenuItems* items, FrontEndMenuItemLayout* layout_) {
    layout_->backScreen = prevScreen;
    layout_->hasBack = 1;
    layout_->backFade = 0;
    layout_->shownCount = 4;
    layout_->firstY = 0x21000;
    layout_->itemStep = 0x1a000;
    layout_->wraps = 0;
    s32 n = savedTracks->savedCount();
    for (s32 i = 0; i < n; i++) {
        addEntry(items, 0, i);
    }
    if (sortOrder == 0) {
        std::sort(items->begin(), items->end(), frontEndCompareSavedTracksByName);
    } else if (sortOrder == 1) {
        std::sort(items->rbegin(), items->rend(), frontEndCompareSavedTracksByName);
    } else if (sortOrder == 2) {
        std::sort(items->begin(), items->end(), frontEndCompareSavedTracksByDate);
    }
}

bool frontEndCompareSavedTracksByName(FrontEndMenuItem a, FrontEndMenuItem b) {
    if (compareStrings((const char*)a.text, (const char*)b.text) < 0) {
        return 1;
    }
    return 0;
}

bool frontEndCompareSavedTracksByDate(FrontEndMenuItem a, FrontEndMenuItem b) {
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

