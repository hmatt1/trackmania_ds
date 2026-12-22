// NetworkGame (networkGame): the network game's state. src/network/network_game.cpp has its functions and says what its
// fields hold.
#ifndef UNK_0203FF90_H
#define UNK_0203FF90_H

#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include <vector>

#include "network_link.h"

struct PlayerView;

// A player's two direction vectors, packed to 16 bits a component.
// EVIDENCE: sendStates/storePlayerState pack the player's car matrix rows (x, y, z of two vectors, the low 16 bits
//   each, two to a word) into it; networkPlayerReceiveState unpacks them. Was Unk_020f3618_14_0C.
struct PackedDirections {
    u32 row1XY;  // EVIDENCE: packs the up vector's x and y (car matrix row 1) as two 16-bit parts. Was unk_00.
    u32 row1ZRow2X;  // EVIDENCE: packs up.z (row 1 z) and forward.x (row 2 x) as two 16-bit parts. Was unk_04.
    u32 row2YZ;  // EVIDENCE: packs the forward vector's y and z (car matrix row 2). Was unk_08.
};

// A player's state as sent in messages 4 and 5.
// EVIDENCE: the position, the PackedDirections and flags of a player's car, as sendStates sends it (message 4, or
//   the four in message 5) and the handlers store it in NetworkGame::playerStates. Was Unk_020f3618_14.
struct PackedPlayerState {
    fx32 posX;  // EVIDENCE: the car matrix's position row (sendStates/storePlayerState), placed by networkPlayerUpdate. Was unk_00.
    fx32 posY;  // EVIDENCE: as posX. Was unk_04.
    fx32 posZ;  // EVIDENCE: as posX. Was unk_08.
    PackedDirections directions;  // EVIDENCE: the car matrix's rows 1 and 2, packed (see PackedDirections). Was unk_0C.
    u32 flags;  // EVIDENCE: bits 0..7 frameCount, 8..14 wheel step, 16 done, 17 finish time bit 16, 18 paused, 23 frameSkipped, 27 braking, 28 reversing, 29..31 results/menu/next race; NetworkPlayerState::flags takes it. Was unk_18.
    u16 finishTimeLow;  // EVIDENCE: the low 16 bits of finishTime >> 5 (bit 16 in flags bit 17); networkPlayerReceiveState gives setFinishTime the whole << 5. Was unk_1C.
    PackedPlayerState() : flags(0), finishTimeLow(0) {}
};

// A player's name: up to 10 characters (cleared by 0x02041114), in 12 bytes.
// EVIDENCE: NetworkGame::names' element; setPlayerName copies a profile name in, "NetErrorLeft" and the HUD show
//   it. Was Unk_020f3618_00.
struct NetworkPlayerName {
    char unk_00[12];
};

// EVIDENCE: the network game's settings, which the host sends to the other players as message 2 (sendSettings;
//   HostSettingsWaitScreen (src/overlay3/single_card_wait_host.cpp) copies a received one here). NetworkGameSetupScreen (screen 0x37) fills
//   it from its "HotseatGameModePrefix", "HotseatTimeLimitPrefix"/"NetPoints", "HotseatEnvironmentPrefix",
//   difficulty and "HotseatOrderPrefix" choices; setupRace and NetworkRace::enter read it. Was Unk_020f3618_8DC.
struct NetworkGameSettings {
    s32 type;  // EVIDENCE: the message type, 2 (the constructor; the struct is sent whole). Was unk_00.
    u16 playerMask;  // EVIDENCE: networkLink->getPlayerMask() when the host chose; setupRace adds those players. Was unk_04.
    s8 tracks[9];  // EVIDENCE: the chosen tracks in order (sorted, random or selected; -1 none), into the menu state's list. Was unk_06.
    u8 mode;  // EVIDENCE: the game mode choice: 0 "NetRoundMode", 1 "HotseatGameModeTimeAttack", 2 "NetChampMode". Was unk_0F.
    u8 limit;  // EVIDENCE: time attack: the time limit choice + 1 (minutes: NetworkRace sets timeLeft to limit * 60 s); else the points choice + 1 ("NetPoints10".., getPointsWinner needs limit * 10). Sessions 20261217-180351 f28303 (Time Attack 1 min: 1), -182354 f115745 (3 min: 3). Was unk_10.
    u8 environment;  // EVIDENCE: the "HotseatEnvironmentPrefix" choice; setupRace sets raceSetup->environment to it. Was unk_11.
    u8 difficulty;  // EVIDENCE: the difficulty choice; setupRace sets raceSetup->difficulty (6: saved tracks; 6 in session 20261217-182354 f115745, the custom STADIUM1). Was unk_12.
    u8 unk_13;  // NOTE: nothing in src reads or writes it; never changed in the R4 sessions (20261217-180351..182354; the write history keeps value changes only).
};

