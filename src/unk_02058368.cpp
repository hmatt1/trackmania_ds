// 0x02058368..0x02058474 (.text): one translation unit, Thumb, no data.
//
// The list of layers (Unk_020f5724, data_020f5724, made on first use by the layers' constructor): its constructor
// (room for four), adding a layer and removing one. The object's functions come in the reverse of their order
// here, then the vector's erase.
// Names are placeholders: an address, a vtable slot or an offset, nothing about what a thing is for.
#include <nitro.h>
#include <vector>

struct Unk_02057d90;  // src/unk_0203df5c.h

struct Unk_020f5724 {
    std::vector<Unk_02057d90*> unk_00;
    Unk_020f5724();
    void func_02058368(Unk_02057d90* p);
    void func_020583c8(Unk_02057d90* p);
};

Unk_020f5724::Unk_020f5724() { unk_00.reserve(4); }

void Unk_020f5724::func_020583c8(Unk_02057d90* p) {
    unk_00.push_back(p);
}

void Unk_020f5724::func_02058368(Unk_02057d90* p) {
    for (std::vector<Unk_02057d90*>::iterator it = unk_00.begin(); it != unk_00.end();) {
        if (*it == p) {
            it = unk_00.erase(it);
        } else {
            ++it;
        }
    }
}
