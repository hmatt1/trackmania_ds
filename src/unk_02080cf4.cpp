// 0x02080cf4..0x0208100c (.text), 0x020fc3e0 (.bss): one translation unit, Thumb.
//
// The pool of Unk_02080fc4's names (src/unk_020069b8.h): 0x4000 bytes made on first use, cut into blocks of 8-byte
// units, each with a header word (its size, the previous block's size, a flag for the last block and one for a block
// in use) and the name after it. func_02080e9c takes the first free block big enough (func_02080dd8 cuts it),
// func_02080cf4 gives it back and joins it with free neighbours. The object's functions come in the reverse of their
// order here.
#include <nitro.h>

#include "unk_020069b8.h"

// The header word: the size in 8-byte units, the previous block's size, the flags.
#define UNK_BLOCK_SIZE 0x00003fff
#define UNK_BLOCK_PREV 0x0fffc000
#define UNK_BLOCK_LAST 0x20000000
#define UNK_BLOCK_USED 0x40000000

char* data_020fc3e0;

static inline void Unk_02080fc4_init() {
    if (data_020fc3e0 == 0) {
        data_020fc3e0 = new char[0x4000];
        MI_CpuClear16(data_020fc3e0, 0x4000);
        // a block of one unit in use, then the rest free and last
        *(u32*)data_020fc3e0 = UNK_BLOCK_USED | 1;
        *(u32*)(data_020fc3e0 + 8) = UNK_BLOCK_LAST | (1 << 14) | 0x7ff;
    }
}

Unk_02080fc4::Unk_02080fc4() {
    unk_00 = 0;
    Unk_02080fc4_init();
}

Unk_02080fc4::Unk_02080fc4(const Unk_02080fc4& other) { func_02080e9c(data_020fc3e0 + other.unk_00 + 4); }

Unk_02080fc4::~Unk_02080fc4() { func_02080cf4(); }

Unk_02080fc4& Unk_02080fc4::operator=(const Unk_02080fc4& other) {
    if (&other == this) {
        return *this;
    }
    if (unk_00 != 0) {
        func_02080cf4();
    }
    func_02080e9c(data_020fc3e0 + other.unk_00 + 4);
    return *this;
}

Unk_02080fc4& Unk_02080fc4::func_02080f4c(const char* str) {
    if (unk_00 != 0) {
        func_02080cf4();
    }
    func_02080e9c(str);
    return *this;
}

void Unk_02080fc4::func_02080e9c(const char* str) {
    Unk_02080fc4_init();
    if (str[0] == 0) {
        unk_00 = 0;
        return;
    }
    u32 need = strlen(str) + 5;
    if (need & 7) {
        need += 8 - (need & 7);
    }
    u32* b = (u32*)data_020fc3e0;
    for (;;) {
        u32 w = *b;
        u32 sz = (w & UNK_BLOCK_SIZE) << 3;
        if (!(w & UNK_BLOCK_USED) && sz >= need) {
            func_02080dd8(b, str, need);
            return;
        }
        if (w & UNK_BLOCK_LAST) {
            return;
        }
        b = (u32*)((char*)b + sz);
    }
}

void Unk_02080fc4::func_02080dd8(u32* b, const char* str, u32 need) {
    u32 w = *b;
    BOOL last = (w & UNK_BLOCK_LAST) ? TRUE : FALSE;
    int len = strlen(str);
    u32 sz = (w & UNK_BLOCK_SIZE) << 3;
    u32 units = need >> 3;
    w &= UNK_BLOCK_PREV;
    *b = (units & UNK_BLOCK_SIZE) | UNK_BLOCK_USED | w;
    strcpy((char*)(b + 1), str);
    ((char*)(b + 1))[len] = 0;
    unk_00 = (char*)b - data_020fc3e0;
    if (need != sz) {
        u32 rest = sz - need;
        u32* n = (u32*)((char*)b + need);
        *n = ((rest >> 3) & UNK_BLOCK_SIZE) | ((units << 14) & UNK_BLOCK_PREV);
        if (last) {
            *n |= UNK_BLOCK_LAST;
        }
        if (!last) {
            u32* nn = (u32*)((char*)n + rest);
            *nn = (*nn & ~UNK_BLOCK_PREV) | (((rest >> 3) & UNK_BLOCK_SIZE) << 14);
        }
    } else if (last) {
        *b |= UNK_BLOCK_LAST;
    }
}

void Unk_02080fc4::func_02080cf4() {
    if (unk_00 != 0) {
        u32* b = (u32*)(data_020fc3e0 + unk_00);
        *b &= ~UNK_BLOCK_USED;
        u32 sz = (*b & UNK_BLOCK_SIZE) << 3;
        u32 nw = *(u32*)((char*)b + sz);
        if (!(nw & UNK_BLOCK_USED)) {
            sz += (nw & UNK_BLOCK_SIZE) << 3;
            *b = (*b & ~UNK_BLOCK_SIZE) | ((sz >> 3) & UNK_BLOCK_SIZE);
            if (nw & UNK_BLOCK_LAST) {
                *b |= UNK_BLOCK_LAST;
            }
        }
        u32 bw = *b;
        BOOL last = (bw & UNK_BLOCK_LAST) ? TRUE : FALSE;
        u32* p = (u32*)((char*)b - (((bw & UNK_BLOCK_PREV) >> 14) << 3));
        if ((char*)p != data_020fc3e0) {
            u32 pw = *p;
            if (!(pw & UNK_BLOCK_USED)) {
                sz += (pw & UNK_BLOCK_SIZE) << 3;
                *p = (pw & ~UNK_BLOCK_SIZE) | ((sz >> 3) & UNK_BLOCK_SIZE);
                if (last) {
                    *p |= UNK_BLOCK_LAST;
                }
                b = p;
            }
        }
        if (!last) {
            u32* n = (u32*)((char*)b + sz);
            *n = (*n & ~UNK_BLOCK_PREV) | (((sz >> 3) & UNK_BLOCK_SIZE) << 14);
        }
        unk_00 = 0;
    }
}
