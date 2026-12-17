// 0x02081fd0..0x020850e0 (.text, ARM), ITCM 0x01ffd97c..0x01ffe64c, .init 0x020d3e54, .data 0x020e0e84,
// .bss 0x020fc41c..0x020fcc60, DTCM 0x027e0284..0x027e0310 and 0x027e08a8..0x027e08d0: the pool
// "dsVisual2dSpriteContextFast" (data_020fc428) and its class Unk_02084368, what Unk_02070894::getUnk0C makes for a
// layer element of type 2 (docs/2026-12-05_object_02081fd0_notes.md).
// Linked. 50 of its 51 functions are C that matches; func_02081ff4 is an `asm` stand-in
// (src/asm/unk_02081fd0/, made by windows/asm_func.py), 5 rows off as C; its C draft is under NONMATCHING
// (`python windows/match.py compile src/unk_02081fd0.cpp build/match/nm -DNONMATCHING`).
#include <nitro.h>
#include <string.h>

#include <vector>
#include <list>

#include "unk_020065f0.h"
#include "unk_020069b8.h"

#include <nitro/code32.h>

// REVISIT: the light Unk_02084368 of unk_02046e5c.h and this file's whole class are two declarations of one class;
// the guard hides the light one here. The class belongs in a header of its own.
#define UNK_02084368_FULL
#include "unk_02046e5c.h"
#include "unk_0204c114_impl.h"
#include "unk_020dd5b8.h"

extern "C" {
extern Unk_020dd464* data_027e04a0;
extern u32 data_027e089c;
extern u32 data_027e08a0;
}

// The tables' objects, as far as this file reads them (their classes are in src/unk_02079684.cpp,
// src/unk_02079b60.cpp, src/unk_02079e90.cpp and src/unk_0207a1a4.cpp).
struct NNSG2dCellData;
struct NNSG2dCellDataWithBR;
struct NNSG2dCellVramTransferData {
    u32 srcDataOffset;
    u32 szByte;
};
struct NNSG2dVramTransferData {
    u32 szByteMax;
    NNSG2dCellVramTransferData* pCellTransferDataArray;
};
struct NNSG2dCellDataBank {
    u16 numCells;
    u16 cellBankAttr;
    NNSG2dCellDataWithBR* pCellDataArrayHead;
    u32 mappingMode;
    NNSG2dVramTransferData* pVramTransferData;
};
static inline const NNSG2dCellVramTransferData* NNSi_G2dGetCellVramTransferData(const NNSG2dCellDataBank* pCellBank,
                                                                                u16 cellIdx) {
    const NNSG2dVramTransferData* pTransferData = pCellBank->pVramTransferData;
    return &pTransferData->pCellTransferDataArray[cellIdx];
}
struct NNSG2dCharacterData {
    u8 unk_00[0x14];
    u8* pRawData;
};
extern "C" const NNSG2dCellData* NNS_G2dGetCellDataByIdx(const NNSG2dCellDataBank* pCellData, u16 idx);

// REVISIT: local views of the cells and char objects (classes of src/unk_02079b60.cpp and src/unk_02079e90.cpp);
// they should come from those files' headers.
struct Unk_02084368_Cells {
    u8 unk_00[0x14];
    u32 unk_14;
    NNSG2dCellDataBank* unk_18;
};
struct Unk_02084368_Char {
    u8 unk_00[0x14];
    NNSG2dCharacterData* unk_14;
};
struct NNSG2dPaletteData {
    u32 fmt;
    BOOL bExtendedPlt;
    u32 szByte;
    u8* pRawData;
};
struct Unk_02084368_Pal {
    u8 unk_00[0x14];
    NNSG2dPaletteData* unk_14;
};
// NitroSystem G2D's animations (nnsys/g2d/fmt/g2d_Anim_data.h, g2d_Animation.h, g2d_CellAnimation.h), the parts
// used here.
struct NNSG2dAnimSequence {
    u16 numFrames;
};
struct NNSG2dAnimBankData {
    u16 numSequences;
};
struct NNSG2dAnimController {
    u8 unk_00[0x1c];
    const NNSG2dAnimSequence* pAnimSequence;
    u8 unk_20[0x10];
};
struct NNSG2dCellAnimation {
    NNSG2dAnimController animCtrl;
    const NNSG2dCellData* pCurrentCell;
    const NNSG2dCellDataBank* pCellDataBank;
    u32 cellTransferStateHandle;
    u8 srtCtrl[0x1c];
};
extern "C" {
const NNSG2dAnimSequence* NNS_G2dGetAnimSequenceByIdx(const NNSG2dAnimBankData* pAnimBank, u16 idx);
void* NNS_G2dGetAnimCtrlCurrentElement(NNSG2dAnimController* pAnimCtrl);
void NNS_G2dInitCellAnimation(NNSG2dCellAnimation* pCellAnim, const NNSG2dAnimSequence* pAnimSeq,
                              const NNSG2dCellDataBank* pCellDataBank);
void NNS_G2dTickCellAnimation(NNSG2dCellAnimation* pCellAnim, fx32 frames);
void NNS_G2dSetCellAnimationCurrentFrame(NNSG2dCellAnimation* pCellAnim, u16 frameIndex);
}
static inline BOOL NNS_G2dCellDataBankHasVramTransferData(const NNSG2dCellDataBank* pCellBank) {
    return (BOOL)(pCellBank->pVramTransferData != NULL);
}
struct Unk_02084368_Anim {
    u8 unk_00[0x14];
    NNSG2dAnimBankData* unk_14;
};

// NitroSystem G2D's cell data (nnsys/g2d/fmt/g2d_Cell_data.h; that include path is not in the build), the parts
// used here.
struct NNSG2dCellData {
    u16 numOAMAttrs;
    u16 cellAttr;
    void* pOamAttrArray;
};
struct NNSG2dCellBoundingRectS16 {
    s16 maxX;
    s16 maxY;
    s16 minX;
    s16 minY;
};
struct NNSG2dCellDataWithBR {
    NNSG2dCellData cellData;
    NNSG2dCellBoundingRectS16 boundingRect;
};
static inline BOOL NNS_G2dCellHasBR(const NNSG2dCellData* pCell) { return (BOOL)((pCell->cellAttr >> 11) & 0x1); }

