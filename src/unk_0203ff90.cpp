// 0x0203ff90..0x020416bc (.text), 0x020dd228..0x020dd29c (.data), 0x020da114..0x020da12c (.rodata), 0x020f3618 (.bss,
// networkGame): one translation unit. All of it is ARM code. NetworkBarrier and its table NetworkBarriers, which come next in the ROM, are two more
// files (unk_020416bc.cpp, unk_02041998.cpp).
//
// NetworkGame (networkGame, created by Application::start) is the network game's state: the four players' last
// positions and flags (playerStates, sent and received as message types 4 and 5), their names (names), a table of member
// functions that handle each message type (handlers), and a table of objects (NetworkBarrier) that wait until every
// player has answered a message (barriers). Messages go through networkLink.
// Names (batch 19) carry their evidence in src/unk_0203ff90.h; the rest are placeholders. setBit (sets bit i to b),
// s_shifts (shift amounts), the messages' type.
#include <nitro/types.h>
#include <nitro/fx/fx.h>
#include <string.h>

#include <vector>

#include "unk_0203ff90.h"
#include "unk_020416bc.h"
#include "unk_02042600.h"
#include "unk_02042aa4.h"
#include "unk_0208a344.h"
#include "unk_020935ac.h"
#include "unk_020ffbe0.h"
#include "unk_020ffc58.h"
#include "unk_ov002_0212e5c0.h"

#include <nitro/code32.h>

// The network game's state, made by Application::start (src/unk_0203df5c.cpp).
// EVIDENCE: the one NetworkGame (see src/unk_0203ff90.h). Was data_020f3618.
NetworkGame* networkGame;
// REVISIT: an unused static (the link drops it) that keeps the file's .data/.rodata in the ROM's order with
// networkGame in the size sort's batch: any item of 1..6 bytes right after it does (a simulator of the sort).
static int s_unused_order;

// ---- what the unit uses from elsewhere (dsd's names) ----

extern "C" {
void MTX_Identity43_(MtxFx43* pDst);
}

// A player's transform: two direction vectors and the position.
// EVIDENCE: a view of CameraTarget (src/unk_02097eb0.h): what getPlayerCarMatrix (0x021108fc) returns. Was Unk_ov002_021108fc.
struct CameraTargetView {
    u8 unk_00[0xc];
    VecFx32 row1;  // EVIDENCE: the matrix's row 1 (offset 0xC of a MtxFx43; RowMtx43::row1). Was unk_0C.
    VecFx32 row2;  // EVIDENCE: the matrix's row 2 (offset 0x18; RowMtx43::row2). Was unk_18.
    VecFx32 position;  // EVIDENCE: the matrix's row 3 (offset 0x24), the car's position. Was unk_24.
};

#include "unk_027e0bb4.h"

// REVISIT: src/unk_020b1454.h has the class; only its member is declared here (that header's includes are big).
struct HudMessages {
    void showMessage(const char* text, u8 flag, s32 frames);
};

extern "C" {

void networkPlayerReceiveState(PlayerView* self, void* pos);
CameraTargetView* getPlayerCarMatrix(PlayerView* self);
void networkPlayerUpdate(PlayerView* self, u32 unused);
void networkPlayerPark(PlayerView* self);
void raceSetupSetPlayerCar(RaceSetup* self, u32 playerIndex, s32 environment, u32 carModel);
void raceSetupAddPlayer(RaceSetup* self, int kind, u32 environment, u32 carModel, int ghostIndex);
}

// Message 4: one player's state.
// EVIDENCE: type 4; a non-host's sendStates sends its own PackedPlayerState in it, onPlayerState takes it. Was
//   Unk_020f3618_Msg4.
struct PlayerStateMessage {
    u32 type;
    PackedPlayerState state;  // EVIDENCE: the sender's state (sendStates fills it; onPlayerState stores it). Was unk_04.
    PlayerStateMessage() : type(4) {}
};

