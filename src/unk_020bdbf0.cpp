// 0x020bdbf0..0x020c2054 (.text), 0x020e3500..0x020e3b78 (.data), 0x020db5ac..0x020db5bc (.rodata), 0x020ffd30..0x020ffd50
// (.bss), __sinit 0x020d4200: one translation
// unit, Thumb code but the base's destructor and three classes' inline virtuals (ARM).
//
// The race result screens: eight classes 0x02042b70 creates (indexes 0x2b..0x32), derived from one abstract base
// (RaceResultScreen, named for its vtable; its constructor is inlined into theirs), itself derived from MenuScreen
// (src/unk_020bb914.h). See docs/2026-12-07_object_020bdbf0_notes.md.
// Names are placeholders except where the code shows what a thing is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "unk_020065f0.h"
#include "unk_0203ff90.h"
#include "unk_0209f3d8.h"
#include "unk_0208a344.h"
#include "unk_020ffbe0.h"
#include "unk_020bb914.h"
#include "unk_020f35d0.h"
#include "unk_020f35ec.h"
#include "unk_02042600.h"
#include "unk_02042aa4.h"
#include "unk_020ffc58.h"
#include "unk_027e0bb4.h"
#include "unk_ov002_0212e5c0.h"
#include "unk_020b7f00.h"

#include <algorithm>
#include <vector>

// ---- what the unit uses from elsewhere (dsd's names) ----

// EVIDENCE: a view of RaceState (raceTrack->state; slot 4 is GameState::update). Was Unk_ov002_0212e598_58.
struct RaceStateView {
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void update(int arg);  // See src/unk_02042750.h (GameState::update). Was vf4.
};

struct RaceTrack {
    u8 unk_0000[4];
    TrackInfo trackInfo;  // See src/unk_ov002_021134b8.cpp. Was unk_0004.
    RaceStateView* state;  // See src/unk_ov002_021134b8.cpp. Was unk_0058.
    u8 unk_005C[0x24a4 - 0x5c];
    s32 replayMode;  // See src/unk_ov002_021134b8.cpp. Was unk_24A4.
};

struct CarAudio {
    u8 unk_00[0x318];
    CarAudio();
};

struct CarRumble {
    u8 unk_00[0x48];
    CarRumble();
};

// src/unk_0209d598.cpp.
struct RecordingManager {
    u8 unk_00[0x14];
    Unk_Ptr<CarRecording> lastRecording;

    void stopRecording(BOOL keep, BOOL b);
    void startRecording();
};

// The object of index 0x56 (one of the classes 0x02042b70 creates); only the byte set here is known.
// EVIDENCE: a view of TrackEditor (index 0x56; endTestDrive at 0xe6). Was Unk_020bdbf0_56.
struct TrackEditorView {
    u8 unk_00[0xe6];
    u8 endTestDrive;  // See src/unk_020986dc.cpp. Was unk_E6.
};

// What a save record's object (saveTables's) keeps at 0x38: names of 11 characters.
// EVIDENCE: a view of Profile (hotSeatNames at 0x38). Was Unk_020bdbf0_Names.
struct ProfileView {
    u8 unk_00[0x38];
    char hotSeatNames[1][11];  // See src/unk_02042600.h (Profile). Was unk_38.
};

// What cameraManager points to (overlay 2's); 0x0211dc34 gives one of its parts.
// EVIDENCE: a view of CameraController (cameraManagerGetCamera's result; its slot reset 6, the rest left as slot
//   numbers). Was Unk_027e0bac_Part.
struct CameraControllerView {
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void reset();
};

struct CameraManager {
    u8 unk_00[0x28];
    s32 fovKick;  // See src/unk_ov002_0211d9b0.cpp (CameraManager). Was unk_28.
    u8 fovKickRising;  // See src/unk_ov002_0211d9b0.cpp (CameraManager). Was unk_2C.
};

extern "C" {
extern RaceTrack* raceTrack;
extern UiFactory* uiFactory;
extern CameraManager* cameraManager;

u32 isPlatformModeOpen(Progression* self);
void playerManagerStartAll(PlayerManager* self);
CameraControllerView* cameraManagerGetCamera(CameraManager* self, int kind);

void updateRace(RaceTrack* self, int frames);

MenuNode* makeEntryNode(UiFactory* self, u32 kind, const Unk_Vec2& pos);
u32 getCopperReward(Progression* self, s32 mode, s32 difficulty, s32 challenge, s32 environment, u32 medal, u32 players);
void getPuzzleMedalTargets(Progression* self, s32* gold, s32* silver, s32* bronze, s32 mode, s32 difficulty, s32 challenge);
void getPlatformMedalTargets(Progression* self, u32* gold, u32* silver, u32* bronze, s32 mode, s32 difficulty, s32 challenge);

Unk_Ptr<Font> getFont(UiFactory* self, int fontIndex);
TextNode* makeText(UiFactory* self, const char* text, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);
TextNode* makeTextByName(UiFactory* self, const char* name, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);
// REVISIT: as in src/unk_020c6010.cpp (src/unk_0208a960.h, Unk_ptrFrom); its real form is not known.
Unk_Ptr<MenuNode> toNodePtr(MenuNode* text);
extern RecordingManager* recordingManager;
extern u8 recordingEnabled;
extern CarAudio* carAudio;
extern CarRumble* carRumble;

void carRumbleDisable(CarRumble* self);
void carAudioReset(CarAudio* self);
void raceHudSetMenuOpen(RaceHud* race, int open, int hideNow, int showTop);

BOOL isLocked(Progression* self, s32 mode, s32 difficulty, s32 challenge, s32 environment);
BOOL raceSetupHasShuffledTrackLeft(RaceSetup* self);
void raceSetupSetRace(RaceSetup* self, s32 mode, s32 trackNumber, s32 difficulty, s32 environment, s32 timeOfDay);
void raceTrackReleaseNearPieces(RaceTrack* self);
void raceTrackSetFollowedPlayer(RaceTrack* self, s32 followedPlayer);
void raceTrackResetWithHud(RaceTrack* self);
void raceTrackRestart(RaceTrack* self, int toStart);
}

// The HUD (src/unk_020c6010.cpp); only what this file calls.
struct NetworkPanel {
    s32 getBestTime(int player);
};

static inline NetworkPanel* Unk_020bdbf0_hud(RaceHud* hud) {
    return (NetworkPanel*)((u8*)hud + 0x4ec);
}

// 20 bytes: a player's place in a network race (0x020c04d0 sorts them by time).
// EVIDENCE: getNetworkMedal and the network results sort one per player by best time (or by points) to give medals
//   and the order of the results. Was Unk_020bdbf0_Rank.
struct NetworkRaceRank {
    s32 points;  // EVIDENCE: NetworkGame::points of the player; the order when byTime is 0 (most first). Was unk_00.
    s32 medal;  // EVIDENCE: 3 - place (0 when out of time), getNetworkMedal's result. Was unk_04.
    s32 player;  // EVIDENCE: the player index. Was unk_08.
    s32 time;  // EVIDENCE: the player's best time (0x7fffffff for none). Was unk_0C.
    u8 byTime;  // EVIDENCE: sort by time (1) or by points (0). Was unk_10.

    NetworkRaceRank() : points(0), medal(0), player(0), time(0), byTime(1) {}
    bool operator<(const NetworkRaceRank& o) const {
        if (byTime) {
            return time < o.time;
        }
        return points > o.points;
    }
};

// A counter of overlay 2's (84 bytes; as in src/unk_020c6010.cpp).
struct HudTimer {
    u8 unk_00[0x54];

    HudTimer();
    ~HudTimer();
    void setTime(s32 seconds);
    void setDashes(int dashes_);
    void setShown(u8 show);
    void removeSprites();
    void createSprites(const Unk_Vec2& pos, int screen, int unused, u8 dashes_, int resetTime_, u8 smallFont);
};

// ---- the unit ----

// Places on the result screens, built by the file's __sinit (0x020d4200) in this order.
// EVIDENCE: where RaceResultScreen::addMedalIcon puts the medal's sprite (x plus the row's). Was data_020ffd48.
static Unk_Vec2 resultMedalIconPos(0xbe000, 0x43000);
// EVIDENCE: where RaceResultScreen puts the time's sprite 139 (modes 1, 3, 7; x plus the row's). Was data_020ffd40.
static Unk_Vec2 resultTimeIconPos(0x4b000, 0x45000);
// EVIDENCE: where RaceResultScreen::addTrackTargets starts the gold/silver/bronze icons (133..135). Was data_020ffd30.
static Unk_Vec2 resultTargetsIconPos(0x9b000, 0x1d000);
// REVISIT: unused; only here so mwcc's size sort gives the ROM's .bss order (30, 38, 40, 48). Any 12- or 16-byte item
// here does it (a stand-in for something the original file had).
static u8 s_pad_020bdbf0[12];
// EVIDENCE: where RaceResultScreen::addTrackTargets starts the target times or retries. Was data_020ffd38.
static Unk_Vec2 resultTargetsTextPos(0xb4000, 0x1a000);

