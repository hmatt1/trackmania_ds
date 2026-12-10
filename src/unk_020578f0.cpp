// 0x020578f0..0x02058368 (.text), 0x020de210..0x020de268 (.data), 0x01ff9950..0x01ff99c0 (.itcm): one translation unit,
// Thumb.
//
// The layers' functions (Unk_02057d90, src/unk_0203df5c.h): the constructor (the layer enters data_020f5724's list
// and reserves room for b elements), the destructor, adding and removing an element, the elements' array and
// count, and sorting them by their unk_08 (all at once, or one odd-even round a call in ITCM). The object's functions come in the reverse of their order here, then the
// copies of the element vector's code and the virtual base thunks.
// Names are placeholders: an address, a vtable slot or an offset, nothing about what a thing is for.
#include <nitro.h>

#include "unk_0203df5c.h"
#include "unk_020578d4.h"
#include "unk_020dd5b8.h"
#include "unk_020f5724.h"

extern "C" Unk_020f5724* data_020f5724;

static inline Unk_020f5724* getUnk_020f5724() {
    if (data_020f5724 == 0) {
        data_020f5724 = new Unk_020f5724();
    }
    return data_020f5724;
}

Unk_02057d90::Unk_02057d90(const Unk_020069b8_T<Unk_020f35f8>&, int a, u32 b)
    : unk_10(a), unk_14(0), unk_18(0), unk_1C(255), unk_20(191), unk_24(0), unk_2C(1) {
    getUnk_020f5724()->func_020583c8(this);
    unk_04.reserve(b);
}

Unk_02057d90::~Unk_02057d90() {
    unk_04.clear();
    getUnk_020f5724()->func_02058368(this);
}

void Unk_02057d90::func_02057ba4(Unk_020578d4* e) {
    for (u32 i = 0; i < unk_04.size(); i++) {
        if (unk_04[i].ptr == e) {
            return;
        }
    }
    unk_04.push_back(e);
}

void Unk_02057d90::func_02057a10(Unk_020578d4* e) {
    u32 n = unk_04.size();
    for (u32 i = 0; i < n; i++) {
        if (e == unk_04[i].ptr) {
            delete e->unk_0C;
            e->unk_0C = 0;
            unk_04[i] = 0;
            for (u32 j = i; j < n - 1; j++) {
                unk_04[j] = unk_04[j + 1];
                unk_04[j + 1] = 0;
            }
            unk_04.pop_back();
            n--;
        }
    }
}

extern "C" Unk_0203fb84_T<Unk_020578d4>* func_02057a0c(Unk_02057d90* p) { return &*p->unk_04.begin(); }

extern "C" u32 func_02057a08(Unk_02057d90* p) { return p->unk_04.size(); }

void Unk_02057d90::func_020578f0() {
    if (unk_04.size() == 0) {
        return;
    }
    BOOL swapped;
    do {
        swapped = FALSE;
        for (u32 i = 0; i < unk_04.size() - 1; i++) {
            if (unk_04[i]->unk_08 > unk_04[i + 1]->unk_08) {
                Unk_0203fb84_T<Unk_020578d4> t = unk_04[i];
                unk_04[i] = unk_04[i + 1];
                unk_04[i + 1] = t;
                swapped = TRUE;
            }
        }
    } while (swapped);
}

// ======== ITCM (0x01ff9950 .. 0x01ff99c0) ========
// One round of an odd-even sort of the elements by unk_08 (overlay 2 calls it, 0x02114ecc): the even pairs when
// bit 0 of unk_24 is clear, the odd ones (from the middle) when it is set; the bit flips each call.
#include <nitro/itcm_begin.h>

void Unk_02057d90::func_01ff9950() {
    u32 n = unk_04.size();
    if (n == 0) {
        return;
    }
    u32 i = 0;
    int end = n - 1;
    if (unk_24 & 1) {
        i = n >> 1;
        if (i != 0) {
            i--;
        }
    } else {
        end = n >> 1;
        if (end > 1) {
            end++;
        }
    }
    for (; i < end; i++) {
        // REVISIT: the element's key read into a local before j is computed gives the ROM's order of the loop's
        // first two instructions (j first: they swap); what the source had is not known.
        u8 key = unk_04[i]->unk_08;
        u32 j = i + 1;
        if (key > unk_04[j]->unk_08) {
            Unk_020578d4* t = unk_04[i].ptr;
            unk_04[i].ptr = unk_04[j].ptr;
            unk_04[j].ptr = t;
        }
    }
    unk_24 ^= 1;
}

#include <nitro/itcm_end.h>
