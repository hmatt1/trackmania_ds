// Unk_ov003_0210c434: overlay 3's data share confirmation (0x1f0 bytes), one of the classes 0x02042b70 creates
// (src/unk_02042a10.cpp, its index 0x49), derived from Unk_ov003_0211113c (src/unk_ov003_0211fbb0.h). Its object is
// 0x0210c258..0x0210c44c (src/unk_ov003_0210c258.cpp); the share host menu (src/unk_ov003_0210c0b0.cpp) calls
// func_ov003_0210c270 to give it the track to send. The class is read in ARM mode (its inline functions are ARM
// copies).
// Names are placeholders except where the code shows what a thing is.
#ifndef UNK_OV003_0210C434_H
#define UNK_OV003_0210C434_H

#include <nitro/types.h>

#include "unk_0208a960.h"

#include <nitro/code32.h>
#include "unk_ov003_0211fbb0.h"

struct Unk_ov003_0210c434 : Unk_ov003_0211113c {
    // REVISIT: Unk_ov003_0211113c's fields from 0x58, not in its header; the other classes derived from it pad the
    // same way.
    u8 unk_58[0xe8 - 0x58];
    s32 unk_E8;        // the record number of the track (its item's unk_10)
    s32 unk_EC;        // its item's unk_14
    char unk_F0[0x100];  // the track's name

    Unk_ov003_0210c434();
    virtual ~Unk_ov003_0210c434();
    virtual void vf8(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b);
    virtual const char* vf10() { return "FrontEnd/Screen/DataShareTopBG"; }
    virtual const char* vf11() { return "FrontEnd/Screen/GenericBlankTopBG"; }
    virtual BOOL vf23(int i);
    virtual void vf25(Unk_ov003_0211113c_Items* items, Unk_ov003_0211113c_25* p);

    void func_ov003_0210c270(s32 a, s32 b, const char* name);
};

#include <nitro/codereset.h>

#endif
