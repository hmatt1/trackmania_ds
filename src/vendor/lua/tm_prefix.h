/* ansi_prefix.ARM.h plus the stdio file functions the decompiled MSL headers (tiny I/O) leave out. */
#include "ansi_prefix.ARM.h"
#include <stdio.h>
FILE *fopen(const char *, const char *);
FILE *freopen(const char *, const char *, FILE *);
FILE *tmpfile(void);
int fclose(FILE *);
/* integer Lua: the number type and the macros that would still use double */
#define LUA_NUMBER int
#define LUA_NUMBER_SCAN "%d"
#define LUA_NUMBER_FMT "%d"
/* the game's own conversions between strings and fx32 (src/tm_number.c; names ours) */
int game_str2number(const char *s, char **p);
#define lua_str2number(s,p) game_str2number((s), (p))
void game_number2str(char *s, int n);
#define lua_number2str(s,n) game_number2str((s), (n))
/* the game's allocator: in the ROM luaM_realloc calls the stubs at 0x02077208 and 0x02077200, not MSL's
   realloc and free (MSL's free is at 0x0201dc74). lmem.c has these two macros for it. Names ours. */
void *game_realloc(void *block, unsigned size);
void game_free(void *block);
#define l_realloc(b,os,s) game_realloc((b), (s))
#define l_free(b,os) game_free(b)
