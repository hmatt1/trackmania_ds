// String functions of src/menus/text_table.cpp: 0x0208a344 formats into a buffer (vsnprintf; returns the buffer) and
// 0x0208a388 copies a string.
#ifndef UNK_0208A344_H
#define UNK_0208A344_H

#include <nitro/types.h>

extern "C" {
char* formatString(char* buf, u32 size, const char* fmt, ...);
void copyString(char* dst, const char* src);
}

#endif
