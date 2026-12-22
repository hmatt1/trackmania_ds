// saveScreenStart (src/menus/save_screen.cpp): what SaveScreen (state 0x55) does next (job), the state after it (next)
// and its mode (how); goes to it at once when now is set.
#ifndef SAVE_SCREEN_H
#define SAVE_SCREEN_H

#include <nitro/types.h>

extern "C" void saveScreenStart(s32 next, s32 job, BOOL now, s32 how);

#endif
