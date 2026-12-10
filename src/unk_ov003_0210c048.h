// Overlay 3's class Unk_ov003_0210c048 (vtable 0x02124100, 26 slots): a screen of texts that scroll up (the credits,
// src/unk_ov003_0210abf0.cpp, derive from it). Its own functions are the object at 0x0210afb4 (not decompiled yet);
// its inline destructor's and vf25's ARM copies are there, vf16's, vf23's and vf24's in the credits' object, which
// needs them first. Include it inside a code32 block (the inline functions are ARM code), after "unk_0208a960.h",
// as src/unk_ov003_0211fbb0.h.
// Names are placeholders except where the code shows what a thing is.
#ifndef UNK_OV003_0210C048_H
#define UNK_OV003_0210C048_H

#include <nitro/types.h>
#include <vector>

#include "unk_ov003_0211fbb0.h"

struct Unk_02047bfc;

// constructor 0x0210c048 (its argument is the index, as Unk_02042750's).
// REVISIT: the fields are what the credits' destructor and the class's functions (0x0210afb4..0x0210c084) show.
struct Unk_ov003_0210c048 : Unk_ov003_02112a20 {
    u8 unk_58;                                  // vf25 was called: the texts are made again (0x0210b300)
    fx32 unk_5C;                                // how far the texts have scrolled
    s32 unk_60;                                 // the graphics manager's mode before (vf3; -1 none)
    Unk_Ptr<Unk_0208e034> unk_64;               // the up and down arrows (vf8, when vf16 says so)
    Unk_Ptr<Unk_0208e034> unk_68;
    Unk_0203fb84_T<Unk_02047bfc> unk_6C;        // the backgrounds named by vf18, vf19 and vf20
    Unk_0203fb84_T<Unk_02047bfc> unk_70;
    Unk_0203fb84_T<Unk_02047bfc> unk_74;
    std::vector<Unk_0208e034_Link> unk_78;      // the texts vf15 makes
    Unk_Ptr<Unk_02090a08> unk_84;               // the texts' tree (0x0210b300)

    Unk_ov003_0210c048(u32 index);
    ~Unk_ov003_0210c048() {}
    virtual void vf3(int arg);
    virtual void vf5(int arg);
    virtual void vf7(int arg);
    virtual void vf8(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b);
    virtual void vf9();
    virtual void vf15(std::vector<Unk_0208e034_Link>* texts) = 0;  // makes the texts
    virtual BOOL vf16() { return FALSE; }                         // the arrows are shown
    virtual s32 vf17() = 0;                                       // the state to go back to
    virtual const char* vf18() = 0;                               // the backgrounds' names
    virtual const char* vf19() = 0;
    virtual const char* vf20() = 0;
    virtual const char* vf21() = 0;                               // the cells' name
    virtual const char* vf22() = 0;
    virtual void vf23() {}  // key 1000
    virtual void vf24() {}  // key 1001
    virtual void vf25() {}  // scrolled past the last text
};

#endif
