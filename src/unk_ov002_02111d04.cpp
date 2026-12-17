// Overlay 2, 0x02111d04..0x021125a8 (.text), 0x0212b738..0x0212b754 (.rodata), 0x0212d3ac..0x0212d3f0 (.data):
// one translation unit, all ARM code.
//
// NetworkPlayer (0x3b4 bytes), the player another console drives in a network race, derived from
// Player: networkPlayerReceiveState unpacks received states into a ring of 16, networkPlayerUpdate moves the
// player once a frame, update turns the car's wheels by wheelStep, reset resets the ring, load reads the wheels'
// places, vf13 does nothing, networkPlayerPark puts the car at a fixed place (-2000, -40, -2000), out of the way.
// See docs/2026-12-10_object_ov002_02111d04_notes.md. Names are placeholders except where the code shows what a thing
// is.
#include <nitro.h>

#include "unk_ov002_02110e00.h"
#include "unk_0203ff90.h"
#include "unk_020416bc.h"

#include <nitro/code32.h>

// ---- what the unit uses from elsewhere (dsd's names) ----

// The game's vector (each file that uses it has its own copy).
struct FxVec3 : VecFx32 {
    FxVec3() {}
    FxVec3(fx32 x_, fx32 y_, fx32 z_) {
        x = x_;
        y = y_;
        z = z_;
    }
};

// The vehicles' settings (src/unk_020a863c.cpp); only getWheels is called here.
struct VehicleConfig {
    void getWheels(const Unk_020069b8& name, FxVec3* front, FxVec3* rear, fx32* frontRadius, fx32* rearRadius);
};

extern "C" {
extern VehicleConfig* vehicleConfig;

MtxFx43* getPlayerCarMatrix(Player* self);
void playerCarSetBrakeLights(PlayerCar* car, BOOL on);
void playerCarSetReverseLights(PlayerCar* car, BOOL on);
}

// ---- the unit ----

// A state received: the position, two direction vectors and the flags (PackedPlayerState unpacked).
// EVIDENCE: networkPlayerReceiveState fills one from the network game's messages 4 and 5 (PackedPlayerState,
//   src/unk_0203ff90.cpp); networkPlayerUpdate places the car from it. Was Unk_ov002_02112538_State.
struct NetworkPlayerState {
    fx32 posX;  // EVIDENCE: the state's position (PackedPlayerState::posX); networkPlayerUpdate puts it in the car matrix's position row. Was unk_00.
    fx32 posY;  // EVIDENCE: as posX. Was unk_04.
    fx32 posZ;  // EVIDENCE: as posX. Was unk_08.
    fx32 row1X;  // EVIDENCE: the car matrix's row 1 (m[1][0..2]), unpacked from the state's directions; networkPlayerUpdate builds row 0 as row1 x row2. Was unk_0C.
    fx32 row1Y;  // EVIDENCE: as row1X (m[1][1]). Was unk_10.
    fx32 row1Z;  // EVIDENCE: as row1X (m[1][2]). Was unk_14.
    fx32 row2X;  // EVIDENCE: the car matrix's row 2 (m[2][0..2]), unpacked from the state's directions. Was unk_18.
    fx32 row2Y;  // EVIDENCE: as row2X (m[2][1]). Was unk_1C.
    fx32 row2Z;  // EVIDENCE: as row2X (m[2][2]). Was unk_20.
    u32 flags;  // EVIDENCE: the message's flag word (bits 0..7 a counter, 8..14 the wheels' step, 23, 27, 28). Was unk_24.
    u8 received;  // EVIDENCE: set by networkPlayerReceiveState, cleared once networkPlayerUpdate used it; reset clears it. Was unk_28.
    u8 newRows;   // EVIDENCE: set with the rows by networkPlayerReceiveState; networkPlayerUpdate builds the matrix from them only then. Was unk_29.

    NetworkPlayerState() : received(0), newRows(0) {}
};

