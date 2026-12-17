// 0x020af860..0x020b00e8 (.text), 0x020e2dfc..0x020e2e20 (.data): one translation unit, all ARM code.
//
// Unk_020b00a4, the first of the objects of the save tables (src/unk_02042600.h; SaveTables's constructor makes
// three): flags, small numbers and nine texts of up to 10 characters. vf2 sets the defaults, vf3 reads the fields,
// vf4 writes them, vf5 gives 22; the setters mark the object changed (unk_04). The functions come in the reverse of
// their order here.
// Names are placeholders except where the code shows what a thing is.
#include <nitro/types.h>
#include <string.h>

#include "unk_02042600.h"

// ---- what the unit uses from elsewhere (dsd's names) ----

extern "C" {
u32 func_0208a390(const char* s);
int func_0208a368(const char* a, const char* b);
void func_0208a388(char* dst, const char* src);
// The buffer vf3's texts are read into. Not this file's: the link order puts it in src/unk_02041e40.cpp's .bss
// (picked there, see that file), between saveTables and data_020f362c.
extern char data_020f3620[11];
}

// ---- the unit ----

// The element of the array of 162 that UiSpriteTable's constructor makes (0x020af838; src/unk_020aa68c.cpp's range).
struct Unk_020af860 {
    s32 unk_00;
    Unk_020af860();
};

extern "C" {
void func_020af874(Unk_020b00a4* p, u32 i, s32 v);
u32 func_020af890(Unk_020b00a4* p);
s32 func_020af8a8(Unk_020b00a4* p, u32 i);
void func_020af8b4(Unk_020b00a4* p, u8 v);
void func_020af8cc(Unk_020b00a4* p, u32 i, const char* s);
void func_020af948(Unk_020b00a4* p, const char* s);
void func_020af9a4(Unk_020b00a4* p, u8 v);
void func_020af9bc(Unk_020b00a4* p, s32 v);
void func_020af9d4(Unk_020b00a4* p, u8 v);
void func_020af9ec(Unk_020b00a4* p, u32 i, s32 v);
void func_020afa08(Unk_020b00a4* p, u8 v);
void func_020afa20(Unk_020b00a4* p, u8 v);
void func_020afa38(Unk_020b00a4* p, s32 v);
}

#include <nitro/code32.h>

Unk_020b00a4::Unk_020b00a4() {
    reset();
}

// Out of line: its copies (D0, then D1) come just before the constructor.
Unk_020b00a4::~Unk_020b00a4() {}

void Unk_020b00a4::reset() {
    unk_06 = 1;
    unk_08 = -1;
    unk_0C = 1;
    unk_0D = 1;
    unk_0E = 0;
    unk_0F = 1;
    unk_10 = 1;
    for (int i = 0; i < 3; i++) {
        unk_14[i] = 0;
    }
    unk_20[0] = 1;
    unk_20[1] = 1;
    unk_20[2] = 1;
    unk_20[3] = 1;
    unk_20[4] = 1;
    unk_20[5] = 1;
    unk_20[6] = 1;
    unk_20[7] = 1;
    unk_28 = 0;
    unk_2C = 0;
    unk_2D[0] = 0;
    unk_90 = 1;
    for (int i = 0; i < 8; i++) {
        unk_38[i][0] = 0;
    }
    unk_94 = 0;
    for (int i = 0; i < 3; i++) {
        unk_98[i] = 0;
    }
    unk_98[0] = 2;
    unk_A4 = 0;
    dirty = 1;
}

// Reads a text written by func_020afc2c into the buffer.
// REVISIT: as func_020afc2c, kept out of line by the pragma.
#pragma auto_inline off
static char* func_020aff40(SaveReader* r) {
    u32 n = r->readBits(4);
    if (n > 10) {
        n = 10;
    }
    u32 i = 0;
    char* d = data_020f3620;
    for (; i < 10; i++) {
        *d++ = r->readBits(8);
    }
    data_020f3620[n] = 0;
    return data_020f3620;
}
#pragma auto_inline reset

void Unk_020b00a4::load(SaveReader* r) {
    unk_06 = r->readBits(1) ? 1 : 0;
    unk_08 = r->readBits(3);
    if (unk_08 == 7) {
        unk_08 = -1;
    }
    unk_0C = r->readBits(1) ? 1 : 0;
    unk_0D = r->readBits(1) ? 1 : 0;
    unk_0E = r->readBits(1) ? 1 : 0;
    unk_0F = r->readBits(1) ? 1 : 0;
    unk_10 = r->readBits(1) ? 1 : 0;
    for (int i = 0; i < 3; i++) {
        unk_14[i] = r->readBits(2);
    }
    unk_20[0] = r->readBits(1) ? 1 : 0;
    unk_20[1] = r->readBits(1) ? 1 : 0;
    unk_20[2] = r->readBits(1) ? 1 : 0;
    unk_20[3] = r->readBits(1) ? 1 : 0;
    unk_20[4] = r->readBits(1) ? 1 : 0;
    unk_20[5] = r->readBits(1) ? 1 : 0;
    unk_28 = r->readBits(2);
    if (unk_28 == 3) {
        unk_28 = 0;
    }
    unk_2C = r->readBits(1) ? 1 : 0;
    func_0208a388(unk_2D, func_020aff40(r));
    unk_90 = r->readBits(1) ? 1 : 0;
    for (int i = 0; i < 8; i++) {
        func_0208a388(unk_38[i], func_020aff40(r));
    }
    unk_94 = r->readBits(7);
    for (int i = 0; i < 3; i++) {
        unk_98[i] = r->readBits(4);
    }
    unk_A4 = r->readBits(3);
}