struct Unk_02084368 : Unk_020dd5b8 {
    typedef Unk_0204ce98_T<Unk_020f3610> Obj;

    Unk_0204cc20_T<Unk_020f56c8> unk_04;  // "animation"
    Unk_0204cc20_T<Unk_020f56c4> unk_08;  // "cells"
    Unk_0204cc20_T<Unk_020f56c0> unk_0C;  // "char"
    Unk_0204cc20_T<Unk_020f56dc> unk_10;  // "palette"
    Obj* unk_14;
    Unk_02084368_Cells* unk_18;
    Unk_02084368_Char* unk_1C;
    Obj* unk_20;
    Unk_0207a648* unk_24;
    Unk_0207841c* unk_28;
    NNSG2dCellAnimation* unk_2C;
    s32 unk_30;
    s32 unk_34;
    u32 unk_38;
    u16 unk_3C;
    u16 unk_3E;
    u16 unk_40;
    u16 unk_42;
    u16 unk_44;
    u16 unk_46;
    u8 unk_48;
    u8 unk_49 : 8;
    u8 unk_4A : 8;
    u8 unk_4B_0 : 1;
    Unk_02070894* unk_4C;

    Unk_02084368(void* a, void* b);
    virtual ~Unk_02084368();
    void func_01ffd97c();
    void func_01ffdab4();
    void func_020824a4();
    NNSG2dCellDataWithBR* func_02081fd0();
    void func_02081ff4(u8** a, u32* b);
    void func_02082070(const fx32* b, u16* c, u8* d);
    BOOL func_02082eec(const NNSG2dCellData* cell);
    void func_02083018();
    void func_020830b8(u32 n);
    void func_02083178();
    void func_02083734();
    void func_02083930();
    void func_02083b2c();
    void func_02083d10(const char* s);

    static void operator delete(void* p, size_t size) { func_0207a6e4(&data_020fc428, p, size, size); }
};

Unk_020fbef4 data_020fc428(0x118, "dsVisual2dSpriteContextFast");

struct Unk_027e08b8_E {
    void* unk_00;
    void* unk_04;
    u32 unk_08;
    // A user default constructor (no copy constructor): the ROM's vector copies fill with fill_n (trivial copy) and
    // move element by element with a null-checked placement new.
    Unk_027e08b8_E() {}
};

extern "C" {
extern u32 data_027e0284;
extern u32 data_027e0288;
extern s16 data_027e028c[16];
extern s16 data_027e02ac[16];
extern u32 data_027e08a8;
extern u32 data_027e08ac;
extern u32 data_027e08b0[2];
}

#include <nitro/dtcm_begin.h>
// REVISIT: the order of these definitions is a searched one. Items of one size come out in an order that depends on
// the order and number of the definitions (and on where the first `defer_codegen off` flush falls), not simply the
// source's: with the vector last, .dtcm is 0x027e0284, 0x027e0288, the two tables, and .dtcm.bss is 0x027e08a8,
// 0x027e08ac, 0x027e08b0, the vector and then its destructor record, as in the ROM. What the original's order was is
// not known; check it again when the asm stand-ins go.
u32 data_027e0288 = (u32)-1;
u32 data_027e0284 = (u32)-1;
s16 data_027e028c[16] = {8, 16, 32, 64, 16, 32, 32, 64, 8, 8, 16, 32, 0, 0, 0, 0};
s16 data_027e02ac[16] = {8, 16, 32, 64, 8, 8, 16, 32, 16, 32, 32, 64, 0, 0, 0, 0};
u32 data_027e08ac;
u32 data_027e08b0[2];
u32 data_027e08a8;
std::vector<Unk_027e08b8_E> data_027e08b8;
#include <nitro/dtcm_end.h>

static void func_01ffe5a4(void* arg);

// REVISIT: an inline only so that the frame count's stack slot comes after the declared locals' (a value an inline
// returns is slotted after them), as in the ROM's 0x020824a4; what the original called here is not known.
static inline u16 func_numFrames(const NNSG2dCellAnimation* a) { return a->animCtrl.pAnimSequence->numFrames; }

static inline void func_push(void* src, void* dst, u32 size) {
    Unk_027e08b8_E e;
    e.unk_04 = dst;
    e.unk_00 = src;
    e.unk_08 = size;
    data_027e08b8.push_back(e);
}

// The OBJ VRAM address of a tile offset, main or sub screen (func_020824a4's DMA destination).
// REVISIT: a searched shape. The ROM selects the base into the register the sum ends in and loads the offset into
// another; that comes only from an inline function that adds the base to its offset parameter in place. Written in
// the call (`unk_38 + (unk_48 != 0 ? ... : ...)`), through a local, or with `return (void*)(offset + base)` the two
// registers are swapped or the base goes to r5. What the original called here is not known.
static inline void* func_objVramAddr(u8 sub, u32 offset) {
    offset += sub != 0 ? HW_DB_OBJ_VRAM : HW_OBJ_VRAM;
    return (void*)offset;
}

GXOamAttr data_020fc460[128] ATTRIBUTE_ALIGN(32);
GXOamAttr data_020fc860[128] ATTRIBUTE_ALIGN(32);

// The .text functions. func_02081ff4 is an `asm` stand-in (see below), and an asm function is written to the object
// at once while C functions wait for the end of the file and come out in reverse order. So the file starts with the
// two lowest functions in the ROM's order, with `#pragma defer_codegen off` before the stand-in (it writes
// func_02081fd0 first); everything after is highest address first, and func_020824a4 and func_02082070 end the
// .text part. When func_02081ff4 matches, it and func_02081fd0 go there too (after func_02082070) and the pragmas go.
// Under NONMATCHING the pragmas are left out and the C draft is compiled:
// `python windows/match.py compile src/unk_02081fd0.cpp build/match/nm -DNONMATCHING`.
NNSG2dCellDataWithBR* Unk_02084368::func_02081fd0() {
    if (unk_18 == 0) {
        return 0;
    }
    return &unk_18->unk_18->pCellDataArrayHead[unk_4C->unk_46];
}

#ifndef NONMATCHING
#pragma defer_codegen off
#endif

