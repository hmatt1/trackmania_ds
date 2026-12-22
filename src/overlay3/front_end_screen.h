// Overlay 3's screen classes FrontEndScreen (vtable 0x02124b74, 15 slots), FrontEndMenuScreen (0x02124ac0, 27
// slots) and FrontEndSavedTrackScreen (0x02126c74, 29 slots), and the classes of the main program derived from them
// (src/menus/load_challenge_screen.cpp, ...). Their own functions are overlay 3's (Thumb); their small inline virtual functions are
// ARM copies in the main program's objects that use them first (0x020c5d80..0x020c5da0 in src/menus/load_challenge_screen.cpp,
// 0x020cf98c, 0x020cf990 in the object at 0x020cf7e8). The derived classes' files declare what they override.
// The slots' signatures are only known where code calls or defines them; the others are placeholders (void, no
// arguments). Include it inside a code32 block (the inline functions are ARM code), after "unk_0208a960.h" (Ptr;
// that header has no include guard and includes <nitro.h>, which would end the code32 block).
// The names left as placeholders (vfN, unk_XX) are those the code does not show yet.
#ifndef FRONT_END_MENU_ITEM_H
#define FRONT_END_MENU_ITEM_H

#include <nitro/types.h>

#include "game_state.h"
#include "menus/front_end_menu_item.h"

