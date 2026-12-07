// 0x02091d48..0x02091efc (.text), 0x020e137c..0x020e13c0 (.data): one translation unit, Thumb.
//
// Unk_02091eb0: a list of three objects (of the classes made at 0x02093408, 0x02092da0 and 0x0209d574, other
// files') behind one interface, and two functions that call the interface's first two functions on one of them
// (3: none). The functions come in the reverse of their order here, then the vector's at.
#include <nitro.h>
#include <vector>

// The interface, as far as this file calls it.
struct Unk_02091eb0_Elem {
    virtual void vf0() = 0;
    virtual void vf1() = 0;
};

struct Unk_02093408 : Unk_02091eb0_Elem {
    u32 unk_04;  // 8 bytes in all

    Unk_02093408();
    virtual void vf0();
    virtual void vf1();
};

struct Unk_02092da0 : Unk_02091eb0_Elem {
    u32 unk_04;  // 8 bytes in all

    Unk_02092da0();
    virtual void vf0();
    virtual void vf1();
};

struct Unk_0209d574 : Unk_02091eb0_Elem {
    u32 unk_04;  // 8 bytes in all

    Unk_0209d574();
    virtual void vf0();
    virtual void vf1();
};

struct Unk_02091eb0 {
    std::vector<Unk_02091eb0_Elem*> unk_04;

    Unk_02091eb0();
    virtual ~Unk_02091eb0();
    void func_02091d80();
    void func_02091d64(int i);
    void func_02091d48(int i);
};

Unk_02091eb0::Unk_02091eb0() { func_02091d80(); }

Unk_02091eb0::~Unk_02091eb0() {}

void Unk_02091eb0::func_02091d80() {
    unk_04.push_back(new Unk_02093408());
    unk_04.push_back(new Unk_02092da0());
    unk_04.push_back(new Unk_0209d574());
}

void Unk_02091eb0::func_02091d64(int i) {
    if (i != 3) {
        unk_04.at(i)->vf0();
    }
}

void Unk_02091eb0::func_02091d48(int i) {
    if (i != 3) {
        unk_04.at(i)->vf1();
    }
}
