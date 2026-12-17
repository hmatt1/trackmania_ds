// 0x0209342c..0x020935ac (.text), 0x020e146c..0x020e1490 (.data), 0x020ffc54..0x020ffc58 (.bss): one translation
// unit. All of it is ARM code.
//
// Unk_02093554, one of the classes 0x02042b70 creates (src/unk_02042a10.cpp, its index 0x23). Its vf4 runs once
// when its count reaches 1: it switches the list of three objects (data_020ffc54, created on first use) from the
// object unk_10 names to the one unk_14 names. The functions come in the reverse of their order here.
// Names are placeholders except where the code shows what a thing is.
#include <nitro/types.h>
#include <vector>

#include "unk_02042750.h"
#include "unk_02042aa4.h"
#include "unk_0203df5c.h"

#include <nitro/code32.h>

// ---- what the unit uses from elsewhere ----

// src/unk_02091d48.cpp has its functions.
struct Unk_02091eb0_Elem;
struct Unk_02091eb0 {
    std::vector<Unk_02091eb0_Elem*> unk_04;

    Unk_02091eb0();
    virtual ~Unk_02091eb0();
    void func_02091d64(int i);
    void func_02091d48(int i);
};

// ---- the unit ----

// The list of three objects, created on first use (0x02096558 reads it too).
Unk_02091eb0* data_020ffc54;

static inline Unk_02091eb0* func_getList() {
    if (data_020ffc54 == 0) {
        data_020ffc54 = new Unk_02091eb0();
    }
    return data_020ffc54;
}

struct Unk_02093554 : GameState {
    s32 unk_10;
    s32 unk_14;
    s32 unk_18;
    s32 unk_1C;
    u8 unk_20;

    Unk_02093554();
    virtual void enter(int arg);
    virtual void update(int arg);
    virtual void leave(int arg);
    // REVISIT: inline only for the order of its copies (D1, D0 at the start of the object, as in the ROM).
    virtual ~Unk_02093554() {}
};

Unk_02093554::Unk_02093554() : GameState(0x23, -1) {
    unk_10 = 4;
    unk_14 = 4;
    unk_18 = 5;
    unk_1C = 0;
    unk_20 = 1;
}

void Unk_02093554::enter(int arg) {
    unk_1C = 0;
}

void Unk_02093554::update(int arg) {
    if (unk_1C++ != 1) {
        return;
    }
    if (unk_10 != 4 && unk_20) {
        func_getList()->func_02091d48(unk_10);
    }
    func_getList()->func_02091d64(unk_14);
    stateMachine->setNextState(unk_18);
    unk_10 = unk_14;
}

void Unk_02093554::leave(int arg) {}
