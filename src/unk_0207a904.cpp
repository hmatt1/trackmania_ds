// 0x0207a904..0x0207a998 (.data 0x020e0c78..0x020e0c8c, its vtable): Unk_0207a984, a thread (src/unk_0207a984.h).
// Its functions come in the reverse of their order here.
#include <nitro.h>

#include "unk_0207a984.h"

Unk_0207a984::Unk_0207a984(u32 prio) { unk_1C04 = prio; }

Unk_0207a984::~Unk_0207a984() {}

static void func_0207a904(void* arg);

void Unk_0207a984::func_0207a928() {
    OS_CreateThread((OSThread*)unk_1C08, func_0207a904, this, (u32*)&unk_1C04, sizeof(unk_04), unk_1C04);
}

void Unk_0207a984::func_0207a918() { OS_WakeupThreadDirect((OSThread*)unk_1C08); }

static void func_0207a904(void* arg) {
    if (arg != 0) {
        ((Unk_0207a984*)arg)->run();
    }
}
