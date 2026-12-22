// The game allocator's globals and C functions other units use (src/core/game_allocator.cpp).
#ifndef GAME_ALLOCATOR_H
#define GAME_ALLOCATOR_H

#include <nitro/types.h>
#include <nitro/os/common/arena.h>
#include <nitro/os/common/alloc.h>

extern "C" {
// the main arena's heap (initMainHeap); src/network/wireless_layer.cpp allocates from it
extern OSHeapHandle mainHeap;

// the heap's free bytes (GraphicsManager::getFreeMemory)
int heapFreeBytes(void);
// empty (GraphicsManager calls it with 1 and 0)
void func_02077290(int unused);
}

#endif
