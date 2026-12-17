// 0x0203ff90..0x020416bc (.text), 0x020dd228..0x020dd29c (.data), 0x020da114..0x020da12c (.rodata), 0x020f3618 (.bss,
// data_020f3618): one translation unit. All of it is ARM code. Unk_020418d0 and its table Unk_02041ab0, which come next in the ROM, are two more
// files (unk_020416bc.cpp, unk_02041998.cpp).
//
// Unk_020f3618 (data_020f3618, created by Unk_020f35e0::vf0) is the network game's state: the four players' last
// positions and flags (unk_14, sent and received as message types 4 and 5), their names (unk_00), a table of member
// functions that handle each message type (unk_98), and a table of objects (Unk_020418d0) that wait until every
// player has answered a message (unk_A4). Messages go through data_020ffc5c.
// Names are placeholders except where the code shows what a thing is: setBit (sets bit i to b), s_shifts (shift
// amounts), the messages' type and the players' names (cleared to 10 characters, shown in "NetErrorLeft").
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

// The network game's state, made by Unk_020f35e0::vf0 (src/unk_0203df5c.cpp).
Unk_020f3618* data_020f3618;
// REVISIT: an unused static (the link drops it) that keeps the file's .data/.rodata in the ROM's order with
// data_020f3618 in the size sort's batch: any item of 1..6 bytes right after it does (a simulator of the sort).
static int s_unused_order;

// ---- what the unit uses from elsewhere (dsd's names) ----

extern "C" {
void MTX_Identity43_(MtxFx43* pDst);
}

// A player's transform: two direction vectors and the position.
struct Unk_ov002_021108fc {
    u8 unk_00[0xc];
    VecFx32 unk_0C;
    VecFx32 unk_18;
    VecFx32 unk_24;
};

#include "unk_027e0bb4.h"

// REVISIT: src/unk_020b1454.h has the class; only its member is declared here (that header's includes are big).
struct Unk_020b2228 {
    void func_020b1e1c(const char* text, u8 flag, s32 frames);
};

extern "C" {

void networkPlayerReceiveState(Unk_027e0bb4_Elem* p, void* pos);
Unk_ov002_021108fc* getPlayerCarMatrix(Unk_027e0bb4_Elem* p);
void networkPlayerUpdate(Unk_027e0bb4_Elem* p, u32 n);
void networkPlayerPark(Unk_027e0bb4_Elem* p);
void raceSetupSetPlayerCar(RaceSetup* p, u32 i, s32 a, u32 b);
void raceSetupAddPlayer(RaceSetup* p, int a, u32 b, u32 c, int d);
}

// Message 4: one player's state.
struct Unk_020f3618_Msg4 {
    u32 type;
    Unk_020f3618_14 unk_04;
    Unk_020f3618_Msg4() : type(4) {}
};

// Message 5: every player's state.
struct Unk_020f3618_Msg5 {
    u32 type;
    Unk_020f3618_14 unk_04[4];
    u8 unk_84;
    u8 unk_85;
    Unk_020f3618_Msg5() : type(5) {}
};

// Sets bit i of *v to b (0 or 1).
inline void setBit(u16* v, int i, u32 b) {
    *v &= ~(1 << i);
    *v |= b << i;
}

// ---- Unk_020f3618 ----

Unk_020f3618::Unk_020f3618() : unk_00(4), unk_10(0), unk_98(0x16) {
    unk_B0 = 0;
    unk_B1 = 0;
    unk_B2 = 0;
    unk_B3 = 0;
    unk_B4 = 0;
    unk_B5 = 0;
    unk_B6 = 0;
    unk_B7 = 0;
    unk_B8 = 0;
    unk_BA = 0;
    unk_BC = 0;
    unk_BE = 0;
    unk_C0 = 0;
    unk_C3 = 0;
    unk_C4 = 0;
    unk_8D8 = 0;
    unk_8DC.unk_00 = 2;
    unk_90C = 0;
    unk_910 = 0;
    unk_928 = 0;
    for (int i = 0; i < 4; i++) {
        unk_8F0[i] = 0;
    }
    for (int i = 0; i < 5; i++) {
        unk_914[i] = i;
    }
    unk_A4.func_02041a08(6);
    for (int i = 0; i < 4; i++) {
        unk_92C[i] = 0;
    }
    func_02041170();
}

