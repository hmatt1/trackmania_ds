// The message box (overlay 3's MessageScreen, index 0x96): the C setters the screens call before going to it.
// src/overlay3/message_screen.cpp has the class and says what each one sets.
#ifndef MESSAGE_SCREEN_H
#define MESSAGE_SCREEN_H

#include <nitro/types.h>

extern "C" {
void messageScreenSetNext(s32 next, u8 flag);
void messageScreenShowTitle(u8 showTitle);
void messageScreenSetTitleByName(const char* name);
void messageScreenSetTitle(const char* text);
void messageScreenShowText(u8 showText);
void messageScreenSetTextByName(const char* name);
void messageScreenSetText(const char* text);
void messageScreenShowLine1(u8 showLine1);
void messageScreenSetLine1ByName(const char* name);
void messageScreenSetLine1(const char* text);
void messageScreenShowLine2(u8 showLine2);
void messageScreenSetLine2ByName(const char* name);
void messageScreenSetLine2(const char* text);
void messageScreenSetTextCentered(u8 textCentered);
}

#endif
