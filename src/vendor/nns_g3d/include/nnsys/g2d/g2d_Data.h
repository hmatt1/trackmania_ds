/*---------------------------------------------------------------------------*
  Project:  NITRO-System - Graphics 2D
  File:     g2d_Data.h

  Copyright 2004-2006 Nintendo.  All rights reserved.

  These coded instructions, statements, and computer programs contain
  proprietary information of Nintendo of America Inc. and/or Nintendo
  Company Ltd., and are protected by Federal copyright law.  They may
  not be disclosed to third parties or copied or duplicated in any form,
  in whole or in part, without the prior written consent of Nintendo.

  $Log: g2d_Data.h,v $
  Revision 1.15  2006/10/12 10:53:32  hatamoto_minoru
  static inline -> inline

  Revision 1.14  2005/05/31 06:55:53  kitani_toshikazu
  Supported build in ProDG environment.

  Revision 1.13  2005/05/23 06:15:18  hatamoto_minoru
  Added g2d_Font_data.h.

  Revision 1.12  2005/02/22 00:39:36  hatamoto_minoru
  Added copyright year.

  Revision 1.11  2005/02/21 02:15:10  hatamoto_minoru
  Revised include file names.

  Revision 1.10  2004/12/21 04:05:29  kitani_toshikazu
  Added g2d_Oam_data.h

  Revision 1.9  2004/12/17 07:49:59  kitani_toshikazu
  Defined assert when referencing tools

  Revision 1.8  2004/11/25 06:11:28  nishida
  Inserted line feed as a file terminator (so that warnings can be output with gcc).

  Revision 1.7  2004/09/02 07:08:10  hatamoto_minoru
  Added BG-related.

  Revision 1.6  2004/07/23 03:02:42  kitani_toshikazu
  Replaced ASSERT and static inline

  Revision 1.5  2004/07/23 02:49:17  kitani_toshikazu
  Replaced ASSERT and static inline

  Revision 1.4  2004/06/22 06:31:20  kitani_toshikazu
  Change of debug output functions to dummy functions during FINAL ROM build

  Revision 1.3  2004/05/10 04:42:28  kitani_toshikazu
  Check-in for PR1.

  Revision 1.2  2004/04/21 06:40:03  kitani_toshikazu
  Fixed small bugs.

  Revision 1.1  2004/04/21 02:25:54  kitani_toshikazu
  Appended G2D Lib.


  $NoKeywords: $
 *---------------------------------------------------------------------------*/
#ifndef NNS_G2D_DATA_H_
#define NNS_G2D_DATA_H_

#ifdef __cplusplus
extern "C" {
#endif


#include <nitro/types.h>
#include <nnsys/g2d/fmt/g2d_Common_data.h>
#include <nnsys/g2d/fmt/g2d_Anim_data.h>
#include <nnsys/g2d/fmt/g2d_Cell_data.h>
#include <nnsys/g2d/fmt/g2d_MultiCell_data.h>
#include <nnsys/g2d/fmt/g2d_Entity_data.h>
#include <nnsys/g2d/fmt/g2d_Character_data.h>
#include <nnsys/g2d/fmt/g2d_Screen_data.h>
#include <nnsys/g2d/fmt/g2d_Oam_data.h>
#include <nnsys/g2d/fmt/g2d_Font_data.h>
#include <nnsys/g2d/g2d_config.h>


#define NNS_G2D_UNPACK_OFFSET_PTR( ptr, baseOffs )  (ptr) = (void*)((u32)(ptr) + (u32)baseOffs)

#ifdef SDK_FINALROM

#ifdef __SNC__
#define NNS_G2D_DEBUG_FUNC_DECL_BEGIN   static inline
#else
#define NNS_G2D_DEBUG_FUNC_DECL_BEGIN   NNS_G2D_INLINE
#endif
#define NNS_G2D_DEBUG_FUNC_DECL_END     {}

#else // SDK_FINALROM

#define NNS_G2D_DEBUG_FUNC_DECL_BEGIN   
#define NNS_G2D_DEBUG_FUNC_DECL_END     ;

#endif


#ifdef __cplusplus
} /* extern "C" */
#endif

#endif // NNS_G2D_DATA_H_
