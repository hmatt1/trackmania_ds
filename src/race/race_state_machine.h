// 0x020935ac (another object): takes state 0x23 from stateMachine (StateMachine::getState), keeps its +0x14 in
// +0x10, stores a and b at +0x14/+0x18 and c at +0x20, then switches to it (setNextState).
#ifndef UNK_020935AC_H
#define UNK_020935AC_H

#include <nitro/types.h>

extern "C" void switchMode(int toMode, int nextState, int leaveFromMode);

#endif
