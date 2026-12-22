// PolledTask: a base with two pure slots (vtable 0x020ddbbc: both 0). PolledTaskList (src/resources/polled_task_list.h) holds
// such objects: each frame it calls poll and drops those that return non-zero.
// EVIDENCE: what PolledTaskList holds: polled each frame (NitroMain -> pollAll) until poll returns TRUE, then
//   dropped; FileResource derives from it and Model's destructor takes itself out (remove). Was Unk_020ddbbc.
// NOTE: nothing in the ROM adds to the list (no caller pushes an entry), so poll is never reached at run time.
#ifndef UNK_020DDBBC_H
#define UNK_020DDBBC_H

#include <nitro/types.h>

struct PolledTask {
    virtual void vf0() = 0;  // NOTE: no caller; every override is empty
    // EVIDENCE: pollAll calls it each frame and drops the object when it returns non-zero. Was vf1.
    virtual BOOL poll() = 0;
    ~PolledTask() {}
};

#endif
