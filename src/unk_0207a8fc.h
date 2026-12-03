// Unk_0207a8fc: a mutex (src/unk_0207a8c4.cpp, 0x0207a8c4..0x0207a904). The OSMutex is set up on the first lock
// (unk_18 tells whether it is); unlocking one that was never locked does nothing.
#ifndef UNK_0207A8FC_H
#define UNK_0207A8FC_H

#include <nitro/types.h>

struct Unk_0207a8fc {
    u32 unk_00[6];  // an OSMutex
    u8 unk_18;

    Unk_0207a8fc();
    ~Unk_0207a8fc();
    void func_0207a8d8();  // lock
    void func_0207a8c4();  // unlock
};

#endif