void Unk_020f3618::func_02041170() {
    u32 size;
    u32 from;
    void* msg;
    while ((msg = data_020ffc5c->func_02095678(&from, &size)) != 0) {
        int type = *(u32*)msg;
        if (unk_A4.func_020419dc(type)) {
            unk_A4.func_020419c0(type, msg, from);
        }
        data_020ffc5c->func_02095640();
    }
    for (u32 i = 0; i < 4; i++) {
        MtxFx43 m;
        MTX_Identity43_(&m);
        unk_14[i].unk_00 = m._30;
        unk_14[i].unk_04 = m._31;
        unk_14[i].unk_08 = m._32;
        unk_14[i].unk_0C.unk_00 = 0x10000000;
        unk_14[i].unk_0C.unk_04 = 0;
        unk_14[i].unk_0C.unk_08 = 0x10000000;
        unk_14[i].unk_18 = 0;
    }
    for (u32 i = 0; i < 0x16; i++) {
        unk_98[i] = 0;
    }
    unk_98[5] = &Unk_020f3618::func_020407dc;
    unk_98[4] = &Unk_020f3618::func_0204071c;
    unk_98[0x10] = &Unk_020f3618::func_020401ac;
    unk_90C = 0;
    unk_C7 = 0;
    unk_C5 = 0;
    unk_C6 = 0;
    unk_B5 = 0;
    unk_B6 = 0;
    unk_10 = 0;
    unk_B1 = 0;
    unk_B4 = 0;
    unk_BA = 0;
    unk_C2 = 0;
    unk_C3 = 0;
    unk_C4 = 0;
    unk_910 = 0;
    for (int i = 0; i < 4; i++) {
        if (unk_C0 & (1 << i)) {
            playerManager->players[i]->reset();
        }
        unk_14[i].unk_1C = 0;
        unk_14[i].unk_18 = 0;
        unk_14[i].unk_00 = 0;
        unk_14[i].unk_04 = 0x64000;
        unk_14[i].unk_08 = 0;
    }
    unk_A4.func_020419f4(6);
}

void Unk_020f3618::func_02041114(int i, const char* name) {
    memset(unk_00[i].unk_00, 0, 10);
    func_0208a388(unk_00[i].unk_00, name);
}

Unk_020f3618_00* Unk_020f3618::func_02041104(int i) {
    return &unk_00[i];
}

void Unk_020f3618::func_020410fc(u32 a) {
    unk_0C = a;
}

u32 Unk_020f3618::func_020410f4() {
    return unk_0C;
}

void Unk_020f3618::func_020410e4() {
    unk_910 = 1;
    unk_B1 = 1;
}

void Unk_020f3618::func_020410d0() {
    unk_910 = 10;
    unk_B1 = 0;
}

void Unk_020f3618::func_02040f70(u32 n) {
    u32 size;
    u32 from;
    BOOL more;
    int type;
    void* msg;
    PlayerManager* players;
    u32 j0;
    int i;
    Unk_027e0bb4_Elem* p;
    u32 j;
    u32 bit;
    msg = data_020ffc5c->func_02095678(&from, &size);
    if (msg != 0) {
        do {
            type = *(u32*)msg;
            more = FALSE;
            if (unk_98[type] != 0) {
                more = (this->*unk_98[type])(msg, from);
            } else if (unk_A4.func_020419dc(type)) {
                more = unk_A4.func_020419c0(type, msg, from);
            }
            data_020ffc5c->func_02095640();
        } while (more && (msg = data_020ffc5c->func_02095678(&from, &size)) != 0);
    }
    players = playerManager;
    j0 = 0;
    for (i = 0; i < 4; i++) {
        bit = 1 << i;
        if (unk_C0 & bit) {
            p = players->players[i];
            for (j = j0; j < n; j++) {
                networkPlayerUpdate(p, n - j);
            }
            if ((unk_BE & bit) && !(unk_BC & bit)) {
                networkPlayerPark(p);
            }
        }
    }
}

