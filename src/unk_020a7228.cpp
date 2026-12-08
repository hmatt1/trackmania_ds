// 0x020a7228..0x020a7318 (.text), 0x020e2040..0x020e2064 (.data): one translation unit, ARM.
//
// Unk_020a72a4: a class derived from overlay 2's Unk_ov002_0210f624 (constructor 0x0210f624, destructor 0x0210f244),
// made from overlay 2. Its constructor hands the base the id of "Misc/Marker/Marker" and keeps the first argument,
// an Unk_020a6154 (the class at 0x020a6050..0x020a6218), at 0xc, whose flag it sets through func_020a60ec. The
// functions come in the reverse of their order here. Names are placeholders.
#include <nitro/types.h>

#include "unk_020069b8.h"

struct Unk_020a6154;

extern "C" void func_020a60ec(Unk_020a6154* p, int b);

// Only what this file uses; the class is overlay 2's.
struct Unk_ov002_0210f624 {
    u8 unk_04[8];

    Unk_ov002_0210f624(Unk_020a6154* a, int b, int c, Unk_020069b8_T<Unk_020f35f0> id);
    virtual ~Unk_ov002_0210f624();
    void func_0210f128();
    void func_0210f228();
};

struct Unk_020a72a4 : Unk_ov002_0210f624 {
    Unk_020a6154* unk_0C;

    Unk_020a72a4(Unk_020a6154* a, int b, int c);
    virtual ~Unk_020a72a4();
    void func_020a7228();
    void func_020a7234();
    void func_020a7250();
    void func_020a7254();
    void func_020a7258();
};

#include <nitro/code32.h>

Unk_020a72a4::Unk_020a72a4(Unk_020a6154* a, int b, int c)
    : Unk_ov002_0210f624(a, b, c, Unk_020069b8_T<Unk_020f35f0>("Misc/Marker/Marker")) {
    unk_0C = a;
    func_020a60ec(unk_0C, 1);
}

Unk_020a72a4::~Unk_020a72a4() {}

void Unk_020a72a4::func_020a7258() {}

void Unk_020a72a4::func_020a7254() {}

void Unk_020a72a4::func_020a7250() {}

void Unk_020a72a4::func_020a7234() {
    func_0210f128();
    func_020a60ec(unk_0C, 1);
}

void Unk_020a72a4::func_020a7228() {
    func_0210f228();
}