// constructor 0x02112a20 (its argument is the index, as GameState's), destructors 0x02112880 (D2) and 0x02112998
// (D1). Its own object is src/overlay3/front_end_screen.cpp (docs/2026-12-10_object_ov003_02111904_notes.md); the twin of
// the first half of the main module's MenuScreen (src/menus/menu_screen.h).
// EVIDENCE: FrontEndScreen: the base of overlay 3's front-end screens (78 classes): enter starts the music
//   (musicTrack), loads the top and bottom backgrounds (topScreenBackground/bottomScreenBackground, through the
//   cross-fader; "FrontEnd/Screen/ShopTopScreenBG", "...GenericSixButtonBottomBG") and the "FE/Cell/FrontEnd" cells,
//   makes the two menus (makeMenus); update runs updateScreen until goTo chose the next screen, then waits for the
//   fades and switches (stateMachine->setNextState or 0x020935ac); leave frees the menus (freeMenus).
//   Slots (was vf7..vf14, overrides renamed with them): updateScreen vf7, makeMenus vf8, freeMenus vf9,
//   topScreenBackground vf10, bottomScreenBackground vf11, musicTrack vf12, goTo vf13, cycleTopBackground vf14.
//   Was Unk_ov003_02112a20.
struct FrontEndScreen : GameState {
    s32 prevScreen;  // the screen it was entered from (enter's argument; 0x98 by the constructor). EVIDENCE. Was unk_10.
    s32 leaving;     // 1 once goTo chose the next screen (update then waits for the fades). EVIDENCE. Was unk_14.
    s32 nextHow;     // how update goes on (goTo's how): 0 setNextState, 1 and 2 switchMode. EVIDENCE. Was unk_18.
    s32 nextScreen;  // the next screen (goTo's nextScreen). EVIDENCE. Was unk_1C.
    u8 cyclesTopBackground;  // EVIDENCE: update calls cycleTopBackground each frame when set. Was unk_20.
    u8 menusAtLoad;  // EVIDENCE: load/unload make/free the two menus (enter/leave only attach them), as MenuScreen's. Was unk_21.
    // The link icon: makeLinkIcon makes it (when the network link is connected, or linkIconAlways) and update sets
    // its cell to linkIconCell + networkLink->getLinkLevel() each frame: the wireless signal strength.
    // makeLinkIcon was makeBackButton (B27) until F5; the node it makes has no key, only the link level's cells.
    // REVISIT: set by the network warning's enter (src/overlay3/network_warning.cpp) before the base's.
    FxVec2 linkIconPos;  // EVIDENCE: where makeLinkIcon puts it (constructor: defaultLinkIconPos, (120, 172)). Was unk_24.
    u8 linkIconCell;  // EVIDENCE: its sprite entry's selectedCell, the base update adds getLinkLevel to. Was unk_2C.
    u8 linkIconInItemMenu;  // EVIDENCE: makeLinkIcon adds it to the item menu (else the title menu). Was unk_2D.
    // NOTE: picks the icon's sprite entry 7/15 against 3/11 (11/15 when networkLink's useWifi is set); 1 from the
    //   constructor, nothing in src sets another value. Every network screen in the R4 sessions made entry 7
    //   (linkIconCell 6, e.g. 20261217-181630 f23821, -181814 f28360); never changed there.
    u8 unk_2E;
    // REVISIT: flags the screens set (src/overlay3/send_track_recv.cpp).
    u8 linkIconAlways;  // EVIDENCE: makeLinkIcon makes it even when networkLink->isConnected() is false. Was unk_2F.
    u8 linkIconVisible;  // EVIDENCE: update copies it to the icon's sprite's visible. Was unk_30.
    // EVIDENCE: hasWaitIcon..waitIcon: makeLinkIcon also makes sprite entry 0xa1 at (116, 163) in the item menu when
    //   hasWaitIcon (waitIcon); update cycles its cells 0..2 every 13 frames (waitIconTimer) and shows it as
    //   waitIconVisible says. The network screens (NetworkLobbyScreen, SendTrackScreen, ...) set hasWaitIcon and show it
    //   once they start the wireless session (startParent / startChild) and hide it when it ends (SendTrackScreen's
    //   "NetShareComplete"). Were unk_31, unk_32, unk_34, unk_4C.
    //   Sessions: hasWaitIcon set by NetworkLobbyScreen/ReceiveTrackScreen::makeMenus (20261217-181512 f5622, -181630 f23820)
    //   and SendTrackScreen::enter (-181814 f28360); waitIconVisible set by startHost/startJoin (-181048 f52892, -181512
    //   f5623), ReceiveTrackScreen::startSearch (-181630 f23821) and SendTrackScreen::offerTrack (-181814 f28360), cleared
    //   by SendTrackScreen::updateScreen when the share completed (-181814 f28911); waitIconTimer written by
    //   FrontEndScreen::update every frame, 0..0xd (-181630 f23821..24764, 1,005 writes); waitIcon made by makeLinkIcon
    //   (-181630 f23821) and freed by FrontEndScreen::leave (-181813 f97851).
    u8 hasWaitIcon;
    u8 waitIconVisible;  // EVIDENCE: see hasWaitIcon. Was unk_32.
    s32 waitIconTimer;  // EVIDENCE: see hasWaitIcon. Was unk_34.
    s32 topCycleTimer;  // EVIDENCE: cycleTopBackground's frame counter (changes the top background at 1000). Was unk_38.
    s32 topBackgroundIndex;  // EVIDENCE: cycleTopBackground's top background (0..2, topBackgroundNames). Was unk_3C.
    Ptr<Menu> titleMenu;  // EVIDENCE: getTitleMenu returns it (makeMenus' first). Was unk_40.
    Ptr<Menu> itemMenu;  // EVIDENCE: getItemMenu returns it (makeMenus' second). Was unk_44.
    Ptr<MenuNode> linkIcon;  // EVIDENCE: see linkIconPos. Was unk_48.
    Ptr<MenuNode> waitIcon;  // EVIDENCE: see hasWaitIcon. Was unk_4C.
    s32 paletteTimer;  // EVIDENCE: frontEndCyclePalette steps every fourth frame, as MenuScreen's. Was unk_50.
    s32 paletteStep;  // EVIDENCE: frontEndCyclePalette's colour (0..15). Was unk_54.

    FrontEndScreen(u32 index_);
    virtual ~FrontEndScreen();
    virtual void load(u32 flags);
    virtual void enter(int prevState);
    virtual void update(int frames);
    virtual void leave(int nextState);
    virtual void unload(u32 flags);
    // Inline (empty): its ARM copy 0x02111904 leads the class's own object (every derived class overrides it).
    // 0x020d058c passes its argument on; 0x0211043c does not read it.
    virtual void updateScreen(int frames) {}
    // Inline (empty): its copy is overlay 3's 0x02104a90, in the language select's object (0x0210435c), which calls
    // it first; the callers do not inline it.
    virtual void makeMenus(Ptr<Menu> titleMenu_, Ptr<Menu> itemMenu_) {}
    // Inline (empty): 0x020c5d9c. Frees what makeMenus made in the two menus (leave, unload; the twin's freeMenus).
    virtual void freeMenus(Ptr<Menu> titleMenu_, Ptr<Menu> itemMenu_) {}
    // The top and bottom backgrounds' names (none here): inline, their copies are overlay 3's 0x02101954 and
    // 0x021093b0, in the objects 0x021013f8 and 0x02109380 that need them first.
    virtual const char* topScreenBackground() { return NULL; }
    virtual const char* bottomScreenBackground() { return NULL; }
    virtual s32 musicTrack() { return 1; }  // 0x020c5da0: the music track enter starts when none plays
    // Chooses the next screen nextScreen_ (update goes there once the fades are done) and how (nextHow: 0 setNextState,
    // 1/2 switchMode); fade picks the brightness fade (2 to white, 1 to black, else none), slideMenusOut slides the two
    // menus out too. fadeOutSound is MenuScreen::goTo's (here unused).
    virtual void goTo(s32 nextScreen_, int fade, int fadeOutSound, int how, u8 slideMenusOut);
    virtual void cycleTopBackground();  // the top backgrounds' cycle (topBackgroundNames, through the cross-fader)

