"""The SDK 4.1 headers, as decisions on the 4.0 and 4.2 include trees (read by sdk41_hdr.py).

No Nintendo file is kept here. HEADERS[path under include/] = (form, edits, revision, evidence, why).

form      "4.0"   the file of the 4.0 tree, unchanged (that tree is the English edition)
          "4.2"   the file of the 4.2 tree, unchanged
          "edit"  the file of the 4.2 tree with the edits applied: a revision neither tree holds
edits     ("sub", old, new)         old occurs exactly once and is replaced (no Japanese text: the file is
                                    read as latin-1, as in sdk41_src_edits.py)
          ("drop", marker)          the one line that contains marker is removed
          ("line", marker, new)     the one line that contains marker is replaced by new
          ("log", "1.25")           the $Log entries above that revision are removed
revision  the revision 4.1 held, as far as the $Log tells
evidence  LIB    proven by the recreated libraries: a function the header declares is, or is not, in an
                 object that ROMs confirm, or the object is built from the source revision named
          ROM    proven by the ROMs themselves
          LOG    taken from the change log: the $Log date and the release note (man/ja_JP/changelog.html of
                 the 4.2 tree: Notes 46-xx are 4.1 PR, 47-xx 4.1 RC, 48-xx 4.1 final of 2007/07/10,
                 49-xx and later 4.2)
          GUESS  nothing decides it
A file that is not named must have the same code in both trees (sdk41_hdr.py checks that) and is taken
from the 4.2 tree.

Only patch level 30003 was worked out. version.h is written per SDK version word.
"""

LIB, ROM, LOG, GUESS = "proven by libraries", "proven by ROM", "change log", "guess"

HEADERS = {}
H = HEADERS

# --- taken as 4.2 has them ----------------------------------------------------------------------------------
H["nitro.h"] = ("4.2", [], "1.90", LIB,
                "1.89 (2007/06/11) adds wfs.h; libwfs.a is in every 4.1 set (Note 46-21, 47-05)")
H["nitro/ctrdg/common/ctrdg_common.h"] = ("4.2", [], "1.20", LOG,
                "1.20 (2007/05/09) adds the inline CTRDG_GetPhiClock: Note 46-05 of 4.1 PR. No library object holds it")
H["nitro/fx/fx_mtx43.h"] = ("4.2", [], "1.27", LIB,
                "MTX_LookAt is a function of fx_mtx43.o (confirmed as 4.2's), no longer an inline: Note 46-16")
H["nitro/gx/g3.h"] = ("4.2", [], "1.74", LOG,
                "1.73 (2007/06/11) puts macro arguments in brackets; before 4.1 RC (2007/06/15). No code effect in the libraries")
H["nitro/gx/gx.h"] = ("4.2", [], "1.104", GUESS,
                "4.1 held 1.104 (2007/02/23, Note 46-08: GX_SetVCount refuses to advance the counter or to be called "
                "twice a frame). Its text is not held. 4.2's 1.107 is taken: it has that check plus those of Notes "
                "49-05 and 50-02. 4.0's 1.103 has none. None of the 757 ROMs with a 4.1 word inlines GX_SetVCount")
H["nitro/math/fft.h"] = ("4.2", [], "1.4", LOG, "1.3 (2007/04/20) changes the includes only; before 4.1 PR")
H["nitro/mb/mb_fake_child.h"] = ("4.2", [], "1.10", LIB,
                "MB_FakeSetCompareGGIDCallback is in mb_fake_child.o (confirmed as 4.2's): Note 46-11")
H["nitro/mi.h"] = ("4.2", [], "1.13", LIB, "1.13 (2007/05/14) adds cache.h and device.h; mi_cache.o is in libmi.a: Note 46-13")
H["nitro/mi/allocator.h"] = ("4.2", [], "1.1", LOG, "new in 4.1 RC (Note 47-02); one revision exists. Inline functions only, used by wfs_server.o")
H["nitro/mi/cache.h"] = ("4.2", [], "1.1", LIB, "new in 4.1 PR (Note 46-13); one revision exists; MI_InitCache is in mi_cache.o")
H["nitro/mi/device.h"] = ("4.2", [], "1.1", LOG, "new in 4.1 PR (Note 46-13); one revision exists. Inline functions only")
H["nitro/misc.h"] = ("4.2", [], "1.42", LOG, "1.41 and 1.42 (2007/04/20) add OSi_AbortByUnsupportedRegister; before 4.1 PR. No library object shows it")
H["nitro/os/common/exception.h"] = ("4.2", [], "1.14", LIB,
                "OS_EnableUserExceptionHandlerOnDebugger is in os_exception.o (confirmed as 4.2's)")
