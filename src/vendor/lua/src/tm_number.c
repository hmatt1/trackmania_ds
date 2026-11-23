/*
** TM: the game's own conversions between strings and numbers (fx32: an int with 12
** fraction bits), which replace sprintf("%.14g") and strtod. Lua calls them through
** lua_number2str (luaV_tostring) and lua_str2number (luaO_str2d), set in tm_prefix.h.
**
** The game's source file and the names of both functions are not known; these are ours.
** In the ROM the object lies between lundump.o and lvm.o. The compiler puts functions out
** in reverse order, so game_str2number is first here and second in the ROM.
**
** - A number prints with at least one fraction digit and at most 5, cut off, not rounded:
**   1 is "1.0", 1.5 is "1.5", 1/3 is "0.33325".
** - A string reads as digits, then a '.' and up to 5 fraction digits; further digits are
**   skipped. There is no sign and no exponent, so "-1" does not read as a number.
*/

#include <stdio.h>

#include "lua.h"


lua_Number game_str2number (const char *s, char **endptr) {
  int whole = 0;
  int frac = 0;
  int scale = 1;
  int n;
  while (*s && *s >= '0' && *s <= '9') {
    whole = whole * 10 + (*s - '0');
    s++;
  }
  if (*s && *s == '.') {
    s++;
    for (n = 0; *s && *s >= '0' && *s <= '9' && n < 5; n++) {
      frac = frac * 10 + (*s - '0');
      scale *= 10;
      s++;
    }
  }
  while (*s && *s >= '0' && *s <= '9')  /* digits past the fifth */
    s++;
  *endptr = (char *)s;
  return (whole << 12) + (frac << 12) / scale;
}


void game_number2str (char *s, lua_Number n) {
  int digits = 5;
  int i;
  char c;
  if (n < 0) {
    n = -n;
    i = snprintf(s, 32, "-%d.", n >> 12);
  }
  else
    i = snprintf(s, 32, "%d.", n >> 12);
  n &= 0xfff;
  if (n == 0 && i < 30) {  /* a whole number: one 0 after the point */
    s[i] = '0';
    s[i + 1] = '\0';
    return;
  }
  while (n != 0 && digits > 0 && i < 31) {
    n *= 10;
    c = '0';  /* '0', then the digit added: '0' + (n >> 12) compiles to other code */
    c += n >> 12;
    s[i++] = c;
    n &= 0xfff;
    digits--;
  }
  s[i] = '\0';
}
