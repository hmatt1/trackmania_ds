// Thread: a thread (src/core/thread.cpp, 0x0207a904..0x0207a998; vtable 0x020e0c80). Constructed with its
// priority; createThread creates the OSThread, which runs run() on the stack at unk_04 (0x1c00 bytes), and
// wakeThread wakes it.
#ifndef UNK_0207A984_H
#define UNK_0207A984_H

#include <nitro/types.h>

// EVIDENCE: an OSThread with its own stack: OS_CreateThread with the entry threadEntry (which calls run()), then
//   OS_WakeupThreadDirect; FileSystem's loader thread and the network object derive from it. Was Unk_0207a984.
struct Thread {
    u8 stack[0x1c00];  // the thread's stack (0x1c00 bytes, the stackSize passed to OS_CreateThread). Was unk_04.
    u32 priority;       // EVIDENCE: the constructor's argument, OS_CreateThread's priority (its address the stack top). Was unk_1C04.
    u8 osThread[0xc0];  // the OSThread, cast and passed to OS_CreateThread and OS_WakeupThreadDirect. Was unk_1C08.

    Thread(u32 prio);
    virtual ~Thread();
    virtual int run() = 0;  // the network object's (src/network/wifi_backend_stub.cpp) returns 0
    void createThread();  // EVIDENCE: OS_CreateThread(osThread, threadEntry, this, ...). Was func_0207a928.
    void wakeThread();  // EVIDENCE: OS_WakeupThreadDirect(osThread). Was func_0207a918.
};

#endif
