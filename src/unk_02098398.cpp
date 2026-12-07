// 0x02098398..0x020986dc (.text), 0x020e1b6c..0x020e1b90 (.data): one translation unit, Thumb.
//
// Unk_020986b8, one of the classes 0x02042b70 creates (src/unk_02042a10.cpp, its index 0x3e): sends a 0x800-byte
// block (data_020f3618's unk_D8) to the other players over the network layer in eight 0x100-byte pieces, message 20
// carrying a piece and message 21 the pieces a player has. unk_10 1 is the sender, 2 a receiver. The functions come
// in the reverse of their order here. Names are placeholders except where the code shows what a thing is.
#include <nitro/types.h>
#include <string.h>

#include "unk_02042750.h"
#include "unk_02042aa4.h"
#include "unk_02042600.h"
#include "unk_0203ff90.h"
#include "unk_020416bc.h"
#include "unk_020f35d0.h"
#include "unk_020ffc58.h"
#include "unk_020935ac.h"

// ---- what the unit uses from elsewhere ----

extern "C" void* func_020d18e8(Unk_02042720* p, s32 a, u16* size, s32* error);
extern "C" void func_02097604(s32 error, int b, int c, int d);
extern "C" void func_0203d350(Unk_020f35d0* self);

// ---- the unit ----

// Message 20: one piece of the block.
struct Unk_02098398_Piece {
    s32 unk_00;  // 20
    u16 unk_04;  // the block's size
    u16 unk_06;  // the piece
    u8 unk_08;
    u8 unk_09[0x100];
    u8 unk_109;  // the sender has seen every player has every piece
};

// Message 21: the pieces a player has.
struct Unk_02098398_Have {
    s32 unk_00;  // 21
    u16 unk_04;
};

struct Unk_020986b8 : Unk_02042750 {
    s32 unk_10;  // 1 sends, 2 receives
    s32 unk_14;  // frames
    s32 unk_18;  // the next piece to send
    s32 unk_1C;  // the block's size
    s32 unk_20;  // frames until it goes on, 0 while waiting
    u8* unk_24;  // the block
    u32 unk_28;  // a bit per player
    s32 unk_2C[8];  // the pieces each player has (a bit each)
    u8 unk_4C;

    Unk_020986b8();
    virtual ~Unk_020986b8();
    virtual void vf3(int arg);
    virtual void vf4(int arg);
    virtual void vf5(int arg);
};

Unk_020986b8::Unk_020986b8() : Unk_02042750(0x3e, -1), unk_24(0) {
}

Unk_020986b8::~Unk_020986b8() {
}

void Unk_020986b8::vf3(int arg) {
    unk_24 = data_020f3618->unk_D8;
    BOOL sender = FALSE;
    if (!data_020ffc5c->unk_00) {
        sender = data_020ffc5c->func_02095580();
    }
    if (sender) {
        unk_10 = 1;
        u16 size = 0;
        s32 error;
        void* src = func_020d18e8(data_020ffdc8, data_020ffc58->unk_2C, &size, &error);
        if (error) {
            data_020f35d0->unk_2C[1] = 1;
            func_0203d350(data_020f35d0);
            data_020ffc5c->func_020953c0(0);
            func_02097604(error, 1, 5, 0);
            return;
        }
        unk_1C = size;
        memcpy(unk_24, src, unk_1C);
        data_020f3618->unk_8D8 = unk_1C;
    } else {
        unk_10 = 2;
        unk_1C = 0;
    }
    unk_28 = data_020ffc5c->func_02095428();
    for (s32 i = 0; i < 8; i++) {
        unk_2C[i] = 0;
    }
    unk_18 = 0;
    unk_14 = 0;
    unk_4C = 0;
    unk_20 = 0;
}

void Unk_020986b8::vf4(int arg) {
    u32 size;
    u32 from;
    Unk_02098398_Have have;
    Unk_02098398_Piece piece;
    Unk_02098398_Piece* m;
    for (m = (Unk_02098398_Piece*)data_020ffc5c->func_02095678(&from, &size); m != 0;
         m = (Unk_02098398_Piece*)data_020ffc5c->func_02095678(&from, &size)) {
        if (m->unk_00 == 20) {
            memcpy(unk_24 + ((m->unk_06 & 15) << 8), m->unk_09, 0x100);
            unk_2C[0] |= 1 << (m->unk_06 & 15);
            data_020f3618->unk_8D8 = m->unk_04;
            if (m->unk_109) {
                unk_20 = 16;
            }
        } else if (m->unk_00 == 21) {
            unk_2C[from & 7] |= m->unk_04;
        }
        data_020ffc5c->func_02095640();
    }
    if (unk_14 % 3 == 0) {
        if (unk_10 == 1) {
            piece.unk_00 = 20;
            piece.unk_06 = (u8)unk_18;
            piece.unk_109 = unk_4C;
            piece.unk_04 = unk_1C;
            memcpy(piece.unk_09, unk_24 + (unk_18 << 8), 0x100);
            unk_18++;
            if (unk_18 > 7) {
                unk_18 = 0;
            }
            data_020ffc5c->func_020955d8(&piece, sizeof(piece), 0);
            unk_4C = 1;
            for (s32 i = 0; i < 8; i++) {
                if (((1 << i) & unk_28) && i != data_020f3618->func_020410f4() && unk_2C[i] != 0xff) {
                    unk_4C = 0;
                }
            }
            if (unk_4C && unk_20 == 0) {
                unk_20 = 16;
            }
        } else if (unk_10 == 2) {
            have.unk_00 = 21;
            have.unk_04 = (u8)unk_2C[0];
            data_020ffc5c->func_020955d8(&have, sizeof(have), 0);
        }
    }
    if (unk_20 != 0) {
        unk_20--;
        if (unk_20 == 0) {
            data_020f3618->func_0204037c();
            func_020935ac(1, 0x27, 1);
            return;
        }
    }
    unk_14++;
    BOOL lost = FALSE;
    if (!data_020ffc5c->func_02095484()) {
        lost = TRUE;
    }
    if (data_020ffc5c->unk_00) {
        if (unk_28 != data_020ffc5c->func_02095428()) {
            lost = TRUE;
        }
    } else if (data_020ffc5c->func_02095580()) {
        if (unk_28 != data_020ffc5c->func_02095428()) {
            lost = TRUE;
        }
    }
    if (lost) {
        if (!data_020ffc5c->unk_00) {
            data_020ffc5c->func_020953c0(0);
        }
        data_020f35d0->unk_2C[1] = 1;
        func_0203d350(data_020f35d0);
        func_020935ac(0, 0x3c, 1);
    }
}

void Unk_020986b8::vf5(int arg) {
    unk_24 = 0;
}
