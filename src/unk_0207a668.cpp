// 0x0207a668..0x0207a8c4: the pools of blocks of one size (ObjectPool, src/unk_020578d4.h). poolAlloc takes
// a block: when no block is free it allocates unk_00 blocks at once, the first time only (later ones, and blocks of
// another size, come from operator new and count in unk_24); poolFree gives one back (to the free list, or to
// operator delete for those not from the pool's first chunk); poolRelease frees the chunks once no block is used.
// The object has no data. Its functions come in the reverse of their order here.
#include <nitro.h>
#include <vector>

#include "unk_020578d4.h"

extern "C" {

// EVIDENCE: see the file's head: takes a block (the pools' classes' operator new, e.g. Visual3d's visual3dPool).
//   Was func_0207a784.
void* poolAlloc(ObjectPool* pool, u32 size, u32 b) {
    if (size != b) {
        void* r = operator new(size);
        pool->unk_24++;
        return r;
    }
    pool->unk_28 = b;
    pool->unk_20++;
    if (pool->unk_08.size() == 0) {
        if (pool->unk_20 != 1) {
            void* r = operator new(size);
            pool->unk_24++;
            pool->unk_20--;
            return r;
        }
        u8* chunk = new u8[pool->unk_00 * b];
        pool->unk_14.push_back(chunk);
        pool->unk_08.reserve(pool->unk_00 + pool->unk_08.size());
        int total = b * pool->unk_00;
        for (int off = 0; off < total; off += b) {
            pool->unk_08.push_back(chunk + off);
        }
    }
    void* r = pool->unk_08[pool->unk_08.size() - 1];
    pool->unk_08.pop_back();
    return r;
}

// EVIDENCE: gives a block back (the classes' operator delete). Was func_0207a6e4.
void poolFree(ObjectPool* pool, void* p, u32 size, u32 b) {
    if (p != 0) {
        BOOL out = FALSE;
        u8* base = (u8*)pool->unk_14[0];
        u8* end = base + pool->unk_28 * pool->unk_08.capacity();
        if ((u8*)p < base || (u8*)p >= end) {
            out = TRUE;
        }
        if (size != b || out) {
            operator delete(p);
            pool->unk_24--;
            return;
        }
        pool->unk_08.push_back(p);
        pool->unk_20--;
    }
}

// EVIDENCE: frees the chunks once no block is used; TrackObjectSetup's destructor calls it on the "gaTrigger"
//   pool. Was func_0207a668.
void poolRelease(ObjectPool* pool) {
    if (pool->unk_20 == 0) {
        for (std::vector<void*>::iterator p = pool->unk_14.begin(); p != pool->unk_14.end(); p++) {
            delete[] (u8*)*p;
        }
        std::vector<void*> a;
        std::swap(a, pool->unk_08);
        std::vector<void*> b;
        std::swap(b, pool->unk_14);
    }
}
}
