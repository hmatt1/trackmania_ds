// heapControl: the allocation unit's object (src/core/game_allocator.cpp has its functions and the EVIDENCE). The game
// modes call onModeEnter(mode) / onModeLeave around a mode and trimHeap when they leave. No instruction-mode
// pragmas: the including file chooses.
#ifndef UNK_020771D0_H
#define UNK_020771D0_H

#include <nitro/types.h>

// vtable 0x020e063c: four pure slots and the destructor (its copies 0x02077344, 0x02077350 come last in
// src/core/game_allocator.cpp's object).
// EVIDENCE: HeapControl's abstract base (vtable 0x020e063c): its four pure slots and the destructor. Was Unk_020e063c.
struct HeapControlBase {
    virtual void onModeEnter(int mode) = 0;
    virtual void onModeLeave() = 0;
    virtual void vf2() = 0;
    virtual void trimHeap() = 0;
    virtual ~HeapControlBase() {}
};

// vtable 0x020e061c.
// EVIDENCE: the allocation unit's object behind heapControl (vtable 0x020e061c): trimHeap trims dlmalloc's heap
//   (dlmalloc_trim(0)), the mode objects call it when they leave (onModeEnter(mode) / onModeLeave around it are empty
//   in this build). Medium: only trimHeap does something. Was Unk_020e061c.
//   Its partial views, replaced by it (V3): Was Unk_020e061c_I.
struct HeapControl : HeapControlBase {
    HeapControl();
    // EVIDENCE: the modes pass their number (InGameMode 2, FrontEndMode 1, GameMode 2's object 3); this build's
    //   function ignores it.
    // NOTE: empty stub in the ROM; named from its callers (the GameModes' enter).
    virtual void onModeEnter(int mode);
    // NOTE: empty stub in the ROM; named from its callers (the GameModes' leave).
    virtual void onModeLeave();
    virtual void vf2();
    virtual void trimHeap();
    virtual ~HeapControl() {}
};

// EVIDENCE: points to heapControlObject (its constructor sets it); the game modes, src/network/network_file_transfer.cpp and the
//   track editor call its slots through it. Defined in src/graphics/brightness_fade.cpp. Was data_020ffc48.
extern "C" HeapControl* heapControl;

#endif
