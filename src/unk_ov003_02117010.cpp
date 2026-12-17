// Overlay 3, 0x02117010..0x02117794 (.text), 0x021218d0..0x021218d4 (.rodata), 0x0212514c..0x02125284 (.data): one
// translation unit, Thumb code but the copies of vf10 and vf11 (ARM).
//
// The hot seat's player count ("HotseatPlayersSelectMenuTitle"): HotSeatPlayersScreen (index 0x3a), derived from
// FrontEndScreen (src/unk_ov003_0211fbb0.h). Its vf8 makes a choice node (playerCountChoice: 2..8 players) and eight name
// buttons (nameButtons, ids 0x40..0x47, two columns) with the profile's eight player names, each cut until it fits;
// vf7 shows as many buttons as players. A name button opens the name entry (8) on that name (editedPlayer); vf3, coming
// back from it, writes the name entered to the profile. Key 1000 stores the count in the menu state (vf5) and goes
// on to 0x5b, or to the challenge screen 0x45 when the order is "select"; 1001 goes back to 0x39.
// The object starts with the copies of vf10 and vf11 (ARM), then its Thumb functions in the reverse of their order
// here.
// See docs/2026-12-10_object_ov003_02117010_notes.md. Names are placeholders except where the code shows what a thing
// is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "unk_0208a960.h"
#include "unk_02042600.h"
#include "unk_02042aa4.h"

#include <nitro/code32.h>
#include "unk_ov003_0211fbb0.h"
#include <nitro/codereset.h>

// ---- what the unit uses from elsewhere (dsd's names) ----

struct UiSpriteTable;
struct MenuState;
extern "C" {
extern UiSpriteTable* uiSpriteTable;
extern MenuState* menuState;

MenuNode* makeFittedTextByName(UiSpriteTable* self, const char* name);
MenuNode* makeAButton(UiSpriteTable* self, int kind);
MenuNode* makeBButton(UiSpriteTable* self, u32 kind);
// REVISIT: see src/unk_020c6010.cpp; 0x0208f868's real form is not known.
Unk_Ptr<MenuNode> toNodePtr(MenuNode* text);
void profileSetHotSeatName(Profile* self, u32 playerIndex, const char* name);
Unk_Ptr<Font> getFont(UiFactory* self, int fontIndex);
TextNode* makeText(UiFactory* self, const char* text, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);

// menuState's functions (overlay 3, ARM)
void menuStateSetPlayerCount(MenuState* self, s32 playerCount);
s32 menuStateGetTrack(MenuState* self);

// the name entry's (overlay 3, Thumb): the name entered, and the name to start from
const char* nameEntryScreenGetName();
void nameEntryScreenSetName(char* name);

// REVISIT: a non-virtual function of FrontEndScreen (its object, Thumb); its real form is not known.
void frontEndCyclePalette(FrontEndScreen* self);
}
// The counted pointer to the node from a choice node's (ARM, src/unk_020c2230.cpp).
Unk_Ptr<MenuNode> choiceNodePtr(ChoiceNode* choice);

// ---- the unit ----

// EVIDENCE: HotSeatPlayersScreen: screen 0x3a: top "Frontend/Screen/HotSeatTopBG", title
//   "HotseatPlayersSelectMenuTitle", "HotseatPlayersPrefix" (2..8 players) and the players' name buttons; back to
//   0x39 (HotSeatSetupScreen). Was Unk_ov003_02117748.
struct HotSeatPlayersScreen : FrontEndScreen {
    Unk_Ptr<ChoiceNode> playerCountChoice;  // how many players (0: two). EVIDENCE. Was unk_58.
    Unk_Ptr<MenuNode> nameButtons[8];  // the players' name buttons. EVIDENCE. Was unk_5C.
    u8 confirmed;  // confirmed (key 1000). EVIDENCE. Was unk_7C.
    s32 editedPlayer;  // the player whose name is being entered. EVIDENCE. Was unk_80.
    s32 lastPlayerCountChoice;  // playerCountChoice's choice to show again. EVIDENCE. Was unk_84.

    HotSeatPlayersScreen();
    virtual ~HotSeatPlayersScreen();
    virtual void enter(int prevState);
    virtual void leave(int nextState);
    virtual void updateScreen(int frames);
    virtual void makeMenus(Unk_Ptr<Menu> titleMenu_, Unk_Ptr<Menu> itemMenu_);
    virtual void freeMenus(Unk_Ptr<Menu> titleMenu_, Unk_Ptr<Menu> itemMenu_);
    virtual const char* topScreenBackground();
    virtual const char* bottomScreenBackground();
};

// the player count node's height
static const fx32 s_ys[1] = {FX32_CONST(16)};

// The player's profile.
static inline Profile* Unk_ov003_02117010_profile() {
    SaveTables* saveTables_ = saveTables;
    return (Profile*)saveTables_->tables[saveTables_->profile * 3].table;
}

// A player's name in the profile.
// REVISIT: the u32 index is what keeps vf8's loop from strength-reducing the address (the ROM multiplies by 11 in
// each pass); an accessor of the profile's class is a guess.
static inline char* Unk_ov003_02117010_name(Profile* self, u32 playerIndex) {
    return self->hotSeatNames[playerIndex];
}

HotSeatPlayersScreen::HotSeatPlayersScreen() : FrontEndScreen(0x3a), confirmed(0), editedPlayer(0), lastPlayerCountChoice(0) {}

HotSeatPlayersScreen::~HotSeatPlayersScreen() {}

