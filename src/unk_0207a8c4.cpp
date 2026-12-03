// 0x0207a8c4..0x0207a904: Unk_0207a8fc, a mutex (src/unk_0207a8fc.h). The object has no data. Its functions come in
// the reverse of their order here.
#include <nitro.h>

#include "unk_0207a8fc.h"

Unk_0207a8fc::Unk_0207a8fc() { unk_18 = 0; }

Unk_0207a8fc::~Unk_0207a8fc() {}

// REVISIT: the ROM tests unk_18 twice (cmp, bne; cmp, bne); a lock written once tests it once. The original probably
// called an inline init that tests it again; written out here.
void Unk_0207a8fc::func_0207a8d8() {
    if (unk_18 == 0) {
        if (unk_18 == 0) {
            OS_InitMutex((OSMutex*)unk_00);
            unk_18 = 1;
        }
    }
    OS_LockMutex((OSMutex*)unk_00);
}

void Unk_0207a8fc::func_0207a8c4() {
    if (unk_18 != 0) {
        OS_UnlockMutex((OSMutex*)unk_00);
    }
}