#include <nitro/code32.h>

// EVIDENCE: the base of the race result screens: makeMenus adds "RaceResultsTitle", the medal, the coppers won
//   ("%uc"), the time and the unlock texts ("UnlockChallenges", "AuthorMedalAwarded"); slot 15 is pure. Was
//   Unk_020e38c0 (named for its vtable).
struct RaceResultScreen : MenuScreen {
    u8 freshResult;     // EVIDENCE: set by the constructor; addResult then reads the race's results and saves them.
                        //   leave clears it when a replay was chosen (the screen comes back after it). Was unk_B4.
    u8 replayChosen;    // EVIDENCE: set by the derived leave for "ViewReplayButton". Was unk_B5.
    s32 replayGhost;    // EVIDENCE: the ghost the replay shows (startReplay, the derived leave). Was unk_B8.
    // Three times: the race time (modes 1, 3, 7) or, in mode 6, the track's three medal times (addTrackTargets).
    HudTimer timeOrGoldTimer;  // EVIDENCE: shows raceTime (modes 1, 3, 7), or in mode 6 the track's goldTime (addTrackTargets). Was unk_BC.
    HudTimer silverTimer;  // EVIDENCE: mode 6: the track's silverTime (addTrackTargets). Was unk_110.
    HudTimer bronzeTimer;  // EVIDENCE: mode 6: the track's bronzeTime (addTrackTargets). Was unk_164.
    s32 raceTime;       // the race time. EVIDENCE: raceHud->raceTime when the screen opened. Was unk_1B8.
    u32 retries;        // EVIDENCE: raceHud's retriesPanel number ("Retries"), the platform score. Was unk_1BC.
    u32 unlockedBefore; // the open entries (getUnlockedBits) before the race. EVIDENCE: compared after saving to
                        //   find the newly unlocked entry for "UnlockChallenges". Was unk_1C0.

    RaceResultScreen(u32 index_) : MenuScreen(index_), freshResult(1), replayGhost(-1) {}
    // EVIDENCE (the helpers, by the texts and records they use): addWinnerText "HotSeatDraw" / "HotSeatWinner";
    //   startReplay starts replayGhost's recording again (recordingManager, playerManagerStartAll) and follows it;
    //   saveRecord saves the race time / retries into the profile's records (addPlayTime, recordRaceTime ...) and
    //   sets saveOnLeave on a new best; getUnlockedBits: a bit per entry isLocked says is open; addUnlockText
    //   "UnlockChallenges" with "Difficulty*" and "UnlockRaces" / "PuzzleMode" / "PlatformMode"; getNetworkMedal
    //   ranks the players by their times (3 for the first); getPuzzleMedal / getPlatformMedal / getRaceMedal
    //   compare raceTime (or retries) with getPuzzleMedalTargets / getPlatformMedalTargets / the ghosts' times (4 =
    //   the author's); getMedal picks one by game mode; saveMedal stores medal bits (awardMedal);
    //   addCoppersText "%uc"; addMedalIcon icons 142..146; addTrackTargets the editor track's three targets
    //   (unk_44/48/4C or unk_50/51/52); addResult all of it. Were func_020bff34, func_020c0020, func_020c011c,
    //   func_020c0260, func_020c02f0, func_020c04d0, func_020c0604, func_020c0664, func_020c06c4, func_020c089c,
    //   func_020c0914, func_020c09fc, func_020c0a94, func_020c0b24, func_020c0ec4.
    void addWinnerText(Unk_Ptr<Menu> menu, BOOL draw, const char* name);
    void startReplay();
    void saveRecord();
    u32 getUnlockedBits();
    void addUnlockText(Unk_Ptr<Menu> menu, s32 before, s32 after);
    s32 getNetworkMedal(s32 player);
    s32 getPuzzleMedal();
    s32 getPlatformMedal();
    s32 getRaceMedal();
    s32 getMedal();
    void saveMedal(u32 medal);
    void addCoppersText(Unk_Ptr<Menu> menu, u32 coppers, fx32* cursorX);
    void addMedalIcon(Unk_Ptr<Menu> menu, u32 medal, fx32* cursorX);
    void addTrackTargets(Unk_Ptr<Menu> menu);
    void addResult(Unk_Ptr<Menu> menu);
    virtual ~RaceResultScreen() {}
    virtual void enter(int prevState);
    virtual void leave(int nextState);
    virtual void updateScreen(int frames);
    virtual void makeMenus(Unk_Ptr<Menu> titleMenu_, Unk_Ptr<Menu> itemMenu_);
};

// EVIDENCE: the race mode's (1) results: "RetryButton", "NextRaceButton" (the next open race of progression table
//   1), "ChangeTrackButton", "ViewReplayButton", "MainMenuButton"; index 0x2b. Was Unk_020bfee4.
struct RaceModeResultScreen : RaceResultScreen {
    RaceModeResultScreen();
    virtual void leave(int nextState);
    virtual void makeItems(MenuItems* items, MenuItemLayout* layout_);
};

// EVIDENCE: the puzzle mode's results: "NextPuzzleButton", "ModifyPuzzleButton" (back to TrackEditor, 0x56);
//   index 0x2c. Was Unk_020bfb78.
struct PuzzleResultScreen : RaceResultScreen {
    PuzzleResultScreen();
    virtual void leave(int nextState);
    virtual void makeItems(MenuItems* items, MenuItemLayout* layout_);
    virtual const char* topScreenCells() { return "HUD/cell/HUD_UI_palette"; }
};

// EVIDENCE: the platform mode's results: "NextPlatformButton" (the next open entry of table 8); index 0x2e.
//   Was Unk_020bf780.
struct PlatformResultScreen : RaceResultScreen {
    PlatformResultScreen();
    virtual void leave(int nextState);
    virtual void makeItems(MenuItems* items, MenuItemLayout* layout_);
};

// EVIDENCE: the quick race's results: "NextRaceButton" leads to QuickRaceDoneScreen ("QuickRaceDoneTitle", 0x52)
//   unless raceSetupHasShuffledTrackLeft (another track to come?); index 0x2f.
//   Was Unk_020bf4a0.
struct QuickRaceResultScreen : RaceResultScreen {
    QuickRaceResultScreen();
    virtual void leave(int nextState);
    virtual void makeItems(MenuItems* items, MenuItemLayout* layout_);
};

// EVIDENCE: the end of EditorTestDrive's run: its update goes here (0x2d) when finished in TrackEditor (0x56); no
//   items, confirming goes back to 0x56. EditorTestDrive is the free editor's test drive (a puzzle's,
//   PuzzleTestDrive, goes to PuzzleResultScreen 0x2c). Was Unk_020bf804, then PuzzleTestResultScreen.
//   R2's sessions, the free editor's full test runs: finish f12152 / f5184 (EditorTestDrive::onFinishLine), this
//   screen's makeItems/bottomScreenBackground f12253 / f5285, A (onConfirmNoItem) f12485 / f5517, back to the editor
//   (20261217-135014 / 20261217-135433).
struct EditorTestResultScreen : RaceResultScreen {
    EditorTestResultScreen();
    virtual void onConfirmNoItem();
    virtual void makeItems(MenuItems* items, MenuItemLayout* layout_);
    virtual const char* bottomScreenBackground() { return 0; }
    virtual const char* bottomScreenPalette() { return 0; }
};

// EVIDENCE: the hot seat results: "HotSeatWinner" / "HotSeatDraw" (HotSeatRace's winner), "HotSeatNext",
//   "HotSeatRevenge", "HotSeatMain"; index 0x30. Was Unk_020bf250.
struct HotSeatResultScreen : RaceResultScreen {
    HotSeatResultScreen();
    virtual BOOL onItemChosen(u32 itemIndex);
    virtual void makeItems(MenuItems* items, MenuItemLayout* layout_);
    virtual void makeMenus(Unk_Ptr<Menu> titleMenu_, Unk_Ptr<Menu> itemMenu_);
};

