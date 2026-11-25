/*---------------------------------------------------------------------------*
  Project:  NITRO-System - Graphics foundation
  File:     gfd_BitArrayTexVramMan.h

  Copyright 2004 Nintendo.  All rights reserved.

  These coded instructions, statements, and computer programs contain
  proprietary information of Nintendo of America Inc. and/or Nintendo
  Company Ltd., and are protected by Federal copyright law.  They may
  not be disclosed to third parties or copied or duplicated in any form,
  in whole or in part, without the prior written consent of Nintendo.

  $Log: gfd_BitArrayTexVramMan.h,v $
  Revision 1.7  2004/10/18 12:28:23  kitani_toshikazu
  Standardized parameter names. Fixed comments.

  Revision 1.6  2004/09/17 11:35:16  kitani_toshikazu
  Erased the header include for internal module

  Revision 1.5  2004/09/10 10:47:00  kitani_toshikazu
  (none)

  Revision 1.4  2004/09/01 05:10:49  kitani_toshikazu
  Added a bit array palette manager and separated out the shared portions.

  Revision 1.3  2004/08/30 05:28:54  nishida
  Corrected a spelling error in the comments

  Revision 1.2  2004/07/28 00:40:38  kitani_toshikazu
  Support for the padding warning

  Revision 1.1  2004/07/12 04:31:56  nishida
  New registration when streamlining the VRAM manager.

  $NoKeywords: $
 *---------------------------------------------------------------------------*/

#ifndef NNS_GFD_BITARRAYVRAMMAN_H_
#define NNS_GFD_BITARRAYVRAMMAN_H_

#ifdef __cplusplus
extern "C" {
#endif

#include <nitro.h>
#include <nnsys/gfd/VramManager/gfd_TexVramMan_Types.h>



//------------------------------------------------------------------------------
// Function Declarations
//------------------------------------------------------------------------------

void NNS_GfdInitBarTexVramManager
( 
    u32     numSlot, 
    u32     bytePerOneBlock, 
    u32*    pBitTbl, 
    u32     lengthOfBitTbl,
    BOOL	useAsDefault
);

NNSGfdTexKey    NNS_GfdAllocBarTexVram( u32 szByte, BOOL is4x4comp, u32 opt );
int             NNS_GfdFreeBarTexVram( NNSGfdTexKey memKey );
void            NNS_GfdResetBarTexVramState( void );




#ifdef __cplusplus
} /* extern "C" */
#endif

#endif // NNS_GFD_BITARRAYVRAMMAN_H_

