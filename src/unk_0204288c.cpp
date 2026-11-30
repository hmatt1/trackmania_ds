// 0x0204288c..0x020437a0 (.text), 0x020dd35c..0x020dd388 (.data): one translation unit, Thumb with ARM regions.
//
// Unk_02042aa4 keeps 0x99 objects derived from Unk_02042750 (src/unk_02042750.h) in a table, each at the index in
// its unk_04; 0x02042b70 creates them all. The object's functions come in the reverse of their order here.
// Names are placeholders: an address, a vtable slot or an offset, nothing about what a thing is for.
#include <nitro/types.h>
#include <vector>

#include <nitro/code32.h>
#include "unk_02042750.h"
#include <nitro/codereset.h>

// ---- what the unit uses from elsewhere (dsd's names) ----

struct Unk_020f35e0 {
    u8 unk_00[0x3c];
    u32 unk_3C;  // anded with Unk_02042aa4::unk_04[i]
};

struct Unk_020ffc44;

extern Unk_020f35e0* data_020f35e0;
extern Unk_020ffc44* data_020ffc44;

extern "C" {
void func_0203e0a8(Unk_020f35e0* p);
void func_0203e0f4(Unk_020f35e0* p);
void func_02091a74(Unk_020ffc44* p);
}

// ---- Unk_02042aa4 ----

struct Unk_02042aa4 {
    Unk_02042aa4();
    virtual ~Unk_02042aa4();
    void func_0204288c(u32 flags);
    void func_020428f0(u32 flags);
    void func_02042954(int arg);
    void func_020429e8(int i);
    Unk_02042750* func_020429f4(int i);
    void func_020429fc(Unk_02042750* obj);
    void func_02042b70();

    std::vector<u32> unk_04;            // per index: the object's unk_08
    std::vector<Unk_02042750*> unk_10;  // per index: the object
    Unk_02042750* unk_1C;
    Unk_02042750* unk_20;
    s32 unk_24;
    s32 unk_28;
};


// src/unk_0204279c.cpp
struct Unk_02042858 : Unk_02042750 {
    Unk_02042858();
    virtual ~Unk_02042858();
    virtual void vf3(int arg);
    virtual void vf4(int arg);
};

// The classes 0x02042b70 creates, by constructor (each derives from Unk_02042750: Unk_02042aa4 reads unk_04 and
// unk_08 of them). Sizes from its operator new calls.
#define STATE(name, size)              \
    struct name : Unk_02042750 {       \
        name();                        \
        virtual void vf4(int arg);     \
        u8 unk_10[(size) - 0x10];      \
    }

