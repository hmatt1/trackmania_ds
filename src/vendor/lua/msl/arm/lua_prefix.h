/* ansi_prefix.ARM.h plus the stdio file functions the decompiled MSL headers (tiny I/O) leave out. */
#include "ansi_prefix.ARM.h"
#include <stdio.h>
FILE *fopen(const char *, const char *);
FILE *freopen(const char *, const char *, FILE *);
FILE *tmpfile(void);
int fclose(FILE *);
