// 0x02042a10..0x020437a0 (.text), 0x020dd35c..0x020dd388 (.data), 0x020f362c..0x020f3638 (.bss, cardBackup,
// ownerInfo, stateMachine): one translation unit, Thumb.
//
// StateMachine's constructor, destructor (and vtable) and 0x02042b70, which creates the 108 classes declared here
// (src/core/state_machine.h; its other functions are in src/core/state_machine.cpp, a file of its own: the compiler would inline
// 0x020429fc into 0x02042b70 if they were in one). It ends with the std::vector copies the constructor needs. The
// object's functions come in the reverse of their order here.
// Names are placeholders (an address, a vtable slot or an offset) except where an EVIDENCE comment says otherwise.
#include <nitro/types.h>
#include <vector>

#include <nitro/code32.h>
#include "race_state.h"
#include "state_machine.h"
#include "brightness_fade.h"
#include "application.h"
#include <nitro/codereset.h>

// V4: shared header for main module base screen classes
#include "menu_screen.h"

// ---- what the unit uses from elsewhere (dsd's names) ----

// The classes 0x02042b70 creates (src/core/boot_state.cpp has BootState). Each one's base is what its
// constructor calls (or, inlined, the vtable it stores first); the ones in between are named after their
// constructors. A class declares the virtual functions of GameState whose vtable slots differ from its base's
// vtable. Fields are not declared, except as one array up to the size 0x02042b70 allocates; the classes in between
// declare none.
#define VF2 virtual void load(u32 flags)
#define VF3 virtual void enter(int arg)
#define VF4 virtual void update(int arg)
#define VF5 virtual void leave(int arg)
#define VF6 virtual void unload(u32 flags)

// Overlay 3 base screen classes declared locally (matching vtable layout: only virtual functions
// that differ from the immediate base's vtable are declared; no data members).
// constructor 0x02112a20; vtable 0x02124b74
// EVIDENCE: FrontEndScreen: the base of overlay 3's front-end screens (78 classes).
//   Was Unk_ov003_02112a20.
struct FrontEndScreen : GameState {
    virtual void load(u32 flags);
    virtual void enter(int prevState);
    virtual void update(int frames);
    virtual void leave(int nextState);
    virtual void unload(u32 flags);
};
// constructor 0x0211113c; vtable 0x02124ac0
// EVIDENCE: FrontEndMenuScreen: the front-end screens with a menu of items (50 classes).
//   Was Unk_ov003_0211113c.
struct FrontEndMenuScreen : FrontEndScreen {
    virtual void enter(int prevState);
    virtual void leave(int nextState);
};
// constructor 0x0211fbb0; vtable 0x02126c74
// EVIDENCE: FrontEndSavedTrackScreen: the list of the saved tracks, twin of SavedTrackScreen.
//   Was FrontEndSavedTrackScreen.
struct FrontEndSavedTrackScreen : FrontEndMenuScreen {
    virtual void enter(int prevState);
    virtual void leave(int nextState);
};
// constructor 0x02118444; vtable 0x02125508
// EVIDENCE: ShopListScreen: the base of the shop's lists (0x7e..0x86).
//   Was Unk_ov003_02118444.
struct ShopListScreen : FrontEndMenuScreen {
    virtual void leave(int nextState);
};

// The following intermediate base classes are declared here (their full definitions are in overlay3/ source files).
// These declare only virtual functions that differ from their immediate base's vtable; no data members.