STATE(Unk_02093554, 0x24);
STATE(Unk_02097188, 0x5c);
STATE(Unk_ov003_0211c330, 0x30);
STATE(Unk_02095884, 0x10);
STATE(Unk_ov003_0211bc68, 0x10);
STATE(Unk_ov003_0211d388, 0x8c);
STATE(Unk_020a85ec, 0x64);
STATE(Unk_020be9b8, 0x334);
STATE(Unk_020bef3c, 0x1c8);
STATE(Unk_ov002_0210199c, 0xc0);
STATE(Unk_020bdba4, 0x2c8);
STATE(Unk_020ced38, 0x4c4);
STATE(Unk_0209d25c, 0x130);
STATE(Unk_020c2218, 0xb4);
STATE(Unk_020c4580, 0x10c);
STATE(Unk_020c4f0c, 0xc4);
STATE(Unk_020c59d4, 0xb8);
STATE(Unk_020d0d7c, 0xb8);
STATE(Unk_020cf070, 0xb8);
STATE(Unk_020cdfa4, 0x18);
STATE(Unk_020ca698, 0x3cc);
STATE(Unk_020cabfc, 0x3cc);
STATE(Unk_020caecc, 0x3cc);
STATE(Unk_020cb834, 0xe8);
STATE(Unk_020cd184, 0xb4);
STATE(Unk_020cccec, 0xb4);
STATE(Unk_020cdb4c, 0xd4);
STATE(Unk_ov002_0210a6c4, 0x48);
STATE(Unk_020c56ec, 0xb8);
STATE(Unk_020b104c, 0x48);
STATE(Unk_020b8ad0, 0x50);
STATE(Unk_020b39f4, 0x94);
STATE(Unk_020bf250, 0x1c4);
STATE(Unk_020bfee4, 0x1c4);
STATE(Unk_020bfb78, 0x1c4);
STATE(Unk_020bf780, 0x1c4);
STATE(Unk_020bf4a0, 0x1c4);
STATE(Unk_020bf804, 0x1c4);
STATE(Unk_ov002_02101cb0, 0x1b8);
STATE(Unk_ov003_021154b8, 0x18c);
STATE(Unk_ov003_02104f90, 0x58);
STATE(Unk_ov003_02109368, 0x58);
STATE(Unk_ov003_021097bc, 0x58);
STATE(Unk_ov003_02112d48, 0x10);
STATE(Unk_ov003_0210abd0, 0x60);
STATE(Unk_ov003_0210c434, 0x1f0);
STATE(Unk_ov003_0210c230, 0x3e0);
STATE(Unk_ov003_02109074, 0x8c);
STATE(Unk_ov003_021083cc, 0x11c);
STATE(Unk_ov003_02106e70, 0xb0);
STATE(Unk_ov003_02105170, 0xe8);
STATE(Unk_ov003_02116fe4, 0x98);
STATE(Unk_ov003_0210963c, 0x60);
STATE(Unk_ov003_0210c63c, 0xfc);
STATE(Unk_020d3744, 0x8c);
STATE(Unk_020986b8, 0x50);
STATE(Unk_ov003_02104d14, 0xe8);
STATE(Unk_ov003_02100468, 0x78);
STATE(Unk_ov003_0211b498, 0x94);
STATE(Unk_ov003_02117748, 0x88);
STATE(Unk_ov003_0211badc, 0x468);
STATE(Unk_ov003_0210065c, 0xe8);
STATE(Unk_ov003_02104344, 0xe8);
STATE(Unk_ov003_0210080c, 0xe8);
STATE(Unk_ov003_02119e20, 0x1f4);
STATE(Unk_ov003_0211a490, 0x5c);
STATE(Unk_ov003_02119414, 0xe8);
STATE(Unk_ov003_021193f4, 0xe8);
STATE(Unk_ov003_021193d4, 0xe8);
STATE(Unk_ov003_0211935c, 0xe8);
STATE(Unk_ov003_0211924c, 0xe8);
STATE(Unk_ov003_0211913c, 0xe8);
STATE(Unk_ov003_021189b4, 0x138);
STATE(Unk_ov003_021187ec, 0x138);
STATE(Unk_ov003_02118624, 0x138);
STATE(Unk_ov003_02119000, 0x134);
STATE(Unk_ov003_02118df8, 0x134);
STATE(Unk_ov003_02118bf0, 0x134);
STATE(Unk_ov003_02100c24, 0xe8);
STATE(Unk_ov003_0210c7f4, 0xe8);
STATE(Unk_ov003_0210c894, 0x5c);
STATE(Unk_ov003_0210c854, 0x5c);
STATE(Unk_ov003_0210c874, 0x5c);
STATE(Unk_ov003_0210c834, 0x5c);
STATE(Unk_ov003_0211ec54, 0x3ec);
STATE(Unk_ov003_0211e66c, 0xec);
STATE(Unk_ov003_0210f504, 0xa0);
STATE(Unk_ov003_021009e8, 0xe8);
STATE(Unk_020c5ff8, 0x3dc);
STATE(Unk_ov003_0211bf5c, 0xe8);
STATE(Unk_ov003_02103864, 0xec);
STATE(Unk_ov003_0210383c, 0xec);
STATE(Unk_ov003_02103814, 0xec);
STATE(Unk_ov003_02100d14, 0xec);
STATE(Unk_ov003_02100cec, 0xec);
STATE(Unk_ov003_02100cc4, 0xec);
STATE(Unk_ov003_02100c9c, 0xec);
STATE(Unk_ov003_021019ec, 0x258);
STATE(Unk_ov003_02101990, 0x258);
STATE(Unk_ov003_02101978, 0x258);
STATE(Unk_ov003_02109ab4, 0xec);
STATE(Unk_ov003_0210a0b8, 0x74);
STATE(Unk_ov003_02104ae0, 0x64);
STATE(Unk_ov003_0210a800, 0x6c);
STATE(Unk_02097e6c, 0x38);
STATE(Unk_ov003_02117fb8, 0xe8);
STATE(Unk_ov003_02117dd8, 0xf8);
STATE(Unk_ov003_0210af94, 0x8c);

