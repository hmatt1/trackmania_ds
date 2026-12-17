// 0x020cde64..0x020cdfec (.text), 0x020e4c9c..0x020e4cf4 (.data): one translation unit, all ARM code.
//
// Unk_020cdfa4, one of the classes 0x02042b70 creates (src/unk_02042a10.cpp, its index 0x73), derived from
// GameState (src/unk_02042750.h). Its vf3 with 0x51 or 0x72 goes back to the object at unk_10 (0x98 at first);
// with another index it keeps that index in unk_10, sets the texts "CustomDataSaveGhostTitle" and
// "CustomDataSaveNewGhostMsg" through the base MenuScreen's object's functions at 0x020bd640..0x020bd744, and
// goes to object 0x51. func_020cdf80 sets unk_14 of the instance 0x02042aa4 holds (0x020ca5a0 calls it). The
// destructor's copies come first, then the functions in the reverse of their order here.
// Names are placeholders except where the code shows what a thing is.
#include <nitro/types.h>

#include "unk_02042750.h"
#include "unk_02042aa4.h"

#include <nitro/code32.h>

// ---- what the unit uses from elsewhere (dsd's names) ----

extern "C" {
BOOL func_020bd698();
void func_020bd718(const char* s);
void func_020bd744(int a);
void func_020bd6c0(const char* s);
void func_020bd6f4(int a);
void func_020bd640(int a);
}

// ---- the unit ----

struct Unk_020cdfa4 : GameState {
    s32 unk_10;
    s32 unk_14;

    Unk_020cdfa4();
    // REVISIT: inline for the order of its copies (D1, D0 at the start of the object), as in src/unk_02091efc.cpp.
    virtual ~Unk_020cdfa4() {}
    virtual void enter(int arg);
    virtual void update(int arg);
    virtual void leave(int arg);

    static void func_020cdf80(s32 v);
};

Unk_020cdfa4::Unk_020cdfa4() : GameState(0x73, 2), unk_10(0x98), unk_14(-1) {}

void Unk_020cdfa4::func_020cdf80(s32 v) {
    ((Unk_020cdfa4*)stateMachine->getState(0x73))->unk_14 = v;
}

void Unk_020cdfa4::enter(int arg) {
    if (arg == 0x51) {
        if (func_020bd698()) {
            unk_14 = -1;
        }
        stateMachine->setNextState(unk_10);
        return;
    }
    if (arg == 0x72) {
        if (unk_14 != -1) {
            unk_14 = -1;
        }
        stateMachine->setNextState(unk_10);
        return;
    }
    unk_10 = arg;
    unk_14 = -1;
    func_020bd718("CustomDataSaveGhostTitle");
    func_020bd744(1);
    func_020bd6c0("CustomDataSaveNewGhostMsg");
    func_020bd6f4(1);
    func_020bd640(1);
    stateMachine->setNextState(0x51);
}

void Unk_020cdfa4::leave(int arg) {}

void Unk_020cdfa4::update(int arg) {
    stateMachine->setNextState(0x72);
}