H["nitro/os/common/printf.h"] = ("4.2", [], "1.22", LOG, "1.21 (2007/04/20) declares OS_Terminate for FINALROM; before 4.1 PR")
H["nitro/os/common/valarm.h"] = ("4.2", [], "1.12", LOG,
                "1.12 (2007/05/28) renames the handler type in OSVAlarm; before 4.1 RC. The same code comes out either "
                "way (os_valarm.o is 4.0's because of os_valarm.c, not of this header)")
H["nitro/snd/common/midiplayer.h"] = ("4.2", [], "1.5", LOG,
                "1.4 and 1.5 (2007/05/10, 05/17) add the RPN fields; before 4.1 PR (2007/05/18). The structure is used "
                "on the ARM7 side, which was not recreated: no object tests it")
H["nitro/std/string.h"] = ("4.2", [], "1.14", LIB, "STD_TSPrintf and the three others are in std_sprintf.o: Note 46-18")
H["nitro/wbt/context.h"] = ("4.2", [], "1.1", GUESS,
                "new in 4.1 PR. 4.1 held 1.1; 1.2 (2007/08/22, includes) and 1.3 (2007/10/04, extern \"C\", Note 49-18: no "
                "change of behaviour) are 4.2's and their text cannot be taken out without the older file. "
                "wbt_context.o of the set is built against this header")
H["nitro/wfs.h"] = ("4.2", [], "1.1", LIB, "new in 4.1 PR (Note 46-21); one revision exists; libwfs.a is in the set")
H["nitro/wfs/client.h"] = ("4.2", [], "1.2", GUESS,
                "new in 4.1 PR; wfs_client.o is confirmed as 4.2's. 1.3 (2007/08/22, includes) is 4.2's and stays in")
H["nitro/wfs/format.h"] = ("4.2", [], "1.3", GUESS,
                "new in 4.1 PR; wfs_format.o has one version. 1.4 (2007/08/22, includes) is 4.2's and stays in")
H["nitro/wfs/server.h"] = ("4.2", [], "1.4", GUESS,
                "new in 4.1 PR; WFS_ExecuteRomServerThread (1.4) is in the set's wfs_server.o. 1.5 (2007/08/22, includes) "
                "is 4.2's and stays in")
for _t in ("ARM7-TEG", "ARM7-TS", "ARM9-TEG-C", "ARM9-TEG", "ARM9-TS-C", "ARM9-TS-cloneboot-C", "ARM9-TS"):
    H[f"nitro/specfiles/{_t}.lcf.template"] = ("4.2", [], "", LOG,
                "the last revisions are of 2007/04/10 to 2007/07/09 (several SEARCH_SYMBOL, Note 46-19; Autoload of "
                "static initializers and MAINEX, Notes 48-02 and 48-03 of 4.1 final). Not tested by a link")

# --- taken as 4.0 has them ----------------------------------------------------------------------------------
H["nitro/card/backup.h"] = ("4.0", [], "1.15", LIB,
                "card_backup.o is confirmed as 4.0's and CARDi_AccessStatus is in no archive: 1.16 (2007/10/04) and 1.17 are 4.2's")
H["nitro/card/flash.h"] = ("4.0", [], "1.6", LOG,
                "1.7 (2007/08/22) adds CARD_EraseFlashSector and the others: Note 49-01 of 4.2 PR. Inline functions only")
H["nitro/cp/sqrt.h"] = ("4.0", [], "1.21", LOG, "1.22 (2007/08/24) changes an include: Note 49-28 of 4.2 PR")
H["nitro/fs/archive.h"] = ("4.0", [], "1.16", LOG, "1.17 (2007/08/24) adds an include: Note 49-28 of 4.2 PR")
H["nitro/gx/g3_util.h"] = ("4.0", [], "1.11", LOG,
                "1.12 (2007/07/30) adds two includes, 1.13 the copyright year: after 4.1 final (2007/07/10), Note 49-28")
H["nitro/mi/compress.h"] = ("4.0", [], "1.5", LIB,
                "mi_compress.o is confirmed as 4.0's: MI_CompressLZ is a function, MI_CompressLZImpl (1.6, 2007/11/02, Note 50-01) is not there")
H["nitro/mi/uncomp_stream.h"] = ("4.0", [], "1.7", LIB,
                "mi_uncomp_stream.o and mi_uncompress.o are 4.0's source (sdk41_src_edits.py): the stream structure of 1.8 "
                "(2007/11/02, Note 50-01) has another layout")
H["nitro/pad/common/pad.h"] = ("4.0", [], "1.10", LOG, "1.11 adds an include (\"fix about headerfiles\": Note 49-28 of 4.2 PR)")
H["nitro/platform.h"] = ("4.0", [], "1.2", LOG, "1.3 (2007/08/22) adds an include: 4.2 PR")
H["nitro/prc/common.h"] = ("4.0", [], "1.7", LOG, "1.8 (2007/08/24) adds two includes: Note 49-28 of 4.2 PR")
H["nitro/prc/types.h"] = ("4.0", [], "1.9", LOG, "1.10 (2007/08/24) adds an include: Note 49-28 of 4.2 PR")
H["nitro/rtc/ARM9/api.h"] = ("4.0", [], "1.10", LIB,
                "external.o of librtc.a is confirmed as 4.0's: RTC_GetDateTimeExByTick (1.11, 2007/07/31) is not there")
