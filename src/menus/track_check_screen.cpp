// 0x020c4640..0x020c4f64 (.text), 0x020db5d8..0x020db5ec (.rodata), 0x020e3e18..0x020e3f18 (.data): one translation
// unit, all ARM code.
//
// TrackCheckScreen, one of the classes 0x02042b70 creates (src/core/state_machine_states.cpp, its index 0x6e), derived from
// MenuScreen (src/menus/menu_screen.h): its enter checks the track (the overlay-2 object at 0x0212e598) and, when
// something is missing, its vf26 shows one of the texts "Validate1StartPiece", ...; otherwise it goes on to index
// 0x56. The class's inline functions come first (D1, vf15, vf23, D0), then the others in the reverse of their order
// here.
//
// The file is named after 0x020c45f8, where the unit was thought to start: that function, the 0x48 bytes before D1,
// is the last one of the object before this (the editor's settings, src/menus/track_settings_screen.cpp):
// Ptr<ChoiceNode>'s destructor, emitted after that class's constructor.
// Names are placeholders except where the code shows what a thing is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "menus/menu_screen.h"
#include "state_machine.h"

#include <nitro/code32.h>

// ---- what the unit uses from elsewhere (dsd's names) ----

struct EditorUi {
    u8 unk_000[0x149];
    u8 trackValid;  // See src/overlay2/ov002_editor_ui.cpp. Was unk_149.
};

// The overlay-2 track object (src/race/race_state.cpp has more of it); only what this file reads.
// EVIDENCE: a partial view of RaceTrack (src/overlay2/ov002_track_editor.cpp). Was Unk_020c45f8_Track.
struct RaceTrackView {
    u8 unk_0000[4];
    u8 trackInfoLapCount;  // trackInfo.lapCount. See src/overlay2/ov002_track_editor.cpp. Was unk_0004.
    u8 unk_0005[0x2498 - 5];
    u8 checkpointCount;  // See src/overlay2/ov002_track_editor.cpp. Was unk_2498.
};
struct TrackPieceView;

extern "C" {
extern EditorUi* editorUi;
extern RaceTrackView* raceTrack;
void editorUiBlinkMeter(EditorUi* self, int frames);
void editorUiShowHelp(EditorUi* self, int help, int force);
TrackPieceView* raceTrackGetStart(RaceTrackView* self);
u32 raceTrackCountStarts(RaceTrackView* self);
s32 raceTrackCountFinishes(RaceTrackView* self);
BOOL trackPieceIsMultilap(TrackPieceView* self);
TextNode* makeTextByName(UiFactory* self, const char* name, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);
Ptr<MenuNode> toNodePtr(TextNode* text);
}

// The heights of the texts vf26 shows.
// EVIDENCE: the y of each text TrackCheckScreen's vf26 shows ("Validate1StartPiece", ..., index i). Was data_020db5d8.
extern "C" const fx32 trackCheckTextY[5] = {0x36000, 0x56000, 0x76000, 0x99000, 0xaa000};

// ---- the unit ----


// EVIDENCE: the editor's track check (state 0x6e): enter tests raceTrack for one start piece, a finish piece, a
//   multilap's start/finish and checkpoints, and either sets editorUi->trackValid and goes back to the editor (0x56) or
//   shows "Validate1StartPiece", "ValidateOnly1Start", "Validate1FinishPiece", "Validate1MultilapNoStartFinish" or
//   "ValidateCheckpoint" with the help "HelpValidateTitle" (editorUiShowHelp 19). Was Unk_020c4f0c.
//   R2's sessions: a valid track (20261217-135433 f4196, 20261217-135014 f11164): enter sets trackValid and
//   setNextState(0x56) at once (no menus made), and the editor's enter(0x6e) starts the full test run. After Clear All
//   (20261217-135014 f12922): no start piece (result 2), editorUiShowHelp(19), MenuScreen::enter; makeMenus shows
//   "Validate1StartPiece" (read "You must place 1 Start Point or 1 Multilap block"), updateScreen f12924..13013, A ->
//   onConfirmNoTarget (f13013) back to the editor.
struct TrackCheckScreen : MenuScreen {
    s32 result;  // EVIDENCE: what enter found (1: nothing missing; 2..6 pick "Validate1StartPiece".. in makeMenus). Was unk_B4.
    Ptr<TextNode> messages[3];  // EVIDENCE: the "Validate..." texts makeMenus adds. Was unk_B8.