// EVIDENCE: a network race's next step: the host gets "NextRaceButton" (or the end, 152) and "MainMenuButton",
//   the other players "NetClientResult"; the winner's text; index 0x32 (NetworkRaceResultScreen goes here).
//   Sessions: onItemChosen only on the host (20261217-180351 f34201..43900 Next Race, f49945 Main Menu; the other
//   console showed "Please wait for the host." and followed the host's flags, setupPlayerCars from updateScreen
//   at -180352 f19497). Was Unk_020bef3c.
struct NetworkNextRaceScreen : RaceResultScreen {
    Unk_Ptr<TextNode> clientText;  // EVIDENCE: the "NetClientResult" text. Was unk_1C4.

    NetworkNextRaceScreen();
    virtual void update(int frames);
    virtual BOOL onItemChosen(u32 itemIndex);
    virtual void makeItems(MenuItems* items, MenuItemLayout* layout_);
    virtual void updateScreen(int frames);
    virtual void makeMenus(Unk_Ptr<Menu> titleMenu_, Unk_Ptr<Menu> itemMenu_);
    virtual void freeMenus(Unk_Ptr<Menu> titleMenu_, Unk_Ptr<Menu> itemMenu_);
};

// EVIDENCE: a network race's results: the players' names, times and points ("PointsResult", 0/4/6/10 by place)
//   on "singlemulticardendofracebottombg"; index 0x31. Sessions 20261217-180351 f34193 (after each Time Attack
//   race), -181510 f79288 (Rounds: networkGame->points[1] = 10, "MELONDS wins!"). Was Unk_020be9b8.
struct NetworkRaceResultScreen : RaceResultScreen {
    Unk_Ptr<TextNode> pointsTexts[4];  // EVIDENCE: "PointsResult" per place. Was unk_1C4.
    Unk_Ptr<TextNode> nameTexts[4];    // EVIDENCE: the players' names per place. Was unk_1D4.
    HudTimer times[4];                     // EVIDENCE: the players' times per place. Was unk_1E4.

    NetworkRaceResultScreen();
    // EVIDENCE: in a points game (settings.mode == 0) goes to NetworkNextRaceScreen (50) when a player has
    //   limit * 10 points, else waits for the next race; in the other games always to 50. Session 20261217-181510
    //   f82109: the win (10 of 10 points) led to clearPoints on both consoles. Was func_020be184.
    void checkMatchWon();
    virtual void update(int frames);
    virtual void onConfirmNoItem();
    virtual void makeItems(MenuItems* items, MenuItemLayout* layout_);
    virtual const char* bottomScreenBackground() { return "hud/screen/singlemulticardendofracebottombg"; }
    virtual const char* bottomScreenPalette() { return "hud/screen/hud_palette8bit"; }
    virtual void updateScreen(int frames);
    virtual void makeMenus(Unk_Ptr<Menu> titleMenu_, Unk_Ptr<Menu> itemMenu_);
    virtual void freeMenus(Unk_Ptr<Menu> titleMenu_, Unk_Ptr<Menu> itemMenu_);
};

#include <nitro/codereset.h>

// Whether a later entry of the table `mode` (of the progression tables, src/unk_020bc444.cpp) than challenge is still open
// for `kind` (5 and 6 have none); challenge is left at it.
static inline BOOL Unk_020bdbf0_nextIn(Progression* progression_, s32 mode, s32 kind, u32& challenge) {
    if (kind != 5 && kind != 6) {
        for (challenge++; challenge < 3; challenge++) {
            if (!isLocked(progression_, mode, kind, challenge, 0)) {
                return TRUE;
            }
        }
        return FALSE;
    }
    return FALSE;
}

static inline BOOL Unk_020bdbf0_nextRace(Progression* progression_, RaceSetup* setup, s32 kind, u32& challenge) {
    if (kind != 6) {
        for (challenge++; challenge < 5; challenge++) {
            if (!isLocked(progression_, 1, kind, challenge, setup->environment)) {
                return TRUE;
            }
        }
        return FALSE;
    }
    return FALSE;
}

static inline const char* Unk_020bdbf0_text(const char* name) {
    TextTable* textTable_ = textTable;
    return textTableGetText(textTable_, textTableFindId(textTable_, name));
}

// The next player of a hot seat game (networkGame's tracks, trackIndex).
static inline void Unk_020bdbf0_nextPlayer(NetworkGame* self) {
    s32 n = self->trackIndex + 1;
    if (n >= 5) {
        n = 0;
    }
    if (raceSetup->difficulty == 6) {
        audioManager->fullUnload = 1;
    }
    self->trackIndex = n;
    raceSetup->trackNumber = self->tracks[n];
    self->setupPlayerCars();
}

static inline void Unk_020bdbf0_wait(MenuScreen* self, NetworkGame* game) {
    if (game->downloadPlay != 0) {
        audioManager->fullUnload = 1;
        self->goTo(61, 2, 1, 0, 1);
    } else {
        s32 nextScreen = 39;
        if (raceSetup->difficulty == 6) {
            nextScreen = 62;
            audioManager->fullUnload = 1;
        }
        self->goTo(nextScreen, 2, 1, 1, 1);
    }
}

static inline void Unk_020bdbf0_end(MenuScreen* self) {
    if (!networkLink->isConnected()) {
        audioManager->fullUnload = 1;
        NetworkGame* networkGame_ = networkGame;
        networkGame_->unk_B3 = 0;
        networkGame_->downloadPlay = 0;
        networkGame_->inNetworkGame = 0;
        self->goTo(60, 2, 1, 2, 1);
    }
}

// ---- the base ----

// REVISIT: no auto-inlining here: the ROM calls the base's helpers even where they have one caller (0x020c0604,
// 0x020c0914, 0x020c0b24, ...), as in src/unk_0205c348.cpp; the pragma stands for whatever the original had.
#pragma auto_inline off

void RaceResultScreen::enter(int prevState) {
    if (carRumble == 0) {
        carRumble = new CarRumble();
    }
    carRumbleDisable(carRumble);
    raceHudSetMenuOpen(raceHud, 1, 0, 1);
    MenuScreen::enter(prevState);
    replayChosen = 0;
}

void RaceResultScreen::leave(int nextState) {
    timeOrGoldTimer.setShown(0);
    timeOrGoldTimer.removeSprites();
    silverTimer.setShown(0);
    silverTimer.removeSprites();
    bronzeTimer.setShown(0);
    bronzeTimer.removeSprites();
    if (replayChosen != 0) {
        freshResult = 0;
    } else {
        freshResult = 1;
    }
    if (nextState != 82) {
        if (carAudio == 0) {
            carAudio = new CarAudio();
        }
        carAudioReset(carAudio);
    }
    raceHudSetMenuOpen(raceHud, 0, 1, 1);
    MenuScreen::leave(nextState);
}

void RaceResultScreen::updateScreen(int frames) {
    raceTrack->state->update(frames);
    MenuScreen::updateScreen(frames);
}
void RaceResultScreen::makeMenus(Unk_Ptr<Menu> titleMenu_, Unk_Ptr<Menu> itemMenu_) {
    MenuScreen::makeMenus(titleMenu_, itemMenu_);
    BOOL single = raceSetup->mode == 6;
    Unk_Ptr<Menu> to = single ? itemMenu_ : titleMenu_;
    if (!single) {
        s32 w = getTextWidth(getFont(uiFactory, 3).ptr, Unk_020bdbf0_text("RaceResultsTitle"));
        to.ptr->addNode(makeTextByName(uiFactory, "RaceResultsTitle", 0xf7000, 0x28000, w < 0xf8000 ? 3 : 2, 2,
                                            0, 0xfc000));
    }
    addResult(to);
    startReplay();
}

