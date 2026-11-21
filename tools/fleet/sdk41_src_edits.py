"""The SDK 4.1 sources, as edits to the 4.0 or 4.2 source trees (read by sdk41_src.py).

No Nintendo file is kept here: each entry names a file of a tree we hold and the text replacements that
turn it into the 4.1 candidate. EDITS[relative path] = (base tree, [(old, new), ...], why).
Every `old` must occur exactly once in the base file (line ends are read as \\n; the file is read byte for
byte as latin-1, so an edit must not contain Japanese text).
A file that is not named is taken from the base tree of the compile unchanged.

VARIANTS[name][relative path] replaces the entry of EDITS for the SDK version words named in WORDS[name]:
4.1 was patched (words 30000 to 30003), and a patch level can hold a later revision of a file.
"""

T40 = "NitroSDK-4_0-070220a"
T42 = "NitroSDK-4_2-071210"

EDITS = {}
VARIANTS = {}
PLAIN = {}             # relative path -> (tree, why): compiled from that tree unchanged
SET_BUILD = "2.0/sp1"  # the mwccarm build the objects of the library sets are compiled with (3.0 build 123)
WORDS = {"base": ("30000", "30001", "30002"), "p3": ("30003",)}

# --- CARD -------------------------------------------------------------------------------------------------
# card_spi.c 1.31 (2007/07/04 "add FLASH 32Mb"): the one revision between 4.0 (1.30) and the first of 4.2
# (1.32, 2007/09/14). The spec fields for sub-sectors and the status capabilities are later (1.33, 1.34).
EDITS["build/libraries/card/common/src/card_spi.c"] = (T40, [
    ("""                    p->spec.caps |= CARD_BACKUP_CAPS_ERASE_CHIP;
                    break;
                case 0x800000:        // CARD_BACKUP_TYPE_FLASH_64MBITS
""", """                    p->spec.caps |= CARD_BACKUP_CAPS_ERASE_CHIP;
                    break;
                case 0x400000:        // CARD_BACKUP_TYPE_FLASH_32MBITS
                    p->spec.erase_sector = 600;
                    p->spec.erase_sector_total = 3000;
                    p->spec.erase_chip = 23000;
                    p->spec.erase_chip_total = 800000;
                    p->spec.initial_status = 0x00;
                    p->spec.caps |= CARD_BACKUP_CAPS_ERASE_CHIP;
                    break;
                case 0x800000:        // CARD_BACKUP_TYPE_FLASH_64MBITS
"""),
], "card_spi.c revision 1.31: 4.0 plus the 32 Mb FLASH case, without the fields added in 1.33 and 1.34")

# --- WM ---------------------------------------------------------------------------------------------------
# wm_mp.c 1.25: 4.2 (1.26) without the change of 2007/11/12 ("relax the limit on changing the child send
# size", Note 50-13), which took the read of mp_maxSendSize out of WM_SetMPDataToPortEx.
EDITS["build/libraries/wm/ARM9/src/wm_mp.c"] = (T42, [
    ("""                     u16 destBitmap, u16 port, u16 prio)
{
    WMErrCode result;
    BOOL    isParent;
""", """                     u16 destBitmap, u16 port, u16 prio)
{
    WMErrCode result;
    int     maxSendSize;
    BOOL    isParent;
"""),
    ("""    DC_InvalidateRange(&(status->aid), 2);
    isParent = (status->aid == 0) ? TRUE : FALSE;
    if (isParent == TRUE)
    {
        DC_InvalidateRange(&(status->child_bitmap), 2);
""", """    DC_InvalidateRange(&(status->mp_maxSendSize), 2);
    maxSendSize = status->mp_maxSendSize;
    DC_InvalidateRange(&(status->aid), 2);
    isParent = (status->aid == 0) ? TRUE : FALSE;
    if (isParent == TRUE)
    {
        DC_InvalidateRange(&(status->child_bitmap), 2);
"""),
], "wm_mp.c revision 1.25: 4.2 with the read of mp_maxSendSize back in WM_SetMPDataToPortEx")

# --- MB ---------------------------------------------------------------------------------------------------
# mb_wm_base.c 1.17 (2007/07/30 "fix about MB_End", Note 49-12): 4.0 (1.16) plus the tests of endReq before
# MB_CALLBACK_MP_SEND_ENABLE, in the parent's and the child's callback. The handling of
# WM_SetBeaconIndication at the end of the parent is 1.18 (2007/10/03) and is not in the ROMs.
EDITS["build/libraries/mb/src/mb_wm_base.c"] = (T40, [
    ("""//                    if( MBi_IsSendEnabled() ) {
                    p_mbi_param->callback(MB_CALLBACK_MP_SEND_ENABLE, NULL);
//                    }
""", """                    if (p_mbi_param->endReq == 0)
                    {
                        p_mbi_param->callback(MB_CALLBACK_MP_SEND_ENABLE, NULL);
                    }
"""),
    ("""                p_mbi_param->callback(MB_CALLBACK_MP_PARENT_SENT, arg);
                p_mbi_param->callback(MB_CALLBACK_MP_SEND_ENABLE, NULL);""",
     """                p_mbi_param->callback(MB_CALLBACK_MP_PARENT_SENT, arg);
                if (p_mbi_param->endReq == 0)
                    p_mbi_param->callback(MB_CALLBACK_MP_SEND_ENABLE, NULL);"""),
    ("""                p_mbi_param->callback(MB_CALLBACK_MP_PARENT_SENT_ERR, arg);
                p_mbi_param->callback(MB_CALLBACK_MP_SEND_ENABLE, NULL);""",
     """                p_mbi_param->callback(MB_CALLBACK_MP_PARENT_SENT_ERR, arg);
                if (p_mbi_param->endReq == 0)
                    p_mbi_param->callback(MB_CALLBACK_MP_SEND_ENABLE, NULL);"""),
    ("""                p_param->callback(MB_CALLBACK_MP_CHILD_SENT_ERR, arg);
            }
            // Next transmission is allowed
            p_param->callback(MB_CALLBACK_MP_SEND_ENABLE, NULL);
""", """                p_param->callback(MB_CALLBACK_MP_CHILD_SENT_ERR, arg);
            }
            if (p_mbi_param->endReq == 0)
            {
                p_param->callback(MB_CALLBACK_MP_SEND_ENABLE, NULL);
            }
"""),
], "mb_wm_base.c revision 1.17: 4.0 plus the endReq tests in MBi_ParentCallback and MBi_ChildCallback")

