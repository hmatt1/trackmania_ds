// Overlay 3's screen classes FrontEndScreen (vtable 0x02124b74, 15 slots), FrontEndMenuScreen (0x02124ac0, 27
// slots) and FrontEndSavedTrackScreen (0x02126c74, 29 slots), and the classes of the main program derived from them
// (src/unk_020c5d20.cpp, ...). Their own functions are overlay 3's (Thumb); their small inline virtual functions are
// ARM copies in the main program's objects that use them first (0x020c5d80..0x020c5da0 in src/unk_020c5d20.cpp,
// 0x020cf98c, 0x020cf990 in the object at 0x020cf7e8). The derived classes' files declare what they override.
// The slots' signatures are only known where code calls or defines them; the others are placeholders (void, no
// arguments). Include it inside a code32 block (the inline functions are ARM code), after "unk_0208a960.h" (Unk_Ptr;
// that header has no include guard and includes <nitro.h>, which would end the code32 block).
// Names are placeholders except where the code shows what a thing is.
#ifndef UNK_OV003_0211FBB0_H
#define UNK_OV003_0211FBB0_H

#include <nitro/types.h>

#include "unk_02042750.h"
#include "unk_020d1c4c.h"

// constructor 0x02112a20 (its argument is the index, as GameState's), destructors 0x02112880 (D2) and 0x02112998
// (D1). Its own object is src/unk_ov003_02111904.cpp (docs/2026-12-10_object_ov003_02111904_notes.md); the twin of
// the first half of the main module's MenuScreen (src/unk_020bb914.h).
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
    s32 nextHow;     // how update goes on (goTo's d): 0 setNextState, 1 and 2 switchMode. EVIDENCE. Was unk_18.
    s32 nextScreen;  // the next screen (goTo's a). EVIDENCE. Was unk_1C.
    u8 unk_20;   // vf4 calls cycleTopBackground (the top backgrounds' cycle) each frame
    u8 unk_21;   // the two menus are kept between vf5 and enter (vf2/vf6 make and free them)
    // The back button's place (0x02111ccc); the constructor copies data_ov003_02126e78 (120, 172).
    // REVISIT: set by the network warning's enter (src/unk_ov003_02109380.cpp) before the base's.
    Unk_Vec2 unk_24;
    u8 unk_2C;  // the back button's palette (its sprite entry's byte 9; added to the network layer's in vf4)
    u8 unk_2D;  // the back button goes in the second menu
    u8 unk_2E;  // the back button's kind (7 or 15 against 3 or 11)
    // REVISIT: flags the screens set (src/unk_ov003_02106f30.cpp); what they do is partly known.
    u8 unk_2F;  // the back button also without the network layer's func_02095484
    u8 unk_30;  // copied to the back button's sprite (vf4)
    u8 unk_31;  // a second sprite (0xa1) in the second menu
    u8 unk_32;  // the second sprite is shown
    s32 unk_34;  // the second sprite's frame counter (vf4)
    s32 unk_38;  // vf14's frame counter
    s32 unk_3C;  // vf14's top background (0..2, data_ov003_02124b68)
    Unk_Ptr<Menu> unk_40;
    Unk_Ptr<Menu> unk_44;
    Unk_Ptr<MenuNode> unk_48;  // the back button
    Unk_Ptr<MenuNode> unk_4C;  // the second sprite
    s32 unk_50;  // the palette cycle's counter and position (frontEndCyclePalette)
    s32 unk_54;

    FrontEndScreen(u32 index);
    virtual ~FrontEndScreen();
    virtual void load(u32 flags);
    virtual void enter(int arg);
    virtual void update(int arg);
    virtual void leave(int arg);
    virtual void unload(u32 flags);
    // Inline (empty): its ARM copy 0x02111904 leads the class's own object (every derived class overrides it).
    // 0x020d058c passes its argument on; 0x0211043c does not read it.
    virtual void updateScreen(int arg) {}
    // Inline (empty): its copy is overlay 3's 0x02104a90, in the language select's object (0x0210435c), which calls
    // it first; the callers do not inline it.
    virtual void makeMenus(Unk_Ptr<Menu> a, Unk_Ptr<Menu> b) {}
    // Inline (empty): 0x020c5d9c. Frees what vf8 made in the two menus (vf5, vf6; the twin's vf27).
    virtual void freeMenus(Unk_Ptr<Menu> a, Unk_Ptr<Menu> b) {}
    // The top and bottom backgrounds' names (none here): inline, their copies are overlay 3's 0x02101954 and
    // 0x021093b0, in the objects 0x021013f8 and 0x02109380 that need them first.
    virtual const char* topScreenBackground() { return NULL; }
    virtual const char* bottomScreenBackground() { return NULL; }
    virtual s32 musicTrack() { return 1; }  // 0x020c5da0: the music track vf3 starts when none plays
    // Chooses the next screen a (vf4 goes there once the fades are done) and how (d); b picks the fade (2 out, 1 in),
    // e fades the two menus out too.
    virtual void goTo(s32 a, int b, int c, int d, u8 e);
    virtual void cycleTopBackground();  // the top backgrounds' cycle (data_ov003_02124b68, through the cross-fader)

    // Inline ARM functions: their copies are 0x020d0714 and 0x020d06f4 in src/unk_020cf7e8.cpp, which defines
    // UNK_OV003_0211FBB0_GETTERS.
    // EVIDENCE: as MenuScreen's two: getTitleMenu returns unk_40, makeMenus' first (the titles, e.g.
    //   "NetShareEntryTitle"), getItemMenu unk_44, its second (the buttons and the keyboard), whose update gives
    //   the key updateScreen acts on. Were func_020d0714 and func_020d06f4.
    // REVISIT: the other units see them without their bodies, so that they make no copies of them.