// Writes a text: its length in 4 bits, then 10 characters, spaces after the text.
// REVISIT: the ROM calls it from vf4; without the pragma the compiler inlines it there.
#pragma auto_inline off
static void func_020afc2c(SaveWriter* w, const char* s) {
    s32 n = func_0208a390(s);
    w->writeByteBits(n, 4);
    for (u32 i = 0; i < n; i++) {
        w->writeByteBits(s[i], 8);
    }
    for (; n < 10; n++) {
        w->writeByteBits(' ', 8);
    }
}
#pragma auto_inline reset

void Unk_020b00a4::save(SaveWriter* w) {
    w->writeByteBits(unk_06, 1);
    s32 v = unk_08;
    if (v == -1) {
        v = 7;
    }
    w->writeByteBits(v, 3);
    w->writeByteBits(unk_0C, 1);
    w->writeByteBits(unk_0D, 1);
    w->writeByteBits(unk_0E, 1);
    w->writeByteBits(unk_0F, 1);
    w->writeByteBits(unk_10, 1);
    for (int i = 0; i < 3; i++) {
        w->writeByteBits(unk_14[i], 2);
    }
    w->writeByteBits(unk_20[0], 1);
    w->writeByteBits(unk_20[1], 1);
    w->writeByteBits(unk_20[2], 1);
    w->writeByteBits(unk_20[3], 1);
    w->writeByteBits(unk_20[4], 1);
    w->writeByteBits(unk_20[5], 1);
    w->writeByteBits(unk_28, 2);
    w->writeByteBits(unk_2C, 1);
    func_020afc2c(w, unk_2D);
    w->writeByteBits(unk_90, 1);
    for (int i = 0; i < 8; i++) {
        func_020afc2c(w, unk_38[i]);
    }
    w->writeByteBits(unk_94, 7);
    for (int i = 0; i < 3; i++) {
        w->writeByteBits(unk_98[i], 4);
    }
    w->writeByteBits(unk_A4, 3);
}

void func_020afa38(Unk_020b00a4* p, s32 v) {
    if (p->unk_08 != v) {
        p->dirty = 1;
        p->unk_08 = v;
    }
}

void func_020afa20(Unk_020b00a4* p, u8 v) {
    if (p->unk_0C != v) {
        p->dirty = 1;
        p->unk_0C = v;
    }
}

void func_020afa08(Unk_020b00a4* p, u8 v) {
    if (p->unk_0F != v) {
        p->dirty = 1;
        p->unk_0F = v;
    }
}

void func_020af9ec(Unk_020b00a4* p, u32 i, s32 v) {
    if (p->unk_14[i] != v) {
        p->dirty = 1;
        p->unk_14[i] = v;
    }
}

void func_020af9d4(Unk_020b00a4* p, u8 v) {
    if (p->unk_20[2] != v) {
        p->dirty = 1;
        p->unk_20[2] = v;
    }
}

void func_020af9bc(Unk_020b00a4* p, s32 v) {
    if (p->unk_28 != v) {
        p->dirty = 1;
        p->unk_28 = v;
    }
}

void func_020af9a4(Unk_020b00a4* p, u8 v) {
    if (p->unk_2C != v) {
        p->dirty = 1;
        p->unk_2C = v;
    }
}

void func_020af948(Unk_020b00a4* p, const char* s) {
    u32 n = func_0208a390(s);
    if (func_0208a368(p->unk_2D, s) != 0) {
        p->dirty = 1;
        if (n > 10) {
            n = 10;
        }
        memcpy(p->unk_2D, s, n);
        p->unk_2D[n] = 0;
    }
}

void func_020af8cc(Unk_020b00a4* p, u32 i, const char* s) {
    u32 n = func_0208a390(s);
    if (func_0208a368(p->unk_38[i], s) != 0) {
        p->dirty = 1;
        if (n > 10) {
            n = 10;
        }
        memcpy(p->unk_38[i], s, n);
        p->unk_38[i][n] = 0;
    }
}

void func_020af8b4(Unk_020b00a4* p, u8 v) {
    if (p->unk_90 != v) {
        p->dirty = 1;
        p->unk_90 = v;
    }
}

s32 func_020af8a8(Unk_020b00a4* p, u32 i) {
    return p->unk_98[i];
}

u32 func_020af890(Unk_020b00a4* p) {
    return p->unk_98[0] | (p->unk_98[1] << 8) | (p->unk_98[2] << 16);
}

void func_020af874(Unk_020b00a4* p, u32 i, s32 v) {
    if (p->unk_98[i] != v) {
        p->dirty = 1;
        p->unk_98[i] = v;
    }
}

u32 Unk_020b00a4::vf5() {
    return 22;
}

Unk_020af860::Unk_020af860() {
    unk_00 = -1;
}
