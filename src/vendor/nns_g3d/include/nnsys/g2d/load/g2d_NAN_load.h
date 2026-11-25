/*---------------------------------------------------------------------------*
  Project:  NITRO-System - Graphics 2D
  File:     g2d_NAN_load.h

  Copyright 2004-2006 Nintendo.  All rights reserved.

  These coded instructions, statements, and computer programs contain
  proprietary information of Nintendo of America Inc. and/or Nintendo
  Company Ltd., and are protected by Federal copyright law.  They may
  not be disclosed to third parties or copied or duplicated in any form,
  in whole or in part, without the prior written consent of Nintendo.

  $Log: g2d_NAN_load.h,v $
  Revision 1.12  2006/10/12 10:53:32  hatamoto_minoru
  static inline -> inline

  Revision 1.11  2005/05/31 06:55:53  kitani_toshikazu
  Supported build in ProDG environment.

  Revision 1.10  2005/02/22 00:30:25  hatamoto_minoru
  Added copyright year.

  Revision 1.9  2005/02/21 02:14:22  hatamoto_minoru
  Revised include file names.

  Revision 1.8  2004/07/28 08:13:01  kitani_toshikazu
  Corrected comment

  Revision 1.7  2004/07/23 03:02:42  kitani_toshikazu
  Replaced ASSERT and static inline

  Revision 1.6  2004/07/23 02:49:17  kitani_toshikazu
  Replaced ASSERT and static inline

  Revision 1.5  2004/07/01 04:23:44  kitani_toshikazu
  Added NNS_G2dGetUnpackedMCAnimBank()

  Revision 1.4  2004/06/22 06:28:22  kitani_toshikazu
  Change of debug output functions to dummy functions during FINAL ROM build

  Revision 1.3  2004/05/28 05:21:36  kitani_toshikazu
  Incorporated the revisions for PR1 release.

  Revision 1.2  2004/04/21 06:40:03  kitani_toshikazu
  Fixed small bugs.

  Revision 1.1  2004/04/21 02:25:55  kitani_toshikazu
  Appended G2D Lib.


  $NoKeywords: $
 *---------------------------------------------------------------------------*/
#ifndef NNS_G2D_NAN_LOAD_H_
#define NNS_G2D_NAN_LOAD_H_


#ifdef __cplusplus
extern "C" {
#endif

#include <nitro.h>
#include <nnsys/g2d/g2d_config.h>
#include <nnsys/g2d/g2d_Data.h>

BOOL NNS_G2dGetUnpackedAnimBank( void* pNanrFile, NNSG2dAnimBankData** ppAnimBank );
BOOL NNS_G2dGetUnpackedMCAnimBank( void* pNanrFile, NNSG2dAnimBankData** ppAnimBank );

void NNS_G2dUnpackNAN( NNSG2dAnimBankData* pData );

//------------------------------------------------------------------------------
NNS_G2D_INLINE u16 NNS_G2dGetNumAnimSequence( const NNSG2dAnimBankData* pAnimBank )
{
    NNS_G2D_NULL_ASSERT( pAnimBank );
    return pAnimBank->numSequences;
}

const NNSG2dAnimSequenceData* NNS_G2dGetAnimSequenceByIdx( const NNSG2dAnimBankData* pAnimBank, u16 idx );


//------------------------------------------------------------------------------
const char* NNS_G2dGetAnimSequenceTypeStr  ( NNSG2dAnimationType );


//------------------------------------------------------------------------------
//#include "nnsys/g2d/load/g2di_Begin_LoadDebugFuncDecl.h"

#ifdef __SNC__
NNS_G2D_DEBUG_FUNC_DECL_BEGIN void        NNS_G2dPrintAnimContents       ( const void* p1, NNSG2dAnimationElement p2) NNS_G2D_DEBUG_FUNC_DECL_END
NNS_G2D_DEBUG_FUNC_DECL_BEGIN void        NNS_G2dPrintAnimFrame          ( const NNSG2dAnimFrameData* p1, NNSG2dAnimationElement p2) NNS_G2D_DEBUG_FUNC_DECL_END
NNS_G2D_DEBUG_FUNC_DECL_BEGIN void        NNS_G2dPrintAnimSequence       ( const NNSG2dAnimSequenceData* p1) NNS_G2D_DEBUG_FUNC_DECL_END
NNS_G2D_DEBUG_FUNC_DECL_BEGIN void        NNS_G2dPrintAnimBank           ( const NNSG2dAnimBankData* p1) NNS_G2D_DEBUG_FUNC_DECL_END
#else
NNS_G2D_DEBUG_FUNC_DECL_BEGIN void        NNS_G2dPrintAnimContents       ( const void* , NNSG2dAnimationElement ) NNS_G2D_DEBUG_FUNC_DECL_END
NNS_G2D_DEBUG_FUNC_DECL_BEGIN void        NNS_G2dPrintAnimFrame          ( const NNSG2dAnimFrameData* , NNSG2dAnimationElement ) NNS_G2D_DEBUG_FUNC_DECL_END
NNS_G2D_DEBUG_FUNC_DECL_BEGIN void        NNS_G2dPrintAnimSequence       ( const NNSG2dAnimSequenceData* ) NNS_G2D_DEBUG_FUNC_DECL_END
NNS_G2D_DEBUG_FUNC_DECL_BEGIN void        NNS_G2dPrintAnimBank           ( const NNSG2dAnimBankData* ) NNS_G2D_DEBUG_FUNC_DECL_END
#endif

//#include "nnsys/g2d/load/g2di_End_LoadDebugFuncDecl.h"
//------------------------------------------------------------------------------

#ifdef __cplusplus
} /* extern "C" */
#endif

#endif // NNS_G2D_NAN_LOAD_H_