struct NetworkGame;
// EVIDENCE: the type of NetworkGame::handlers' entries (onPlayerState, onAllStates, ...), each called with a
//   received message and its sender. Was Unk_020f3618_Handler.
typedef BOOL (NetworkGame::*NetworkMessageHandler)(void* msg, u32 from);

// EVIDENCE: the network game's state (README "src/network/network_game.cpp ..."): the players' names ("NetErrorLeft" shows
//   one), the four players' last states sent and received as messages 4 and 5 over networkLink, the host's settings
//   (message 2), the chosen tracks and the points; NetworkRace (state 0x27) runs receiveMessages/sendUpdate around
//   updateRace each frame; the lobby (NetworkLobbyScreen) sets inNetworkGame and downloadPlay. Made by
//   Application::start. Was Unk_020f3618.
//   Its partial views, replaced by it (V3): Was Unk_ov002_0212e598_3618.
struct NetworkGame {
    std::vector<NetworkPlayerName> names;  // EVIDENCE: getPlayerName/setPlayerName; the HUD and result screens show them. Was unk_00.
    u32 localPlayer;  // EVIDENCE: this console's player index (getLocalPlayer; the lobby sets it from wirelessLayer->getLocalPlayer()). Was unk_0C.
    u32 frameCount;  // EVIDENCE: sendUpdate adds the frames; its low byte goes into each sent state's flags. Was unk_10.
    PackedPlayerState playerStates[4];  // EVIDENCE: each player's last state, sent (message 4/5) and received. Was unk_14.
    u8 playerMask;  // EVIDENCE: the connected players: the host's networkLink->getPlayerMask(), sent to the others in message 5; checkPlayersLeft compares it. Was unk_94.
    u8 updatedMask;  // EVIDENCE: the players whose state was stored or received since the last send; message 5 carries it and receivers take only those. Was unk_95.
    std::vector<NetworkMessageHandler> handlers;  // EVIDENCE: a member function per message type (4, 5, 0x10), called by receiveMessages. Was unk_98.
    NetworkBarriers barriers;  // EVIDENCE: the NetworkBarrier table (startSync/isSynced use number 6). Was unk_A4.
    u8 unk_B0;  // NOTE: only the constructor clears it; nothing reads it; never changed in the R4 sessions.
    u8 paused;  // EVIDENCE: set by pause (PauseScreen opening in a network race), cleared by resume; sent as state flag 0x40000. Was unk_B1.
    u8 unk_B2;  // NOTE: only the constructor clears it; nothing reads it; never changed in the R4 sessions.
    u8 unk_B3;  // NOTE: cleared with downloadPlay/inNetworkGame when a network game is left (NetworkErrorScreen, NetworkWarningScreen, the network result screens, PauseScreen); nothing sets or reads it; never changed in the R4 sessions.
    u8 anyPaused;  // EVIDENCE: a player's pause flag is on (host: own or any player's in pausedMask; others: the host's); NetworkRace then goes to the pause state 80. Was unk_B4.
    u8 allFinished;  // EVIDENCE: host: every racing player (this one and the connected remote ones) has a finishTime (checkPlayersDone). Was unk_B5.
    u8 allDone;  // EVIDENCE: every connected player's Player::done (set at the finish or on retiring in a points game) is set (checkPlayersDone); NetworkRace then starts the next round. Was unk_B6.
    u8 inNetworkGame;  // EVIDENCE: set by the lobby (screen 0x35) when the game starts, cleared on leaving or on a network error; tested by ~10 files for network-race behaviour. Was unk_B7.
    u8 downloadPlay;  // EVIDENCE: the lobby's Download Play flag (NetworkLobbyScreen::isDownloadPlay "dlPlay"); Desert and Rally are offered only while clear; setupRace then goes to the file transfer state 0x3d. Was unk_B8.
    u16 pausedMask;  // EVIDENCE: a bit per player whose received state has the pause flag 0x40000. Was unk_BA.
    u16 lastPlayerMask;  // EVIDENCE: checkPlayersLeft's previous playerMask: a bit that went away shows "NetErrorLeft", then it takes playerMask; setupRace sets it. Was unk_BC.
    u16 racePlayerMask;  // EVIDENCE: setupRace sets it to the race's players (settings.playerMask); receiveMessages parks (networkPlayerPark) those of them no longer in lastPlayerMask. Was unk_BE.
    u16 remotePlayerMask;  // EVIDENCE: setupRace sets a bit for each other player it adds to raceSetup; only those players' received states are applied and updated. Was unk_C0.
    u8 frameSkipped;  // EVIDENCE: set when sendUpdate is called for more than one frame, sent as state flag 0x800000, cleared after the send. Was unk_C2.
    u8 unk_C3;  // NOTE: cleared by the constructor and reset; nothing reads it; never changed in the R4 sessions.
    u8 unk_C4;  // NOTE: as unk_C3.
    u8 mainMenuChosen;  // EVIDENCE: set by chooseMainMenu; sent as state flag 0x40000000, on which the others go to the main menu. Was unk_C5.
    u8 nextRaceChosen;  // EVIDENCE: set by chooseNextRace; sent as state flag 0x80000000, on which the others go on to the next track. Was unk_C6.
    u8 resultsConfirmed;  // EVIDENCE: set by confirmResults; the host's state carries it as flag 0x20000000; reset clears it. Was unk_C7.
    u8 unk_C8[0x10];  // NOTE: no use in src; never changed in the R4 sessions.
    u8 trackData[0x8d8 - 0xd8];  // EVIDENCE: the host's saved track, sent to the others in 0x100-byte pieces (src/network/saved_track_transfer.cpp); setupPlayerCars parses it with savedTracks->parseInfo. Was unk_D8.
    s32 trackDataSize;  // EVIDENCE: the received track's size (SavedTrackTransfer sets it from dataSize); raceTrackLoad reads that many bytes of trackData. Session 20261217-182354: 0x5a by SavedTrackTransfer::enter on the host (f115766) and update on the other console (i1 f46842), the frame trackData got STADIUM1's 0x5a bytes. Was unk_8D8.
    NetworkGameSettings settings;  // EVIDENCE: see NetworkGameSettings. Was unk_8DC.
    u32 playerCars[4];  // EVIDENCE: a car per environment for each player, a byte each (shift 0, 8, 16 by environment), passed to raceSetupAddPlayer/raceSetupSetPlayerCar. Was unk_8F0.
    u8 unk_900[0xc];  // NOTE: no use in src; never changed in the R4 sessions.
    s32 syncStateCount;  // EVIDENCE: onSyncPlayerState (message 0x10) counts it up; isSynced on the second backend passes at more than 7; reset clears it. Was unk_90C.
    u8 pauseIgnoreFrames;  // EVIDENCE: pause sets 1, resume 10; sendStates (non-host) counts it down and takes the host's pause flag into anyPaused only at 0 (session 20261217-180352 f16456..17321: 10, 9, .. by sendStates). Was unk_910.
    s32 tracks[5];  // EVIDENCE: the game's tracks (StartRaceState, screen 0x5b, copies the menu state's chosen ones in, -1 past the count); setupRace races tracks[trackIndex]. Was unk_914.
    s32 trackIndex;  // EVIDENCE: the track being raced (setupRace: raceSetup->trackNumber = tracks[trackIndex]; the result screens count it up, wrapping at 5). Was unk_928.
    s32 points[4];  // EVIDENCE: each player's points; getPointsWinner compares them with settings.limit * 10, the HUD shows the local player's. Was unk_92C.

