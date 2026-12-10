# The rest of DTCM (2026-12-10)

DTCM is `0x027e0000..0x027e0c20`: `.data` `0x027e0000..0x027e03e0`, `.bss` `0x027e03e0..0x027e0c20`
(`dsd-config/arm9/dtcm/delinks.txt`). This pass took the ranges no unit covered and gave each an owner where the
evidence allows.

## How DTCM is ordered

`ARM9-TS.lsf`'s `Autoload DTCM` is `Object * (.dtcm)`, and the clone boot template
(`src/vendor/NitroSDK/include/nitro/specfiles/2.x/ARM9-TS-cloneboot-C.lcf.template`) writes each section kind for
`*`: every object's `.dtcm` (`.dtcm.bss` for the `.bss` block) in link order. So DTCM's parts come in the order of
their objects in the link, the same order as their `.text` in the static module (libraries included: `os_irqtable`,
`unzip`, then the game; `libnnsg3d`'s `anm`, `glbstate`, `sbc`, ... between `unk_02081fd0` and `unk_02088700`).

`*` also matches the overlays' objects: an overlay object's `.dtcm.bss` lands in the static module's DTCM, at the
overlay object's place in the link order. The game's link order mixes overlay objects in with the static module's
(the ITCM shows it too: overlay 2's `func_01fff43c` and `func_01fffa74` follow `unk_020a0350`'s ITCM code).

Both blocks end with `. = ALIGN(32)` in the template (`SDK_AUTOLOAD_DTCM_DATA_END`, `SDK_AUTOLOAD_DTCM_BSS_END`).

## The singleton pointers stand with their classes

NitroMain (`src/unk_02003000.cpp`) creates four objects and keeps them in DTCM pointers; none of the pointers is
NitroMain's (its `.dtcm.bss` is `0x027e0480..0x027e049c`). Each stands right where its class's own file stands in
the link:

| Pointer | Class | Class's file (its vtable / constructor) | That file's DTCM neighbour |
|---|---|---|---|
| `0x027e04a0` | `Unk_020dd464` (graphics manager) | `unk_02046e5c.o` | its `.dtcm.bss` follows at `0x027e04a4` |
| `0x027e0504` | `Unk_02053780` (pad and touch panel) | `unk_02053314.o`, the object right after `unk_02046e5c.o` | between `unk_02046e5c`'s and `unk_02060e30`'s |
| `0x027e0508` | `Unk_020ded30` (sound) | `unk_02060e30.o` (vtable `0x020ded30`) | its pool follows at `0x027e050c` |
| `0x027e088c` | `Unk_020dee90` | `unk_02063748.o` (vtable `0x020dee90`), the object right after `unk_02060e30.o` | right after `unk_02060e30`'s pool |

The tail (`0x027e0ba4..0x027e0c04`) shows the same rule across the overlays. `src/unk_02091efc.cpp` creates and
deletes six pointers and `src/unk_02092e38.cpp` two, but each pointer's address follows its class's constructor:

| Pointer | Constructor | Module |
|---|---|---|
| `0x027e0ba4` | `0x020a7568` | static (`unk_020a7318.o`) |
| `0x027e0ba8` | `0x020aa654` | static (`unk_020aa35c.o`) |
| `0x027e0bac` | `0x0211df14` | overlay 2 |
| `0x027e0bb0` | `0x0211e95c` | overlay 2 |
| `0x027e0bb4` | `0x021203cc` | overlay 2 |
| `0x027e0bb8` | `0x02122c54` | overlay 2 |
| `0x027e0bbc..0x027e0bfc` | (eight 8-byte `Unk_Vec2`, constructed by overlay 3's `__sinit_ov003_02121970`) | overlay 3 |
| `0x027e0bfc` | `0x02115f58` | overlay 3 |
| `0x027e0c00` | `0x0211bd40` | overlay 3 |

Ascending in each module, the static module's first, overlay 2's, then overlay 3's: the order of their files in the
link. The creators' own objects (`unk_02091efc.o`, `unk_02092e38.o`, adjacent in the link) could not hold
`0x027e0ba4..0x027e0c04` anyway: overlay 3's `Unk_Vec2`s sit between the two groups. So the source defines each
pointer in its class's file (`// REVISIT:` there: read from the order, not shown).

## The ranges

| Range | Owner | Evidence | Linked |
|---|---|---|---|
| `.data` `0x027e03d8..0x027e03e0` | none: padding | zero; nothing refers to it; `nsbca.o`'s `.rodata` (the 36-byte rotation index table) ends at `0x027e03d8` and the template aligns the block's end to 32 (`0x3e0` = 31 * 32) | no (dsd's gap object holds the zeros) |
| `.bss` `0x027e049c..0x027e04a4` | `unk_02046e5c.o` | `0x027e049c` (u8) is the mirror flag its frame code (`func_01ff897c`, ITCM) sets from `Unk_020dd464::unk_05`; `0x027e04a0` is NitroMain's `Unk_020dd464*`, its class's file. Sizes 1, 4, then the object's own 12 (destructor chain) and 0x54: the size sort's order. Not NitroMain's (its u8 would come before its words) | yes; the nine 4-byte zero temporaries in `.data` (`0x020dd440..0x020dd460`) reshuffled and `func_tables_standin`'s order was inverted again in one step |
| `.bss` `0x027e0504..0x027e0508` | `unk_02053314.o` | `Unk_02053780*` (NitroMain's): its class's file, the object right after `unk_02046e5c.o`; `0x027e0508` is `unk_02060e30.o`'s (below), and the objects between (`unk_0205383c` .. `unk_02060598`) show no tie to it | yes |
| `.bss` `0x027e0508..0x027e050c` | `unk_02060e30.o` | `Unk_020ded30*` (NitroMain's, `unk_02063748.cpp` reads it): its class's file; a 4-byte item before the object's 0x380-byte pool, as the size sort puts it | yes |
| `.bss` `0x027e088c..0x027e0890` | `unk_02063748.o` | `Unk_020dee90*` (NitroMain's): its class's file, the object right after `unk_02060e30.o`, whose pool ends at `0x027e088c`; nothing between the two objects | yes (a 4-byte item next to the DTCM `.data` arrays; no other item moved) |
| `.bss` `0x027e089c..0x027e08a4` | | | |
| `.bss` `0x027e0b40..0x027e0ba4` | | | |
| `.bss` `0x027e0ba4` | `unk_020a7318.o` | table above | yes |
| `.bss` `0x027e0ba8` | `unk_020aa35c.o` | table above | yes |
| `.bss` `0x027e0bac..0x027e0bbc` | four overlay 2 objects | table above | no: overlay 2 is not built from source |
| `.bss` `0x027e0bbc..0x027e0bfc` | an overlay 3 object | `__sinit_ov003_02121970` (overlay 3's `.init`) constructs all eight; `func_ov003_0210469c` passes them as positions to `func_02090de8` | no: overlay 3 is not built from source |
| `.bss` `0x027e0bfc..0x027e0c04` | overlay 3 objects | table above | no |
| `.bss` `0x027e0c04..0x027e0c20` | none: padding | `0x027e0c00` is a pointer; the template aligns the block's end to 32 (`0xc20` = 97 * 32), and `SDK_SECTION_ARENA_DTCM_START` is `0x027e0c20` | no |
