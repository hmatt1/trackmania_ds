// MenuScreen: the base of 26 of the classes 0x02042b70 creates (src/core/state_machine_states.cpp declares it only as far as
// that file needs). Its constructor is 0x020bb914 and its vtable 0x020e3124 (28 slots); its own functions are Thumb
// code in 0x020ba5b4..0x020bd574, still copied from the ROM, and its small virtual functions are ARM code at
// 0x020b8b00..0x020b8b68. The derived classes' files (src/menus/quit_save_query_screen.cpp, ...) declare what they override.
// Slots and parameters are what the derived classes' code shows; the names left as placeholders (vfN, unk_XX) are
// those the code does not show yet.
#ifndef UNK_020BB914_H
#define UNK_020BB914_H

#include <nitro/types.h>

#include <vector>

#include "game_state.h"
#include "menus/ui_nodes.h"

// A 0x48-byte item (0x020bb9d0 is its constructor): unk_00 the text of the name (textTable's), then the three
// values given. GhostSelectScreen (src/menus/ghost_select_screen.cpp) sets the fields from unk_18 on.
// REVISIT: the item's own text as a struct, as the ROM copies it with a byte loop in member order.
// EVIDENCE: MenuItemText: the item's own 12-character text (unk_19). Was Unk_020bb9d0_Text.
struct MenuItemText {
    char unk_00[12];
    operator char*() { return unk_00; }
};

// What an item leads to (the constructor's second value): compared with 5, 100..104, 149 and 152 by the base and
// handed to vf7 as the next screen's number. It is an enumeration: the ROM's std::swap of two items (0x020c8f0c,
// src/menus/saved_track_screen.cpp) keeps only word 0 of its temporary in a register, which an enum at 0x04 gives and s32, u32,
// int, a pointer or fx32 there do not (docs/2026-12-07_object_020c70c0_notes.md, "The item's member types").
// REVISIT: no enumerator's name is known, so the values stay numbers and the constructor casts.
// EVIDENCE: MenuItemTarget: the state an item leads to (goTo's first argument). Was Unk_020bb9d0_04.
enum MenuItemTarget { MenuItemTarget_None = 0 };

// EVIDENCE: MenuItem: an item of MenuScreen's list (the derived screens' makeItems push_back it with a text name
//   such as "YesButtonText", "CustomDataDeleteButton", and the state it leads to; updateScreen goes there on
//   confirm). Was Unk_020bb9d0.
struct MenuItem {
    const char* text;  // EVIDENCE: the name's text (textTable), makeItemNode's text. Was unk_00.
    MenuItemTarget target;  // EVIDENCE: the state goTo goes to on confirm (152: none). Was unk_04.
    s32 fade;  // EVIDENCE: goTo's fade on confirm (2 to white, 1 to black). Was unk_08.
    u8 changesMode;  // EVIDENCE: goTo's how is 1 or 2 (switchMode) when set, else 0 (setNextState). Was unk_0C.
    s32 entryIndex;  // EVIDENCE: SavedTrackScreen: the savedTracks record (getInfo, getPieceCount). Was unk_10.
    // EVIDENCE: SavedTrackScreen: bits 0..1 the kind (1 a saved track), bits 2..4 1 << environment (envFilter).
    //   Was unk_14.
    s32 entryFlags;
    u8 hasExtraText;  // EVIDENCE: addItemSprites adds the second text when set. Was unk_18.
    MenuItemText extraText;  // EVIDENCE: that text. Was unk_19.
    // The ROM copies an item member by member with a generated copy constructor (0x020ca1d8 out of line; inlined in
    // the base's push_back copies 0x020b94b8 and 0x020bbedc) and passes items by value as the address of a temporary:
    // some member has a user copy constructor. The positions are the game's vector class, which has one.
    // REVISIT: any one of the three as FxVec2 gives the ROM's code; that all three are is not shown by the code.
    FxVec2 extraTextPos;  // EVIDENCE: where addItemSprites puts extraText. Was unk_28.
    s32 sprite;       // EVIDENCE: a sprite entry addItemSprites adds (0: none). Was unk_30.
    FxVec2 spritePos;  // EVIDENCE: and its place. Was unk_34.
    s32 sprite2;       // EVIDENCE: a second sprite entry (0: none). Was unk_3C.
    FxVec2 sprite2Pos;  // EVIDENCE: and its place. Was unk_40.

    MenuItem(const char* name, s32 target_, s32 fade_, u8 changesMode_);
    // 0x020bb9a0: the same with the text itself. REVISIT: the parameter's type only has to differ from the name's.
    MenuItem(char* text_, s32 target_, s32 fade_, u8 changesMode_);
};

