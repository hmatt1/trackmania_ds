// 0x0207a4c0..0x0207a668: the OBJ VRAM allocators (Unk_0207a648, src/unk_0207a648.h). func_0207a4f8 takes n
// 32-byte units (halved or quartered by data_027e08b0's mode for the engine) and returns the first one's index, or
// 0xffff; func_0207a4c0 gives a block back. The object has no data. Its functions come in the reverse of their
// order here.
#include <nitro.h>

#include "unk_0207a648.h"

extern u32 data_027e08b0[2];  // a mode per engine (1: half the units, 2: a quarter), set by the graphics manager

Unk_0207a648::Unk_0207a648() : unk_00(0), unk_04(0), unk_0C(0) {}

Unk_0207a648::~Unk_0207a648() {
    delete[] unk_00;
    unk_00 = 0;
}

void func_0207a600(Unk_0207a648* p, void* vram, u32 size, int engine) {
    if (size != 0) {
        p->unk_04 = size >> 5;
        p->unk_00 = new u16[p->unk_04];
        p->unk_0C = engine;
        if (p->unk_00 != 0) {
            u32 i;
            for (i = 0; i < p->unk_04; i++) {
                p->unk_00[i] = 0xf000;
            }
            p->unk_08 = p->unk_04;
        }
    }
}

void func_0207a5f0(Unk_0207a648* p) {
    delete[] p->unk_00;
    p->unk_00 = 0;
}

u16 func_0207a4f8(Unk_0207a648* p, u32 n) {
    u16* map = p->unk_00;
    if (map == 0 || n == 0) {
        return 0xffff;
    }
    u32 mode = data_027e08b0[p->unk_0C & 1];
    if (mode == 1 && n > 1) {
        n = (n >> 1) + (n & 1);
    } else if (mode == 2 && n > 2) {
        n = (n & 1) + ((n >> 2) + ((n >> 1) & 1));
    }
    for (u32 i = 0; i < p->unk_04; i++) {
        u16 v = map[i];
        if (v < 0xfff) {
            i = i + v - 1;
        } else {
            // REVISIT: the block's address through p->unk_00 (twice) where the test reads map: with &map[i] the
            // compiler shares the address with v's load and computes it before the v < 0xfff test, the ROM after.
            // Also j declared before r, and r++ before j++, for the ROM's registers. What the original wrote is not
            // known (an iterator over the units?).
            u16* q = &p->unk_00[i];
            if (v == 0xf000) {
                BOOL ok = TRUE;
                u32 j = 0;
                u16* r = &p->unk_00[i];
                for (; j < n; r++, j++) {
                    if (*r != 0xf000) {
                        ok = FALSE;
                    }
                }
                if (ok) {
                    *q = n;
                    for (u32 j = 1; j < n; j++) {
                        p->unk_00[i + j] = 0xfffe;
                    }
                    p->unk_08 -= n;
                    return i;
                }
            }
        }
    }
    return 0xffff;
}

void func_0207a4c0(Unk_0207a648* p, u32 i) {
    if (i != 0xffff) {
        u16 n = p->unk_00[i];
        for (int j = i; j < i + n; j++) {
            p->unk_00[j] = 0xf000;
        }
        p->unk_08 += n;
    }
}