    NetworkGame();
    // EVIDENCE: the player whose points reached settings.limit * 10 first (-1 for a tie), in the modes 0 and 2;
    //   the result screens show it as the winner. Was func_0203ff90.
    BOOL getPointsWinner(s32* out);
    void clearPoints();  // EVIDENCE: points[] = 0 (a new match after a winner). From checkMatchWon in session 20261217-181510 (f82109, f84931: points[1] 10 -> 0), on both consoles. Was func_02040044.
    // EVIDENCE: a constant 0x258000; a finish time at or above it counts as none (HUD best times, results) and
    //   NetworkRace retires the player when raceHud->raceTime reaches it. Was func_02040064.
    s32 maxRaceTime();
    void sendSettings();  // EVIDENCE: networkLink->send(&settings) (message 2); NetworkGameSetupScreen calls it. Was func_0204006c.
    // EVIDENCE: NetworkRaceResultScreen::onConfirmNoTarget: sets the flag the host's state carries as 0x20000000,
    //   on which the others' result screens go on (checkMatchWon). Host only: sessions 20261217-180351 f34196..49353
    //   (4 results), -181510 f82109, f84931. Was func_0204009c.
    void confirmResults();
    // EVIDENCE: sets nextRaceChosen (state flag 0x80000000); NetworkNextRaceScreen's "NextRaceButton" (item 0). Host only:
    //   sessions 20261217-180351 f34201..43900 (3 Next Race), -181510 f82690, f85085; never on the joining console.
    //   Was func_020400a8.
    void chooseNextRace();
    // EVIDENCE: sets mainMenuChosen (state flag 0x40000000); NetworkNextRaceScreen's "MainMenuButton" (item 1). Host only:
    //   session 20261217-180351 f49945 (the joining console showed "Please wait for the host."). Was func_020400b4.
    void chooseMainMenu();
    // EVIDENCE: sets allDone (every connected player done) and, on the host, allFinished (every racing player has a
    //   finish time); sendStates calls it first. Every race frame on both consoles (session 20261217-180351
    //   f29147..49962, 20,275 calls; -180352 19,856); allFinished first set in session 20261217-181510 at f79286 (the host
    //   retired by the end countdown, the other player had finished). Was func_020400c0.
    void checkPlayersDone();
    // EVIDENCE: the handler of message 0x10: a player's state as message 4, also counting syncStateCount (isSynced on the
    //   second backend waits for 8 of them). Never ran in the R4 local-wireless sessions (20261217-180351..182354):
    //   there the states come as messages 4/5 and isSynced passes on barrier 6; message 0x10 belongs to the second
    //   backend (WifiBackend, which never ran either). Was func_020401ac.
    BOOL onSyncPlayerState(void* msg, u32 from);
    // EVIDENCE: a player gone from playerMask shows "NetErrorLeft" with their name (on the HUD's messages), or
    //   ends the link when no longer connected. sendStates calls it every race frame (session 20261217-180351 20,275
    //   calls); in session 20261217-182354 the third player's quit took bit 2 out: lastPlayerMask 7 -> 3 at f117224
    //   (i1 f48301). Was func_02040250.
    void checkPlayersLeft();
    // EVIDENCE: raceSetupSetPlayerCar for each player from playerCars (the track's environment; saved tracks from
    //   trackData or savedTracks). Not run for a game's first stock-track race (setupRace adds the players then): the
    //   R4 calls come from NetworkNextRaceScreen on each Next Race (host 0x020beaac, other console 0x020beb26; sessions
    //   20261217-180351 f34201..43900, -180352 f19497..29195) and from SavedTrackTransfer for a saved track (0x0209850a;
    //   -182354 f115808, i1 f46899). Was func_0204037c.
    void setupPlayerCars();
    // EVIDENCE: fills raceSetup (mode 2, settings' difficulty/environment, tracks[trackIndex], raceSetupAddPlayer
    //   per player) and goes to the race (state 0x27) or a transfer first (0x3d Download Play, 0x3e saved track);
    //   StartRaceState calls it with networkLink->isHost(). Once per game on each console (sessions 20261217-180351
    //   f28979, -180352 f14291, -181510 f76797, -182354 f115766), not again for Next Race. Was func_020404ac.
    void setupRace(BOOL isHost);
    u8 isSynced();  // EVIDENCE: barrier 6 passed (or 8 messages 0x10 on the second backend); NetworkRace starts the countdown then. Session 20261217-181048: the host asked it f55350..55369 (19 frames) until the barrier passed, the other console 1 frame (f40653, it had the host's message). Was func_020406c0.
    void startSync();  // EVIDENCE: barriers.start(6); NetworkRace::enter. Was func_02040708.
    // EVIDENCE: the handler of message 4: one player's PackedPlayerState, to networkPlayerReceiveState and
    //   playerStates[from]; its pause flag into pausedMask. Host only (session 20261217-180351 f29170.., 19,667 calls;
    //   pausedMask 2 from f31216 while the other player paused). Was func_0204071c.
    BOOL onPlayerState(void* msg, u32 from);
    // EVIDENCE: the handler of message 5 (from the host): every updated player's state and playerMask. Joining
    //   consoles only (session 20261217-180352 f14459.., 19,847 calls). Was func_020407dc.
    BOOL onAllStates(void* msg, u32 from);
    // EVIDENCE: packs player playerIndex's car matrix, speed and flags into playerStates[playerIndex] (the host does it for all).
    //   Host only, each frame for each player (session 20261217-180351: 40,550 calls in 20,275 frames, two players;
    //   -182354: 7,032 in 2,344, three). Was func_020408d8.
    void storePlayerState(u32 playerIndex, PlayerView* player);
    // EVIDENCE: the host sends every player's state as message 5, the others their own as message 4
    //   (networkLink->send); then updates anyPaused. Every race frame on both consoles (session 20261217-180351 20,275
    //   calls, -180352 19,856). Was func_02040b5c.
    void sendStates(u32 frames);
    // EVIDENCE: after updateRace each frame (NetworkRace, NetworkRaceResultScreen): counts frameCount and, on the
    //   wireless backend, sendStates. Every frame from NetworkRace, the result screens and PauseScreen (call sites
    //   0x020a7ba4, 0x020be31e, 0x020bec3a, 0x021014a8; session 20261217-180351 20,275 calls). Was func_02040f28.
    void sendUpdate(u32 frames);
    // EVIDENCE: before updateRace each frame: networkLink->receive until empty, to handlers[type] or barriers; then
    //   networkPlayerUpdate for the remote players; networkPlayerPark for a race player no longer in lastPlayerMask
    //   (session 20261217-182354 every frame from f117227 once the third player quit; i1 from f48301). Was func_02040f70.
    void receiveMessages(u32 count);
    void resume();  // EVIDENCE: clears paused; PauseScreen::ready when leaving the pause. On every console whose pause screen closes, not only the pauser's (session 20261217-180351 f31158 and -180352 f16456 after the host's Resume; f32019 / f17312 after the client's Retire). Was func_020410d0.
    void pause();  // EVIDENCE: sets paused; PauseScreen::makeItems in a network race. Only on the console that pressed START (session 20261217-180351 f30732 host, -180352 f16508 client). Was func_020410e4.
    u32 getLocalPlayer();  // EVIDENCE: returns localPlayer. Was func_020410f4.
    void setLocalPlayer(u32 localPlayer_);  // EVIDENCE: the lobby passes wirelessLayer->getLocalPlayer() (0 for the host). Was func_020410fc.
    NetworkPlayerName* getPlayerName(int player);  // EVIDENCE: &names[i]. Was func_02041104.
    void setPlayerName(int player, const char* name);  // EVIDENCE: clears names[i] and copies the name. Was func_02041114.
    // EVIDENCE: drains the queued messages, resets the states, handlers (4, 5, 0x10), flags and barrier 6;
    //   NetworkRace::enter calls it at the start of a race (each race: session 20261217-180351 f29145..44107, 4 races).
    //   Was func_02041170.
    void reset();
};

extern "C" NetworkGame* networkGame;

#endif
