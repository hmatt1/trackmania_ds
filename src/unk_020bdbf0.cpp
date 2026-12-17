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

struct Unk_ov002_0212e598_58 {
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(int arg);
};

struct RaceTrack {
    u8 unk_0000[4];
    TrackInfo unk_0004;
    Unk_ov002_0212e598_58* state;  // See src/unk_ov002_021134b8.cpp. Was unk_0058.
    u8 unk_005C[0x24a4 - 0x5c];
    s32 unk_24A4;
};

struct CarAudio {
    u8 unk_00[0x318];
    CarAudio();
};

struct Unk_020a79ac {
    u8 unk_00[0x48];
    Unk_020a79ac();
};

// src/unk_0209d598.cpp.
struct RecordingManager {
    u8 unk_00[0x14];
    Unk_Ptr<CarRecording> unk_14;

    void func_0209d690(BOOL keep, BOOL b);
    void func_0209d5dc();
};

// The object of index 0x56 (one of the classes 0x02042b70 creates); only the byte set here is known.
struct Unk_020bdbf0_56 {
    u8 unk_00[0xe6];
    u8 unk_E6;
};

// What a save record's object (saveTables's) keeps at 0x38: names of 11 characters.
struct Unk_020bdbf0_Names {
    u8 unk_00[0x38];
    char unk_38[1][11];
};

// What cameraManager points to (overlay 2's); 0x0211dc34 gives one of its parts.
struct Unk_027e0bac_Part {
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
};

struct CameraManager {
    u8 unk_00[0x28];
    s32 unk_28;
    u8 unk_2C;
};

extern "C" {
extern RaceTrack* raceTrack;
extern Unk_020ffc08* data_020ffc08;
extern CameraManager* cameraManager;

u32 isPlatformModeOpen(Progression* p);
void playerManagerStartAll(PlayerManager* p);
Unk_027e0bac_Part* cameraManagerGetCamera(CameraManager* p, int i);

void updateRace(RaceTrack* p, int arg);

Unk_0208e034* func_02090e0c(Unk_020ffc08* m, u32 kind, const Unk_Vec2& pos);
u32 getCopperReward(Progression* t, s32 mode, s32 a, s32 b, s32 c, u32 medal, u32 players);
void getPuzzleMedalTargets(Progression* t, s32* a, s32* b, s32* c, s32 mode, s32 x, s32 y);
void getPlatformMedalTargets(Progression* t, u32* a, u32* b, u32* c, s32 mode, s32 x, s32 y);

Unk_Ptr<Unk_0208afe0> func_020910a4(Unk_020ffc08* m, int i);
Unk_0208fd8c* func_02090fa4(Unk_020ffc08* m, const char* s, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);
Unk_0208fd8c* func_02091010(Unk_020ffc08* m, const char* name, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);
// REVISIT: as in src/unk_020c6010.cpp (src/unk_0208a960.h, Unk_ptrFrom); its real form is not known.
Unk_Ptr<Unk_0208e034> func_0208f868(Unk_0208e034* p);
extern RecordingManager* recordingManager;
extern u8 data_020dd334;
extern CarAudio* carAudio;
extern Unk_020a79ac* data_020ffca4;

void func_020a75d0(Unk_020a79ac* p);
void carAudioReset(CarAudio* p);
void raceHudSetMenuOpen(RaceHud* p, int a, int b, int c);

BOOL isLocked(Progression* p, s32 mode, s32 a, s32 b, s32 c);
BOOL raceSetupHasShuffledTrackLeft(RaceSetup* p);
void raceSetupSetRace(RaceSetup* p, s32 mode, s32 a, s32 b, s32 c, s32 d);
void func_ov002_02115c18(RaceTrack* p);
void raceTrackSetFollowedPlayer(RaceTrack* p, s32 a);
void func_ov002_02115bac(RaceTrack* p);
void raceTrackRestart(RaceTrack* p, int a);
}

// The HUD (src/unk_020c6010.cpp); only what this file calls.
struct Unk_020c6ffc {
    s32 func_020c63a8(int i);
};

static inline Unk_020c6ffc* Unk_020bdbf0_hud(RaceHud* p) {
    return (Unk_020c6ffc*)((u8*)p + 0x4ec);
}

// 20 bytes: a player's place in a network race (0x020c04d0 sorts them by time).
struct Unk_020bdbf0_Rank {
    s32 unk_00;
    s32 unk_04;  // the medal
    s32 unk_08;  // the player
    s32 unk_0C;  // the time
    u8 unk_10;

    Unk_020bdbf0_Rank() : unk_00(0), unk_04(0), unk_08(0), unk_0C(0), unk_10(1) {}
    bool operator<(const Unk_020bdbf0_Rank& o) const {
        if (unk_10) {
            return unk_0C < o.unk_0C;
        }
        return unk_00 > o.unk_00;
    }
};

// A counter of overlay 2's (84 bytes; as in src/unk_020c6010.cpp).
struct HudTimer {
    u8 unk_00[0x54];

    HudTimer();
    ~HudTimer();
    void setTime(s32 v);
    void setDashes(int v);
    void setShown(u8 show);
    void removeSprites();
    void createSprites(const Unk_Vec2& pos, int a, int b, u8 c, int d, u8 e);
};

// ---- the unit ----

// Places on the result screens, built by the file's __sinit (0x020d4200) in this order.
static Unk_Vec2 data_020ffd48(0xbe000, 0x43000);
static Unk_Vec2 data_020ffd40(0x4b000, 0x45000);
static Unk_Vec2 data_020ffd30(0x9b000, 0x1d000);
// REVISIT: unused; only here so mwcc's size sort gives the ROM's .bss order (30, 38, 40, 48). Any 12- or 16-byte item
// here does it (a stand-in for something the original file had).
static u8 s_pad_020bdbf0[12];
static Unk_Vec2 data_020ffd38(0xb4000, 0x1a000);

#include <nitro/code32.h>

// EVIDENCE: the base of the race result screens: makeMenus adds "RaceResultsTitle", the medal, the coppers won
//   ("%uc"), the time and the unlock texts ("UnlockChallenges", "AuthorMedalAwarded"); slot 15 is pure. Was
//   Unk_020e38c0 (named for its vtable).
struct RaceResultScreen : MenuScreen {
    u8 freshResult;     // EVIDENCE: set by the constructor; addResult then reads the race's results and saves them.
                        //   leave clears it when a replay was chosen (the screen comes back after it). Was unk_B4.
    u8 replayChosen;    // EVIDENCE: set by the derived leave for "ViewReplayButton". Was unk_B5.
    s32 replayGhost;    // EVIDENCE: the ghost the replay shows (startReplay, the derived leave). Was unk_B8.
    // NOTE: three times: the race time (modes 1, 3, 7) or, in mode 6, the track's three medal times (addTrackTargets).
    HudTimer unk_BC;
    HudTimer unk_110;
    HudTimer unk_164;
    s32 raceTime;       // the race time. EVIDENCE: raceHud->raceTime when the screen opened. Was unk_1B8.
    u32 retries;        // EVIDENCE: raceHud's retriesPanel number ("Retries"), the platform score. Was unk_1BC.
    u32 unlockedBefore; // the open entries (getUnlockedBits) before the race. EVIDENCE: compared after saving to
                        //   find the newly unlocked entry for "UnlockChallenges". Was unk_1C0.