// constructor 0x020d0734; vtable 0x020e4efc
// EVIDENCE: ShopBlockListScreen: the shop's block lists (0x7e..0x80), on ShopListScreen: addShopItem adds
//   blocks of the current environment (progression's records), price "%dc", leads to 0x79/0x7a/0x98.
//   Was Unk_ov003_020d0734.
struct ShopBlockListScreen : ShopListScreen {
    virtual void enter(int prevState);
    virtual void update(int frames);
    virtual void leave(int nextState);
};
// constructor 0x0211e1b0; vtable 0x021268ac
// EVIDENCE: ShopSkinListScreen: the shop's skin lists (0x81..0x83), on ShopListScreen: shows the model of
//   item i's skin of the car and turns the camera around it. Was Unk_ov003_0211e1b0.
struct ShopSkinListScreen : ShopListScreen {
    virtual void enter(int prevState);
    virtual void update(int frames);
    virtual void leave(int nextState);
};
// constructor 0x0210e594; vtable 0x02124984
// EVIDENCE: CarViewerScreen: the screen base that shows a car's model on the top screen, base of
//   VehicleSelectScreen. Was Unk_ov003_0210e594.
struct CarViewerScreen : GameState {
    virtual void enter(int prevState);
    virtual void update(int frames);
    virtual void leave(int nextState);
};
// constructor 0x0210c048; vtable 0x02124100
// EVIDENCE: ScrollingTextScreen: a front-end screen whose texts scroll up (credits derive from it).
//   Was Unk_ov003_0210c048.
struct ScrollingTextScreen : FrontEndScreen {
    virtual void enter(int prevState);
    virtual void leave(int nextState);
};
// constructor 0x02103314; vtable 0x0212270c
// EVIDENCE: ChallengeSelectScreen: the base of challenge select screens. Was Unk_ov003_02103314.
struct ChallengeSelectScreen : FrontEndMenuScreen {
    virtual void enter(int prevState);
    virtual void leave(int nextState);
};

// Leaf classes (created by 0x02042b70) with their full size:
 // constructor 0x02111a98 (from profile_menu.cpp)
// EVIDENCE: ProfileMenuScreen: the profile management screen. Was Unk_ov003_02111a98.
struct ProfileMenuScreen : FrontEndMenuScreen {
    ProfileMenuScreen(); VF5; u8 unk_10[0xe8 - 0x10];
};
// constructor 0x02116b54 (from statistics_menu.cpp)
// EVIDENCE: StatisticsMenuScreen: the statistics screen. Was Unk_ov003_02116b54.
struct StatisticsMenuScreen : FrontEndMenuScreen {
    StatisticsMenuScreen(); u8 unk_10[0xe8 - 0x10];
};

