// Overlay 3, 0x02118458..0x021189d4 (.text), 0x02125634..0x021257e4 (.data): one translation unit, Thumb code but the
// copies of the inline vf27 (ARM).
//
// The shop's block lists: three classes derived from the main module's Unk_020d0734 (src/unk_020d0734.h), one per
// environment, which 0x02042b70 creates (src/unk_02042a10.cpp): Unk_ov003_021189b4 (index 0x7e, the stadium's
// blocks), Unk_ov003_021187ec (0x7f, the desert's) and Unk_ov003_02118624 (0x80, the rally's). The constructor sets
// the environment (unk_E8); vf25 adds the environment's blocks (progression's count, the base's vf28 of kind 1)
// and goes back to the shop's environment menu (0x7b); vf27 is the title "ShopBlocksButton". vf17 makes the next
// environment the menu state's and goes to its block list; vf18 goes to the screen 0x84..0x86 of the same
// environment.
// The object starts with the copies of the inline vf27 (ARM), then the Thumb functions in the reverse of their order
// here. The destructors are out of line (an implicit one is a copy at the start of the object); their D2 is not used
// and the link drops it, as the constructors' C2.
// See docs/2026-12-10_object_ov003_02118458_notes.md. Names are placeholders except where the code shows what a thing
// is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>
#include <string>
#include <map>

#include "unk_0208a960.h"
#include "unk_020065f0.h"
#include "unk_020559dc.h"
#include "unk_0203df5c.h"
#include "unk_02042600.h"

#include <nitro/code32.h>
#include "unk_ov003_0211fbb0.h"
#include "unk_020d0734.h"
#include <nitro/codereset.h>

// ---- what the unit uses from elsewhere (dsd's names) ----

struct Unk_027e0c00;
extern "C" {
extern Unk_027e0c00* data_027e0c00;

void func_0209763c(int a, int b, int c, int d);

// data_027e0c00's functions (overlay 3, ARM)
void func_ov003_0211bd18(Unk_027e0c00* o, s32 v);
}

// ---- the unit ----

#include <nitro/code32.h>

struct Unk_ov003_021189b4 : Unk_020d0734 {
    Unk_ov003_021189b4();
    virtual ~Unk_ov003_021189b4();
    virtual void vf17();
    virtual void vf18();
    virtual void makeItems(Unk_ov003_0211113c_Items* items, Unk_ov003_0211113c_25* p);
    virtual const char* vf27() { return "ShopBlocksButton"; }
};

struct Unk_ov003_021187ec : Unk_020d0734 {
    Unk_ov003_021187ec();
    virtual ~Unk_ov003_021187ec();
    virtual void vf17();
    virtual void vf18();
    virtual void makeItems(Unk_ov003_0211113c_Items* items, Unk_ov003_0211113c_25* p);
    virtual const char* vf27() { return "ShopBlocksButton"; }
};

struct Unk_ov003_02118624 : Unk_020d0734 {
    Unk_ov003_02118624();
    virtual ~Unk_ov003_02118624();
    virtual void vf17();
    virtual void vf18();
    virtual void makeItems(Unk_ov003_0211113c_Items* items, Unk_ov003_0211113c_25* p);
    virtual const char* vf27() { return "ShopBlocksButton"; }
};

#include <nitro/codereset.h>

Unk_ov003_021189b4::Unk_ov003_021189b4() : Unk_020d0734(0x7e) {
    unk_E8 = 0;
}

Unk_ov003_021189b4::~Unk_ov003_021189b4() {}

void Unk_ov003_021189b4::makeItems(Unk_ov003_0211113c_Items* items, Unk_ov003_0211113c_25* p) {
    Unk_ov003_02118444::makeItems(items, p);
    p->unk_04 = 0x7b;
    s32 n = progression->blockCounts[0];
    for (int i = 0; i < n; i++) {
        vf28(items, 1, i);
    }
}

void Unk_ov003_021189b4::vf18() {
    func_0209763c(0x84, 1, 0, 3);
    goTo(0x55, 2, 0, 0, 1);
}

void Unk_ov003_021189b4::vf17() {
    func_ov003_0211bd18(data_027e0c00, 1);
    func_0209763c(0x7f, 1, 0, 3);
    goTo(0x55, 2, 0, 0, 1);
}

Unk_ov003_021187ec::Unk_ov003_021187ec() : Unk_020d0734(0x7f) {
    unk_E8 = 1;
}

Unk_ov003_021187ec::~Unk_ov003_021187ec() {}

void Unk_ov003_021187ec::makeItems(Unk_ov003_0211113c_Items* items, Unk_ov003_0211113c_25* p) {
    Unk_ov003_02118444::makeItems(items, p);
    p->unk_04 = 0x7b;
    s32 n = progression->blockCounts[1];
    for (int i = 0; i < n; i++) {
        vf28(items, 1, i);
    }
}

void Unk_ov003_021187ec::vf18() {
    func_0209763c(0x85, 1, 0, 3);
    goTo(0x55, 2, 0, 0, 1);
}

void Unk_ov003_021187ec::vf17() {
    func_ov003_0211bd18(data_027e0c00, 2);
    func_0209763c(0x80, 1, 0, 3);
    goTo(0x55, 2, 0, 0, 1);
}

Unk_ov003_02118624::Unk_ov003_02118624() : Unk_020d0734(0x80) {
    unk_E8 = 2;
}

Unk_ov003_02118624::~Unk_ov003_02118624() {}

void Unk_ov003_02118624::makeItems(Unk_ov003_0211113c_Items* items, Unk_ov003_0211113c_25* p) {
    Unk_ov003_02118444::makeItems(items, p);
    p->unk_04 = 0x7b;
    s32 n = progression->blockCounts[2];
    for (int i = 0; i < n; i++) {
        vf28(items, 1, i);
    }
}

void Unk_ov003_02118624::vf18() {
    func_0209763c(0x86, 1, 0, 3);
    goTo(0x55, 2, 0, 0, 1);
}

void Unk_ov003_02118624::vf17() {
    func_ov003_0211bd18(data_027e0c00, 0);
    func_0209763c(0x7e, 1, 0, 3);
    goTo(0x55, 2, 0, 0, 1);
}