void RaceResultScreen::addResult(Unk_Ptr<Menu> menu) {
    RaceSetup* setup = raceSetup;
    UiFactory* factory = uiFactory;
    if (freshResult) {
        unlockedBefore = getUnlockedBits();
        retries = ((RetriesPanel*)raceHud->unk_264)->getRetries();
        raceTime = raceHud->raceTime;
    }
    s32 medal = getMedal();
    RaceSetup* raceSetup_ = raceSetup;
    u32 points = getCopperReward(progression, raceSetup_->mode, raceSetup_->difficulty, raceSetup_->trackNumber, raceSetup_->environment, medal,
                               playerManager->players.size());
    if (raceSetup_->mode != 2) {
        if (medal == 1) {
            points >>= 2;
        } else if (medal == 2) {
            points >>= 1;
        } else if (medal == 0) {
            points = 0;
        }
    }
    fx32 x = 0;
    addCoppersText(menu, points, &x);
    addMedalIcon(menu, medal, &x);
    if (freshResult) {
        saveMedal(medal);
        if (points != 0 && index != 50) {
            ProfileProgress* rec = (ProfileProgress*)saveTables->tables[saveTables->profile * 3 + 2].table;
            rec->addCoppers(points, raceSetup->mode);
        }
        saveRecord();
    }
    u32 bits = getUnlockedBits();
    if (bits != unlockedBefore) {
        addUnlockText(menu, unlockedBefore, bits);
    } else if (medal == 4) {
        menu.ptr->addNode(makeTextByName(uiFactory, "AuthorMedalAwarded", 0xf7000, 0x50000, 0, 2, 0, 0xfc000));
    }
    s32 mode = setup->mode;
    switch (mode) {
    case 1:
    case 3:
    case 7: {
        Unk_Vec2 pos(resultTimeIconPos.x + x, resultTimeIconPos.y);
        Unk_Vec2 at(x + 0x64000, 0x40000);
        menu.ptr->addNode(makeEntryNode(factory, 139, pos));
        timeOrGoldTimer.createSprites(at, mode == 7 ? 1 : 0, 17, 0, 0, 1);
        timeOrGoldTimer.setTime(raceTime);
        timeOrGoldTimer.setShown(1);
        break;
    }
    case 8: {
        char buf[4];
        formatString(buf, sizeof(buf), "%d", retries);
        menu.ptr->addNode(makeText(factory, buf, x + 0xa0000, 0x40000, 1, 2, 0, 0xfc000));
        break;
    }
    case 6:
        addTrackTargets(menu);
        break;
    }
}

void RaceResultScreen::addTrackTargets(Unk_Ptr<Menu> menu) {
    Unk_Vec2 text = resultTargetsTextPos;
    Unk_Vec2 icon = resultTargetsIconPos;
    TrackInfo* trackInfo = &raceTrack->trackInfo;
    UiFactory* uiFactory_ = uiFactory;
    if (trackInfo->isPlatform == 1) {
        text.x += 0x28000;
        icon.x += 0x28000;
        char buf[10];
        formatString(buf, sizeof(buf), "%u", trackInfo->goldRetries);
        menu.ptr->addNode(makeText(uiFactory_, buf, text.x, text.y, 1, 0, 0, 0xfc000));
        menu.ptr->addNode(makeEntryNode(uiFactory_, 135, icon));
        text.y += 0x14000;
        icon.y += 0x14000;
        formatString(buf, sizeof(buf), "%u", trackInfo->silverRetries);
        menu.ptr->addNode(makeText(uiFactory_, buf, text.x, text.y, 1, 0, 0, 0xfc000));
        menu.ptr->addNode(makeEntryNode(uiFactory_, 134, icon));
        text.y += 0x14000;
        icon.y += 0x14000;
        formatString(buf, sizeof(buf), "%u", trackInfo->bronzeRetries);
        menu.ptr->addNode(makeText(uiFactory_, buf, text.x, text.y, 1, 0, 0, 0xfc000));
        menu.ptr->addNode(makeEntryNode(uiFactory_, 133, icon));
    } else {
        timeOrGoldTimer.createSprites(text, 0, 17, 0, 0, 1);
        timeOrGoldTimer.setTime(trackInfo->goldTime);
        timeOrGoldTimer.setShown(1);
        menu.ptr->addNode(makeEntryNode(uiFactory_, 135, icon));
        text.y += 0x14000;
        icon.y += 0x14000;
        silverTimer.createSprites(text, 0, 17, 0, 0, 1);
        silverTimer.setTime(trackInfo->silverTime);
        silverTimer.setShown(1);
        menu.ptr->addNode(makeEntryNode(uiFactory_, 134, icon));
        text.y += 0x14000;
        icon.y += 0x14000;
        bronzeTimer.createSprites(text, 0, 17, 0, 0, 1);
        bronzeTimer.setTime(trackInfo->bronzeTime);
        bronzeTimer.setShown(1);
        menu.ptr->addNode(makeEntryNode(uiFactory_, 133, icon));
    }
}

void RaceResultScreen::addMedalIcon(Unk_Ptr<Menu> menu, u32 medal, fx32* cursorX) {
    if (medal == 0) {
        *cursorX += 0x28000;
        return;
    }
    u32 kind;
    if (medal == 1) {
        kind = 142;
    } else if (medal == 2) {
        kind = 143;
    } else if (medal == 3) {
        kind = 144;
    } else if (medal == 4) {
        kind = 146;
    }
    Unk_Vec2 pos(resultMedalIconPos.x + *cursorX, resultMedalIconPos.y);
    menu.ptr->addNode(makeEntryNode(uiFactory, kind, pos));
}

void RaceResultScreen::addCoppersText(Unk_Ptr<Menu> menu, u32 coppers, fx32* cursorX) {
    if (coppers == 0) {
        *cursorX += 0x28000;
        return;
    }
    char buf[7];
    formatString(buf, sizeof(buf), "%uc", coppers);
    menu.ptr->addNode(makeText(uiFactory, buf, *cursorX + 0xf7000, 0x40000, 1, 2, 0, 0xfc000));
}

void RaceResultScreen::saveMedal(u32 medal) {
    if (medal == 0 || medal > 4 || index == 50) {
        return;
    }
    ProfileProgress* rec = (ProfileProgress*)saveTables->tables[saveTables->profile * 3 + 2].table;
    RaceSetup* raceSetup_ = raceSetup;
    if (raceSetup_->difficulty == 6) {
        return;
    }
    u8 bits = rec->getMedals(raceSetup_->mode, raceSetup_->environment, raceSetup_->difficulty, raceSetup_->trackNumber);
    if (bits & 1) {
        return;
    }
    if (medal == 4) {
        rec->awardMedal(3, raceSetup_->mode, raceSetup_->environment, raceSetup_->difficulty, raceSetup_->trackNumber);
    }
    if (bits & 2) {
        return;
    }
    if (medal >= 3) {
        rec->awardMedal(0, raceSetup_->mode, raceSetup_->environment, raceSetup_->difficulty, raceSetup_->trackNumber);
    }
    if (bits & 4) {
        return;
    }
    if (medal >= 2) {
        rec->awardMedal(1, raceSetup_->mode, raceSetup_->environment, raceSetup_->difficulty, raceSetup_->trackNumber);
    }
    if (bits & 8) {
        return;
    }
    if (medal >= 1) {
        rec->awardMedal(2, raceSetup_->mode, raceSetup_->environment, raceSetup_->difficulty, raceSetup_->trackNumber);
    }
}

s32 RaceResultScreen::getMedal() {
    switch (raceSetup->mode) {
    case 6:
        return 0;
    case 7:
        return getPuzzleMedal();
    case 1:
        return getRaceMedal();
    case 3:
        return getRaceMedal();
    case 2:
        return getNetworkMedal(playerManager->localPlayerIndex);
    case 8:
        return getPlatformMedal();
    case 4:
    case 5:
        return 0;
    default:
        return getRaceMedal();
    }
}

// The record is copied member by member into the stack (it has a constructor) and only the copies of bytes 0..3
// are dropped: the scalar members before the enum at 4 (src/unk_02042600.h).
s32 RaceResultScreen::getRaceMedal() {
    s32 author;
    s32 gold;
    s32 silver;
    s32 bronze;
    PlayerManager* pl = playerManager;
    bronze = (s32)0xf423f001;
    if (raceSetup->difficulty == 6) {
        TrackInfo trackInfo = raceTrack->trackInfo;
        author = trackInfo.authorTime;
        gold = trackInfo.goldTime;
        silver = trackInfo.silverTime;
        bronze = trackInfo.bronzeTime;
    } else {
        TrackInfo trackInfo = raceTrack->trackInfo;
        author = trackInfo.authorTime;
        if (pl->ghostCount > 2 && playerManagerGetGhost(pl, 2)->recording != 0) {
            gold = playerManagerGetGhost(pl, 2)->recording->finishTime;
        }
        if (pl->ghostCount > 1 && playerManagerGetGhost(pl, 1)->recording != 0) {
            silver = playerManagerGetGhost(pl, 1)->recording->finishTime;
        }
        s32 k = 0;  // REVISIT: a constant 0 compares as `!= 0`; the ROM keeps `> 0` (bls)
        if (pl->ghostCount > k && playerManagerGetGhost(pl, k)->recording != 0) {
            bronze = playerManagerGetGhost(pl, k)->recording->finishTime;
        }
    }
    s32 raceTime_ = raceTime;
    if (raceTime_ < author) {
        return 4;
    }
    if (raceTime_ < gold) {
        return 3;
    }
    if (raceTime_ < silver) {
        return 2;
    }
    if (raceTime_ < bronze) {
        return 1;
    }
    return 0;
}

