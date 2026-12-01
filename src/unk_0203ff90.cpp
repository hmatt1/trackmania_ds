// 0x0203ff90..0x020416bc (.text), 0x020dd228..0x020dd29c (.data), 0x020da114..0x020da12c (.rodata): one translation
// unit. All of it is ARM code. Unk_020418d0 and its table Unk_02041ab0, which come next in the ROM, are two more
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

#include "unk_020416bc.h"
#include "unk_02042600.h"
#include "unk_02042aa4.h"

#include <nitro/code32.h>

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

struct Unk_027e0bb4_4C {
    u8 unk_000[0x28c];
    s32 unk_28C;
    u8 unk_290[4];
    u8 unk_294;
    u8 unk_295;
};

struct Unk_027e0bb4_Elem {
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    u8 unk_04[0x48];
    Unk_027e0bb4_4C* unk_4C;
    u8 unk_50[8];
    u32 unk_58;
    u8 unk_5C[0x4c];
    s32 unk_A8;
    u8 unk_AC;
    u8 unk_AD;
};

// The players (data_027e0bb4).
struct Unk_027e0bb4 {
    std::vector<Unk_027e0bb4_Elem*> unk_00;
};

struct Unk_020ffbe0;
struct Unk_0212e5c0 {
    u8 unk_00[0x3c];
    u8 unk_3C[1];
};

struct Unk_020ffc58 {
    u8 unk_00[8];
    u32 unk_08;
    u8 unk_0C[4];
    s32 unk_10;
    u8 unk_14[0xc];
    s32 unk_20;
    s32 unk_24;
    s32 unk_28;
    s32 unk_2C;
};

extern "C" {
extern Unk_027e0bb4* data_027e0bb4;
extern Unk_020ffbe0* data_020ffbe0;
extern Unk_0212e5c0* data_ov002_0212e5c0;
extern Unk_020ffc58* data_020ffc58;

void func_ov002_02111d54(Unk_027e0bb4_Elem* p, void* pos);
Unk_ov002_021108fc* func_ov002_021108fc(Unk_027e0bb4_Elem* p);
Unk_027e0bb4_Elem* func_ov002_02120074(Unk_027e0bb4* p);
void func_ov002_02111f44(Unk_027e0bb4_Elem* p, u32 n);
void func_ov002_02111d04(Unk_027e0bb4_Elem* p);
int func_0208a4c8(Unk_020ffbe0* p, const char* name);
const char* func_0208a4a4(Unk_020ffbe0* p, int id);
void func_0208a344(char* buf, u32 size, const char* fmt, ...);
void func_020b1e1c(void* p, const char* text, int a, int b);
void func_0208a388(char* dst, const char* src);
void func_020d199c(Unk_02042720* p, s32 a, Unk_02093828* out);
void func_020d0ec8(Unk_02042720* p, void* a, Unk_02093828* out);
void func_02094c5c(Unk_020ffc58* p, u32 i, s32 a, u32 b);
void func_02094c78(Unk_020ffc58* p, int a, u32 b, u32 c, int d);
void func_020935ac(int a, int b, int c);
}

// ---- Unk_020f3618 ----

// A player's two direction vectors, packed to 16 bits a component.
struct Unk_020f3618_14_0C {
    u32 unk_00;
    u32 unk_04;
    u32 unk_08;
};

// A player's state as sent in messages 4 and 5.
struct Unk_020f3618_14 {
    fx32 unk_00;  // position
    fx32 unk_04;
    fx32 unk_08;
    Unk_020f3618_14_0C unk_0C;
    u32 unk_18;  // flags
    u16 unk_1C;
    Unk_020f3618_14() : unk_18(0), unk_1C(0) {}
};

// A player's name: up to 10 characters (cleared by 0x02041114), in 12 bytes.
struct Unk_020f3618_00 {
    char unk_00[12];
};

struct Unk_020f3618_8DC {
    s32 unk_00;
    u16 unk_04;
    u8 unk_06[9];
    u8 unk_0F;
    u8 unk_10;
    u8 unk_11;
    u8 unk_12;
    u8 unk_13;
};

struct Unk_020f3618;
typedef BOOL (Unk_020f3618::*Unk_020f3618_Handler)(void* msg, u32 from);