    // Inline ARM functions: their copies are 0x020d0714 and 0x020d06f4 in src/menus/shop_block_list_screen.cpp, which defines
    // UNK_OV003_0211FBB0_GETTERS.
    // EVIDENCE: as MenuScreen's two: getTitleMenu returns titleMenu, makeMenus' first (the titles, e.g.
    //   "NetShareEntryTitle"), getItemMenu itemMenu, its second (the buttons and the keyboard), whose update gives
    //   the key updateScreen acts on. Were func_020d0714 and func_020d06f4.
    // REVISIT: the other units see them without their bodies, so that they make no copies of them.
#ifdef UNK_OV003_0211FBB0_GETTERS
    Ptr<Menu> getTitleMenu() { return titleMenu; }
    Ptr<Menu> getItemMenu() { return itemMenu; }
#else
    Ptr<Menu> getTitleMenu();
    Ptr<Menu> getItemMenu();
#endif
};

// The items (FrontEndMenuScreen's menuItems) that makeItems fills; the derived classes' files call push_back on it, whose
// copies the link takes from the main module (src/menus/front_end_menu_item_vector_copies.cpp).
// EVIDENCE: FrontEndMenuItems: FrontEndMenuScreen's item vector, as MenuItems. Was Unk_ov003_0211113c_Items.
typedef std::vector<FrontEndMenuItem> FrontEndMenuItems;

// What makeItems fills in (the base keeps it at 0x7C, layout; its makeMenus, 0x0210fc7c, sets the defaults before
// calling makeItems), as
// MenuItemLayout in overlay 2.
// REVISIT: the fields after unk_1C are named from makeMenus' stores only.
// EVIDENCE: FrontEndMenuItemLayout: as MenuItemLayout. Was Unk_ov003_0211113c_25.
struct FrontEndMenuItemLayout {
    s32 title;  // EVIDENCE: a text's number (-1: none) makeMenus shows as the title, as MenuItemLayout's. Was unk_00.
    s32 backScreen;  // EVIDENCE: updateScreen goes there on back (makeMenus: prevScreen). Was unk_04.
    u8 hasBack;  // EVIDENCE: the B button is enabled only when set (frontEndMenuScreenUpdateABButtons). Was unk_08.
    s32 backFade;  // EVIDENCE: goTo's fade on back. Was unk_0C.
    u32 shownCount;  // EVIDENCE: how many item rows are shown at once (makeMenus: 4). Was unk_10.
    u8 wraps;  // EVIDENCE: up/down wrap round the list (updateScreen) and the rows' MenuNode::wraps. Was unk_14.
    fx32 firstY;  // EVIDENCE: the first row's y. Was unk_18.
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
    FxVec2 rowSpritePos;  // EVIDENCE: where addItemSprites puts each row's sprite 0x82 (makeMenus: frontEndRowSpritePos). Was unk_38.
};

// A 12-byte element of the base's second vector (itemRows; one per item shown, 0x0210f76c makes it): three nodes of the
// texts' tree, as the main module's MenuItemNodes.
struct MenuNode;
struct TextNode;
// EVIDENCE: FrontEndMenuItemNodes: as MenuItemNodes. Was Unk_ov003_0211113c_70.
struct FrontEndMenuItemNodes {
    Ptr<MenuNode> node;  // EVIDENCE: the row's node (its id is the item's index), as MenuItemNodes::node. Was unk_00.
    Ptr<TextNode> text;  // EVIDENCE: the item's text, the node's child. Was unk_04.
    Ptr<MenuNode> unk_08;  // NOTE: the row's sprite 0x82 (addItemSprites).
};

