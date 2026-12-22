# Block 4 survey: `0x020957d0`..`0x020d37b0` (2026-12-08)

The last range of the main module's `.text` still copied from the ROM: about 254 KB, 1,223 functions in
`dsd-config/arm9/symbols.txt` (ARM `0x1d630` bytes, Thumb `0x209a4`).

## Library or game code?

All of it looks like game code.

- **No matcher names.** The auto matcher ran with every library the project has (NitroSDK, NitroSystem, MSL,
  the CodeWarrior runtime, Lua, zlib, dlmalloc) and named nothing here. The only names are the 48 constructors
  `_ZN<n>Unk_<address>C1Ev` that `0x02042b70` (`src/core/state_machine_states.cpp`) calls, given by hand.
- **No library strings.** The ARM9 binary has no `DWC`, `WCM`, `SOC_`, `WM_`, `NitroWiFi`, `SSL` or crypto
  strings, so there is no Wi-Fi library to find. (`MB_` occurs only in MSL/SDK data below `0x020e0000`.)
- **Strings the code loads** are the game's: `"graphics/tracks/%s/..."`, `"scenes/%s/%s/%d.dcsc"`, `".hzc"`,
  `"savescreen"`, `"Saving"`, `"ErrorSaveFailed"`, ...

So nothing in block 4 is linked the vendor way; it is decompiled object by object.

## Shape