    RaceResultScreen(u32 index) : MenuScreen(index), freshResult(1), replayGhost(-1) {}
    // EVIDENCE (the helpers, by the texts and records they use): addWinnerText "HotSeatDraw" / "HotSeatWinner";
    //   startReplay starts replayGhost's recording again (recordingManager, playerManagerStartAll) and follows it;
    //   saveRecord saves the race time / retries into the profile's records (func_020cbd98, func_020cbf18 ...) and
    //   sets unk_1A on a new best; getUnlockedBits: a bit per entry isLocked says is open; addUnlockText
    //   "UnlockChallenges" with "Difficulty*" and "UnlockRaces" / "PuzzleMode" / "PlatformMode"; getNetworkMedal
    //   ranks the players by their times (3 for the first); getPuzzleMedal / getPlatformMedal / getRaceMedal
    //   compare raceTime (or retries) with getPuzzleMedalTargets / getPlatformMedalTargets / the ghosts' times (4 =
    //   the author's); getMedal picks one by game mode; saveMedal stores medal bits (func_020cc070);
    //   addCoppersText "%uc"; addMedalIcon icons 142..146; addTrackTargets the editor track's three targets
    //   (unk_44/48/4C or unk_50/51/52); addResult all of it. Were func_020bff34, func_020c0020, func_020c011c,
    //   func_020c0260, func_020c02f0, func_020c04d0, func_020c0604, func_020c0664, func_020c06c4, func_020c089c,
    //   func_020c0914, func_020c09fc, func_020c0a94, func_020c0b24, func_020c0ec4.
    void addWinnerText(Unk_Ptr<Unk_02090a08> a, BOOL b, const char* name);
    void startReplay();
    void saveRecord();
    u32 getUnlockedBits();
    void addUnlockText(Unk_Ptr<Unk_02090a08> a, s32 before, s32 after);
    s32 getNetworkMedal(s32 player);
    s32 getPuzzleMedal();
    s32 getPlatformMedal();
    s32 getRaceMedal();
    s32 getMedal();
    void saveMedal(u32 medal);
    void addCoppersText(Unk_Ptr<Unk_02090a08> a, u32 n, fx32* x);
    void addMedalIcon(Unk_Ptr<Unk_02090a08> a, u32 medal, fx32* x);
    void addTrackTargets(Unk_Ptr<Unk_02090a08> a);
    void addResult(Unk_Ptr<Unk_02090a08> a);
    virtual ~RaceResultScreen() {}
    virtual void enter(int arg);
    virtual void leave(int arg);
    virtual void updateScreen(int arg);
    virtual void makeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b);
};

// EVIDENCE: the race mode's (1) results: "RetryButton", "NextRaceButton" (the next open race of progression table
//   1), "ChangeTrackButton", "ViewReplayButton", "MainMenuButton"; index 0x2b. Was Unk_020bfee4.
struct RaceModeResultScreen : RaceResultScreen {
    RaceModeResultScreen();
    virtual void leave(int arg);
    virtual void makeItems(Unk_020bb914_Items* items, Unk_020bb914_15* p);
};

// EVIDENCE: the puzzle mode's results: "NextPuzzleButton", "ModifyPuzzleButton" (back to PuzzleMode, 0x56);
//   index 0x2c. Was Unk_020bfb78.
struct PuzzleResultScreen : RaceResultScreen {
    PuzzleResultScreen();
    virtual void leave(int arg);
    virtual void makeItems(Unk_020bb914_Items* items, Unk_020bb914_15* p);
    virtual const char* topScreenCells() { return "HUD/cell/HUD_UI_palette"; }
};

// EVIDENCE: the platform mode's results: "NextPlatformButton" (the next open entry of table 8); index 0x2e.
//   Was Unk_020bf780.
struct PlatformResultScreen : RaceResultScreen {
    PlatformResultScreen();
    virtual void leave(int arg);
    virtual void makeItems(Unk_020bb914_Items* items, Unk_020bb914_15* p);
};

// EVIDENCE: the quick race's results: "NextRaceButton" leads to QuickRaceDoneScreen ("QuickRaceDoneTitle", 0x52)
//   unless raceSetupHasShuffledTrackLeft (another track to come?); index 0x2f.
//   Was Unk_020bf4a0.
struct QuickRaceResultScreen : RaceResultScreen {
    QuickRaceResultScreen();
    virtual void leave(int arg);
    virtual void makeItems(Unk_020bb914_Items* items, Unk_020bb914_15* p);
};

// EVIDENCE: the end of PuzzleTestDrive's run: its update goes here (0x2d) when finished in PuzzleMode (0x56); no
//   items, confirming goes back to 0x56. Was Unk_020bf804.
struct PuzzleTestResultScreen : RaceResultScreen {
    PuzzleTestResultScreen();
    virtual void onConfirmNoItem();
    virtual void makeItems(Unk_020bb914_Items* items, Unk_020bb914_15* p);
    virtual const char* bottomScreenBackground() { return 0; }
    virtual const char* bottomScreenPalette() { return 0; }
};

// EVIDENCE: the hot seat results: "HotSeatWinner" / "HotSeatDraw" (HotSeatRace's winner), "HotSeatNext",
//   "HotSeatRevenge", "HotSeatMain"; index 0x30. Was Unk_020bf250.
struct HotSeatResultScreen : RaceResultScreen {
    HotSeatResultScreen();
    virtual BOOL onItemChosen(u32 i);
    virtual void makeItems(Unk_020bb914_Items* items, Unk_020bb914_15* p);
    virtual void makeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b);
};

// EVIDENCE: a network race's next step: the host gets "NextRaceButton" (or the end, 152) and "MainMenuButton",
//   the other players "NetClientResult"; the winner's text; index 0x32 (NetworkRaceResultScreen goes here).
//   Was Unk_020bef3c.
struct NetworkNextRaceScreen : RaceResultScreen {
    Unk_Ptr<Unk_0208fd8c> clientText;  // EVIDENCE: the "NetClientResult" text. Was unk_1C4.

    NetworkNextRaceScreen();
    virtual void update(int arg);
    virtual BOOL onItemChosen(u32 i);
    virtual void makeItems(Unk_020bb914_Items* items, Unk_020bb914_15* p);
    virtual void updateScreen(int arg);
    virtual void makeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b);
    virtual void freeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b);
};

// EVIDENCE: a network race's results: the players' names, times and points ("PointsResult", 0/4/6/10 by place)
//   on "singlemulticardendofracebottombg"; index 0x31. Was Unk_020be9b8.
struct NetworkRaceResultScreen : RaceResultScreen {
    Unk_Ptr<Unk_0208fd8c> pointsTexts[4];  // EVIDENCE: "PointsResult" per place. Was unk_1C4.
    Unk_Ptr<Unk_0208fd8c> nameTexts[4];    // EVIDENCE: the players' names per place. Was unk_1D4.
    HudTimer times[4];                     // EVIDENCE: the players' times per place. Was unk_1E4.

