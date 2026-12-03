// Unk_020ddbbc: a base with two pure slots (vtable 0x020ddbbc: both 0). Unk_020fc1b0 (src/unk_020fc1b0.h) holds
// such objects: each frame it calls vf1 and drops those that return non-zero.
#ifndef UNK_020DDBBC_H
#define UNK_020DDBBC_H

#include <nitro/types.h>

struct Unk_020ddbbc {
    virtual void vf0() = 0;
    virtual BOOL vf1() = 0;
    ~Unk_020ddbbc() {}
};

#endif
