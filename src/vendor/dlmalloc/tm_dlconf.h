/* The game's configuration of dlmalloc 2.8.3 (malloc.c, unchanged). windows/build_vendor_libs.py compiles malloc.c
   with tm_prefix.h, which includes MSL's ansi_prefix.ARM.h and then this file. Everything not set here is
   dlmalloc's default: no FOOTERS, no INSECURE (the checks call abort()), no MSPACES, 8-byte alignment, a contiguous
   MORECORE, 64 KiB granularity, a 2 MiB trim threshold, 4096-byte pages, and errno = ENOMEM on failure (MSL's errno).
   What shows each setting is in README.md. */
#ifndef TM_DLCONF_H
#define TM_DLCONF_H

#include <stddef.h>

/* dl-prefixed names: MSL's own malloc and free are in the ROM as well (0x0201dc94, 0x0201dc74). */
#define USE_DL_PREFIX 1
#define USE_LOCKS 0
#define HAVE_MMAP 0
#define HAVE_MREMAP 0

/* Headers MSL does not have. */
#define LACKS_UNISTD_H 1
#define LACKS_SYS_PARAM_H 1
#define LACKS_SYS_MMAN_H 1
#define LACKS_STRINGS_H 1
#define LACKS_SYS_TYPES_H 1
#define LACKS_FCNTL_H 1
#define LACKS_TIME_H 1

/* The game's sbrk: a bump pointer over one block taken from the main arena's heap (src/unk_020771d0.cpp). */
extern void* func_02077218(int size);
#define MORECORE func_02077218

/* The lock: interrupts off around each call. The saved state is a global of this file, the first item of its .bss
   (0x020fc1c4, before mparams and _gm_). Its name is ours; NitroSDK's OSIntrMode is a BOOL. */
typedef int OSIntrMode;
extern OSIntrMode OS_DisableInterrupts(void);
extern OSIntrMode OS_RestoreInterrupts(OSIntrMode state);
OSIntrMode dl_intr;
#define PREACTION(M) ((dl_intr = OS_DisableInterrupts()), 0)
#define POSTACTION(M) OS_RestoreInterrupts(dl_intr)

#endif
