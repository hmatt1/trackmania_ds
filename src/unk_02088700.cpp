// 0x02088700..0x02088894 (.text), 0x020e0f20..0x020e0f80 (.data), 0x020ff964 (.bss, data_020ff964): one
// translation unit, Thumb.
//
// Unk_020f35e8 (data_020f35e8, which NitroMain creates with new): it reads the file "raw:buildname.bin" into a
// string of its own (vf2 gives it), or keeps "BUILDNAME INVALID" when the file cannot be opened. Its two bases:
// the first sets data_020f35e8 to the object and clears it in its destructor; the second has a byte unk_04
// (src/unk_0203df5c.cpp clears it). The names of the bases are their vtables' addresses (0x020e0f4c, 0x020e0f38).
#include <nitro.h>
#include <string.h>
#include <new>

#include "unk_020dd150.h"
#include "unk_020f5720.h"

extern "C" {
extern char* data_020e0f20;
}

struct Unk_020f35e8;
extern "C" Unk_020f35e8* data_020f35e8;  // defined in src/unk_0203df5c.cpp

// The first base. REVISIT: a class template only for the order of its destructor copies (after the derived class's, D0 before
// D1, as the ROM has them); what its parameter was is not known.
template <class T>
struct Unk_020e0f4c_T {  // vtable 0x020e0f4c
    Unk_020e0f4c_T() { data_020f35e8 = (Unk_020f35e8*)this; }
    virtual ~Unk_020e0f4c_T() { data_020f35e8 = 0; }
};

struct Unk_020e0f38 : Unk_020e0f4c_T<Unk_020e0f38> {  // vtable 0x020e0f38
    u8 unk_04;
    Unk_020e0f38() : unk_04(0) {}
    // REVISIT: no destructor declared: a declared one puts its copies after the first base's D0, not before it.
    virtual char* vf2() = 0;  // its vtable's third slot is 0
};

struct Unk_020f35e8 : Unk_020e0f38 {
    char* unk_08;
    Unk_020f35e8();
    virtual ~Unk_020f35e8();
    virtual char* vf2();
};

// The one Unk_020f35e8, made by NitroMain (src/unk_02003000.cpp).
Unk_020f35e8* data_020ff964;

char* data_020e0f20 = "BUILDNAME INVALID";

Unk_020f35e8::Unk_020f35e8() : unk_08(0) {
    Unk_020dd150* f = data_020f5720->vf0("raw:buildname.bin", 1);
    if (f->vf2()) {
        s32 n = f->vf6();
        unk_08 = new char[n + 1];
        f->vf3(unk_08, n);
        unk_08[n] = 0;
        f->vf5();
    } else {
        unk_08 = new char[(strlen(data_020e0f20) + 1) * sizeof(char)];
        strcpy(unk_08, data_020e0f20);
    }
    delete f;
}

Unk_020f35e8::~Unk_020f35e8() {
    delete[] unk_08;
    unk_08 = 0;
}

char* Unk_020f35e8::vf2() {
    return unk_08;
}