// Message 5: every player's state.
// EVIDENCE: type 5; the host's sendStates sends the four PackedPlayerStates, playerMask and updatedMask in it,
//   onAllStates takes it. Was Unk_020f3618_Msg5.
struct AllStatesMessage {
    u32 type;
    PackedPlayerState states[4];  // EVIDENCE: the host's four playerStates (sendStates copies them in; onAllStates takes the updated ones). Was unk_04.
    u8 playerMask;  // EVIDENCE: the host's playerMask (onAllStates takes it). Was unk_84.
    u8 updatedMask;  // EVIDENCE: the host's updatedMask: onAllStates takes only those players' states. Was unk_85.
    AllStatesMessage() : type(5) {}
};

// Sets bit `bit` of *mask to value (0 or 1).
inline void setBit(u16* mask, int bit, u32 value) {
    *mask &= ~(1 << bit);
    *mask |= value << bit;
}

// ---- NetworkGame ----

NetworkGame::NetworkGame() : names(4), frameCount(0), handlers(0x16) {
    unk_B0 = 0;
    paused = 0;
    unk_B2 = 0;
    unk_B3 = 0;
    anyPaused = 0;
    allFinished = 0;
    allDone = 0;
    inNetworkGame = 0;
    downloadPlay = 0;
    pausedMask = 0;
    lastPlayerMask = 0;
    racePlayerMask = 0;
    remotePlayerMask = 0;
    unk_C3 = 0;
    unk_C4 = 0;
    trackDataSize = 0;
    settings.type = 2;
    syncStateCount = 0;
    pauseIgnoreFrames = 0;
    trackIndex = 0;
    for (int i = 0; i < 4; i++) {
        playerCars[i] = 0;
    }
    for (int i = 0; i < 5; i++) {
        tracks[i] = i;
    }
    barriers.create(6);
    for (int i = 0; i < 4; i++) {
        points[i] = 0;
    }
    reset();
}

void NetworkGame::reset() {
    u32 size;
    u32 from;
    void* msg;
    while ((msg = networkLink->receive(&from, &size)) != 0) {
        int type = *(u32*)msg;
        if (barriers.exists(type)) {
            barriers.onMessage(type, msg, from);
        }
        networkLink->release();
    }
    for (u32 i = 0; i < 4; i++) {
        MtxFx43 identity;
        MTX_Identity43_(&identity);
        playerStates[i].posX = identity._30;
        playerStates[i].posY = identity._31;
        playerStates[i].posZ = identity._32;
        playerStates[i].directions.unk_00 = 0x10000000;
        playerStates[i].directions.unk_04 = 0;
        playerStates[i].directions.unk_08 = 0x10000000;
        playerStates[i].flags = 0;
    }
    for (u32 i = 0; i < 0x16; i++) {
        handlers[i] = 0;
    }
    handlers[5] = &NetworkGame::onAllStates;
    handlers[4] = &NetworkGame::onPlayerState;
    handlers[0x10] = &NetworkGame::onSyncPlayerState;
    syncStateCount = 0;
    resultsConfirmed = 0;
    mainMenuChosen = 0;
    nextRaceChosen = 0;
    allFinished = 0;
    allDone = 0;
    frameCount = 0;
    paused = 0;
    anyPaused = 0;
    pausedMask = 0;
    frameSkipped = 0;
    unk_C3 = 0;
    unk_C4 = 0;
    pauseIgnoreFrames = 0;
    for (int i = 0; i < 4; i++) {
        if (remotePlayerMask & (1 << i)) {
            playerManager->players[i]->reset();
        }
        playerStates[i].finishTimeLow = 0;
        playerStates[i].flags = 0;
        playerStates[i].posX = 0;
        playerStates[i].posY = 0x64000;
        playerStates[i].posZ = 0;
    }
    barriers.reset(6);
}

void NetworkGame::setPlayerName(int player, const char* name) {
    memset(names[player].unk_00, 0, 10);
    copyString(names[player].unk_00, name);
}

NetworkPlayerName* NetworkGame::getPlayerName(int player) {
    return &names[player];
}

void NetworkGame::setLocalPlayer(u32 localPlayer_) {
    localPlayer = localPlayer_;
}

u32 NetworkGame::getLocalPlayer() {
    return localPlayer;
}

void NetworkGame::pause() {
    pauseIgnoreFrames = 1;
    paused = 1;
}

void NetworkGame::resume() {
    pauseIgnoreFrames = 10;
    paused = 0;
}

