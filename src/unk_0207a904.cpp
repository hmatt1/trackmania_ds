// 0x0207a904..0x0207a998 (.data 0x020e0c78..0x020e0c8c, its vtable): Thread, a thread (src/unk_0207a984.h).
// Its functions come in the reverse of their order here.
#include <nitro.h>

#include "unk_0207a984.h"

Thread::Thread(u32 prio) { priority = prio; }

Thread::~Thread() {}

static void threadEntry(void* thread);

void Thread::createThread() {
    OS_CreateThread((OSThread*)unk_1C08, threadEntry, this, (u32*)&priority, sizeof(unk_04), priority);
}

void Thread::wakeThread() { OS_WakeupThreadDirect((OSThread*)unk_1C08); }

// EVIDENCE: the OSThread's entry function (createThread passes it with this): calls run(). Was func_0207a904.
static void threadEntry(void* thread) {
    if (thread != 0) {
        ((Thread*)thread)->run();
    }
}
