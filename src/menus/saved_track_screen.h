// SavedTrackScreen: the base of the three screens after it (vtables 0x020e4444, 0x020e44e0, 0x020e45ec), derived from
// MenuScreen (src/menus/menu_screen.h). Its object is src/menus/saved_track_screen.cpp (0x020c70c0..0x020ca350, .data
// 0x020e42b0..0x020e443c): its inline functions are ARM copies at the start (0x020c70c0..0x020c7480), its own functions
// Thumb, then the copies of std::sort for its items (0x020c84fc..0x020ca350). Its vtable has two slots more than the
// base's: showItemDetails (shows an item's details in the three text nodes blocksText..dateText) and
// blankSlotEntry.
// The items are saved entries of savedTracks (SavedTracks): SavedTrackScreen::addEntry adds entry i with its name copied to
// entryNames[i]; vf9 keeps the entry chosen in chosenEntry. sortOrder picks one of three orders for the items (vf15).
// Names are placeholders except where the code shows what a thing is.
#ifndef UNK_020C846C_H
#define UNK_020C846C_H

#include <nitro/types.h>
#include <vector>
#include <algorithm>
#include <iterator>

#include "menus/menu_screen.h"
#include "save_tables.h"

// The object at editorUi (overlay 2); the screens set saveSlot and loadSlot to the entry chosen
// (src/race/puzzle_test_drive.cpp has the rest of what is known of it).
// A saved entry's name. REVISIT: its real type is not known; a struct, as the ROM copies it with a byte loop.
// EVIDENCE: SavedTrackName: a saved track's name (TrackInfo::trackName) kept for its item. Was Unk_020c846c_Name.
struct SavedTrackName {
    char unk_00[12];
};

// EVIDENCE: a view of EditorUi (editorUi; saveSlot, loadSlot). Was Unk_020c846c_ov002.
struct EditorUiView {
    u8 unk_00[0x14c];
    s32 saveSlot;  // See src/overlay2/ov002_editor_ui.cpp. Was unk_14C.
    s32 loadSlot;  // See src/overlay2/ov002_editor_ui.cpp. Was unk_150.
};
extern "C" EditorUiView* editorUi;

// The two orders the items are sorted by (0x020c7480: the saved dates, newest first; 0x020c7548: the names).
// They take the items by value: the ROM's std::sort copies make a copy of both items for every call (the item is
// passed as the address of a temporary: it has a generated, non-trivial copy constructor, see src/menus/menu_screen.h). REVISIT: C names, as their real names are not known.
extern "C" {
// EVIDENCE: compareSavedTracksByDate / compareSavedTracksByName: the sort orders of makeItems (TrackInfo's year..second,
//   newest first; compareStrings of the item texts). Were func_020c7480 / func_020c7548.
bool compareSavedTracksByDate(MenuItem a, MenuItem b);
bool compareSavedTracksByName(MenuItem a, MenuItem b);
}

// Was MenuItemCompareFn.
typedef bool (*MenuItemCompareFn)(MenuItem a, MenuItem b);
// Was MenuItemVec.
typedef std::vector<MenuItem> MenuItemVec;

// REVISIT: std::sort's copies are made in the base's object (0x020c84fc, 0x020c9018); the derived classes' files only
// call them. Declaring the two specialisations keeps them from making copies of their own.
#ifndef UNK_020C846C_OWN
namespace std {
template <>
void sort<MenuItemVec::iterator, MenuItemCompareFn>(MenuItemVec::iterator first,
                                                    MenuItemVec::iterator last, MenuItemCompareFn cmp);
template <>
void sort<MenuItemVec::reverse_iterator, MenuItemCompareFn>(MenuItemVec::reverse_iterator first,
                                                               MenuItemVec::reverse_iterator last,
                                                               MenuItemCompareFn cmp);
}  // namespace std
#endif

#include <nitro/code32.h>