void NetworkGame::receiveMessages(u32 count) {
    u32 size;
    u32 from;
    BOOL more;
    int type;
    void* msg;
    PlayerManager* players;
    u32 j0;
    int i;
    PlayerView* player;
    u32 j;
    u32 bit;
    msg = networkLink->receive(&from, &size);
    if (msg != 0) {
        do {
            type = *(u32*)msg;
            more = FALSE;
            if (handlers[type] != 0) {
                more = (this->*handlers[type])(msg, from);
            } else if (barriers.exists(type)) {
                more = barriers.onMessage(type, msg, from);
            }
            networkLink->release();
        } while (more && (msg = networkLink->receive(&from, &size)) != 0);
    }
    players = playerManager;
    j0 = 0;
    for (i = 0; i < 4; i++) {
        bit = 1 << i;
        if (remotePlayerMask & bit) {
            player = players->players[i];
            for (j = j0; j < count; j++) {
                networkPlayerUpdate(player, count - j);
            }
            if ((racePlayerMask & bit) && !(lastPlayerMask & bit)) {
                networkPlayerPark(player);
            }
        }
    }
}

void NetworkGame::sendUpdate(u32 frames) {
    if (frames > 1) {
        frameSkipped = 1;
    }
    frameCount += frames;
    if (networkLink->useWifi == 0) {
        sendStates(frames);
    }
}

// 0x02040b5c calls this four times and the ROM keeps the calls, so it was bigger in the source than in the code, or
// not open to inlining; see the notes on 0x0203e434 in unk_0203df5c.cpp.
// REVISIT: as in unk_0203df5c.cpp, the pragma stands for what kept this from being inlined.
#pragma auto_inline off
// EVIDENCE: *dst = *src for a PackedPlayerState; sendStates copies the four states into message 5. Was func_02040ed4.
static PackedPlayerState* copyPlayerState(PackedPlayerState* dst, const PackedPlayerState* src) {
    *dst = *src;
    return dst;
}
#pragma auto_inline reset

void NetworkGame::sendStates(u32 frames) {
    checkPlayersLeft();
    checkPlayersDone();
    PlayerManager* players = playerManager;
    NetworkLink* net = networkLink;
    if (net->isHost()) {
        u32 count = players->players.size();
        for (int i = 0; i < count; i++) {
            storePlayerState(i, players->players[i]);
        }
        AllStatesMessage msg;
        copyPlayerState(&msg.states[0], &playerStates[0]);
        copyPlayerState(&msg.states[1], &playerStates[1]);
        copyPlayerState(&msg.states[2], &playerStates[2]);
        copyPlayerState(&msg.states[3], &playerStates[3]);
        msg.playerMask = playerMask;
        msg.updatedMask = updatedMask;
        if (frames == 1) {
            net->send(&msg, sizeof(msg), 1);
            frameSkipped = 0;
            updatedMask = 0;
        }
    } else {
        PlayerStateMessage msg;
        PlayerView* local = playerManagerGetLocalPlayer(players);
        const VecFx32& forward = getPlayerCarMatrix(local)->row2;
        const VecFx32& up = getPlayerCarMatrix(local)->row1;
        msg.state.directions.unk_00 = (up.x & 0xffff) | ((up.y & 0xffff) << 16);
        msg.state.directions.unk_04 = (up.z & 0xffff) | ((forward.x & 0xffff) << 16);
        msg.state.directions.unk_08 = (forward.y & 0xffff) | ((forward.z & 0xffff) << 16);
        const VecFx32& pos = getPlayerCarMatrix(local)->position;
        msg.state.posX = pos.x;
        msg.state.posY = pos.y;
        msg.state.posZ = pos.z;
        msg.state.flags = frameCount & 0xff;
        msg.state.flags |= local->done ? 0x10000 : 0;
        msg.state.flags |= frameSkipped ? 0x800000 : 0;
        msg.state.flags |= local->car->braking ? 0x8000000 : 0;
        msg.state.flags |= local->car->reversing ? 0x10000000 : 0;
        if (paused) {
            msg.state.flags |= 0x40000;
        }
        u32 packedTime = local->finishTime >> 5;
        msg.state.flags |= (packedTime & 0x10000) << 1;
        msg.state.finishTimeLow = packedTime;
        s32 wheelStep = local->car->wheelStep;
        if (wheelStep > 0x3ff) {
            wheelStep = 0x3ff;
        }
        if (wheelStep < -0x3ff) {
            wheelStep = -0x3ff;
        }
        wheelStep = (wheelStep >> 4) & 0x7f;
        msg.state.flags |= wheelStep << 8;
        if (frames == 1) {
            net->send(&msg, sizeof(msg), 1);
            frameSkipped = 0;
            updatedMask = 0;
        }
    }
    if (!net->isHost()) {
        if ((pausedMask & 1) && pauseIgnoreFrames == 0) {
            anyPaused = 1;
        } else {
            anyPaused = 0;
        }
        if (pauseIgnoreFrames != 0) {
            pauseIgnoreFrames--;
        }
        return;
    }
    u32 count = players->players.size();
    anyPaused = paused;
    u32 mask = net->getPlayerMask();
    for (u32 i = 1; i < count; i++) {
        u32 bit = 1 << i;
        if ((pausedMask & bit) && (mask & bit) && (racePlayerMask & bit)) {
            anyPaused = 1;
        }
    }
}

