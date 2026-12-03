# dlmalloc 2.8.3

Doug Lea's malloc, version 2.8.3 (Thu Sep 22 2005), released to the public domain (see the head of `malloc.c`).

- `malloc.c` is `malloc-2.8.3.c` from https://github.com/DenizThatMenace/dlmalloc at commit
  `09c62f36347776f4216cd347e0a0a6964ea98552` ("Add dlmalloc version 2.8.3"), byte for byte (SHA-1
  `c32dc59d93b42c5dfee01a9369f4c23e01ace86e`). The game did not change it.
- `tm_dlconf.h` is the game's configuration and `tm_prefix.h` the prefix file that includes it (after MSL's
  `ansi_prefix.ARM.h`).
- `libdlmalloc.a` is built by `python windows/build_vendor_libs.py`: mwccarm 1.2 SP3 with zlib's flags except
  `-inline on,auto` (with `noauto` 9 of the 13 functions differ: the ROM has the small static helpers inlined).

In the ROM: `0x0207d01c`..`0x0207ea1c` (13 Thumb functions; the link removed the unused ones, `dlcalloc`,
`dlmemalign`, `dlmalloc_stats`, ...) and `.bss` `0x020fc1c4`..`0x020fc3a8` (`dl_intr`, `mparams`, `_gm_`), linked from the
archive as a complete unit (`windows/source_units.py`), so `ninja check` tests every byte of it.

What shows the configuration:

- **2.8.3, not another version:** `smallbins` is at `_gm_ + 0x24` (2.8.4 added `release_checks` before it), and
  `internal_mallinfo` differs in 2.8.0 to 2.8.2.
- **`USE_DL_PREFIX`:** MSL's own `malloc` and `free` are in the ROM too (`0x0201dc94`, `0x0201dc74`).
- **No locks, no mmap; `MORECORE` is `func_02077218`:** the game's sbrk (`src/unk_020771d0.cpp`), a bump pointer over a
  block of the main arena's heap.
- **`PREACTION`/`POSTACTION`:** `OS_DisableInterrupts`/`OS_RestoreInterrupts`, with the state in `dl_intr`, the first
  item of the object's `.bss`. Defining it in `tm_dlconf.h` puts it there; the name and where the original defined it
  are ours.
- **The failure action is the default:** `errno = ENOMEM` (12) into MSL's `errno` (`0x020ef1a4`), and the checks call
  `abort()` (`0x0201dc30`): no `INSECURE`, no `FOOTERS`.

Callers (`src/unk_020771d0.cpp`): `game_malloc`, `game_realloc`, `game_free`, `operator new`/`delete` (`dlmalloc`,
`dlrealloc`, `dlfree`), `dlmalloc_trim(0)`, and `dlmallinfo().uordblks` for the free size.