// constructor 0x0211113c, destructor 0x02110f34. The second half of the main module's MenuScreen (src/menus/menu_screen.h:
// the fields from 0x58 here are its selected, menuItems.., unk_2C, unk_90, upArrow..bButton).
// EVIDENCE: FrontEndMenuScreen: the front-end screens with a menu of items (50 classes); updateScreen (0x0210f570
//   object) reads the menu's result as MenuScreen::updateScreen does: 1000 confirm (onItemChosen, then goTo the
//   item's screen; onConfirmNoTarget on an empty list or an item whose target is 152 or 149 (0x95), i.e. no screen to
//   go to), 1001 back (onBack, then goTo the back screen), 1006/1007
//   up/down, an item's node (chooseItem), any other result (onOtherResult); onSelectionChanged when the selection moves.
//   Slots (was vf15..vf26): chooseItem vf15, onConfirmNoTarget vf16 (then onConfirmNoItem), onOtherResult vf21 (was onButton), onSelectionChanged vf22,
//   onItemChosen vf23, onBack vf24, makeItems vf25, makeItemNodes vf26. Was Unk_ov003_0211113c.
// EVIDENCE: onLButton/onRButton (were vf17/vf18, overrides renamed with them): updateScreen calls them on the menu
//   results 1004/1005, the ids of UiSpriteTable's L and R buttons (makeButton keys PAD_BUTTON_L/PAD_BUTTON_R); the
//   shop lists' overrides go to the next environment's list (L) or another kind of list (R), ChallengeSelectScreen's
//   change the environment (L) and the difficulty (R).
// NOTE: vf19, vf20 are the menu results 1002, 1003 (no UiSpriteTable button has those ids; nothing overrides them).
struct FrontEndMenuScreen : FrontEndScreen {
    u8 useWidestText;  // EVIDENCE: makeMenus measures the widest item's text; the rows then use its width. Was unk_58.
    s32 selected;  // the current item (chooseItem, updateScreen). EVIDENCE: selected. Was unk_5C.
    // EVIDENCE: makeMenus starts the selection on it (ShopListScreen's leave keeps the chosen one there). Was unk_60.
    s32 startItem;
    FrontEndMenuItems menuItems;  // EVIDENCE: makeItems' first argument, as MenuScreen::menuItems. Was unk_64.
    std::vector<FrontEndMenuItemNodes> itemRows;  // EVIDENCE: the rows of the items shown, as MenuScreen's. Was unk_70.
    FrontEndMenuItemLayout layout;  // EVIDENCE: makeItems' second argument, as MenuScreen::layout. Was unk_7C.
    s32 itemFont;  // EVIDENCE: the items' font (getFont/makeText; makeMenus: 1); goTo compares it with 3. Was unk_BC.
    Ptr<MenuNode> aButton;  // EVIDENCE: makeAButton (sprite 0x17). Was unk_C0.
    Ptr<MenuNode> bButton;  // EVIDENCE: makeBButton (sprite 0x19). Was unk_C4.
    Ptr<MenuNode> upArrow;  // EVIDENCE: makeUpButton (0x22/0x24). Was unk_C8.
    Ptr<MenuNode> downArrow;  // EVIDENCE: makeDownButton (0x23/0x25). Was unk_CC.
    s32 widestText;  // EVIDENCE: the widest item text's width (makeMenus, when useWidestText). Was unk_D0.
    s32 unk_D4;  // NOTE: unk_D4..unk_E4: set by the constructor and enter (0, 0, 1, 0, 0); nothing in src reads them (session 20261217-143041: only enter's writes, 15 menu screens)
    s32 unk_D8;
    s32 unk_DC;
    s32 unk_E0;
    s32 unk_E4;

