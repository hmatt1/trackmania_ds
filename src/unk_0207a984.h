// Unk_0207a984: a thread (src/unk_0207a904.cpp, 0x0207a904..0x0207a998; vtable 0x020e0c80). Constructed with its
// priority; func_0207a928 creates the OSThread, which runs run() on the stack at unk_04 (0x1c00 bytes), and
// func_0207a918 wakes it.
#ifndef UNK_0207A984_H
#define UNK_0207A984_H

#include <nitro/types.h>

struct Unk_0207a984 {
    u8 unk_04[0x1c00];  // the stack
    u32 unk_1C04;       // the priority
    u8 unk_1C08[0xc0];  // the OSThread

    Unk_0207a984(u32 prio);
    virtual ~Unk_0207a984();
    virtual int run() = 0;  // the network object's (src/unk_0208a048.cpp) returns 0
    void func_0207a928();
    void func_0207a918();
};

#endif
