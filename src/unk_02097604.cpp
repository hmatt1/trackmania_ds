// 0x02097604..0x0209763c (.text): one translation unit, Thumb.
//
// func_02097604 sets the save screen (Unk_02097e6c, src/unk_0209763c.cpp, the object at index 0x55) to its job 5
// with a result, like func_0209763c there, and switches to it when asked.
// Names are placeholders except where the code shows what a thing is.
#include <nitro/types.h>

#include "unk_02042750.h"
#include "unk_02042aa4.h"

// ---- what the unit uses from elsewhere ----

// The save screen (src/unk_0209763c.cpp); only what this file sets.
struct Unk_02097e6c : Unk_02042750 {
    s32 unk_10;  // the object to switch to when done
    s32 unk_14;  // the job: 0..5
    s32 unk_18;  // 3: switch with func_020429e8, else func_020935ac(unk_18, unk_10, 1)
    s32 unk_1C;
    s32 unk_20;
    s32 unk_24;
    s32 unk_28;  // the job's result
};

// ---- the unit ----

extern "C" void func_02097604(s32 result, BOOL now, s32 next, s32 how) {
    Unk_02097e6c* p = (Unk_02097e6c*)data_020f3634->func_020429f4(0x55);
    p->unk_28 = result;
    p->unk_10 = next;
    p->unk_14 = 5;
    p->unk_18 = how;
    if (now) {
        data_020f3634->func_020429e8(0x55);
    }
}