void NetworkGame::storePlayerState(u32 playerIndex, PlayerView* player) {
    BOOL clear;
    BOOL first;
    const VecFx32* forward;
    const VecFx32* up;
    u32 bit;
    bit = 1 << playerIndex;
    clear = !(racePlayerMask & bit);
    first = playerIndex == 0;
    if (!first && !clear) {
        return;
    }
    forward = &getPlayerCarMatrix(player)->row2;
    up = &getPlayerCarMatrix(player)->row1;
    playerStates[playerIndex].directions.unk_00 = (up->x & 0xffff) | ((up->y & 0xffff) << 16);
    playerStates[playerIndex].directions.unk_04 = (up->z & 0xffff) | ((forward->x & 0xffff) << 16);
    playerStates[playerIndex].directions.unk_08 = (forward->y & 0xffff) | ((forward->z & 0xffff) << 16);
    const VecFx32& pos = getPlayerCarMatrix(player)->position;
    playerStates[playerIndex].posX = pos.x;
    playerStates[playerIndex].posY = pos.y;
    playerStates[playerIndex].posZ = pos.z;
    playerStates[playerIndex].flags = frameCount & 0xff;
    playerStates[playerIndex].flags |= player->done ? 0x10000 : 0;
    playerStates[playerIndex].flags |= frameSkipped ? 0x800000 : 0;
    playerStates[playerIndex].flags |= (player->unk_58 & 7) << 24;
    playerStates[playerIndex].flags |= player->car->braking ? 0x8000000 : 0;
    playerStates[playerIndex].flags |= player->car->reversing ? 0x10000000 : 0;
    u32 packedFinish = player->finishTime >> 5;
    playerStates[playerIndex].flags |= (packedFinish & 0x10000) << 1;
    playerStates[playerIndex].finishTimeLow = packedFinish;
    s32 wheelStep = player->car->wheelStep;
    if (wheelStep > 0x3ff) {
        wheelStep = 0x3ff;
    }
    if (wheelStep < -0x3ff) {
        wheelStep = -0x3ff;
    }
    wheelStep = (wheelStep >> 4) & 0x7f;
    playerStates[playerIndex].flags |= wheelStep << 8;
    if (playerIndex == localPlayer && (paused || anyPaused)) {
        playerStates[playerIndex].flags |= 0x40000;
    }
    if (first && resultsConfirmed) {
        playerStates[playerIndex].flags |= 0x20000000;
    }
    if (first && mainMenuChosen) {
        playerStates[playerIndex].flags |= 0x40000000;
    }
    if (first && nextRaceChosen) {
        playerStates[playerIndex].flags |= 0x80000000;
    }
    updatedMask |= bit;
}

BOOL NetworkGame::onAllStates(void* message, u32 from) {
    AllStatesMessage* msg = (AllStatesMessage*)message;
    playerMask = msg->playerMask;
    for (u32 i = 0; i < 4; i++) {
        if ((msg->updatedMask & (1 << i)) && ((1 << i) & remotePlayerMask)) {
            networkPlayerReceiveState(playerManager->players[i], &msg->states[i]);
            playerStates[i] = msg->states[i];
            updatedMask |= (1 << i);
        }
    }
    if ((msg->updatedMask & 1) && (msg->states[0].flags & 0x40000)) {
        pausedMask |= 1;
    } else {
        pausedMask &= ~1;
    }
    return TRUE;
}

