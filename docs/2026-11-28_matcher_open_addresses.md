# The auto matcher's open addresses, decided (2026-11-28)

`python tools/bootstrap/auto_matcher.py` on the config of 2026-11-28 leaves 24 addresses with only `plausible`
candidates (102 candidates). All 24 are decided here. The decisions went to `build/interactive_matcher.toml`
(14 picks, 10 rejects; `interactive_matcher.py --cli` then has 0 addresses left), which is not tracked: after a
clone, or when `build/` is lost, the matcher shows them again, and this file says what to answer.
`apply_matches.py --write --partial` with these decisions changes no tracked file.

## Picks: library functions (14)

Every one is inside a library unit linked from its archive, but a byte-identical ROM does not prove a name
when two candidates have the same code (swapping them gives the same bytes). The evidence:

| Address | Name | Evidence | |
|---|---|---|---|
| `0x02007d88` | `GX_DisableBankForTex` | each `GX_DisableBankFor*` in `gx_vramcnt.o` passes its own field of `gGXState`; the ROM's literals are +0x8, +0xa, +0x0, +0x12, +0x14 in this order | certain |
| `0x02007d9c` | `GX_DisableBankForTexPltt` | as above | certain |
| `0x02007db0` | `GX_DisableBankForLCDC` | as above | certain |
| `0x02007dc4` | `GX_DisableBankForSubBG` | as above | certain |
| `0x02007dd8` | `GX_DisableBankForSubOBJ` | as above | certain |
| `0x02026cf8` | `stricmp` | the only candidate | certain |
| `0x0202c358` | `_ZNKSt13bad_exception4whatEv` | returns `"bad_exception"` (`std::exception::what` would return `"exception"`) | certain |
| `0x0202c8f8` | `_ZN3abi20__si_class_type_infoD1Ev` | slot 0 of `_ZTVN3abi20__si_class_type_infoE` (`0x020dc078`; type_info `0x020dc040` names `N3abi20__si_class_type_infoE`) | certain |
| `0x0202c8d0` | `_ZN3abi20__si_class_type_infoD0Ev` | slot 1 of the same vtable; it also calls `operator delete` | certain |
| `0x0202c960` | `_ZN3abi17__class_type_infoD1Ev` | slot 0 of the vtable at `0x020dc088` (type_info `0x020dc04c`, `N3abi17__class_type_infoE`) | certain |
| `0x0202c938` | `_ZN3abi17__class_type_infoD0Ev` | slot 1 of the same vtable | certain |
| `0x0202c918` | `_ZN3abi17__class_type_infoD2Ev` | in no vtable; both `__si_class_type_info` destructors call it, as a derived destructor calls its base's D2 | certain |
| `0x0202d178` | `NNS_G2dGetUnpackedAnimBank` | same code as `NNS_G2dGetUnpackedMCAnimBank` (both tail-call `GetUnpackedAnimBankImpl_`). Its one caller, `func_02079864`, loads `graphics/2dsprites/[common/]<name>.nanr` and passes it in; NANR is this function's format, NMAR the MC one. `vfs.zip` has 45 `.NANR` files and no `.NMAR` or `.NMCR` | certain |
| `0x02023570` | `atoi` | `atoi` and `atol` have the same code in `strtoul.o` (both tail-call `strtol`; `atoll` calls `strtoll`). Its one caller, `func_020589f0`, parses a `.pvs` file (`sets`, `count`, `viewVolume`, ...). Nothing in the ROM tells `int` from `long` here | convention |

## Rejects: game code (10)

| Address | Candidate | Why it is not |
|---|---|---|
| `0x02053314` | `NNSi_SndSeqArcGetSeqCount` | 4-byte Thumb; the candidate is 8-byte ARM, and it is already at `0x02033a88` |
| `0x02053efc` | `lua_gethookcount` | all of Lua is linked from `liblua.a` at `0x02035d44`-`0x0203cfe0`, and the ROM has no `lua_gethookcount` |
| `0x0205ece4` | `NNS_G2dSetRndCoreOamRegisterFunc` | 6-byte Thumb; the candidate is 12-byte ARM. `g2d_renderercore` is not in the ROM (below) |
| `0x02062404` | `OS_GetThreadDestructor` | 6-byte Thumb; the candidate is 8-byte ARM from `os_thread.o`, a unit linked in ARM |
| `0x0207ab34` | `NNS_G2dSetRndCoreAffineOverwriteMode` | 4-byte Thumb; the candidate is 8-byte ARM. `g2d_renderercore` is not in the ROM |
| `0x0208889c` | `OS_SetAlarmTag` | 4-byte Thumb; the candidate is 8-byte ARM from `os_alarm.o`, a unit linked in ARM |
| `ov003:0x0211bc88` | `NNSi_FndGetFreeEndForFrmHeap` | `frameheap.o` is linked in main, and an object's code is all in one module |
| `ov003:0x0211bc90` | `NNS_G3dRenderObjSetInitFunc` | `kernel.o` is linked in main |
| `ov003:0x0211bcf8` | `NNS_G2dSetCellAnimationSpeed` | `g2d_cellanimatio.o` is linked in main |
| `ov003:0x0211bd38` | `NNS_G2dSetRndCoreSurface` | `g2d_renderercore` is not in the ROM |

The four overlay 3 addresses sit in a run of 8-byte getter/setter pairs (`ldr r0,[r0,#0x28]` / `str r1,[r0,#0x28]`,
then `#0x24`, `#0x14`, `#0x10`, `#0x0`): a game class's accessors, which share the field offset of a library one.

**`g2d_renderercore` is not in the ROM.** The eight largest functions of `libnnsg2d.a`'s `g2d_renderercor` and
`g2d_renderer.o`, with relocated words masked, are in neither main nor any overlay. The same search finds
`g2d_cellanimati`'s linked functions (`0x0202da50`, `0x0202db40`). The game draws 2D without NitroSystem's renderer.
