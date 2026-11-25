/*---------------------------------------------------------------------------*
  Project:  NITRO-System - Multiple Channel Stream library
  File:     base.h

  Copyright 2004,2005 Nintendo.  All rights reserved.

  These coded instructions, statements, and computer programs contain
  proprietary information of Nintendo of America Inc. and/or Nintendo
  Company Ltd., and are protected by Federal copyright law.  They may
  not be disclosed to third parties or copied or duplicated in any form,
  in whole or in part, without the prior written consent of Nintendo.

  $Log: base.h,v $
  Revision 1.23  2005/02/25 02:59:48  kitamurs
  Warning measures

  Revision 1.22  2005/01/24 06:56:31  kitamurs
  Changed format

  Revision 1.21  2005/01/21 04:58:57  kitamurs
  Changed year

  Revision 1.20  2005/01/17 00:25:49  kitamurs
  Changed include guard name.

  Revision 1.19  2005/01/13 08:00:31  kitamurs
  Corrected spelling error

  Revision 1.18  2004/12/20 06:47:02  kitamurs
  Changed the function orders

  Revision 1.17  2004/12/20 05:06:06  kitamurs
  Connection confirmation process on server

  Revision 1.16  2004/12/16 02:32:33  kitamurs
  Improved the wait method for recognizing device when connecting UIC

  Revision 1.15  2004/11/16 06:11:22  kitamurs
  Deleted unnecessary members

  Revision 1.14  2004/11/16 00:09:08  kitamurs
  Fixed the problem with output of the warning when building FINALROM.

  Revision 1.13  2004/11/12 02:03:20  kitamurs
  Added support for divided transfer

  Revision 1.12  2004/11/10 06:14:50  kitamurs
  Added NNS_McsOpenEx

  Revision 1.11  2004/10/19 01:17:18  kitamurs
  - Changed SDK_... to NNS_...
  - NNS_McsGetTotaStreamReadableSize -> NNS_McsGetTotalStreamReadableSize

  Revision 1.10  2004/10/13 02:46:39  kitamurs
  Added NNS_McsUnregisterRecvResouce()

  Revision 1.9  2004/10/04 05:45:13  kitamurs
  Added the buffer clear function

  Revision 1.8  2004/09/02 03:01:10  kitamurs
  Renamed functions once again

  Revision 1.7  2004/08/26 02:15:02  kitamurs
  - Changed the channel types from u32 to u16 once again
  - Changed the name of the functions

  Revision 1.6  2004/08/05 05:52:35  kitamurs
  Changed the channel type from u32 to u16

  Revision 1.5  2004/07/12 02:23:45  kitamurs
  Corrected the compile not going through on the FINALROM build

  Revision 1.4  2004/06/14 05:25:00  kitamurs
  FINAL_ROM provisions

  Revision 1.3  2004/06/09 07:36:00  kitamurs
  Provisional port of the file I/O

  Revision 1.2  2004/05/31 06:59:57  kitamurs
  Addition of NNS_McsClose()

  Revision 1.1  2004/05/25 07:00:25  kitamurs
  Moved directories

  Revision 1.1  2004/05/24 02:17:12  kitamurs
  Moved directories

  Revision 1.4  2004/04/28 05:12:34  kitamurs
  Added load functions

  Revision 1.3  2004/04/21 09:19:58  kitamurs
  Defined write functions

  Revision 1.2  2004/04/15 01:41:32  kitamurs
  Corrected typos

  Revision 1.1  2004/04/14 07:02:51  kitamurs
  Registration of the initial version

  $NoKeywords: $
 *---------------------------------------------------------------------------*/

#ifndef NNS_MCS_BASE_H_
#define NNS_MCS_BASE_H_

#include <nitro/types.h>
#include <nnsys/fnd/list.h>
#include <isdbglib.h>

