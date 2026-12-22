# Overlays 2 and 3 survey (2026-12-10)

Overlays 2 and 3 are the game's code overlays (overlays 0 and 1 are 32 bytes each at `0x020ffde0`, and nothing
refers to them).
Both load at `0x020ffe00`, so their addresses overlap; the main module loads one or the other (the overlay ids
the relocations at `0x0203e0ec`/`0x0203e0f0` and `0x0203e138`/`0x0203e13c` name). Before this survey neither had a
unit; `src/overlay2/ov002_quick_race_done_screen.cpp` is the first (README, "Overlay units").

| | ov002 | ov003 |
|---|---|---|
| `.text` | `0x020ffe00`..`0x0212b618` (`0x2b818`) | `0x020ffe00`..`0x021217ec` (`0x219ec`) |
| `.rodata` | `0x0212b618`..`0x0212bd6c` | `0x021217ec`..`0x02121900` |
| `.init` / `.ctor` | `0x0212bd6c`..`0x0212c718` / `0x0212c718`..`0x0212c738` (8) | `0x02121900`..`0x02121c14` / `0x02121c14`..`0x02121c4c` (14) |
| `.data` | `0x0212c740`..`0x0212e240` | `0x02121c60`..`0x02126de0` |
| `.bss` | `0x0212e240`..`0x0212e780` | `0x02126de0`..`0x02126f00` |
| functions | 742: ARM 588 (`0x1fb04` bytes), Thumb 154 (`0xc674`) | 826: ARM 248 (`0x3a30`), Thumb 578 (`0x1e254`) |
| main module's references into it | 964 | 141 |
| its references to the main module | 3207 | 3480 |

Overlay objects also own DTCM `.bss` `0x027e0bac`..`0x027e0c04` (`data_027e0c00` is overlay 3's menu state).

## Library or game code?

All game code.

- **Matcher.** `build/automatcher_log.toml` names nothing in overlay 2 and has four "plausible" 8-byte hints in
  overlay 3 (`NNSi_FndGetFreeEndForFrmHeap` `0x0211bc88`, `NNS_G3dRenderObjSetInitFunc` `0x0211bc90`,
  `NNS_G2dSetCellAnimationSpeed` `0x0211bcf8`, `NNS_G2dSetRndCoreSurface` `0x0211bd38`). They are the
  menu state's setters (`func_ov003_0211bd38(data_027e0c00, v)`, used by `src/menus/load_challenge_screen.cpp`): short ARM
  functions that look like the SDK's, not the SDK's.
- **Strings** are the game's resources and text ids, and the library strings are the ones a game object's
  template copies bring (`"vector length error"`, `"Memory allocation failure"`, `"tree::insert length error"`),
  one per object pool.

## What each overlay is

- **Overlay 2: in game.** The race (cars `"Cars/%s/%d/lod%d"`, car audio `"config/caraudio"`,
  `"MaxVolume"`/`"StartRPM"`, cameras `"config/cameras"`, triggers `"ChallengeFinishLine"`/`"CameraFovTrigger"`,
  ghosts `"ghosts/%s/%s/%d/%s.bin"`, tracks `"config/tracks"`, the HUD `"HUD/cell/HUD_UI_palette"`, `"finish"`,
  `"cp%d"`), the track editor (`"screens/%s/TrackPieceLayout"`, `"PillarList"`, the `Help*` texts, `".hzc"`,
  `".nsbmd"`) and the screens shown in game (pause `"ResumeMsg"`/`"RetireMsg"`, the quick race end screen).
  Its screens derive from the main module's `Unk_020bb914`.
- **Overlay 3: the front end.** One screen per menu: hot seat, the main menu (`"SoloButton"`, `"EditorButton"`,
  ...), shop, editor menu, profile, environment, game mode, language select, multiplayer and download play,
  options, controls, display, sound, credits, records, vehicle select, data delete, the splash screens
  (`"LBNintendo/Screen/LBNintendo"`, `"Focus/Screen/Nadeo"`, `"Firebrand/Screen/Firebrand"`), cheats, load
  challenge. Its screens derive from `Unk_ov003_02112a20` / `Unk_ov003_0211113c` / `Unk_ov003_0211fbb0`
  (`src/overlay3/front_end_menu_item.h`), whose own functions are here and whose inline functions' ARM copies are the main
  module's (`0x020c5d80`..`0x020c5da0`, `0x020cf98c`, `0x020cf990`).

## Shape

- **State classes.** The screens are classes `0x02042b70` creates (`src/core/state_machine_states.cpp` already names
  `Unk_ov002_02101cb0` and several `Unk_ov003_<ctor>`). As in the main module, an object ends with its class's
  constructor, its `.data` starts with the vtable (two header words, then the slots; code loads vtable + 8), and
  its string pool follows the vtables. The derived class's inline functions (`vf10`/`vf11` background names, empty
  overrides) are ARM copies at the start of the object, from a `code32.h` block, the rest Thumb.
- **ARM and Thumb.** Overlay 2 is mostly ARM (the race code is ARM throughout; its screens and the editor are
  mixed), overlay 3 mostly Thumb (each menu screen 2..4 ARM inline copies then Thumb).
- **Tiny classes in overlay 2.** `0x021275d8`..`0x02128448`: 56 ARM functions of `0x3c`..`0x4c` bytes, each
  the only slot of a vtable (`0x0212dd6c`..`0x0212e000`, 12 bytes apart), with their other slots' functions at
  `0x021284e0`..`0x02128960`. Probably one file (one class per track piece kind); not cut finer here.
  Correction (2026-12-10): 57 classes (from `0x02127598`), the ARM inline copies of the Thumb unit with
  `_ZN18Unk_ov002_0212e678C1Ev` (`0x02126e44`..); see `docs/2026-12-10_object_ov002_021275d8_notes.md`.
