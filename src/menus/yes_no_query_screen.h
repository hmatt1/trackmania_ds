// The yes/no query (YesNoQueryScreen, state 0x51; src/menus/yes_no_query_screen.cpp): the C setters the screens call
// before going to it, and the answer.
#ifndef YES_NO_QUERY_SCREEN_H
#define YES_NO_QUERY_SCREEN_H

#include <nitro/types.h>

extern "C" {
void yesNoQuerySetTargets(s32 yesState, s32 noState);
void yesNoQueryShowTitle(u8 showTitle);
void yesNoQuerySetTitle(const char* text);
void yesNoQueryShowMessage(u8 showMessage);
void yesNoQuerySetMessage(const char* text);
u8 yesNoQueryAnsweredYes();
void yesNoQuerySetFadesWhite(u8 yesFadesWhite, u8 noFadesWhite);
void yesNoQuerySetEditorBackground(u8 editorBackground);
}

#endif