s32 RaceResultScreen::getPlatformMedal() {
    RaceSetup* raceSetup_ = raceSetup;
    u32 gold, silver, bronze;
    getPlatformMedalTargets(progression, &gold, &silver, &bronze, raceSetup_->mode, raceSetup_->difficulty, raceSetup_->trackNumber);
    if (retries <= gold) {
        return 3;
    }
    if (retries <= silver) {
        return 2;
    }
    if (retries <= bronze) {
        return 1;
    }
    return 0;
}

s32 RaceResultScreen::getPuzzleMedal() {
    RaceSetup* raceSetup_ = raceSetup;
    s32 gold, silver, bronze;
    getPuzzleMedalTargets(progression, &gold, &silver, &bronze, raceSetup_->mode, raceSetup_->difficulty, raceSetup_->trackNumber);
    if (raceTime < gold) {
        return 3;
    }
    if (raceTime < silver) {
        return 2;
    }
    if (raceTime < bronze) {
        return 1;
    }
    return 0;
}

s32 RaceResultScreen::getNetworkMedal(s32 player) {
    s32 n = playerManager->players.size();
    std::vector<NetworkRaceRank> ranks(n);
    for (s32 i = 0; i < n; i++) {
        ranks[i].player = i;
        ranks[i].time = Unk_020bdbf0_hud(raceHud)->getBestTime(i);
        if (ranks[i].time == 0) {
            ranks[i].time = 0x7fffffff;
        }
    }
    std::sort(ranks.begin(), ranks.end());
    for (s32 i = 0; i < n; i++) {
        ranks[i].medal = 3 - i;
        if (ranks[i].medal < 0 || ranks[i].time >= networkGame->maxRaceTime()) {
            ranks[i].medal = 0;
        }
    }
    for (s32 i = 0; i < n; i++) {
        for (s32 j = 1; j < n; j++) {
            if (i != j && ranks[j].time == ranks[i].time) {
                ranks[j].medal = ranks[i].medal;
            }
        }
    }
    for (s32 i = 0; i < n; i++) {
        if (ranks[i].player == player) {
            return ranks[i].medal;
        }
    }
    return 0;
}

void RaceResultScreen::addUnlockText(Unk_Ptr<Menu> menu, s32 before, s32 after) {
    RaceSetup* setup = raceSetup;
    s32 kind = setup->mode;
    if (kind == 3) {
        kind = 1;
    }
    s32 level = 7;
    s32 bit = 0;
    BOOL found = FALSE;
    BOOL found2 = FALSE;
    if (setup->mode == 1 || setup->mode == 3) {
        if ((before & 1) != (after & 1)) {
            kind = 8;
            level = 0;
            found = TRUE;
        }
        bit++;
    }
    if (!found) {
        for (s32 i = 0; i < 6; i++) {
            for (s32 j = 0; j < 3; j++) {
                if (((before >> bit) & 1) != ((after >> bit) & 1)) {
                    level = i;
                    found2 = TRUE;
                    break;
                }
                if (found2) {
                    break;
                }
                bit++;
            }
            if (found2) {
                break;
            }
        }
    }
    const char* levelName;
    switch (level) {
    case 0:
        levelName = "DifficultyPractice";
        break;
    case 1:
        levelName = "DifficultyEasy";
        break;
    case 2:
        levelName = "DifficultyMedium";
        break;
    case 3:
        levelName = "DifficultyHard";
        break;
    case 4:
        levelName = "DifficultyExtreme";
        break;
    case 5:
        levelName = "DifficultyInsane";
        break;
    }
    const char* kindName;
    switch (kind) {
    case 7:
        kindName = "PuzzleMode";
        break;
    case 8:
        kindName = "PlatformMode";
        break;
    case 1:
    case 3:
        kindName = "UnlockRaces";
        break;
    }
    char buf[100];
    formatString(buf, sizeof(buf), Unk_020bdbf0_text("UnlockChallenges"), Unk_020bdbf0_text(levelName),
                  Unk_020bdbf0_text(kindName));
    menu.ptr->addNode(makeText(uiFactory, buf, 0xf7000, 0x50000, 0, 2, 0, 0xfc000));
}

u32 RaceResultScreen::getUnlockedBits() {
    RaceSetup* raceSetup_ = raceSetup;
    s32 n;
    Progression* progression_ = progression;
    u32 bits = 0;
    s32 bit = 0;
    s32 mode = raceSetup_->mode;
    if (mode == 4 || mode == 5 || mode == 2) {
        return 0;
    }
    n = 4;
    if (mode == 1 || mode == 3) {
        n = 5;
        bits |= isPlatformModeOpen(progression_);
        bit++;
    }
    for (s32 i = 0; i <= n; i++) {
        for (s32 j = 0; j < 3; j++) {
            bits |= (isLocked(progression_, raceSetup_->mode, i, 0, j) ? 0 : 1) << bit;
            bit++;
        }
    }
    return bits;
}

void RaceResultScreen::saveRecord() {
    RaceSetup* raceSetup_ = raceSetup;
    ProfileProgress* rec = (ProfileProgress*)saveTables->tables[saveTables->profile * 3 + 2].table;
    s32 mode = raceSetup_->mode;
    if (mode == 8) {
        s32 retries_ = ((RetriesPanel*)raceHud->unk_264)->getRetries();
        rec->countFinish(mode);
        rec->addPlayTime(mode, raceHud->raceTime);
        if (rec->recordPlatformRetries(mode, raceSetup_->difficulty, (u8)raceSetup_->trackNumber, retries_)) {
            saveOnLeave = 1;
        }
    } else {
        s32 time = raceHud->raceTime;
        BOOL best = FALSE;
        if (mode == 3 || mode == 1) {
            rec->countFinish(mode);
            rec->addPlayTime(mode, time);
            best = rec->recordRaceTime(raceSetup_->environment, raceSetup_->difficulty, (u8)raceSetup_->trackNumber, time);
        } else if (mode == 7) {
            rec->countFinish(mode);
            rec->addPlayTime(mode, time);
            best = rec->recordPuzzleTime(raceSetup_->difficulty, (u8)raceSetup_->trackNumber, time);
        } else if (mode == 6) {
            RaceTrack* raceTrack_ = raceTrack;
            TrackInfo* trackInfo = &raceTrack_->trackInfo;
            if (trackInfo->isPlatform == 0) {
                if (raceSetup_->authorTime == 0 || raceSetup_->authorTime > time) {
                    raceTrack_->trackInfo.setAuthorTime(time);
                    raceSetup->authorTime = time;
                    best = TRUE;
                }
            } else {
                u8 retries_ = ((RetriesPanel*)raceHud->unk_264)->getRetries();
                if (trackInfo->authorRetries == 255 || trackInfo->authorRetries > retries_) {
                    trackInfo->setAuthorRetries(retries_);
                }
            }
        }
        if (best) {
            saveOnLeave = 1;
        }
    }
}

void RaceResultScreen::startReplay() {
    replayGhost = -1;
    if (recordingEnabled != 0) {
        s32 mode = raceSetup->mode;
        if (mode == 1 || mode == 3 || mode == 8) {
            switch (mode) {
            case 1:
            case 3:
                replayGhost = 3;
                break;
            case 8:
                replayGhost = 0;
                break;
            }
            recordingManager->stopRecording(1, 0);
            PlayerManager* pl = playerManager;
            RaceTrack* raceTrack_ = raceTrack;
            CameraManager* x = cameraManager;
            playerManagerGetLocalPlayer(pl)->setActive(0);
            playerManagerGetGhost(pl, replayGhost)->reset();
            playerManagerGetGhost(pl, replayGhost)->setActive(1);
            raceTrackSetFollowedPlayer(raceTrack_, replayGhost + 1);
            raceTrack_->replayMode = 1;
            raceTrackResetWithHud(raceTrack_);
            playerManagerStartAll(pl);
            cameraManagerGetCamera(x, 1)->reset();
            cameraManagerGetCamera(x, 2)->reset();
            x->fovKickRising = 0;
            x->fovKick = 0;
        }
    }
}

void RaceResultScreen::addWinnerText(Unk_Ptr<Menu> menu, BOOL draw, const char* name) {
    UiFactory* uiFactory_ = uiFactory;
    if (draw) {
        menu.ptr->addNode(makeTextByName(uiFactory_, "HotSeatDraw", 0xf7000, 0x50000, 0, 2, 0, 0xfc000));
    } else {
        char buf[100];
        formatString(buf, sizeof(buf), Unk_020bdbf0_text("HotSeatWinner"), name);
        menu.ptr->addNode(makeText(uiFactory_, buf, 0xf7000, 0x50000, 0, 2, 0, 0xfc000));
    }
}


