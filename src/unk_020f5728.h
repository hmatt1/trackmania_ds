// data_020f5728: an object (0x40 bytes) made on first use by Unk_020f35e0 and the graphics manager; its functions
// (0x0205b1e0) are elsewhere.
#ifndef UNK_020F5728_H
#define UNK_020F5728_H

#include <nitro/types.h>

struct Unk_020f5728 {
    u8 unk_00[0x40];

    Unk_020f5728();
};

extern "C" Unk_020f5728* data_020f5728;

#endif