void HotSeatPlayersScreen::enter(int prevState) {
    if (prevState == 8) {
        Profile* profile = Unk_ov003_02117010_profile();
        stateMachine->getState(8);
        profileSetHotSeatName(profile, editedPlayer, nameEntryScreenGetName());
    }
    FrontEndScreen::enter(prevState);
    playerCountChoice->setChoice(lastPlayerCountChoice);
}

void HotSeatPlayersScreen::leave(int nextState) {
    if (confirmed != 0) {
        MenuState* menuState_ = menuState;
        switch (playerCountChoice->choice) {
        case 0:
            menuStateSetPlayerCount(menuState_, 2);
            break;
        case 1:
            menuStateSetPlayerCount(menuState_, 3);
            break;
        case 2:
            menuStateSetPlayerCount(menuState_, 4);
            break;
        case 3:
            menuStateSetPlayerCount(menuState_, 5);
            break;
        case 4:
            menuStateSetPlayerCount(menuState_, 6);
            break;
        case 5:
            menuStateSetPlayerCount(menuState_, 7);
            break;
        case 6:
            menuStateSetPlayerCount(menuState_, 8);
            break;
        }
    }
    FrontEndScreen::leave(nextState);
}

void HotSeatPlayersScreen::updateScreen(int frames) {
    getTitleMenu().ptr->update();
    s32 key = getItemMenu().ptr->update();
    switch (key) {
    case 1000:
        confirmed = 1;
        if (menuStateGetTrack(menuState) == 2) {
            goTo(0x45, 0, 0, 0, 1);
        } else {
            goTo(0x5b, 2, 0, 0, 1);
        }
        break;
    case 1001:
        lastPlayerCountChoice = playerCountChoice->choice;
        confirmed = 0;
        goTo(0x39, 0, 0, 0, 1);
        break;
    }
    if (key >= 0x40 && key < 0x48) {
        Profile* profile = Unk_ov003_02117010_profile();
        stateMachine->getState(8);
        lastPlayerCountChoice = playerCountChoice->choice;
        editedPlayer = key - 0x40;
        nameEntryScreenSetName(Unk_ov003_02117010_name(profile, editedPlayer));
        goTo(8, 2, 0, 0, 1);
    }
    for (int i = 0; i < 8; i++) {
        // REVISIT: a signed compare in the ROM (bge); unk_A0 is u32 in the header.
        nameButtons[i]->setVisible(i < (s32)playerCountChoice->choice + 2);
    }
    frontEndCyclePalette(this);
}

void HotSeatPlayersScreen::makeMenus(Unk_Ptr<Menu> titleMenu_, Unk_Ptr<Menu> itemMenu_) {
    UiFactory* fonts = uiFactory;
    Unk_Ptr<MenuNode> title = makeFittedTextByName(uiSpriteTable, "HotseatPlayersSelectMenuTitle");
    titleMenu_.ptr->addNode(toNodePtr(title.get()));
    playerCountChoice = new ChoiceNode(FX32_CONST(128), s_ys[0], FX32_CONST(240), 0x10, 7, 0, FX32_CONST(128));
    playerCountChoice->setLabelByName("HotseatPlayersPrefix");
    playerCountChoice->addChoiceByName("HotseatPlayers_2");
    playerCountChoice->addChoiceByName("HotseatPlayers_3");
    playerCountChoice->addChoiceByName("HotseatPlayers_4");
    playerCountChoice->addChoiceByName("HotseatPlayers_5");
    playerCountChoice->addChoiceByName("HotseatPlayers_6");
    playerCountChoice->addChoiceByName("HotseatPlayers_7");
    playerCountChoice->addChoiceByName("HotseatPlayers_8");
    itemMenu_.ptr->addNode(choiceNodePtr(playerCountChoice.ptr));
    Profile* profile = Unk_ov003_02117010_profile();
    for (int i = 0; i < 8; i++) {
        char name[64];
        copyString(name, Unk_ov003_02117010_name(profile, i));
        u32 len = stringLength(name);
        char* end = name + len;
        while (getTextWidth(getFont(uiFactory, 0).ptr, name) > FX32_CONST(124)) {
            if (len == 1) {
                break;
            }
            end--;
            len--;
            *end = 0;
        }
        Unk_Ptr<TextNode> text = makeText(fonts, name, 0, FX32_CONST(16), 0, 1, 0, FX32_CONST(252));
        nameButtons[i] = new MenuNode((i & 1) ? FX32_CONST(192) : FX32_CONST(64), FX32_CONST(26) * (i >> 1) + FX32_CONST(48),
                                     FX32_CONST(128), FX32_CONST(16), i + 0x40);
        nameButtons[i]->addChild(toNodePtr(text.get()));
        nameButtons[i]->setVisible(0);
        nameButtons[i]->unk_50 = 0;
        itemMenu_.ptr->addNode(nameButtons[i]);
    }
    itemMenu_.ptr->addNode(makeAButton(uiSpriteTable, 23));
    itemMenu_.ptr->addNode(makeBButton(uiSpriteTable, 25));
}

void HotSeatPlayersScreen::freeMenus(Unk_Ptr<Menu> titleMenu_, Unk_Ptr<Menu> itemMenu_) {
    for (int i = 0; i < 8; i++) {
        nameButtons[i] = (MenuNode*)0;
    }
    playerCountChoice = (ChoiceNode*)0;
}

#include <nitro/code32.h>

inline const char* HotSeatPlayersScreen::bottomScreenBackground() {
    return "Frontend/Screen/GenericBlankButtonBG";
}

inline const char* HotSeatPlayersScreen::topScreenBackground() {
    return "Frontend/Screen/HotSeatTopBG";
}

#include <nitro/codereset.h>