    NetworkRaceResultScreen();
    // EVIDENCE: in a points game (unk_8DC.unk_0F == 0) goes to NetworkNextRaceScreen (50) when a player has
    //   unk_10 * 10 points, else waits for the next race; in the other games always to 50. Was func_020be184.
    void checkMatchWon();
    virtual void update(int arg);
    virtual void onConfirmNoItem();
    virtual void makeItems(Unk_020bb914_Items* items, Unk_020bb914_15* p);
    virtual const char* bottomScreenBackground() { return "hud/screen/singlemulticardendofracebottombg"; }
    virtual const char* bottomScreenPalette() { return "hud/screen/hud_palette8bit"; }
    virtual void updateScreen(int arg);
    virtual void makeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b);
    virtual void freeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b);
};

#include <nitro/codereset.h>

// Whether a later entry of the table `mode` (of the progression tables, src/unk_020bc444.cpp) than i is still open
// for `kind` (5 and 6 have none); i is left at it.
static inline BOOL Unk_020bdbf0_nextIn(Progression* t, s32 mode, s32 kind, u32& i) {
    if (kind != 5 && kind != 6) {
        for (i++; i < 3; i++) {
            if (!isLocked(t, mode, kind, i, 0)) {
                return TRUE;
            }
        }
        return FALSE;
    }
    return FALSE;
}

static inline BOOL Unk_020bdbf0_nextRace(Progression* t, RaceSetup* s, s32 kind, u32& i) {
    if (kind != 6) {
        for (i++; i < 5; i++) {
            if (!isLocked(t, 1, kind, i, s->environment)) {
                return TRUE;
            }
        }
        return FALSE;
    }
    return FALSE;
}

static inline const char* Unk_020bdbf0_text(const char* name) {
    Unk_020ffbe0* t = data_020ffbe0;
    return func_0208a4a4(t, func_0208a4c8(t, name));
}

// The next player of a hot seat game (data_020f3618's unk_914, unk_928).
static inline void Unk_020bdbf0_nextPlayer(Unk_020f3618* g) {
    s32 n = g->unk_928 + 1;
    if (n >= 5) {
        n = 0;
    }
    if (raceSetup->difficulty == 6) {
        data_020f35d0->unk_2C[1] = 1;
    }
    g->unk_928 = n;
    raceSetup->trackNumber = g->unk_914[n];
    g->func_0204037c();
}

static inline void Unk_020bdbf0_wait(MenuScreen* self, Unk_020f3618* g) {
    if (g->unk_B8 != 0) {
        data_020f35d0->unk_2C[1] = 1;
        self->goTo(61, 2, 1, 0, 1);
    } else {
        s32 a = 39;
        if (raceSetup->difficulty == 6) {
            a = 62;
            data_020f35d0->unk_2C[1] = 1;
        }
        self->goTo(a, 2, 1, 1, 1);
    }
}

static inline void Unk_020bdbf0_end(MenuScreen* self) {
    if (!data_020ffc5c->func_02095484()) {
        data_020f35d0->unk_2C[1] = 1;
        Unk_020f3618* g = data_020f3618;
        g->unk_B3 = 0;
        g->unk_B8 = 0;
        g->unk_B7 = 0;
        self->goTo(60, 2, 1, 2, 1);
    }
}

// ---- the base ----

// REVISIT: no auto-inlining here: the ROM calls the base's helpers even where they have one caller (0x020c0604,
// 0x020c0914, 0x020c0b24, ...), as in src/unk_0205c348.cpp; the pragma stands for whatever the original had.
#pragma auto_inline off

void RaceResultScreen::enter(int arg) {
    if (data_020ffca4 == 0) {
        data_020ffca4 = new Unk_020a79ac();
    }
    func_020a75d0(data_020ffca4);
    raceHudSetMenuOpen(raceHud, 1, 0, 1);
    MenuScreen::enter(arg);
    replayChosen = 0;
}

void RaceResultScreen::leave(int arg) {
    unk_BC.setShown(0);
    unk_BC.removeSprites();
    unk_110.setShown(0);
    unk_110.removeSprites();
    unk_164.setShown(0);
    unk_164.removeSprites();
    if (replayChosen != 0) {
        freshResult = 0;
    } else {
        freshResult = 1;
    }
    if (arg != 82) {
        if (carAudio == 0) {
            carAudio = new CarAudio();
        }
        carAudioReset(carAudio);
    }
    raceHudSetMenuOpen(raceHud, 0, 1, 1);
    MenuScreen::leave(arg);
}

void RaceResultScreen::updateScreen(int arg) {
    raceTrack->state->vf4(arg);
    MenuScreen::updateScreen(arg);
}
void RaceResultScreen::makeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b) {
    MenuScreen::makeMenus(a, b);
    BOOL single = raceSetup->mode == 6;
    Unk_Ptr<Unk_02090a08> to = single ? b : a;
    if (!single) {
        s32 w = func_0208a960(func_020910a4(data_020ffc08, 3).ptr, Unk_020bdbf0_text("RaceResultsTitle"));
        to.ptr->func_0209073c(func_02091010(data_020ffc08, "RaceResultsTitle", 0xf7000, 0x28000, w < 0xf8000 ? 3 : 2, 2,
                                            0, 0xfc000));
    }
    addResult(to);
    startReplay();
}

void RaceResultScreen::addResult(Unk_Ptr<Unk_02090a08> a) {
    RaceSetup* s = raceSetup;
    Unk_020ffc08* m = data_020ffc08;
    if (freshResult) {
        unlockedBefore = getUnlockedBits();
        retries = ((Unk_020b86ec*)raceHud->unk_264)->func_020b7f80();
        raceTime = raceHud->raceTime;
    }
    s32 medal = getMedal();
    RaceSetup* s2 = raceSetup;
    u32 points = getCopperReward(progression, s2->mode, s2->difficulty, s2->trackNumber, s2->environment, medal,
                               playerManager->players.size());
    if (s2->mode != 2) {
        if (medal == 1) {
            points >>= 2;
        } else if (medal == 2) {
            points >>= 1;
        } else if (medal == 0) {
            points = 0;
        }
    }
    fx32 x = 0;
    addCoppersText(a, points, &x);
    addMedalIcon(a, medal, &x);
    if (freshResult) {
        saveMedal(medal);
        if (points != 0 && index != 50) {
            Unk_020cc8b0* rec = (Unk_020cc8b0*)saveTables->tables[saveTables->profile * 3 + 2].table;
            rec->func_020cc200(points, raceSetup->mode);
        }
        saveRecord();
    }
    u32 bits = getUnlockedBits();
    if (bits != unlockedBefore) {
        addUnlockText(a, unlockedBefore, bits);
    } else if (medal == 4) {
        a.ptr->func_0209073c(func_02091010(data_020ffc08, "AuthorMedalAwarded", 0xf7000, 0x50000, 0, 2, 0, 0xfc000));
    }
    s32 mode = s->mode;
    switch (mode) {
    case 1:
    case 3:
    case 7: {
        Unk_Vec2 pos(data_020ffd40.x + x, data_020ffd40.y);
        Unk_Vec2 at(x + 0x64000, 0x40000);
        a.ptr->func_0209073c(func_02090e0c(m, 139, pos));
        unk_BC.createSprites(at, mode == 7 ? 1 : 0, 17, 0, 0, 1);
        unk_BC.setTime(raceTime);
        unk_BC.setShown(1);
        break;
    }
    case 8: {
        char buf[4];
        func_0208a344(buf, sizeof(buf), "%d", retries);
        a.ptr->func_0209073c(func_02090fa4(m, buf, x + 0xa0000, 0x40000, 1, 2, 0, 0xfc000));
        break;
    }
    case 6:
        addTrackTargets(a);
        break;
    }
}