void Unk_02042aa4::func_02042b70() {
    func_020429fc(new Unk_02042858);
    func_020429fc(new Unk_02093554);
    func_020429fc(new Unk_02097188);
    func_020429fc(new Unk_ov003_0211c330);
    func_020429fc(new Unk_02095884);
    func_020429fc(new Unk_ov003_0211bc68);
    func_020429fc(new Unk_ov003_0211d388);
    func_0203e0f4(data_020f35e0);
    func_020429fc(new Unk_020a85ec);
    func_020429fc(new Unk_020be9b8);
    func_020429fc(new Unk_020bef3c);
    func_020429fc(new Unk_ov002_0210199c);
    func_020429fc(new Unk_020bdba4);
    func_020429fc(new Unk_020ced38);
    func_020429fc(new Unk_0209d25c);
    func_020429fc(new Unk_020c2218);
    func_020429fc(new Unk_020c4580);
    func_020429fc(new Unk_020c4f0c);
    func_020429fc(new Unk_020c59d4);
    func_020429fc(new Unk_020d0d7c);
    func_020429fc(new Unk_020cf070);
    func_020429fc(new Unk_020cdfa4);
    func_020429fc(new Unk_020ca698);
    func_020429fc(new Unk_020cabfc);
    func_020429fc(new Unk_020caecc);
    func_020429fc(new Unk_020cb834);
    func_020429fc(new Unk_020cd184);
    func_020429fc(new Unk_020cccec);
    func_020429fc(new Unk_020cdb4c);
    func_020429fc(new Unk_ov002_0210a6c4);
    func_020429fc(new Unk_020c56ec);
    func_020429fc(new Unk_020b104c);
    func_020429fc(new Unk_020b8ad0);
    func_020429fc(new Unk_020b39f4);
    func_020429fc(new Unk_020bf250);
    func_020429fc(new Unk_020bfee4);
    func_020429fc(new Unk_020bfb78);
    func_020429fc(new Unk_020bf780);
    func_020429fc(new Unk_020bf4a0);
    func_020429fc(new Unk_020bf804);
    func_020429fc(new Unk_ov002_02101cb0);
    func_0203e0a8(data_020f35e0);
    func_020429fc(new Unk_ov003_021154b8);
    func_020429fc(new Unk_ov003_02104f90);
    func_020429fc(new Unk_ov003_02109368);
    func_020429fc(new Unk_ov003_021097bc);
    func_020429fc(new Unk_ov003_02112d48);
    func_020429fc(new Unk_ov003_0210abd0);
    func_020429fc(new Unk_ov003_0210c434);
    func_020429fc(new Unk_ov003_0210c230);
    func_020429fc(new Unk_ov003_02109074);
    func_020429fc(new Unk_ov003_021083cc);
    func_020429fc(new Unk_ov003_02106e70);
    func_020429fc(new Unk_ov003_02105170);
    func_020429fc(new Unk_ov003_02116fe4);
    func_020429fc(new Unk_ov003_0210963c);
    func_020429fc(new Unk_ov003_0210c63c);
    func_020429fc(new Unk_020d3744);
    func_020429fc(new Unk_020986b8);
    func_020429fc(new Unk_ov003_02104d14);
    func_020429fc(new Unk_ov003_02100468);
    func_020429fc(new Unk_ov003_0211b498);
    func_020429fc(new Unk_ov003_02117748);
    func_020429fc(new Unk_ov003_0211badc);
    func_020429fc(new Unk_ov003_0210065c);
    func_020429fc(new Unk_ov003_02104344);
    func_020429fc(new Unk_ov003_0210080c);
    func_020429fc(new Unk_ov003_02119e20);
    func_020429fc(new Unk_ov003_0211a490);
    func_020429fc(new Unk_ov003_02119414);
    func_020429fc(new Unk_ov003_021193f4);
    func_020429fc(new Unk_ov003_021193d4);
    func_020429fc(new Unk_ov003_0211935c);
    func_020429fc(new Unk_ov003_0211924c);
    func_020429fc(new Unk_ov003_0211913c);
    func_020429fc(new Unk_ov003_021189b4);
    func_020429fc(new Unk_ov003_021187ec);
    func_020429fc(new Unk_ov003_02118624);
    func_020429fc(new Unk_ov003_02119000);
    func_020429fc(new Unk_ov003_02118df8);
    func_020429fc(new Unk_ov003_02118bf0);
    func_020429fc(new Unk_ov003_02100c24);
    func_020429fc(new Unk_ov003_0210c7f4);
    func_020429fc(new Unk_ov003_0210c894);
    func_020429fc(new Unk_ov003_0210c854);
    func_020429fc(new Unk_ov003_0210c874);
    func_020429fc(new Unk_ov003_0210c834);
    func_020429fc(new Unk_ov003_0211ec54);
    func_020429fc(new Unk_ov003_0211e66c);
    func_020429fc(new Unk_ov003_0210f504);
    func_020429fc(new Unk_ov003_021009e8);
    func_020429fc(new Unk_020c5ff8);
    func_020429fc(new Unk_ov003_0211bf5c);
    func_020429fc(new Unk_ov003_02103864);
    func_020429fc(new Unk_ov003_0210383c);
    func_020429fc(new Unk_ov003_02103814);
    func_020429fc(new Unk_ov003_02100d14);
    func_020429fc(new Unk_ov003_02100cec);
    func_020429fc(new Unk_ov003_02100cc4);
    func_020429fc(new Unk_ov003_02100c9c);
    func_020429fc(new Unk_ov003_021019ec);
    func_020429fc(new Unk_ov003_02101990);
    func_020429fc(new Unk_ov003_02101978);
    func_020429fc(new Unk_ov003_02109ab4);
    func_020429fc(new Unk_ov003_0210a0b8);
    func_020429fc(new Unk_ov003_02104ae0);
    func_020429fc(new Unk_ov003_0210a800);
    func_020429fc(new Unk_02097e6c);
    func_020429fc(new Unk_ov003_02117fb8);
    func_020429fc(new Unk_ov003_02117dd8);
    func_020429fc(new Unk_ov003_0210af94);
}

