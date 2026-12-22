// 0x02080cf4..0x0208100c (.text), 0x020fc3e0 (.bss): one translation unit, Thumb.
//
// The pool of PooledString's names (src/resources/name_table.h): 0x4000 bytes made on first use, cut into blocks of 8-byte
// units, each with a header word (its size, the previous block's size, a flag for the last block and one for a block
// in use) and the name after it. PooledString::allocate takes the first free block big enough (PooledString::useBlock cuts it),
// PooledString::free gives it back and joins it with free neighbours. The object's functions come in the reverse of their
// order here.
#include <nitro.h>

#include "name_table.h"

// The header word: the size in 8-byte units, the previous block's size, the flags.
#define UNK_BLOCK_SIZE 0x00003fff
#define UNK_BLOCK_PREV 0x0fffc000
#define UNK_BLOCK_LAST 0x20000000
#define UNK_BLOCK_USED 0x40000000

char* stringPool;

// EVIDENCE: makes stringPool on first use (one used unit, the rest one free last block). Was Unk_02080fc4_init.
static inline void initStringPool() {
    if (stringPool == 0) {
        stringPool = new char[0x4000];
        MI_CpuClear16(stringPool, 0x4000);
        // a block of one unit in use, then the rest free and last
        *(u32*)stringPool = UNK_BLOCK_USED | 1;
        *(u32*)(stringPool + 8) = UNK_BLOCK_LAST | (1 << 14) | 0x7ff;
    }
}

PooledString::PooledString() {
    offset = 0;
    initStringPool();
}

PooledString::PooledString(const PooledString& other) { allocate(stringPool + other.offset + 4); }

PooledString::~PooledString() { free(); }

PooledString& PooledString::operator=(const PooledString& other) {
    if (&other == this) {
        return *this;
    }
    if (offset != 0) {
        free();
    }
    allocate(stringPool + other.offset + 4);
    return *this;
}

PooledString& PooledString::assign(const char* str) {
    if (offset != 0) {
        free();
    }
    allocate(str);
    return *this;
}

void PooledString::allocate(const char* str) {
    initStringPool();
    if (str[0] == 0) {
        offset = 0;
        return;
    }
    u32 need = strlen(str) + 5;
    if (need & 7) {
        need += 8 - (need & 7);
    }
    u32* block = (u32*)stringPool;
    for (;;) {
        u32 w = *block;
        u32 sz = (w & UNK_BLOCK_SIZE) << 3;
        if (!(w & UNK_BLOCK_USED) && sz >= need) {
            useBlock(block, str, need);
            return;
        }
        if (w & UNK_BLOCK_LAST) {
            return;
        }
        block = (u32*)((char*)block + sz);
    }
}

void PooledString::useBlock(u32* block, const char* str, u32 need) {
    u32 w = *block;
    BOOL last = (w & UNK_BLOCK_LAST) ? TRUE : FALSE;
    int len = strlen(str);
    u32 sz = (w & UNK_BLOCK_SIZE) << 3;
    u32 units = need >> 3;
    w &= UNK_BLOCK_PREV;
    *block = (units & UNK_BLOCK_SIZE) | UNK_BLOCK_USED | w;
    strcpy((char*)(block + 1), str);
    ((char*)(block + 1))[len] = 0;
    offset = (char*)block - stringPool;
    if (need != sz) {
        u32 rest = sz - need;
        u32* n = (u32*)((char*)block + need);
        *n = ((rest >> 3) & UNK_BLOCK_SIZE) | ((units << 14) & UNK_BLOCK_PREV);
        if (last) {
            *n |= UNK_BLOCK_LAST;
        }
        if (!last) {
            u32* nn = (u32*)((char*)n + rest);
            *nn = (*nn & ~UNK_BLOCK_PREV) | (((rest >> 3) & UNK_BLOCK_SIZE) << 14);
        }
    } else if (last) {
        *block |= UNK_BLOCK_LAST;
    }
}

void PooledString::free() {
    if (offset != 0) {
        u32* block = (u32*)(stringPool + offset);
        *block &= ~UNK_BLOCK_USED;
        u32 sz = (*block & UNK_BLOCK_SIZE) << 3;
        u32 nw = *(u32*)((char*)block + sz);
        if (!(nw & UNK_BLOCK_USED)) {
            sz += (nw & UNK_BLOCK_SIZE) << 3;
            *block = (*block & ~UNK_BLOCK_SIZE) | ((sz >> 3) & UNK_BLOCK_SIZE);
            if (nw & UNK_BLOCK_LAST) {
                *block |= UNK_BLOCK_LAST;
            }
        }
        u32 bw = *block;
        BOOL last = (bw & UNK_BLOCK_LAST) ? TRUE : FALSE;
        u32* prevBlock = (u32*)((char*)block - (((bw & UNK_BLOCK_PREV) >> 14) << 3));
        if ((char*)prevBlock != stringPool) {
            u32 pw = *prevBlock;
            if (!(pw & UNK_BLOCK_USED)) {
                sz += (pw & UNK_BLOCK_SIZE) << 3;
                *prevBlock = (pw & ~UNK_BLOCK_SIZE) | ((sz >> 3) & UNK_BLOCK_SIZE);
                if (last) {
                    *prevBlock |= UNK_BLOCK_LAST;
                }
                block = prevBlock;
            }
        }
        if (!last) {
            u32* n = (u32*)((char*)block + sz);
            *n = (*n & ~UNK_BLOCK_PREV) | (((sz >> 3) & UNK_BLOCK_SIZE) << 14);
        }
        offset = 0;
    }
}
