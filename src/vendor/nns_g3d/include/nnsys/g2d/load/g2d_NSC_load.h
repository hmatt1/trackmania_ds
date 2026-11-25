/*---------------------------------------------------------------------------*
  Project:  NitroSystem - Graphics 2D
  File:     g2d_NSC_load.h

  Copyright 2004,2005 Nintendo.  All rights reserved.

  These coded instructions, statements, and computer programs contain
  proprietary information of Nintendo of America Inc. and/or Nintendo
  Company Ltd., and are protected by Federal copyright law.  They may
  not be disclosed to third parties or copied or duplicated in any form,
  in whole or in part, without the prior written consent of Nintendo.

  $Log: g2d_NSC_load.h,v $
  Revision 1.5  2005/05/31 06:55:53  kitani_toshikazu
  Supported build in ProDG environment.

  Revision 1.4  2005/02/22 00:30:25  hatamoto_minoru
  Added copyright year.

  Revision 1.3  2005/02/21 02:14:22  hatamoto_minoru
  Revised include file names.

  Revision 1.2  2004/09/03 09:30:24  hatamoto_minoru
  Corrected a file name in the comments.
  Corrected the macro name to prevent multiple includes.

  Revision 1.1  2004/09/02 07:07:16  hatamoto_minoru
  Initial registration.

  $NoKeywords: $
 *---------------------------------------------------------------------------*/
 
#ifndef NNS_G2D_NSC_LOAD_H_
#define NNS_G2D_NSC_LOAD_H_

#include <nitro.h>
#include <nnsys/g2d/g2d_config.h>
#include <nnsys/g2d/g2d_Data.h>

#ifdef __cplusplus
extern "C" {
#endif


BOOL NNS_G2dGetUnpackedScreenData( void* pNscrFile, NNSG2dScreenData** ppScrData );

#ifdef __SNC__
NNS_G2D_DEBUG_FUNC_DECL_BEGIN
void NNS_G2dPrintScreenData( const NNSG2dScreenData* p1)
NNS_G2D_DEBUG_FUNC_DECL_END
#else
NNS_G2D_DEBUG_FUNC_DECL_BEGIN
void NNS_G2dPrintScreenData( const NNSG2dScreenData* )
NNS_G2D_DEBUG_FUNC_DECL_END
#endif


#ifdef __cplusplus
} /* extern "C" */
#endif

#endif // NNS_G2D_NSC_LOAD_H_