// EVIDENCE: the player another console drives: the players manager's 0x0211fd7c news it; the network game state
//   (NetworkGame, src/unk_0203ff90.cpp) passes it the states received in messages 4 and 5
//   (networkPlayerReceiveState) and moves it once a frame (networkPlayerUpdate). Was Unk_ov002_02112538.
struct NetworkPlayer : Player {
    FxVec3 frontWheelPos;  // EVIDENCE: getWheels' front wheel place (load). Was unk_B4, then frontWheels.
    FxVec3 rearWheelPos;   // EVIDENCE: getWheels' rear wheel place (load). Was unk_C0, then rearWheels.
    s32 wheelAngle;  // EVIDENCE: update adds wheelStep, wraps at 0x6488 (2 pi) and gives it to the car's wheelAngle. Was unk_CC.
    s32 wheelStep;   // EVIDENCE: from the received flags' bits 8..14; update adds it to wheelAngle. Was unk_D0.
    s32 slot;  // EVIDENCE: the ring's slot for this frame (networkPlayerUpdate steps it, wraps at 16). Was unk_D4.
    s32 lastCounter;  // EVIDENCE: the last counter (flags bits 0..7) received, compared by networkPlayerReceiveState. Was unk_D8.
    s32 waitFrames;  // EVIDENCE: frames to wait before moving (networkPlayerReceiveState counts it down). Was unk_DC.
    s32 emptyWaitFrames;  // EVIDENCE: networkPlayerUpdate sets waitFrames to it when no state is queued; reset: 11 on the second backend, else 2; receiveState takes the counter afresh while waitFrames equals it. Was unk_E0.
    u8 waiting;   // EVIDENCE: set while waitFrames is not 0; networkPlayerUpdate does not step the ring then. Was unk_E4.
    NetworkPlayerState states[16];  // EVIDENCE: the ring of received states. Was unk_E8.
    FxVec3 smoothing;  // EVIDENCE: how far the shown position is from the car's, eased by 0x8cd/0x1000 towards the states. Was unk_3A8.

    NetworkPlayer(s32 a);
    virtual ~NetworkPlayer();
    virtual void load();
    virtual void reset();
    virtual void update(int a);
    virtual void vf13();
};

// REVISIT: members (main calls them by these names, src/unk_0203ff90.cpp, with its view of the player).
// EVIDENCE: networkPlayerReceiveState: NetworkGame's message 4 and 5 handlers pass it a player's received state,
//   which it unpacks into the ring. Was func_ov002_02111d54.
// EVIDENCE: networkPlayerUpdate: the network game calls it for each remote player every frame; it places the car from
//   the ring's state (or eases it towards the next one) and steps the ring. Was func_ov002_02111f44.
// EVIDENCE: networkPlayerPark: puts the car at the fixed place (-2000 + 4 * index, -40, -2000); the network game
//   calls it for a player whose bit is set in its racePlayerMask but not in lastPlayerMask. Was func_ov002_02111d04.
extern "C" {
void networkPlayerPark(NetworkPlayer* self);
void networkPlayerReceiveState(NetworkPlayer* self, const PackedPlayerState* s);
void networkPlayerUpdate(NetworkPlayer* self, u32 n);
}

// Sign-extends the 16-bit value in v.
#define UNK_OV002_02112538_SEXT16(v)     if ((v) & 0x8000) {                      (v) |= 0xffff0000;               }

// The functions are defined in the reverse of the ROM's order (mwcc emits them last first): the class's members,
// then networkPlayerUpdate, networkPlayerReceiveState, vf13 and networkPlayerPark.

NetworkPlayer::NetworkPlayer(s32 a)
    : Player(a), wheelAngle(0), wheelStep(0), slot(0), lastCounter(0), waitFrames(2), emptyWaitFrames(2), waiting(1) {
    smoothing.x = 0;
    smoothing.y = 0;
    smoothing.z = 0;
}

NetworkPlayer::~NetworkPlayer() {}

void NetworkPlayer::load() {
    Player::load();
    s32 a = 0;
    s32 b = 0;
    vehicleConfig->getWheels(vehicleName, &frontWheelPos, &rearWheelPos, &a, &b);
}

void NetworkPlayer::reset() {
    Player::reset();
    lastCounter = 0;
    waiting = 1;
    emptyWaitFrames = networkLink->useWifi ? 11 : 2;
    waitFrames = 0;
    slot = 0;
    wheelAngle = 0;
    wheelStep = 0;
    smoothing.x = 0;
    smoothing.y = 0;
    smoothing.z = 0;
    for (s32 i = 0; i < 16; i++) {
        states[i].received = 0;
    }
}

