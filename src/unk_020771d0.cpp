// 0x020771d0..0x02077344 (.text), 0x020d3c34..0x020d3c68 (.init), 0x020db61c (.ctor), 0x020e061c..0x020e064c
// (.data), 0x020fc0bc..0x020fc0e0 (.bss): one translation unit, Thumb.
//
// The game's allocation: operator new and delete and the allocators the libraries call (game_malloc, game_realloc
// and game_free: the names are this project's, see windows/build_vendor_libs.py) on dlmalloc 2.8.3's heap
// (src/vendor/dlmalloc, its own object), which grows by func_02077218 (its MORECORE: a block taken from the main
// arena once), the main arena's heap (initMainHeap)
// and heapControlObject, an object whose four virtual functions do little. The object's functions come in the
// reverse of their order here.
#include <nitro.h>

// dlmalloc 2.8.3 with USE_DL_PREFIX (src/vendor/dlmalloc/tm_dlconf.h).
extern "C" {
void dlfree(void* p);
void* dlrealloc(void* p, size_t size);
void* dlmalloc(size_t size);
int dlmalloc_trim(size_t pad);
}

// vtable 0x020e063c: four pure slots and the destructor (its copies 0x02077344, 0x02077350 come last).
// EVIDENCE: HeapControl's abstract base (vtable 0x020e063c): its four pure slots and the destructor. Was Unk_020e063c.
struct HeapControlBase {
    virtual void onModeEnter() = 0;
    virtual void onModeLeave() = 0;
    virtual void vf2() = 0;
    virtual void trimHeap() = 0;
    virtual ~HeapControlBase() {}
};

// vtable 0x020e061c.
// EVIDENCE: the allocation unit's object behind heapControl (vtable 0x020e061c): trimHeap trims dlmalloc's heap (dlmalloc_trim(0)), the mode objects call it when they leave (onModeEnter(mode) / onModeLeave around it are empty in this build). Medium: only trimHeap does something. Was Unk_020e061c.
struct HeapControl : HeapControlBase {
    HeapControl();
    virtual void onModeEnter();
    virtual void onModeLeave();
    virtual void vf2();
    virtual void trimHeap();
    virtual ~HeapControl() {}
};

// EVIDENCE: points to heapControlObject (its constructor sets it); the game modes, src/unk_02095904.cpp and the
//   track editor call its slots through it. Defined in src/unk_02091904.cpp. Was data_020ffc48.
extern "C" HeapControl* heapControl;

// REVISIT: defined in this order only for the ROM's .bss order (0x020fc0bc..0x020fc0d0). The compiler gives each
// item a section of its own, and their order follows no simple rule of the definition order (the nitro.h inline's
// unused vblank_count$N, dropped by the link, takes part too): this is the one order of the 720 that gives the ROM's,
// found by compiling all of them. Whether any of them was static in the original is not known (mainHeap is
// used elsewhere).
extern "C" {
HeapControl heapControlObject;  // EVIDENCE: the one HeapControl, built by this unit's __sinit; heapControl points to it. Was data_020fc0cc.
// EVIDENCE: initMainHeap: the main arena's size (32-byte aligned hi - lo). Was data_020fc0c8.
u32 mainArenaSize;
// EVIDENCE: the block MORECORE (func_02077218) takes from the main arena's heap on its first call. Was data_020fc0c4.
u8* moreCoreBlock;
// EVIDENCE: the size of moreCoreBlock (the heap's largest free block less 0x800); heapFreeBytes subtracts dlmalloc's
//   in-use bytes from it. Was data_020fc0d0.
u32 moreCoreBlockSize;
// EVIDENCE: the bytes MORECORE (func_02077218) has handed out of moreCoreBlock; each call adds its size. Was
//   data_020fc0bc.
u32 moreCoreUsed;
OSHeapHandle mainHeap;  // EVIDENCE: the main arena's heap (initMainHeap); src/unk_0206472c.cpp allocates from it. Was data_020fc0c0.
}

inline HeapControl::HeapControl() {
    heapControl = this;
}

