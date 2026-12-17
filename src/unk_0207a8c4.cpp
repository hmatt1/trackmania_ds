// 0x0207a8c4..0x0207a904: Mutex, a mutex (src/unk_0207a8fc.h). The object has no data. Its functions come in
// the reverse of their order here.
#include <nitro.h>

#include "unk_0207a8fc.h"

Mutex::Mutex() { initialized = 0; }

Mutex::~Mutex() {}

// REVISIT: the ROM tests initialized twice (cmp, bne; cmp, bne); a lock written once tests it once. The original probably
// called an inline init that tests it again; written out here.
void Mutex::lock() {
    if (initialized == 0) {
        if (initialized == 0) {
            OS_InitMutex((OSMutex*)unk_00);
            initialized = 1;
        }
    }
    OS_LockMutex((OSMutex*)unk_00);
}

void Mutex::unlock() {
    if (initialized != 0) {
        OS_UnlockMutex((OSMutex*)unk_00);
    }
}
