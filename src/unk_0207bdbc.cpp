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
    l->capacity = 0;
    l->count = 0;
    l->head = 0;
    l->tail = 0;
    l->freeSlot = 0;
    l->slots.entries = 0;
    l->slots.prev = 0;
    l->slots.next = 0;
    u32 m = 16;
    delete[] (u8*)slots.entries;
    delete[] slots.prev;
    delete[] slots.next;
    slots.entries = (PolledTask**)new u8[m * sizeof(PolledTask*)];
    slots.prev = new s16[m];
    slots.next = new s16[m];
    for (u32 i = 0; i < m; i++) {
        slots.next[i] = -1;
        slots.prev[i] = slots.next[i];
    }
    capacity = m;
    count = 0;
    head = 0;
    freeSlot = head;
    tail = freeSlot;
}

void PolledTaskList::pollAll() {
    for (PolledTaskIter it(head, &slots); it.index != freeSlot;) {
        if ((*it.get())->poll()) {
            it = erase(it.index);
        } else {
            it.advance(0);
        }
    }
}

void PolledTaskList::remove(PolledTask* task) {
    for (PolledTaskIter it(head, &slots); it.index != freeSlot;) {
        if (*it.get() == task) {
            it = erase(it.index);
        } else {
            it.advance(0);
        }
    }
}
