// 0x020052c8..0x020052cc: an object of its own, linked before src/race/race_state.cpp (whose functions all come after
// its vtable's inline copies). ARM code.
#include <nitro/code32.h>

// Empty. NitroMain (0x02003000) calls it first.
extern "C" void func_020052c8(void) {
}
