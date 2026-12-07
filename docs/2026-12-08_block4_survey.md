# Block 4 survey: `0x020957d0`..`0x020d37b0` (2026-12-08)

The last range of the main module's `.text` still copied from the ROM: about 254 KB, 1,223 functions in
`dsd-config/arm9/symbols.txt` (ARM `0x1d630` bytes, Thumb `0x209a4`).

## Library or game code?

All of it looks like game code.

- **No matcher names.** The auto matcher ran with every library the project has (NitroSDK, NitroSystem, MSL,
  the CodeWarrior runtime, Lua, zlib, dlmalloc) and named nothing here. The only names are the 48 constructors
  `_ZN<n>Unk_<address>C1Ev` that `0x02042b70` (`src/unk_02042a10.cpp`) calls, given by hand.
- **No library strings.** The ARM9 binary has no `DWC`, `WCM`, `SOC_`, `WM_`, `NitroWiFi`, `SSL` or crypto
  strings, so there is no Wi-Fi library to find. (`MB_` occurs only in MSL/SDK data below `0x020e0000`.)
- **Strings the code loads** are the game's: `"graphics/tracks/%s/..."`, `"scenes/%s/%s/%d.dcsc"`, `".hzc"`,
  `"savescreen"`, `"Saving"`, `"ErrorSaveFailed"`, ...

So nothing in block 4 is linked the vendor way; it is decompiled object by object.

## Shape

- **State classes.** 48 of the classes `0x02042b70` creates (declared in `src/unk_02042aa4.h`, base
  `Unk_02042750`) have their constructor in this range. Each such object typically ends with its class's
  constructor, and its `.data` starts with the class's vtable. The constructor's address marks the end of
  the object's own functions (`windows/unit_bounds.py` puts a `====` line after most of them).
- **ARM and Thumb objects alternate.** Runs of ARM and Thumb functions follow each other; an object is one mode
  except for functions defined inside `code32.h` blocks.
- **Big functions.** `0x020ace10` (ARM, `0x2a1c` bytes), `0x020961ec` (Thumb, `0xf44`, the track/scene loader
  with the `"graphics/tracks/%s/..."` paths), `0x0209da74`..`0x020a7568` (ARM, 165 functions, `0x9af4` bytes,
  the largest run without a constructor), `0x020bab1c`..`0x020bd574` (Thumb, 58 functions), `0x020c7480`..
  `0x020ca34e` (Thumb, 33 functions).

## Order of work

From the low address, one object at a time, as for blocks 1 to 3. The first objects:

| range | mode | what the data shows |
|---|---|---|
| `0x020957d0`..`0x020958a4` | ARM + Thumb | `Unk_02095884` (constructor at its end), `.data` from `0x020e162c` |
| `0x020958a4`..`0x020971c4` | Thumb | the scene/track loader (`".hzc"`, `"graphics"`, `"scenes"`, `"2dmaps"`), `Unk_02097188` |
| `0x020971c4`..`0x02097eb0` | Thumb | the save screen (`"savescreen"`, `"Saving"`, `"Deleting"`, `"ErrorSaveFailed"`), `Unk_02097e6c` |
| `0x02097eb0`.. | ARM | |