void RaceResultScreen::addTrackTargets(Unk_Ptr<Unk_02090a08> a) {
    Unk_Vec2 text = data_020ffd38;
    Unk_Vec2 icon = data_020ffd30;
    TrackInfo* r = &raceTrack->unk_0004;
    Unk_020ffc08* m = data_020ffc08;
    if (r->unk_01 == 1) {
        text.x += 0x28000;
        icon.x += 0x28000;
        char buf[10];
        func_0208a344(buf, sizeof(buf), "%u", r->unk_50);
        a.ptr->func_0209073c(func_02090fa4(m, buf, text.x, text.y, 1, 0, 0, 0xfc000));
        a.ptr->func_0209073c(func_02090e0c(m, 135, icon));
        text.y += 0x14000;
        icon.y += 0x14000;
        func_0208a344(buf, sizeof(buf), "%u", r->unk_51);
        a.ptr->func_0209073c(func_02090fa4(m, buf, text.x, text.y, 1, 0, 0, 0xfc000));
        a.ptr->func_0209073c(func_02090e0c(m, 134, icon));
        text.y += 0x14000;
        icon.y += 0x14000;
        func_0208a344(buf, sizeof(buf), "%u", r->unk_52);
        a.ptr->func_0209073c(func_02090fa4(m, buf, text.x, text.y, 1, 0, 0, 0xfc000));
        a.ptr->func_0209073c(func_02090e0c(m, 133, icon));
    } else {
        unk_BC.createSprites(text, 0, 17, 0, 0, 1);
        unk_BC.setTime(r->goldTime);
        unk_BC.setShown(1);
        a.ptr->func_0209073c(func_02090e0c(m, 135, icon));
        text.y += 0x14000;
        icon.y += 0x14000;
        unk_110.createSprites(text, 0, 17, 0, 0, 1);
        unk_110.setTime(r->silverTime);
        unk_110.setShown(1);
        a.ptr->func_0209073c(func_02090e0c(m, 134, icon));
        text.y += 0x14000;
        icon.y += 0x14000;
        unk_164.createSprites(text, 0, 17, 0, 0, 1);
        unk_164.setTime(r->bronzeTime);
        unk_164.setShown(1);
        a.ptr->func_0209073c(func_02090e0c(m, 133, icon));
    }
}