#ifdef UNK_OV003_0211FBB0_GETTERS
    Unk_Ptr<Menu> getTitleMenu() { return unk_40; }
    Unk_Ptr<Menu> getItemMenu() { return unk_44; }
#else
    Unk_Ptr<Menu> getTitleMenu();
    Unk_Ptr<Menu> getItemMenu();
#endif
};

// The items (FrontEndMenuScreen's unk_64) that vf25 fills; the derived classes' files call push_back on it, whose
// copies the link takes from the main module (src/unk_020d1bdc.cpp).
// EVIDENCE: FrontEndMenuItems: FrontEndMenuScreen's item vector, as MenuItems. Was Unk_ov003_0211113c_Items.
typedef std::vector<FrontEndMenuItem> FrontEndMenuItems;

// What vf25 fills in (the base keeps it at 0x7C; its vf8, 0x0210fc7c, sets the defaults before calling vf25), as
// MenuItemLayout in overlay 2.
// REVISIT: the fields after unk_1C are named from vf8's stores only.
// EVIDENCE: FrontEndMenuItemLayout: as MenuItemLayout. Was Unk_ov003_0211113c_25.
struct FrontEndMenuItemLayout {
    s32 unk_00;  // a text's number (-1: none)
    s32 unk_04;
    u8 unk_08;
    s32 unk_0C;
    u32 unk_10;  // how many items are shown at once (vf8: 4)
    u8 unk_14;
    fx32 unk_18;  // the first item's y
    fx32 unk_1C;  // the step between items
    fx32 unk_20;
    u8 unk_24;
    u8 unk_25;
    s32 unk_28;
    s32 unk_2C;
    fx32 unk_30;
    fx32 unk_34;
    Unk_Vec2 unk_38;  // where each item's sprite 0x82 goes (vf8: data_ov003_02126e68)
};

// A 12-byte element of the base's second vector (unk_70; one per item shown, 0x0210f76c makes it): three nodes of the
// texts' tree, as the main module's MenuItemNodes.
struct MenuNode;
struct TextNode;
// EVIDENCE: FrontEndMenuItemNodes: as MenuItemNodes. Was Unk_ov003_0211113c_70.
struct FrontEndMenuItemNodes {
    Unk_Ptr<MenuNode> unk_00;  // the item's node
    Unk_Ptr<TextNode> unk_04;  // its text
    Unk_Ptr<MenuNode> unk_08;
};

