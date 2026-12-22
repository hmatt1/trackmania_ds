// 0x020d3f40..0x020d3f44 (.init), 0x020db640 (.ctor): one translation unit, ARM, with nothing left in .text,
// .data or .bss.
//
// Its static initializer is empty (`bx lr`). mwcc writes one like it for a global of a class whose constructor
// is inline and empty; the global itself (a 1-byte .bss item) is not in the ROM, as nothing refers to it.
// REVISIT: the global and its class are a stand-in for whatever the original file defined; its place in the link
// (after src/graphics/lamp_material.cpp, before src/graphics/visual2d_tile_map_context_affine.cpp) is from the .init/.ctor order only.
#include <nitro/types.h>
#include <nitro/code32.h>

struct EmptyInitStandin {
    EmptyInitStandin() {}
};

static EmptyInitStandin data_020d3f40_standin;
