// saveScreenShowResult (src/menus/save_screen_show_result.cpp): SaveScreen's job 5, showing a save's result (the error
// texts), then the state next.
#ifndef SAVE_SCREEN_SHOW_RESULT_H
#define SAVE_SCREEN_SHOW_RESULT_H

#include <nitro/types.h>

extern "C" void saveScreenShowResult(s32 result, BOOL now, s32 next, s32 how);

#endif
