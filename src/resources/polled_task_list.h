// PolledTaskList (polledTaskList, made on first use): a list of up to 16 PolledTask objects, a fixed number of
// entries in arrays linked by index, like the file system's lists (src/io/file_system.h). pollAll (NitroMain
// calls it each frame) calls each one's poll and drops those that return non-zero; remove drops one.
// EVIDENCE: a list of PolledTask objects that NitroMain polls each frame (pollAll). Was Unk_020fc1b0; the global
//   polledTaskList was data_020fc1b0, PolledTaskSlots Unk_020fc1b0_Arr, PolledTaskIter Unk_020e0d5c.
// src/resources/polled_task_list.cpp has the functions.
#ifndef UNK_020FC1B0_H
#define UNK_020FC1B0_H

#include <nitro/types.h>

#include "polled_task.h"
#include "file_system.h"

struct PolledTaskSlots {
    PolledTask** entries;  // See src/io/file_system.h (FileLoadRequestSlots). Was unk_00.
    s16* prev;  // See src/io/file_system.h. Was unk_04.
    s16* next;  // See src/io/file_system.h. Was unk_08.
};

// Its iterator (vtable 0x020e0d5c), the file system's template.
typedef SlotListIter<PolledTask*, PolledTaskSlots> PolledTaskIter;

struct PolledTaskList {
    u32 capacity;  // See src/io/file_system.h (FileLoadRequestList). Was unk_00.
    u32 count;  // See src/io/file_system.h. Was unk_04.
    s16 head;  // See src/io/file_system.h. Was unk_08.
    s16 tail;  // See src/io/file_system.h. Was unk_0A.
    s16 freeSlot;  // See src/io/file_system.h. Was unk_0C.
    PolledTaskSlots slots;  // See src/io/file_system.h. Was unk_10.

    PolledTaskList();
    // EVIDENCE: erases every entry equal to p (Model's destructor passes itself). Was func_0207bdbc.
    void remove(PolledTask* task);
    // EVIDENCE: NitroMain calls it once per frame; poll on each entry, erasing those that return TRUE. Was
    //   func_0207beb0.
    void pollAll();

    PolledTaskIter erase(s16 slot) {
        if (freeSlot == -1) {
            freeSlot = slot;
            slots.next[tail] = freeSlot;
        }
        if (slot == tail && count > 1) {
            tail = slots.prev[slot];
        }
        s16 prev = slots.prev[slot];
        s16 next = slots.next[slot];
        slots.prev[slot] = -1;
        slots.next[slot] = -1;
        if (slot == head) {
            head = next;
            if (head == -1) {
                head = freeSlot;
            }
            if (count == 1) {
                tail = head;
            }
            slots.prev[head] = -1;
        }
        if (prev != -1) {
            slots.next[prev] = next;
        }
        if (next != -1) {
            slots.prev[next] = prev;
        }
        count--;
        return PolledTaskIter(next, &slots);
    }
};

// the one PolledTaskList (made on first use)
extern "C" {
extern PolledTaskList* polledTaskList;
}

#endif