    TrackCheckScreen();
    // NOTE: inline, in this order: their copies are the start of the object (D1, vf15, vf23, D0);
    // docs/2026-11-30_mwcc_compiler_behaviour.md, "Copies of a vtable's inline functions".
    virtual ~TrackCheckScreen() {}
    virtual void enter(int prevState);
    virtual void onConfirmNoTarget();
    virtual void makeItems(MenuItems* items, MenuItemLayout* layout_) {}
    virtual const char* topScreenCells() { return "Editor/cell/EditorTop"; }
    virtual void updateScreen(int frames);
    virtual void makeMenus(Ptr<Menu> titleMenu_, Ptr<Menu> itemMenu_);
    virtual void freeMenus(Ptr<Menu> titleMenu_, Ptr<Menu> itemMenu_);
};

TrackCheckScreen::TrackCheckScreen() : MenuScreen(0x6e), result(0) {}

void TrackCheckScreen::enter(int prevState) {
    result = 1;
    RaceTrackView* raceTrack_ = raceTrack;
    TrackPieceView* piece = raceTrackGetStart(raceTrack_);
    if (piece == 0) {
        result = 2;
    } else if (raceTrackCountStarts(raceTrack_) > 1) {
        result = 3;
    }
    if (result == 1) {
        if (trackPieceIsMultilap(piece)) {
            if (raceTrackCountFinishes(raceTrack_) != 1) {
                result = 5;
            }
            if (raceTrack_->checkpointCount == 1) {
                result = 6;
            }
            if (result == 1) {
                u8& trackInfoLapCount = raceTrack_->trackInfoLapCount;
                if (trackInfoLapCount <= 1) {
                    trackInfoLapCount = 2;
                }
            }
        } else {
            if (raceTrackCountFinishes(raceTrack_) == 0) {
                result = 4;
            }
            if (result == 1) {
                raceTrack_->trackInfoLapCount = 1;
            }
        }
    }
    if (result == 1) {
        editorUi->trackValid = 1;
        stateMachine->setNextState(0x56);
        return;
    }
    editorUiShowHelp(editorUi, 19, 0);
    MenuScreen::enter(prevState);
}

void TrackCheckScreen::updateScreen(int frames) {
    editorUiBlinkMeter(editorUi, frames);
    MenuScreen::updateScreen(frames);
}

void TrackCheckScreen::onConfirmNoTarget() {
    goTo(0x56, 2, 0, 0, 1);
}

void TrackCheckScreen::makeMenus(Ptr<Menu> titleMenu_, Ptr<Menu> itemMenu_) {
    // REVISIT: the font set's pointer is a field of a local struct (a one-element array does the same): as a plain
    // local, used in five blocks, it takes a register below the parameters' (r5), and the ROM has it above (r8).
    // What the original held it in is not known.
    struct {
        UiFactory* m;
    } s = {uiFactory};
    editorUi->trackValid = 0;
    u8 i = 0;
    if (result == 2) {
        messages[i] = makeTextByName(s.m, "Validate1StartPiece", 0x80000, trackCheckTextY[i], 1, 1, 0, 0xdc000);
        itemMenu_.ptr->addNode(toNodePtr(messages[i].ptr));
        i++;
    }
    if (result == 3) {
        messages[i] = makeTextByName(s.m, "ValidateOnly1Start", 0x80000, trackCheckTextY[i], 1, 1, 0, 0xdc000);
        itemMenu_.ptr->addNode(toNodePtr(messages[i].ptr));
        i++;
    }
    if (result == 4) {
        messages[i] = makeTextByName(s.m, "Validate1FinishPiece", 0x80000, trackCheckTextY[i], 1, 1, 0, 0xdc000);
        itemMenu_.ptr->addNode(toNodePtr(messages[i].ptr));
        i++;
    }
    if (result == 5) {
        messages[i] = makeTextByName(s.m, "Validate1MultilapNoStartFinish", 0x80000, trackCheckTextY[i], 1, 1, 0, 0xdc000);
        itemMenu_.ptr->addNode(toNodePtr(messages[i].ptr));
        i++;
    }
    if (result == 6) {
        messages[i] = makeTextByName(s.m, "ValidateCheckpoint", 0x80000, trackCheckTextY[i], 1, 1, 0, 0xdc000);
        itemMenu_.ptr->addNode(toNodePtr(messages[i].ptr));
        i++;
    }
    MenuScreen::makeMenus(titleMenu_, itemMenu_);
}

void TrackCheckScreen::freeMenus(Ptr<Menu> titleMenu_, Ptr<Menu> itemMenu_) {
    for (int i = 0; i < 3; i++) {
        messages[i] = (TextNode*)0;
    }
}