H["nitro/spi/ARM7/spi.h"] = ("4.0", [], "1.9", LOG, "1.10 (2007/08/22) adds an include: 4.2 PR. ARM7 side")
H["nitro/wm/ARM9/wm_api.h"] = ("4.0", [], "1.75", LIB,
                "wm_standard.o is confirmed as 4.0's: WM_EnableForListening and the three others (1.76, 2007/11/09, Note 50-17) are in no archive")

# --- revisions neither tree holds ---------------------------------------------------------------------------
# card/common.h 1.25: 1.24 (2007/02/23) adds CARD_BACKUP_TYPE_FLASH_16MBITS (Note 46-04), 1.25 (2007/05/28)
# CARD_SetCacheFlushThreshold (Notes 46-02, 47-01; the function is in card_common.o). 1.26 to 1.29 are 4.2's:
# the 64 Mb types (Note 49-02) and the three requests that card_backup.o, confirmed as 4.0's, does not know.
H["nitro/card/common.h"] = ("edit", [
    ("log", "1.25"),
    ("drop", "CARD_BACKUP_TYPE_FLASH_64MBITS = CARD_BACKUP_TYPE_DEFINE(FLASH, 23, 0),"),
    ("sub", "#define CARD_BACKUP_TYPE_FLASH_64MBITS_EX (CARDBackupType)CARD_BACKUP_TYPE_DEFINE(FLASH, 23, 1)\n\n", ""),
    ("drop", "CARD_REQ_READ_STATUS,"),
    ("drop", "CARD_REQ_WRITE_STATUS,"),
    ("drop", "CARD_REQ_ERASE_SUBSECTOR_BACKUP,"),
], "1.25", LIB,
    "1.25: CARD_SetCacheFlushThreshold is in card_common.o, and the requests of 1.28 and 1.29 are not in card_backup.o "
    "(confirmed as 4.0's). That the 64 Mb types of 1.26 and 1.27 are out rests on the change log (Note 49-02 of 4.2 PR)")

# fx_mtx44.h 1.20: 1.19 and 1.20 (2007/04/24, 05/14) make MTX_FrustumW and the others functions of fx_mtx44.o
# (confirmed as 4.2's, Note 46-16) and drop the include of g3_util.h. 1.21 (2007/07/30 "fix about headerfiles",
# Note 49-28) is after 4.1 final; the include of fx_const.h is the one line it can have added (FX32_ONE came
# through g3_util.h before).
H["nitro/fx/fx_mtx44.h"] = ("edit", [
    ("log", "1.20"),
    ("sub", "#include <nitro/fx/fx.h>\n#include <nitro/fx/fx_const.h>\n", "#include <nitro/fx/fx.h>\n"),
], "1.20", LIB,
    "MTX_FrustumW, MTX_PerspectiveW and MTX_OrthoW are functions of fx_mtx44.o (confirmed as 4.2's). That the include "
    "of fx_const.h is what 1.21 added is a reading of the log, with no effect on code")

# wm.h 1.171 (2007/05/02, Note 46-23): the temporary MP parameters, which wm_mp.o (1.25) and wm_sync.o use.
# 1.172 (2007/11/09, Note 50-17) adds the listen-only mode: miscFlags in place of four reserved bytes, and
# two constants. The layout of the structure is the same in both.
H["nitro/wm/common/wm.h"] = ("edit", [
    ("log", "1.171"),
    ("drop", "// miscFlags "),
    ("drop", "#define WM_MISC_FLAG_LISTEN_ONLY"),
    ("sub", "#define WM_MISC_FLAG_NO_BLINK                  0x0002\n\n", ""),
    ("line", "    u32     miscFlags;", "    u8      reserved_d[4];"),
], "1.171", LIB,
    "WMMPTmpParam and the mp_current fields of 1.171 are used by wm_mp.o and wm_sync.o of the set; the functions that "
    "use miscFlags (1.172) are in no archive (wm_standard.o is 4.0's). The field has the offset and size of the "
    "reserved bytes it replaced, so no object can show the name")

# version.h is written by sdk41_hdr.py from VERSION: the word is the ROMs' (0x04017533 for 4.1.30003).
VERSION = {
    "30003": dict(minor="1", relstep="30003", date="20070710", time="0", cc="127", ld="85"),
}
H["nitro/version.h"] = ("edit", [], "", ROM,
    "major, minor and relstep are the SDK version word of the ROMs. The compiler build number 127 is what the form of "
    "the assembly routines says (SDK41_REPORT.md). GUESSES: the date is that of 4.1 final, not of patch 3; the time "
    "is 0; the linker build is 4.2's")