#ifdef __cplusplus
extern "C" {
#endif


/* =======================================================================
    Type Definitions
   ======================================================================== */


// Device Information
typedef struct NNSMcsDeviceCaps NNSMcsDeviceCaps;
struct NNSMcsDeviceCaps
{
    u32         deviceID;           // Device recognition ID
    u32         maskResource;       // Resource needed to operate this device
};


// Callback function type when receiving
typedef void (*NNSMcsRecvCallback)(const void* recv, u32 recvSize, u32 userData, u32 offset, u32 totalSize);


// Callback function information when receiving
typedef struct NNSMcsRecvCBInfo NNSMcsRecvCBInfo;
struct NNSMcsRecvCBInfo
{
    u32                 channel;
    NNSMcsRecvCallback  cbFunc;
    u32                 userData;
    NNSFndLink          link;
};


/* =======================================================================
    Function Prototype
   ======================================================================== */

#if defined(NNS_FINALROM)

    #define             NNS_McsInit()           ((void)0)

    #define             NNS_McsGetMaxCaps()     (0)

    #define             NNS_McsOpen(pCaps)      ( (void)(pCaps), FALSE )

    #define             NNS_McsClose()          (FALSE)

    #define             NNS_McsRegisterRecvCallback(pInfo, channel, cbFunc, userData)   ( (void)( (void)( (void)( (void)( (void)(pInfo), (channel) ), (cbFunc) ), (userData) ), 0 ) )

    #define             NNS_McsRegisterStreamRecvBuffer(channel, buf, bufSize)          ( (void)( (void)( (void)( (void)(channel), (buf) ), (bufSize) ), 0 ) )

    #define             NNS_McsUnregisterRecvResource(channel)      ( (void)(channel) )

    #define             NNS_McsGetStreamReadableSize(channel)       ( (void)(channel), 0U )

    #define             NNS_McsGetTotalStreamReadableSize(channel)  ( (void)(channel), 0U )

    #define             NNS_McsReadStream(channel, data, size, pReadSize)   ( (void)( (void)( (void)( (void)(channel), (data) ), (size) ), (pReadSize) ), FALSE )

    #define             NNS_McsGetStreamWritableLength(pLength)             ( (void)(pLength), FALSE )

    #define             NNS_McsWriteStream(channel, data, size)             ( (void)( (void)( (void)(channel), (data) ), (size) ), FALSE )

    #define             NNS_McsClearBuffer()            ((void)0)

    #define             NNS_McsIsServerConnect()        (FALSE)

    #define             NNS_McsPollingIdle()            ((void)0)

    #define             NNS_McsVBlankInterrupt()        ((void)0)

    #define             NNS_McsCartridgeInterrupt()     ((void)0)

/* #if defined(NNS_FINALROM) */
#else

    void                NNS_McsInit(void);

    int                 NNS_McsGetMaxCaps(void);

    BOOL                NNS_McsOpen(
                            NNSMcsDeviceCaps* pCaps);

    BOOL                NNS_McsClose(void);

    void                NNS_McsRegisterRecvCallback(
                            NNSMcsRecvCBInfo*   pInfo,
                            u16                 channel,
                            NNSMcsRecvCallback  cbFunc,
                            u32                 userData);

    void                NNS_McsRegisterStreamRecvBuffer(
                            u16     channel,
                            void*   buf,
                            u32     bufSize);

    void                NNS_McsUnregisterRecvResource(
                            u16     channel);

    u32                 NNS_McsGetStreamReadableSize(
                            u16     channel);

    u32                 NNS_McsGetTotalStreamReadableSize(
                            u16     channel);

    BOOL                NNS_McsReadStream(
                            u16         channel,
                            void*       data,
                            u32         size,
                            u32*        pReadSize);

    BOOL                NNS_McsGetStreamWritableLength(
                            u32*    pLength);

    BOOL                NNS_McsWriteStream(
                            u16         channel,
                            const void* data,
                            u32         size);

    void                NNS_McsClearBuffer(void);

    BOOL                NNS_McsIsServerConnect(void);

    void                NNS_McsPollingIdle(void);

    void                NNS_McsVBlankInterrupt(void);

    void                NNS_McsCartridgeInterrupt(void);


/* #if defined(NNS_FINALROM) */
#endif

#ifdef __cplusplus
} /* extern "C" */
#endif

/* NNS_MCS_BASE_H_ */
#endif
