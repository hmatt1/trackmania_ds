// 0x020aac48..0x020aacb0 (.text): one translation unit, ARM, no data.
//
// Unk_020aac9c: a part (at 0xf4) of a class of overlay 2 derived from Unk_020a6154 (constructed at ov002 0x02113b40,
// next to an Unk_020a6a88 at 0x80), the twin of gaTrigger's CameraTriggerPart (src/unk_020a6acc.cpp): its functions are
// called once each from that class's slots with what they were given (ov002 0x021167a4..0x02116940), so they are
// another file's. It keeps an index (unk_00, -1 for none) and a flag (unk_04) and, when the flag is set,
// func_020aac68 hands the index to overlay 2's data_ov002_0212e598. The functions come in the reverse of their order
// here. Names are placeholders.
#include <nitro.h>

// ---- what the unit uses from elsewhere (dsd's names) ----

struct Unk_020a6154;
// REVISIT: overlay 2's object (src/unk_020052cc.cpp declares more of it); only the name is needed here.
struct Unk_ov002_0212e598;
extern "C" Unk_ov002_0212e598* data_ov002_0212e598;
// REVISIT: overlay 2's function, declared as src/unk_020052cc.cpp has it.
extern "C" void func_ov002_02115b54(Unk_ov002_0212e598* p, s32 a);

// ---- the unit ----

struct Unk_020aac9c {
    s32 unk_00;
    u8 unk_04;

    // REVISIT: the parameters are what the caller passes (as for CameraTriggerPart); none is used.
    Unk_020aac9c(Unk_020a6154* base, const char* name, const MtxFx43* m);
    void func_020aac48(const MtxFx43* m);
    void func_020aac4c(const VecFx32* v);
    void func_020aac50(const MtxFx43* m);
    void func_020aac5c();
    void func_020aac60(int i);
    void func_020aac64(int i);
    void func_020aac68(int i);
};

#include <nitro/code32.h>

Unk_020aac9c::Unk_020aac9c(Unk_020a6154* base, const char* name, const MtxFx43* m) {
    unk_00 = -1;
    unk_04 = 1;
}

void Unk_020aac9c::func_020aac68(int i) {
    if (unk_04) {
        func_ov002_02115b54(data_ov002_0212e598, unk_00);
    }
    unk_04 = 0;
}

void Unk_020aac9c::func_020aac64(int i) {}

void Unk_020aac9c::func_020aac60(int i) {}

void Unk_020aac9c::func_020aac5c() {}

void Unk_020aac9c::func_020aac50(const MtxFx43* m) {
    unk_04 = 1;
}

void Unk_020aac9c::func_020aac4c(const VecFx32* v) {}

void Unk_020aac9c::func_020aac48(const MtxFx43* m) {}

#include <nitro/codereset.h>