// constructor 0x0211113c, destructor 0x02110f34. The second half of the main module's MenuScreen (src/unk_020bb914.h:
// the fields from 0x58 here are its selected, unk_64.., unk_2C, unk_90, unk_1C..unk_28).
// EVIDENCE: FrontEndMenuScreen: the front-end screens with a menu of items (50 classes); updateScreen (0x0210f570
//   object) reads the menu's result as MenuScreen::updateScreen does: 1000 confirm (onItemChosen, then goTo the
//   item's screen; onConfirmNoItem on an empty list), 1001 back (onBack, then goTo the back screen), 1006/1007
//   up/down, an item's node (chooseItem), another node (onButton); onSelectionChanged when the selection moves.
//   Slots (was vf15..vf26): chooseItem vf15, onConfirmNoItem vf16, onButton vf21, onSelectionChanged vf22,
//   onItemChosen vf23, onBack vf24, makeItems vf25, makeItemNodes vf26. Was Unk_ov003_0211113c.
// EVIDENCE: onLButton/onRButton (were vf17/vf18, overrides renamed with them): updateScreen calls them on the menu
//   results 1004/1005, the ids of UiSpriteTable's L and R buttons (makeButton keys PAD_BUTTON_L/PAD_BUTTON_R); the
//   shop lists' overrides go to the next environment's list (L) or another kind of list (R), ChallengeSelectScreen's
//   change the environment (L) and the difficulty (R).
// NOTE: vf19, vf20 are the menu results 1002, 1003 (no UiSpriteTable button has those ids; nothing overrides them).
struct FrontEndMenuScreen : FrontEndScreen {
    u8 unk_58;   // makeMenus measures the widest item's text (unk_D0)
    s32 selected;  // the current item (chooseItem, updateScreen). EVIDENCE: selected. Was unk_5C.
    s32 unk_60;  // the item vf8 starts on (ShopListScreen's vf5 keeps the chosen one there)
    FrontEndMenuItems unk_64;
    std::vector<FrontEndMenuItemNodes> unk_70;  // the nodes of the items shown
    FrontEndMenuItemLayout unk_7C;               // what vf25 fills in
    s32 unk_BC;  // the items' font (vf8: 1); vf13 compares it with 3
    Unk_Ptr<MenuNode> unk_C0;  // vf8's sprites 0x17 and 0x19 (the twin's unk_24, unk_28)
    Unk_Ptr<MenuNode> unk_C4;
    Unk_Ptr<MenuNode> unk_C8;  // the arrows up and down (the twin's unk_1C, unk_20)
    Unk_Ptr<MenuNode> unk_CC;
    s32 unk_D0;  // the widest item's text (vf8, when unk_58 is set)
    s32 unk_D4;
    s32 unk_D8;
    s32 unk_DC;
    s32 unk_E0;
    s32 unk_E4;

    FrontEndMenuScreen(u32 index);
    ~FrontEndMenuScreen();
    virtual void enter(int arg);
    virtual void leave(int arg);
    virtual void updateScreen(int arg);
    virtual void makeMenus(Unk_Ptr<Menu> a, Unk_Ptr<Menu> b);
    virtual void goTo(s32 a, int b, int c, int d, u8 e);
    virtual void chooseItem(int i);  // 0x0210fbc8: makes item i the current one (unk_5C)
    virtual void onConfirmNoItem() {}  // 0x020c5d80
    virtual void onLButton() {}  // 0x020c5d84. EVIDENCE: menu result 1004 (the L button). Was vf17.
    virtual void onRButton() {}  // 0x020c5d88. EVIDENCE: menu result 1005 (the R button). Was vf18.
    virtual void vf19() {}  // 0x020c5d8c
    virtual void vf20() {}  // 0x020c5d90
    // A key's code (0x1f4..0x1f6) from the bottom screen's nodes (FrontEndSavedTrackScreen's sort and filter buttons).
    virtual void onButton(s32 r) {}  // 0x020cf98c
    virtual void onSelectionChanged(int i) {}                // 0x021004c4
    virtual BOOL onItemChosen(int i) { return TRUE; }  // 0x020cf990
    virtual BOOL onBack() { return TRUE; }       // 0x020c5d94
    virtual void makeItems(FrontEndMenuItems* items, FrontEndMenuItemLayout* p) = 0;
    // 0x0210f948: makes the items' nodes (FrontEndSavedTrackScreen::onButton calls it again after sorting).
    virtual void makeItemNodes(Unk_Ptr<Menu> a, Unk_Ptr<Menu> b);
};

// A saved track's name (12 bytes, copied with a byte loop). REVISIT: its real type is not known (as
// src/unk_020c846c.h's SavedTrackName).
// EVIDENCE: FrontEndSavedTrackName: a saved track's name (TrackInfo::trackName) kept for its item. Was
//   Unk_ov003_0211fbb0_Name.
struct FrontEndSavedTrackName {
    char unk_00[12];
};

