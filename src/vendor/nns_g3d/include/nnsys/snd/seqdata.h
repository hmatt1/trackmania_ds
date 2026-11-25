/*---------------------------------------------------------------------------*
  Project:  NitroSystem - Snd - include
  File:     seq_data.h

  Copyright 2004,2005 Nintendo.  All rights reserved.

  These coded instructions, statements, and computer programs contain
  proprietary information of Nintendo of America Inc. and/or Nintendo
  Company Ltd., and are protected by Federal copyright law.  They may
  not be disclosed to third parties or copied or duplicated in any form,
  in whole or in part, without the prior written consent of Nintendo.

  $Log: seqdata.h,v $
  Revision 1.6  2005/03/09 00:25:01  ida
  Updated copyright year notation

  Revision 1.5  2005/03/08 05:40:53  ida
  Support for NNS_FROM_TOOL

  Revision 1.4  2004/11/25 05:35:52  ida
  now using NNS_FROM_TOOL

  Revision 1.3  2004/07/16 06:42:58  ida
  fixed Project name

  Revision 1.2  2004/06/08 00:51:08  ida
  changed to private function

  Revision 1.1  2004/05/13 01:01:36  ida
  merged seqarc.h and data.h to seqdata.h

  $NoKeywords: $
 *---------------------------------------------------------------------------*/

#ifndef NNS_SND_SEQ_DATA_H_
#define NNS_SND_SEQ_DATA_H_

#include <nitro/types.h>
#include <nitro/snd.h>

#ifdef __cplusplus
extern "C" {
#endif

/******************************************************************************
	macro definition
 ******************************************************************************/

#define NNS_SND_SEQ_ARC_INVALID_OFFSET 0xffffffff

/******************************************************************************
	structure definition
 ******************************************************************************/

#ifdef _MSC_VER
#pragma warning( disable : 4200 ) // warning: zero-sized array in struct/union
#endif

typedef struct NNSSndSeqParam
{
    u16 bankNo;
    u8 volume;
    u8 channelPrio;
    u8 playerPrio;
    u8 playerNo;
    u16 reserved;
} NNSSndSeqParam;

typedef struct NNSSndSeqArcSeqInfo
{
    u32 offset;
    struct NNSSndSeqParam param;
} NNSSndSeqArcSeqInfo;

typedef struct NNSSndSeqArc
{
    struct SNDBinaryFileHeader fileHeader;
    struct SNDBinaryBlockHeader blockHeader;
    u32 baseOffset;
    u32 count;
    NNSSndSeqArcSeqInfo info[0];
} NNSSndSeqArc;

typedef struct NNSSndSeqData
{
    struct SNDBinaryFileHeader fileHeader;
    struct SNDBinaryBlockHeader blockHeader;
    u32 baseOffset;
    u32 data[0];
} NNSSndSeqData;

#ifdef _MSC_VER
#pragma warning( default : 4200 ) // warning: zero-sized array in struct/union
#endif

/******************************************************************************
	private function declaration
 ******************************************************************************/

u32 NNSi_SndSeqArcGetSeqCount( const struct NNSSndSeqArc* seqArc );
const NNSSndSeqArcSeqInfo* NNSi_SndSeqArcGetSeqInfo(
    const struct NNSSndSeqArc* seqArc,
    int seqNo
);

#ifdef __cplusplus
} /* extern "C" */
#endif

#endif /* NNS_SND_SEQ_DATA_H_ */

