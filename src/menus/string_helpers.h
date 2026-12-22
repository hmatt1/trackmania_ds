// String functions of src/menus/text_table.cpp: 0x0208a344 formats into a buffer (vsnprintf; returns the buffer),
// 0x0208a388 copies a string (strcpy; 0x0208a380 strCopy too), 0x0208a368 compares two (strcmp), 0x0208a390 measures
// one (strlen) and 0x0208a398 upper-cases one in place (a-z and Latin-1's accented letters).
#ifndef UNK_0208A344_H
#define UNK_0208A344_H

#include <nitro/types.h>

extern "C" {
char* formatString(char* buf, u32 size, const char* fmt, ...);
void copyString(char* dst, const char* src);
void strCopy(char* dst, const char* src);
int compareStrings(const char* a, const char* b);
u32 stringLength(const char* str);
char* toUpperLatin1(char* str);
}

#endif