void Unk_020f3618::func_02040f28(u32 n) {
    if (n > 1) {
        unk_C2 = 1;
    }
    unk_10 += n;
    if (data_020ffc5c->unk_00 == 0) {
        func_02040b5c(n);
    }
}

// 0x02040b5c calls this four times and the ROM keeps the calls, so it was bigger in the source than in the code, or
// not open to inlining; see the notes on 0x0203e434 in unk_0203df5c.cpp.
// REVISIT: as in unk_0203df5c.cpp, the pragma stands for what kept this from being inlined.
#pragma auto_inline off
static Unk_020f3618_14* func_02040ed4(Unk_020f3618_14* dst, const Unk_020f3618_14* src) {
    *dst = *src;
    return dst;
}
#pragma auto_inline reset

void Unk_020f3618::func_02040b5c(u32 n) {
    func_02040250();
    func_020400c0();
    PlayerManager* players = playerManager;
    Unk_020ffc5c* net = data_020ffc5c;
    if (net->func_02095580()) {
        u32 count = players->players.size();
        for (int i = 0; i < count; i++) {
            func_020408d8(i, players->players[i]);
        }
        Unk_020f3618_Msg5 msg;
        func_02040ed4(&msg.unk_04[0], &unk_14[0]);
        func_02040ed4(&msg.unk_04[1], &unk_14[1]);
        func_02040ed4(&msg.unk_04[2], &unk_14[2]);
        func_02040ed4(&msg.unk_04[3], &unk_14[3]);
        msg.unk_84 = unk_94;
        msg.unk_85 = unk_95;
        if (n == 1) {
            net->func_020955d8(&msg, sizeof(msg), 1);
            unk_C2 = 0;
            unk_95 = 0;
        }
    } else {
        Unk_020f3618_Msg4 msg;
        Unk_027e0bb4_Elem* p = playerManagerGetLocalPlayer(players);
        const VecFx32& v1 = getPlayerCarMatrix(p)->unk_18;
        const VecFx32& v0 = getPlayerCarMatrix(p)->unk_0C;
        msg.unk_04.unk_0C.unk_00 = (v0.x & 0xffff) | ((v0.y & 0xffff) << 16);
        msg.unk_04.unk_0C.unk_04 = (v0.z & 0xffff) | ((v1.x & 0xffff) << 16);
        msg.unk_04.unk_0C.unk_08 = (v1.y & 0xffff) | ((v1.z & 0xffff) << 16);
        const VecFx32& pos = getPlayerCarMatrix(p)->unk_24;
        msg.unk_04.unk_00 = pos.x;
        msg.unk_04.unk_04 = pos.y;
        msg.unk_04.unk_08 = pos.z;
        msg.unk_04.unk_18 = unk_10 & 0xff;
        msg.unk_04.unk_18 |= p->unk_AD ? 0x10000 : 0;
        msg.unk_04.unk_18 |= unk_C2 ? 0x800000 : 0;
        msg.unk_04.unk_18 |= p->unk_4C->unk_294 ? 0x8000000 : 0;
        msg.unk_04.unk_18 |= p->unk_4C->unk_295 ? 0x10000000 : 0;
        if (unk_B1) {
            msg.unk_04.unk_18 |= 0x40000;
        }
        u32 s = p->unk_A8 >> 5;
        msg.unk_04.unk_18 |= (s & 0x10000) << 1;
        msg.unk_04.unk_1C = s;
        s32 v = p->unk_4C->unk_28C;
        if (v > 0x3ff) {
            v = 0x3ff;
        }
        if (v < -0x3ff) {
            v = -0x3ff;
        }
        v = (v >> 4) & 0x7f;
        msg.unk_04.unk_18 |= v << 8;
        if (n == 1) {
            net->func_020955d8(&msg, sizeof(msg), 1);
            unk_C2 = 0;
            unk_95 = 0;
        }
    }
    if (!net->func_02095580()) {
        if ((unk_BA & 1) && unk_910 == 0) {
            unk_B4 = 1;
        } else {
            unk_B4 = 0;
        }
        if (unk_910 != 0) {
            unk_910--;
        }
        return;
    }
    u32 count = players->players.size();
    unk_B4 = unk_B1;
    u32 mask = net->func_02095428();
    for (u32 i = 1; i < count; i++) {
        u32 bit = 1 << i;
        if ((unk_BA & bit) && (mask & bit) && (unk_BE & bit)) {
            unk_B4 = 1;
        }
    }
}

