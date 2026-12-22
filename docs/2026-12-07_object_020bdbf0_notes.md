# The race result screens (`0x020bdbf0`..`0x020c2054`)

Mapped 2026-12-07. Linked 2026-12-07 as `src/menus/race_result_screens.cpp` (all 92 functions; the draft is removed).
The vtables are `_ZTV12<class>` in `symbols.txt`, loaded with `add:0x8` in `relocs.txt`.

## Bounds

The survey's range `0x020bdbf0`..`0x020c2230` holds two objects:

- **`0x020bdbf0`..`0x020c2054`, this one**: Thumb with some ARM copies, `.data` `0x020e3500`..`0x020e3b78`, `.rodata`
  `0x020db5ac`..`0x020db5bc` (a 16-byte table `{0, 4, 6, 10}`), no `.bss` of its own.
- `0x020c2054`..`0x020c2230`: the clear-all query screen `Unk_020c2218` (index 0x6a), its own vtable (`0x020e3b78`) and
  string pool. Linked separately (`src/menus/clear_all_query_screen.cpp`).

`.data`, in order: the nine vtables (`0x020e3500`..`0x020e3938`, 0x78 bytes each, 28 slots of `Unk_020bb914`), a 4-byte
`-4` (`data_020e3938`), `"Memory allocation failure"` (`0x020e393c`, an `allocate` string, so the file has a
`std::vector` or tree template copy that allocates), then one string pool `0x020e3958`..`0x020e3b77` ending with
`"vector length error"`.

## Classes

All derive from one abstract base (named here `Unk_020e38c0` after its vtable; slot 15 is pure), which derives from
`Unk_020bb914` (`src/menus/menu_screen.h`). The base adds (its constructor is inlined into each derived constructor):

| offset | what |
|---|---|
| `0xB4` | `u8`, set to 1 by the constructor; vf5 toggles it from `0xB5` |
| `0xB5` | `u8`, cleared by vf3 |
| `0xB8` | `s32`, set to -1 |
| `0xBC`, `0x110`, `0x164` | three of overlay 2's 0x54-byte counters (`Unk_ov002_0210f04c`, constructor 0x0210f04c, destructor 0x0210efa0; declared in `src/hud/network_panel.cpp`) |

Derived classes, in address order (the constructor ends each class's functions; vtable start is the `_ZTV` address):

| class (ctor) | index | vtable | D1 / D0 | own virtuals |
|---|---|---|---|---|
| `Unk_020be9b8` | 0x31 | `0x020e36e0` | `0x020bdfd0` / `0x020be04c` | vf4 `be300`, vf11 `be26c`, vf15 `be9b0`, vf21 `be16c` (ARM), vf22 `be178` (ARM), vf25 `be284`, vf26 `be3cc` (0x5e4), vf27 `be334`; helper `be184` (vf11, vf25) |
| `Unk_020bef3c` | 0x32 | `0x020e3758` | `0x020bdf08` / `0x020bdf68` | vf4 `bec1c`, vf9 `bea60`, vf15 `bee4c`, vf25 `beacc`, vf26 `bec90`, vf27 `bec50` |
| `Unk_020bf250` | 0x30 | `0x020e3500` | `0x020bde84` / `0x020bdec4` | vf9 `bef98`, vf15 `befd8`, vf26 `bf08c` |
| `Unk_020bf4a0` | 0x2f | `0x020e3668` | `0x020bdd7c` / `0x020bddbc` | vf5 `bf2a0`, vf15 `bf3dc` |
| `Unk_020bf780` | 0x2e | `0x020e37d0` | `0x020bdcf8` / `0x020bdd38` | vf5 `bf4f0`, vf15 `bf66c` |
| `Unk_020bf804` | 0x2d | `0x020e3578` | `0x020bde00` / `0x020bde40` | vf11 `bf7d0`, vf15 `bf7ec`, vf21 `be15c` (ARM, 0), vf22 `be164` (ARM, 0) |
| `Unk_020bfb78` | 0x2c | `0x020e35f0` | `0x020bdc74` / `0x020bdcb4` | vf5 `bf858`, vf15 `bfa60`, vf23 `be150` (ARM, `"HUD/cell/HUD_UI_palette"`) |
| `Unk_020bfee4` | 0x2b | `0x020e3848` | `0x020bdbf0` / `0x020bdc30` | vf5 `bfbcc`, vf15 `bfdcc` |
| base `Unk_020e38c0` | — | `0x020e38c0` | `0x020be0d0` / `0x020be10c` (ARM) | vf3 `c14c8`, vf5 `c141c`, vf25 `c13f8`, vf26 `c1248` |

The base's other functions (`0x020bff34`..`0x020c13f8`) are called only from this object: `bff34` (from be3cc,
bec90), `c0020` (from vf26), `c0ec4` (from vf26) and what it calls (`c011c`, `c0260`, `c02f0`, `c089c` with `c04d0`,
`c0604`, `c0664`, `c06c4`, then `c0914`, `c09fc`, `c0a94`, `c0b24`). `0x020c151c`..`0x020c2054` look like a
tree's template code (`c151c` calls itself; `c16a8`, `c16cc` and `c151c` are called from be3cc and `c04d0`), with
small helpers `c1bb0`..`c1f2c` and `c2014`.