void NetworkPlayer::update(int a) {
    Player::update(a);
    PlayerCar* car = this->car;
    if (car->shownLod != 0) {
        return;
    }
    getPlayerCarMatrix(this);
    wheelAngle += wheelStep;
    while (wheelAngle > 0x6488) {
        wheelAngle -= 0x6488;
    }
    car->wheelAngle = wheelAngle;
}

void networkPlayerUpdate(NetworkPlayer* self, u32 n) {
    s32 i;
    for (i = 15; i >= 0; i--) {
        if (self->states[(self->slot + i) % 16].received) {
            break;
        }
    }
    if (i < 1) {
        self->waitFrames = self->emptyWaitFrames;
    }
    if (self->waitFrames) {
        self->waiting = 1;
    } else {
        self->waiting = 0;
    }
    NetworkPlayerState* state = &self->states[self->slot];
    if (state->received) {
        MtxFx43 m;
        if (!state->newRows) {
            MI_CpuCopyFast(getPlayerCarMatrix(self), &m, sizeof(MtxFx43));
        } else {
            m.m[1][0] = state->row1X;
            m.m[1][1] = state->row1Y;
            m.m[1][2] = state->row1Z;
            m.m[2][0] = state->row2X;
            m.m[2][1] = state->row2Y;
            m.m[2][2] = state->row2Z;
            m.m[0][0] = (m.m[1][1] * m.m[2][2] - m.m[1][2] * m.m[2][1] + 0x800) >> FX32_SHIFT;
            m.m[0][1] = (m.m[1][2] * m.m[2][0] - m.m[1][0] * m.m[2][2] + 0x800) >> FX32_SHIFT;
            m.m[0][2] = (m.m[1][0] * m.m[2][1] - m.m[1][1] * m.m[2][0] + 0x800) >> FX32_SHIFT;
        }
        m.m[3][0] = state->posX;
        m.m[3][1] = state->posY;
        m.m[3][2] = state->posZ;
        PlayerCar* car = self->car;
        const VecFx32& carPos = *(const VecFx32*)car->matrix.m[3];
        fx32 cx = carPos.x;
        fx32 cy = carPos.y;
        fx32 cz = carPos.z;
        FxVec3 d;
        d.x = m.m[3][0] - cx;
        d.y = m.m[3][1] - cy;
        d.z = m.m[3][2] - cz;
        if (VEC_Mag(&d) > 0x8000) {
            cx = m.m[3][0];
            cy = m.m[3][1];
            cz = m.m[3][2];
            d.x = 0;
            d.y = 0;
            d.z = 0;
            self->smoothing = FxVec3(0, 0, 0);
        }
        fx32 ox = self->smoothing.x;
        fx32 oy = self->smoothing.y;
        fx32 oz = self->smoothing.z;
        fx32 px = cx + (ox + (((d.x - ox) * 0x8cd) >> FX32_SHIFT));
        fx32 py = cy + (oy + (((d.y - oy) * 0x8cd) >> FX32_SHIFT));
        fx32 pz = cz + (oz + (((d.z - oz) * 0x8cd) >> FX32_SHIFT));
        m.m[3][0] = px;
        m.m[3][1] = py;
        m.m[3][2] = pz;
        self->smoothing.x = px - cx;
        self->smoothing.y = py - cy;
        self->smoothing.z = pz - cz;
        self->placeCar(&m);
        if (state->newRows) {
            playerCarSetBrakeLights(car, ((state->flags >> 27) & 1) != 0);
            playerCarSetReverseLights(car, ((state->flags >> 28) & 1) != 0);
            self->wheelStep = ((state->flags >> 8) & 0x7f) << 4;
            if (self->wheelStep & 0x400) {
                self->wheelStep |= 0xfffff800;
            }
        }
        state->received = 0;
        state->newRows = 0;
    } else if (!self->waiting) {
        fx32 k[7] = {FX32_CONST(1.0 / 1), FX32_CONST(1.0 / 2), FX32_CONST(1.0 / 3), FX32_CONST(1.0 / 4),
                     FX32_CONST(1.0 / 5), FX32_CONST(1.0 / 6), FX32_CONST(1.0 / 7)};
        BOOL done = FALSE;
        for (s32 j = 1; j < 7 && !done; j++) {
            NetworkPlayerState* f = &self->states[(self->slot + j) % 16];
            if (f->received) {
                PlayerCar* car = self->car;
                MtxFx43 m;
                MI_CpuCopyFast(getPlayerCarMatrix(self), &m, sizeof(MtxFx43));
                fx32 t = k[j - ((f->flags & 0x800000) != 0)];
                fx32 y = m.m[3][1] + ((t * (f->posY - m.m[3][1])) >> FX32_SHIFT);
                fx32 z = m.m[3][2] + ((t * (f->posZ - m.m[3][2])) >> FX32_SHIFT);
                fx32 x = m.m[3][0] + ((t * (f->posX - m.m[3][0])) >> FX32_SHIFT);
                m.m[3][0] = x;
                m.m[3][1] = y;
                m.m[3][2] = z;
                const VecFx32& carPos = *(const VecFx32*)car->matrix.m[3];
                fx32 cx = carPos.x;
                fx32 cy = carPos.y;
                fx32 cz = carPos.z;
                fx32 ox = self->smoothing.x;
                fx32 oy = self->smoothing.y;
                fx32 oz = self->smoothing.z;
                ox += (((x - cx) - ox) * 0x8cd) >> FX32_SHIFT;
                oy += (((y - cy) - oy) * 0x8cd) >> FX32_SHIFT;
                oz += (((z - cz) - oz) * 0x8cd) >> FX32_SHIFT;
                // The offset is read back from the matrix: VEC_Set's arguments are all computed before its stores,
                // which gives the ROM's order (y's line finished before x's); separate stores do not.
                VEC_Set((VecFx32*)m.m[3], cx + ox, cy + oy, cz + oz);
                VEC_Set(&self->smoothing, m.m[3][0] - cx, m.m[3][1] - cy, m.m[3][2] - cz);
                self->placeCar(&m);
                done = TRUE;
            }
        }
    }
    if (!self->waiting) {
        self->lastCounter++;
        self->slot++;
        if (self->slot >= 16) {
            self->slot = 0;
        }
    }
}

