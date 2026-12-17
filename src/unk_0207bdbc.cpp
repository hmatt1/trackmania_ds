// 0x0207bdbc..0x0207c090 (.text), 0x020e0d54..0x020e0d68 (.data, the iterator's vtable), 0x020fc1b0 (.bss): one
// translation unit, Thumb. PolledTaskList (src/unk_020fc1b0.h). Its functions come in the reverse of their order here, then the copies
// of the iterator's functions.
#include <nitro.h>
#include <new>

#include "unk_020fc1b0.h"

// Made on first use by unk_02003000.cpp and unk_02054d08.cpp.
extern "C" {
PolledTaskList* polledTaskList;
}

// REVISIT: the fields set through a local pointer, as the file system's lists' constructors.
PolledTaskList::PolledTaskList() {
    PolledTaskList* l = this;
    l->unk_00 = 0;
    l->unk_04 = 0;
    l->unk_08 = 0;
    l->unk_0A = 0;
    l->unk_0C = 0;
    l->unk_10.unk_00 = 0;
    l->unk_10.unk_04 = 0;
    l->unk_10.unk_08 = 0;
    u32 m = 16;
    delete[] (u8*)unk_10.unk_00;
    delete[] unk_10.unk_04;
    delete[] unk_10.unk_08;
    unk_10.unk_00 = (PolledTask**)new u8[m * sizeof(PolledTask*)];
    unk_10.unk_04 = new s16[m];
    unk_10.unk_08 = new s16[m];
    for (u32 i = 0; i < m; i++) {
        unk_10.unk_08[i] = -1;
        unk_10.unk_04[i] = unk_10.unk_08[i];
    }
    unk_00 = m;
    unk_04 = 0;
    unk_08 = 0;
    unk_0C = unk_08;
    unk_0A = unk_0C;
}

void PolledTaskList::pollAll() {
    for (PolledTaskIter it(unk_08, &unk_10); it.unk_04 != unk_0C;) {
        if ((*it.get())->poll()) {
            it = erase(it.unk_04);
        } else {
            it.advance(0);
        }
    }
}

void PolledTaskList::remove(PolledTask* p) {
    for (PolledTaskIter it(unk_08, &unk_10); it.unk_04 != unk_0C;) {
        if (*it.get() == p) {
            it = erase(it.unk_04);
        } else {
            it.advance(0);
        }
    }
}