- **Small static helpers after the constructor.** A function only the constructor refers to can come after it
  (`0x021004a4`, 6 bytes, Thumb, stored by `0x02100468`): a static function defined first in the file is emitted
  last. Such a function belongs to the object before it (ov003's hot seat screen ends at `0x021004ac`).
- **Big functions (over `0x800`).**
  - ov002: `0x02101e68` (`0xd90`, T), `0x02104000` (`0x1a2a`, T), `0x02105c3c` (`0x9c8`, T), `0x02106d48`
    (`0xc30`, A), `0x0210d6a4` (`0xe2c`, T, `Unk_0210d6a4` C1), `0x0211c38c` (`0xb1c`, T), `0x02129c60`
    (`0x89c`, A).
  - ov003: `0x02105f9c` (`0xed4`), `0x0211043c` (`0x98c`, `Unk_ov003_0211113c::vf7`), `0x02113700`
    (`0x12d8`), `0x0211fc08` (`0x940`), `0x0212063c` (`0x980`); all Thumb.
- **Static initializers.** Each `.init` function is one object's `__sinit` and comes in link order, so it shows
  which object owns which `.bss`:

  | overlay | `__sinit` | size | `.bss` it sets | the code that uses it |
  |---|---|---|---|---|
  | 2 | `0x0212bd6c` | `0x4c0` A | `0x0212e248`.. | `0x021082f8`.. (the editor) |
  | 2 | `0x0212c22c` | `0x4c` A | `0x0212e4e8`, `0x0212e4f4` | none in `.text` |
  | 2 | `0x0212c278` | `0x3c` A | `0x0212e500`, `0x0212e50c` | `0x0210b7a8` |
  | 2 | `0x0212c2b4` | `0x124` A | `0x0212e51c`.. | `0x0211050c`..`0x02116a28` |
  | 2 | `0x0212c3d8` | `0x124` A | `0x0212e528`.., `0x0212e560`.. | `0x0211050c`..`0x02116a28` |
  | 2 | `0x0212c4fc` | `0x54` A | `0x0212e5c4`..`0x0212e5d4` | `0x0211c710` (audio) |
  | 2 | `0x0212c550` | `0x1a8` A | `0x0212e5dc`.. | `0x0211ecb8`..`0x0211f2e0` (cull index, cameras) |
  | 2 | `0x0212c6f8` | `0x20` T | `0x0212e668`, `0x0212e66c` | none in `.text` |
  | 3 | `0x02121900` | `0x18` | `0x02126de0` | `0x02101254` (environment) |
  | 3 | `0x02121918` | `0x40` | `0x02126de8`..`0x02126df8` | `0x02101d20`..`0x02103014` (records, `src/overlay3/records_screens.cpp`) |
  | 3 | `0x02121958` | `0x18` | `0x02126e00` | `0x02103dc4` |
  | 3 | `0x02121970` | `0x8c` | (main module or DTCM only) | |
  | 3 | `0x021219fc` | `0x58` | `0x02126e10`..`0x02126e30` | none in `.text` |
  | 3 | `0x02121a54` | `0x18` | `0x02126e38` | `0x0210da24` |
  | 3 | `0x02121a6c` | `0x50` | `0x02126e40`..`0x02126e58` | `0x0210f380` (vehicle select) |
  | 3 | `0x02121abc` | `0x30` | `0x02126e60`, `0x02126e68` | `0x0210f764`, `0x0210ffdc` |
  | 3 | `0x02121aec` | `0x2c` | `0x02126e70`, `0x02126e78` | `0x02112aa4` (the screens' base `0x02111904`, done) |
  | 3 | `0x02121b18` | `0x14` | `0x02126e80` | none in `.text` (`(222, 0)`; an object between `0x02112aa8` and `0x0211b9b0`, not the bases': `docs/2026-12-10_object_ov003_02111904_notes.md`) |
  | 3 | `0x02121b2c` | `0x18` | `0x02126e88` | `0x0211b9b0` |
  | 3 | `0x02121b44` | `0x18` | `0x02126e90` | `0x0211d21c` |
  | 3 | `0x02121b5c` | `0x18` | `0x02126e98` | `0x0211e464` |
  | 3 | `0x02121b74` | `0xa0` | `0x02126ea0`.. | `0x0211f6f8`..`0x0211f734` (load challenge) |

  The `.ctor` entries are the same functions in the same order (Thumb ones with bit 0 set). An object with a
  `__sinit` owns its `.init` function, its `.ctor` word and the `.bss` it sets.

## Object maps

Cut by a scratch script (the same rules as `windows/unit_bounds.py --ov N`): after each constructor, after the
last function loading a vtable + 8, and at string pools. "own .data loaded" is what the piece's code loads from
the overlay's `.data`, so it is narrower than the object's `.data` (the vtable header and the pool's tail are not
loaded). A/T counts ARM and Thumb functions, "largest" the biggest function. A piece may still be several objects;
`unit_bounds.py --ov N <start> <end>` before taking one.

### Overlay 2

| range | size | A/T | largest | own .data loaded | vtables | strings |
|---|---|---|---|---|---|---|
| `0x020ffe00`..`0x021019d8` | `0x1bd8` | 17/0 | `0x6a0` | `0x0212c748`..`0x0212c84d` | `0x0212c740` | 'Editor/Screen/help_all', 'Editor/Screen/PauseTopBG', 'ResumeMsg', 'RetireMsg' |
| `0x021019d8`..`0x02101cd0` | `0x2f8` | 2/10 | `0x120` | `0x0212c878`..`0x0212c999` | `0x0212c870` | 'Frontend/Screen/GenericSixButtonBottomBG', 'hud/screen/hud_palette8bit', 'hud/screen/pausebottomscreen', 'FrontEnd/Screen/GenericBlankTopBG' |
| `0x02101cd0`..`0x0210a6e8` | `0x8a18` | 33/28 | `0x1a2a` | `0x0212c9c0`..`0x0212d010` | `0x0212d008` | 'HelpCameraTitle', 'HelpCamera1', 'HelpCamera2', 'HelpCamera3' |
| `0x0210a6e8`..`0x0210bddc` | `0x16f4` | 26/0 | `0x384` | `0x0212d044`..`0x0212d0cc` | `0x0212d09c`, `0x0212d0c4` | 'Memory allocation failure', 'vector length error' |
| `0x0210bddc`..`0x0210e4d0` | `0x26f4` | 13/5 | `0xe2c` | `0x0212d138`..`0x0212d202` | `0x0212d13c` | 'Cars/%s/%d/lod%d', 'Cars/%s/%d/lod1', 'Cars/%s/%d/fl', 'Cars/%s/%d/fr' |
| `0x0210e4d0`..`0x0210f770` | `0x12a0` | 25/12 | `0x2c8` | `0x0212d210`..`0x0212d25c` | `0x0212d254` | 'HUD/cell/HUD_UI_palette' |
| `0x0210f770`..`0x02110888` | `0x1118` | 16/0 | `0x32c` | `0x0212d26c`..`0x0212d29c` | `0x0212d264` |  |
| `0x02110888`..`0x021108dc` | `0x54` | 1/0 | `0x54` |  |  |  |
| `0x021108dc`..`0x02110e78` | `0x59c` | 20/0 | `0x114` | `0x0212d2d0`..`0x0212d2d0` | `0x0212d2c8` |  |
| `0x02110e78`..`0x02111758` | `0x8e0` | 9/0 | `0x51c` | `0x0212d314`..`0x0212d350` | `0x0212d30c` | 'ghosts/%s/%s/%d/%s.bin' |
| `0x02111758`..`0x02111d04` | `0x5ac` | 15/0 | `0x164` | `0x0212d370`..`0x0212d370` | `0x0212d368` |  |
| `0x02111d04`..`0x021125a8` | `0x8a4` | 10/0 | `0x46c` | `0x0212d3b4`..`0x0212d3b4` | `0x0212d3ac` |  |
| `0x021125a8`..`0x021169d4` | `0x442c` | 68/0 | `0x64c` | `0x0212d3f0`..`0x0212d4a5` | `0x0212d458` | 'Memory allocation failure', 'vector length error', 'finish', 'cp%d' |
| `0x021169d4`..`0x02116a2c` | `0x58` | 1/0 | `0x58` |  |  |  |
| `0x02116a2c`..`0x0211d9b0` | `0x6f84` | 57/20 | `0xb1c` | `0x0212d4bc`..`0x0212d888` | `0x0212d600` | 'Memory allocation failure', 'MaxVolume', 'StartRPM', 'SustainRPM' |
| `0x0211d9b0`..`0x0211e7ac` | `0xdfc` | 6/34 | `0x200` | `0x0212d8b4`..`0x0212d927` | `0x0212d900` | 'Memory allocation failure', 'tree::insert length error', 'Sample', 'MinDistance' |
| `0x0211e7ac`..`0x0211eb5c` | `0x3b0` | 7/0 | `0x1b8` | `0x0212d948`..`0x0212da54` | `0x0212d940` | 'ChallengeFinishBox', 'ChallengeFinishLine', 'SoundSource', 'CameraFovTrigger' |
| `0x0211eb5c`..`0x0211eba4` | `0x48` | 2/0 | `0x2c` |  |  |  |
| `0x0211eba4`..`0x0211f284` | `0x6e0` | 25/0 | `0x128` | `0x0212d95c`..`0x0212d9e8` | `0x0212d954` | 'CullIndex', 'CullIndex', 'CullIndex', 'CullIndex' |
| `0x0211f284`..`0x0211f2e4` | `0x60` | 1/0 | `0x60` |  |  |  |
| `0x0211f2e4`..`0x0211fa40` | `0x75c` | 6/0 | `0x328` | `0x0212da74`..`0x0212db12` | `0x0212da6c` | 'config/cameras', 'cameras', 'BumperCamPos', 'BumperCamTarget' |
| `0x0211fa40`..`0x02120fa8` | `0x1568` | 18/0 | `0x498` | `0x0212db20`..`0x0212db20` |  |  |
| `0x02120fa8`..`0x02123484` | `0x24dc` | 12/11 | `0x65c` | `0x0212db24`..`0x0212dc94` | `0x0212dc8c` | 'Memory allocation failure', '%s_%s', 'config/tracks', 'tracks' |
| `0x02123484`..`0x02123a10` | `0x58c` | 3/5 | `0x2e8` | `0x0212dc9c`..`0x0212dc9c` |  | 'Memory allocation failure' |
| `0x02123a10`..`0x02124314` | `0x904` | 14/0 | `0x2b4` | `0x0212dccc`..`0x0212dd10` | `0x0212dcd0` | 'HUD/cell/HUD_UI_palette' |
| `0x02124314`..`0x0212435c` | `0x48` | 2/0 | `0x2c` |  |  |  |
| `0x0212435c`..`0x021275d8` | `0x327c` | 37/13 | `0x634` | `0x0212dd68`..`0x0212e0bc` | `0x0212dd60` | 'screens/%s/TrackPieceLayout', 'TopFolder', 'PillarList', 'screens/%s/PieceData' |
| `0x021275d8`..`0x02128448` | `0xe70` | 56/0 | `0x4c` | `0x0212dd74`..`0x0212e008` | 56 one-slot vtables `0x0212dd6c`..`0x0212e000` | the tiny classes (see Shape) |
| `0x02128448`..`0x021284c8` | `0x80` | 1/1 | `0x48` | `0x0212e014`..`0x0212e014` | `0x0212e00c` |  |
| `0x021284c8`..`0x0212b618` | `0x3150` | 78/14 | `0x89c` | `0x0212e024`..`0x0212e219` |  | 'Memory allocation failure', 'tree::insert length error', 'Memory allocation failure', '.nsbmd' |

### Overlay 3

| range | size | A/T | largest | own .data loaded | vtables | strings |
|---|---|---|---|---|---|---|
| `0x020ffe00`..`0x021004a4` | `0x6a4` | 4/9 | `0x12c` | `0x02121c68`..`0x02121d23` | `0x02121c60` | 'Frontend/Screen/HotSeatTopBG', 'Frontend/Screen/GenericBlankButtonBG', 'MultiplayerChallengeItemTitle', 'MultiplayerChallengeNone' |
| `0x021004a4`..`0x02100674` | `0x1d0` | 3/9 | `0xd4` | `0x02121d50`..`0x02121e47` | `0x02121d48` | 'FrontEnd/Screen/ConceptTopBG', 'FrontEnd/Screen/GenericSixButtonBottomBG', 'SoloButton', 'EditorButton' |
| `0x02100674`..`0x02100824` | `0x1b0` | 4/3 | `0xb0` | `0x02121e74`..`0x02121f5e` | `0x02121e6c` | 'FrontEnd/Screen/ShopTopScreenBG', 'FrontEnd/Screen/GenericSixButtonBottomBG', 'ShopSkinsButton', 'ShopBlocksButton' |
| `0x02100824`..`0x02100a00` | `0x1dc` | 4/4 | `0xb0` | `0x02121f88`..`0x02122076` | `0x02121f80` | 'FrontEnd/Screen/EditorTopBG', 'FrontEnd/Screen/GenericSixButtonBottomBG', 'EditorMenuTitle', 'CreateChallengeButton' |
| `0x02100a00`..`0x02100c3c` | `0x23c` | 4/5 | `0xb0` | `0x021220a8`..`0x021221b0` | `0x021220a0` | 'FrontEnd/Screen/ProfileTopBG', 'FrontEnd/Screen/GenericSixButtonBottomBG', 'ProfileMenuTitle', 'ProfileNameButton' |
| `0x02100c3c`..`0x021012f8` | `0x6bc` | 4/13 | `0x218` | `0x021223e0`..`0x0212265c` | `0x021223d8` | 'FrontEnd/Screen/EnvironmentTopBG', 'FrontEnd/Screen/GenericSixButtonBottomBG', 'DifficultyPracticeButton', 'DifficultyEasyButton' |
| `0x021012f8`..`0x02101338` | `0x40` | 0/2 | `0x24` |  |  |  |
| `0x02101338`..`0x02101378` | `0x40` | 0/2 | `0x24` |  |  |  |
| `0x02101378`..`0x021013b8` | `0x40` | 0/2 | `0x24` |  |  |  |
| `0x021013b8`..`0x02101a04` | `0x64c` | 14/6 | `0x224` | `0x02122690`..`0x02122939` | `0x02122688` | 'FrontEnd/Screen/GenericSixButtonBottomBG', 'FrontEnd/Screen/StadiumTopBG', 'FrontEnd/Screen/DesertTopBG', 'FrontEnd/Screen/RallyTopBG' |
| `0x02101a04`..`0x0210367c` | `0x1c78` | 0/24 | `0x4ac` | `0x02122954`..`0x02122c4b` |  | '-- :-- :--', '-%.2d:%.2d:%.2d', '%.2d:%.2d:%.2d', 'ghosts/%s/%s/%d/%s.bin' |
| `0x0210367c`..`0x02103798` | `0x11c` | 0/2 | `0x90` |  |  |  |
| `0x02103798`..`0x02103ea0` | `0x708` | 7/12 | `0x1fc` | `0x02122898`..`0x021230a7` | `0x02122de4` | 'FrontEnd/Screen/PlatformTopBG', 'FrontEnd/Screen/PuzzleTopBG', 'FrontEnd/Screen/GenericSixButtonBottomBG', 'RaceModeTitle' |
| `0x02103ea0`..`0x02103ee0` | `0x40` | 0/2 | `0x24` |  |  |  |
| `0x02103ee0`..`0x02103f20` | `0x40` | 0/2 | `0x24` |  |  |  |
| `0x02103f20`..`0x0210435c` | `0x43c` | 13/6 | `0x140` | `0x02122e64`..`0x0212322a` | `0x021230d4` | 'FrontEnd/Screen/PlatformTopBG_B', 'FrontEnd/Screen/PuzzleTopBG_B', 'FrontEnd/Screen/RaceTopBG', 'FrontEnd/Screen/GameModeTopBG' |
| `0x0210435c`..`0x02104afc` | `0x7a0` | 2/10 | `0x3f2` | `0x02123254`..`0x02123377` | `0x0212324c` | 'FrontEnd/Screen/LanguageSelectUSBottomBG', 'FrontEnd/Screen/LanguageSelectBottomBG', 'FrontEnd/Screen/EnglishUSTopBG', 'FrontEnd/Screen/FrenchTopBG' |
| `0x02104afc`..`0x02104d2c` | `0x230` | 2/7 | `0xd4` | `0x0212339c`..`0x0212349b` | `0x02123394` | 'Frontend/Screen/MultiPlayerTopBG', 'FrontEnd/Screen/GenericSixButtonBottomBG', 'ButtonHotseat', 'ButtonMultiCardPlay' |
| `0x02104d2c`..`0x02104fa8` | `0x27c` | 2/5 | `0x170` | `0x021234c8`..`0x0212357a` | `0x021234c0` | 'Frontend/Screen/MultiPlayerTopBG', 'Frontend/Screen/GenericBlankButtonBG', 'NetworkErrorTitle', 'NetError' |
| `0x02104fa8`..`0x02105194` | `0x1ec` | 7/0 | `0x114` | `0x02123590`..`0x0212366c` | `0x02123588` | 'Frontend/Screen/MultiPlayerTopBG', 'FrontEnd/Screen/GenericSixButtonBottomBG', 'ButtonCreateGame', 'ButtonJoinGame' |
| `0x02105194`..`0x02106eec` | `0x1d58` | 4/5 | `0xed4` | `0x02123698`..`0x02123794` | `0x02123690` | 'FE/Screen/ReputationRecordsTopBG', 'FE/Screen/GenericBottomBG', 'ButtonMultiRecords', 'Championship' |
| `0x02106eec`..`0x0210844c` | `0x1560` | 2/12 | `0x67c` | `0x021237b8`..`0x02123891` | `0x021237b0` | 'Frontend/Screen/SendTrackTopBG', 'NetShareClientWait', '%s - %s', 'Frontend/Screen/GenericBlankButtonBG' |
| `0x0210844c`..`0x02109098` | `0xc4c` | 2/9 | `0x530` | `0x021238a8`..`0x02123973` | `0x021238a0` | 'Frontend/Screen/SendTrackTopBG', 'Frontend/Screen/GenericBlankButtonBG', 'NetShareComplete', 'NetShareActive' |
| `0x02109098`..`0x02109380` | single card play, waiting for the host's settings `Unk_ov003_02109368`, `.rodata` `0x02121800`..`0x02121808`, `.data` `0x02123984`..`0x02123a30` | done (`src/overlay3/single_card_wait_host.cpp`) |
| `0x02109380`..`0x0210965c` | network warning screen `Unk_ov003_0210963c` (the base's vf11 copy `0x021093b0`), `.rodata` `0x02121808`..`0x0212180c`, `.data` `0x02123a30`..`0x02123a94` | done (`src/overlay3/network_warning.cpp`) |
| `0x0210965c`..`0x021097d4` | single card play, download complete `Unk_ov003_021097bc`, `.data` `0x02123a94`..`0x02123b50` | done (`src/overlay3/single_card_download_complete.cpp`) |
| `0x02109098`..`0x02109380` | `0x2e8` | 2/7 | `0x120` | `0x0212398c`..`0x02123a23` | `0x02123984` | 'Frontend/Screen/MultiPlayerTopBG', 'Frontend/Screen/GenericBlankButtonBG', 'MultiCardTitle', 'NetWaitFor' |
| `0x02109380`..`0x0210965c` | `0x2dc` | 1/7 | `0x12c` | `0x02123a38`..`0x02123a88` | `0x02123a30` | 'NetworkWarningTitle', 'NetWarning' |
| `0x0210965c`..`0x021097d4` | `0x178` | 2/5 | `0xb4` | `0x02123a9c`..`0x02123b39` | `0x02123a94` | 'Frontend/Screen/MultiPlayerTopBG', 'Frontend/Screen/GenericBlankButtonBG', 'ButtonSingleCardPlay', 'NetDownloadComplete' |
| `0x021097d4`..`0x02109ad4` | `0x300` | 4/6 | `0xe4` | `0x02123b58`..`0x02123c9f` | `0x02123b50` | 'FrontEnd/Screen/OptionsTopScreenBG', 'FrontEnd/Screen/GenericSixButtonBottomBG', 'OptionsLangSelectButton', 'OptionsControlOptionsButton' |
| `0x02109ad4`..`0x0210a0f0` | `0x61c` | 2/8 | `0x270` | `0x02123ccc`..`0x02123db5` | `0x02123cc4` | 'FrontEnd/Screen/ControlsTopBG', 'FrontEnd/Screen/GenericBlankButtonBG', 'ControlOptionsMenuTitle', 'ControlHandedPrefix' |
| `0x0210a0f0`..`0x0210a828` | `0x738` | 2/8 | `0x3a6` | `0x02123dcc`..`0x02123ee6` | `0x02123dc4` | 'FrontEnd/Screen/DisplayTopBG', 'FrontEnd/Screen/GenericBlankButtonBG', 'DisplayOptionsMenuTitle', 'StadiumCamera' |
| `0x0210a828`..`0x0210abf0` | `0x3c8` | 2/8 | `0x1b0` | `0x02123f00`..`0x02123fc1` | `0x02123ef8` | 'FrontEnd/Screen/SoundTopBG', 'FrontEnd/Screen/GenericBlankButtonBG', 'AudioMenuTitle', 'SoundModePrefix' |
| `0x0210abf0`..`0x0210afb4` | `0x3c4` | 10/6 | `0x22c` | `0x02123fe0`..`0x021240e3` | `0x02123fd8` | 'FrontEnd/Screen/CreditsTopBG', 'FrontEnd/Screen/TileMapOverlayBG', 'FrontEnd/Screen/CreditsBottomBG', 'FE/Cell/FrontEnd' |
| `0x0210afb4`..`0x0210c084` | `0x10d0` | 3/7 | `0x3e8` | (the credits' base class `Unk_ov003_0210c048`; `0x0210c084`, its last template copy, too) | `0x02124100` |  |
| `0x0210c084`..`0x0210c258` | `0x1d4` | 2/8 | `0xb0` | `0x02124178`..`0x02124234` | `0x02124170` | 'FrontEnd/Screen/NetworkTopBG', 'FrontEnd/Screen/ShopFourButtonBottomBG', 'NetShareHostTitle' |
| `0x0210c258`..`0x0210c44c` | `0x1f4` | 2/7 | `0x118` | `0x02124250`..`0x0212431b` | `0x02124248` | 'FrontEnd/Screen/DataShareTopBG', 'FrontEnd/Screen/GenericBlankTopBG', 'YesButtonText', 'NoButtonText' |
| `0x0210c44c`..`0x0210c654` | `0x208` | 3/9 | `0xd4` | `0x02124350`..`0x02124427` | `0x02124348` | 'Frontend/Screen/MultiPlayerTopBG', 'FrontEnd/Screen/GenericSixButtonBottomBG', 'ButtonShare', 'ButtonSend' |
| `0x0210c654`..`0x0210c80c` | `0x1b8` | 2/5 | `0xb0` | `0x02124454`..`0x0212456d` | `0x0212444c` | 'FrontEnd/Screen/ResultsTopBG', 'FrontEnd/Screen/GenericSixButtonBottomBG', 'StatisticsRaceButton', 'StatisticsPlatformButton' |
| `0x0210c80c`..`0x0210dd84` | `0x1578` | 4/16 | `0x59c` | `0x021246d0`..`0x02124966` | `0x021246c8` | 'FrontEnd/Screen/GenericBlankTopBG_B', 'FrontEnd/Screen/GenericBlankBottomBG_B', 'TrackStadiumPrefix', 'TrackDesertPrefix' |
| `0x0210dd84`..`0x0210ddc4` | `0x40` | 0/2 | `0x24` |  |  |  |
| `0x0210ddc4`..`0x0210de04` | `0x40` | 0/2 | `0x24` |  |  |  |
| `0x0210de04`..`0x0210de44` | `0x40` | 0/2 | `0x24` |  |  |  |
| `0x0210de44`..`0x0210e5d0` | `0x78c` | 10/10 | `0x1dc` | `0x0212498c`..`0x021249c1` | `0x02124984` | 'cars/%s/%d/lod%d' |
| `0x0210e5d0`..`0x0210f570` | `0xfa0` | 0/9 | `0x728` | `0x021249f8`..`0x02124aab` | `0x021249fc` | 'CarName%s', '%d/%d', 'FrontEnd/screen/VehicleSelectBackGround', 'FrontEnd/screen/VehicleSelectTopBG' |
| `0x0210f570`..`0x021111b4` | `0x1c44` | 0/17 | `0x98c` | `0x02124ac8`..`0x02124ac8` | `0x02124ac0` |  |
| `0x021111b4`..`0x02112aa8` | `0x18f4` | 1/31 | `0x3d6` | `0x02124b34`..`0x02124c24` | `0x02124b74` | 'Memory allocation failure', 'vector length error' |
| `0x02112aa8`..`0x02112d68` | `0x2c0` | 3/2 | `0x254` | `0x02124c30`..`0x02124c30` | `0x02124c28` |  |
| `0x02112d68`..`0x02115570` | `0x2808` | 2/16 | `0x12d8` | `0x02124c54`..`0x02124d6f` | `0x02124c4c` | 'Frontend/Screen/MultiPlayerTopBG', 'Frontend/Screen/GenericBlankButtonBG', 'NetDownloadDesc', 'NetDownloadTitle' |
| `0x02115570`..`0x02115fec` (corrected: `0x02115fdc`, the parts' constructor, is this object's) | `0xa7c` | 10/0 | `0x294` | `0x02124de0`..`0x02124de0` | `0x02124dd8` |  |
| `0x02115fec`..`0x02117010` | `0x1024` | 5/7 | `0x558` | `0x02124df0`..`0x02125138` | `0x02124de8` | 'Frontend/Screen/MultiPlayerTopBG', 'Frontend/Screen/GenericBlankButtonBG', 'HotseatDifficultyPrefix', 'HotseatDifficultyPractice' |
| `0x02117010`..`0x02117794` | `0x784` | 2/8 | `0x3d0` | `0x02125154`..`0x02125271` | `0x0212514c` | 'Frontend/Screen/HotSeatTopBG', 'Frontend/Screen/GenericBlankButtonBG', 'HotseatPlayersSelectMenuTitle', 'HotseatPlayersPrefix' |
| `0x02117794`..`0x02117e0c` | `0x678` | 4/7 | `0x334` | `0x0212528c`..`0x021253d9` | `0x02125284` | 'FrontEnd/Screen/DeleteGameDataTopBG', 'FrontEnd/Screen/GenericBlankBottom_1bit', 'DataMenuTitle', 'DataDeleteAllMsg1' |
| `0x02117e0c`..`0x02117fd0` | `0x1c4` | 4/4 | `0xb0` | `0x02125404`..`0x021254e1` | `0x021253fc` | 'FrontEnd/Screen/DeleteGameDataTopBG', 'FrontEnd/Screen/GenericSixButtonBottomBG', 'DataMenuTitle', 'DeleteCustomButton' |
| `0x02117fd0`..`0x02118644` | `0x674` | 7/11 | `0x240` | `0x02125584`..`0x021257d0` | `0x02125634` | 'FrontEnd/Screen/ShopTopScreenBG', 'FrontEnd/Screen/GenericSixButtonBottomBG', 'EnvironmentStadiumTitle', 'EnvironmentDesertTitle' |
| `0x02118644`..`0x0211880c` | `0x1c8` | 0/6 | `0x84` | `0x021256b8`..`0x021256b8` | `0x021256b0` |  |
| `0x0211880c`..`0x021189d4` | `0x1c8` | 0/6 | `0x84` | `0x02125734`..`0x02125734` | `0x0212572c` |  |
| `0x021189d4`..`0x02118c10` | `0x23c` | 5/6 | `0x9c` | `0x021257ec`..`0x02125978` | `0x021257e4` | 'ShopSkinsButton', 'ShopSkinsButton', 'ShopSkinsButton' |
| `0x02118c10`..`0x02118e18` | `0x208` | 0/6 | `0x9c` | `0x02125868`..`0x02125868` | `0x02125860` |  |
| `0x02118e18`..`0x02119020` | `0x208` | 0/6 | `0x9c` | `0x021258e4`..`0x021258e4` | `0x021258dc` |  |
| `0x02119020`..`0x02119154` | `0x134` | 3/6 | `0x54` | `0x02125990`..`0x02125b24` | `0x02125988` | 'ShopTracksButton', 'ShopTracksButton', 'ShopTracksButton' |
| `0x02119154`..`0x02119264` | `0x110` | 0/6 | `0x54` | `0x02125a0c`..`0x02125a0c` | `0x02125a04` |  |
| `0x02119264`..`0x02119374` | `0x110` | 0/6 | `0x54` | `0x02125a88`..`0x02125a88` | `0x02125a80` |  |
| `0x02119374`..`0x02119614` | `0x2a0` | 4/9 | `0xb0` | `0x02125cc0`..`0x02125dd0` | `0x02125cb8` | 'FrontEnd/Screen/EnvironmentTopBG', 'FrontEnd/Screen/GenericSixButtonBottomBG', 'EnvironmentStadiumButton', 'EnvironmentDesertButton' |
| `0x02119614`..`0x02119654` | `0x40` | 0/2 | `0x24` |  |  |  |
| `0x02119654`..`0x02119694` | `0x40` | 0/2 | `0x24` |  |  |  |
| `0x02119694`..`0x02119e44` | `0x7b0` | 19/0 | `0x390` | `0x02125e0c`..`0x02125f14` | `0x02125e04` | 'FrontEnd/Screen/GenericBlankBottom_1bit', 'YesButtonText', 'NoButtonText', 'EnvironmentStadiumTitle' |
| `0x02119e44`..`0x0211a4b4` | `0x670` | 7/0 | `0x3b4` | `0x02125f58`..`0x02126013` | `0x02125f50` | 'FrontEnd/Screen/GenericBlankButtonBG', 'EnvironmentStadiumTitle', 'EnvironmentDesertTitle', 'EnvironmentRallyTitle' |
| `0x0211a4b4`..`0x0211b4c4` | `0x1010` | 3/9 | `0x55c` | `0x02126048`..`0x021263e8` | `0x02126040` | 'Frontend/Screen/HotSeatTopBG', 'Frontend/Screen/GenericBlankButtonBG', 'HotseatDifficultyPrefix', 'HotseatDifficultyPractice' |
| `0x0211b4c4`..`0x0211bb2c` | `0x668` | 3/18 | `0x29c` | `0x02126400`..`0x0212643c` | `0x021263f8` | 'FrontEnd/Screen/GenericBlankButtonBG' |
| `0x0211bb2c`..`0x0211bc88` | `0x15c` | 0/6 | `0x104` | `0x0212646c`..`0x0212646c` | `0x02126464` |  |
| `0x0211bc88`..`0x0211bf74` | `0x2ec` | 27/4 | `0xb0` | `0x02126490`..`0x0212657e` | `0x02126488` | 'FrontEnd/Screen/GenericSixButtonBottomBG', 'FrontEnd/Screen/SunsetTopBG', 'DaytimeMenuTitle', 'DaytimeSunriseButton' |
| `0x0211bf74`..`0x0211c938` (corrected: the vector's MSL copies to `0x0211c938` are this object's) | `0x9c4` | 0/14 | `0x35c` | `0x021265b0`..`0x02126687` | `0x021265a8` | 'LBNintendo/Screen/LBNintendo', 'Focus/Screen/FocusSplash', 'Focus/Screen/Nadeo', 'Firebrand/Screen/Firebrand' |
| `0x0211c938`..`0x0211d3f4` (corrected, see above) | `0xabc` | 0/13 | `0x290` | `0x021265cc`..`0x02126885` | `0x021266bc` | 'Memory allocation failure', 'vector length error', 'CheatUnlockMsgTracks', 'CheatUnlockMsgBlocks' |
| `0x0211d3f4`..`0x0211d59c` (corrected 2026-12-10: not an object of its own; ARM D1/D0 copies of the class whose Thumb functions follow, vtable `0x021268ac`) | `0x1a8` | 2/0 | `0xd8` |  |  |  |
| `0x0211d59c`..`0x0211e1fc` (with the two ARM copies above: one object `0x0211d3f4`..`0x0211e1fc`; `.data` from `0x021268a4`, vtable `0x021268ac`, std::string and vector messages to about `0x021269f8`) | `0xc60` | 0/8 | `0x30c` | `0x021268a4`..`0x021269ab` | `0x021268ac` | 'cars/%s/%d/lod%dshop', 'cars/%s/%d/lod%d', 'cars/%s/lwheel' |
| `0x0211e1fc`..`0x0211e68c` | `0x490` | 4/6 | `0x1f4` | `0x02126a00`..`0x02126ae4` | `0x021269f8` | 'FrontEnd/Screen/ProfileTopBG', 'FrontEnd/Screen/GenericSixButtonBottomBG', '[%uc]', 'ProfilePlayButton' |
| `0x0211e68c`..`0x0211ec74` | `0x5e8` | 4/7 | `0x224` | `0x02126b14`..`0x02126c47` | `0x02126b0c` | 'FrontEnd/Screen/ProfileTopBG', 'FrontEnd/Screen/GenericThreeButtonBottom', 'ProfileSelectNewSlot', 'ProfileSelectBlankSlot' |
| `0x0211ec74`..`0x0211fc08` | `0xf94` | 0/14 | `0x40e` | `0x02126c7c`..`0x02126dc1` | `0x02126c74` | 'LoadChallengeLastUpdate', '%s %02u/%02u/%02u - %02u:%02u', 'LoadChallengeBlocks', '%s %u' |
| `0x0211fc08`..`0x021217ec` | `0x1be4` | 0/18 | `0x980` | `0x02126cf0`..`0x02126cf4` |  |  |

The `0x40`-byte Thumb pairs (`0x021012f8`, `0x02101338`, ...) are a class's D0/D1 with no other function: classes
whose constructor is inline in the next object.

## Order of work

Small screens first, each the model for its siblings; the race and editor code later, the big pieces last.

Overlay 2:

| range | what | state |
|---|---|---|
| `0x021019d8`..`0x02101cd0` | quick race end screen `Unk_ov002_02101cb0`, `.data` `0x0212c870`..`0x0212c9c0` | done (`src/overlay2/ov002_quick_race_done_screen.cpp`) |
| `0x020ffe00`..`0x021019d8` | pause screen `Unk_ov002_0210199c`, `.data` `0x0212c740`..`0x0212c870` | done (`src/overlay2/ov002_pause_screen.cpp`) |
| `0x02110888`..`0x021108dc` | one ARM function (`0x54`): slot 1 of an iterator vtable (`0x0212d280`) in `0x0210f770`'s `.data`; part of `0x0210f770`..`0x021108dc` | not an object of its own (`docs/2026-12-10_object_ov002_021108dc_notes.md`) |
| `0x021108dc`..`0x02110e78` | players' base class `Unk_ov002_02110e00`, `.data` `0x0212d2c8`..`0x0212d30c` | done (`src/overlay2/ov002_player.cpp`) |
| `0x02110e78`..`0x02111758` | ghost player `Unk_ov002_0211171c`, `.data` `0x0212d30c`..`0x0212d368` | done but vf9 (`src/overlay2/ov002_ghost_player.cpp`, `src/unk_ov002_0211149c.cpp`; vf9 draft in `docs/drafts/`) |
| `0x02111758`..`0x02111d04` | driving player `Unk_ov002_02111c84` (vf9 is ITCM `0x01fff43c`), `.data` `0x0212d368`..`0x0212d3ac` | done (`src/overlay2/ov002_local_player.cpp`) |
| `0x02111d04`..`0x021125a8` | network player `Unk_ov002_02112538`, `.data` `0x0212d3ac`..`0x0212d3f0` | done but `func_ov002_02111f44` (`src/overlay2/ov002_network_player_park.cpp`, `src/unk_ov002_021123b0.cpp`; draft in `docs/drafts/`) |
| `0x0211f2e4`..`0x0211fa40` | fixed camera `Unk_ov002_0211f8b4` (camera kind 3, `"config/cameras"` bumper settings), `.data` `0x0212da6c`..`0x0212db20` | done (`src/overlay2/ov002_sound_source_handler.cpp`) |
| `0x02123a88`..`0x02124314` | test-drive HUD `Unk_ov002_0212426c` (not `0x02123a10`: `0x021239c8`..`0x02123a88` is the FOV trigger handler), `.data` `0x0212dcd0`..`0x0212dd28` | done (`src/overlay2/ov002_puzzle_test_drive.cpp`) |
| `0x0211e7ac`..`0x0211f2e4` | trigger kinds `Unk_027e0bb0` (DTCM `0x027e0bb0`), the finish line and box handlers and their plane and box triggers, one unit (not three; the cameras `0x0211f2e4`..`0x0211fa40` are another), `.data` `0x0212d92c`..`0x0212da6c`, `__sinit` `0x0212c550`, `.bss` `0x0212e5dc`..`0x0212e668` | done (`src/overlay2/ov002_track_object_handlers_data.cpp`) |

Then the HUD (`0x02123a10`..`0x02124314`), triggers (`0x0211e7ac`), cull index and cameras (`0x0211eba4`..
`0x0211fa40`, with `__sinit` `0x0212c550`), the tiny classes (`0x021275d8`..`0x02128448`, one file),
then the large pieces, flagged: the editor `0x02101cd0`..`0x0210a6e8` (`0x8a18`, three big functions and the
`0x4c0` `__sinit`), cars `0x0210bddc`..`0x0210e4d0` (`0x0210d6a4`, `0xe2c`), the race `0x021125a8`..`0x021169d4`
(`0x442c`, 68 ARM functions), audio `0x02116a2c`..`0x0211d9b0` (`0x6f84`), track pieces `0x0212435c`..
`0x021275d8` and track loading `0x021284c8`..`0x0212b618` (`0x89c` function).

Overlay 3:

| range | what | state |
|---|---|---|
| `0x020ffe00`..`0x021004ac` | hot seat challenge screen, vtable `0x02121c60`, `Unk_ov003_02100468` | done (`src/overlay3/multiplayer_challenge_select.cpp`) |
| `0x021004ac`..`0x02100674` | main menu (`"ConceptTopBG"`, six buttons), `Unk_ov003_0210065c`, `.data` `0x02121d48`..`0x02121e6c` | done (`src/overlay3/main_menu.cpp`) |
| `0x02100674`..`0x02100824` | shop menu, vtable `0x02121e6c` | done (`src/overlay3/shop_menu.cpp`) |
| `0x02100824`..`0x02100a00` | editor menu, vtable `0x02121f80` | done (`src/overlay3/editor_menu.cpp`) |
| `0x02100a00`..`0x02100c3c` | profile menu, vtable `0x021220a0` | done (`src/overlay3/profile_menu.cpp`) |
| `0x02100c3c`..`0x021013f8` | environment menu: base `Unk_ov003_021221d8` and `Unk_ov003_02100c9c`/`cc4`/`cec`/`d14`, `.data` `0x021221d8`..`0x02122688`, `__sinit` `0x02121900`, `.bss` `0x02126de0` | done (`src/overlay3/environment_select.cpp`) |
| `0x021013f8`..`0x021037c0` | records screens: base `Unk_ov003_02103314` (vtable `0x0212270c`) and `Unk_ov003_021019ec`/`02101990`/`02101978` (vtables `0x02122688`, `0x02122814`, `0x02122790`), `.data` `0x02122688`..`0x02122c64`, `__sinit` `0x02121918`, `.ctor` `0x02121c18`, `.bss` `0x02126de8`..`0x02126e00` | done (`src/overlay3/records_screens.cpp`) |
| `0x021037c0`..`0x02103f74` | game mode difficulty menu: base `Unk_ov003_02122c64` and `Unk_ov003_02103864`/`0210383c`/`02103814`, `.data` `0x02122c64`..`0x021230d4`, `__sinit` `0x02121958`, `.bss` `0x02126e00` (`0x0210367c`..`0x021037c0` belong to the records object) | done (`src/overlay3/difficulty_menu.cpp`) |
| `0x02103f74`..`0x0210435c` | solo menu `Unk_ov003_02104344`, `.data` `0x021230d4`..`0x0212324c` | done (`src/overlay3/solo_menu.cpp`) |
| `0x0210435c`..`0x02104afc` | language select `Unk_ov003_02104ae0`, `.data` `0x0212324c`..`0x02123394`, `__sinit` `0x02121970`, DTCM `0x027e0bbc`..`0x027e0bfc` | done (`src/overlay3/language_select.cpp`) |
| `0x02104afc`..`0x02104d2c` | multiplayer menu, vtable `0x02123394`, `Unk_ov003_02104d14` | done (`src/overlay3/multiplayer_menu.cpp`) |
| `0x02104d2c`..`0x02104fa8` | network error screen `Unk_ov003_02104f90`, `.data` `0x021234c0`..`0x02123588` | done (`src/overlay3/network_error.cpp`) |
| `0x02104fa8`..`0x02105194` | single card play menu (create/join game) `Unk_ov003_02105170`, all ARM, `.data` `0x02123588`..`0x02123690` | done (`src/overlay3/single_card_play.cpp`) |
| `0x02105194`..`0x02106f30` | the multiplayer records screen `Unk_ov003_02106e70` (index `0x4b`; vf8 `0x02105f9c` sets the opponents' count to 0, so only `"NoMPRec"` shows), ARM D1/D0/vf10/vf11 first, the vector's `~__vec_deleter` `0x02106eec` last (not the send track's), `.data` `0x02123690`..`0x021237b0`, no `.bss`/`.init` (`0x02121b18` is not its) | done (`src/overlay3/multiplayer_records.cpp`) |
| `0x02106f30`..`0x0210844c` | send track, receiving side `Unk_ov003_021083cc` (not from `0x02106eec`: that ARM template copy is `0x02105194`..`0x02106eec`'s), `.data` `0x021237b0`..`0x021238a0`, `.bss` `0x02126e08` | done (`src/overlay3/send_track_recv.cpp`) |
| `0x0210844c`..`0x02109098` | send track, sending side `Unk_ov003_02109074`, `.data` `0x021238a0`..`0x02123984`, `.bss` `0x02126e0c` (the share host menu's record) | done (`src/overlay3/send_track_send.cpp`) |
| `0x021097d4`..`0x02109ad4` | options menu, vtable `0x02123b50`, `Unk_ov003_02109ab4` | done but vf3 `0x02109a40` (split: `src/overlay3/options_menu.cpp`, `src/unk_ov003_02109ab4.cpp`; draft 1 row off) |
| `0x02109ad4`..`0x0210a0f0` | control options menu `Unk_ov003_0210a0b8` (hand, rumble), `.rodata` `0x0212180c`..`0x02121814`, `.data` `0x02123cc4`..`0x02123dc4` | done (`src/overlay3/control_options.cpp`) |
| `0x0210a0f0`..`0x0210a828` | display options menu `Unk_ov003_0210a800` (cameras, opponents' names), `.rodata` `0x02121814`..`0x02121824`, `.data` `0x02123dc4`..`0x02123ef8` | done (`src/overlay3/display_options.cpp`) |
| `0x0210a828`..`0x0210abf0` | sound menu `Unk_ov003_0210abd0` (sound mode), `.rodata` `0x02121824`..`0x02121838`, `.data` `0x02123ef8`..`0x02123fd8` | done (`src/overlay3/sound_menu.cpp`) |
| `0x0210abf0`..`0x0210afb4` | credits `Unk_ov003_0210af94` (scrolling texts from `"config/credits"`), on the base `Unk_ov003_0210c048` (`src/overlay3/scrolling_text_base.h`), `.data` `0x02123fd8`..`0x02124100` | done (`src/overlay3/credits.cpp`) |
| `0x0210afb4`..`0x0210c0b0` | the credits' base class `Unk_ov003_0210c048` (scrolling texts; its last function `0x0210c084` is a template copy), `.data` `0x02124100`..`0x02124170` | done (`src/overlay3/credits_base.cpp`) |
| `0x0210c0b0`..`0x0210c258` | share host menu (tracks to send) `Unk_ov003_0210c230`, `.data` `0x02124170`..`0x02124248` (`0x0210c084` is the object before's) | done (`src/overlay3/share_host_menu.cpp`) |
| `0x0210c258`..`0x0210c44c` | data share confirmation `Unk_ov003_0210c434` (`src/overlay3/data_share_confirm.h`), `.rodata` `0x02121838`..`0x0212189c`, `.data` `0x02124248`..`0x02124348` | done (`src/overlay3/data_share_confirm.cpp`) |
| `0x0210c44c`..`0x0210c654` | share menu (send/receive) `Unk_ov003_0210c63c`, `.data` `0x02124348`..`0x0212444c` | done (`src/overlay3/share_menu.cpp`) |
| `0x0210c654`..`0x0210c80c` | statistics (results) menu, vtable `0x0212444c`, `Unk_ov003_0210c7f4` | done (`src/overlay3/statistics_menu.cpp`) |
| `0x0210c80c`..`0x0210de84` | the statistics pages: base `Unk_ov003_0210dd30` and `Unk_ov003_0210c894`/`0210c874`/`0210c854`/`0210c834` (indexes `0x89`..`0x8c`; with the `0x40` pairs and the eight ARM vf15/vf16 copies up to `0x0210de84`, so the survey's cuts at `0x0210dd84`, `0x0210ddc4`, `0x0210de04`, `0x0210de44` are one object), `.init` `0x02121a54`..`0x02121a6c`, `.ctor` `0x02121c28`..`0x02121c2c`, `.data` `0x02124598`..`0x02124984`, `.bss` `0x02126e38`..`0x02126e40` | done (`src/overlay3/statistics_pages.cpp`) |
| `0x0210de84`..`0x0210e5d0` | the car viewer `Unk_ov003_0210e594`, the vehicle select's base (loads `"cars/%s/%d/lod%d"` into an elVisual3d; vf7/vf8 ARM copies first), `.data` `0x02124984`..`0x021249f8` (the vtable, the strings and the `basic_string` error strings of the inline `std::string` functions), no `.bss`/`.init` | done (`src/overlay3/car_viewer.cpp`) |
| `0x0210e5d0`..`0x0210f570` | the vehicle select `Unk_ov003_0210f504` (on the car viewer, whose class is now `src/overlay3/car_viewer.h`), `.init` `0x02121a6c`..`0x02121abc`, `.ctor` `0x02121c2c`..`0x02121c30`, `.data` `0x021249f8`..`0x02124ac0`, `.bss` `0x02126e40`..`0x02126e60` | done (`src/overlay3/vehicle_select.cpp`) |
| `0x0210f570`..`0x02111904` | the list screens' base `Unk_ov003_0211113c` (the twin of the second half of the main module's `Unk_020bb914`, with its vector template copies; the survey's cut at `0x021111b4` is wrong), `.init` `0x02121abc`..`0x02121aec`, `.ctor` `0x02121c30`..`0x02121c34`, `.data` `0x02124ac0`..`0x02124b64`, `.bss` `0x02126e60`..`0x02126e70` | done (`src/overlay3/list_screen_base.cpp`) |
| `0x02115570`..`0x02115fec` | the backgrounds' cross-fader `Unk_027e0bfc` (`data_027e0bfc`), ARM, `.data` `0x02124dd8`..`0x02124de8` (vtable) | draft: 8/11 match, `0x02115570`/`0x02115794` one row, `0x02115b94` registers (`docs/drafts/unk_ov003_02115570.cpp.txt`) |
| `0x02115fec`..`0x02117010` | the network game's setup (named the hot seat's at first; the hot seat's is `0x0211a4b4`) `Unk_ov003_02116fe4` (index `0x37`: mode, time limit/points, environment, difficulty, order), `.rodata` `0x021218bc`..`0x021218d0`, `.data` `0x02124de8`..`0x0212514c` | done (`src/overlay3/hotseat_game_setup.cpp`) |
| `0x02117010`..`0x02117794` | the hot seat's player count and names `Unk_ov003_02117748` (index `0x3a`), `.rodata` `0x021218d0`..`0x021218d4`, `.data` `0x0212514c`..`0x02125284` | done (`src/overlay3/hotseat_player_count.cpp`) |
| `0x02117794`..`0x02117e0c` | the delete data screen `Unk_ov003_02117dd8` (index `0xd`: asks twice, deletes a profile, the custom tracks or all; `func_ov003_021177f4` sets what), `.data` `0x02125284`..`0x021253fc` | done (`src/overlay3/delete_data_screen.cpp`) |
| `0x02111904`..`0x02112aa8` | the screens' base `Unk_ov003_02112a20` (the twin of the first half of the main module's `Unk_020bb914`; the survey's cut at `0x021111b4` is wrong: `0x0210f570`..`0x02111904` is `Unk_ov003_0211113c` with its vector template copies), ARM vf7 copy first, `.rodata` `0x0212189c`..`0x021218bc`, `.init` `0x02121aec`..`0x02121b18`, `.ctor` `0x02121c34`..`0x02121c38`, `.data` `0x02124b64`..`0x02124c28`, `.bss` `0x02126e70`..`0x02126e80` | done (`src/overlay3/front_end_screen.cpp`) |
| `0x02112aa8`..`0x02112d68` | the race starter `Unk_ov003_02112d48` (screen `0x5b`: vf3 starts the race the menu state `data_027e0c00` describes), ARM D1/vf4/D0 copies first, `.data` `0x02124c28`..`0x02124c4c` (the vtable only) | done (`src/overlay3/race_starter.cpp`) |
| `0x02117e0c`..`0x02117fd0` | delete data menu, vtable `0x021253fc`, `Unk_ov003_02117fb8` | done (`src/overlay3/delete_data_menu.cpp`) |
| `0x02117fd0`..`0x02118458` | the shop lists' base class `Unk_ov003_02118444` (vf28 adds a thing to buy), `.data` `0x02125508`..`0x02125634` | done (`src/overlay3/shop_lists_base.cpp`) |
| `0x02118458`..`0x021189d4` | the shop's block lists `Unk_ov003_021189b4`/`021187ec`/`02118624` (indices `0x7e`..`0x80`, on the main module's `Unk_020d0734`; one object, not the three pieces of the table above), `.data` `0x02125634`..`0x021257e4` | done (`src/overlay3/shop_block_lists.cpp`) |
| `0x021189d4`..`0x02119020` | the shop's skin lists `Unk_ov003_02119000`/`02118df8`/`02118bf0` (indices `0x81`..`0x83`, on `Unk_ov003_0211e1b0`; one object, with the copies of the base's vf10/vf11 that the link keeps), `.data` `0x021257e4`..`0x02125988` | done (`src/overlay3/shop_skin_lists.cpp`) |
| `0x02119020`..`0x02119374` | the shop's track lists `Unk_ov003_0211935c`/`0211924c`/`0211913c` (indices `0x84`..`0x86`, on `Unk_ov003_02118444`; one object), `.data` `0x02125988`..`0x02125b38` | done (`src/overlay3/shop_track_lists.cpp`) |
| `0x02119374`..`0x021196dc` | the shop's environment menu: base `Unk_ov003_02125b38` and `Unk_ov003_02119414`/`021193f4`/`021193d4` (with the `0x40` pairs and the nine ARM vf27..vf29 copies up to `0x021196dc`), `.data` `0x02125b38`..`0x02125e04` | done (`src/overlay3/shop_environment_menu.cpp`) |
| `0x021196dc`..`0x02119e44` | the shop's purchase confirmation `Unk_ov003_02119e20` (index `0x79`, all ARM), `.data` `0x02125e04`..`0x02125f50` | done (`src/overlay3/shop_purchase_confirm.cpp`) |
| `0x02119e44`..`0x0211a4b4` | the shop's not enough coins screen `Unk_ov003_0211a490` (index `0x7a`, all ARM), `.data` `0x02125f50`..`0x02126040` | done (`src/overlay3/shop_insufficient_funds.cpp`) |
| `0x0211a4b4`..`0x0211b4c4` | the hot seat's game setup `Unk_ov003_0211b498` (index `0x39`: tries or time attack, limit, environment, difficulty, order; key 1000 to the player count `0x3a`), `.rodata` `0x021218d4`..`0x021218e8`, `.data` `0x02126040`..`0x021263f8` (so `0x02115fec`, index `0x37`, is the network game's setup) | done (`src/overlay3/hotseat_game_setup_2.cpp`) |
| `0x0211b4c4`..`0x0211bb2c` | the message screen `Unk_ov003_0211badc` (index `0x96`) and the fourteen C setters other screens fill it with, `.init` `0x02121b2c`..`0x02121b44`, `.ctor` `0x02121c3c`..`0x02121c40`, `.data` `0x021263f8`..`0x02126464`, `.bss` `0x02126e88`..`0x02126e90` | done (`src/overlay3/message_screen.cpp`) |
| `0x0211bb2c`..`0x0211bc88` | `Unk_ov003_0211bc68` (derived from `Unk_02042750`: applies a language change, then `0x90`), `.data` `0x02126464`..`0x02126488` | done (`src/overlay3/language_change_handler.cpp`) |
| `0x0211bc88`..`0x0211bd7c` | the menu state `Unk_027e0c00` (`data_027e0c00`): its accessors and constructor, ARM, no data | done (`src/overlay3/menu_state.cpp`) |
| `0x0211bd7c`..`0x0211bf74` | time of day menu `Unk_ov003_0211bf5c`, `.data` `0x02126488`..`0x021265a8` | done (`src/overlay3/time_of_day_menu.cpp`) |
| `0x0211bf74`..`0x0211c938` | the splash screens `Unk_ov003_0211c330` (a `std::vector` of records filled by region; the vector's MSL copies `0x0211c68c`..`0x0211c938` follow the constructor), `.data` `0x021265a8`..`0x021266bc` (vtable, "Memory allocation failure", the string pool to "vector length error") | done (`src/overlay3/splash_screens.cpp`) |
| `0x0211c938`..`0x0211d3f4` | the name entry `Unk_ov003_0211d388` (index 8, the twin of the editor's `src/menus/file_name_entry_screen.cpp`; the cheat names; the three C accessors `0x0211cbc8`/`cbe4`/`cbfc`), `.init` `0x02121b44`..`0x02121b5c`, `.ctor` `0x02121c40`..`0x02121c44`, `.data` `0x021266bc`..`0x021268a4`, `.bss` `0x02126e90`..`0x02126e98` | done (`src/overlay3/name_entry.cpp`) |
| `0x0211d3f4`..`0x0211e1fc` | the shop's skin lists' class `Unk_ov003_0211e1b0` (`src/overlay3/shop_skin_viewer.h`; the lists `0x81`..`0x83` derive from it; the twin of the main module's `Unk_020d0734`), ARM D1/D0 first, `.rodata` `0x021218e8`..`0x02121900`, `.data` `0x021268a4`..`0x021269f8` | done (`src/overlay3/shop_skin_viewer.cpp`) |
| `0x0211e1fc`..`0x0211e68c` | the profile menu `Unk_ov003_0211e66c` (index `0x91`), ARM D1/vf10/vf11/D0 first, `.init` `0x02121b5c`, `.ctor` `0x02121c44`, `.data` `0x021269f8`..`0x02126b0c`, `.bss` `0x02126e98`..`0x02126ea0` | done (`src/overlay3/profile_management.cpp`) |
| `0x0211e68c`..`0x0211ec74` | the profile select `Unk_ov003_0211ec54` (index `0x90`), ARM D1/vf10/vf11/D0 first, `.data` `0x02126b0c`..`0x02126c74` | done (`src/overlay3/profile_select.cpp`) |
| `0x0211ec74`..`0x021217ec` | the saved tracks' list `Unk_ov003_0211fbb0` (base of the load challenge screen and the share host menu; the twin of `Unk_020c846c`), with its `std::sort` copies `0x0211fc08`..`0x021217ec` (not a separate object), `.init` `0x02121b74`, `.ctor` `0x02121c48`, `.data` `0x02126c74`..`0x02126de0`, `.bss` `0x02126ea0`..`0x02126f00` | done (`src/overlay3/saved_tracks_list.cpp`) |

Then the other `GenericSixButtonBottomBG` menus (options `0x021097d4`, multiplayer `0x02104afc`, results
`0x0210c654`, delete data `0x02117e0c`, ...), which are the same shape. Flagged: `0x02112d68`..`0x02115570`
(download play, `0x12d8`); `0x02105194`..`0x02106f30` (`0x02105f9c`, `0xed4`), flagged too, is done. (`0x0211fc08`..`0x021217ec`, flagged as two sorts with no vtable, is the `std::sort`
copies of the object before it, `0x0211ec74`: done with it.)

### What the main menu `0x021004ac` needs

Done (2026-12-10): `vf25` takes `(Unk_ov003_0211113c_Items*, Unk_ov003_0211113c_25*)` and the item is `Unk_020d1c4c`
in `src/menus/front_end_menu_item.h` (`docs/2026-12-10_object_ov003_021004ac_notes.md`). What was found before:

Its slots: D1 `0x02100648`, D0 `0x0210062c` (Thumb: the destructor is not inline), vf3 `0x02100624`, vf5
`0x02100608`, vf7 `0x02100600`, vf10/vf11 ARM inline (`"FrontEnd/Screen/ConceptTopBG"`,
`"FrontEnd/Screen/GenericSixButtonBottomBG"`), vf22 ARM inline and empty (`0x021004c4`), vf23 `0x021004c8` (a
switch calling `func_ov003_0211bd38(data_027e0c00, i + 1)` for 0..5), vf25 `0x0210052c` (six items made with
`func_ov003_021111e0(&item, "SoloButton", 0x5c, 0, 0, 0, 0)` and pushed with `func_020d1bdc`, then
`p->unk_10 = 6`, `unk_18`, `unk_1C`). Two things block it:

- `src/overlay3/front_end_menu_item.h` declares `Unk_ov003_0211113c::vf25()` without arguments; it takes the item vector
  and a layout record, as `Unk_020bb914::vf15` does in overlay 2. Changing it renames
  `_ZN18Unk_ov003_0211fbb04vf25Ev` and `_ZN18Unk_ov003_021184444vf25Ev` in overlay 3's `symbols.txt`, which main
  units' vtables refer to.
- `func_020d1bdc` is `std::vector<Unk_020d1c4c>::push_back` (`src/menus/front_end_menu_item_vector_copies.cpp`), the vector the item
  (`Unk_ov003_0211fbb0_Item`, `0x3c` bytes) goes in; the two types are probably one and need joining in a header.

## Notes

- Ghidra's overlay addresses: `arm9_ov002::<addr>` / `arm9_ov003::<addr>`, e.g.
  `curl -s "http://127.0.0.1:8089/decompile_function?address=arm9_ov003::0210052c"`.
- Overlays 0 and 1 (32 bytes each, no relocations into them) were not looked at further.