struct ModeSwitchState : GameState { ModeSwitchState(); VF3; VF4; VF5; u8 unk_10[0x24 - 0x10]; };
struct NetworkFileTransfer : GameState { NetworkFileTransfer(); VF3; VF4; VF5; u8 unk_10[0x5c - 0x10]; };
struct SplashScreen : GameState { SplashScreen(); VF3; VF4; VF5; u8 unk_10[0x30 - 0x10]; };
struct LoadSaveState : GameState { LoadSaveState(); VF3; VF4; };
struct FrontEndEntryState : GameState { FrontEndEntryState(); VF3; VF4; VF5; };
struct NameEntryScreen : FrontEndScreen { NameEntryScreen(); VF3; VF5; u8 unk_10[0x8c - 0x10]; };
struct NetworkRace : RaceState { NetworkRace(); VF3; VF4; u8 unk_48[0x64 - 0x48]; };
struct NetworkRaceResultScreen : MenuScreen { NetworkRaceResultScreen(); VF3; VF4; VF5; u8 unk_10[0x334 - 0x10]; };
struct NetworkNextRaceScreen : MenuScreen { NetworkNextRaceScreen(); VF3; VF4; VF5; u8 unk_10[0x1c8 - 0x10]; };
struct PauseScreen : MenuScreen { PauseScreen(); VF3; VF5; u8 unk_10[0xc0 - 0x10]; };
struct YesNoQueryScreen : MenuScreen { YesNoQueryScreen(); VF3; u8 unk_10[0x2c8 - 0x10]; };
struct EditorMessageScreen : MenuScreen { EditorMessageScreen(); VF3; VF4; VF5; u8 unk_10[0x4c4 - 0x10]; };
struct TrackEditor : RaceState { TrackEditor(); VF3; VF4; VF5; VF6; u8 unk_48[0x130 - 0x48]; };
struct ClearAllQueryScreen : MenuScreen { ClearAllQueryScreen(); VF4; u8 unk_10[0xb4 - 0x10]; };
struct TrackSettingsScreen : MenuScreen { TrackSettingsScreen(); VF4; VF5; u8 unk_10[0x10c - 0x10]; };
struct TrackCheckScreen : MenuScreen { TrackCheckScreen(); VF3; u8 unk_10[0xc4 - 0x10]; };
struct QuitSaveQueryScreen : MenuScreen { QuitSaveQueryScreen(); VF3; VF4; u8 unk_10[0xb8 - 0x10]; };
struct QuitQueryScreen : MenuScreen { QuitQueryScreen(); VF3; VF4; u8 unk_10[0xb8 - 0x10]; };
struct LoadConfirmScreen : MenuScreen { LoadConfirmScreen(); VF3; VF4; u8 unk_10[0xb8 - 0x10]; };
struct SaveGhostQueryScreen : GameState { SaveGhostQueryScreen(); VF3; VF4; VF5; u8 unk_10[0x18 - 0x10]; };
struct SaveGhostScreen : SavedTrackScreen { SaveGhostScreen(); VF3; u8 unk_10[0x3cc - 0x10]; };
struct SaveTrackScreen : SavedTrackScreen { SaveTrackScreen(); VF3; VF5; u8 unk_10[0x3cc - 0x10]; };
struct LoadTrackScreen : SavedTrackScreen { LoadTrackScreen(); VF3; VF5; u8 unk_10[0x3cc - 0x10]; };
struct FileNameEntryScreen : MenuScreen { FileNameEntryScreen(); VF3; VF5; u8 unk_10[0xe8 - 0x10]; };
struct NameAlreadyUsedScreen : MenuScreen { NameAlreadyUsedScreen(); u8 unk_10[0xb4 - 0x10]; };
struct InsufficientSpaceScreen : MenuScreen { InsufficientSpaceScreen(); u8 unk_10[0xb4 - 0x10]; };
struct OverwriteQueryScreen : MenuScreen { OverwriteQueryScreen(); VF3; VF5; u8 unk_10[0xd4 - 0x10]; };
struct RaceModeRace : RaceState { RaceModeRace(); VF3; VF4; };
struct GhostSelectScreen : MenuScreen { GhostSelectScreen(); VF3; VF4; VF5; u8 unk_10[0xb8 - 0x10]; };
struct QuickRace : RaceState { QuickRace(); VF3; VF4; };
struct PlatformRace : RaceState { PlatformRace(); VF3; VF4; u8 unk_48[0x50 - 0x48]; };
struct HotSeatRace : RaceState { HotSeatRace(); VF3; VF4; VF6; u8 unk_48[0x94 - 0x48]; };
struct HotSeatResultScreen : MenuScreen { HotSeatResultScreen(); VF3; VF5; u8 unk_10[0x1c4 - 0x10]; };
struct RaceModeResultScreen : MenuScreen { RaceModeResultScreen(); VF3; VF5; u8 unk_10[0x1c4 - 0x10]; };
struct PuzzleResultScreen : MenuScreen { PuzzleResultScreen(); VF3; VF5; u8 unk_10[0x1c4 - 0x10]; };
struct PlatformResultScreen : MenuScreen { PlatformResultScreen(); VF3; VF5; u8 unk_10[0x1c4 - 0x10]; };
struct QuickRaceResultScreen : MenuScreen { QuickRaceResultScreen(); VF3; VF5; u8 unk_10[0x1c4 - 0x10]; };
struct EditorTestResultScreen : MenuScreen { EditorTestResultScreen(); VF3; VF5; u8 unk_10[0x1c4 - 0x10]; };
struct QuickRaceDoneScreen : MenuScreen { QuickRaceDoneScreen(); VF3; VF5; u8 unk_10[0x1b8 - 0x10]; };
struct NetworkLobbyScreen : FrontEndScreen { NetworkLobbyScreen(); VF3; VF5; u8 unk_10[0x18c - 0x10]; };
struct NetworkErrorScreen : FrontEndScreen { NetworkErrorScreen(); u8 unk_10[0x58 - 0x10]; };
struct HostSettingsWaitScreen : FrontEndScreen { HostSettingsWaitScreen(); u8 unk_10[0x58 - 0x10]; };
struct DownloadCompleteScreen : FrontEndScreen { DownloadCompleteScreen(); u8 unk_10[0x58 - 0x10]; };
struct StartRaceState : GameState { StartRaceState(); VF3; VF4; };
struct SoundOptionsScreen : FrontEndScreen { SoundOptionsScreen(); VF3; VF5; u8 unk_10[0x60 - 0x10]; };
struct DataShareConfirmScreen : FrontEndMenuScreen { DataShareConfirmScreen(); u8 unk_10[0x1f0 - 0x10]; };
struct ShareHostScreen : FrontEndSavedTrackScreen { ShareHostScreen(); VF3; VF5; u8 unk_10[0x3e0 - 0x10]; };
struct SendTrackScreen : FrontEndScreen { SendTrackScreen(); VF3; VF5; u8 unk_10[0x8c - 0x10]; };
struct ReceiveTrackScreen : FrontEndScreen { ReceiveTrackScreen(); VF3; VF5; u8 unk_10[0x11c - 0x10]; };
struct MultiplayerRecordsScreen : FrontEndScreen { MultiplayerRecordsScreen(); u8 unk_10[0xb0 - 0x10]; };
struct MultiCardPlayMenuScreen : FrontEndMenuScreen { MultiCardPlayMenuScreen(); u8 unk_10[0xe8 - 0x10]; };
struct NetworkGameSetupScreen : FrontEndScreen { NetworkGameSetupScreen(); VF3; u8 unk_10[0x98 - 0x10]; };
struct NetworkWarningScreen : FrontEndScreen { NetworkWarningScreen(); VF3; VF5; u8 unk_10[0x60 - 0x10]; };
struct ShareMenuScreen : FrontEndMenuScreen { ShareMenuScreen(); VF3; VF5; u8 unk_10[0xfc - 0x10]; };
struct ShareNameEntryScreen : FrontEndScreen { ShareNameEntryScreen(); VF3; VF5; u8 unk_10[0x8c - 0x10]; };
struct SavedTrackTransfer : GameState { SavedTrackTransfer(); VF3; VF4; VF5; u8 unk_10[0x50 - 0x10]; };
struct MultiplayerMenuScreen : FrontEndMenuScreen { MultiplayerMenuScreen(); VF3; u8 unk_10[0xe8 - 0x10]; };
struct MultiplayerChallengeSelectScreen : FrontEndScreen { MultiplayerChallengeSelectScreen(); VF3; VF5; u8 unk_10[0x78 - 0x10]; };
struct HotSeatSetupScreen : FrontEndScreen { HotSeatSetupScreen(); VF3; VF5; u8 unk_10[0x94 - 0x10]; };
struct HotSeatPlayersScreen : FrontEndScreen { HotSeatPlayersScreen(); VF3; VF5; u8 unk_10[0x88 - 0x10]; };
struct MessageScreen : FrontEndScreen { MessageScreen(); VF5; u8 unk_10[0x468 - 0x10]; };
struct MainMenuScreen : FrontEndMenuScreen { MainMenuScreen(); VF3; VF5; u8 unk_10[0xe8 - 0x10]; };
struct SoloMenuScreen : FrontEndMenuScreen { SoloMenuScreen(); u8 unk_10[0xe8 - 0x10]; };
struct ShopMenuScreen : FrontEndMenuScreen { ShopMenuScreen(); u8 unk_10[0xe8 - 0x10]; };
struct ShopPurchaseConfirmScreen : FrontEndMenuScreen { ShopPurchaseConfirmScreen(); VF3; u8 unk_10[0x1f4 - 0x10]; };
struct ShopInsufficientFundsScreen : FrontEndScreen { ShopInsufficientFundsScreen(); VF3; u8 unk_10[0x5c - 0x10]; };
struct ShopTracksEnvironmentScreen : FrontEndMenuScreen { ShopTracksEnvironmentScreen(); VF3; VF5; u8 unk_10[0xe8 - 0x10]; };
struct ShopBlocksEnvironmentScreen : FrontEndMenuScreen { ShopBlocksEnvironmentScreen(); VF3; VF5; u8 unk_10[0xe8 - 0x10]; };
struct ShopSkinsEnvironmentScreen : FrontEndMenuScreen { ShopSkinsEnvironmentScreen(); VF3; VF5; u8 unk_10[0xe8 - 0x10]; };
struct ShopTracksStadiumScreen : ShopListScreen { ShopTracksStadiumScreen(); u8 unk_10[0xe8 - 0x10]; };
struct ShopTracksDesertScreen : ShopListScreen { ShopTracksDesertScreen(); u8 unk_10[0xe8 - 0x10]; };
struct ShopTracksRallyScreen : ShopListScreen { ShopTracksRallyScreen(); u8 unk_10[0xe8 - 0x10]; };
struct ShopBlocksStadiumScreen : ShopBlockListScreen { ShopBlocksStadiumScreen(); u8 unk_10[0x138 - 0x10]; };
struct ShopBlocksDesertScreen : ShopBlockListScreen { ShopBlocksDesertScreen(); u8 unk_10[0x138 - 0x10]; };
struct ShopBlocksRallyScreen : ShopBlockListScreen { ShopBlocksRallyScreen(); u8 unk_10[0x138 - 0x10]; };
struct ShopSkinsStadiumScreen : ShopSkinListScreen { ShopSkinsStadiumScreen(); u8 unk_10[0x134 - 0x10]; };
struct ShopSkinsDesertScreen : ShopSkinListScreen { ShopSkinsDesertScreen(); u8 unk_10[0x134 - 0x10]; };
struct ShopSkinsRallyScreen : ShopSkinListScreen { ShopSkinsRallyScreen(); u8 unk_10[0x134 - 0x10]; };
struct RaceStatisticsScreen : FrontEndScreen { RaceStatisticsScreen(); VF3; VF5; u8 unk_10[0x5c - 0x10]; };
struct PuzzleStatisticsScreen : FrontEndScreen { PuzzleStatisticsScreen(); VF3; VF5; u8 unk_10[0x5c - 0x10]; };
struct PlatformStatisticsScreen : FrontEndScreen { PlatformStatisticsScreen(); VF3; VF5; u8 unk_10[0x5c - 0x10]; };
struct PerformanceStatisticsScreen : FrontEndScreen { PerformanceStatisticsScreen(); VF3; VF5; u8 unk_10[0x5c - 0x10]; };
struct ProfileSelectScreen : FrontEndMenuScreen { ProfileSelectScreen(); VF3; VF5; u8 unk_10[0x3ec - 0x10]; };
struct ProfileSlotMenuScreen : FrontEndMenuScreen { ProfileSlotMenuScreen(); VF3; u8 unk_10[0xec - 0x10]; };
struct VehicleSelectScreen : CarViewerScreen { VehicleSelectScreen(); VF3; VF4; VF5; u8 unk_10[0xa0 - 0x10]; };
struct EditorMenuScreen : FrontEndMenuScreen { EditorMenuScreen(); VF3; u8 unk_10[0xe8 - 0x10]; };
struct LoadChallengeScreen : FrontEndSavedTrackScreen { LoadChallengeScreen(); VF3; u8 unk_10[0x3dc - 0x10]; };
struct TimeOfDayMenuScreen : FrontEndMenuScreen { TimeOfDayMenuScreen(); u8 unk_10[0xe8 - 0x10]; };
struct RaceDifficultySelectScreen : FrontEndMenuScreen { RaceDifficultySelectScreen(); u8 unk_10[0xec - 0x10]; };
struct PuzzleDifficultySelectScreen : FrontEndMenuScreen { PuzzleDifficultySelectScreen(); u8 unk_10[0xec - 0x10]; };
struct PlatformDifficultySelectScreen : FrontEndMenuScreen { PlatformDifficultySelectScreen(); u8 unk_10[0xec - 0x10]; };
struct RaceEnvironmentSelectScreen : FrontEndMenuScreen { RaceEnvironmentSelectScreen(); u8 unk_10[0xec - 0x10]; };
struct PuzzleEnvironmentSelectScreen : FrontEndMenuScreen { PuzzleEnvironmentSelectScreen(); u8 unk_10[0xec - 0x10]; };
struct PlatformEnvironmentSelectScreen : FrontEndMenuScreen { PlatformEnvironmentSelectScreen(); u8 unk_10[0xec - 0x10]; };
struct EditorEnvironmentSelectScreen : FrontEndMenuScreen { EditorEnvironmentSelectScreen(); u8 unk_10[0xec - 0x10]; };
struct RaceChallengeSelectScreen : ChallengeSelectScreen { RaceChallengeSelectScreen(); u8 unk_10[0x258 - 0x10]; };
struct PuzzleChallengeSelectScreen : ChallengeSelectScreen { PuzzleChallengeSelectScreen(); u8 unk_10[0x258 - 0x10]; };
struct PlatformChallengeSelectScreen : ChallengeSelectScreen { PlatformChallengeSelectScreen(); u8 unk_10[0x258 - 0x10]; };
struct OptionsMenuScreen : FrontEndMenuScreen { OptionsMenuScreen(); VF3; VF5; u8 unk_10[0xec - 0x10]; };
struct ControlOptionsScreen : FrontEndScreen { ControlOptionsScreen(); VF3; VF5; u8 unk_10[0x74 - 0x10]; };
struct LanguageSelectScreen : FrontEndScreen { LanguageSelectScreen(); VF3; u8 unk_10[0x64 - 0x10]; };
struct DisplayOptionsScreen : FrontEndScreen { DisplayOptionsScreen(); VF3; VF5; u8 unk_10[0x6c - 0x10]; };
struct SaveScreen : GameState { SaveScreen(); VF3; VF4; VF5; u8 unk_10[0x38 - 0x10]; };
struct DeleteDataMenuScreen : FrontEndMenuScreen { DeleteDataMenuScreen(); u8 unk_10[0xe8 - 0x10]; };
struct DeleteDataScreen : FrontEndMenuScreen { DeleteDataScreen(); VF3; u8 unk_10[0xf8 - 0x10]; };
struct CreditsScreen : ScrollingTextScreen { CreditsScreen(); VF4; u8 unk_10[0x8c - 0x10]; };