// REVISIT: asm stand-in (src/asm/unk_02081fd0/func_02081ff4.inc, the ROM's instructions). The C draft is 5 rows off:
// the ROM has the transfer array in r3 and the entry in r2, the draft the other way round. Stepping the entry in
// place (`t = array; t += (u16)i;`) with the sum written data pointer first gives the ROM's two registers and other
// ones for the offset, the data pointer and the size, 5 rows again (docs/2026-12-05_object_02081fd0_notes.md, "Fifth
// run", lists what was tried). Also tried without effect (2026-12-16, ~210 variants, all 5 rows): a one-field struct
// around the entry, the data pointer, the offset, the size, both outputs, or entry and data; the two early returns as
// `||`, a nested `if` or two; `const u32*` to the entry's size and offset fields (6 read orders x 2 sum orders);
// `const u32&` locals for offset and size, `u8* const&` for the data; inline getters for the transfer data, the
// array, the data pointer, the offset and the size (x 5 entry forms x 2 sum orders). Round 3 (2026-12-16, ~12,000
// more in stand-alone reproductions and multi-variant unit compiles, all in the two known colourings): boxes on the
// index, bank and transfer data; each use of bank/i read straight from the members; index types; the entry named,
// unnamed, stepped, through a reference, a copy, `const u32*`, offset and size through different expression forms;
// member accessors on the bank (`at`, `ptr`, `arr`, `off`/`sz`); the char data through a local; all load and store
// orders; folded second adds in the sum; return values; the call's result used or sunk; goto/flag/loop wrappers;
// output structs and split store helpers; whole-body helpers in every parameter order.
#ifdef NONMATCHING
void Unk_02084368::func_02081ff4(u8** a, u32* b) {
    s32 i = unk_4C->unk_46;
    if (i == -1) {
        return;
    }
    if (unk_18 == 0) {
        return;
    }
    NNSG2dCellDataBank* bank = unk_18->unk_18;
    NNS_G2dGetCellDataByIdx(bank, i);
    const NNSG2dCellVramTransferData* t = NNSi_G2dGetCellVramTransferData(bank, i);
    u32 offset = t->srcDataOffset;
    u8* data = unk_1C->unk_14->pRawData;
    u32 size = t->szByte;
    *a = (u8*)(offset + (u32)data);
    *b = size;
}
#else
asm void Unk_02084368::func_02081ff4(u8** a, u32* b) {
#include "asm/unk_02081fd0/func_02081ff4.inc"
}
#endif

#ifndef NONMATCHING
#pragma defer_codegen reset
#endif

extern "C" void func_02084470(void** a, void** b, u32* c) {
    if (!data_027e08b8.empty()) {
        Unk_027e08b8_E& e = data_027e08b8[0];
        *a = e.unk_00;
        *b = e.unk_04;
        *c = e.unk_08;
    } else {
        *c = 0;
        *b = (void*)*c;
        *a = *b;
    }
}

Unk_02084368::Unk_02084368(void* a, void* b)
    : unk_14(0), unk_18(0), unk_1C(0), unk_20(0), unk_2C(0), unk_30(-1), unk_34(-1), unk_38(-1), unk_3C(0xffff),
      unk_3E(0xffff), unk_40(0xffff), unk_42(0xffff), unk_44(0xffff), unk_46(0), unk_49(0xff), unk_4A(0xff), unk_4B_0(0),
      unk_4C((Unk_02070894*)b) {
    func_02083b2c();
    func_02083930();
    func_02083734();
    if (unk_4C->unk_4E_6) {
        func_02083178();
    }
    if (unk_4C->unk_4E_0 && unk_18 != 0) {
        unk_4C->unk_40 = unk_18->unk_18->numCells;
    }
}

Unk_02084368::~Unk_02084368() {
    ::operator delete(unk_2C);
    func_02083018();
    if (unk_4B_0 && unk_48 != 0 && data_027e089c == 1) {
        data_027e089c = 0;
    } else if (unk_4B_0 && data_027e08a0 == 1) {
        data_027e08a0 = 0;
    }
}

// REVISIT: the ROM's function only walks the four flags and calls func_020444e4 for the first one set; the result
// is unused. The OS_Printf lines (format guessed, nothing in the ROM shows it) stand for debug output the FINALROM
// build strips: without such code-free statements the function is inlined into its four callers.
void Unk_02084368::func_02083d10(const char* s) {
    Unk_02070894* o = unk_4C;
    if (o == 0) {
        return;
    }
    if (o->unk_4E_0) {
        const char* name = o->unk_14.func_020444e4();
        OS_Printf("%s %s\n", s, name);
        return;
    }
    if (o->unk_4E_2) {
        const char* name = o->unk_1C.func_020444e4();
        OS_Printf("%s %s\n", s, name);
        return;
    }
    if (o->unk_4E_3) {
        const char* name = o->unk_20.func_020444e4();
        OS_Printf("%s %s\n", s, name);
        return;
    }
    if (o->unk_4E_1) {
        const char* name = o->unk_18.func_020444e4();
        OS_Printf("%s %s\n", s, name);
    }
}

void Unk_02084368::func_02083b2c() {
    Unk_02070894* o = unk_4C;
    if (!o->unk_4E_1) {
        func_02083d10("palette");
        return;
    }
    unk_10 = Unk_0204c114_T<Unk_020f56dc>::Single::getInstance()->func_0204c114(o->unk_18, 0);
    if (unk_10.p != 0) {
        unk_20 = unk_10.p;
        return;
    }
    func_02083d10("palette");
}

void Unk_02084368::func_02083930() {
    Unk_02070894* o = unk_4C;
    if (!o->unk_4E_2) {
        func_02083d10("char");
        return;
    }
    unk_0C = Unk_0204c114_T<Unk_020f56c0>::Single::getInstance()->func_0204c114(o->unk_1C, 0);
    if (unk_0C.p == 0 || !(unk_0C.p.ptr != 0 && unk_0C.p.ptr->unk_08)) {
        func_02083d10("char");
        return;
    }
    unk_1C = (Unk_02084368_Char*)(Obj*)unk_0C.p;
}

void Unk_02084368::func_02083734() {
    Unk_02070894* o = unk_4C;
    if (!o->unk_4E_0) {
        func_02083d10("cells");
        return;
    }
    unk_08 = Unk_0204c114_T<Unk_020f56c4>::Single::getInstance()->func_0204c114(o->unk_14, 0);
    if (unk_08.p == 0 || !(unk_08.p.ptr != 0 && unk_08.p.ptr->unk_08)) {
        func_02083d10("cells");
        return;
    }
    unk_18 = (Unk_02084368_Cells*)(Obj*)unk_08.p;
}