    FrontEndMenuScreen(u32 index_);
    ~FrontEndMenuScreen();
    virtual void enter(int prevState);
    virtual void leave(int nextState);
    virtual void updateScreen(int frames);
    virtual void makeMenus(Ptr<Menu> titleMenu_, Ptr<Menu> itemMenu_);
    virtual void goTo(s32 nextScreen_, int fade, int fadeOutSound, int how, u8 slideMenusOut);
    virtual void chooseItem(int menuItemIndex);  // 0x0210fbc8: makes item menuItemIndex the current one (selected)
    virtual void onConfirmNoTarget() {}  // 0x020c5d80
    virtual void onLButton() {}  // 0x020c5d84. EVIDENCE: menu result 1004 (the L button). Was vf17.
    virtual void onRButton() {}  // 0x020c5d88. EVIDENCE: menu result 1005 (the R button). Was vf18.
    virtual void vf19() {}  // 0x020c5d8c
    virtual void vf20() {}  // 0x020c5d90
    // A key's code (0x1f4..0x1f6) from the bottom screen's nodes (FrontEndSavedTrackScreen's sort and filter buttons).
    // EVIDENCE: onOtherResult (was onButton): updateScreen's default case, every menu result that is not an item or
    //   1000..1007, -1 (nothing) included. Session 20261217-121701 (front end tour): the base ran 9625 times from
    //   updateScreen (0x02110646, f3689..17330) and FrontEndSavedTrackScreen's 1270 times (f9329..18423), though its
    //   sort/filter work ran only at f18125 and f18190.
    virtual void onOtherResult(s32 result) {}  // 0x020cf98c
    virtual void onSelectionChanged(int itemIndex) {}                // 0x021004c4
    virtual BOOL onItemChosen(int itemIndex) { return TRUE; }  // 0x020cf990
    virtual BOOL onBack() { return TRUE; }       // 0x020c5d94
    virtual void makeItems(FrontEndMenuItems* items, FrontEndMenuItemLayout* layout_) = 0;
    // 0x0210f948: makes the items' nodes (FrontEndSavedTrackScreen::onOtherResult calls it again after sorting).
    virtual void makeItemNodes(Ptr<Menu> titleMenu_, Ptr<Menu> itemMenu_);
};

// A saved track's name (12 bytes, copied with a byte loop). REVISIT: its real type is not known (as
// src/menus/saved_track_screen.h's SavedTrackName).
// EVIDENCE: FrontEndSavedTrackName: a saved track's name (TrackInfo::trackName) kept for its item. Was
//   Unk_ov003_0211fbb0_Name.
struct FrontEndSavedTrackName {
    char unk_00[12];
};

// The list of the saved tracks (savedTracks's records), the twin of the main module's SavedTrackScreen
// (src/menus/saved_track_screen.h); its own object is src/overlay3/saved_tracks_list.cpp. Constructor 0x0211fbb0 (its argument is the
// index, as GameState's), destructor 0x0211f900. The items are sorted by name, by name backwards or by date
// (sortOrder, onOtherResult's key 0x1f4) and filtered by environment (envFilter, key 0x1f6); showItemDetails shows the chosen
// one's details.
// EVIDENCE: FrontEndSavedTrackScreen: the list of the saved tracks (name, environment and mode, date, blocks of the
//   chosen one), twin of SavedTrackScreen. showItemDetails (was vf28) fills the four detail texts for item i
//   (called from onSelectionChanged). Was Unk_ov003_0211fbb0.
struct FrontEndSavedTrackScreen : FrontEndMenuScreen {
    // EVIDENCE: makeItems lists only the saved tracks whose TrackInfo::isValidated is true while it is set;
    //   LoadChallengeScreen sets it (entered from SoloMenuScreen 0x5c, or with no main menu item yet) and then also looks for such a
    //   track before listing; ShareHostScreen clears it. Was unk_E8.
    u8 validatedOnly;
    s32 sortOrder;  // EVIDENCE: the order: 0 by name, 1 by name backwards, 2 by date (as SavedTrackScreen::sortOrder). Was unk_EC.
    s32 envFilter;  // EVIDENCE: the environments left out (bits 2..4; key 0x1f6), as SavedTrackScreen::envFilter. Was unk_F0.
    FrontEndSavedTrackName entryNames[60];  // EVIDENCE: the tracks' names the items show (addEntry copies them). Was unk_F4.
    Ptr<TextNode> nameText;  // EVIDENCE: the chosen track's name (showItemDetails). Was unk_3C4.
    Ptr<TextNode> environmentText;  // EVIDENCE: its environment and mode ("%s >> %s"). Was unk_3C8.
    Ptr<TextNode> dateText;  // EVIDENCE: its date ("LoadChallengeLastUpdate"). Was unk_3CC.
    Ptr<TextNode> blocksText;  // EVIDENCE: its blocks ("LoadChallengeBlocks"). Was unk_3D0.
    Ptr<MenuNode> sortButton;  // EVIDENCE: the order's button (key 0x1f4, sprites 0x9c..0x9e). Was unk_3D4.
    Ptr<MenuNode> filterButton;  // EVIDENCE: the environment filter's button (key 0x1f6, sprites 0x95..0x98). Was unk_3D8.