void StateMachine::createStates() {
    addState(new BootState);
    addState(new ModeSwitchState);
    addState(new NetworkFileTransfer);
    addState(new SplashScreen);
    addState(new LoadSaveState);
    addState(new FrontEndEntryState);
    addState(new NameEntryScreen);
    application->switchToOverlay2();
    addState(new NetworkRace);
    addState(new NetworkRaceResultScreen);
    addState(new NetworkNextRaceScreen);
    addState(new PauseScreen);
    addState(new YesNoQueryScreen);
    addState(new EditorMessageScreen);
    addState(new TrackEditor);
    addState(new ClearAllQueryScreen);
    addState(new TrackSettingsScreen);
    addState(new TrackCheckScreen);
    addState(new QuitSaveQueryScreen);
    addState(new QuitQueryScreen);
    addState(new LoadConfirmScreen);
    addState(new SaveGhostQueryScreen);
    addState(new SaveGhostScreen);
    addState(new SaveTrackScreen);
    addState(new LoadTrackScreen);
    addState(new FileNameEntryScreen);
    addState(new NameAlreadyUsedScreen);
    addState(new InsufficientSpaceScreen);
    addState(new OverwriteQueryScreen);
    addState(new RaceModeRace);
    addState(new GhostSelectScreen);
    addState(new QuickRace);
    addState(new PlatformRace);
    addState(new HotSeatRace);
    addState(new HotSeatResultScreen);
    addState(new RaceModeResultScreen);
    addState(new PuzzleResultScreen);
    addState(new PlatformResultScreen);
    addState(new QuickRaceResultScreen);
    addState(new EditorTestResultScreen);
    addState(new QuickRaceDoneScreen);
    application->switchToOverlay3();
    addState(new NetworkLobbyScreen);
    addState(new NetworkErrorScreen);
    addState(new HostSettingsWaitScreen);
    addState(new DownloadCompleteScreen);
    addState(new StartRaceState);
    addState(new SoundOptionsScreen);
    addState(new DataShareConfirmScreen);
    addState(new ShareHostScreen);
    addState(new SendTrackScreen);
    addState(new ReceiveTrackScreen);
    addState(new MultiplayerRecordsScreen);
    addState(new MultiCardPlayMenuScreen);
    addState(new NetworkGameSetupScreen);
    addState(new NetworkWarningScreen);
    addState(new ShareMenuScreen);
    addState(new ShareNameEntryScreen);
    addState(new SavedTrackTransfer);
    addState(new MultiplayerMenuScreen);
    addState(new MultiplayerChallengeSelectScreen);
    addState(new HotSeatSetupScreen);
    addState(new HotSeatPlayersScreen);
    addState(new MessageScreen);
    addState(new MainMenuScreen);
    addState(new SoloMenuScreen);
    addState(new ShopMenuScreen);
    addState(new ShopPurchaseConfirmScreen);
    addState(new ShopInsufficientFundsScreen);
    addState(new ShopTracksEnvironmentScreen);
    addState(new ShopBlocksEnvironmentScreen);
    addState(new ShopSkinsEnvironmentScreen);
    addState(new ShopTracksStadiumScreen);
    addState(new ShopTracksDesertScreen);
    addState(new ShopTracksRallyScreen);
    addState(new ShopBlocksStadiumScreen);
    addState(new ShopBlocksDesertScreen);
    addState(new ShopBlocksRallyScreen);
    addState(new ShopSkinsStadiumScreen);
    addState(new ShopSkinsDesertScreen);
    addState(new ShopSkinsRallyScreen);
    addState(new ProfileMenuScreen);
    addState(new StatisticsMenuScreen);
    addState(new RaceStatisticsScreen);
    addState(new PuzzleStatisticsScreen);
    addState(new PlatformStatisticsScreen);
    addState(new PerformanceStatisticsScreen);
    addState(new ProfileSelectScreen);
    addState(new ProfileSlotMenuScreen);
    addState(new VehicleSelectScreen);
    addState(new EditorMenuScreen);
    addState(new LoadChallengeScreen);
    addState(new TimeOfDayMenuScreen);
    addState(new RaceDifficultySelectScreen);
    addState(new PuzzleDifficultySelectScreen);
    addState(new PlatformDifficultySelectScreen);
    addState(new RaceEnvironmentSelectScreen);
    addState(new PuzzleEnvironmentSelectScreen);
    addState(new PlatformEnvironmentSelectScreen);
    addState(new EditorEnvironmentSelectScreen);
    addState(new RaceChallengeSelectScreen);
    addState(new PuzzleChallengeSelectScreen);
    addState(new PlatformChallengeSelectScreen);
    addState(new OptionsMenuScreen);
    addState(new ControlOptionsScreen);
    addState(new LanguageSelectScreen);
    addState(new DisplayOptionsScreen);
    addState(new SaveScreen);
    addState(new DeleteDataMenuScreen);
    addState(new DeleteDataScreen);
    addState(new CreditsScreen);
}

