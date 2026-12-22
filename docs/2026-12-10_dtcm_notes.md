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

NitroMain (`src/core/nitro_main.cpp`) creates four objects and keeps them in DTCM pointers; none of the pointers is
NitroMain's (its `.dtcm.bss` is `0x027e0480..0x027e049c`). Each stands right where its class's own file stands in
the link:

| Pointer | Class | Class's file (its vtable / constructor) | That file's DTCM neighbour |
|---|---|---|---|
| `0x027e04a0` | `Unk_020dd464` (graphics manager) | `unk_02046e5c.o` | its `.dtcm.bss` follows at `0x027e04a4` |
| `0x027e0504` | `Unk_02053780` (pad and touch panel) | `unk_02053314.o`, the object right after `unk_02046e5c.o` | between `unk_02046e5c`'s and `unk_02060e30`'s |
| `0x027e0508` | `Unk_020ded30` (sound) | `unk_02060e30.o` (vtable `0x020ded30`) | its pool follows at `0x027e050c` |
| `0x027e088c` | `Unk_020dee90` | `unk_02063748.o` (vtable `0x020dee90`), the object right after `unk_02060e30.o` | right after `unk_02060e30`'s pool |

The tail (`0x027e0ba4..0x027e0c04`) shows the same rule across the overlays. `src/core/in_game_mode.cpp` creates and
deletes six pointers and `src/core/front_end_mode.cpp` two, but each pointer's address follows its class's constructor:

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
| `.bss` `0x027e0504..0x027e0508` | `unk_02053314.o` | `Unk_02053780*` (NitroMain's): its class's file, the object right after `unk_02046e5c.o`; `0x027e0508` is `unk_02060e30.o`'s (below). NitroMain is its only user, so nothing ties it to another object between the two | yes |
| `.bss` `0x027e0508..0x027e050c` | `unk_02060e30.o` | `Unk_020ded30*` (NitroMain's, `unk_02063748.cpp` reads it): its class's file; a 4-byte item before the object's 0x380-byte pool, as the size sort puts it | yes |
| `.bss` `0x027e088c..0x027e0890` | `unk_02063748.o` | `Unk_020dee90*` (NitroMain's): its class's file, the object right after `unk_02060e30.o`, whose pool ends at `0x027e088c`; nothing between the two objects | yes (a 4-byte item next to the DTCM `.data` arrays; no other item moved) |
| `.bss` `0x027e089c..0x027e08a4` | `unk_02078244.o` (owner picked, not shown: 2026-12-17) | two u32 per-engine flags (`089c` sub, `08a0` main): a whole OBJ palette taken, 1 by a 2D sprite context (`unk_02081fd0.cpp`, with `func_02078244(slots, 1)`), 2 by the graphics manager's `vf72` (an `.nclr` from the table `Unk_020f56dc`), 0 when given back. The link order allows any object between `unk_02071d9c.o` and `sbc_tm.o` (`unk_02071d9c` .. `unk_020fc3f0`, or an overlay object placed there); nothing in the code shows which. Picked by topic: `unk_02078244.o` holds the palette slots (`Unk_0207841c`). Other candidates were `unk_0207a1a4.o` (the `.nclr` objects), `unk_0207a4c0.o` (OBJ VRAM allocators), and `unk_02071d9c.o` by place | yes: a placeholder `dtcm/unk_02078244_dtcm.o` and a `replace` line; defined main first, because in address order the size sort swaps them (`// REVISIT:`) |
| `.bss` `0x027e0b40..0x027e0ba4` | `unk_02088b78.o` (owner picked, not shown: 2026-12-17) | `0b40` (4: the model source the 3D context's ITCM draw code sets; the light objects' ITCM code, `unk_02088b78.o`, reads its bytes), `0b44` and `0b74` (two `MtxFx43`, 0x30 each, the 3D context's ITCM draw code's): sizes 4, 0x30, 0x30, one object's size-sorted `.bss`. The link order allows any object after `libnnsg3d`'s `sbc.o` and before `unk_020a7318.o` (`unk_02088700` .. `unk_020a7228`, or an overlay object placed there). Not `unk_02071d9c.o`'s (before `libnnsg3d`). `unk_02088b78.o` is the only object in range that refers to any of them | yes: a placeholder `dtcm/unk_02088b78_dtcm.o` and a `replace` line; defined in address order, no steering |
| `.bss` `0x027e0ba4` | `unk_020a7318.o` | table above | yes |
| `.bss` `0x027e0ba8` | `unk_020aa35c.o` | table above | yes |
| `.bss` `0x027e0bac..0x027e0bbc` | `unk_ov002_0211d9b0.o` (`0bac`), `unk_ov002_0211e7ac.o` (`0bb0`), `unk_ov002_0211fa40.o` (`0bb4`, the players manager), `unk_ov002_02120bf4.o` (`0bb8`, the track scene manager) | table above | yes (`0bb4`, `0bb8`: 2026-12-16; in `0x02120bf4` the pointer defined after the surface-name stand-in, now one array of twelve, keeps the three 8-byte `.rodata` tables in order) |
| `.bss` `0x027e0bbc..0x027e0bfc` | `unk_ov003_0210435c.o` (the language select) | `__sinit_ov003_02121970` (overlay 3's `.init`) constructs all eight; `func_ov003_0210469c` (its vf8) passes them as positions to `func_02090de8` | yes (2026-12-10): two arrays, the US region's three and the others' five (`docs/2026-12-10_object_ov003_0210435c_notes.md`) |
| `.bss` `0x027e0bfc..0x027e0c04` | `unk_ov003_02115570.o` (`0bfc`, the backgrounds' cross-fader), `unk_ov003_0211bc88.o` (`0c00`, the menu state) | table above | yes (2026-12-16) |
| `.bss` `0x027e0c04..0x027e0c20` | none: padding | `0x027e0c00` is a pointer; the template aligns the block's end to 32 (`0xc20` = 97 * 32), and `SDK_SECTION_ARENA_DTCM_START` is `0x027e0c20` | yes: inside the range of `unk_ov003_0211bc88`'s placeholder (`0x027e0c00..0x027e0c20`); the template's `ALIGN(32)` makes it |

## For the next worker

- `0x027e0bac..0x027e0c20` is linked from source (2026-12-16): each overlay object has a `.dtcm.bss` placeholder in
  `dsd-config/arm9/dtcm/delinks.txt` and a `replace` line in `dsd-config/arm9/lcf_symbols.txt`, as the static
  module's.
- `0x027e089c..0x027e08a4` and `0x027e0b40..0x027e0ba4` are linked from picked owners (2026-12-17): a runtime trace
  and the relocations did not show their objects. Revisit them if a string, a recording of who writes them first, or the original layout of the light objects' and palette code turns up.
- Adding a data item to a unit reshuffles its equal-sized items (the size sort): in `unk_02046e5c.cpp`
  `func_tables_standin`'s order had to be inverted again; in the other five units nothing moved.
- 2026-12-17 (REVISIT batch V5): no owner above could be decided; each choice links to the same bytes, so only the
  original's source or map would decide. The candidate sets, now in the source's `REVISIT`s, are narrower or wider
  than the table says in three places: `0x027e089c..0x027e08a4` cannot be `sbc_tm.o`'s (its 1-byte
  `data_027e08a4` would sort before them) but can be `unk_02071d9c.o`'s (its three DTCM words are 4 bytes too);
  `0x027e088c` can be any object from `unk_02063748.o` to `unk_02071d9c.o`; and in the tail, one object could hold
  all of `0x027e0ba4..0x027e0bb8`: their creator `unk_02091efc.o`, or overlay 2's RaceTrack object, which the ITCM
  places after `unk_020a0350.o` (its ITCM part `src/race/update_race.cpp`, `updateRace`, uses all of them but `0bb0`).
  Either would give the pointers' order (by their constructors' modules and addresses) only by the size sort's
  chance order of equal-sized items, which is what the class-file reading explains.
