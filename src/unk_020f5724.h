// The list of layers (data_020f5724, made on first use by the layers' constructor): src/unk_02058368.cpp has its
// functions, src/unk_02046e5c.cpp's frame code walks unk_00.
#ifndef UNK_020F5724_H
#define UNK_020F5724_H

#include <nitro/types.h>
#include <vector>

struct Unk_02057d90;  // src/unk_0203df5c.h

struct Unk_020f5724 {
    std::vector<Unk_02057d90*> unk_00;
    Unk_020f5724();  // 0x02058424
    void func_02058368(Unk_02057d90* p);
    void func_020583c8(Unk_02057d90* p);
};

#endif
