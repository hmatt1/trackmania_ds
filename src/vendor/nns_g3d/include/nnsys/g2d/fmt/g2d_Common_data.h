/*---------------------------------------------------------------------------*
  Project:  NNS - 2D
  File:     g2d_.h

  Copyright 2004-2006 Nintendo.  All rights reserved.

  These coded instructions, statements, and computer programs contain
  proprietary information of Nintendo of America Inc. and/or Nintendo
  Company Ltd., and are protected by Federal copyright law.  They may
  not be disclosed to third parties or copied or duplicated in any form,
  in whole or in part, without the prior written consent of Nintendo.

  $Log: g2d_Common_data.h,v $
  Revision 1.13  2006/10/12 10:53:32  hatamoto_minoru
  static inline -> inline

  Revision 1.12  2005/09/15 01:17:45  nishida
  Added support for the VC C compiler

  Revision 1.11  2005/07/19 00:25:10  kitani_toshikazu
  Revised copyright notation

  Revision 1.10  2005/07/07 06:59:21  kitani_toshikazu
  Expansion of user-extended attributes

  Revision 1.9  2004/12/21 04:02:11  kitani_toshikazu
  Added NNS_G2D_MINMAX_ASSERT

  Revision 1.8  2004/12/17 07:49:59  kitani_toshikazu
  Defined assert when referencing tools

  Revision 1.7  2004/10/28 00:08:43  kitani_toshikazu
  (none)

  Revision 1.6  2004/08/25 06:57:22  kitani_toshikazu
  Defined bit mark alias

  Revision 1.5  2004/06/23 06:47:52  nishida_kenji
  Fixed header comments.

  Revision 1.4  2004/05/28 05:21:36  kitani_toshikazu
  Incorporated the revisions for PR1 release.

  Revision 1.3  2004/05/10 04:42:28  kitani_toshikazu
  Check-in for PR1.

  Revision 1.2  2004/04/21 06:40:03  kitani_toshikazu
  Fixed small bugs.

  Revision 1.1  2004/04/21 02:25:54  kitani_toshikazu
  Appended G2D Lib.

  $NoKeywords: $
 *---------------------------------------------------------------------------*/
#ifndef NNS_G2D_COMMON_DATA_H_
#define NNS_G2D_COMMON_DATA_H_

#include <nitro/types.h>
#include <nnsys/g2d/g2d_config.h>

#ifdef NNS_FROM_TOOL
#ifndef NNS_G2D_ASSERT
    #include <assert.h>
    #define NNS_G2D_ASSERT(x) assert((x))
    #define NNS_G2D_ASSERTMSG(x, y) assert((x))
    #define NNS_G2D_NULL_ASSERT(x) assert(NULL != (x))
    #define NNS_G2D_MINMAX_ASSERT(x,min,max) assert( ( (x) >= (min) )&&( (x) <= (max) ) )
#endif // NNS_G2D_ASSERT

#if (defined(_MSC_VER) && !defined(__cplusplus))
#define inline __inline
#endif

#endif // NNS_FROM_TOOL



#ifdef __cplusplus
extern "C" {
#endif

//------------------------------------------------------------------------------
#define NNS_G2D_DUMMY_DATA8         (u8)0xCC
#define NNS_G2D_DUMMY_DATA16        (u16)0xBEEF
#define NNS_G2D_DUMMY_DATA32        (u32)0xDEADBEEF
#define NNS_G2D_DUMMY_PTR           (u32)0x00000000

//------------------------------------------------------------------------------
#define NNS_G2D_BLKSIG_NAMELABEL        (u32)('LABL')
#define NNS_G2D_BLKSIG_USEREXT          (u32)('UEXT')

#define NNS_G2D_BIGENDIAN_BITMARK          0xfffe
#define NNS_G2D_LITTLEENDIAN_BITMARK       0xfeff



//------------------------------------------------------------------------------
typedef struct NNSG2dBinaryFileHeader
{
    u32        signature;
    u16        byteOrder;
    u16        version;
    u32        fileSize;
    u16        headerSize;
    u16        dataBlocks;

}NNSG2dBinaryFileHeader;

//------------------------------------------------------------------------------
typedef struct NNSG2dBinaryBlockHeader
{
    u32        kind;
    u32        size;

}NNSG2dBinaryBlockHeader;

//------------------------------------------------------------------------------
// User-extended region block header.
typedef struct NNSG2dUserExDataBlock
{
    u32        blkTypeID;
    u32        blkSize;

}NNSG2dUserExDataBlock;




//------------------------------------------------------------------------------
// inline functions 
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
NNS_G2D_INLINE BOOL NNS_G2dIsPad16Valid( u16 pad16 )
{
    return ( NNS_G2D_DUMMY_DATA16 == pad16 ) ? TRUE : FALSE;
}

//------------------------------------------------------------------------------
NNS_G2D_INLINE BOOL NNS_G2dIsPad32Valid( u32 pad32 )
{
    return ( NNS_G2D_DUMMY_DATA32 == pad32 ) ? TRUE : FALSE;
}

//------------------------------------------------------------------------------
NNS_G2D_INLINE u16 NNS_G2dMakeVersionData( u8 majorVer, u8 minorVer )
{
    return (u16)((u16)majorVer << 8 | ((u16)minorVer & 0x00FF ));
}

//------------------------------------------------------------------------------
// Gets the user-extended block having the specified ID.
// pExtendData        Pointer that points to start of user-extended data
// blkTypeID          user-extended data block ID
//
NNS_G2D_INLINE const NNSG2dUserExDataBlock* NNSi_G2dGetUserExDataBlkByID
(
    const void* pExtendData, 
    u32         blkTypeID 
)
{
    if( pExtendData != NULL )
    {
        const NNSG2dUserExDataBlock* pBlk = (const NNSG2dUserExDataBlock*)pExtendData;    
        
        // Found block with specified ID.
        if( pBlk->blkTypeID == blkTypeID )
        {
            return pBlk;
        }
        // Go to next block...
        pBlk = (const NNSG2dUserExDataBlock*)((const u8*)pBlk + pBlk->blkSize);        
    }
    return NULL;
}

#ifdef __cplusplus
} /* extern "C" */
#endif

#endif // NNS_G2D_COMMON_DATA_H_