void RaceResultScreen::addMedalIcon(Unk_Ptr<Unk_02090a08> a, u32 medal, fx32* x) {
    if (medal == 0) {
        *x += 0x28000;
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
    Unk_Vec2 pos(data_020ffd48.x + *x, data_020ffd48.y);
    a.ptr->func_0209073c(func_02090e0c(data_020ffc08, kind, pos));
}

void RaceResultScreen::addCoppersText(Unk_Ptr<Unk_02090a08> a, u32 n, fx32* x) {
    if (n == 0) {
        *x += 0x28000;
        return;
    }
    char buf[7];
    func_0208a344(buf, sizeof(buf), "%uc", n);
    a.ptr->func_0209073c(func_02090fa4(data_020ffc08, buf, *x + 0xf7000, 0x40000, 1, 2, 0, 0xfc000));
}

void RaceResultScreen::saveMedal(u32 medal) {
    if (medal == 0 || medal > 4 || index == 50) {
        return;
    }
    Unk_020cc8b0* rec = (Unk_020cc8b0*)saveTables->tables[saveTables->profile * 3 + 2].table;
    RaceSetup* s = raceSetup;
    if (s->difficulty == 6) {
        return;
    }
    u8 bits = rec->func_020cbfa8(s->mode, s->environment, s->difficulty, s->trackNumber);
    if (bits & 1) {
        return;
    }
    if (medal == 4) {
        rec->func_020cc070(3, s->mode, s->environment, s->difficulty, s->trackNumber);
    }
    if (bits & 2) {
        return;
    }
    if (medal >= 3) {
        rec->func_020cc070(0, s->mode, s->environment, s->difficulty, s->trackNumber);
    }
    if (bits & 4) {
        return;
    }
    if (medal >= 2) {
        rec->func_020cc070(1, s->mode, s->environment, s->difficulty, s->trackNumber);
    }
    if (bits & 8) {
        return;
    }
    if (medal >= 1) {
        rec->func_020cc070(2, s->mode, s->environment, s->difficulty, s->trackNumber);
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
        TrackInfo r = raceTrack->unk_0004;
        author = r.authorTime;
        gold = r.goldTime;
        silver = r.silverTime;
        bronze = r.bronzeTime;
    } else {
        TrackInfo r = raceTrack->unk_0004;
        author = r.authorTime;
        if (pl->unk_28 > 2 && playerManagerGetGhost(pl, 2)->unk_D4 != 0) {
            gold = playerManagerGetGhost(pl, 2)->unk_D4->unk_B0;
        }
        if (pl->unk_28 > 1 && playerManagerGetGhost(pl, 1)->unk_D4 != 0) {
            silver = playerManagerGetGhost(pl, 1)->unk_D4->unk_B0;
        }
        s32 k = 0;  // REVISIT: a constant 0 compares as `!= 0`; the ROM keeps `> 0` (bls)
        if (pl->unk_28 > k && playerManagerGetGhost(pl, k)->unk_D4 != 0) {
            bronze = playerManagerGetGhost(pl, k)->unk_D4->unk_B0;
        }
    }
    s32 t = raceTime;
    if (t < author) {
        return 4;
    }
    if (t < gold) {
        return 3;
    }
    if (t < silver) {
        return 2;
    }
    if (t < bronze) {
        return 1;
    }
    return 0;
}

s32 RaceResultScreen::getPlatformMedal() {
    RaceSetup* s = raceSetup;
    u32 gold, silver, bronze;
    getPlatformMedalTargets(progression, &gold, &silver, &bronze, s->mode, s->difficulty, s->trackNumber);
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
    RaceSetup* s = raceSetup;
    s32 gold, silver, bronze;
    getPuzzleMedalTargets(progression, &gold, &silver, &bronze, s->mode, s->difficulty, s->trackNumber);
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
    std::vector<Unk_020bdbf0_Rank> v(n);
    for (s32 i = 0; i < n; i++) {
        v[i].unk_08 = i;
        v[i].unk_0C = Unk_020bdbf0_hud(raceHud)->func_020c63a8(i);
        if (v[i].unk_0C == 0) {
            v[i].unk_0C = 0x7fffffff;
        }
    }
    std::sort(v.begin(), v.end());
    for (s32 i = 0; i < n; i++) {
        v[i].unk_04 = 3 - i;
        if (v[i].unk_04 < 0 || v[i].unk_0C >= data_020f3618->func_02040064()) {
            v[i].unk_04 = 0;
        }
    }
    for (s32 i = 0; i < n; i++) {
        for (s32 j = 1; j < n; j++) {
            if (i != j && v[j].unk_0C == v[i].unk_0C) {
                v[j].unk_04 = v[i].unk_04;
            }
        }
    }
    for (s32 i = 0; i < n; i++) {
        if (v[i].unk_08 == player) {
            return v[i].unk_04;
        }
    }
    return 0;
}

void RaceResultScreen::addUnlockText(Unk_Ptr<Unk_02090a08> a, s32 before, s32 after) {
    RaceSetup* s = raceSetup;
    s32 kind = s->mode;
    if (kind == 3) {
        kind = 1;
    }
    s32 level = 7;
    s32 bit = 0;
    BOOL found = FALSE;
    BOOL found2 = FALSE;
    if (s->mode == 1 || s->mode == 3) {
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
    func_0208a344(buf, sizeof(buf), Unk_020bdbf0_text("UnlockChallenges"), Unk_020bdbf0_text(levelName),
                  Unk_020bdbf0_text(kindName));
    a.ptr->func_0209073c(func_02090fa4(data_020ffc08, buf, 0xf7000, 0x50000, 0, 2, 0, 0xfc000));
}

u32 RaceResultScreen::getUnlockedBits() {
    RaceSetup* s = raceSetup;
    s32 n;
    Progression* t = progression;
    u32 bits = 0;
    s32 bit = 0;
    s32 mode = s->mode;
    if (mode == 4 || mode == 5 || mode == 2) {
        return 0;
    }
    n = 4;
    if (mode == 1 || mode == 3) {
        n = 5;
        bits |= isPlatformModeOpen(t);
        bit++;
    }
    for (s32 i = 0; i <= n; i++) {
        for (s32 j = 0; j < 3; j++) {
            bits |= (isLocked(t, s->mode, i, 0, j) ? 0 : 1) << bit;
            bit++;
        }
    }
    return bits;
}

void RaceResultScreen::saveRecord() {
    RaceSetup* s = raceSetup;
    Unk_020cc8b0* rec = (Unk_020cc8b0*)saveTables->tables[saveTables->profile * 3 + 2].table;
    s32 mode = s->mode;
    if (mode == 8) {
        s32 v = ((Unk_020b86ec*)raceHud->unk_264)->func_020b7f80();
        rec->func_020cbc9c(mode);
        rec->func_020cbd98(mode, raceHud->raceTime);
        if (rec->func_020cbe6c(mode, s->difficulty, (u8)s->trackNumber, v)) {
            unk_1A = 1;
        }
    } else {
        s32 time = raceHud->raceTime;
        BOOL best = FALSE;
        if (mode == 3 || mode == 1) {
            rec->func_020cbc9c(mode);
            rec->func_020cbd98(mode, time);
            best = rec->func_020cbf18(s->environment, s->difficulty, (u8)s->trackNumber, time);
        } else if (mode == 7) {
            rec->func_020cbc9c(mode);
            rec->func_020cbd98(mode, time);
            best = rec->func_020cbdf4(s->difficulty, (u8)s->trackNumber, time);
        } else if (mode == 6) {
            RaceTrack* r = raceTrack;
            TrackInfo* e = &r->unk_0004;
            if (e->unk_01 == 0) {
                if (s->unk_18 == 0 || s->unk_18 > time) {
                    r->unk_0004.setAuthorTime(time);
                    raceSetup->unk_18 = time;
                    best = TRUE;
                }
            } else {
                u8 v = ((Unk_020b86ec*)raceHud->unk_264)->func_020b7f80();
                if (e->unk_02 == 255 || e->unk_02 > v) {
                    e->func_020935fc(v);
                }
            }
        }
        if (best) {
            unk_1A = 1;
        }
    }
}

void RaceResultScreen::startReplay() {
    replayGhost = -1;
    if (data_020dd334 != 0) {
        s32 m = raceSetup->mode;
        if (m == 1 || m == 3 || m == 8) {
            switch (m) {
            case 1:
            case 3:
                replayGhost = 3;
                break;
            case 8:
                replayGhost = 0;
                break;
            }
            recordingManager->func_0209d690(1, 0);
            PlayerManager* pl = playerManager;
            RaceTrack* r = raceTrack;
            CameraManager* x = cameraManager;
            playerManagerGetLocalPlayer(pl)->vf4(0);
            playerManagerGetGhost(pl, replayGhost)->reset();
            playerManagerGetGhost(pl, replayGhost)->vf4(1);
            raceTrackSetFollowedPlayer(r, replayGhost + 1);
            r->unk_24A4 = 1;
            func_ov002_02115bac(r);
            playerManagerStartAll(pl);
            cameraManagerGetCamera(x, 1)->vf6();
            cameraManagerGetCamera(x, 2)->vf6();
            x->unk_2C = 0;
            x->unk_28 = 0;
        }
    }
}

void RaceResultScreen::addWinnerText(Unk_Ptr<Unk_02090a08> a, BOOL draw, const char* name) {
    Unk_020ffc08* m = data_020ffc08;
    if (draw) {
        a.ptr->func_0209073c(func_02091010(m, "HotSeatDraw", 0xf7000, 0x50000, 0, 2, 0, 0xfc000));
    } else {
        char buf[100];
        func_0208a344(buf, sizeof(buf), Unk_020bdbf0_text("HotSeatWinner"), name);
        a.ptr->func_0209073c(func_02090fa4(m, buf, 0xf7000, 0x50000, 0, 2, 0, 0xfc000));
    }
}


// ---- RaceModeResultScreen ----

RaceModeResultScreen::RaceModeResultScreen() : RaceResultScreen(0x2b) {}
void RaceModeResultScreen::makeItems(Unk_020bb914_Items* items, Unk_020bb914_15* p) {
    func_ov002_02115c18(raceTrack);
    RaceSetup* s = raceSetup;
    s32 kind = s->difficulty;
    u32 i = s->trackNumber;
    s32 next = Unk_020bdbf0_nextRace(progression, s, kind, i) ? 87 : 152;
    s32 change = kind == 6 ? 104 : 100;
    s32 retry = kind == 6 ? 87 : 88;
    items->push_back(Unk_020bb9d0("RetryButton", retry, 2, 0));
    items->push_back(Unk_020bb9d0("NextRaceButton", next, 2, 1));
    items->push_back(Unk_020bb9d0("ChangeTrackButton", change, 2, 1));
    items->push_back(Unk_020bb9d0("ViewReplayButton", 87, 0, 0));
    items->push_back(Unk_020bb9d0("MainMenuButton", 5, 2, 1));
    p->unk_10 = 5;
    p->unk_18 = FX32_CONST(20);
    p->unk_1C = FX32_CONST(29);
}

void RaceModeResultScreen::leave(int arg) {
    PlayerManager* pl = playerManager;
    RaceTrack* r = raceTrack;
    func_ov002_02115c18(r);
    if (replayGhost < pl->unk_28) {
        playerManagerGetGhost(pl, replayGhost)->vf4(0);
    }
    playerManagerGetLocalPlayer(pl)->vf4(1);
    r->unk_24A4 = 0;
    raceTrackSetFollowedPlayer(r, 0);
    switch (selected) {
    case 0:
        {
            RecordingManager* m = recordingManager;
            m->unk_14 = (CarRecording*)0;
        }
        recordingManager->func_0209d5dc();
        func_ov002_02115bac(r);
        raceTrackRestart(r, 1);
        break;
    case 1: {
        // REVISIT: declared first for the ROM's registers.
        u32 i;
        s32 kind;
        RaceSetup* s = raceSetup;
        kind = s->difficulty;
        i = s->trackNumber;
        if (Unk_020bdbf0_nextRace(progression, s, kind, i)) {
            raceSetupSetRace(s, 1, i, kind, s->environment, 3);
            recordingManager->func_0209d690(0, 0);
        }
        break;
    }
    case 3:
        replayGhost = 3;
        pl->players[0]->vf4(0);
        playerManagerGetGhost(pl, replayGhost)->reset();
        playerManagerGetGhost(pl, replayGhost)->vf4(1);
        playerManagerGetLocalPlayer(pl)->vf4(0);
        r->unk_24A4 = 2;
        raceTrackSetFollowedPlayer(r, replayGhost + 1);
        func_ov002_02115bac(r);
        replayChosen = 1;
        break;
    case 5:
        if (data_020dd334 != 0) {
            Unk_Ptr<CarRecording> q = recordingManager->unk_14;
            if (q.ptr != 0) {
                q.ptr->func_0209e46c();
            }
        }
        break;
    default:
        if (data_020dd334 != 0) {
            recordingManager->func_0209d5dc();
        }
        break;
    }
    RaceResultScreen::leave(arg);
}

// ---- PuzzleResultScreen ----

PuzzleResultScreen::PuzzleResultScreen() : RaceResultScreen(0x2c) {
    unk_18 = 1;
}
void PuzzleResultScreen::makeItems(Unk_020bb914_Items* items, Unk_020bb914_15* p) {
    func_ov002_02115c18(raceTrack);
    recordingManager->func_0209d690(1, 0);
    RaceSetup* s = raceSetup;
    s32 kind = s->difficulty;
    u32 i = s->trackNumber;
    s32 next = Unk_020bdbf0_nextIn(progression, 7, kind, i) ? 86 : 152;
    items->push_back(Unk_020bb9d0("NextPuzzleButton", next, 2, 1));
    items->push_back(Unk_020bb9d0("ModifyPuzzleButton", 86, 2, 0));
    items->push_back(Unk_020bb9d0("ChangeTrackButton", 101, 2, 1));
    items->push_back(Unk_020bb9d0("ViewReplayButton", 86, 2, 0));
    items->push_back(Unk_020bb9d0("MainMenuButton", 5, 2, 1));
    p->unk_10 = 5;
    p->unk_18 = FX32_CONST(20);
    p->unk_1C = FX32_CONST(29);
}

void PuzzleResultScreen::leave(int arg) {
    raceTrack->unk_24A4 = 0;
    PlayerManager* pl = playerManager;
    RaceTrack* r = raceTrack;
    if (replayGhost < pl->unk_28) {
        playerManagerGetGhost(pl, replayGhost)->vf4(0);
    }
    switch (selected) {
    case 0: {
        ((Unk_020bdbf0_56*)stateMachine->getState(0x56))->unk_E6 = 1;
        RaceSetup* s = raceSetup;
        s32 kind = s->difficulty;
        u32 i = s->trackNumber;
        if (Unk_020bdbf0_nextIn(progression, 7, kind, i)) {
            raceSetupSetRace(s, 7, i, kind, 3, 3);
        }
        recordingManager->func_0209d690(0, 0);
        raceTrackSetFollowedPlayer(r, 0);
        {
            RecordingManager* m = recordingManager;
            m->unk_14 = (CarRecording*)0;
        }
        recordingManager->func_0209d5dc();
        break;
    }
    case 1:
        {
            RecordingManager* m = recordingManager;
            m->unk_14 = (CarRecording*)0;
        }
        if (replayGhost < pl->unk_28) {
            playerManagerGetGhost(pl, replayGhost)->vf4(0);
        }
        playerManagerGetLocalPlayer(pl)->vf4(1);
        playerManagerGetGhost(pl, 0)->reset();
        raceTrackSetFollowedPlayer(r, 0);
        break;
    case 3: {
        RaceTrack* r2 = raceTrack;
        replayGhost = 0;
        pl->players[0]->vf4(0);
        playerManagerGetGhost(pl, replayGhost)->reset();
        playerManagerGetGhost(pl, replayGhost)->vf4(1);
        playerManagerGetLocalPlayer(pl)->vf4(0);
        r2->unk_24A4 = 2;
        raceTrackSetFollowedPlayer(r2, replayGhost + 1);
        func_ov002_02115bac(r2);
        replayChosen = 1;
        break;
    }
    }
    RaceResultScreen::leave(arg);
}

// ---- PuzzleTestResultScreen ----

PuzzleTestResultScreen::PuzzleTestResultScreen() : RaceResultScreen(0x2d) {
    unk_1B = 1;
}
void PuzzleTestResultScreen::makeItems(Unk_020bb914_Items* items, Unk_020bb914_15* p) {
    func_ov002_02115c18(raceTrack);
    p->unk_08 = 0;
}

void PuzzleTestResultScreen::onConfirmNoItem() {
    goTo(0x56, 2, 0, 0, 1);
}

// ---- PlatformResultScreen ----

PlatformResultScreen::PlatformResultScreen() : RaceResultScreen(0x2e) {}
void PlatformResultScreen::makeItems(Unk_020bb914_Items* items, Unk_020bb914_15* p) {
    func_ov002_02115c18(raceTrack);
    RaceSetup* s = raceSetup;
    s32 kind = s->difficulty;
    u32 i = s->trackNumber;
    s32 next = Unk_020bdbf0_nextIn(progression, 8, kind, i) ? 90 : 152;
    s32 change = kind == 6 ? 104 : 102;
    items->push_back(Unk_020bb9d0("RetryButton", 90, 2, 0));
    items->push_back(Unk_020bb9d0("NextPlatformButton", next, 2, 1));
    items->push_back(Unk_020bb9d0("ChangeTrackButton", change, 2, 1));
    items->push_back(Unk_020bb9d0("ViewReplayButton", 90, 0, 0));
    items->push_back(Unk_020bb9d0("MainMenuButton", 5, 2, 1));
    p->unk_10 = 5;
    p->unk_18 = FX32_CONST(20);
    p->unk_1C = FX32_CONST(29);
}

void PlatformResultScreen::leave(int arg) {
    PlayerManager* pl = playerManager;
    if (replayGhost < pl->unk_28) {
        playerManagerGetGhost(pl, replayGhost)->vf4(0);
    }
    playerManagerGetLocalPlayer(pl)->vf4(1);
    RaceTrack* r = raceTrack;
    r->unk_24A4 = 0;
    raceTrackSetFollowedPlayer(r, 0);
    switch (selected) {
    case 0:
        func_ov002_02115bac(r);
        raceTrackRestart(r, 1);
        break;
    case 1: {
        RaceSetup* s = raceSetup;
        s32 kind = s->difficulty;
        u32 i = s->trackNumber;
        if (Unk_020bdbf0_nextIn(progression, 8, kind, i)) {
            raceSetupSetRace(s, 8, i, kind, 3, 3);
        }
        RecordingManager* m = recordingManager;
        m->unk_14 = (CarRecording*)0;
        recordingManager->func_0209d5dc();
        break;
    }
    case 3:
        replayGhost = 0;
        playerManagerGetLocalPlayer(pl)->vf4(0);
        playerManagerGetGhost(pl, replayGhost)->reset();
        playerManagerGetGhost(pl, replayGhost)->vf4(1);
        r->unk_24A4 = 2;
        raceTrackSetFollowedPlayer(r, replayGhost + 1);
        func_ov002_02115bac(r);
        replayChosen = 1;
        break;
    }
    RaceResultScreen::leave(arg);
}

// ---- QuickRaceResultScreen ----

QuickRaceResultScreen::QuickRaceResultScreen() : RaceResultScreen(0x2f) {}
void QuickRaceResultScreen::makeItems(Unk_020bb914_Items* items, Unk_020bb914_15* p) {
    func_ov002_02115c18(raceTrack);
    items->push_back(Unk_020bb9d0("RetryButton", 89, 2, 0));
    if (raceSetupHasShuffledTrackLeft(raceSetup)) {
        items->push_back(Unk_020bb9d0("NextRaceButton", 89, 2, 1));
    } else {
        items->push_back(Unk_020bb9d0("NextRaceButton", 82, 0, 0));
    }
    items->push_back(Unk_020bb9d0("ViewReplayButton", 89, 0, 0));
    items->push_back(Unk_020bb9d0("MainMenuButton", 5, 2, 1));
    p->unk_10 = 4;
    p->unk_18 = FX32_CONST(18);
    p->unk_1C = FX32_CONST(30);
}

void QuickRaceResultScreen::leave(int arg) {
    PlayerManager* pl = playerManager;
    RaceTrack* r = raceTrack;
    if (arg == 82) {
        r->unk_24A4 = 1;
    } else {
        if (replayGhost < pl->unk_28) {
            playerManagerGetGhost(pl, replayGhost)->vf4(0);
        }
        playerManagerGetLocalPlayer(pl)->vf4(1);
        r->unk_24A4 = 0;
        raceTrackSetFollowedPlayer(r, 0);
    }
    switch (selected) {
    case 0:
        {
            RecordingManager* m = recordingManager;
            m->unk_14 = (CarRecording*)0;
        }
        recordingManager->func_0209d5dc();
        func_ov002_02115bac(r);
        raceTrackRestart(r, 1);
        break;
    case 1:
        if (data_020dd334 != 0) {
            recordingManager->func_0209d5dc();
        }
        break;
    case 2:
        replayGhost = 3;
        pl->players[0]->vf4(0);
        playerManagerGetGhost(pl, replayGhost)->reset();
        playerManagerGetGhost(pl, replayGhost)->vf4(1);
        r->unk_24A4 = 2;
        raceTrackSetFollowedPlayer(r, replayGhost + 1);
        func_ov002_02115bac(r);
        replayChosen = 1;
        break;
    }
    RaceResultScreen::leave(arg);
}

// REVISIT: a view of the hot seat race (class index 0x29, src/unk_020b2570.cpp): only the member this file calls.
struct HotSeatRace {
    s32 func_020b25d8();  // the winner's index, -1 for a draw
};

// ---- HotSeatResultScreen ----

HotSeatResultScreen::HotSeatResultScreen() : RaceResultScreen(0x30) {}
void HotSeatResultScreen::makeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b) {
    RaceResultScreen::makeMenus(a, b);
    GameState* o = stateMachine->getState(0x29);
    if (o != 0) {
        s32 w = ((HotSeatRace*)o)->func_020b25d8();
        char buf[256];
        if (w == -1) {
            func_0208a344(buf, sizeof(buf), Unk_020bdbf0_text("HotSeatDraw"));
        } else {
            Unk_020bdbf0_Names* n = (Unk_020bdbf0_Names*)saveTables->tables[saveTables->profile * 3].table;
            func_0208a344(buf, sizeof(buf), Unk_020bdbf0_text("HotSeatWinner"), n->unk_38[w]);
        }
        BOOL big = func_0208a960(func_020910a4(data_020ffc08, 2).ptr, buf) > 0xf2000;
        Unk_Ptr<Unk_0208fd8c> t(func_02090fa4(data_020ffc08, buf, 0xf7000, 0x40000, big ? 2 : 1, 2, 0, 0xfc000));
        a.ptr->func_0209073c(func_0208f868(t.ptr));
    }
}

void HotSeatResultScreen::makeItems(Unk_020bb914_Items* items, Unk_020bb914_15* p) {
    Unk_020f3618* g = data_020f3618;
    s32 n = g->unk_928;
    if (n == 4 || g->unk_914[++n] == -1) {
        items->push_back(Unk_020bb9d0("HotSeatNext", 152, 2, 1));
    } else {
        items->push_back(Unk_020bb9d0("HotSeatNext", 41, 2, 1));
    }
    items->push_back(Unk_020bb9d0("HotSeatRevenge", 41, 2, 1));
    items->push_back(Unk_020bb9d0("HotSeatMain", 5, 2, 1));
    p->unk_10 = 3;
    p->unk_18 = FX32_CONST(40);
    p->unk_1C = FX32_CONST(40);
}

BOOL HotSeatResultScreen::onItemChosen(u32 i) {
    Unk_020f3618* g = data_020f3618;
    s32 n = g->unk_928;
    if (i == 0) {
        n++;
    }
    g->unk_928 = n;
    raceSetup->trackNumber = g->unk_914[n];
    g->func_0204037c();
    return TRUE;
}

// ---- NetworkNextRaceScreen ----

NetworkNextRaceScreen::NetworkNextRaceScreen() : RaceResultScreen(0x32) {}
void NetworkNextRaceScreen::makeItems(Unk_020bb914_Items* items, Unk_020bb914_15* p) {
    if (data_020ffc5c->func_02095580()) {
        Unk_020f3618* g = data_020f3618;
        s32 a = 39;
        if (raceSetup->difficulty == 6) {
            a = 62;
        }
        s32 n = g->unk_928;
        s32 out = 0;
        if (n == 4 || g->unk_914[++n] == -1 || g->func_0203ff90(&out)) {
            items->push_back(Unk_020bb9d0("NextRaceButton", 152, 2, 1));
        } else if (g->unk_B8 != 0) {
            items->push_back(Unk_020bb9d0("NextRaceButton", 61, 2, 1));
        } else {
            items->push_back(Unk_020bb9d0("NextRaceButton", a, 2, 1));
        }
        items->push_back(Unk_020bb9d0("MainMenuButton", 5, 2, 1));
        p->unk_10 = 2;
        p->unk_18 = FX32_CONST(40);
        p->unk_1C = FX32_CONST(40);
    } else {
        p->unk_10 = 0;
    }
}

// The number of players (src/unk_027e0bb4.h); as an int, the loop's compare is signed.
static inline int Unk_020bdbf0_players(PlayerManager* p) {
    return p->players.size();
}

static inline BOOL Unk_020bdbf0_isIdle(Unk_020f3618* g) {
    BOOL r = TRUE;
    u8 s = g->unk_8DC.unk_0F;
    if (s != 0 && s != 2) {
        r = FALSE;
    }
    return r;
}

void NetworkNextRaceScreen::makeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b) {
    RaceResultScreen::makeMenus(a, b);
    if (!data_020ffc5c->func_02095580()) {
        clientText = func_02091010(data_020ffc08, "NetClientResult", 0x80000, 0x5a000, 1, 1, 0, 0xfc000);
        b.ptr->func_0209073c(func_0208f868(clientText.ptr));
        if (unk_24 != 0) {
            unk_24->func_0208c4d8(0);
        }
    }
    if (unk_28 != 0) {
        unk_28->func_0208c4d8(0);
    }
    Unk_020f3618* g = data_020f3618;
    if (Unk_020bdbf0_isIdle(g)) {
        s32 out = -2;
        if (g->func_0203ff90(&out)) {
            addWinnerText(a, out < 0, out >= 0 ? g->func_02041104(out)->unk_00 : "");
        }
    }
}

