// 0x020aa35c..0x020aac48 (.text), 0x020e2990..0x020e29c0 (.data): one translation unit, ARM.
//
// Unk_027e0ba8 (data_027e0ba8, created and deleted by src/unk_02091efc.cpp): a std::vector of pairs, each an object
// of overlay 2's class Unk_0210d6a4 (0x2e4 bytes, made with new by func_020aa4fc) and a word. The constructor
// reserves room for 8. func_020aa35c and func_020aa418 call 0x0210c2f4 on the entries whose index is
// playerManager's unk_34 or unk_23C; func_020aa418 then calls 0x0210c45c on every entry. The functions come in the
// reverse of their order here, then the copies of std::vector's templates and the unit's string pool ("Memory
// allocation failure", "vector length error"). Names are placeholders except where the code shows what a thing is.
// DTCM .bss 0x027e0ba8: data_027e0ba8 itself (2026-12-10, docs/2026-12-10_dtcm_notes.md).
#include <nitro/types.h>

#include <vector>

#include "unk_027e0bb4.h"

#include <nitro/code32.h>

// ---- what the unit uses from elsewhere ----

// Overlay 2's class (constructor 0x0210d6a4, Thumb); only what this file uses.
struct Unk_0210d6a4 {
    Unk_0210d6a4(int a, int b, int c);
    virtual ~Unk_0210d6a4();
    u8 unk_04[0x2e4 - 4];
};

extern "C" {
extern void* cameraManager;

s32 cameraManagerGetMainKind(void* p);
void func_ov002_0210c2f4(Unk_0210d6a4* p, int a, int b);
void func_ov002_0210c45c(Unk_0210d6a4* p);
}

// ---- the unit ----

struct Unk_027e0ba8_Elem {
    Unk_0210d6a4* unk_00;
    s32 unk_04;

    // REVISIT: a declared (empty) constructor makes the vector's copies move the pair field by field, as the ROM's do.
    Unk_027e0ba8_Elem() {}
};

struct Unk_027e0ba8 {
    std::vector<Unk_027e0ba8_Elem> unk_00;
    u32 unk_0C;

    Unk_027e0ba8();
    ~Unk_027e0ba8();
    Unk_0210d6a4* func_020aa4fc(int a, int b, int c);
    void func_020aa418();
    void func_020aa35c();
};

// The one Unk_027e0ba8 (src/unk_02091efc.cpp makes and deletes it), in DTCM.
// REVISIT: that this object defines it is read from the DTCM order, not shown: each singleton pointer of
// 0x027e0ba4..0x027e0c04 stands where its class's file stands in the link (docs/2026-12-10_dtcm_notes.md).
#include <nitro/dtcm_begin.h>
Unk_027e0ba8* data_027e0ba8;
#include <nitro/dtcm_end.h>

Unk_027e0ba8::Unk_027e0ba8() : unk_0C(0) {
    unk_00.reserve(8);
}

Unk_027e0ba8::~Unk_027e0ba8() {
    for (std::vector<Unk_027e0ba8_Elem>::iterator it = unk_00.begin(); it != unk_00.end(); ++it) {
        delete it->unk_00;
        it->unk_00 = 0;
    }
    unk_00.clear();
}

Unk_0210d6a4* Unk_027e0ba8::func_020aa4fc(int a, int b, int c) {
    Unk_0210d6a4* p = new Unk_0210d6a4(a, b, c);
    Unk_027e0ba8_Elem e;
    e.unk_00 = p;
    e.unk_04 = -0xfff;
    unk_00.push_back(e);
    return unk_00.back().unk_00;
}

void Unk_027e0ba8::func_020aa418() {
    void* q;
    PlayerManager* g;
    BOOL m;
    u32 a;
    u32 b;
    u32 n;
    u32 i;
    int z0;
    int z1;
    int z2;
    u32 n2;
    u32 j;
    q = cameraManager;
    g = playerManager;
    m = cameraManagerGetMainKind(q) == 3;
    n = unk_00.size();
    a = g->localPlayerIndex;
    b = g->unk_23C;
    z0 = 0;
    z1 = 0;
    z2 = 0;
    for (i = 0; i < n; i++) {
        if (i == a || i == b) {
            func_ov002_0210c2f4(unk_00[i].unk_00, m ? 4 : z0, z1);
        } else {
            func_ov002_0210c2f4(unk_00[i].unk_00, 2, z2);
        }
    }
    n2 = unk_00.size();
    for (j = 0; j < n2; j++) {
        func_ov002_0210c45c(unk_00[j].unk_00);
    }
}

void Unk_027e0ba8::func_020aa35c() {
    void* q;
    PlayerManager* g;
    BOOL m;
    u32 a;
    u32 b;
    u32 n;
    u32 i;
    int z0;
    int z1;
    int z2;
    q = cameraManager;
    g = playerManager;
    m = cameraManagerGetMainKind(q) == 3;
    n = unk_00.size();
    a = g->localPlayerIndex;
    b = g->unk_23C;
    z0 = 0;
    z1 = 0;
    z2 = 0;
    for (i = 0; i < n; i++) {
        if (i == a || i == b) {
            func_ov002_0210c2f4(unk_00[i].unk_00, m ? 4 : z0, z1);
        } else {
            func_ov002_0210c2f4(unk_00[i].unk_00, 2, z2);
        }
    }
}
