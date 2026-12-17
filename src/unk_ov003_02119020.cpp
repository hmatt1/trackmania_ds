// Overlay 3, 0x02119020..0x02119374 (.text), 0x02125988..0x02125b38 (.data): one translation unit, Thumb code but the
// copies of the inline vf27 (ARM).
//
// The shop's track lists: three classes derived from the shop lists' base Unk_ov003_02118444
// (src/unk_ov003_0211fbb0.h), one per environment, which 0x02042b70 creates (src/unk_02042a10.cpp):
// Unk_ov003_0211935c (index 0x84, environment 0), Unk_ov003_0211924c (0x85, 1) and Unk_ov003_0211913c (0x86, 2).
// vf25 adds the environment's tracks (progression's tracks whose environment is the list's, the base's vf28 of kind
// 0) and goes back to the shop's environment menu (0x7d); vf27 is the title "ShopTracksButton". vf17 makes the next
// environment the menu state's and goes to its list; vf18 goes to a skin list (0x81..0x83).
// The object starts with the copies of the inline vf27 (ARM), then the Thumb functions in the reverse of their order
// here. The destructors are out of line; their D2 is not used and the link drops it, as the constructors' C2.
// See docs/2026-12-10_object_ov003_02119020_notes.md. Names are placeholders except where the code shows what a thing
// is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "unk_0208a960.h"
#include "unk_02042600.h"

#include <nitro/code32.h>
#include "unk_ov003_0211fbb0.h"
#include <nitro/codereset.h>

// ---- what the unit uses from elsewhere (dsd's names) ----

struct Unk_027e0c00;
extern "C" {
extern Unk_027e0c00* data_027e0c00;

void func_0209763c(int a, int b, int c, int d);
TrackShopEntry* getTrackShopEntry(Progression* s, s32 i);

// data_027e0c00's functions (overlay 3, ARM)
void func_ov003_0211bd18(Unk_027e0c00* o, s32 v);
}

// ---- the unit ----

#include <nitro/code32.h>

struct Unk_ov003_0211935c : Unk_ov003_02118444 {
    Unk_ov003_0211935c();
    virtual ~Unk_ov003_0211935c();
    virtual void vf17();
    virtual void vf18();
    virtual void makeItems(Unk_ov003_0211113c_Items* items, Unk_ov003_0211113c_25* p);
    virtual const char* vf27() { return "ShopTracksButton"; }
};

struct Unk_ov003_0211924c : Unk_ov003_02118444 {
    Unk_ov003_0211924c();
    virtual ~Unk_ov003_0211924c();
    virtual void vf17();
    virtual void vf18();
    virtual void makeItems(Unk_ov003_0211113c_Items* items, Unk_ov003_0211113c_25* p);
    virtual const char* vf27() { return "ShopTracksButton"; }
};

struct Unk_ov003_0211913c : Unk_ov003_02118444 {
    Unk_ov003_0211913c();
    virtual ~Unk_ov003_0211913c();
    virtual void vf17();
    virtual void vf18();
    virtual void makeItems(Unk_ov003_0211113c_Items* items, Unk_ov003_0211113c_25* p);
    virtual const char* vf27() { return "ShopTracksButton"; }
};

#include <nitro/codereset.h>

Unk_ov003_0211935c::Unk_ov003_0211935c() : Unk_ov003_02118444(0x84) {}

Unk_ov003_0211935c::~Unk_ov003_0211935c() {}

void Unk_ov003_0211935c::makeItems(Unk_ov003_0211113c_Items* items, Unk_ov003_0211113c_25* p) {
    Unk_ov003_02118444::makeItems(items, p);
    p->unk_04 = 0x7d;
    s32 n = progression->trackCount;
    for (int i = 0; i < n; i++) {
        if (getTrackShopEntry(progression, i)->environment == 0) {
            vf28(items, 0, i);
        }
    }
}

void Unk_ov003_0211935c::vf18() {
    func_0209763c(0x81, 1, 0, 3);
    goTo(0x55, 2, 0, 0, 1);
}

void Unk_ov003_0211935c::vf17() {
    func_ov003_0211bd18(data_027e0c00, 1);
    func_0209763c(0x85, 1, 0, 3);
    goTo(0x55, 2, 0, 0, 1);
}

Unk_ov003_0211924c::Unk_ov003_0211924c() : Unk_ov003_02118444(0x85) {}

Unk_ov003_0211924c::~Unk_ov003_0211924c() {}

void Unk_ov003_0211924c::makeItems(Unk_ov003_0211113c_Items* items, Unk_ov003_0211113c_25* p) {
    Unk_ov003_02118444::makeItems(items, p);
    p->unk_04 = 0x7d;
    s32 n = progression->trackCount;
    for (int i = 0; i < n; i++) {
        if (getTrackShopEntry(progression, i)->environment == 1) {
            vf28(items, 0, i);
        }
    }
}

void Unk_ov003_0211924c::vf18() {
    func_0209763c(0x82, 1, 0, 3);
    goTo(0x55, 2, 0, 0, 1);
}

void Unk_ov003_0211924c::vf17() {
    func_ov003_0211bd18(data_027e0c00, 2);
    func_0209763c(0x86, 1, 0, 3);
    goTo(0x55, 2, 0, 0, 1);
}

Unk_ov003_0211913c::Unk_ov003_0211913c() : Unk_ov003_02118444(0x86) {}

Unk_ov003_0211913c::~Unk_ov003_0211913c() {}

void Unk_ov003_0211913c::makeItems(Unk_ov003_0211113c_Items* items, Unk_ov003_0211113c_25* p) {
    Unk_ov003_02118444::makeItems(items, p);
    p->unk_04 = 0x7d;
    s32 n = progression->trackCount;
    for (int i = 0; i < n; i++) {
        if (getTrackShopEntry(progression, i)->environment == 2) {
            vf28(items, 0, i);
        }
    }
}

void Unk_ov003_0211913c::vf18() {
    func_0209763c(0x83, 1, 0, 3);
    goTo(0x55, 2, 0, 0, 1);
}

void Unk_ov003_0211913c::vf17() {
    func_ov003_0211bd18(data_027e0c00, 0);
    func_0209763c(0x84, 1, 0, 3);
    goTo(0x55, 2, 0, 0, 1);
}
