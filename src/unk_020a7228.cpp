// 0x020a7228..0x020a7318 (.text), 0x020e2040..0x020e2064 (.data): one translation unit, ARM.
//
// Unk_020a72a4: a class derived from overlay 2's Unk_ov002_0210f624 (constructor 0x0210f624, destructor 0x0210f244),
// made from overlay 2. Its constructor hands the base the id of "Misc/Marker/Marker" and keeps the first argument,
// an Unk_020a6154 (src/unk_020a6154.h), at 0xc, whose flag it sets through func_020a60ec. The
// functions come in the reverse of their order here. Names are placeholders.
#include <nitro/types.h>

#include "unk_020069b8.h"
#include "unk_020a6154.h"

// Only what this file uses; the class is overlay 2's.
struct Unk_ov002_0210f624 {
    u8 unk_04[8];

    Unk_ov002_0210f624(Unk_020a6154* a, int b, int c, Unk_020069b8_T<Unk_020f35f0> id);
    virtual ~Unk_ov002_0210f624();
    void func_0210f128(const MtxFx43* m);
    void func_0210f228();
};

struct Unk_020a72a4 : Unk_ov002_0210f624 {
    Unk_020a6154* unk_0C;

    Unk_020a72a4(Unk_020a6154* a, int b, int c);
    virtual ~Unk_020a72a4();
    void func_020a7228();
    // REVISIT: the parameters are read from overlay 2's box trigger, which passes its matrix and the index of the
    // point; these functions do not use them.
    void func_020a7234(const MtxFx43* m);
    void func_020a7250(int i);
    void func_020a7254(int i);
    void func_020a7258(int i);
};

#include <nitro/code32.h>

Unk_020a72a4::Unk_020a72a4(Unk_020a6154* a, int b, int c)
    : Unk_ov002_0210f624(a, b, c, Unk_020069b8_T<Unk_020f35f0>("Misc/Marker/Marker")) {
    unk_0C = a;
    unk_0C->func_020a60ec(1);
}

Unk_020a72a4::~Unk_020a72a4() {}

void Unk_020a72a4::func_020a7258(int i) {}

void Unk_020a72a4::func_020a7254(int i) {}

void Unk_020a72a4::func_020a7250(int i) {}

void Unk_020a72a4::func_020a7234(const MtxFx43* m) {
    func_0210f128(m);
    unk_0C->func_020a60ec(1);
}

void Unk_020a72a4::func_020a7228() {
    func_0210f228();
}