void networkPlayerReceiveState(NetworkPlayer* self, const PackedPlayerState* s) {
    u32 seq = s->flags & 0xff;
    if (self->waitFrames == self->emptyWaitFrames) {
        self->lastCounter = seq - 1;
    }
    s32 d;
    if ((self->lastCounter & 0x80) && !(seq & 0x80)) {
        d = (seq | 0x100) - (self->lastCounter & 0xff);
    } else {
        d = seq - (self->lastCounter & 0xff);
    }
    if (d < 0) {
        return;
    }
    if (self->waitFrames != 0) {
        self->waitFrames -= d;
    }
    if (self->waitFrames < 0) {
        self->waitFrames = 0;
    }
    NetworkPlayerState* e = &self->states[(self->slot + d) % 16];
    e->posX = s->posX;
    e->posY = s->posY;
    e->posZ = s->posZ;
    e->row1X = s->directions.unk_00 & 0xffff;
    UNK_OV002_02112538_SEXT16(e->row1X);
    e->row1Y = (s->directions.unk_00 >> 16) & 0xffff;
    UNK_OV002_02112538_SEXT16(e->row1Y);
    e->row1Z = s->directions.unk_04 & 0xffff;
    UNK_OV002_02112538_SEXT16(e->row1Z);
    e->row2X = (s->directions.unk_04 >> 16) & 0xffff;
    UNK_OV002_02112538_SEXT16(e->row2X);
    e->row2Y = s->directions.unk_08 & 0xffff;
    UNK_OV002_02112538_SEXT16(e->row2Y);
    e->row2Z = (s->directions.unk_08 >> 16) & 0xffff;
    UNK_OV002_02112538_SEXT16(e->row2Z);
    e->received = 1;
    e->newRows = 1;
    e->flags = s->flags;
    u32 f = s->flags;
    u16 h = s->finishTimeLow;
    u32 a = h | ((f & 0x20000) >> 1);
    self->done = (f & 0x10000) != 0;
    self->setFinishTime(a << 5);
}

void NetworkPlayer::vf13() {}

void networkPlayerPark(NetworkPlayer* self) {
    MtxFx43 m;
    MTX_Identity43(&m);
    m.m[3][0] = -0x7cffff + self->index * 0x4000;
    m.m[3][1] = -0x27fff;
    m.m[3][2] = -0x7cffff;
    self->placeCar(&m);
}