    FrontEndSavedTrackScreen(u32 index_);
    virtual ~FrontEndSavedTrackScreen();
    virtual void enter(int prevState);
    virtual void leave(int nextState);
    virtual void makeMenus(Ptr<Menu> titleMenu_, Ptr<Menu> itemMenu_);
    virtual void onOtherResult(s32 result);
    virtual void onSelectionChanged(int itemIndex);
    virtual void makeItems(FrontEndMenuItems* items, FrontEndMenuItemLayout* layout_);
    virtual int itemScreen() = 0;  // Was vf27.
    virtual void showItemDetails(u32 menuItemIndex);

    // EVIDENCE: addEntry: pushes saved track i as an item, as SavedTrackScreen::addEntry. Was func_0211ee2c.
    void addEntry(FrontEndMenuItems* items, int kind, int slotIndex);
    // REVISIT: a guess, as SavedTrackScreen::nameOf.
    char* nameOf(int entryNameIndex) const { return (char*)entryNames[entryNameIndex].unk_00; }
};

// constructor 0x02118444 (its argument is the index, as GameState's); its destructor is inline (the overlay's
// copy is at 0x02117fd0). listTitle is inline: its first copy is 0x020cf980 in src/menus/shop_block_list_screen.cpp.
// Its leave keeps the item chosen when leaving for 0x79 or 0x7a in the base's startItem (else 0).
// EVIDENCE: ShopListScreen: the base of the shop's lists (0x7e..0x86): top "FrontEnd/Screen/ShopTopScreenBG", title
//   "ShopMenuTitle", addShopItem adds a thing to buy (a track, a block or a skin, progression's records) with its price
//   ("%dc") leading to 0x79 (buy), 0x7a (too dear) or 0x98 (owned). Was Unk_ov003_02118444.
// EVIDENCE: slots (were vf27, vf28; the lists' vf27 with them): listTitle vf27 (the text makeMenus shows under
//   the environment's title: "ShopMenuTitle", the lists' "ShopBlocksButton"/"ShopSkinsButton"/
//   "ShopTracksButton"), addShopItem vf28 (adds item i of kind 0 a track, 1 a block, 2 a skin with its price).
struct ShopListScreen : FrontEndMenuScreen {
    ShopListScreen(u32 index_);
    ~ShopListScreen() {}
    virtual void leave(int nextState);
    virtual void makeMenus(Ptr<Menu> titleMenu_, Ptr<Menu> itemMenu_);
    // Inline: their ARM copies are 0x02117ff0 and 0x02117ffc, in the class's own object (src/overlay3/shop_lists_base.cpp,
    // which defines UNK_OV003_02118444_INLINES).
    // REVISIT: the other units see them without their bodies, so that they make no copies of them.
#ifdef UNK_OV003_02118444_INLINES
    virtual const char* topScreenBackground() { return "FrontEnd/Screen/ShopTopScreenBG"; }
    virtual const char* bottomScreenBackground() { return "FrontEnd/Screen/GenericSixButtonBottomBG"; }
#else
    virtual const char* topScreenBackground();
    virtual const char* bottomScreenBackground();
#endif
    virtual void makeItems(FrontEndMenuItems* items, FrontEndMenuItemLayout* layout_);
    virtual const char* listTitle() { return "ShopMenuTitle"; }
    // Adds the item entryIndex of kind 0 (progression's tracks), 1 (the blocks of the current environment) or 2 (the skins)
    // to the items, with its price; the derived classes' vf25 call it for each.
    virtual void addShopItem(FrontEndMenuItems* items, u32 kind, s32 entryIndex);
};

struct Menu;
struct FxVec2;

// The C functions of FrontEndScreen (src/overlay3/front_end_screen.cpp) and FrontEndMenuScreen
// (src/overlay3/front_end_menu_screen.cpp) the screens call.
// REVISIT: C names; their real names (and whether they are members) are not known: see the REVISIT at each.
extern "C" {
void frontEndCyclePalette(FrontEndScreen* self);
void drawMedalCounts(FrontEndScreen* self, Ptr<Menu> menu, u32 bronze, u32 silver, u32 gold, FxVec2* pos);
void frontEndMenuScreenUpdateScrollArrows(FrontEndMenuScreen* self);
void frontEndMenuScreenUpdateABButtons(FrontEndMenuScreen* self);
void frontEndMenuScreenClearItems(FrontEndMenuScreen* self);
}

#endif