// The items (unk_64). The derived classes' files call push_back on it (their vf15): each object gets its own copies
// of the vector's functions, which the link drops for the base's (0x020b9448 and what it calls), and with them the
// "vector length error" that ends each of those files' strings.
// EVIDENCE: MenuItems: MenuScreen's item vector (menuItems), makeItems' first argument. Was Unk_020bb914_Items.
typedef std::vector<MenuItem> MenuItems;

// A 12-byte element of the second vector (unk_70; one per item shown, 0x020b8f50 makes it): three nodes of the
// texts' tree.
struct MenuNode;
struct TextNode;
// EVIDENCE: MenuItemNodes: the nodes made for one shown item (unk_70's element). Was Unk_020bb914_70.
struct MenuItemNodes {
    Ptr<MenuNode> node;  // EVIDENCE: the row's node (makeItemNode; its id is the item's index). Was unk_00.
    Ptr<TextNode> text;  // EVIDENCE: the item's text, the node's child (makeItemNode). Was unk_04.
    // EVIDENCE: sprite entry 148 (addItemSprites); updateScreen and makeItemNodes hide it on the last row shown. Was unk_08.
    Ptr<MenuNode> entry148Sprite;
};

// What vf15 fills in (the base keeps it at 0x2C; vf26 sets the defaults before calling vf15).
// EVIDENCE: MenuItemLayout: how the items are laid out (shown count, first y, step; title, back state), makeItems'
//   second argument. Was Unk_020bb914_15.
struct MenuItemLayout {
    s32 title;  // EVIDENCE: a text's number (-1: none) makeMenus shows in the title menu (makeFittedText). Was unk_00.
    s32 backScreen;  // EVIDENCE: updateScreen goes there on back (goTo's nextScreen; 152: none, no B button). Was unk_04.
    u8 hasBack;  // EVIDENCE: makeABButtons makes the B button when set. Was unk_08.
    s32 backFade;  // EVIDENCE: goTo's fade on back (2 white, 1 black). Was unk_0C.
    u32 shownCount;  // EVIDENCE: how many item rows makeItemNodes makes (more scroll). Was unk_10.
    // EVIDENCE: the list wraps: makeItemNode sets the rows' MenuNode::wraps when all items are shown (and makeMenus
    //   then hides the arrows); FrontEndMenuItemLayout's twin makes the up/down keys wrap. Was unk_14.
    u8 wraps;
    fx32 firstY;  // EVIDENCE: the first row's y (makeItemNodes). Was unk_18.
    fx32 itemStep;  // EVIDENCE: the step between rows (0: the height left divided by shownCount). Was unk_1C.
    fx32 itemRightX;  // EVIDENCE: the rows' right edge (a row's x is it minus the text's width). Was unk_20.
    u8 unk_24;
    // EVIDENCE: when set makeMenus keeps itemFont 1 without measuring the item texts (else it measures them and
    //   takes font 1 when one is over two lines high); makeMenus clears it. Was unk_25.
    u8 fixedItemFont;
    s32 unk_28;
    s32 itemHAlign;  // EVIDENCE: makeText's halign when makeMenus measures the item texts (2 by makeMenus). Was unk_2C.
    fx32 itemTextX;  // EVIDENCE: makeText's x there. Was unk_30.
    fx32 itemTextY;  // EVIDENCE: makeText's y there. Was unk_34.
};

