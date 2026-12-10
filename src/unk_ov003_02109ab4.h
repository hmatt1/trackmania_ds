// Unk_ov003_02109ab4: overlay 3's options menu (0xec bytes), one of the classes 0x02042b70 creates
// (src/unk_02042a10.cpp, its index 6), derived from Unk_ov003_0211113c (src/unk_ov003_0211fbb0.h). Its object
// (0x021097d4..0x02109ad4) is split in two files around vf3 (0x02109a40), still the ROM's code:
// src/unk_ov003_021097d4.cpp (the vtable, the inline copies, vf24, vf25, vf8, vf5) and src/unk_ov003_02109ab4.cpp
// (the constructor). vf3's draft is docs/drafts/unk_ov003_021097d4_vf3.cpp.txt. The class is read in ARM mode (its
// inline functions are ARM copies).
#ifndef UNK_OV003_02109AB4_H
#define UNK_OV003_02109AB4_H

#include <nitro/types.h>

#include "unk_0208a960.h"

#include <nitro/code32.h>
#include "unk_ov003_0211fbb0.h"

struct Unk_ov003_02109ab4 : Unk_ov003_0211113c {
    // REVISIT: Unk_ov003_0211113c's fields from 0x58 (the item vector at 0x64, the layout record at 0x7c, ...), not in
    // its header; the other classes derived from it pad the same way.
    u8 unk_58[0xe8 - 0x58];
    s32 unk_E8;  // the language when the language select (screen 7) was entered (-1 none)

    Unk_ov003_02109ab4();
    // REVISIT: inline for the order of its copies (D1, the inline virtual functions, D0 at the start of the object).
    virtual ~Unk_ov003_02109ab4() {}
    // REVISIT: vf5 is declared before vf3 so that it is the key function (the first non-inline virtual function
    // declared): the vtable and the inline copies are emitted with it, in src/unk_ov003_021097d4.cpp, vf3 not being
    // in C.
    virtual void vf5(int arg);
    virtual void vf3(int arg);
    virtual void vf8(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b);
    virtual const char* vf10() { return "FrontEnd/Screen/OptionsTopScreenBG"; }
    virtual const char* vf11() { return "FrontEnd/Screen/GenericSixButtonBottomBG"; }
    virtual BOOL vf24();
    virtual void vf25(Unk_ov003_0211113c_Items* items, Unk_ov003_0211113c_25* p);
};

#include <nitro/codereset.h>

#endif