BOOL NetworkGame::onPlayerState(void* message, u32 from) {
    PlayerStateMessage* msg = (PlayerStateMessage*)message;
    u32 bit = 1 << from;
    if (bit & remotePlayerMask) {
        networkPlayerReceiveState(playerManager->players[from], &msg->state);
        playerStates[from] = msg->state;
        updatedMask |= bit;
    }
    setBit(&pausedMask, from, (msg->state.flags & 0x40000) >> 18);
    return TRUE;
}

void NetworkGame::startSync() {
    barriers.start(6);
}

u8 NetworkGame::isSynced() {
    if (networkLink->useWifi != 0 && syncStateCount > 7) {
        return 1;
    }
    return barriers.update(6);
}

// The shift of each environment's byte in a player's playerCars word (indexed by RaceSetup::environment). 0x020404ac has the same table
// as a local array; 0x0204037c copies this one. Guess: an anonymous local in both puts 0x0204037c's first in .rodata
// (the later-compiled one comes first), and the ROM has 0x020404ac's first; a constant defined before the functions
// comes after them.
// EVIDENCE: the shift (0, 8, 16) of each environment's car byte in playerCars: setupRace indexes it by
//   raceSetup->environment and passes the byte to raceSetupSetPlayerCar(s, i, s->environment, v). Was Unk_020da120,
//   then PlayerByteShifts.
struct EnvironmentByteShifts {
    u32 v[3];
};
// REVISIT: guessed shape (a file-level constant, so .rodata comes out in the ROM's order); the original may have had
// a local array in both functions.
static const EnvironmentByteShifts s_shifts = {{0, 8, 16}};

void NetworkGame::setupRace(BOOL isHost) {
    for (int i = 0; i < 4; i++) {
        points[i] = 0;
    }
    remotePlayerMask = 0;
    trackIndex = 0;
    RaceSetup* raceSetup_ = raceSetup;
    raceSetup_->mode = 2;
    raceSetup_->difficulty = settings.difficulty;
    raceSetup_->trackNumber = tracks[trackIndex];
    if (raceSetup_->difficulty == 6) {
        if (!isHost) {
            raceSetup_->environment = 0;
            raceSetup_->timeOfDay = 0;
        } else {
            SavedTracks* savedTracks_ = savedTracks;
            TrackInfo info;
            savedTracks_->getInfo(tracks[trackIndex], &info);
            raceSetup_->environment = info.environment;
            raceSetup_->timeOfDay = info.timeOfDay;
        }
    } else {
        raceSetup_->environment = settings.environment;
        raceSetup_->timeOfDay = 0;
    }
    u32 shifts[3] = {0, 8, 16};
    for (int i = 0; i < 4; i++) {
        if (i == localPlayer) {
            raceSetupAddPlayer(raceSetup_, 0, settings.environment, (playerCars[i] >> shifts[settings.environment]) & 0xff, -1);
        } else if (!isHost || (settings.playerMask & (1 << i))) {
            u32 bit = 1 << i;
            if (settings.playerMask & bit) {
                raceSetupAddPlayer(raceSetup_, 2, settings.environment, (playerCars[i] >> shifts[settings.environment]) & 0xff, -1);
                remotePlayerMask |= bit;
            }
        }
    }
    u16 mask = settings.playerMask;
    racePlayerMask = mask;
    lastPlayerMask = mask;
    playerMask = mask;
    if (downloadPlay != 0) {
        stateMachine->setNextState(0x3d);
    } else if (raceSetup_->difficulty == 6) {
        stateMachine->setNextState(0x3e);
    } else {
        switchMode(1, 0x27, 1);
    }
}