void Unk_02084368::func_02083178() {
    Unk_02070894* o = unk_4C;
    if (!o->unk_4E_3) {
        func_02083d10("animation");
        return;
    }
    unk_04 = Unk_0204c114_T<Unk_020f56c8>::Single::getInstance()->func_0204c114(o->unk_20, 0);
    if (unk_04.p != 0) {
        unk_14 = unk_04.p;
        return;
    }
    func_02083d10("animation");
}

void Unk_02084368::func_020830b8(u32 n) {
    if (unk_1C == 0) {
        return;
    }
    if (unk_18 == 0) {
        return;
    }
    // REVISIT: code-free statements so the function is not inlined into func_020824a4 and func_01ffdab4 (the ROM
    // calls it), as in func_02083018; what the source had here is unknown.
    SDK_ASSERT(unk_4C);
    SDK_ASSERT(unk_4C);
    SDK_ASSERT(unk_4C);
    SDK_ASSERT(unk_4C);
    SDK_ASSERT(unk_4C);
    SDK_ASSERT(unk_4C);
    unk_48 = unk_4C->unk_4C;
    unk_24 = data_027e04a0->func_0204abd0(unk_48);
    unk_28 = data_027e04a0->func_0204abe0(unk_48);
    if (n == 0) {
        n = unk_18->unk_14;
    }
    u16 i = func_0207a4f8(unk_24, n);
    if (i == 0xffff) {
        return;
    }
    unk_38 = i * (32 << data_027e08b0[unk_48]);
    unk_46 = n;
}

void Unk_02084368::func_02083018() {
    if (unk_1C == 0) {
        return;
    }
    if (unk_18 == 0) {
        return;
    }
    // REVISIT: six code-free statements so the function is not inlined into the destructor and func_02082eec (the
    // ROM calls it); what the source had here (asserts, debug output) is unknown, and so is the least count needed.
    SDK_ASSERT(unk_4C);
    SDK_ASSERT(unk_4C);
    SDK_ASSERT(unk_4C);
    SDK_ASSERT(unk_4C);
    SDK_ASSERT(unk_4C);
    SDK_ASSERT(unk_4C);
    unk_4C->unk_38 = 0;
    unk_4C->unk_3C = 0;
    if (unk_38 != (u32)-1 && unk_38 != 0xffff) {
        func_0207a4c0(unk_24, (u16)(unk_38 >> (data_027e08b0[unk_48] + 5)));
    }
    unk_46 = 0;
    unk_38 = -1;
    unk_40 = 0xffff;
    unk_42 = 0xffff;
    unk_44 = 0xffff;
}

BOOL Unk_02084368::func_02082eec(const NNSG2dCellData* cell) {
    if (!NNS_G2dCellHasBR(cell)) {
        return FALSE;
    }
    Unk_02070894* o;
    const NNSG2dCellBoundingRectS16* br;
    s32 x;
    const fx32* scale;
    s32 y;
    fx32 sx;
    BOOL out;
    s32 t;
    s32 t2;
    fx32 sy;
    s16 x0;
    s16 x1;
    s16 y0;
    s16 y1;
    o = unk_4C;
    br = &((const NNSG2dCellDataWithBR*)cell)->boundingRect;
    x = o->unk_2C >> FX32_SHIFT;
    y = o->unk_30 >> FX32_SHIFT;
    scale = &o->unk_24;
    sx = scale[0];
    sy = scale[1];
    if (!(o->unk_4B & 1)) {
        x1 = br->maxX;
        x0 = br->minX;
    } else {
        x0 = -br->maxX;
        x1 = -br->minX;
    }
    if (!(o->unk_4B & 2)) {
        y1 = br->maxY;
        y0 = br->minY;
    } else {
        y0 = -br->maxY;
        y1 = -br->minY;
    }
    out = FALSE;
    if (x + ((x0 * sx) >> FX32_SHIFT) >= 256) {
        out = TRUE;
    } else {
        t = (x1 * sx) >> FX32_SHIFT;
        if (t + x < 0) {
            out = TRUE;
        } else if (y + ((y0 * sy) >> FX32_SHIFT) >= 192) {
            out = TRUE;
        } else {
            t2 = (y1 * sy) >> FX32_SHIFT;
            if (t2 + y < 0) {
                out = TRUE;
            }
        }
    }
    if (out) {
        if (unk_38 != (u32)-1) {
            func_02083018();
        }
        return TRUE;
    }
    return FALSE;
}