void NetworkNextRaceScreen::freeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b) {
    clientText = (Unk_0208fd8c*)0;
}

void NetworkNextRaceScreen::update(int arg) {
    Unk_020f3618* g = data_020f3618;
    g->func_02040f70(arg);
    updateRace(raceTrack, arg);
    g->func_02040f28(arg);
    MenuScreen::update(arg);
}

void NetworkNextRaceScreen::updateScreen(int arg) {
    MenuScreen::updateScreen(arg);
    if (!data_020ffc5c->func_02095580()) {
        Unk_020f3618* g = data_020f3618;
        if (g->unk_14[0].unk_18 & 0x80000000) {
            Unk_020bdbf0_nextPlayer(g);
            Unk_020bdbf0_wait(this, g);
        } else if (g->unk_14[0].unk_18 & 0x40000000) {
            if (data_020f35ec->vf6()) {
                goTo(63, 2, 1, 2, 1);
            } else {
                goTo(5, 2, 1, 2, 1);
            }
        }
    }
    Unk_020bdbf0_end(this);
}

BOOL NetworkNextRaceScreen::onItemChosen(u32 i) {
    Unk_020f3618* g = data_020f3618;
    if (i == 1) {
        g->func_020400b4();
    } else {
        g->func_020400a8();
        Unk_020bdbf0_nextPlayer(data_020f3618);
    }
    return TRUE;
}