void Unk_020f3618::func_020408d8(u32 i, Unk_027e0bb4_Elem* p) {
    BOOL clear;
    BOOL first;
    const VecFx32* v1;
    const VecFx32* v0;
    u32 bit;
    bit = 1 << i;
    clear = !(unk_BE & bit);
    first = i == 0;
    if (!first && !clear) {
        return;
    }
    v1 = &getPlayerCarMatrix(p)->unk_18;
    v0 = &getPlayerCarMatrix(p)->unk_0C;
    unk_14[i].unk_0C.unk_00 = (v0->x & 0xffff) | ((v0->y & 0xffff) << 16);
    unk_14[i].unk_0C.unk_04 = (v0->z & 0xffff) | ((v1->x & 0xffff) << 16);
    unk_14[i].unk_0C.unk_08 = (v1->y & 0xffff) | ((v1->z & 0xffff) << 16);
    const VecFx32& pos = getPlayerCarMatrix(p)->unk_24;
    unk_14[i].unk_00 = pos.x;
    unk_14[i].unk_04 = pos.y;
    unk_14[i].unk_08 = pos.z;
    unk_14[i].unk_18 = unk_10 & 0xff;
    unk_14[i].unk_18 |= p->unk_AD ? 0x10000 : 0;
    unk_14[i].unk_18 |= unk_C2 ? 0x800000 : 0;
    unk_14[i].unk_18 |= (p->unk_58 & 7) << 24;
    unk_14[i].unk_18 |= p->unk_4C->unk_294 ? 0x8000000 : 0;
    unk_14[i].unk_18 |= p->unk_4C->unk_295 ? 0x10000000 : 0;
    u32 s = p->unk_A8 >> 5;
    unk_14[i].unk_18 |= (s & 0x10000) << 1;
    unk_14[i].unk_1C = s;
    s32 v = p->unk_4C->unk_28C;
    if (v > 0x3ff) {
        v = 0x3ff;
    }
    if (v < -0x3ff) {
        v = -0x3ff;
    }
    v = (v >> 4) & 0x7f;
    unk_14[i].unk_18 |= v << 8;
    if (i == unk_0C && (unk_B1 || unk_B4)) {
        unk_14[i].unk_18 |= 0x40000;
    }
    if (first && unk_C7) {
        unk_14[i].unk_18 |= 0x20000000;
    }
    if (first && unk_C5) {
        unk_14[i].unk_18 |= 0x40000000;
    }
    if (first && unk_C6) {
        unk_14[i].unk_18 |= 0x80000000;
    }
    unk_95 |= bit;
}

BOOL Unk_020f3618::func_020407dc(void* m, u32 from) {
    Unk_020f3618_Msg5* msg = (Unk_020f3618_Msg5*)m;
    unk_94 = msg->unk_84;
    for (u32 i = 0; i < 4; i++) {
        if ((msg->unk_85 & (1 << i)) && ((1 << i) & unk_C0)) {
            networkPlayerReceiveState(playerManager->players[i], &msg->unk_04[i]);
            unk_14[i] = msg->unk_04[i];
            unk_95 |= (1 << i);
        }
    }
    if ((msg->unk_85 & 1) && (msg->unk_04[0].unk_18 & 0x40000)) {
        unk_BA |= 1;
    } else {
        unk_BA &= ~1;
    }
    return TRUE;
}