// EVIDENCE: OS_InitAlloc and OS_CreateHeap over the main arena (32-byte aligned), made the current heap; NitroMain
//   calls it at start. Was func_020772d8.
extern "C" void initMainHeap(void) {
    void* lo = (void*)(((u32)OS_GetArenaLo(OS_ARENA_MAIN) + 0x1f) & ~0x1f);
    void* hi = (void*)((u32)OS_GetArenaHi(OS_ARENA_MAIN) & ~0x1f);
    mainArenaSize = (u32)hi - (u32)lo;
    lo = OS_InitAlloc(OS_ARENA_MAIN, lo, hi, 1);
    OS_SetArenaLo(OS_ARENA_MAIN, lo);
    mainHeap = OS_CreateHeap(OS_ARENA_MAIN, lo, hi);
    if (mainHeap < 0) {
        OS_Terminate();
    }
    mainHeap = OS_SetCurrentHeap(OS_ARENA_MAIN, mainHeap);
}

// EVIDENCE: empty; each GameMode's enter calls it with its mode number + 1 (FrontEndMode 1, InGameMode 2,
//   Unk_0209d574 3; src/unk_02092e38.cpp, src/unk_02091efc.cpp, src/unk_0209d39c.cpp) when that unit's flag is
//   set. Named by its callers (medium). Was vf0.
void HeapControl::onModeEnter() {}

// EVIDENCE: empty; each GameMode's leave calls it last, after trimHeap (same units, same flags). Named by its
//   callers (medium). Was vf1.
void HeapControl::onModeLeave() {}

// NOTE: empty and never called through any view found.
void HeapControl::vf2() {}

// EVIDENCE: dlmalloc_trim(0); the modes' leave calls it after releasing their resources, src/unk_02095904.cpp and the
//   track editor (src/unk_020986dc.cpp: checkTrack, test drive start) call it too. Was vf3.
void HeapControl::trimHeap() {
    dlmalloc_trim(0);
}

// What dlmallinfo returns: dlmalloc's struct mallinfo (ten size_t; unk_1C is uordblks). Declared here as 0x28 bytes
// copied as 8-byte pairs, so 8-aligned, which is the copy the ROM has.
// EVIDENCE: dlmalloc's struct mallinfo (what dlmallinfo returns). Was Unk_0207d01c_Info.
struct MallInfo {
    u32 unk_00[7];
    u32 unk_1C;
    u64 unk_20;
};

extern "C" MallInfo dlmallinfo(void);

// EVIDENCE: moreCoreBlockSize (the block MORECORE took) less dlmallinfo's in-use bytes; GraphicsManager::getFreeMemory
//   returns it. Was func_02077294.
extern "C" int heapFreeBytes(void) {
    MallInfo info = dlmallinfo();
    return moreCoreBlockSize - info.unk_1C;
}

extern "C" void func_02077290(int unused) {}

void* operator new(size_t size) {
    return dlmalloc(size);
}

void operator delete(void* p) {
    dlfree(p);
}

void* operator new[](size_t size) {
    return dlmalloc(size);
}

void operator delete[](void* p) {
    dlfree(p);
}

// NOTE: dlmalloc's MORECORE (src/vendor/dlmalloc/tm_dlconf.h names it): kept as func_02077218, as the vendor file is
//   not edited.
extern "C" void* func_02077218(u32 size) {
    u32 off = moreCoreUsed;
    if (moreCoreBlock == 0) {
        moreCoreBlockSize = OS_GetMaxFreeSize(OS_ARENA_MAIN, mainHeap) - 0x800;
        moreCoreBlock = (u8*)OS_AllocFromHeap(OS_ARENA_MAIN, mainHeap, moreCoreBlockSize);
    }
    moreCoreUsed += size;
    return moreCoreBlock + off;
}

extern "C" void* game_malloc(u32 size) {
    return dlmalloc(size);
}

extern "C" void* game_realloc(void* ptr, u32 size) {
    return dlrealloc(ptr, size);
}

extern "C" void game_free(void* ptr) {
    dlfree(ptr);
}