// ---- NetworkRaceResultScreen ----

NetworkRaceResultScreen::NetworkRaceResultScreen() : RaceResultScreen(0x31) {}
void NetworkRaceResultScreen::makeItems(Unk_020bb914_Items* items, Unk_020bb914_15* p) {
    p->unk_10 = 0;
}
void NetworkRaceResultScreen::makeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b) {
    RaceResultScreen::makeMenus(a, b);
    Unk_020ffc08* m = data_020ffc08;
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
    Unk_020f3618* g = data_020f3618;
    BOOL idle = Unk_020bdbf0_isIdle(g);
    if (idle) {
        pos.x -= 0x46000;
        for (s32 i = 0; i < n; i++) {
            s32 points[4] = {0, 4, 6, 10};
            s32 cur = g->unk_92C[i];
            g->unk_92C[i] = cur + points[getNetworkMedal(i)];
        }
    }
    std::vector<Unk_020bdbf0_Rank> v(n);
    for (s32 i = 0; i < n; i++) {
        v[i].unk_10 = !idle;
        v[i].unk_00 = g->unk_92C[i];
        v[i].unk_08 = i;
        v[i].unk_0C = Unk_020bdbf0_hud(raceHud)->func_020c63a8(i);
        if (v[i].unk_0C == 0) {
            v[i].unk_0C = 0x7fffffff;
        }
    }
    std::sort(v.begin(), v.end());
    for (s32 k = 0; k < n; k++) {
        s32 player = v[k].unk_08;
        s32 time = Unk_020bdbf0_hud(raceHud)->func_020c63a8(player);
        times[k].createSprites(pos, 1, 0, 0, 0, 1);
        times[k].setTime(time);
        if (time == 0 || time >= g->func_02040064()) {
            times[k].setDashes(1);
        }
        if (idle) {
            char buf[64];
            func_0208a388(buf, g->func_02041104(player)->unk_00);
            u32 len = func_0208a390(buf);
            char* p = buf + len;
            while (func_0208a960(func_020910a4(data_020ffc08, 0).ptr, buf) > 0x42000) {
                if (len == 1) {
                    break;
                }
                p--;
                len--;
                *p = 0;
            }
            nameTexts[k] = func_02090fa4(m, buf, 0x1a000, ys.x, 0, 0, 0, 0xfc000);
            s32 points = g->unk_92C[player];
            func_0208a344(buf, sizeof(buf), Unk_020bdbf0_text("PointsResult"), points);
            pointsTexts[k] = func_02090fa4(m, buf, 0xf2000, ys.y, 0, 2, 0, 0xfc000);
            b.ptr->func_0209073c(func_0208f868(pointsTexts[k].ptr));
        } else {
            nameTexts[k] = func_02090fa4(m, g->func_02041104(player)->unk_00, 0x1a000, ys.x, 0, 0, 0, 0xfc000);
        }
        nameTexts[k].ptr->func_0208c494(player == playerManagerGetLocalPlayer(playerManager)->unk_50 ? (u8)4 : (u8)0);
        b.ptr->func_0209073c(func_0208f868(nameTexts[k].ptr));
        pos.y += step;
        ys.x += step;
        ys.y += step;
    }
    if (idle) {
        s32 out = -2;
        if (g->func_0203ff90(&out)) {
            addWinnerText(a, out < 0, out >= 0 ? g->func_02041104(out)->unk_00 : "");
        }
    }
    Unk_020cc8b0* rec = (Unk_020cc8b0*)saveTables->tables[saveTables->profile * 3 + 2].table;
    rec->func_020cbd98(raceSetup->mode, raceHud->raceTime);
    Unk_027e0bb4_Elem* me = playerManagerGetLocalPlayer(playerManager);
    s32 w = v[0].unk_08;
    if (w == me->unk_50) {
        rec->func_020cb9c0();
    } else {
        rec->func_020cb9ac();
    }
    if (!data_020ffc5c->func_02095580()) {
        if (unk_24 != 0) {
            unk_24->func_0208c4d8(0);
        }
    }
    if (unk_28 != 0) {
        unk_28->func_0208c4d8(0);
    }
}
void NetworkRaceResultScreen::freeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b) {
    for (int i = 0; i < 4; i++) {
        pointsTexts[i] = (Unk_0208fd8c*)0;
        nameTexts[i] = (Unk_0208fd8c*)0;
        times[i].removeSprites();
    }
}