// ---- RaceModeResultScreen ----

RaceModeResultScreen::RaceModeResultScreen() : RaceResultScreen(0x2b) {}
void RaceModeResultScreen::makeItems(MenuItems* items, MenuItemLayout* layout_) {
    raceTrackReleaseNearPieces(raceTrack);
    RaceSetup* raceSetup_ = raceSetup;
    s32 kind = raceSetup_->difficulty;
    u32 i = raceSetup_->trackNumber;
    s32 next = Unk_020bdbf0_nextRace(progression, raceSetup_, kind, i) ? 87 : 152;
    s32 change = kind == 6 ? 104 : 100;
    s32 retry = kind == 6 ? 87 : 88;
    items->push_back(MenuItem("RetryButton", retry, 2, 0));
    items->push_back(MenuItem("NextRaceButton", next, 2, 1));
    items->push_back(MenuItem("ChangeTrackButton", change, 2, 1));
    items->push_back(MenuItem("ViewReplayButton", 87, 0, 0));
    items->push_back(MenuItem("MainMenuButton", 5, 2, 1));
    layout_->shownCount = 5;
    layout_->firstY = FX32_CONST(20);
    layout_->itemStep = FX32_CONST(29);
}

void RaceModeResultScreen::leave(int nextState) {
    PlayerManager* pl = playerManager;
    RaceTrack* raceTrack_ = raceTrack;
    raceTrackReleaseNearPieces(raceTrack_);
    if (replayGhost < pl->ghostCount) {
        playerManagerGetGhost(pl, replayGhost)->setActive(0);
    }
    playerManagerGetLocalPlayer(pl)->setActive(1);
    raceTrack_->replayMode = 0;
    raceTrackSetFollowedPlayer(raceTrack_, 0);
    switch (selected) {
    case 0:
        {
            RecordingManager* recordingManager_ = recordingManager;
            recordingManager_->lastRecording = (CarRecording*)0;
        }
        recordingManager->startRecording();
        raceTrackResetWithHud(raceTrack_);
        raceTrackRestart(raceTrack_, 1);
        break;
    case 1: {
        // REVISIT: declared first for the ROM's registers.
        u32 i;
        s32 kind;
        RaceSetup* raceSetup_ = raceSetup;
        kind = raceSetup_->difficulty;
        i = raceSetup_->trackNumber;
        if (Unk_020bdbf0_nextRace(progression, raceSetup_, kind, i)) {
            raceSetupSetRace(raceSetup_, 1, i, kind, raceSetup_->environment, 3);
            recordingManager->stopRecording(0, 0);
        }
        break;
    }
    case 3:
        replayGhost = 3;
        pl->players[0]->setActive(0);
        playerManagerGetGhost(pl, replayGhost)->reset();
        playerManagerGetGhost(pl, replayGhost)->setActive(1);
        playerManagerGetLocalPlayer(pl)->setActive(0);
        raceTrack_->replayMode = 2;
        raceTrackSetFollowedPlayer(raceTrack_, replayGhost + 1);
        raceTrackResetWithHud(raceTrack_);
        replayChosen = 1;
        break;
    case 5:
        if (recordingEnabled != 0) {
            Unk_Ptr<CarRecording> lastRecording = recordingManager->lastRecording;
            if (lastRecording.ptr != 0) {
                lastRecording.ptr->func_0209e46c();
            }
        }
        break;
    default:
        if (recordingEnabled != 0) {
            recordingManager->startRecording();
        }
        break;
    }
    RaceResultScreen::leave(nextState);
}

// ---- PuzzleResultScreen ----

PuzzleResultScreen::PuzzleResultScreen() : RaceResultScreen(0x2c) {
    setCellPalettes = 1;
}
void PuzzleResultScreen::makeItems(MenuItems* items, MenuItemLayout* layout_) {
    raceTrackReleaseNearPieces(raceTrack);
    recordingManager->stopRecording(1, 0);
    RaceSetup* raceSetup_ = raceSetup;
    s32 kind = raceSetup_->difficulty;
    u32 i = raceSetup_->trackNumber;
    s32 next = Unk_020bdbf0_nextIn(progression, 7, kind, i) ? 86 : 152;
    items->push_back(MenuItem("NextPuzzleButton", next, 2, 1));
    items->push_back(MenuItem("ModifyPuzzleButton", 86, 2, 0));
    items->push_back(MenuItem("ChangeTrackButton", 101, 2, 1));
    items->push_back(MenuItem("ViewReplayButton", 86, 2, 0));
    items->push_back(MenuItem("MainMenuButton", 5, 2, 1));
    layout_->shownCount = 5;
    layout_->firstY = FX32_CONST(20);
    layout_->itemStep = FX32_CONST(29);
}

void PuzzleResultScreen::leave(int nextState) {
    raceTrack->replayMode = 0;
    PlayerManager* pl = playerManager;
    RaceTrack* raceTrack_ = raceTrack;
    if (replayGhost < pl->ghostCount) {
        playerManagerGetGhost(pl, replayGhost)->setActive(0);
    }
    switch (selected) {
    case 0: {
        ((TrackEditorView*)stateMachine->getState(0x56))->endTestDrive = 1;
        RaceSetup* raceSetup_ = raceSetup;
        s32 kind = raceSetup_->difficulty;
        u32 i = raceSetup_->trackNumber;
        if (Unk_020bdbf0_nextIn(progression, 7, kind, i)) {
            raceSetupSetRace(raceSetup_, 7, i, kind, 3, 3);
        }
        recordingManager->stopRecording(0, 0);
        raceTrackSetFollowedPlayer(raceTrack_, 0);
        {
            RecordingManager* recordingManager_ = recordingManager;
            recordingManager_->lastRecording = (CarRecording*)0;
        }
        recordingManager->startRecording();
        break;
    }
    case 1:
        {
            RecordingManager* recordingManager_ = recordingManager;
            recordingManager_->lastRecording = (CarRecording*)0;
        }
        if (replayGhost < pl->ghostCount) {
            playerManagerGetGhost(pl, replayGhost)->setActive(0);
        }
        playerManagerGetLocalPlayer(pl)->setActive(1);
        playerManagerGetGhost(pl, 0)->reset();
        raceTrackSetFollowedPlayer(raceTrack_, 0);
        break;
    case 3: {
        RaceTrack* raceTrack_ = raceTrack;
        replayGhost = 0;
        pl->players[0]->setActive(0);
        playerManagerGetGhost(pl, replayGhost)->reset();
        playerManagerGetGhost(pl, replayGhost)->setActive(1);
        playerManagerGetLocalPlayer(pl)->setActive(0);
        raceTrack_->replayMode = 2;
        raceTrackSetFollowedPlayer(raceTrack_, replayGhost + 1);
        raceTrackResetWithHud(raceTrack_);
        replayChosen = 1;
        break;
    }
    }
    RaceResultScreen::leave(nextState);
}

// ---- EditorTestResultScreen ----

EditorTestResultScreen::EditorTestResultScreen() : RaceResultScreen(0x2d) {
    unk_1B = 1;
}
void EditorTestResultScreen::makeItems(MenuItems* items, MenuItemLayout* layout_) {
    raceTrackReleaseNearPieces(raceTrack);
    layout_->hasBack = 0;
}

void EditorTestResultScreen::onConfirmNoItem() {
    goTo(0x56, 2, 0, 0, 1);
}

// ---- PlatformResultScreen ----

PlatformResultScreen::PlatformResultScreen() : RaceResultScreen(0x2e) {}
void PlatformResultScreen::makeItems(MenuItems* items, MenuItemLayout* layout_) {
    raceTrackReleaseNearPieces(raceTrack);
    RaceSetup* raceSetup_ = raceSetup;
    s32 kind = raceSetup_->difficulty;
    u32 i = raceSetup_->trackNumber;
    s32 next = Unk_020bdbf0_nextIn(progression, 8, kind, i) ? 90 : 152;
    s32 change = kind == 6 ? 104 : 102;
    items->push_back(MenuItem("RetryButton", 90, 2, 0));
    items->push_back(MenuItem("NextPlatformButton", next, 2, 1));
    items->push_back(MenuItem("ChangeTrackButton", change, 2, 1));
    items->push_back(MenuItem("ViewReplayButton", 90, 0, 0));
    items->push_back(MenuItem("MainMenuButton", 5, 2, 1));
    layout_->shownCount = 5;
    layout_->firstY = FX32_CONST(20);
    layout_->itemStep = FX32_CONST(29);
}