- **State classes.** 48 of the classes `0x02042b70` creates (declared in `src/core/state_machine.h`, base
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

## The bulk: `0x0209d598`..`0x020c4f64` (map, 2026-12-08)

`windows/unit_bounds.py` offers no cut after `0x0209d984` (the vtable rule: vtables refer to functions all over the
range), so the map below cuts after each class constructor instead, the end mark the survey found for state
classes. A piece can still hold more than one object (several constructors' classes in one file, or a file whose
constructor is not last). "data" is the range of `0x020d....`/`0x020e....` addresses the piece's code loads,
shared strings included, so it is wider than the piece's own `.data`. Sizes in bytes, A/T the count of ARM and
Thumb functions, "largest" the biggest function.

| range | size | A/T | largest | data loaded | ends with | strings it loads |
|---|---|---|---|---|---|---|
| `0x0209d598`..`0x0209d984` | `0x3ec` | 6/0 | `0x12c` | none | | six ARM functions, each its own cut |
| `0x0209d984`..`0x0209da74` | `0xf0` | 3/0 | `0x90` | `0x020e1c40` | `Unk_020ffc60` C1 | |
| `0x0209da74`..`0x020a759c` | `0x9b28` | 166/0 | `0xa24` (`0x020a35c0`; also `0x020a0a74` `0x974`, `0x020a17c0` `0x9d0`, `0x020a25a8` `0x870`, `0x020a3fe4` `0x9bc`) | `0x020dd388`..`0x020e2070` | `Unk_027e0ba4` C1 | `"network/font"`, `"desert"`, `"rally"`; includes the particle classes with virtual bases `0x0209f470`..`0x0209f8cc` and the class with constructor `0x0209f3d8` |
| `0x020a759c`..`0x020a7a0c` | `0x470` | 11/0 | `0x1a8` | `0x020e207c`..`0x020e2080` | `Unk_020a79ac` C1 | |
| `0x020a7a0c`..`0x020a863c` | `0xc30` | 10/0 | `0x730` | `0x020e208c`..`0x020e20bc` | `Unk_020a85ec` C1 | |
| `0x020a863c`..`0x020a952c` | `0xef0` | 1/15 | `0x7dc` | `0x020e20c8`..`0x020e247d` | `Unk_020ffca8` C1 | `"config/vehicles"`, `"carParams"`, `"SideFriction"` |
| `0x020a952c`..`0x020aa68c` | `0x1160` | 5/39 | `0x264` | `0x020e20d0`..`0x020e2960` | `Unk_027e0ba8` C1 | `"tree::insert length error"` |
| `0x020aa68c`..`0x020af860` | `0x51d4` | 40/13 | `0x2a1c` (`0x020ace10`; also `0x020aaf88` `0xb14`, `0x020abe68` `0x8ac`) | `0x020e2990`..`0x020e2bdc` | `Unk_020ffcac` C1 | `"config/cameras"`, `"cameras"`, `"Chase1Height"` |
| `0x020af860`..`0x020b00e8` | `0x888` | 23/0 | `0x290` | `0x020e2e04`..`0x020e2e18` | `Unk_020b00a4` C1 | |
| `0x020b00e8`..`0x020b1070` | `0xf88` | 9/12 | `0x4cc` | `0x020db4d8`..`0x020e2e8c` | `Unk_020b104c` C1 | |
| `0x020b1070`..`0x020b3a74` | `0x2a04` | 24/30 | `0x810` (`0x020b31e4`) | `0x020db504`..`0x020e2fac` | `Unk_020b39f4` C1 | `"HUD/cell/HUD_UI_palette"`, `"HUD/cell/HUD_Small"`, `"TargetText"` |
| `0x020b3a74`..`0x020b536c` | `0x18f8` | 28/11 | `0x34c` | `0x020e2fb4`..`0x020e3020` | `Unk_020b5344` C1 | |
| `0x020b536c`..`0x020b8b00` | `0x3794` | 30/17 | `0xacc` (`0x020b6408`) | `0x020e3024`..`0x020e30f0` | `Unk_020b8ad0` C1 | `"HotSeatPlayer"`, `"HUD/Cell/updownsprites"` |
| `0x020b8b00`..`0x020bba1c` | `0x2f1c` | 19/32 | `0x928` (`Unk_020bb914::vf25`) | `0x020db554`..`0x020e3224` | `Unk_020bb9d0` C1 | the base `Unk_020bb914` (`src/menus/menu_screen.h`) is here; `"hud/screen/pausebottomsc"`, `"FE/Cell/FrontEnd"` |
| `0x020bba1c`..`0x020bd5f8` | `0x1bdc` | 0/47 | `0x270` | `0x020db574`..`0x020e33bc` | `Unk_020ffd2c` C1 | `"config/SkinShop"`, `"config/TrackShop"` |
| `0x020bd5f8`..`0x020bdbf0` | `0x5f8` | 19/0 | `0x20c` | `0x020e33f8`..`0x020e34de` | `Unk_020bdba4` C1 | `"Editor/Screen/help_all"`, `"YesButtonText"`; vtable `0x020e33f8` |
| `0x020bdbf0`..`0x020c2230` | `0x4640` | 8/87 | `0x5e4` | `0x020db5ac`..`0x020e3c23` | `Unk_020be9b8`, `Unk_020bef3c`, `Unk_020bf250`, `Unk_020bf4a0`, `Unk_020bf780`, `Unk_020bf804`, `Unk_020bfb78`, `Unk_020bfee4`, `Unk_020c2218` C1 | the race result screens (`"NetClientResult"`, `"HotSeatWinner"`, `"NextRaceButton"`, ...). Eight vtables of `0x78` bytes (`0x020e3508`..`0x020e38c8`, `Unk_020bb914`'s 28 slots) and their base's at `0x020e38c8`, then one string pool (`0x020e39c5`..) that the code of all of them loads: one translation unit, about 95 functions |
| `0x020c2230`..`0x020c45f8` | `0x23c8` | 4/10 | `0x10de` (`0x020c30b8`) | `0x020db5bc`..`0x020e3d0d` | `Unk_020c4580` C1 | `"Editor/cell/EditorTop"`, `"%.2d:%.2d:%.2d"` |
| `0x020c45f8`..`0x020c4f64` | `0x96c` | 11/0 | `0x614` | `0x020db5d8`..`0x020e3ecf` | `Unk_020c4f0c` C1 | `"Validate1StartPiece"`, `"ValidateOnly1Start"` |

Skipped for now (a function over about `0x800` bytes): `0x0209da74`..`0x020a759c`, `0x020aa68c`..`0x020af860`,
`0x020b1070`..`0x020b3a74`, `0x020b536c`..`0x020b8b00`, `0x020b8b00`..`0x020bba1c`, `0x020c2230`..`0x020c45f8`.

## What is left of block 4 (sizing, 2026-12-09)

Functions still copied from the ROM (not in a complete unit), from `symbols.txt` and `delinks.txt`:

| range | what | functions (A/T) | bytes | largest | constructors at the end |
|---|---|---|---|---|---|
| `0x0209e1e4`..`0x020a759c` | the long ARM run (particle classes with virtual bases at `0x0209f470`..`0x0209f8cc`, `Unk_0209f3d8`) | 154 (154/0) | `0x93b8` | `0x020a35c0` `0xa24`, `0x020a17c0` `0x9d0`, `0x020a3fe4` `0x9bc`, `0x020a0a74` `0x974` | `Unk_0209f3d8`, `Unk_027e0ba4` |
| `0x020a863c`..`0x020aa68c` | vehicle settings (`"config/vehicles"`, `"carParams"`) and `Unk_027e0ba8` (a `std::map`, `"tree::insert length error"`) | 60 (6/54) | `0x203e` | `0x020a8828` `0x7dc`, `0x020a96e4` `0x264`, `0x020a9074` `0x248` | `Unk_020ffca8`, `Unk_027e0ba8` |
| `0x020aa68c`..`0x020af860` | cameras (`"config/cameras"`) | 53 (40/13) | `0x51d4` | `0x020ace10` `0x2a1c`, `0x020aaf88` `0xb14`, `0x020abe68` `0x8ac` | `Unk_020ffcac` |
| `0x020b1070`..`0x020b5208` | in-race HUD and the template copies only it calls | 81 (51/30) | `0x4186` | `0x020b31e4` `0x810`, `0x020b29d0` `0x584` | `Unk_020b39f4` |
| `0x020b536c`..`0x020b8b00` | HotSeat (`"HotSeatPlayer"`) | 47 (30/17) | `0x3792` | `0x020b6408` `0xacc`, `0x020b81cc` `0x470` | `Unk_020b8ad0` |
| `0x020b8b00`..`0x020bc444` | the base screen `Unk_020bb914` (draft, 71 of 73) | 73 (19/54) | `0x3928` | `0x020b9c4c` `0x928` | `Unk_020bb9d0` |
| `0x020c2230`..`0x020c45f8` | the editor (`"Editor/cell/EditorTop"`) | 14 (4/10) | `0x23be` | `0x020c30b8` `0x10de` | `Unk_020c4580` |
| `0x020c70c0`..`0x020caeec` | pause screen and the Thumb run after it | 68 (21/47) | `0x3e12` | `0x020c9018` `0xaa0`, `0x020c84fc` `0xa10` | `Unk_020ca698`, `Unk_020cabfc`, `Unk_020caecc` |

The vehicle settings are the most tractable: Thumb, one big function, the rest mostly `std::map`/`vector` template code
and Lua reads like the track list's (`src/race/race_setup.cpp`).

Done 2026-12-09: `0x020a863c`..`0x020aa35c` is `src/car/vehicle_config.cpp`, linked (`docs/2026-12-09_object_020a863c_notes.md`).
`Unk_027e0ba8` (`0x020aa35c`..`0x020aac48`, 14 functions with its `std::vector` copies) is linked: `src/car/player_car_list.cpp`, notes in `docs/2026-12-09_object_020aa35c_notes.md`. It is a `std::vector` of pairs, not a `std::map`.
`0x020c4640`..`0x020c4f64` (the track check screen `Unk_020c4f0c`) is `src/menus/track_check_screen.cpp`, linked (`docs/2026-12-09_object_020c45f8_notes.md`). `0x020c45f8`, the 0x48 bytes before it, is the last function of the editor's settings object, not this unit's first.
The editor's settings (`0x020c2230`..`0x020c4640`, 15 functions with that one) is a draft at 14 of 15: vf4 is 9 rows off (`docs/2026-12-09_object_020c2230_notes.md`).
Outside block 4, from the drafts in `docs/drafts/`: `0x02088bc4`..`0x0208a048` (the affine 2D map context `Unk_02089b20`, 8 functions) is `src/graphics/visual2d_tile_map_context_affine.cpp`, linked 2026-12-09 (`docs/2026-12-07_object_02088bc4_notes.md`). `0x02081fd0`..`0x020850e0` (the 2D sprite context `Unk_02084368`, with ITCM and DTCM parts) is `src/graphics/visual2d_sprite_context_fast.cpp`, linked 2026-12-09 with one of its 51 functions (`0x02081ff4`) as an `asm` stand-in, 5 rows off as C; `0x020824a4` matched from C the same day (`docs/2026-12-05_object_02081fd0_notes.md`, "Fifth run"). `0x020b2570`..`0x020b5208` (the hot seat race `Unk_020b39f4`, 38 functions) is `src/race/hot_seat_race.cpp`, linked 2026-12-09 with every function from C (`docs/2026-12-07_object_020b1070_notes.md`). `0x020c70c0`..`0x020ca350` (`Unk_020c846c`, the base of the save and load screens, 39 functions with its `std::sort` copies) is `src/menus/saved_track_screen.cpp`, linked 2026-12-09 with every function from C (`docs/2026-12-07_object_020c70c0_notes.md`). `0x020cdfec` (`Unk_020ce7e4::func_020cdfec`, the split time sprites' update, the one function left out of `src/hud/split_time_display.cpp`) matched 2026-12-09 and the unit now starts there, every function from C (`docs/2026-12-07_object_020cdfec_notes.md`). `0x020d0da0` and `0x020d0ec8` (`Unk_02042720`'s record reader, the two functions left out of `src/io/saved_tracks.cpp`) matched 2026-12-09 and the unit now starts at `0x020d0da0`, every function from C (`docs/2026-12-07_object_020d0da0_notes.md`). Drafts left: only the three the counted-pointer release pattern blocks (`unk_020c2230`, `unk_0208a960`, `unk_020b8b00`).

`0x020cf094`..`0x020cf7e8` (after block 4's last screens: the particle system `Unk_020cf6a8`, a class derived from `Unk_02077374_Sys`, 10 functions) is `src/hud/player_name_backing.cpp`, linked 2026-12-09 with every function from C (`docs/2026-12-09_object_020cf094_notes.md`). It names two things in the object at `0x0209f470`: the vector's destructor `0x0209f6a0` and the construction vtable at `0x020e1e1c`.

## The long ARM run `0x0209e1e4`..`0x020a759c` (map, 2026-12-07)

Cut at the `.data` marks (vtables, string pools) and the constructors; `.data` ranges from the ROM bytes and
`relocs.txt`. Vtables have the two-word header (`_ZTV` at the first word, code refers to `+8`).

| code | data | what |
|---|---|---|
| `0x0209e1e4`..`0x0209f470` | `0x020e1c74`..`0x020e1c84` (vtable, 2 slots) | a class with constructor `0x0209f3d8`; big functions `0x0209e470`, `0x0209e9b8` |
| `0x0209f470`..`0x020a0330` | `0x020e1c84`..`0x020e1e68` (VTTs, construction vtables, pool `"network/font"`) | three classes with a virtual base (ITCM functions in their vtables) |
| `0x020a0330`..`0x020a5320` | pool `0x020e1e68`..`0x020e1f24` (`"SURFACE_Tarmac"`, ...; one base load at `0x020a2e14`) | the big functions `0x020a0a74`, `0x020a17c0`, `0x020a25a8`, `0x020a35c0`, `0x020a3fe4` |
| `0x020a5320`..`0x020a6050` | pool `0x020e1f24`..`0x020e1f48` (`"desert"`, `"rally"`, `"vector length error"`) | `Unk_020a58ac`; ends with `std::vector` copies of a 0x28-byte element (`0x020a5c90`..) |
| `0x020a6050`..`0x020a6218` | vtable `0x020e1f48`..`0x020e1f80` (12 slots, some pure) | class A: `std::string` at 4, two `MtxFx43` at `0x10`/`0x40`; constructor `0x020a6154` |
| `0x020a6218`..`0x020a65c8` | vtable `0x020e1f80`..`0x020e1f8c` (1 slot) | class B, constructor `0x020a64d8` (`VEC_Mag` of a matrix's rows) |
| `0x020a65c8`..`0x020a6acc` | vtable `0x020e1f8c`..`0x020e1f98` (1 slot) | class C, constructor `0x020a6a88` |
| `0x020a6acc`..`0x020a6b5c` | none | eight small functions called once each from the next object (so another file) |
| `0x020a6b5c`..`0x020a725c` | vtables `0x020e1f98` (3 slots), `0x020e1fac` (12 slots, derived from A), pool `0x020e1fe4`..`0x020e2040` (`"CameraName"`, `"CamMode"`, `"NewFOV"`, `"LERPDuration"`, ...) | class D (constructor `0x020a6f64`, called from overlay 2), class E (built in D's vf2 `0x020a6c24`) |
| `0x020a725c`..`0x020a7318` | vtable `0x020e2040`..`0x020e2050`, pool `"Misc/Marker/Marker"` to `0x020e2064` | class F, constructor `0x020a72a4` |
| `0x020a7318`..`0x020a759c` | vtable `0x020e2064`..`0x020e2074` | eight empty functions (overlay 2 calls them), `Unk_027e0ba4` |

Many functions here are called only from overlay 2 (`0x0211e9e8`..`0x0211f1ec`).

Done 2026-12-07: `0x020a6050`..`0x020a759c` is linked as seven units: `src/collision/trigger.cpp` (Unk_020a6154),
`src/collision/trigger_box.cpp` (Unk_020a64d8), `src/collision/trigger_plane.cpp` (Unk_020a6a88), `src/collision/camera_trigger_part.cpp` (Unk_020a6b1c),
`src/collision/camera_trigger_handler.cpp` (gaTrigger and Unk_020a6f64, with the `__sinit` at `0x020d4054`), `src/collision/challenge_finish_box_part.cpp`
(Unk_020a72a4, derived from overlay 2's Unk_ov002_0210f624) and `src/core/pad_input.cpp` (Unk_027e0ba4).

Still open in the run:

- `0x020a5320`..`0x020a6050`: Unk_020a58ac (0x3fc bytes, made by the vehicle settings' `func_020a876c`). Its
  `func_020a5320` calls the big functions of `0x020a0330`..`0x020a5320` in turn (they take the object); the
  constructor (`0x020a58ac`, 0x3e4 bytes) sets about a hundred fields, two arrays of eight `std::vector`s of a
  0x28-byte element (at `0x154` and `0x1b4`, `__cxa_vec_ctor`, each reserved to 4; the element ends with a counted
  pointer to a class with a virtual base), an Unk_0205d3d4 at `0x2cc`, a handle at `0x318`, and compares its
  argument with the ids of `"desert"` and `"rally"` (bytes `0x3fa`/`0x3fb`). `func_020a5528` resets it. Its layout
  is the first thing to write (a header shared with the next file).
- `0x020a0330`..`0x020a5320`: the physics functions (`"SURFACE_*"` pool), all on Unk_020a58ac.
- `0x0209f470`..`0x020a0330`: a base class (`0x0209f470`..`0x0209f714`, also used by vtable `0x020e5338` elsewhere)
  and three classes with a virtual base (constructors `0x0209f5b8`, `0x0209f7ec`, `0x020a0210`, called from overlay 2;
  ITCM functions in their vtables), pool `"network/font"`.
- `0x0209e1e4`..`0x0209f470`: the class with constructor `0x0209f3d8`.

Done 2026-12-09: `0x020a5320`..`0x020a6050` is `src/car/car_physics.cpp` (Unk_020a58ac, layout in `src/car/car_physics.h`),
linked. The physics functions before it are mapped in `docs/2026-12-09_object_020a0330_notes.md`: probably one
translation unit with it, `0x020a0350`..`0x020a6050` (`0x020a0330`/`0x020a0340` are the previous object's thunks).

Done 2026-12-10: `0x0209e1e4`..`0x0209f470` is `src/race/car_recording.cpp` (Unk_0209f3d8, a recording of the car's matrix; class in `src/race/car_recording.h`), linked, 14 of 14 functions (`docs/2026-12-10_object_0209e1e4_notes.md`).

Done 2026-12-10: `0x0209f470`..`0x0209f724` with ITCM `0x01ffeb58`..`0x01ffeddc` is `src/graphics/ground_particles.cpp` (Unk_0209f5b8, a particle system drawing 5 by 5 quads, and the link's copies of `Unk_02077374_Sys`'s destructors and vtable), linked, 13 of 13 (`docs/2026-12-10_object_0209f470_notes.md`).

Done 2026-12-10: `0x0209f724`..`0x0209f8cc` with ITCM `0x01ffeddc`..`0x01fff258` is `src/graphics/hud_backing.cpp` (Unk_0209f7ec, a particle system drawing up to four quads under an orthographic projection), linked, 11 of 11 (`docs/2026-12-10_object_0209f724_notes.md`).

Done 2026-12-10: `0x0209f8cc`..`0x020a0350` is `src/graphics/player_name_text.cpp` (Unk_020a0210, the twin of Unk_020cf6a8 that draws its text one quad for each character), linked, 10 of 10 (`docs/2026-12-10_object_0209f8cc_notes.md`). The range `0x0209e1e4`..`0x020a0350` is all from source.

Done 2026-12-10: `0x020aac48`..`0x020aacb0`, the first object of the cameras (`0x020aac48`..`0x020af860`; five objects: this one, the cameras at `0x020aacb0`, `0x020abbc8` and `0x020ac838`, the sprite table `Unk_020ffcac` at `0x020aca90`), is `src/collision/checkpoint_trigger_part.cpp` (Unk_020aac9c, a part of an overlay 2 class like gaTrigger's Unk_020a6b1c), linked, 8 of 8 (`docs/2026-12-10_object_020aac48_notes.md`).

Done 2026-12-10: `0x020aacb0`..`0x020abbc8` is `src/race/chase1_camera.cpp` and `src/unk_020aba9c.cpp` (Unk_020abae4, the camera of kind 1, "Chase1"; class in `src/unk_020aacb0.h`), linked without vf7 `0x020aaf88` (a draft, 186 instructions off: `docs/drafts/unk_020aacb0_vf7.cpp.txt`), 7 of 8 (`docs/2026-12-10_object_020aacb0_notes.md`).

Done 2026-12-10: `0x020abbc8`..`0x020ac838` is `src/race/chase2_camera.cpp` and `src/unk_020ac714.cpp` (Unk_020ac75c, the camera of kind 2, "Chase2"; class in `src/unk_020abbc8.h`), linked without vf7 `0x020abe68` (a draft, 80 instructions off: `docs/drafts/unk_020abbc8_vf7.cpp.txt`), 7 of 8 (`docs/2026-12-10_object_020abbc8_notes.md`).

Done 2026-12-10: `0x020ac838`..`0x020aca90` is `src/race/pull_back_camera.cpp` (Unk_020e2b7c, the camera of kind 4), linked, 6 of 6 (`docs/2026-12-10_object_020ac838_notes.md`).

Done 2026-12-10: `0x020aca90`..`0x020af860` is `src/menus/ui_sprite_table.cpp` (Unk_020ffcac, the interface's sprite table, and the functions making texts and buttons at fixed places), linked, 14 of 14, with `.data` and `data_020ffcac`; its static initialiser `0x020d40f4` and the `.bss` `0x020ffcb0`..`0x020ffd00` are still the ROM's (`docs/2026-12-10_object_020aca90_notes.md`). The cameras' range `0x020aac48`..`0x020af860` is all linked except the two chase cameras' vf7s (drafts).

Done 2026-12-10: `0x0208a960`..`0x0208e9e0` (A of the texts' tree) is two objects, `src/menus/font.cpp` (the font Unk_0208afe0 and the text layout, `0x0208a960`..`0x0208b8a4`) and `src/menus/menu_node.cpp` (the tree node Unk_0208e034, `0x0208b8a4`..`0x0208e9e0`), linked, 111 of 111; the pad directions `0x020ffbe8`..`0x020ffc08` and their initialiser `0x020d3fd4` are still the ROM's (`docs/2026-12-07_object_0208a960_notes.md`).
