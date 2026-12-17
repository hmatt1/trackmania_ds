// 0x0207a668..0x0207a8c4: the pools of blocks of one size (ObjectPool, src/unk_020578d4.h). poolAlloc takes
// a block: when no block is free it allocates chunkBlocks blocks at once, the first time only (later ones, and blocks of
// another size, come from operator new and count in heapBlocks); poolFree gives one back (to the free list, or to
// operator delete for those not from the pool's first chunk); poolRelease frees the chunks once no block is used.
// The object has no data. Its functions come in the reverse of their order here.
#include <nitro.h>
#include <vector>

#include "unk_020578d4.h"

extern "C" {

// EVIDENCE: see the file's head: takes a block (the pools' classes' operator new, e.g. Visual3d's visual3dPool).
//   Was func_0207a784.
void* poolAlloc(ObjectPool* pool, u32 size, u32 blockSize) {
    if (size != blockSize) {
        void* block = operator new(size);
        pool->heapBlocks++;
        return block;
    }
    pool->blockSize = blockSize;
    pool->usedBlocks++;
    if (pool->freeBlocks.size() == 0) {
        if (pool->usedBlocks != 1) {
            void* block = operator new(size);
            pool->heapBlocks++;
            pool->usedBlocks--;
            return block;
        }
        u8* chunk = new u8[pool->chunkBlocks * blockSize];
        pool->chunks.push_back(chunk);
        pool->freeBlocks.reserve(pool->chunkBlocks + pool->freeBlocks.size());
        int total = blockSize * pool->chunkBlocks;
        for (int off = 0; off < total; off += blockSize) {
            pool->freeBlocks.push_back(chunk + off);
        }
    }
    void* block = pool->freeBlocks[pool->freeBlocks.size() - 1];
    pool->freeBlocks.pop_back();
    return block;
}

// EVIDENCE: gives a block back (the classes' operator delete). Was func_0207a6e4.
void poolFree(ObjectPool* pool, void* block, u32 size, u32 blockSize) {
    if (block != 0) {
        BOOL out = FALSE;
        u8* base = (u8*)pool->chunks[0];
        u8* end = base + pool->blockSize * pool->freeBlocks.capacity();
        if ((u8*)block < base || (u8*)block >= end) {
            out = TRUE;
        }
        if (size != blockSize || out) {
            operator delete(block);
            pool->heapBlocks--;
            return;
        }
        pool->freeBlocks.push_back(block);
        pool->usedBlocks--;
    }
}

// EVIDENCE: frees the chunks once no block is used; TrackObjectSetup's destructor calls it on the "gaTrigger"
//   pool. Was func_0207a668.
void poolRelease(ObjectPool* pool) {
    if (pool->usedBlocks == 0) {
        for (std::vector<void*>::iterator p = pool->chunks.begin(); p != pool->chunks.end(); p++) {
            delete[] (u8*)*p;
        }
        std::vector<void*> emptyFree;
        std::swap(emptyFree, pool->freeBlocks);
        std::vector<void*> emptyChunks;
        std::swap(emptyChunks, pool->chunks);
    }
}
}