void PlatformResultScreen::leave(int nextState) {
    PlayerManager* pl = playerManager;
    if (replayGhost < pl->ghostCount) {
        playerManagerGetGhost(pl, replayGhost)->setActive(0);
    }
    playerManagerGetLocalPlayer(pl)->setActive(1);
    RaceTrack* raceTrack_ = raceTrack;
    raceTrack_->replayMode = 0;
    raceTrackSetFollowedPlayer(raceTrack_, 0);
    switch (selected) {
    case 0:
        raceTrackResetWithHud(raceTrack_);
        raceTrackRestart(raceTrack_, 1);
        break;
    case 1: {
        RaceSetup* raceSetup_ = raceSetup;
        s32 kind = raceSetup_->difficulty;
        u32 i = raceSetup_->trackNumber;
        if (Unk_020bdbf0_nextIn(progression, 8, kind, i)) {
            raceSetupSetRace(raceSetup_, 8, i, kind, 3, 3);
        }
        RecordingManager* recordingManager_ = recordingManager;
        recordingManager_->lastRecording = (CarRecording*)0;
        recordingManager->startRecording();
        break;
    }
    case 3:
        replayGhost = 0;
        playerManagerGetLocalPlayer(pl)->setActive(0);
        playerManagerGetGhost(pl, replayGhost)->reset();
        playerManagerGetGhost(pl, replayGhost)->setActive(1);
        raceTrack_->replayMode = 2;
        raceTrackSetFollowedPlayer(raceTrack_, replayGhost + 1);
        raceTrackResetWithHud(raceTrack_);
        replayChosen = 1;
        break;
    }
    RaceResultScreen::leave(nextState);
}

// ---- QuickRaceResultScreen ----

QuickRaceResultScreen::QuickRaceResultScreen() : RaceResultScreen(0x2f) {}
void QuickRaceResultScreen::makeItems(MenuItems* items, MenuItemLayout* layout_) {
    raceTrackReleaseNearPieces(raceTrack);
    items->push_back(MenuItem("RetryButton", 89, 2, 0));
    if (raceSetupHasShuffledTrackLeft(raceSetup)) {
        items->push_back(MenuItem("NextRaceButton", 89, 2, 1));
    } else {
        items->push_back(MenuItem("NextRaceButton", 82, 0, 0));
    }
    items->push_back(MenuItem("ViewReplayButton", 89, 0, 0));
    items->push_back(MenuItem("MainMenuButton", 5, 2, 1));
    layout_->shownCount = 4;
    layout_->firstY = FX32_CONST(18);
    layout_->itemStep = FX32_CONST(30);
}

void QuickRaceResultScreen::leave(int nextState) {
    PlayerManager* pl = playerManager;
    RaceTrack* raceTrack_ = raceTrack;
    if (nextState == 82) {
        raceTrack_->replayMode = 1;
    } else {
        if (replayGhost < pl->ghostCount) {
            playerManagerGetGhost(pl, replayGhost)->setActive(0);
        }
        playerManagerGetLocalPlayer(pl)->setActive(1);
        raceTrack_->replayMode = 0;
        raceTrackSetFollowedPlayer(raceTrack_, 0);
    }
    switch (selected) {
    case 0:
        {
            RecordingManager* recordingManager_ = recordingManager;
            recordingManager_->lastRecording = (CarRecording*)0;
        }
        recordingManager->startRecording();
        raceTrackResetWithHud(raceTrack_);
        raceTrackRestart(raceTrack_, 1);
        break;
    case 1:
        if (recordingEnabled != 0) {
            recordingManager->startRecording();
        }
        break;
    case 2:
        replayGhost = 3;
        pl->players[0]->setActive(0);
        playerManagerGetGhost(pl, replayGhost)->reset();
        playerManagerGetGhost(pl, replayGhost)->setActive(1);
        raceTrack_->replayMode = 2;
        raceTrackSetFollowedPlayer(raceTrack_, replayGhost + 1);
        raceTrackResetWithHud(raceTrack_);
        replayChosen = 1;
        break;
    }
    RaceResultScreen::leave(nextState);
}

// REVISIT: a view of the hot seat race (class index 0x29, src/unk_020b2570.cpp): only the member this file calls.
struct HotSeatRace {
    s32 getWinner();  // the winner's index, -1 for a draw
};

// ---- HotSeatResultScreen ----

HotSeatResultScreen::HotSeatResultScreen() : RaceResultScreen(0x30) {}
void HotSeatResultScreen::makeMenus(Unk_Ptr<Menu> titleMenu_, Unk_Ptr<Menu> itemMenu_) {
    RaceResultScreen::makeMenus(titleMenu_, itemMenu_);
    GameState* state = stateMachine->getState(0x29);
    if (state != 0) {
        s32 winner = ((HotSeatRace*)state)->getWinner();
        char buf[256];
        if (winner == -1) {
            formatString(buf, sizeof(buf), Unk_020bdbf0_text("HotSeatDraw"));
        } else {
            ProfileView* n = (ProfileView*)saveTables->tables[saveTables->profile * 3].table;
            formatString(buf, sizeof(buf), Unk_020bdbf0_text("HotSeatWinner"), n->hotSeatNames[winner]);
        }
        BOOL big = getTextWidth(getFont(uiFactory, 2).ptr, buf) > 0xf2000;
        Unk_Ptr<TextNode> text(makeText(uiFactory, buf, 0xf7000, 0x40000, big ? 2 : 1, 2, 0, 0xfc000));
        titleMenu_.ptr->addNode(toNodePtr(text.ptr));
    }
}

void HotSeatResultScreen::makeItems(MenuItems* items, MenuItemLayout* layout_) {
    NetworkGame* networkGame_ = networkGame;
    s32 n = networkGame_->trackIndex;
    if (n == 4 || networkGame_->tracks[++n] == -1) {
        items->push_back(MenuItem("HotSeatNext", 152, 2, 1));
    } else {
        items->push_back(MenuItem("HotSeatNext", 41, 2, 1));
    }
    items->push_back(MenuItem("HotSeatRevenge", 41, 2, 1));
    items->push_back(MenuItem("HotSeatMain", 5, 2, 1));
    layout_->shownCount = 3;
    layout_->firstY = FX32_CONST(40);
    layout_->itemStep = FX32_CONST(40);
}

BOOL HotSeatResultScreen::onItemChosen(u32 itemIndex) {
    NetworkGame* networkGame_ = networkGame;
    s32 n = networkGame_->trackIndex;
    if (itemIndex == 0) {
        n++;
    }
    networkGame_->trackIndex = n;
    raceSetup->trackNumber = networkGame_->tracks[n];
    networkGame_->setupPlayerCars();
    return TRUE;
}

// ---- NetworkNextRaceScreen ----

NetworkNextRaceScreen::NetworkNextRaceScreen() : RaceResultScreen(0x32) {}
void NetworkNextRaceScreen::makeItems(MenuItems* items, MenuItemLayout* layout_) {
    if (networkLink->isHost()) {
        NetworkGame* networkGame_ = networkGame;
        s32 nextRaceScreen = 39;
        if (raceSetup->difficulty == 6) {
            nextRaceScreen = 62;
        }
        s32 n = networkGame_->trackIndex;
        s32 out = 0;
        if (n == 4 || networkGame_->tracks[++n] == -1 || networkGame_->getPointsWinner(&out)) {
            items->push_back(MenuItem("NextRaceButton", 152, 2, 1));
        } else if (networkGame_->downloadPlay != 0) {
            items->push_back(MenuItem("NextRaceButton", 61, 2, 1));
        } else {
            items->push_back(MenuItem("NextRaceButton", nextRaceScreen, 2, 1));
        }
        items->push_back(MenuItem("MainMenuButton", 5, 2, 1));
        layout_->shownCount = 2;
        layout_->firstY = FX32_CONST(40);
        layout_->itemStep = FX32_CONST(40);
    } else {
        layout_->shownCount = 0;
    }
}

// The number of players (src/unk_027e0bb4.h); as an int, the loop's compare is signed.
static inline int Unk_020bdbf0_players(PlayerManager* self) {
    return self->players.size();
}

static inline BOOL Unk_020bdbf0_isIdle(NetworkGame* self) {
    BOOL idle = TRUE;
    u8 mode = self->settings.mode;
    if (mode != 0 && mode != 2) {
        idle = FALSE;
    }
    return idle;
}