void Unk_02084368::func_020824a4() {
    const u16* oam;
    BOOL flag;
    const u16* el;
    s32 flip;
    u32 aff;
    u32 tileBase;
    s32 prio;
    const NNSG2dCellData* cell;
    s16 sy;
    NNSG2dCellDataBank* bank;
    s16 y;
    s16 sx;
    s16 x;
    s16 bw;
    s16 yy;
    u32 k;
    Unk_02070894* o;
    s16 bh;
    u16 prioBits;
    GXOamAttr* buf;
    u16 n;
    s32 fh;
    s32 fv;
    NNSG2dAnimBankData* anims;
    u32 pal;
    u16 chr;
    const s32* pos;
    const u16* q;
    s32 j;
    u16 a0;
    u16 a1;
    s16 by;
    s32 idx;
    s32 bwd;
    s16 bx;
    s32 bht;
    s32 seq = unk_4C->unk_42;
    if (seq == -1) {
        return;
    }
    if (unk_18 == 0) {
        return;
    }
    if (unk_14 == 0) {
        return;
    }
    anims = ((Unk_02084368_Anim*)unk_14)->unk_14;
    if (unk_4C->unk_4E_7) {
        if (unk_2C->pCurrentCell != 0) {
            NNS_G2dSetCellAnimationCurrentFrame(unk_2C, 0);
        }
        unk_4C->unk_4E_7 = 0;
    }
    if (seq != unk_42) {
        if (seq > anims->numSequences || seq < 0) {
            Unk_02070894* o = unk_4C;
            o->unk_4E_6 = 1;
            o->unk_42 = 0xffff;
            unk_42 = 0xffff;
            if (unk_38 != (u32)-1) {
                func_02083018();
            }
        } else {
            NNSG2dCellDataBank* bank1 = unk_18->unk_18;
            if (unk_2C == 0) {
                unk_2C = new NNSG2dCellAnimation;
            }
            NNS_G2dInitCellAnimation(unk_2C, NNS_G2dGetAnimSequenceByIdx(anims, seq), bank1);
            if (func_02082eec(unk_2C->pCurrentCell) == TRUE) {
                return;
            }
            if (unk_4C->unk_46 != -1) {
                func_02083018();
                unk_4C->unk_46 = 0xffff;
                unk_40 = 0xffff;
            }
            if (unk_38 == (u32)-1) {
                func_020830b8(0);
            }
            s32 maxW = 0;
            s32 maxH = 0;
            u16 nf = func_numFrames(unk_2C);
            const fx32* scale = &unk_4C->unk_24;
            for (s32 f = 0; f < nf; f++) {
                NNS_G2dSetCellAnimationCurrentFrame(unk_2C, f);
                const NNSG2dCellDataWithBR* cb = (const NNSG2dCellDataWithBR*)unk_2C->pCurrentCell;
                s32 w = scale[0] * (cb->boundingRect.maxX - cb->boundingRect.minX);
                s32 h = scale[1] * (cb->boundingRect.maxY - cb->boundingRect.minY);
                if (w > maxW) {
                    maxW = w;
                }
                if (h > maxH) {
                    maxH = h;
                }
                u32* loaded = unk_48 != 0 ? &data_027e089c : &data_027e08a0;
                if (*loaded == 0) {
                    *loaded = 1;
                    unk_4B_0 = 1;
                    func_02078244(unk_28, 1);
                    MIi_CpuCopy16(((Unk_02084368_Pal*)unk_20)->unk_14->pRawData, unk_28->unk_108, 512);
                    break;
                }
            }
            NNS_G2dSetCellAnimationCurrentFrame(unk_2C, 0);
            unk_42 = seq;
        }
    }
    if (func_02082eec(unk_2C->pCurrentCell) == TRUE) {
        func_02083018();
        unk_42 = 0xffff;
        return;
    }
    bank = unk_18->unk_18;
    if (NNS_G2dCellDataBankHasVramTransferData(bank)) {
        el = (const u16*)NNS_G2dGetAnimCtrlCurrentElement(&unk_2C->animCtrl);
        if (*el != unk_44) {
            const NNSG2dCellVramTransferData* t = NNSi_G2dGetCellVramTransferData(bank, *el);
            void* srcp = (void*)((u32)unk_1C->unk_14->pRawData + t->srcDataOffset);
            func_push(srcp, func_objVramAddr(unk_48, unk_38), t->szByte);
            unk_44 = *el;
            if (unk_42 != -1) {
                const NNSG2dCellDataWithBR* cb = (const NNSG2dCellDataWithBR*)unk_2C->pCurrentCell;
                Unk_02070894* o2 = unk_4C;
                const fx32* scale = &o2->unk_24;
                s32 w = scale[0] * (cb->boundingRect.maxX - cb->boundingRect.minX);
                s32 h = scale[1] * (cb->boundingRect.maxY - cb->boundingRect.minY);
                o2->unk_38 = w;
                unk_4C->unk_3C = h;
            }
        }
    }

    flag = TRUE;
    if (!unk_4C->unk_4E_5 && !unk_4C->unk_4E_4) {
        flag = FALSE;
    }
    pos = &unk_4C->unk_2C;
    flip = unk_4C->unk_4B;
    if (unk_48 != 0) {
        buf = data_020fc460;
    } else {
        buf = data_020fc860;
    }
    k = unk_48 != 0 ? data_027e0284 : data_027e0288;
    aff = (unk_48 != 0 ? data_027e08a8 : data_027e08ac) & 31;
    if (unk_48 != 0) {
        data_027e0284++;
    } else {
        data_027e0288++;
    }
    unk_3E = 1;
    unk_3C = k;
    unk_49 = unk_4C->unk_4D;
    if (k < 128) {
    prio = (unk_4C->unk_4A >> 6) & 3;
    cell = unk_2C->pCurrentCell;
    tileBase = unk_38 >> (data_027e08b0[unk_48] + 5);
    oam = (const u16*)cell->pOamAttrArray;
    sy = pos[1] >> FX32_SHIFT;
    n = cell->numOAMAttrs;
    bw = 0;
    sx = pos[0] >> FX32_SHIFT;
    bh = 0;
    prioBits = prio << 10;
    if (flip != 0) {
        s16 minY;
        s16 minX;
        s16 maxY;
        s16 maxX;
        minY = 255;
        minX = 255;
        maxY = -255;
        maxX = -255;
        q = oam;
        for (j = 0; j < n; j++, q += 3) {
            a0 = q[0];
            a1 = q[1];
            by = a0 & 0xff;
            bx = a1 & 0x1ff;
            if (by & 0x80) {
                by |= 0xff00;
            }
            if (bx & 0x100) {
                bx |= 0xfe00;
            }
            idx = (a1 >> 14) | ((a0 & 0xc000) >> 12);
            bwd = data_027e028c[idx];
            bht = data_027e02ac[idx];
            if (bx < minX) {
                minX = bx;
            }
            if (bx + bwd > maxX) {
                maxX = bx + bwd;
            }
            if (by < minY) {
                minY = by;
            }
            if (by + bht > maxY) {
                maxY = by + bht;
            }
        }
        bw = maxX - minX;
        bh = maxY - minY;
    }
    fh = flip & 1;
    fv = flip & 2;
    while (n != 0 && k < 127) {
        pal = ((unk_4C->unk_4D + (oam[2] >> 12)) << 12) & 0xf000;
        chr = (oam[2] & 0x3ff) >> data_027e08b0[unk_48];
        y = oam[0] & 0xff;
        x = oam[1] & 0x1ff;
        if (y & 0x80) {
            y |= 0xff00;
        }
        if (x & 0x100) {
            x |= 0xfe00;
        }
        if (!flag) {
            if (fh) {
                x = bw - x - data_027e028c[(oam[1] >> 14) | ((oam[0] & 0xc000) >> 12)];
            }
            if (fv) {
                y = bh - y - data_027e02ac[(oam[1] >> 14) | ((oam[0] & 0xc000) >> 12)];
            }
        }
        yy = sy + y;
        if (yy > 192 || yy + data_027e02ac[(oam[1] >> 14) | ((oam[0] & 0xc000) >> 12)] < 0) {
            y = -(sy - 192);
        }
        buf[k].attr0 = (oam[0] & 0xfe00) | ((sy + y) & 0xff);
        buf[k].attr1 = (oam[1] & 0xfe00) | ((sx + x) & 0x1ff);
        buf[k].attr2 = pal | prioBits | ((tileBase + chr) & 0x3ff);
        if (flag) {
            buf[k].attr0 |= 0x300;
            buf[k].attr1 |= (aff & 31) << 9;
        } else {
            if (fh) {
                buf[k].attr1 ^= 0x1000;
            }
            if (fv) {
                buf[k].attr1 ^= 0x2000;
            }
        }
        n--;
        if (n != 0) {
            if (unk_48 != 0) {
                data_027e0284 = data_027e0284 + 1;
            } else {
                data_027e0288 = data_027e0288 + 1;
            }
            k++;
            oam += 3;
            unk_3E++;
        }
    }
    if (flag) {
    // REVISIT: searched shape (af declared first, the element through a local, the sine stored before the cosine is
    // read); it gives the ROM's registers in the tail, in func_020824a4 too.
    MtxFx22 mtx;
    GXOamAffine* af;
    Unk_02070894* o3 = unk_4C;
    const fx32* scale = &o3->unk_24;
    u16 rot = o3->unk_34;
    GXOamAttr* base = unk_48 != 0 ? data_020fc460 : data_020fc860;
    fx16 sinv = FX_SinIdx(rot);
    mtx._01 = sinv;
    fx16 cosv = FX_CosIdx(rot);
    mtx._00 = cosv;
    mtx._10 = -sinv;
    mtx._11 = cosv;
    af = (GXOamAffine*)&base[aff * 4];
    fx32 iy = scale[1] == 0 ? 0 : FX_Div(FX32_ONE, scale[1]);
    fx32 ix = scale[0] == 0 ? 0 : FX_Div(FX32_ONE, scale[0]);
    MTX_ScaleApply22(&mtx, &mtx, ix, iy);
    G2_SetOBJAffine(af, &mtx);
    if (unk_48 != 0) {
        data_027e08a8++;
    } else {
        data_027e08ac++;
    }
    }
    }
    NNS_G2dTickCellAnimation(unk_2C, FX32_ONE);
}