struct Unk_020f3618 {
    std::vector<Unk_020f3618_00> unk_00;
    u32 unk_0C;  // this player's index
    u32 unk_10;
    Unk_020f3618_14 unk_14[4];
    u8 unk_94;
    u8 unk_95;
    std::vector<Unk_020f3618_Handler> unk_98;
    Unk_02041ab0 unk_A4;
    u8 unk_B0;
    u8 unk_B1;
    u8 unk_B2;
    u8 unk_B3;
    u8 unk_B4;
    u8 unk_B5;
    u8 unk_B6;
    u8 unk_B7;
    u8 unk_B8;
    u16 unk_BA;
    u16 unk_BC;
    u16 unk_BE;
    u16 unk_C0;
    u8 unk_C2;
    u8 unk_C3;
    u8 unk_C4;
    u8 unk_C5;
    u8 unk_C6;
    u8 unk_C7;
    u8 unk_C8[0x8d8 - 0xc8];
    s32 unk_8D8;
    Unk_020f3618_8DC unk_8DC;
    u32 unk_8F0[4];
    u8 unk_900[0xc];
    s32 unk_90C;
    u8 unk_910;
    s32 unk_914[5];
    s32 unk_928;
    s32 unk_92C[4];

    Unk_020f3618();
    BOOL func_0203ff90(s32* out);
    void func_02040044();
    static u32 func_02040064();
    void func_0204006c();
    void func_0204009c();
    void func_020400a8();
    void func_020400b4();
    void func_020400c0();
    BOOL func_020401ac(void* msg, u32 from);
    void func_02040250();
    void func_0204037c();
    void func_020404ac(BOOL a);
    u8 func_020406c0();
    void func_02040708();
    BOOL func_0204071c(void* msg, u32 from);
    BOOL func_020407dc(void* msg, u32 from);
    void func_020408d8(u32 i, Unk_027e0bb4_Elem* p);
    void func_02040b5c(u32 n);
    void func_02040f28(u32 n);
    void func_02040f70(u32 n);
    void func_020410d0();
    void func_020410e4();
    u32 func_020410f4();
    void func_020410fc(u32 a);
    Unk_020f3618_00* func_02041104(int i);
    void func_02041114(int i, const char* name);
    void func_02041170();
};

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