BOOL Unk_020f3618::func_0204071c(void* m, u32 i) {
    Unk_020f3618_Msg4* msg = (Unk_020f3618_Msg4*)m;
    u32 bit = 1 << i;
    if (bit & unk_C0) {
        networkPlayerReceiveState(playerManager->players[i], &msg->unk_04);
        unk_14[i] = msg->unk_04;
        unk_95 |= bit;
    }
    setBit(&unk_BA, i, (msg->unk_04.unk_18 & 0x40000) >> 18);
    return TRUE;
}

void Unk_020f3618::func_02040708() {
    unk_A4.func_020419ac(6);
}

u8 Unk_020f3618::func_020406c0() {
    if (data_020ffc5c->unk_00 != 0 && unk_90C > 7) {
        return 1;
    }
    return unk_A4.func_02041998(6);
}

// The shift of each of a player's three bytes in unk_8F0 (by RaceSetup::unk_20). 0x020404ac has the same table
// as a local array; 0x0204037c copies this one. Guess: an anonymous local in both puts 0x0204037c's first in .rodata
// (the later-compiled one comes first), and the ROM has 0x020404ac's first; a constant defined before the functions
// comes after them.
struct Unk_020da120 {
    u32 v[3];
};
// REVISIT: guessed shape (a file-level constant, so .rodata comes out in the ROM's order); the original may have had
// a local array in both functions.
static const Unk_020da120 s_shifts = {{0, 8, 16}};

void Unk_020f3618::func_020404ac(BOOL a) {
    for (int i = 0; i < 4; i++) {
        unk_92C[i] = 0;
    }
    unk_C0 = 0;
    unk_928 = 0;
    RaceSetup* s = raceSetup;
    s->mode = 2;
    s->difficulty = unk_8DC.unk_12;
    s->trackNumber = unk_914[unk_928];
    if (s->difficulty == 6) {
        if (!a) {
            s->environment = 0;
            s->timeOfDay = 0;
        } else {
            Unk_02042720* d = data_020ffdc8;
            TrackInfo r;
            d->func_020d199c(unk_914[unk_928], &r);
            s->environment = r.environment;
            s->timeOfDay = r.timeOfDay;
        }
    } else {
        s->environment = unk_8DC.unk_11;
        s->timeOfDay = 0;
    }
    u32 shifts[3] = {0, 8, 16};
    for (int i = 0; i < 4; i++) {
        if (i == unk_0C) {
            raceSetupAddPlayer(s, 0, unk_8DC.unk_11, (unk_8F0[i] >> shifts[unk_8DC.unk_11]) & 0xff, -1);
        } else if (!a || (unk_8DC.unk_04 & (1 << i))) {
            u32 bit = 1 << i;
            if (unk_8DC.unk_04 & bit) {
                raceSetupAddPlayer(s, 2, unk_8DC.unk_11, (unk_8F0[i] >> shifts[unk_8DC.unk_11]) & 0xff, -1);
                unk_C0 |= bit;
            }
        }
    }
    u16 m = unk_8DC.unk_04;
    unk_BE = m;
    unk_BC = m;
    unk_94 = m;
    if (unk_B8 != 0) {
        stateMachine->setNextState(0x3d);
    } else if (s->difficulty == 6) {
        stateMachine->setNextState(0x3e);
    } else {
        func_020935ac(1, 0x27, 1);
    }
}

void Unk_020f3618::func_0204037c() {
    RaceSetup* s = raceSetup;
    if (s->difficulty == 6) {
        TrackInfo r;
        if (unk_0C == 0 || unk_B7 == 0) {
            data_020ffdc8->func_020d199c(unk_914[unk_928], &r);
        } else {
            data_020ffdc8->func_020d0ec8(data_020f3618->unk_D8, &r);
        }
        s->environment = r.environment;
        s->timeOfDay = r.timeOfDay;
    } else {
        s32 v = s->timeOfDay;
        if (v >= 3) {
            v = 0;
        }
        s->timeOfDay = v;
    }
    for (u32 i = 0; i < s->unk_08; i++) {
        u32 v = i;
        if (unk_B7) {
            Unk_020da120 sh = s_shifts;
            u32* shifts = sh.v;
            v = (unk_8F0[i] >> shifts[s->environment]) & 0xff;
        }
        raceSetupSetPlayerCar(s, i, s->environment, v);
    }
}