void Unk_02084368::func_02082070(const fx32* b, u16* c, u8* d) {
    s32 i = unk_4C->unk_46;
    if (i == -1) {
        return;
    }
    if (unk_18 == 0) {
        return;
    }
    NNSG2dCellDataBank* bank = unk_18->unk_18;
    NNS_G2dGetCellDataByIdx(bank, i);
    const NNSG2dCellVramTransferData* t = NNSi_G2dGetCellVramTransferData(bank, i);
    u8* src = (u8*)(t->srcDataOffset + (u32)unk_1C->unk_14->pRawData);
    MIi_CpuCopy16(((Unk_02084368_Pal*)unk_20)->unk_14->pRawData + 2, (void*)0x05000402, 0x1fe);
    BOOL flag = TRUE;
    Unk_02070894* o = unk_4C;
    if (!o->unk_4E_5 && !o->unk_4E_4) {
        flag = FALSE;
    }
    u8 flip = o->unk_4B;
    const NNSG2dCellData* cell = &unk_18->unk_18->pCellDataArrayHead[i].cellData;
    const u16* oam;
    u16 n;
    n = cell->numOAMAttrs;
    oam = (const u16*)cell->pOamAttrArray;
    while (n != 0) {
        s32 w;
        s32 h;
        s16 y;
        s16 x;
        s32 idx;
        idx = (oam[1] >> 14) | ((oam[0] & 0xc000) >> 12);
        y = (oam[0] & 0x1ff) - 256;
        w = data_027e028c[idx];
        h = data_027e02ac[idx];
        x = oam[1] & 0x1ff;
        if (y & 0x100) {
            y |= 0xfe00;
        }
        if (x & 0x100) {
            x |= 0xfe00;
        }
        s32 col;
        s32 m;
        s16 ty;
        u8* tile;
        s32 px;
        s32 py;
        s32 pal = oam[2] >> 12;
        if (!flag) {
            if (flip & 1) {
                x = -(x + w);
            }
            if (flip & 2) {
                y = -(y + h);
            }
        }
        s16 tx = x / 8;
        ty = y / 8;
        s32 bx = b[0] >> FX32_SHIFT;
        s32 by = b[1] >> FX32_SHIFT;
        tx += bx / 8;
        ty += 32;
        ty += by / 8;
        for (s32 j = 0; j < h / 8; j++) {
            for (col = 0; col < w / 8; col++) {
                px = col + tx;
                if (px >= 0 && j + ty >= 0 && px < 64 && j + ty < 64) {
                    py = ty + j;
                    s32 base = 0;
                    if (px > 31 && py > 31) {
                        base = 0xc00;
                    } else if (px > 31) {
                        base = 0x400;
                    } else if (py > 31) {
                        base = 0x800;
                    }
                    m = base + px % 32 + (py % 32) * 32;
                    tile = (u8*)((u32)src + j * (w / 8) * 32);
                    tile += col * 32;
                    DC_FlushRange(tile, 32);
                    MI_DmaCopy16Async(3, tile, d + m * 32, 32, func_01ffe5a4, 0);
                    c[m] = pal << 12;
                }
            }
        }
        n--;
        if (n != 0) {
            oam += 3;
            src += (w / 8) * ((h / 8) * 32);
        }
    }
}

// ---- ITCM ----
extern "C" {
void func_01ffe5a8(void);
void func_01ffe380(int a);
void func_01ffd97c(Unk_02084368* p);
}

#include <nitro/itcm_begin.h>

void func_01ffe5a8(void) {
    if (data_027e0288 == (u32)-1) {
        data_027e08b8.reserve(192);
        MI_DmaFill32(3, data_020fc860, 192, sizeof(data_020fc860));
        MI_DmaFill32(3, data_020fc460, 192, sizeof(data_020fc460));
    }
    data_027e0288 = 0;
    data_027e0284 = 0;
    data_027e08ac = 0;
    data_027e08a8 = 0;
}

