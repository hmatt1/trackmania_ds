// The object pools' C functions (src/graphics/object_pool.cpp): poolAlloc takes a block, poolFree gives one back,
// poolRelease deletes the chunks once no block is used. Light: ObjectPool is only named here (src/graphics/visual.h has it).
#ifndef OBJECT_POOL_H
#define OBJECT_POOL_H

#include <nitro/types.h>

struct ObjectPool;

extern "C" {
void* poolAlloc(ObjectPool* pool, u32 size, u32 blockSize);
void poolFree(ObjectPool* pool, void* block, u32 size, u32 blockSize);
void poolRelease(ObjectPool* pool);
}

#endif