void NetworkGame::setupPlayerCars() {
    RaceSetup* raceSetup_ = raceSetup;
    if (raceSetup_->difficulty == 6) {
        TrackInfo info;
        if (localPlayer == 0 || inNetworkGame == 0) {
            savedTracks->getInfo(tracks[trackIndex], &info);
        } else {
            savedTracks->parseInfo(networkGame->trackData, &info);
        }
        raceSetup_->environment = info.environment;
        raceSetup_->timeOfDay = info.timeOfDay;
    } else {
        s32 timeOfDay = raceSetup_->timeOfDay;
        if (timeOfDay >= 3) {
            timeOfDay = 0;
        }
        raceSetup_->timeOfDay = timeOfDay;
    }
    for (u32 i = 0; i < raceSetup_->playersSize; i++) {
        u32 carModel = i;
        if (inNetworkGame) {
            EnvironmentByteShifts sh = s_shifts;
            u32* shifts = sh.v;
            carModel = (playerCars[i] >> shifts[raceSetup_->environment]) & 0xff;
        }
        raceSetupSetPlayerCar(raceSetup_, i, raceSetup_->environment, carModel);
    }
}

void NetworkGame::checkPlayersLeft() {
    if (networkLink->isHost()) {
        playerMask = networkLink->getPlayerMask();
    }
    if (playerMask != lastPlayerMask) {
        for (int i = 1; i < 4; i++) {
            if ((playerMask & (1 << i)) != (lastPlayerMask & (1 << i))) {
                if (networkLink->isConnected()) {
                    char buf[0x100];
                    char* name = names[i].unk_00;
                    TextTable* loc = textTable;
                    const char* fmt = textTableGetText(loc, textTableFindId(loc, "NetErrorLeft"));
                    formatString(buf, sizeof(buf), fmt, name);
                    ((HudMessages*)raceHud->unk_03C)->showMessage(buf, 0, 0xb4);
                }
                if (!networkLink->isConnected()) {
                    networkLink->end(0);
                }
            }
        }
        lastPlayerMask = playerMask;
    }
}

BOOL NetworkGame::onSyncPlayerState(void* message, u32 from) {
    PlayerStateMessage* msg = (PlayerStateMessage*)message;
    PlayerView* player = playerManager->players[from];
    u32 bit = 1 << from;
    if (bit & remotePlayerMask) {
        networkPlayerReceiveState(player, &msg->state);
        playerStates[from] = msg->state;
        updatedMask |= bit;
    }
    syncStateCount++;
    return TRUE;
}

void NetworkGame::checkPlayersDone() {
    PlayerManager* players = playerManager;
    allDone = 1;
    for (int i = 0; i < 4; i++) {
        if ((playerMask & (1 << i)) && players->players[i]->done == 0) {
            allDone = 0;
        }
    }
    if (localPlayer == 0) {
        allFinished = 0;
        if (players->players[0]->finishTime == 0) {
            return;
        }
        u32 mask = networkLink->getPlayerMask();
        for (int i = 1; i < 4; i++) {
            if (((remotePlayerMask >> i) & 1) && ((mask >> i) & 1) && players->players[i]->finishTime == 0) {
                return;
            }
        }
        allFinished = 1;
    }
}

void NetworkGame::chooseMainMenu() {
    mainMenuChosen = 1;
}

void NetworkGame::chooseNextRace() {
    nextRaceChosen = 1;
}

void NetworkGame::confirmResults() {
    resultsConfirmed = 1;
}

void NetworkGame::sendSettings() {
    networkLink->send(&settings, sizeof(settings), 0);
}

s32 NetworkGame::maxRaceTime() {
    return 0x258000;
}

void NetworkGame::clearPoints() {
    for (int i = 0; i < 4; i++) {
        points[i] = 0;
    }
}

BOOL NetworkGame::getPointsWinner(s32* out) {
    s32 max;
    s32 best;
    s32 limit;
    NetworkGameSettings* settings_ = &settings;
    BOOL ok = TRUE;
    if (settings_->mode != 0 && settings_->mode != 2) {
        ok = FALSE;
    }
    if (!ok) {
        return FALSE;
    }
    max = 0;
    best = -2;
    limit = settings_->limit * 10;
    for (int i = 0; i < 4; i++) {
        s32 point = points[i];
        if (point >= limit) {
            if (best > -2) {
                if (point > max) {
                    best = i;
                    max = point;
                } else if (max == point) {
                    best = -1;
                }
            } else {
                best = i;
                max = point;
            }
        }
    }
    if (best != -2) {
        *out = best;
        return TRUE;
    }
    return FALSE;
}