// EVIDENCE: MenuScreen: the main program's screen of a menu of items (26 GameStates derive from it: race results,
//   pause, editor and save screens). update (0x020b8b00 object) runs updateScreen until goTo starts leaving, then waits
//   for the fades and switches to the next screen (stateMachine->setNextState / 0x020935ac); updateScreen reads the
//   menu's result: 1000 confirm (onItemChosen, then goTo the item's screen; onConfirmNoTarget on an empty list or an
//   item whose target is 152, i.e. no screen to go to), 1001 back (onBack, then goTo the back
//   screen), 1006/1007 up/down, an item's node (chooseItem), any other result (onOtherResult).
//   Slots (was vf7..vf27, overrides renamed with them): goTo vf7, onSelectionChanged vf8, onItemChosen vf9, onBack vf10,
//   onConfirmNoTarget vf11 (then onConfirmNoItem), onOtherResult vf14, makeItems vf15, makeItemNodes vf16, chooseItem vf17, onItemsMade vf18,
//   topScreenBackground/topScreenPalette vf19/vf20 and bottomScreenBackground/bottomScreenPalette vf21/vf22
//   (makeBackgrounds loads the first as the BG, the second as its palette, 0x020baafc; "Editor/Screen/PauseTopBG",
//   "hud/screen/pausebottomscreen", "hud/screen/hud_palette8bit"), topScreenCells/bottomScreenCells vf23/vf24 (the
//   cell files enter loads for screens 1/0: "FE/Cell/FrontEnd", "Editor/cell/EditorTop"), updateScreen vf25,
//   makeMenus vf26 (load/enter: fills the two new menus), freeMenus vf27 (unload/leave). Was Unk_020bb914.
//   Workbench session 20261123-000950 (race, pause/result screens): updateScreen ran 164 frames and called
//   getTitleMenu and getItemMenu on each, and the base onOtherResult on 163 of them: it gets every result that is
//   not an item or 1000/1001/1006/1007, the "nothing happened" one (-1) included, so it runs most frames.
//   EVIDENCE (onOtherResult, was onButton, vf14): the default case of updateScreen's switch on the menu's result;
//   only SavedTrackScreen overrides it, for its sort and filter buttons' ids 0x1f4/0x1f6. Sessions 20261217-122327 and
//   -124749 (pause and result screens): the base ran from updateScreen (0x020b9e18) 151 and 379 times, i.e. on
//   nearly every frame of the screens, not only when a button was pressed. onItemsMade ran
//   from makeMenus (twice). onConfirmNoTarget, topScreenCells and bottomScreenCells never ran in the sessions
//   (nor in recording R1's 20261217-121701..125958, front end tour, races, pause and result screens, editor).
// NOTE: vf12, vf13: nothing in the base or the derived classes calls or overrides them.
struct MenuScreen : GameState {
    u32 selected;  // the item the pad is on (0x020b8b6c). EVIDENCE: selected (updateScreen). Was unk_10.
    s32 prevScreen;  // EVIDENCE: prevScreen: enter(arg) keeps the state it was entered from (unless 81/117). Was unk_14.
    // EVIDENCE: enter sets the top/bottom cells' sprite palettes (setSpritePalette of topScreenCells/bottomScreenCells)
    //   when set (as when entered from 86). Was unk_18.
    u8 setCellPalettes;
    // EVIDENCE: enter sets it in race modes 6/7: the menus and backgrounds go on the other screens, cyclePalette writes
    //   the sub screen's palette. Was unk_19.
    u8 screensSwapped;
    // EVIDENCE: update starts the save screen (saveScreenStart) instead of switchMode; set by the race result screens
    //   (src/menus/race_result_screens.cpp) for a new record. Was unk_1A.
    u8 saveOnLeave;
    // EVIDENCE: makeABButtons picks the A button sprite in modes 6/7: 24 when set, else 23 (EditorTestResultScreen sets it). Was unk_1B.
    u8 useAltAButtonSprite;
#ifndef UNK_020BB914_OWN
    // The fields from here are named in the full layout (src/menus/menu_screen.cpp, UNK_020BB914_OWN_FIELDS).
    // NOTE: u32 in this view, Ptr<MenuNode> in the full layout (as in FrontEndMenuScreen, overlay 3\'s separate
    //   class with the same roles, src/overlay3/front_end_screen.h, whose selected is an s32 where this one is a u32).
    u32 upArrow;  // See src/menus/menu_screen.cpp. Was unk_1C.
    u32 downArrow;  // See src/menus/menu_screen.cpp. Was unk_20.
    MenuNode* aButton;  // See src/menus/menu_screen.cpp; the race result screens hide it (0x0208c4d8). Was unk_24.
    MenuNode* bButton;  // See src/menus/menu_screen.cpp. Was unk_28.
    u8 unk_2C[0x64 - 0x2c];
    MenuItems menuItems;  // See src/menus/menu_screen.cpp. Was unk_64.
    std::vector<MenuItemNodes> itemRows;  // See src/menus/menu_screen.cpp; SavedTrackScreen reads its size. Was unk_70.
    u8 fadeInAllPlanes;  // See src/menus/menu_screen.cpp. Was unk_7C.
    u8 unk_7D[0xb4 - 0x7d];
#else
    // The base's own object (src/menus/menu_screen.cpp) sees the full layout; the same bytes.
    UNK_020BB914_OWN_FIELDS
#endif