Notable strings: `"NetClientResult"`, `"NextRaceButton"`, `"MainMenuButton"`, `"HotSeat*"`, `"RetryButton"`,
`"ViewReplayButton"`, `"NextPlatformButton"`, `"ChangeTrackButton"`, `"NextPuzzleButton"`, `"ModifyPuzzleButton"`,
`"Difficulty*"`, `"PuzzleMode"`, `"PlatformMode"`, `"UnlockRaces"`, `"UnlockChallenges"`, `"%uc"`, `"%u"`,
`"AuthorMedalAwarded"`, `"%d"`, `"RaceResultsTitle"`, `"PointsResult"`.

## Order of the object's code

D1/D0 of the eight derived classes first (Thumb: bfee4's, bfb78's, bf780's, bf4a0's, bf804's, bf250's, bef3c's,
be9b8's), then the base's D1/D0 (ARM), then the ARM inline virtuals (bfb78 vf23, bf804 vf21/vf22, be9b8 vf21/vf22),
then each class's functions ending with its constructor (be9b8, bef3c, bf250, bf4a0, bf780, bf804, bfb78, bfee4),
then the base's functions, then the template copies. The ARM copies mean the class bodies are read in ARM mode
(as for the keyboard's key class, `src/menus/on_screen_keyboard.cpp`); the derived D1/D0 being Thumb means their destructors are
generated (implicit) at a Thumb place.

## State per function

92 functions; all 92 match . Everything is written. The base's helpers need `#pragma auto_inline off` (REVISIT in the draft): the ROM calls even the
ones with one caller. The MSL copies (`0x020c151c`..`0x020c2014`) come from `std::vector<Unk_020bdbf0_Rank>` and
`std::sort` with `Rank::operator<` (by time while `unk_10` is set, else by `unk_00` descending). vf26 sets `unk_10`
to `!idle`, so the ranking is by points in the idle state and by time otherwise.

Solved:

- `0x020bef98` (Unk_020bf250::vf9): the ROM's store of `unk_928` is unconditional; only the `n++` sits in the
  `if`. With the store inside the `if` the compiler forms the field address once (7 rows).
- `0x020be3cc` (Unk_020be9b8::vf26): three changes. `unk_10 = !idle` (the draft had `idle ? i : 1`; the ROM's
  `str r5` for the idle case is the 0 of `i` the compiler reuses, which read like `i`); the two row y positions as
  one `Unk_Vec2` (REVISIT stand-in: two fx32 locals give other slots); and the winner check reads `v[0].unk_08`
  into a local after taking the local player's pointer (`me->unk_50` is loaded after `v[0]`).

- `0x020c06c4` (the medal for a time against the record): the ROM copies the record member by member into the
  stack (both branches, separate copies, 180 bytes of frame) and drops only bytes 0..3. The compiler drops the copies
  of the scalar members before the first aggregate member, so the REVISIT stand-in `Unk_020c06c4_Rec` wraps
  `unk_04` in a one-member struct, and a declared constructor keeps the copy member by member (without one it is a
  block copy). 2026-12-09: the stand-in is gone. `Unk_02093828::unk_04` is an enum (`Unk_02093828_04`,
  src/io/save_tables.h), which starts the kept part of the copy at 4 as the one-member struct did, and the record
  already has a declared constructor; the function copies the real record (`Unk_02093828 r =
  data_ov002_0212e598->unk_0004;`) and matches. `bronze` is declared before `pl` but set after it (register order), and the last count test goes
  through a local `k = 0` (a constant `> 0` becomes `!= 0`; the ROM has `bls`).

| ROM | kind | state |
|---|---|---|
| `020bdbf0` | 0x40 t | matches |
| `020bdc30` | 0x44 t | matches |
| `020bdc74` | 0x40 t | matches |
| `020bdcb4` | 0x44 t | matches |
| `020bdcf8` | 0x40 t | matches |
| `020bdd38` | 0x44 t | matches |
| `020bdd7c` | 0x40 t | matches |
| `020bddbc` | 0x44 t | matches |
| `020bde00` | 0x40 t | matches |
| `020bde40` | 0x44 t | matches |
| `020bde84` | 0x40 t | matches |
| `020bdec4` | 0x44 t | matches |
| `020bdf08` | 0x60 t | matches |
| `020bdf68` | 0x68 t | matches |
| `020bdfd0` | 0x7c t | matches |
| `020be04c` | 0x84 t | matches |
| `020be0d0` | 0x3c a | matches |
| `020be10c` | 0x44 a | matches |
| `020be150` | 0xc a | matches |
| `020be15c` | 0x8 a | matches |
| `020be164` | 0x8 a | matches |
| `020be16c` | 0xc a | matches |
| `020be178` | 0xc a | matches |
| `020be184` | 0xe8 t | matches |
| `020be26c` | 0x18 t | matches |
| `020be284` | 0x7c t | matches |
| `020be300` | 0x34 t | matches |
| `020be334` | 0x98 t | matches |
| `020be3cc` | 0x5e4 t | matches |
| `020be9b0` | 0x6 t | matches |
| `020be9b8` | 0xa8 t | matches |
| `020bea60` | 0x6c t | matches |
| `020beacc` | 0x150 t | matches |
| `020bec1c` | 0x34 t | matches |
| `020bec50` | 0x40 t | matches |
| `020bec90` | 0x1bc t | matches |
| `020bee4c` | 0xf0 t | matches |
| `020bef3c` | 0x5c t | matches |
| `020bef98` | 0x40 t | matches |
| `020befd8` | 0xb4 t | matches |
| `020bf08c` | 0x1c4 t | matches |
| `020bf250` | 0x50 t | matches |
| `020bf2a0` | 0x13c t | matches |
| `020bf3dc` | 0xc4 t | matches |
| `020bf4a0` | 0x50 t | matches |
| `020bf4f0` | 0x17c t | matches |
| `020bf66c` | 0x114 t | matches |
| `020bf780` | 0x50 t | matches |
| `020bf7d0` | 0x1a t | matches |
| `020bf7ec` | 0x18 t | matches |
| `020bf804` | 0x54 t | matches |
| `020bf858` | 0x208 t | matches |
| `020bfa60` | 0x118 t | matches |
| `020bfb78` | 0x54 t | matches |
| `020bfbcc` | 0x200 t | matches |
| `020bfdcc` | 0x118 t | matches |
| `020bfee4` | 0x50 t | matches |
| `020bff34` | 0xec t | matches |
| `020c0020` | 0xfc t | matches |
| `020c011c` | 0x144 t | matches |
| `020c0260` | 0x90 t | matches |
| `020c02f0` | 0x1e0 t | matches |
| `020c04d0` | 0x134 t | matches |
| `020c0604` | 0x60 t | matches |
| `020c0664` | 0x60 t | matches |
| `020c06c4` | 0x1d8 t | matches |
| `020c089c` | 0x78 t | matches |
| `020c0914` | 0xe8 t | matches |
| `020c09fc` | 0x98 t | matches |
| `020c0a94` | 0x90 t | matches |
| `020c0b24` | 0x3a0 t | matches |
| `020c0ec4` | 0x384 t | matches |
| `020c1248` | 0x1b0 t | matches |
| `020c13f8` | 0x24 t | matches |
| `020c141c` | 0xac t | matches |
| `020c14c8` | 0x54 t | matches |
| `020c151c` | 0x18c t | matches |
| `020c16a8` | 0x24 t | matches |
| `020c16cc` | 0x62 t | matches |
| `020c1730` | 0x1f2 t | matches |
| `020c1924` | 0x28c t | matches |
| `020c1bb0` | 0x6 t | matches |
| `020c1bb8` | 0x56 t | matches |
| `020c1c10` | 0x10 t | matches |
| `020c1c20` | 0x8 t | matches |
| `020c1c28` | 0x32 t | matches |
| `020c1c5c` | 0x4 t | matches |
| `020c1c60` | 0x8 t | matches |
| `020c1c68` | 0x28e t | matches |
| `020c1ef8` | 0x32 t | matches |
| `020c1f2c` | 0xe6 t | matches |
| `020c2014` | 0x40 t | matches |

## Names (naming batch 10, 2026-12-17)

| was | now |
|---|---|
| `Unk_020e38c0` | `RaceResultScreen` (base) |
| `Unk_020bfee4` (0x2b) | `RaceModeResultScreen` |
| `Unk_020bfb78` (0x2c) | `PuzzleResultScreen` |
| `Unk_020bf804` (0x2d) | `PuzzleTestResultScreen` |
| `Unk_020bf780` (0x2e) | `PlatformResultScreen` |
| `Unk_020bf4a0` (0x2f) | `QuickRaceResultScreen` |
| `Unk_020bf250` (0x30) | `HotSeatResultScreen` |
| `Unk_020be9b8` (0x31) | `NetworkRaceResultScreen` |
| `Unk_020bef3c` (0x32) | `NetworkNextRaceScreen` |

The base's helpers (`addResult`, `getMedal` and the four per-mode medal functions, `saveRecord`, `saveMedal`,
`getUnlockedBits`, `addUnlockText`, `addCoppersText`, `addMedalIcon`, `addTrackTargets`, `addWinnerText`,
`startReplay`) and fields (`freshResult`, `replayChosen`, `replayGhost`, `raceTime`, `retries`, `unlockedBefore`) are
named with their evidence in the source. The counters (`Unk_ov002_0210f04c`) are `HudTimer` (`src/overlay2/ov002_hud_timer.cpp`).