void NetworkRaceResultScreen::update(int arg) {
    Unk_020f3618* g = data_020f3618;
    g->func_02040f70(arg);
    updateRace(raceTrack, arg);
    g->func_02040f28(arg);
    MenuScreen::update(arg);
}

void NetworkRaceResultScreen::updateScreen(int arg) {
    MenuScreen::updateScreen(arg);
    if (!data_020ffc5c->func_02095580()) {
        if (data_020f3618->unk_14[0].unk_18 & 0x20000000) {
            checkMatchWon();
        }
    }
    Unk_020bdbf0_end(this);
}

void NetworkRaceResultScreen::onConfirmNoItem() {
    data_020f3618->func_0204009c();
    checkMatchWon();
}

void NetworkRaceResultScreen::checkMatchWon() {
    Unk_020f3618* g = data_020f3618;
    Unk_020f3618_8DC* e = &g->unk_8DC;
    if (e->unk_0F == 0) {
        s32 need = e->unk_10 * 10;
        BOOL found = FALSE;
        for (int i = 0; i < Unk_020bdbf0_players(playerManager); i++) {
            if (g->unk_92C[i] >= need) {
                found = TRUE;
            }
        }
        if (found) {
            g->func_02040044();
            goTo(50, 0, 0, 0, 1);
        } else {
            Unk_020bdbf0_wait(this, g);
        }
    } else {
        goTo(50, 0, 0, 0, 1);
    }
}