// EVIDENCE: SavedTrackScreen: the main program's list of the saved tracks (savedTracks's records: name, environment
//   "StadiumEnvironment"/"DesertEnvironment"/"RallyEnvironment", "CustomDataLastUpdate" date, blocks), base of the
//   three save/load screens; showItemDetails (was vf28) fills the detail texts for item i (onSelectionChanged,
//   onOtherResult). Twin of overlay 3's FrontEndSavedTrackScreen. Was Unk_020c846c.
struct SavedTrackScreen : MenuScreen {
    u8 hasBlankSlot;  // EVIDENCE: makeItems puts "CustomDataBlankSlot" first while set (SaveTrackScreen: SavedTracks::hasFreeSlot). Was unk_B4.
    s32 sortOrder;  // EVIDENCE: button 0x1f4 cycles 0..2: by name, by name reversed, by date (makeItems' std::sort). Was unk_B8.
    s32 envFilter;  // EVIDENCE: the environment bits (1 << environment) << 2 an item must not match; button 0x1f6 cycles them. Was unk_BC.
    s32 chosenEntry;  // EVIDENCE: the saved track chosen (onItemChosen; blankSlotEntry for the blank slot); the screens hand it on. Was unk_C0.
    s32 chosenKind;  // EVIDENCE: onItemChosen: 2 the blank slot, 0 a saved track, 1 another item. Was unk_C4.
    s32 blankSlotState;  // EVIDENCE: the state the blank slot item goes to (0x74, the name entry; SaveGhostScreen 0x73). Was unk_C8.
    s32 itemState;  // EVIDENCE: the state the entries go to (0x77 by default; LoadTrackScreen 0x56). Was unk_CC.
    s32 unk_D0;  // NOTE: enter keeps its argument here (unless one of its own targets or 0x51/0x55/0x97); nothing reads it.
    u8 cancelled;  // EVIDENCE: onBack sets it, enter clears it; SaveTrackScreen::wasCancelled reads it. Was unk_D4.
    Ptr<TextNode> blocksText;  // EVIDENCE: showItemDetails: "%s (%u %s)" with "CustomDataBlocks". Was unk_D8.
    Ptr<TextNode> environmentText;  // EVIDENCE: showItemDetails: "%s >> %s", environment and race/platform mode. Was unk_DC.
    Ptr<TextNode> dateText;  // EVIDENCE: showItemDetails: "CustomDataLastUpdate" and the saved date. Was unk_E0.
    Ptr<MenuNode> sortButton;  // EVIDENCE: the button 0x1f4 (sprites 0x9c..0x9e by sortOrder). Was unk_E4.
    Ptr<MenuNode> filterButton;  // EVIDENCE: the button 0x1f6 (sprites 0x95..0x98 by envFilter). Was unk_E8.
    u8 filterEnabled;  // EVIDENCE: the button 0x1f6 changes envFilter only while set (1 from the constructor). Was unk_EC.
    u32 unk_F0;
    RefPtr<Layer> savedLayer0;  // EVIDENCE: application->getLayer(0) kept by saveLayers, given back by restoreLayers. Was unk_F4.
    RefPtr<Layer> savedLayer1;  // EVIDENCE: application->getLayer(1), as savedLayer0. Was unk_F8.
    SavedTrackName entryNames[60];  // EVIDENCE: the saved tracks' names the items show (SavedTrackScreen::addEntry copies them). Was unk_FC.

    SavedTrackScreen(u32 index_);
    virtual ~SavedTrackScreen() {}
    virtual void enter(int prevState);
    virtual void leave(int nextState);
    virtual void onSelectionChanged(u32 itemIndex);
    virtual BOOL onItemChosen(u32 itemIndex);
    virtual BOOL onBack() {
        cancelled = 1;
        return 1;
    }
    virtual void onOtherResult(s32 result);
    virtual void makeItems(MenuItems* items, MenuItemLayout* layout_);
    virtual void onItemsMade();
    virtual const char* topScreenBackground() { return "Editor/Screen/PauseTopBG"; }
    virtual const char* topScreenPalette() { return "Editor/Screen/help_all"; }
    virtual void makeMenus(Ptr<Menu> titleMenu_, Ptr<Menu> itemMenu_);
    virtual void showItemDetails(u32 menuItemIndex);
    // EVIDENCE: blankSlotEntry: the entry the blank slot item stands for (onItemChosen's chosenEntry; SaveTrackScreen:
    //   savedCount(), the next free one). Was vf29.
    virtual s32 blankSlotEntry() { return 0; }

    // EVIDENCE: addEntry: pushes saved track i as an item (its name into entryNames[i], environment bits for envFilter).
    //   Was func_020c767c.
    void addEntry(MenuItems* items, int kind, int slotIndex);
    // REVISIT: a guess. SavedTrackScreen::addEntry forms the name's address twice (once to fill it, once for the item); read
    // through a const accessor the second is not merged with the first.
    char* nameOf(int entryNameIndex) const { return (char*)entryNames[entryNameIndex].unk_00; }
    // EVIDENCE: restoreLayers / saveLayers: leave/enter around the race and editor (0x55, 0x56, 0x97): take the
    //   application's two layers away (application->setLayers(0, 0, 0)) and give them back. Were func_020c8048 /
    //   func_020c8120.
    void restoreLayers();
    void saveLayers();
};

#include <nitro/codereset.h>

#endif