static void func_01ffe5a4(void* arg) {}

void func_01ffe380(int a) {
    DC_FlushRange(data_020fc860, sizeof(data_020fc860));
    DC_FlushRange(data_020fc460, sizeof(data_020fc460));
    if (data_027e0288 > 127) {
        data_027e0288 = 127;
    }
    if (data_027e0284 > 127) {
        data_027e0284 = 127;
    }
    if (data_027e08ac != 0) {
        u32 n = data_027e0288;
        u32 m = (data_027e08ac & 31) << 2;
        if (n <= m) {
            n = m;
        }
        MI_DmaFill32(3, &data_020fc860[n], 192, (128 - n) * sizeof(GXOamAttr));
    } else {
        MI_DmaFill32(3, &data_020fc860[data_027e0288], 192, (128 - data_027e0288) * sizeof(GXOamAttr));
    }
    if (data_027e08a8 != 0) {
        u32 n = data_027e0284;
        u32 m = (data_027e08a8 & 31) << 2;
        if (n <= m) {
            n = m;
        }
        MI_DmaFill32(3, &data_020fc460[n], 192, (128 - n) * sizeof(GXOamAttr));
    } else {
        MI_DmaFill32(3, &data_020fc460[data_027e0284], 192, (128 - data_027e0284) * sizeof(GXOamAttr));
    }
    int line = GX_GetVCount();
    if (a != 0 && line > 0 && line < 192) {
        OS_WaitVBlankIntr();
    }
    GX_LoadOAM(data_020fc860, 0, sizeof(data_020fc860));
    GXS_LoadOAM(data_020fc460, 0, sizeof(data_020fc460));
    u32 n = data_027e08b8.size();
    for (u32 i = 0; i < n; i++) {
        Unk_027e08b8_E& e = data_027e08b8[i];
        DC_FlushRange(e.unk_00, e.unk_08);
        MI_DmaCopy16Async(3, e.unk_00, e.unk_04, e.unk_08, func_01ffe5a4, 0);
    }
    line = GX_GetVCount();
    data_027e08b8.clear();
}