extern "C" Unk_020f3618* data_020f3618;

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
            data_027e0bb4->unk_00[i]->vf8();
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
    Unk_027e0bb4* players;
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
    players = data_027e0bb4;
    j0 = 0;
    for (i = 0; i < 4; i++) {
        bit = 1 << i;
        if (unk_C0 & bit) {
            p = players->unk_00[i];
            for (j = j0; j < n; j++) {
                func_ov002_02111f44(p, n - j);
            }
            if ((unk_BE & bit) && !(unk_BC & bit)) {
                func_ov002_02111d04(p);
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
#pragma auto_inline off
static Unk_020f3618_14* func_02040ed4(Unk_020f3618_14* dst, const Unk_020f3618_14* src) {
    *dst = *src;
    return dst;
}
#pragma auto_inline reset

void Unk_020f3618::func_02040b5c(u32 n) {
    func_02040250();
    func_020400c0();
    Unk_027e0bb4* players = data_027e0bb4;
    Unk_020ffc5c* net = data_020ffc5c;
    if (net->func_02095580()) {
        u32 count = players->unk_00.size();
        for (int i = 0; i < count; i++) {
            func_020408d8(i, players->unk_00[i]);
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
        Unk_027e0bb4_Elem* p = func_ov002_02120074(players);
        const VecFx32& v1 = func_ov002_021108fc(p)->unk_18;
        const VecFx32& v0 = func_ov002_021108fc(p)->unk_0C;
        msg.unk_04.unk_0C.unk_00 = (v0.x & 0xffff) | ((v0.y & 0xffff) << 16);
        msg.unk_04.unk_0C.unk_04 = (v0.z & 0xffff) | ((v1.x & 0xffff) << 16);
        msg.unk_04.unk_0C.unk_08 = (v1.y & 0xffff) | ((v1.z & 0xffff) << 16);
        const VecFx32& pos = func_ov002_021108fc(p)->unk_24;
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
    u32 count = players->unk_00.size();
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
    v1 = &func_ov002_021108fc(p)->unk_18;
    v0 = &func_ov002_021108fc(p)->unk_0C;
    unk_14[i].unk_0C.unk_00 = (v0->x & 0xffff) | ((v0->y & 0xffff) << 16);
    unk_14[i].unk_0C.unk_04 = (v0->z & 0xffff) | ((v1->x & 0xffff) << 16);
    unk_14[i].unk_0C.unk_08 = (v1->y & 0xffff) | ((v1->z & 0xffff) << 16);
    const VecFx32& pos = func_ov002_021108fc(p)->unk_24;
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
            func_ov002_02111d54(data_027e0bb4->unk_00[i], &msg->unk_04[i]);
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
        func_ov002_02111d54(data_027e0bb4->unk_00[i], &msg->unk_04);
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

// The shift of each of a player's three bytes in unk_8F0 (by Unk_020ffc58::unk_20). 0x020404ac has the same table
// as a local array; 0x0204037c copies this one. Guess: an anonymous local in both puts 0x0204037c's first in .rodata
// (the later-compiled one comes first), and the ROM has 0x020404ac's first; a constant defined before the functions
// comes after them.
struct Unk_020da120 {
    u32 v[3];
};
static const Unk_020da120 s_shifts = {{0, 8, 16}};

void Unk_020f3618::func_020404ac(BOOL a) {
    for (int i = 0; i < 4; i++) {
        unk_92C[i] = 0;
    }
    unk_C0 = 0;
    unk_928 = 0;
    Unk_020ffc58* s = data_020ffc58;
    s->unk_10 = 2;
    s->unk_28 = unk_8DC.unk_12;
    s->unk_2C = unk_914[unk_928];
    if (s->unk_28 == 6) {
        if (!a) {
            s->unk_20 = 0;
            s->unk_24 = 0;
        } else {
            Unk_02042720* d = data_020ffdc8;
            Unk_02093828 r;
            func_020d199c(d, unk_914[unk_928], &r);
            s->unk_20 = r.unk_04;
            s->unk_24 = r.unk_08;
        }
    } else {
        s->unk_20 = unk_8DC.unk_11;
        s->unk_24 = 0;
    }
    u32 shifts[3] = {0, 8, 16};
    for (int i = 0; i < 4; i++) {
        if (i == unk_0C) {
            func_02094c78(s, 0, unk_8DC.unk_11, (unk_8F0[i] >> shifts[unk_8DC.unk_11]) & 0xff, -1);
        } else if (!a || (unk_8DC.unk_04 & (1 << i))) {
            u32 bit = 1 << i;
            if (unk_8DC.unk_04 & bit) {
                func_02094c78(s, 2, unk_8DC.unk_11, (unk_8F0[i] >> shifts[unk_8DC.unk_11]) & 0xff, -1);
                unk_C0 |= bit;
            }
        }
    }
    u16 m = unk_8DC.unk_04;
    unk_BE = m;
    unk_BC = m;
    unk_94 = m;
    if (unk_B8 != 0) {
        data_020f3634->func_020429e8(0x3d);
    } else if (s->unk_28 == 6) {
        data_020f3634->func_020429e8(0x3e);
    } else {
        func_020935ac(1, 0x27, 1);
    }
}

void Unk_020f3618::func_0204037c() {
    Unk_020ffc58* s = data_020ffc58;
    if (s->unk_28 == 6) {
        Unk_02093828 r;
        if (unk_0C == 0 || unk_B7 == 0) {
            func_020d199c(data_020ffdc8, unk_914[unk_928], &r);
        } else {
            func_020d0ec8(data_020ffdc8, (u8*)data_020f3618 + 0xd8, &r);
        }
        s->unk_20 = r.unk_04;
        s->unk_24 = r.unk_08;
    } else {
        s32 v = s->unk_24;
        if (v >= 3) {
            v = 0;
        }
        s->unk_24 = v;
    }
    for (u32 i = 0; i < s->unk_08; i++) {
        u32 v = i;
        if (unk_B7) {
            Unk_020da120 sh = s_shifts;
            u32* shifts = sh.v;
            v = (unk_8F0[i] >> shifts[s->unk_20]) & 0xff;
        }
        func_02094c5c(s, i, s->unk_20, v);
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
                    func_020b1e1c(data_ov002_0212e5c0->unk_3C, buf, 0, 0xb4);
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
    Unk_027e0bb4_Elem* p = data_027e0bb4->unk_00[i];
    u32 bit = 1 << i;
    if (bit & unk_C0) {
        func_ov002_02111d54(p, &msg->unk_04);
        unk_14[i] = msg->unk_04;
        unk_95 |= bit;
    }
    unk_90C++;
    return TRUE;
}

void Unk_020f3618::func_020400c0() {
    Unk_027e0bb4* players = data_027e0bb4;
    unk_B6 = 1;
    for (int i = 0; i < 4; i++) {
        if ((unk_94 & (1 << i)) && players->unk_00[i]->unk_AD == 0) {
            unk_B6 = 0;
        }
    }
    if (unk_0C == 0) {
        unk_B5 = 0;
        if (players->unk_00[0]->unk_A8 == 0) {
            return;
        }
        u32 mask = data_020ffc5c->func_02095428();
        for (int i = 1; i < 4; i++) {
            if (((unk_C0 >> i) & 1) && ((mask >> i) & 1) && players->unk_00[i]->unk_A8 == 0) {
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

u32 Unk_020f3618::func_02040064() {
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
