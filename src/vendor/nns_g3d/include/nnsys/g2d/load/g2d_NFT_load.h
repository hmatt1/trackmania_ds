/*---------------------------------------------------------------------------*
  Project:  NITRO-System - Graphics 2D
  File:     g2d_NFT_load.h

  Copyright 2005-2006 Nintendo.  All rights reserved.

  These coded instructions, statements, and computer programs contain
  proprietary information of Nintendo of America Inc. and/or Nintendo
  Company Ltd., and are protected by Federal copyright law.  They may
  not be disclosed to third parties or copied or duplicated in any form,
  in whole or in part, without the prior written consent of Nintendo.

  $Log: g2d_NFT_load.h,v $
  Revision 1.2  2006/10/12 10:53:32  hatamoto_minoru
  static inline -> inline

  Revision 1.1  2005/05/20 04:34:35  hatamoto_minoru
  Registered in NitroSystem.

  Revision 1.5  2005/03/18 09:21:20  hatamoto_minoru
  Made GetUnpackedFont() non-public.

  Revision 1.4  2005/03/14 23:54:35  hatamoto_minoru
  tab -> sp

  Revision 1.3  2005/02/18 09:26:21  hatamoto_minoru
  Revised the include file names.

  Revision 1.2  2005/02/08 04:06:59  hatamoto_minoru
  Revised file headers.

  Revision 1.1  2005/01/21 01:03:09  hatamoto_minoru
  Registered to TextDraw.

  Revision 1.2  2004/12/06 13:02:03  hatamoto_minoru
  Cleaned up source code and added comments.

  Revision 1.1  2004/11/30 09:17:04  hatamoto_minoru
  Initial registration.

  $NoKeywords: $
 *---------------------------------------------------------------------------*/

#ifndef NNS_G2D_NFT_LOAD_H_
#define NNS_G2D_NFT_LOAD_H_

#include <nitro.h>
#include <nnsys/g2d/g2d_config.h>
#include <nnsys/g2d/g2d_Data.h>
#include <nnsys/g2d/g2d_Font.h>

#ifdef __cplusplus
extern "C" {
#endif



/*---------------------------------------------------------------------------*
  Name:         NNS_G2dGetUnpackedFont

  Description:  Expands the NFTR file to a NITRO font.

  Arguments:    pNftrFile:  Pointer to the NFTR file data.
                ppFont:     A pointer to the buffer where the pointer to the NITRO font is stored.


  Returns:      Returns true if the expansion was a success.
 *---------------------------------------------------------------------------*/
BOOL NNSi_G2dGetUnpackedFont( void* pNftrFile, NNSG2dFontInformation** ppFont );



/*---------------------------------------------------------------------------*
  Name:         NNSi_G2dUnpackNFT

  Description:  Expands the NFTR file data into a format that can be used by the library.
                This only needs to be executed once on each file data before using the library.


  Arguments:    pHeader:    Pointer to the binary file header of the NFTR file.

  Returns:      None.
 *---------------------------------------------------------------------------*/
void NNSi_G2dUnpackNFT(NNSG2dBinaryFileHeader* pHeader);



/*---------------------------------------------------------------------------*
  Name:         NNS_G2dPrintFont

  Description:  Outputs the NITRO font information to debug output.

  Arguments:    pFont:  Pointer to the NITRO font.

  Returns:      None.
 *---------------------------------------------------------------------------*/
#ifdef SDK_FINALROM
    NNS_G2D_INLINE void NNS_G2dPrintFont( const NNSG2dFont* /*pFont*/ )
    {
    }
#else // SDK_FINALROM
    void NNS_G2dPrintFont( const NNSG2dFont* pFont );
#endif // SDK_FINALROM



#ifdef __cplusplus
} /* extern "C" */
#endif

#endif // NNS_G2D_NFT_LOAD_H_

