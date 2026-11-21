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
int game_str2number(const char *s, char **p);  /* the game's own, 2 arguments (name unknown) */
#define lua_str2number(s,p) game_str2number((s), (p))
