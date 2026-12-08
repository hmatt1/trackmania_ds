// 0x020bc444..0x020bd5f8 (.text), 0x020db574..0x020db5ac (.rodata), 0x020e324c..0x020e33d0 (.data), 0x020ffd2c
// (.bss): one translation unit, Thumb code.
//
// The progression and shop tables (Unk_020ffd2c, src/unk_02042600.h; data_020ffd2c, made by src/unk_0203df5c.cpp):
// the constructor reads six scripts ("config/PlatformProgression", "RaceProgression", "PuzzleProgression",
// "BlockShop", "TrackShop", "SkinShop"), a record per entry; the other functions look records up and check them
// against the save tables (data_020f361c). func_020bc450 gives the index of a ten-character code (0 none).
// The functions are in the reverse of their order here. Names are placeholders except where the code shows what a
// thing is.
#include <nitro/types.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "unk_02042600.h"
#include "unk_02053a78.h"
#include "unk_02060a0c.h"

// ---- the unit ----

// REVISIT: this order of definition gives the ROM's order of the two tables and of their strings in the pool.
static const char* data_020e3268[] = {"nonenoneno", "TR4KMAN14C", "BL0CKR0K3R", "C4RM3K4N1C",
                                      "M1LL10N41R", "AK18319970", "AM26041999"};
static const char* data_020e324c[] = {"practice", "easy", "medium", "hard", "extreme", "bonus", "custom"};
Unk_020ffd2c* data_020ffd2c;

static inline Unk_020c5cdc* Unk_020bc444_flags() {
    Unk_02042600* t = data_020f361c;
    return (Unk_020c5cdc*)t->unk_04[t->unk_02 * 3 + 1].unk_00;
}

static inline Unk_020cc8b0* Unk_020bc444_progress() {
    Unk_02042600* t = data_020f361c;
    return (Unk_020cc8b0*)t->unk_04[t->unk_02 * 3 + 2].unk_00;
}

// The index of a difficulty's name (its first four characters), 7 if none.
static inline int Unk_020bc444_difficulty(const char* s) {
    for (int i = 0; i < 7; i++) {
        if (strncmp(s, data_020e324c[i], 4) == 0) {
            return i;
        }
    }
    return 7;
}

// REVISIT: an unused function (the link drops it) standing in for whatever used the last three strings of the
// unit's pool ("%s/%s/%d", "pla/%s/%d", "puz/%s/%d"; nothing in the ROM refers to them).
static void Unk_020bc444_unused(char* buf, const char* a, const char* b, int n) {
    sprintf(buf, "%s/%s/%d", a, b, n);
    sprintf(buf, "pla/%s/%d", b, n);
    sprintf(buf, "puz/%s/%d", b, n);
}

extern "C" {
BOOL func_020bced8(Unk_020ffd2c* p, s32 a, s32 b, s32 c);
void func_020bcb94(Unk_020ffd2c* p);
void func_020bca40(Unk_020ffd2c* p);
void func_020bc8d4(Unk_020ffd2c* p);
void func_020bc744(Unk_020ffd2c* p);
void func_020bc5ec(Unk_020ffd2c* p);
void func_020bc498(Unk_020ffd2c* p);
}

Unk_020ffd2c::Unk_020ffd2c() {
    unk_00 = 0;
    unk_04 = 0;
    memset(unk_08, 0, sizeof(unk_08));
    memset(unk_44, 0, sizeof(unk_44));
    memset(unk_1AC, 0, sizeof(unk_1AC));
    unk_4E8[0] = 0;
    unk_4E8[1] = 0;
    unk_4E8[2] = 0;
    unk_5B4 = 0;
    unk_67C = 0;
    func_020bcb94(this);
    func_020bca40(this);
    func_020bc8d4(this);
    func_020bc744(this);
    func_020bc5ec(this);
    func_020bc498(this);
}

