// Mutex: a mutex (src/unk_0207a8c4.cpp, 0x0207a8c4..0x0207a904). The OSMutex is set up on the first lock
// (initialized tells whether it is); unlocking one that was never locked does nothing.
#ifndef UNK_0207A8FC_H
#define UNK_0207A8FC_H

#include <nitro/types.h>

// EVIDENCE: an OSMutex (OS_InitMutex on the first lock, OS_LockMutex, OS_UnlockMutex) and nothing else; FileSystem's
//   queue lock (FileSystemLock locks it for a scope). Was Unk_0207a8fc.
struct Mutex {
    u32 unk_00[6];  // an OSMutex
    u8 initialized;  // EVIDENCE: set once OS_InitMutex ran (lock); unlock does nothing while clear. Was unk_18.

    Mutex();
    ~Mutex();
    void lock();  // EVIDENCE: OS_InitMutex (once), then OS_LockMutex. Was func_0207a8d8.
    void unlock();  // EVIDENCE: OS_UnlockMutex when initialized. Was func_0207a8c4.
};

#endif