// The list of the saved tracks (savedTracks's records), the twin of the main module's SavedTrackScreen
// (src/unk_020c846c.h); its own object is src/unk_ov003_0211ec74.cpp. Constructor 0x0211fbb0 (its argument is the
// index, as GameState's), destructor 0x0211f900. The items are sorted by name, by name backwards or by date
// (sortOrder, onButton's key 0x1f4) and filtered by environment (envFilter, key 0x1f6); showItemDetails shows the chosen
// one's details.
// EVIDENCE: FrontEndSavedTrackScreen: the list of the saved tracks (name, environment and mode, date, blocks of the
//   chosen one), twin of SavedTrackScreen. showItemDetails (was vf28) fills the four detail texts for item i
//   (called from onSelectionChanged). Was Unk_ov003_0211fbb0.
struct FrontEndSavedTrackScreen : FrontEndMenuScreen {
    u8 unk_E8;  // only the tracks whose record's isValidated is true
    s32 sortOrder;  // EVIDENCE: the order: 0 by name, 1 by name backwards, 2 by date (as SavedTrackScreen::sortOrder). Was unk_EC.
    s32 envFilter;  // EVIDENCE: the environments left out (bits 2..4; key 0x1f6), as SavedTrackScreen::envFilter. Was unk_F0.
    FrontEndSavedTrackName entryNames[60];  // EVIDENCE: the tracks' names the items show (addEntry copies them). Was unk_F4.
    Unk_Ptr<TextNode> nameText;  // EVIDENCE: the chosen track's name (showItemDetails). Was unk_3C4.
    Unk_Ptr<TextNode> environmentText;  // EVIDENCE: its environment and mode ("%s >> %s"). Was unk_3C8.
    Unk_Ptr<TextNode> dateText;  // EVIDENCE: its date ("LoadChallengeLastUpdate"). Was unk_3CC.
    Unk_Ptr<TextNode> blocksText;  // EVIDENCE: its blocks ("LoadChallengeBlocks"). Was unk_3D0.
    Unk_Ptr<MenuNode> sortButton;  // EVIDENCE: the order's button (key 0x1f4, sprites 0x9c..0x9e). Was unk_3D4.
    Unk_Ptr<MenuNode> filterButton;  // EVIDENCE: the environment filter's button (key 0x1f6, sprites 0x95..0x98). Was unk_3D8.

    FrontEndSavedTrackScreen(u32 index);
    virtual ~FrontEndSavedTrackScreen();
    virtual void enter(int arg);
    virtual void leave(int arg);
    virtual void makeMenus(Unk_Ptr<Menu> a, Unk_Ptr<Menu> b);
    virtual void onButton(s32 r);
    virtual void onSelectionChanged(int i);
    virtual void makeItems(FrontEndMenuItems* items, FrontEndMenuItemLayout* p);
    virtual int vf27() = 0;
    virtual void showItemDetails(u32 i);

    // EVIDENCE: addEntry: pushes saved track i as an item, as SavedTrackScreen::addEntry. Was func_0211ee2c.
    void addEntry(FrontEndMenuItems* items, int kind, int i);
    // REVISIT: a guess, as SavedTrackScreen::nameOf.
    char* nameOf(int i) const { return (char*)entryNames[i].unk_00; }
};

// constructor 0x02118444 (its argument is the index, as GameState's); its destructor is inline (the overlay's
// copy is at 0x02117fd0). vf27 is inline: its first copy is 0x020cf980 in src/unk_020cf7e8.cpp.
// Its vf5 keeps the item chosen when leaving for 0x79 or 0x7a in the base's unk_60 (else 0).
// EVIDENCE: ShopListScreen: the base of the shop's lists (0x7e..0x86): top "FrontEnd/Screen/ShopTopScreenBG", title
//   "ShopMenuTitle", vf28 adds a thing to buy (a track, a block or a skin, progression's records) with its price
//   ("%dc") leading to 0x79 (buy), 0x7a (too dear) or 0x98 (owned). Was Unk_ov003_02118444.
// EVIDENCE: slots (were vf27, vf28; the lists' vf27 with them): listTitle vf27 (the text makeMenus shows under
//   the environment's title: "ShopMenuTitle", the lists' "ShopBlocksButton"/"ShopSkinsButton"/
//   "ShopTracksButton"), addShopItem vf28 (adds item i of kind 0 a track, 1 a block, 2 a skin with its price).
struct ShopListScreen : FrontEndMenuScreen {
    ShopListScreen(u32 index);
    ~ShopListScreen() {}
    virtual void leave(int arg);
    virtual void makeMenus(Unk_Ptr<Menu> a, Unk_Ptr<Menu> b);
    // Inline: their ARM copies are 0x02117ff0 and 0x02117ffc, in the class's own object (src/unk_ov003_02117fd0.cpp,
    // which defines UNK_OV003_02118444_INLINES).
    // REVISIT: the other units see them without their bodies, so that they make no copies of them.
#ifdef UNK_OV003_02118444_INLINES
    virtual const char* topScreenBackground() { return "FrontEnd/Screen/ShopTopScreenBG"; }
    virtual const char* bottomScreenBackground() { return "FrontEnd/Screen/GenericSixButtonBottomBG"; }
#else
    virtual const char* topScreenBackground();
    virtual const char* bottomScreenBackground();
#endif
    virtual void makeItems(FrontEndMenuItems* items, FrontEndMenuItemLayout* p);
    virtual const char* listTitle() { return "ShopMenuTitle"; }
    // Adds the item i of kind 0 (progression's tracks), 1 (the blocks of the current environment) or 2 (the skins)
    // to the items, with its price; the derived classes' vf25 call it for each.
    virtual void addShopItem(FrontEndMenuItems* items, u32 kind, s32 i);
};

#endif