void Unk_020f3618::func_02040250() {
    if (data_020ffc5c->func_02095580()) {
        unk_94 = data_020ffc5c->func_02095428();
    }
    if (unk_94 != unk_BC) {
        for (int i = 1; i < 4; i++) {
            if ((unk_94 & (1 << i)) != (unk_BC & (1 << i))) {
                if (data_020ffc5c->func_02095484()) {
                    char buf[0x100];
                    char* name = unk_00[i].unk_00;
                    Unk_020ffbe0* loc = data_020ffbe0;
                    const char* fmt = func_0208a4a4(loc, func_0208a4c8(loc, "NetErrorLeft"));
                    func_0208a344(buf, sizeof(buf), fmt, name);
                    ((Unk_020b2228*)raceHud->unk_03C)->func_020b1e1c(buf, 0, 0xb4);
                }
                if (!data_020ffc5c->func_02095484()) {
                    data_020ffc5c->func_020953c0(0);
                }
            }
        }
        unk_BC = unk_94;
    }
}

BOOL Unk_020f3618::func_020401ac(void* m, u32 i) {
    Unk_020f3618_Msg4* msg = (Unk_020f3618_Msg4*)m;
    Unk_027e0bb4_Elem* p = playerManager->players[i];
    u32 bit = 1 << i;
    if (bit & unk_C0) {
        networkPlayerReceiveState(p, &msg->unk_04);
        unk_14[i] = msg->unk_04;
        unk_95 |= bit;
    }
    unk_90C++;
    return TRUE;
}

void Unk_020f3618::func_020400c0() {
    PlayerManager* players = playerManager;
    unk_B6 = 1;
    for (int i = 0; i < 4; i++) {
        if ((unk_94 & (1 << i)) && players->players[i]->unk_AD == 0) {
            unk_B6 = 0;
        }
    }
    if (unk_0C == 0) {
        unk_B5 = 0;
        if (players->players[0]->unk_A8 == 0) {
            return;
        }
        u32 mask = data_020ffc5c->func_02095428();
        for (int i = 1; i < 4; i++) {
            if (((unk_C0 >> i) & 1) && ((mask >> i) & 1) && players->players[i]->unk_A8 == 0) {
                return;
            }
        }
        unk_B5 = 1;
    }
}

void Unk_020f3618::func_020400b4() {
    unk_C5 = 1;
}

void Unk_020f3618::func_020400a8() {
    unk_C6 = 1;
}

void Unk_020f3618::func_0204009c() {
    unk_C7 = 1;
}

void Unk_020f3618::func_0204006c() {
    data_020ffc5c->func_020955d8(&unk_8DC, sizeof(unk_8DC), 0);
}

s32 Unk_020f3618::func_02040064() {
    return 0x258000;
}

void Unk_020f3618::func_02040044() {
    for (int i = 0; i < 4; i++) {
        unk_92C[i] = 0;
    }
}

BOOL Unk_020f3618::func_0203ff90(s32* out) {
    s32 max;
    s32 best;
    s32 limit;
    Unk_020f3618_8DC* s = &unk_8DC;
    BOOL ok = TRUE;
    if (s->unk_0F != 0 && s->unk_0F != 2) {
        ok = FALSE;
    }
    if (!ok) {
        return FALSE;
    }
    max = 0;
    best = -2;
    limit = s->unk_10 * 10;
    for (int i = 0; i < 4; i++) {
        s32 v = unk_92C[i];
        if (v >= limit) {
            if (best > -2) {
                if (v > max) {
                    best = i;
                    max = v;
                } else if (max == v) {
                    best = -1;
                }
            } else {
                best = i;
                max = v;
            }
        }
    }
    if (best != -2) {
        *out = best;
        return TRUE;
    }
    return FALSE;
}
