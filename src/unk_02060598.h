// Unk_02060598_Obj: a counted object holding a lua_State (src/unk_02053a68.cpp has its functions; 0x02060598 makes
// it, runs a buffer with func_02053ab0 and keeps it in an Unk_02060598_Ptr). unk_0C: whether it closes L; unk_18:
// objects it deletes when it closes.
#ifndef UNK_02060598_H
#define UNK_02060598_H

#include <nitro/types.h>
#include <list>

#include "unk_020065f0.h"
#include "unk_020069b8.h"
#include "unk_02053a78.h"

struct lua_State;

// What 0x02053ab0 runs: unk_14/unk_18 the buffer and its size, unk_04 its name.
struct Unk_02053ab0_Arg {
    u32 unk_00;
    Unk_02044310 unk_04;
    u8 unk_08[0xc];
    const char* unk_14;
    u32 unk_18;
};

// The objects in unk_18: only their virtual destructor is known.
struct Unk_02060598_Item {
    virtual ~Unk_02060598_Item();
};

struct Unk_02060598_Obj : Unk_020065f0 {
    lua_State* L;
    u8 unk_0C;
    u32 unk_10;
    u8 unk_14;
    std::list<Unk_02060598_Item*> unk_18;

    Unk_02060598_Obj();
    virtual ~Unk_02060598_Obj();
    void func_02053a6c();
    Unk_02053a78 getGlobal(const char* name);   // lua_gettable(L, LUA_GLOBALSINDEX)
    BOOL func_02053ab0(Unk_02053ab0_Arg* arg);
    void func_02053b04();
};

#endif