# --- WBT --------------------------------------------------------------------------------------------------
# wbt_context.c. The library is new in 4.1, so there is no older source: 4.2's file (1.5) with fixes taken
# out again, as the ROM code reads.
#   1.5 (2007/12/06 "fix WBT_CancelCommand", Note 51-01): in no 4.1 ROM.
#   1.4 (2007/11/22 "fix about GETBLOCK_DONE sequence", Note 50-12): not in the two 4.1.30002 ROMs, in the
#       one 4.1.30003 ROM that links the library (Mario & Sonic).
_WBT_15 = [
    ("""            bitmap &= current->target_bmp;
""", """            bitmap &= ~current->target_bmp;
"""),
    ("""            if (current->target_bmp == 0)
            {
                WBTCommandList *list = work->command;
                work->command = list->next;
                WBT_AddCommandPool(work, list, 1);
                WBTi_SwitchNextCommand(work);
            }
        }
    }
    PLATFORM_LEAVE_CRITICALSECTION();
    return bitmap;
""", """            current->command = WBT_CMD_REQ_NONE;
        }
    }
    PLATFORM_LEAVE_CRITICALSECTION();
    return bitmap;
"""),
]
_WBT_14 = [
    ("""                    token->token_block_id = MI_LoadLE32(&format->req_getblock_done.id);
                    work->req_bitmap |= (1 << aid);
""", """                    work->req_bitmap |= (1 << aid);
"""),
]
EDITS["build/libraries/wbt/ARM9/src/wbt_context.c"] = (
    T42, _WBT_15 + _WBT_14, "wbt_context.c before revisions 1.4 and 1.5: neither fix of 4.2")
VARIANTS["p3"] = {"build/libraries/wbt/ARM9/src/wbt_context.c": (
    T42, _WBT_15, "wbt_context.c revision 1.4: 4.2 without the fix of WBT_CancelCommand")}

# --- SPI (PM) ---------------------------------------------------------------------------------------------
# pm.c 1.57 (2007/06/08, Note 47-03 of 4.1 RC): 4.0 (1.56) with the LCD sleep wait of 110 ms and the wait
# moved. 1.58 to 1.60 (2007/10) are 4.2's.
EDITS["build/libraries/spi/ARM9/src/pm.c"] = (T40, [
    ("""#define PMi_LCD_SLEEP_WAIT_MSEC  40
""", """#define PMi_LCD_SLEEP_WAIT_MSEC  110
"""),
    ("""    //---- wait 40ms
    OS_SpinWait(PMi_LCD_SLEEP_WAIT_TICK);

    //---- check card remove
""", """    //---- check card remove
"""),
    ("""        reg_GX_DISPCNT = preGX;
        reg_GXS_DB_DISPCNT = preGXS;
    }
""", """        reg_GX_DISPCNT = preGX;
        reg_GXS_DB_DISPCNT = preGXS;
    }

    OS_SpinWait(PMi_LCD_SLEEP_WAIT_TICK);
"""),
], "pm.c revision 1.57: 4.0 with the LCD sleep wait of 110 ms, after the LCD is switched on again")

# --- MI ---------------------------------------------------------------------------------------------------
# --- WFS --------------------------------------------------------------------------------------------------
# wfs_server.c. The library is new in 4.1 (4.0 has none). 1.6 (2007/10/04 "fix about WFS_EndServer") frees the
# thread work in WFS_EndServer. The six 4.1.30001 ROMs that link the function have it 28 bytes shorter (ARM;
# 16 in Thumb), instruction for instruction 4.2's without that free: revision 1.5. The 4.1.30003 ROMs have
# 4.2's function, so patch 3 holds 1.6. Words 30000 and 30002: no ROM shows the function; taken as 30001.
EDITS["build/libraries/wfs/ARM9/src/wfs_server.c"] = (T42, [
    ("""        (*context->thread_hook)(context->thread_work, NULL);
        MI_CallFree(context->allocator, context->thread_work);
        context->thread_work = NULL;
    }
    WBT_ResetContext(context->wbt, NULL);
""", """        (*context->thread_hook)(context->thread_work, NULL);
    }
    WBT_ResetContext(context->wbt, NULL);
"""),
], "wfs_server.c revision 1.5: 4.2 without the free of the thread work in WFS_EndServer")
VARIANTS["p3"]["build/libraries/wfs/ARM9/src/wfs_server.c"] = (T42, [], "wfs_server.c revision 1.6, as in 4.2")

# The two files changed on 2007/11/02 only (LZ77 extended format, Note 50-01): 4.1 has 4.0's source. For
# the ROMs with the long assembly form no SDK folder holds that: 4.0's object has the short form, 4.2's the
# new source.
PLAIN["build/libraries/mi/common/src/mi_uncomp_stream.c"] = (T40, "mi_uncomp_stream.c as in 4.0 (the file changed on 2007/11/02 only)")
PLAIN["build/libraries/mi/common/src/mi_uncompress.c"] = (T40, "mi_uncompress.c as in 4.0 (the file changed on 2007/11/02 only)")