    MenuScreen(u32 index_);
    virtual ~MenuScreen();
    virtual void load(u32 flags);
    virtual void enter(int prevState);
    virtual void update(int frames);
    virtual void leave(int nextState);
    virtual void unload(u32 flags);
    virtual void goTo(u32 nextScreen_, s32 fade, s32 fadeOutSound, s32 how, s32 slideMenusOut);
#ifndef UNK_020BB914_OWN
    virtual void onSelectionChanged(u32 itemIndex);
    virtual BOOL onItemChosen(u32 itemIndex);
    virtual BOOL onBack();
    virtual void onConfirmNoTarget();
    virtual void vf12();
    virtual void vf13();
    virtual void onOtherResult(s32 result);  // result: what the tree's update returned (not an item)
#else
    // REVISIT: the base's small virtual functions are ARM copies at the start of its object (0x020b8b00..), the
    // copies of a vtable's inline functions; each of bottomScreenBackground..bottomScreenCells (vf21..vf24) has a string pool of its own, as in-class functions
    // do. Defined in the class body only for the base's object, so the derived classes' files make no copies.
    virtual void onSelectionChanged(u32 itemIndex) {}
    virtual BOOL onItemChosen(u32 itemIndex) { return 1; }
    virtual BOOL onBack() { return 1; }
    virtual void onConfirmNoTarget() {}
    virtual void vf12() {}
    virtual void vf13() {}
    virtual void onOtherResult(s32 result) {}
#endif
    virtual void makeItems(MenuItems* items, MenuItemLayout* layout_) = 0;
    virtual void makeItemNodes(Ptr<Menu> titleMenu_, Ptr<Menu> itemMenu_);
    virtual void chooseItem(u32 menuItemIndex);
#ifndef UNK_020BB914_OWN
    virtual void onItemsMade();
    virtual const char* topScreenBackground();  // the base returns 0
    virtual const char* topScreenPalette();  // the base returns 0
    virtual const char* bottomScreenBackground();
    virtual const char* bottomScreenPalette();
    virtual const char* topScreenCells();
    virtual const char* bottomScreenCells();
#else
    virtual void onItemsMade() {}
    virtual const char* topScreenBackground() { return 0; }
    virtual const char* topScreenPalette() { return 0; }
    virtual const char* bottomScreenBackground() { return "hud/screen/pausebottomscreen"; }
    virtual const char* bottomScreenPalette() { return "hud/screen/hud_palette8bit"; }
    virtual const char* topScreenCells() { return "FE/Cell/FrontEnd"; }
    virtual const char* bottomScreenCells() { return "FE/Cell/FrontEnd"; }
#endif
    virtual void updateScreen(int frames);
    virtual void makeMenus(Ptr<Menu> titleMenu_, Ptr<Menu> itemMenu_);

    // SavedTrackScreen::onOtherResult calls the two (src/menus/saved_track_screen.cpp) before and after making the items again.
    // EVIDENCE: updateScrollArrows: sets the up/down arrows' sprites (38/40, 39/41) by whether there are items above
    //   or below the selected one. Was func_020b9bb8.
    void updateScrollArrows();
    // EVIDENCE: clearItems: takes the items' nodes out of the menu and empties both vectors. Was func_020b92c4.
    void clearItems();

    // ARM, in the base's object: they return the counted pointers at 0x80 and 0x84.
    // EVIDENCE: getItemMenu returns the menu (0x84, makeMenus' second) that holds the items' nodes: updateScreen
    //   adds and removes the scrolled item rows in it, clearItems takes them out. Was func_020b9428.
    // EVIDENCE: getTitleMenu returns the other menu (0x80, makeMenus' first, which gets the title text: e.g.
    //   EditorMessageScreen's title, the A/B buttons going to the second). Was func_020ba594.
#ifndef UNK_020BB914_OWN
    Ptr<Menu> getTitleMenu();
    Ptr<Menu> getItemMenu();
#else
    // REVISIT: inline (ARM copies after their first callers).
    Ptr<Menu> getTitleMenu() { return titleMenu; }
    Ptr<Menu> getItemMenu() { return itemMenu; }
#endif
    // unload calls it with the two counted pointers (0x80, 0x84) as load calls vf26.
#ifndef UNK_020BB914_OWN
    virtual void freeMenus(Ptr<Menu> titleMenu_, Ptr<Menu> itemMenu_);
#else
    virtual void freeMenus(Ptr<Menu> titleMenu_, Ptr<Menu> itemMenu_) {}
    // REVISIT: the in-class functions' bodies are read at the end of the class, in the mode in effect there: ARM,
    // for the copies at 0x020b8b00. The members' templates were instantiated above, in the file's mode.
#include <nitro/code32.h>
#endif
};
#ifdef UNK_020BB914_OWN
#include <nitro/codereset.h>
#endif

#endif

