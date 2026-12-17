// 0x0209d39c..0x0209d598 (.text), 0x020e1c24..0x020e1c40 (.data): one translation unit, all ARM code.
//
// Unk_0209d574, the third of the objects behind Unk_02091eb0's interface (src/unk_02091d48.cpp; its number 2).
// Its vf0 sets up the graphics manager (two modes, three colours through slot 48) and the fade; its vf1 stops the
// fade and goes on through data_020f35e0. The functions come in the reverse of their order here, after the class's
// destructor copies.
// Names are placeholders except where the code shows what a thing is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "unk_0203df5c.h"
#include "unk_02046e5c.h"
#include "unk_020f35d0.h"

#include <nitro/code32.h>

// ---- what the unit uses from elsewhere (dsd's names) ----

// Rumble's interface (data_020ffc48), as src/unk_02091efc.cpp declares it.
struct Unk_020e061c_I {
    virtual void vf0(int a);
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
};
extern "C" Unk_020e061c_I* data_020ffc48;

extern "C" {
void audioManagerUnloadSounds(AudioManager* self);
// REVISIT: src/unk_0203d16c.cpp defines these two with no parameter (func_0203d934 is empty); the ROM passes
// audioManager.
void func_0203d934(AudioManager* self);
void audioManagerLoadEditorSounds(AudioManager* self);
}

// ---- the unit ----

// Rumble (data_020ffc48) is used while this is set (as data_020e13c0 in src/unk_02091efc.cpp).
u8 data_020e1c24 = 1;

// The interface of Unk_02091eb0's objects, as src/unk_02091efc.cpp declares it (its vtable and destructor copies
// are that object's, the first in link order).
// REVISIT: a shared header for the interface and its three classes would replace the partial declarations.
struct Unk_02091eb0_Elem {
    u32 unk_04;

    Unk_02091eb0_Elem(u32 n) : unk_04(n) {}
    virtual void vf0() = 0;
    virtual void vf1() = 0;
    virtual ~Unk_02091eb0_Elem() {}
};

struct Unk_0209d574 : Unk_02091eb0_Elem {
    Unk_0209d574();
    virtual void vf0();
    virtual void vf1();
    // REVISIT: inline for the order of its copies (D1, D0 at the start of the object), as in src/unk_02091efc.cpp.
    virtual ~Unk_0209d574() {}
};

Unk_0209d574::Unk_0209d574() : Unk_02091eb0_Elem(2) {}

void Unk_0209d574::vf0() {
    GraphicsManagerBase* g = graphicsManager;
    g->vf2(1);
    g->vf4(1);
    if (data_020e1c24) {
        data_020ffc48->vf0(3);
    }
    Unk_020dd464_7B8 a(0xf6, 0xf6, 0xf6, 0x1000);
    Unk_020dd464_7B8 b(0xa14, 0xa14, 0xa14, 0x1000);
    Unk_020dd464_7B8 c;
    g->vf48(0, 15, a, b, c);
    func_0203d934(audioManager);
    audioManagerLoadEditorSounds(audioManager);
}

void Unk_0209d574::vf1() {
    audioManagerUnloadSounds(audioManager);
    if (data_020e1c24) {
        data_020ffc48->vf1();
    }
    data_020f35e0->func_0203e490(TRUE, 0, 0);
}
