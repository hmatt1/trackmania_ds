// 0x020578f0..0x02058368 (.text), 0x020de210..0x020de268 (.data): one translation unit, Thumb.
//
// The layers' functions (Unk_02057d90, src/unk_0203df5c.h): the constructor (the layer enters data_020f5724's list
// and reserves room for b elements), the destructor, adding and removing an element, the elements' array and
// count, and sorting them by their unk_08. The object's functions come in the reverse of their order here, then the
// copies of the element vector's code and the virtual base thunks.
// Names are placeholders: an address, a vtable slot or an offset, nothing about what a thing is for.
#include <nitro.h>

#include "unk_0203df5c.h"
#include "unk_020578d4.h"

// X (src/unk_02046e5c.cpp): only a virtual destructor.
struct Unk_020dd5b8 {
    virtual ~Unk_020dd5b8() {}
};

// The list of layers (data_020f5724, made on first use; src/unk_02046e5c.cpp walks unk_00).
struct Unk_020f5724_00 {
    Unk_02057d90* unk_00;
};
struct Unk_020f5724 {
    std::vector<Unk_020f5724_00> unk_00;
    Unk_020f5724();  // 0x02058424
    void func_02058368(Unk_02057d90* p);
    void func_020583c8(Unk_02057d90* p);
};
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
