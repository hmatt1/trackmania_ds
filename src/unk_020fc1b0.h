// PolledTaskList (polledTaskList, made on first use): a list of up to 16 PolledTask objects, a fixed number of
// entries in arrays linked by index, like the file system's lists (src/unk_020f5720.h). pollAll (NitroMain
// calls it each frame) calls each one's poll and drops those that return non-zero; remove drops one.
// EVIDENCE: a list of PolledTask objects that NitroMain polls each frame (pollAll). Was Unk_020fc1b0; the global
//   polledTaskList was data_020fc1b0, PolledTaskSlots Unk_020fc1b0_Arr, PolledTaskIter Unk_020e0d5c.
// src/unk_0207bdbc.cpp has the functions.
#ifndef UNK_020FC1B0_H
#define UNK_020FC1B0_H

#include <nitro/types.h>

#include "unk_020ddbbc.h"
#include "unk_020f5720.h"

struct PolledTaskSlots {
    PolledTask** unk_00;
    s16* unk_04;  // the previous entry
    s16* unk_08;  // the next entry
};

// Its iterator (vtable 0x020e0d5c), the file system's template.
typedef Unk_02075508_Iter<PolledTask*, PolledTaskSlots> PolledTaskIter;

struct PolledTaskList {
    u32 unk_00;
    u32 unk_04;
    s16 unk_08;
    s16 unk_0A;
    s16 unk_0C;
    PolledTaskSlots unk_10;

    PolledTaskList();
    // EVIDENCE: erases every entry equal to p (Model's destructor passes itself). Was func_0207bdbc.
    void remove(PolledTask* p);
    // EVIDENCE: NitroMain calls it once per frame; poll on each entry, erasing those that return TRUE. Was
    //   func_0207beb0.
    void pollAll();

    PolledTaskIter erase(s16 i) {
        if (unk_0C == -1) {
            unk_0C = i;
            unk_10.unk_08[unk_0A] = unk_0C;
        }
        if (i == unk_0A && unk_04 > 1) {
            unk_0A = unk_10.unk_04[i];
        }
        s16 prev = unk_10.unk_04[i];
        s16 next = unk_10.unk_08[i];
        unk_10.unk_04[i] = -1;
        unk_10.unk_08[i] = -1;
        if (i == unk_08) {
            unk_08 = next;
            if (unk_08 == -1) {
                unk_08 = unk_0C;
            }
            if (unk_04 == 1) {
                unk_0A = unk_08;
            }
            unk_10.unk_04[unk_08] = -1;
        }
        if (prev != -1) {
            unk_10.unk_08[prev] = next;
        }
        if (next != -1) {
            unk_10.unk_04[next] = prev;
        }
        unk_04--;
        return PolledTaskIter(next, &unk_10);
    }
};

#endif