void Unk_02084368::func_01ffdab4() {
    u32 offset;
    s16 y;
    s32 i;
    s16 x;
    NNSG2dCellDataBank* bank2;
    NNSG2dCellDataBank* bank;
    u32 size;
    NNSG2dCharacterData* chr;
    const s32* pos;
    const u16* oam;
    GXOamAttr* buf;
    u32 k;
    const NNSG2dCellData* cell;
    s32 prio;
    u16 n;
    const u16* q;
    s32 fh;
    s32 fv;
    const NNSG2dCellVramTransferData* t;
    u32 nTiles;
    const NNSG2dCellDataWithBR* cb;
    u32* loaded;
    Unk_02070894* o2;
    const fx32* scale1;
    s32 w;
    s32 h;
    s16 yy;
    u16 a0;
    u16 a1;
    s16 by;
    s32 idx;
    s32 bwd;
    s16 bx;
    s32 bht;
    BOOL flag;
    s32 flip;
    u32 aff;
    u32 tileBase;
    s16 sy;
    s16 sx;
    s32 j;
    s16 bw;
    s16 bh;
    u16 prioBits;
    u32 pal;
    u16 chr2;
    s16 minY;
    s16 maxY;
    s16 maxX;
    s16 minX;
    i = unk_4C->unk_46;
    if (i == -1) {
        return;
    }
    if (unk_18 == 0) {
        return;
    }
    bank = unk_18->unk_18;
    if (func_02082eec(NNS_G2dGetCellDataByIdx(bank, i)) == TRUE) {
        return;
    }
    if (i != unk_40) {
        if (i > bank->numCells || i < 0) {
            if (unk_38 != (u32)-1) {
                func_02083018();
            }
            Unk_02070894* o1 = unk_4C;
            o1->unk_4E_6 = 0;
            o1->unk_46 = 0xffff;
            unk_40 = 0xffff;
        } else {
            bank2 = unk_18->unk_18;
            chr = unk_1C->unk_14;
            if (unk_4C->unk_42 != 0xffff) {
                func_02083018();
                unk_4C->unk_42 = 0xffff;
                unk_42 = 0xffff;
            }
            // REVISIT: the index through a local assigned twice gives the ROM's registers (array r1, index r2); written
            // in the subscript they are swapped. What the source had is not known.
            u32 kk = i;
            kk = (u16)kk;
            t = &bank2->pVramTransferData->pCellTransferDataArray[kk];
            size = t->szByte;
            nTiles = size >> 5;
            offset = t->srcDataOffset;
            if (nTiles != unk_46) {
                func_02083018();
            }
            if (unk_38 == (u32)-1) {
                func_020830b8(nTiles);
            }
            if (unk_38 == (u32)-1) {
                return;
            }
            func_push((void*)(offset + (u32)chr->pRawData), (void*)((unk_48 << 21) + 0x6400000 + unk_38), size);
            cb = &bank2->pCellDataArrayHead[i];
            loaded = unk_48 != 0 ? &data_027e089c : &data_027e08a0;
            if (*loaded == 0) {
                *loaded = 1;
                unk_4B_0 = 1;
                func_02078244(unk_28, 1);
                MIi_CpuCopy16(((Unk_02084368_Pal*)unk_20)->unk_14->pRawData, unk_28->unk_108, 512);
            }
            o2 = unk_4C;
            scale1 = &o2->unk_24;
            w = scale1[0] * (cb->boundingRect.maxX - cb->boundingRect.minX);
            h = scale1[1] * (cb->boundingRect.maxY - cb->boundingRect.minY);
            o2->unk_38 = w;
            unk_4C->unk_3C = h;
            unk_40 = i;
        }
    }
    flag = TRUE;
    if (!unk_4C->unk_4E_5 && !unk_4C->unk_4E_4) {
        flag = FALSE;
    }
    pos = &unk_4C->unk_2C;
    flip = unk_4C->unk_4B;
    if (unk_48 != 0) {
        buf = data_020fc460;
    } else {
        buf = data_020fc860;
    }
    k = unk_48 != 0 ? data_027e0284 : data_027e0288;
    aff = (unk_48 != 0 ? data_027e08a8 : data_027e08ac) & 31;
    if (unk_48 != 0) {
        data_027e0284++;
    } else {
        data_027e0288++;
    }
    unk_3E = 1;
    unk_3C = k;
    if (k >= 128) {
        return;
    }
    // REVISIT: the pointer assigned twice gives the ROM's registers (unk_40 r6, the array r7); `&array[unk_40]` in one
    // expression swaps them.
    cb = unk_18->unk_18->pCellDataArrayHead;
    cb += unk_40;
    cell = &cb->cellData;
    oam = (const u16*)cell->pOamAttrArray;
    prio = (unk_4C->unk_4A >> 6) & 3;
    sy = pos[1] >> FX32_SHIFT;
    sx = pos[0] >> FX32_SHIFT;
    n = cell->numOAMAttrs;
    bw = 0;
    prioBits = prio << 10;
    tileBase = unk_38 >> (data_027e08b0[unk_48] + 5);
    bh = 0;
    if (flip != 0) {
        minY = 255;
        minX = 255;
        maxY = -255;
        maxX = -255;
        q = oam;
        for (j = 0; j < n; j++, q += 3) {
            a0 = q[0];
            a1 = q[1];
            by = a0 & 0xff;
            bx = a1 & 0x1ff;
            if (by & 0x80) {
                by |= 0xff00;
            }
            if (bx & 0x100) {
                bx |= 0xfe00;
            }
            idx = (a1 >> 14) | ((a0 & 0xc000) >> 12);
            bwd = data_027e028c[idx];
            bht = data_027e02ac[idx];
            if (bx < minX) {
                minX = bx;
            }
            if (bx + bwd > maxX) {
                maxX = bx + bwd;
            }
            if (by < minY) {
                minY = by;
            }
            if (by + bht > maxY) {
                maxY = by + bht;
            }
        }
        bw = maxX - minX;
        bh = maxY - minY;
    }
    fh = flip & 1;
    fv = flip & 2;
    while (n != 0 && k < 127) {
        pal = ((unk_4C->unk_4D + (oam[2] >> 12)) << 12) & 0xf000;
        chr2 = (oam[2] & 0x3ff) >> data_027e08b0[unk_48];
        y = oam[0] & 0xff;
        x = oam[1] & 0x1ff;
        if (y & 0x80) {
            y |= 0xff00;
        }
        if (x & 0x100) {
            x |= 0xfe00;
        }
        if (!flag) {
            if (fh) {
                x = bw - x - data_027e028c[(oam[1] >> 14) | ((oam[0] & 0xc000) >> 12)];
            }
            if (fv) {
                y = bh - y - data_027e02ac[(oam[1] >> 14) | ((oam[0] & 0xc000) >> 12)];
            }
        }
        yy = sy + y;
        if (yy > 192 || yy + data_027e02ac[(oam[1] >> 14) | ((oam[0] & 0xc000) >> 12)] < 0) {
            y = -(sy - 192);
        }
        buf[k].attr0 = (oam[0] & 0xfe00) | ((sy + y) & 0xff);
        buf[k].attr1 = (oam[1] & 0xfe00) | ((sx + x) & 0x1ff);
        buf[k].attr2 = pal | prioBits | ((tileBase + chr2) & 0x3ff);
        if (flag) {
            buf[k].attr0 |= 0x300;
            buf[k].attr1 |= (aff & 31) << 9;
        } else {
            if (fh) {
                buf[k].attr1 ^= 0x1000;
            }
            if (fv) {
                buf[k].attr1 ^= 0x2000;
            }
        }
        n--;
        if (n != 0) {
            if (unk_48 != 0) {
                data_027e0284 = data_027e0284 + 1;
            } else {
                data_027e0288 = data_027e0288 + 1;
            }
            k++;
            oam += 3;
            unk_3E++;
        }
    }
    if (!flag) {
        return;
    }
    // REVISIT: searched shape (af declared first, the element through a local, the sine stored before the cosine is
    // read); it gives the ROM's registers in the tail, in func_020824a4 too.
    MtxFx22 mtx;
    GXOamAffine* af;
    Unk_02070894* o3 = unk_4C;
    const fx32* scale = &o3->unk_24;
    u16 rot = o3->unk_34;
    GXOamAttr* base = unk_48 != 0 ? data_020fc460 : data_020fc860;
    fx16 sinv = FX_SinIdx(rot);
    mtx._01 = sinv;
    fx16 cosv = FX_CosIdx(rot);
    mtx._00 = cosv;
    mtx._10 = -sinv;
    mtx._11 = cosv;
    af = (GXOamAffine*)&base[aff * 4];
    fx32 iy = scale[1] == 0 ? 0 : FX_Div(FX32_ONE, scale[1]);
    fx32 ix = scale[0] == 0 ? 0 : FX_Div(FX32_ONE, scale[0]);
    MTX_ScaleApply22(&mtx, &mtx, ix, iy);
    G2_SetOBJAffine(af, &mtx);
    if (unk_48 != 0) {
        data_027e08a8++;
    } else {
        data_027e08ac++;
    }
}

void Unk_02084368::func_01ffd97c() {
    Unk_02070894* o = unk_4C;
    if (!o->unk_4E_6 && !o->unk_4E_5 && !o->unk_4E_4 && unk_40 == o->unk_46) {
        const s32* pos = &o->unk_2C;
        if (pos[0] == unk_30 && pos[1] == unk_34 && unk_4A == o->unk_4B && unk_49 == o->unk_4D) {
            u32 n = unk_48 != 0 ? data_027e0284 : data_027e0288;
            if (n == unk_3C) {
                if (unk_48 != 0) {
                    data_027e0284 += unk_3E;
                } else {
                    data_027e0288 += unk_3E;
                }
                return;
            }
        }
    }
    if (o->unk_4E_6) {
        func_020824a4();
        return;
    }
    func_01ffdab4();
    const s32* pos = &unk_4C->unk_2C;
    unk_30 = pos[0];
    unk_34 = pos[1];
    unk_4A = unk_4C->unk_4B;
    unk_49 = unk_4C->unk_4D;
}

#include <nitro/itcm_end.h>