Unk_02042aa4::Unk_02042aa4() : unk_1C(NULL), unk_20(NULL), unk_24(0), unk_28(0) {
    unk_04.resize(0x99);
    unk_10.resize(0x99);
    for (int i = 0; i < 0x99; i++) {
        unk_04[i] = 0xffffffff;
    }
    func_02042b70();
    unk_1C = unk_10[0];
}

Unk_02042aa4::~Unk_02042aa4() {
    for (std::vector<Unk_02042750*>::iterator it = unk_10.begin(); it != unk_10.end(); ++it) {
        delete *it;
        *it = NULL;
    }
}

// 0x02042b70 calls this; the compiler would inline it there
#pragma auto_inline off
void Unk_02042aa4::func_020429fc(Unk_02042750* obj) {
    unk_10[obj->unk_04] = obj;
    unk_04[obj->unk_04] = obj->unk_08;
}
#pragma auto_inline reset

Unk_02042750* Unk_02042aa4::func_020429f4(int i) {
    return unk_10[i];
}

void Unk_02042aa4::func_020429e8(int i) {
    unk_20 = unk_10[i];
}

#include <nitro/code32.h>

void Unk_02042aa4::func_02042954(int arg) {
    if (unk_20 != NULL) {
        Unk_02042750* next = unk_20;
        unk_20 = NULL;
        u32 id = next->unk_04;
        int prev = 0x98;
        if (unk_1C != NULL) {
            unk_1C->vf5(id);
            prev = unk_1C->unk_04;
        }
        next->vf3(prev);
        unk_1C = next;
    }
    if (unk_20 == NULL) {
        unk_1C->vf4(arg);
    }
    func_02091a74(data_020ffc44);
}

#include <nitro/codereset.h>

void Unk_02042aa4::func_020428f0(u32 flags) {
    if (flags & 1) {
        unk_24++;
    }
    if (flags & 2) {
        unk_28++;
    }
    u32 mask = data_020f35e0->unk_3C;
    for (int i = 0; i < unk_10.size(); i++) {
        Unk_02042750* obj = unk_10[i];
        if (obj != NULL && (mask & unk_04[i]) != 0) {
            obj->vf2(flags);
        }
    }
}

void Unk_02042aa4::func_0204288c(u32 flags) {
    if (flags & 1) {
        unk_24--;
    }
    if (flags & 2) {
        unk_28--;
    }
    u32 mask = data_020f35e0->unk_3C;
    for (int i = 0; i < unk_10.size(); i++) {
        Unk_02042750* obj = unk_10[i];
        if (obj != NULL && (mask & unk_04[i]) != 0) {
            obj->vf6(flags);
        }
    }
}