// REVISIT: the three pointers are defined in this order only because the size sort's shuffle of equal-sized items
// then gives the ROM's (362c, 3630, 3634).

// The one StateMachine, made by Application::start (src/core/application.cpp).
// EVIDENCE: stateMachine: the one StateMachine (src/core/state_machine.h). Was data_020f3634.
StateMachine* stateMachine;

// The save data's backup object (src/io/game_card_backup.cpp's CardBackup; its base BackupHolder keeps this pointing
// at it). REVISIT: owner picked, not shown. Not src/io/save_tables_load.cpp's, though its save tables use it: it follows the
// 11-byte saveTextBuffer, and in one object the size sort would put the 4-byte word first. So it is in an object
// after the buffer's and up to this one (unk_02042750.o, unk_0204279c.o, unk_0204288c.o or this), none of which
// refers to it (its users are the save tables, src/io/game_card_backup.cpp and SaveScreen); each choice links to the same
// bytes, so only the original's source or map would decide. It stands here with the next interface pointers.
struct CardBackupBase;
// EVIDENCE: points at the CardBackup (BackupHolder sets it); the save tables size, read and write the card through it.
//   Was data_020f362c.
CardBackupBase* cardBackup;

// The console's owner settings (src/core/owner_info.cpp's object; its base OwnerInfoHolder keeps this pointing at it).
// REVISIT: owner picked, not shown: it is in cardBackup's object or a later one up to this one (unk_02042750.o,
// unk_0204279c.o, unk_0204288c.o or this; not src/io/save_tables_load.cpp, whose 11-byte saveTextBuffer the size sort would
// put after it). None of them refers to it (its users are src/core/owner_info.cpp, the text table, TrackInfo, the name
// texts and ProfileSelectScreen), and each choice links to the same bytes: only the original's source or map would
// decide.
struct OwnerInfoBase;
OwnerInfoBase* ownerInfo;

StateMachine::StateMachine() : current(NULL), pending(NULL), frontEndLoadCount(0), raceLoadCount(0) {
    stateMasks.resize(0x99);
    states.resize(0x99);
    for (int i = 0; i < 0x99; i++) {
        stateMasks[i] = 0xffffffff;
    }
    createStates();
    current = states[0];
}

StateMachine::~StateMachine() {
    for (std::vector<GameState*>::iterator it = states.begin(); it != states.end(); ++it) {
        delete *it;
        *it = NULL;
    }
}