void NetworkNextRaceScreen::makeMenus(Unk_Ptr<Menu> titleMenu_, Unk_Ptr<Menu> itemMenu_) {
    RaceResultScreen::makeMenus(titleMenu_, itemMenu_);
    if (!networkLink->isHost()) {
        clientText = makeTextByName(uiFactory, "NetClientResult", 0x80000, 0x5a000, 1, 1, 0, 0xfc000);
        itemMenu_.ptr->addNode(toNodePtr(clientText.ptr));
        if (aButton != 0) {
            aButton->setVisible(0);
        }
    }
    if (bButton != 0) {
        bButton->setVisible(0);
    }
    NetworkGame* networkGame_ = networkGame;
    if (Unk_020bdbf0_isIdle(networkGame_)) {
        s32 out = -2;
        if (networkGame_->getPointsWinner(&out)) {
            addWinnerText(titleMenu_, out < 0, out >= 0 ? networkGame_->getPlayerName(out)->unk_00 : "");
        }
    }
}

void NetworkNextRaceScreen::freeMenus(Unk_Ptr<Menu> titleMenu_, Unk_Ptr<Menu> itemMenu_) {
    clientText = (TextNode*)0;
}

void NetworkNextRaceScreen::update(int frames) {
    NetworkGame* networkGame_ = networkGame;
    networkGame_->receiveMessages(frames);
    updateRace(raceTrack, frames);
    networkGame_->sendUpdate(frames);
    MenuScreen::update(frames);
}

void NetworkNextRaceScreen::updateScreen(int frames) {
    MenuScreen::updateScreen(frames);
    if (!networkLink->isHost()) {
        NetworkGame* networkGame_ = networkGame;
        if (networkGame_->playerStates[0].flags & 0x80000000) {
            Unk_020bdbf0_nextPlayer(networkGame_);
            Unk_020bdbf0_wait(this, networkGame_);
        } else if (networkGame_->playerStates[0].flags & 0x40000000) {
            if (wirelessLayer->isMultiBootChild()) {
                goTo(63, 2, 1, 2, 1);
            } else {
                goTo(5, 2, 1, 2, 1);
            }
        }
    }
    Unk_020bdbf0_end(this);
}

BOOL NetworkNextRaceScreen::onItemChosen(u32 itemIndex) {
    NetworkGame* networkGame_ = networkGame;
    if (itemIndex == 1) {
        networkGame_->chooseMainMenu();
    } else {
        networkGame_->chooseNextRace();
        Unk_020bdbf0_nextPlayer(networkGame);
    }
    return TRUE;
}

// ---- NetworkRaceResultScreen ----

NetworkRaceResultScreen::NetworkRaceResultScreen() : RaceResultScreen(0x31) {}
void NetworkRaceResultScreen::makeItems(MenuItems* items, MenuItemLayout* layout_) {
    layout_->shownCount = 0;
}
void NetworkRaceResultScreen::makeMenus(Unk_Ptr<Menu> titleMenu_, Unk_Ptr<Menu> itemMenu_) {
    RaceResultScreen::makeMenus(titleMenu_, itemMenu_);
    UiFactory* factory = uiFactory;
    s32 n = playerManager->players.size();
    Unk_Vec2 pos(0xaa000, 0x3e000);
    // REVISIT: the name and points rows' y positions (x = name, y = points) as one
    // Unk_Vec2; two fx32 locals give the wrong stack slots.
    Unk_Vec2 ys(0x3c000, 0x3c000);
    fx32 step = 0x14000;
    if (n == 2) {
        pos.y += 0xe000;
        ys.y = ys.x += 0xe000;
        step = 0x20000;
    } else if (n == 3) {
        pos.y += 0x8000;
        ys.y = ys.x += 0x8000;
        step = 0x16000;
    }
    NetworkGame* game = networkGame;
    BOOL idle = Unk_020bdbf0_isIdle(game);
    if (idle) {
        pos.x -= 0x46000;
        for (s32 i = 0; i < n; i++) {
            s32 points[4] = {0, 4, 6, 10};
            s32 cur = game->points[i];
            game->points[i] = cur + points[getNetworkMedal(i)];
        }
    }
    std::vector<NetworkRaceRank> ranks(n);
    for (s32 i = 0; i < n; i++) {
        ranks[i].byTime = !idle;
        ranks[i].points = game->points[i];
        ranks[i].player = i;
        ranks[i].time = Unk_020bdbf0_hud(raceHud)->getBestTime(i);
        if (ranks[i].time == 0) {
            ranks[i].time = 0x7fffffff;
        }
    }
    std::sort(ranks.begin(), ranks.end());
    for (s32 k = 0; k < n; k++) {
        s32 player = ranks[k].player;
        s32 time = Unk_020bdbf0_hud(raceHud)->getBestTime(player);
        times[k].createSprites(pos, 1, 0, 0, 0, 1);
        times[k].setTime(time);
        if (time == 0 || time >= game->maxRaceTime()) {
            times[k].setDashes(1);
        }
        if (idle) {
            char buf[64];
            copyString(buf, game->getPlayerName(player)->unk_00);
            u32 len = stringLength(buf);
            char* end = buf + len;
            while (getTextWidth(getFont(uiFactory, 0).ptr, buf) > 0x42000) {
                if (len == 1) {
                    break;
                }
                end--;
                len--;
                *end = 0;
            }
            nameTexts[k] = makeText(factory, buf, 0x1a000, ys.x, 0, 0, 0, 0xfc000);
            s32 points = game->points[player];
            formatString(buf, sizeof(buf), Unk_020bdbf0_text("PointsResult"), points);
            pointsTexts[k] = makeText(factory, buf, 0xf2000, ys.y, 0, 2, 0, 0xfc000);
            itemMenu_.ptr->addNode(toNodePtr(pointsTexts[k].ptr));
        } else {
            nameTexts[k] = makeText(factory, game->getPlayerName(player)->unk_00, 0x1a000, ys.x, 0, 0, 0, 0xfc000);
        }
        nameTexts[k].ptr->setPaletteOffset(player == playerManagerGetLocalPlayer(playerManager)->index ? (u8)4 : (u8)0);
        itemMenu_.ptr->addNode(toNodePtr(nameTexts[k].ptr));
        pos.y += step;
        ys.x += step;
        ys.y += step;
    }
    if (idle) {
        s32 out = -2;
        if (game->getPointsWinner(&out)) {
            addWinnerText(titleMenu_, out < 0, out >= 0 ? game->getPlayerName(out)->unk_00 : "");
        }
    }
    ProfileProgress* rec = (ProfileProgress*)saveTables->tables[saveTables->profile * 3 + 2].table;
    rec->addPlayTime(raceSetup->mode, raceHud->raceTime);
    PlayerView* me = playerManagerGetLocalPlayer(playerManager);
    s32 w = ranks[0].player;
    if (w == me->index) {
        rec->countRaceWon();
    } else {
        rec->countRaceLost();
    }
    if (!networkLink->isHost()) {
        if (aButton != 0) {
            aButton->setVisible(0);
        }
    }
    if (bButton != 0) {
        bButton->setVisible(0);
    }
}
void NetworkRaceResultScreen::freeMenus(Unk_Ptr<Menu> titleMenu_, Unk_Ptr<Menu> itemMenu_) {
    for (int i = 0; i < 4; i++) {
        pointsTexts[i] = (TextNode*)0;
        nameTexts[i] = (TextNode*)0;
        times[i].removeSprites();
    }
}

void NetworkRaceResultScreen::update(int frames) {
    NetworkGame* networkGame_ = networkGame;
    networkGame_->receiveMessages(frames);
    updateRace(raceTrack, frames);
    networkGame_->sendUpdate(frames);
    MenuScreen::update(frames);
}

void NetworkRaceResultScreen::updateScreen(int frames) {
    MenuScreen::updateScreen(frames);
    if (!networkLink->isHost()) {
        if (networkGame->playerStates[0].flags & 0x20000000) {
            checkMatchWon();
        }
    }
    Unk_020bdbf0_end(this);
}

void NetworkRaceResultScreen::onConfirmNoItem() {
    networkGame->confirmResults();
    checkMatchWon();
}

void NetworkRaceResultScreen::checkMatchWon() {
    NetworkGame* networkGame_ = networkGame;
    NetworkGameSettings* settings = &networkGame_->settings;
    if (settings->mode == 0) {
        s32 need = settings->limit * 10;
        BOOL found = FALSE;
        for (int i = 0; i < Unk_020bdbf0_players(playerManager); i++) {
            if (networkGame_->points[i] >= need) {
                found = TRUE;
            }
        }
        if (found) {
            networkGame_->clearPoints();
            goTo(50, 0, 0, 0, 1);
        } else {
            Unk_020bdbf0_wait(this, networkGame_);
        }
    } else {
        goTo(50, 0, 0, 0, 1);
    }
}