extern "C" {

void func_020bd4dc(Unk_020ffd2c* p, u32* x, u32* y, u32* z, s32 mode, s32 a, s32 b, s32 c) {
    if (a == 6) {
        *x = 0;
        *y = 0;
        *z = 0;
        return;
    }
    switch (mode) {
    case 8: {
        Unk_020ffd2c_Platform* r = p->unk_08[b + a * 3];
        *x = r->unk_02[0];
        *y = r->unk_02[1];
        *z = r->unk_02[2];
        return;
    }
    case 1: {
        Unk_020ffd2c_Race* r = p->unk_44[b + (a * 15 + c * 5)];
        *x = r->unk_03[0];
        *y = r->unk_03[1];
        *z = r->unk_03[2];
        return;
    }
    case 7: {
        Unk_020ffd2c_Puzzle* r = p->unk_1AC[b + a * 3];
        *x = r->unk_02[0];
        *y = r->unk_02[1];
        *z = r->unk_02[2];
        return;
    }
    }
    *x = 0;
    *y = 0;
    *z = 0;
}

void func_020bd480(Unk_020ffd2c* p, u32* x, u32* y, u32* z, s32 mode, s32 a, s32 b) {
    if (mode == 8) {
        if (a != 6) {
            Unk_020ffd2c_Platform* r = p->unk_08[b + a * 3];
            *x = r->unk_02[3];
            *y = r->unk_02[4];
            *z = r->unk_02[5];
        } else {
            Unk_02093828 rec;
            data_020ffdc8->func_020d199c(b, &rec);
            *x = rec.unk_50;
            *y = rec.unk_51;
            *z = rec.unk_52;
        }
    }
}

void func_020bd440(Unk_020ffd2c* p, s32* x, s32* y, s32* z, s32 mode, s32 a, s32 b) {
    if (mode == 7) {
        Unk_020ffd2c_Puzzle* r = p->unk_1AC[b + a * 3];
        *x = r->unk_08;
        *y = r->unk_0C;
        *z = r->unk_10;
    } else {
        *x = 0;
        *y = 0;
        *z = 0;
    }
}

u16 func_020bd368(Unk_020ffd2c* p, s32 mode, s32 a, s32 b, s32 c, s32 d, s32 e) {
    if (a == 6 && mode != 2) {
        return 0;
    }
    switch (mode) {
    case 1:
    case 3:
        return p->unk_44[b + (a * 15 + c * 5)]->unk_06;
    case 8:
        return p->unk_08[b + a * 3]->unk_08;
    case 7:
        return p->unk_1AC[b + a * 3]->unk_14;
    case 2: {
        u16 t[7][4] = {{5, 15, 20, 25},      {10, 25, 40, 50},     {20, 50, 80, 100}, {30, 75, 120, 150},
                       {40, 100, 160, 200}, {50, 125, 200, 250}, {10, 25, 50, 100}};
        s32 i = d;
        if (e == 3) {
            i -= 1;
        } else if (e == 2) {
            i -= 2;
        }
        if (i < 0) {
            return 0;
        }
        return t[a][i];
    }
    case 4:
    case 5:
        return 0;
    default:
        return 0;
    }
}

static inline BOOL Unk_020bc444_platform(Unk_020ffd2c* p, s32 a, s32 b) {
    if (a == 6) {
        return TRUE;
    }
    if (p->unk_04 & 2) {
        return FALSE;
    }
    Unk_020ffd2c_Platform* r = p->unk_08[(u32)(b + a * 3)];
    Unk_020cc8b0* q = Unk_020bc444_progress();
    if (r->unk_02[0] <= q->func_020cc164(0, 8) && r->unk_02[1] <= q->func_020cc164(1, 8) &&
        r->unk_02[2] <= q->func_020cc164(2, 8)) {
        return FALSE;
    }
    return TRUE;
}

static inline BOOL Unk_020bc444_puzzle(Unk_020ffd2c* p, s32 a, s32 b) {
    if (a == 6) {
        return TRUE;
    }
    if (p->unk_04 & 2) {
        return FALSE;
    }
    Unk_020ffd2c_Puzzle* r = p->unk_1AC[(u32)(b + a * 3)];
    Unk_020cc8b0* q = Unk_020bc444_progress();
    if (r->unk_02[0] <= q->func_020cc164(0, 7) && r->unk_02[1] <= q->func_020cc164(1, 7) &&
        r->unk_02[2] <= q->func_020cc164(2, 7)) {
        return FALSE;
    }
    return TRUE;
}

BOOL func_020bd234(Unk_020ffd2c* p, s32 mode, s32 a, s32 b, s32 c) {
    switch (mode) {
    case 8:
        return Unk_020bc444_platform(p, a, b);
    case 1:
        return func_020bced8(p, a, b, c);
    case 7:
        return Unk_020bc444_puzzle(p, a, b);
    case 6:
        return TRUE;
    default:
        return TRUE;
    }
}

static inline BOOL Unk_020bc444_races(Unk_020ffd2c* p, s32 a, s32 c) {
    if (a == 6) {
        return data_020ffdc8->func_020d1ad8() == 0;
    }
    if (p->unk_04 & 2) {
        return FALSE;
    }
    for (int i = 0; i < 5; i++) {
        if (!func_020bced8(p, a, i, c)) {
            return FALSE;
        }
    }
    return TRUE;
}

BOOL func_020bcfc4(Unk_020ffd2c* p, s32 mode, s32 a) {
    switch (mode) {
    case 8:
        if (a == 6) {
            return TRUE;
        }
        if (p->unk_04 & 2) {
            return FALSE;
        }
        for (int i = 0; i < 3; i++) {
            if (!Unk_020bc444_platform(p, a, i)) {
                return FALSE;
            }
        }
        return TRUE;
    case 1:
        if (Unk_020bc444_races(p, a, 0) && Unk_020bc444_races(p, a, 1)) {
            return Unk_020bc444_races(p, a, 2);
        }
        return FALSE;
    case 7:
        if (a == 6) {
            return TRUE;
        }
        if (p->unk_04 & 2) {
            return FALSE;
        }
        for (int i = 0; i < 3; i++) {
            if (!Unk_020bc444_puzzle(p, a, i)) {
                return FALSE;
            }
        }
        return TRUE;
    }
    return FALSE;
}

BOOL func_020bcf84(Unk_020ffd2c* p, s32 unused, s32 a, s32 c) {
    if (p->unk_04 & 2) {
        return FALSE;
    }
    for (int i = 0; i < 5; i++) {
        if (!func_020bced8(p, a, i, c)) {
            return FALSE;
        }
    }
    return TRUE;
}

// REVISIT: kept out of line only because the ROM's callers call it; how the original did so is not known.
#pragma auto_inline off
BOOL func_020bced8(Unk_020ffd2c* p, s32 a, s32 b, s32 c) {
    if (a == 6) {
        return TRUE;
    }
    if (p->unk_04 & 2) {
        return FALSE;
    }
    if (b == 4 && a != 5) {
        return Unk_020bc444_flags()->func_020c5a7c(a + c * 5);
    }
    Unk_020ffd2c_Race* r = p->unk_44[b + (a * 15 + c * 5)];
    Unk_020cc8b0* q = Unk_020bc444_progress();
    if (r->unk_03[0] <= q->func_020cc164(0, 1) && r->unk_03[1] <= q->func_020cc164(1, 1) &&
        r->unk_03[2] <= q->func_020cc164(2, 1)) {
        return FALSE;
    }
    return TRUE;
}

#pragma auto_inline reset

Unk_020ffd2c_Block* func_020bce94(Unk_020ffd2c* p, s32 a, s32 b) {
    Unk_020ffd2c_Block** r = &p->unk_1E8[a][b];
    (*r)->unk_03 = Unk_020bc444_flags()->func_020c5aa0(a, b) == 0 ? 1 : 0;
    return *r;
}

u8 func_020bce30(Unk_020ffd2c* p, s32 a, u32 id) {
    if (p->unk_04 & 4) {
        return 0;
    }
    for (u32 i = 0; i < p->unk_4E8[a]; i++) {
        if (id == p->unk_1E8[a][i]->unk_04) {
            return Unk_020bc444_flags()->func_020c5aa0(a, i);
        }
    }
    return 0;
}

BOOL func_020bce00(Unk_020ffd2c* p) {
    if (p->unk_00 != 0) {
        return TRUE;
    }
    return Unk_020bc444_progress()->func_020cbc14();
}

u8 func_020bcdd4(Unk_020ffd2c* p) {
    if (p->unk_00 != 0) {
        return 1;
    }
    return Unk_020bc444_progress()->unk_45C;
}

Unk_020ffd2c_Track* func_020bcd98(Unk_020ffd2c* p, s32 i) {
    Unk_020ffd2c_Track** r = &p->unk_4F4[i];
    (*r)->unk_0D = Unk_020bc444_flags()->func_020c5a7c(i) == 0 ? 1 : 0;
    return *r;
}

Unk_020ffd2c_Skin* func_020bcd48(Unk_020ffd2c* p, s32 i) {
    BOOL open = TRUE;
    if (p->unk_5B8[i]->unk_08 == 0 && Unk_020bc444_flags()->func_020c5a5c(i) == 0) {
        open = FALSE;
    }
    p->unk_5B8[i]->unk_09 = open == 0 ? 1 : 0;
    return p->unk_5B8[i];
}

u8 func_020bcd00(Unk_020ffd2c* p, s32 a, s32 b) {
    if (p->unk_04 & 8) {
        return 0;
    }
    u32 i = b + a * 16;
    if (p->unk_5B8[i]->unk_08 != 0) {
        return 0;
    }
    return Unk_020bc444_flags()->func_020c5a5c(i);
}

void func_020bcb94(Unk_020ffd2c* p) {
    char path[256];
    snprintf(path, sizeof(path), "config/PlatformProgression");
    Unk_02060598_Ptr obj = Unk_02060a0c::getInstance()->func_02060598(Unk_02044310(path));
    Unk_02053a78 table = obj->getGlobal("PlatformProgression");
    for (Unk_02053a78 key = table.first(); key.type != 0; key = table.next(key)) {
        Unk_02053a78 v = table.get(key);
        Unk_020ffd2c_Platform* r = new Unk_020ffd2c_Platform;
        r->unk_01 = Unk_020bc444_difficulty(v.getString(0));
        r->unk_00 = v.getNumber(1) >> 12;
        r->unk_00--;
        r->unk_02[0] = v.getNumber(2) >> 12;
        r->unk_02[1] = v.getNumber(3) >> 12;
        r->unk_02[2] = v.getNumber(4) >> 12;
        r->unk_02[3] = v.getNumber(5) >> 12;
        r->unk_02[4] = v.getNumber(6) >> 12;
        r->unk_02[5] = v.getNumber(7) >> 12;
        r->unk_08 = v.getNumber(8) >> 12;
        p->unk_08[r->unk_00] = r;
    }
}

void func_020bca40(Unk_020ffd2c* p) {
    char path[256];
    snprintf(path, sizeof(path), "config/RaceProgression");
    Unk_02060598_Ptr obj = Unk_02060a0c::getInstance()->func_02060598(Unk_02044310(path));
    Unk_02053a78 table = obj->getGlobal("RaceProgression");
    for (Unk_02053a78 key = table.first(); key.type != 0; key = table.next(key)) {
        Unk_02053a78 v = table.get(key);
        Unk_020ffd2c_Race* r = new Unk_020ffd2c_Race;
        r->unk_01 = Unk_020bc444_difficulty(v.getString(0));
        r->unk_02 = v.getNumber(1) >> 12;
        r->unk_00 = v.getNumber(2) >> 12;
        r->unk_00--;
        r->unk_03[0] = v.getNumber(3) >> 12;
        r->unk_03[1] = v.getNumber(4) >> 12;
        r->unk_03[2] = v.getNumber(5) >> 12;
        r->unk_06 = v.getNumber(6) >> 12;
        p->unk_44[r->unk_00] = r;
    }
}

void func_020bc8d4(Unk_020ffd2c* p) {
    char path[256];
    snprintf(path, sizeof(path), "config/PuzzleProgression");
    Unk_02060598_Ptr obj = Unk_02060a0c::getInstance()->func_02060598(Unk_02044310(path));
    Unk_02053a78 table = obj->getGlobal("PuzzleProgression");
    for (Unk_02053a78 key = table.first(); key.type != 0; key = table.next(key)) {
        Unk_02053a78 v = table.get(key);
        Unk_020ffd2c_Puzzle* r = new Unk_020ffd2c_Puzzle;
        r->unk_01 = Unk_020bc444_difficulty(v.getString(0));
        r->unk_00 = v.getNumber(1) >> 12;
        r->unk_00--;
        r->unk_02[0] = v.getNumber(2) >> 12;
        r->unk_02[1] = v.getNumber(3) >> 12;
        r->unk_02[2] = v.getNumber(4) >> 12;
        r->unk_08 = v.getNumber(5);
        r->unk_0C = v.getNumber(6);
        r->unk_10 = v.getNumber(7);
        r->unk_14 = v.getNumber(8) >> 12;
        p->unk_1AC[r->unk_00] = r;
    }
}

void func_020bc744(Unk_020ffd2c* p) {
    char path[256];
    snprintf(path, sizeof(path), "config/BlockShop");
    Unk_02060598_Ptr obj = Unk_02060a0c::getInstance()->func_02060598(Unk_02044310(path));
    Unk_02053a78 table = obj->getGlobal("BlockShop");
    for (Unk_02053a78 key = table.first(); key.type != 0; key = table.next(key)) {
        Unk_02053a78 v = table.get(key);
        Unk_020ffd2c_Block* r = new Unk_020ffd2c_Block;
        r->unk_04 = (int)strtod(v.getString(0), NULL);
        r->unk_00 = v.getNumber(1) >> 12;
        s32 list = v.getNumber(2);
        r->unk_02 = v.getNumber(3) >> 12;
        const char* s = v.getString(4);
        u32 n = strlen(s);
        char* d = new char[n + 1];
        strncpy(d, s, n);
        d[n] = 0;
        r->unk_08 = d;
        r->unk_03 = 1;
        r->unk_0C = v.getNumber(5) >> 12;
        r->unk_10 = v.getNumber(6) >> 12;
        r->unk_14 = v.getNumber(7) >> 12;
        r->unk_18 = v.getNumber(8) >> 12;
        list >>= 12;
        p->unk_1E8[list][p->unk_4E8[list]] = r;
        p->unk_4E8[list]++;
    }
}

void func_020bc5ec(Unk_020ffd2c* p) {
    char path[256];
    snprintf(path, sizeof(path), "config/TrackShop");
    Unk_02060598_Ptr obj = Unk_02060a0c::getInstance()->func_02060598(Unk_02044310(path));
    Unk_02053a78 table = obj->getGlobal("TrackShop");
    for (Unk_02053a78 key = table.first(); key.type != 0; key = table.next(key)) {
        Unk_02053a78 v = table.get(key);
        Unk_020ffd2c_Track* r = new Unk_020ffd2c_Track;
        r->unk_00 = v.getNumber(0) >> 12;
        r->unk_02 = v.getNumber(1) >> 12;
        r->unk_04 = v.getNumber(2) >> 12;
        r->unk_0C = v.getNumber(3) >> 12;
        r->unk_08 = v.getNumber(4) >> 12;
        const char* s = v.getString(5);
        u32 n = strlen(s);
        char* d = new char[n + 1];
        strncpy(d, s, n);
        d[n] = 0;
        r->unk_10 = d;
        r->unk_0D = 1;
        p->unk_4F4[p->unk_5B4] = r;
        p->unk_5B4++;
    }
}

void func_020bc498(Unk_020ffd2c* p) {
    char path[256];
    snprintf(path, sizeof(path), "config/SkinShop");
    Unk_02060598_Ptr obj = Unk_02060a0c::getInstance()->func_02060598(Unk_02044310(path));
    Unk_02053a78 table = obj->getGlobal("SkinShop");
    for (Unk_02053a78 key = table.first(); key.type != 0; key = table.next(key)) {
        Unk_02053a78 v = table.get(key);
        Unk_020ffd2c_Skin* r = new Unk_020ffd2c_Skin;
        r->unk_00 = v.getNumber(0) >> 12;
        r->unk_02 = v.getNumber(1) >> 12;
        r->unk_04 = v.getNumber(2) >> 12;
        r->unk_08 = v.getNumber(3) >> 12;
        const char* s = v.getString(4);
        u32 n = strlen(s);
        char* d = new char[n + 1];
        strncpy(d, s, n);
        d[n] = 0;
        r->unk_0C = d;
        r->unk_09 = r->unk_08 == 0 ? 1 : 0;
        p->unk_5B8[p->unk_67C] = r;
        p->unk_67C++;
    }
}

BOOL func_020bc484(Unk_020ffd2c* p, int n) {
    if (p->unk_04 & (1 << n)) {
        return TRUE;
    }
    return FALSE;
}

// The index of a code (1..6), 0 if it is none of them.
int func_020bc450(Unk_020ffd2c* p, const char* s) {
    for (int i = 1; i < 7; i++) {
        if (strncmp(data_020e3268[i], s, 10) == 0) {
            return i;
        }
    }
    return 0;
}

void func_020bc444(Unk_020ffd2c* p, int n) {
    p->unk_04 |= 1 << n;
}

}
