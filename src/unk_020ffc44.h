// data_020ffc44: an object the state classes pass to func_02091a18/func_02091a58/func_02091a74 (in another object);
// only its byte at 0x1d is read here.
#ifndef UNK_020FFC44_H
#define UNK_020FFC44_H

#include <nitro/types.h>

struct Unk_020ffc44 {
    u8 unk_00[0x1d];
    u8 unk_1D;
};

extern Unk_020ffc44* data_020ffc44;

#endif
