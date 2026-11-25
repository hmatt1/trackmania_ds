/*---------------------------------------------------------------------------*
  Project:  NITRO-System - Graphics foundation
  File:     gfd_PlttVramMan_Types.h

  Copyright 2004-2006 Nintendo.  All rights reserved.

  These coded instructions, statements, and computer programs contain
  proprietary information of Nintendo of America Inc. and/or Nintendo
  Company Ltd., and are protected by Federal copyright law.  They may
  not be disclosed to third parties or copied or duplicated in any form,
  in whole or in part, without the prior written consent of Nintendo.

  $Log: gfd_PlttVramMan_Types.h,v $
  Revision 1.14  2006/10/12 10:53:32  hatamoto_minoru
  static inline -> inline

  Revision 1.13  2005/01/31 00:08:27  nishida
  Corrected the year of the copyright date.

  Revision 1.12  2005/01/28 05:38:39  kitani_toshikazu
  Added the round up process of the zero value size.

  Revision 1.11  2004/12/22 04:19:59  kitani_toshikazu
  Added the assert condition when a key was created illegally with large size

  Revision 1.10  2004/10/18 12:28:23  kitani_toshikazu
  Standardized parameter names. Fixed comments.

  Revision 1.9  2004/09/22 08:34:16  kitani_toshikazu
  Added NNSi_GfdGetPlttKeyRoundupSize()

  Revision 1.8  2004/09/10 10:46:49  kitani_toshikazu
  Moved the NNS_GFD_4PLTT_MAX_ADDR definition

  Revision 1.7  2004/08/30 00:17:03  kitani_toshikazu
  Corrected a spelling error in the comments

  Revision 1.6  2004/07/15 02:45:30  kitani_toshikazu
  Definition of the key that expresses the allocation error

  Revision 1.5  2004/07/10 04:33:03  nishida
  Revision of names

  Revision 1.4  2004/07/10 02:01:01  nishida
  Changed an API name

  Revision 1.3  2004/06/23 08:19:23  kitani_toshikazu
  Fixed comments.

  Revision 1.2  2004/06/23 08:14:05  kitani_toshikazu
  Renamed the global variables

  Revision 1.1  2004/06/16 05:15:25  kitani_toshikazu
  Palette-related additions. Cleaned up source code.

  $NoKeywords: $
 *---------------------------------------------------------------------------*/
#ifndef NNS_GFD_PLTTVRAMMAN_TYPES_H_
#define NNS_GFD_PLTTVRAMMAN_TYPES_H_

#ifdef __cplusplus
extern "C" {
#endif

#include <nitro.h>
#include <nnsys/gfd/gfd_common.h>

#define NNS_GFD_PLTTMASK_16BIT              0xFFFF


#define NNS_GFD_PLTTKEY_SIZE_SHIFT 3
#define NNS_GFD_PLTTKEY_ADDR_SHIFT 3

#define NNS_GFD_PLTTSIZE_MIN ( 0x1 << NNS_GFD_PLTTKEY_SIZE_SHIFT )
#define NNS_GFD_PLTTSIZE_MAX ( NNS_GFD_PLTTMASK_16BIT << NNS_GFD_PLTTKEY_SIZE_SHIFT )


#define NNS_GFD_ALLOC_ERROR_PLTTKEY         (u32)0x0
#define NNS_GFD_4PLTT_MAX_ADDR              0x10000



//------------------------------------------------------------------------------
//
// NNSGfdPlttKey:
// A 32-bit value that can designate the region of the texture palette slot in 8-byte units.
// Values 0-0xffff can be used as the error value (because its size is 0).
//
// 31                    16  15                         0
// 3 bit right-shifted size  3 bit right-shifted offset
//------------------------------------------------------------------------------
typedef u32 NNSGfdPlttKey;


//------------------------------------------------------------------------------
// NNSGfdFuncAllocPlttVram
// szByte:  Specifies the size to allocate in bytes
// is4pltt: Whether the storage of 4-color palette needs to be possible
// opt:     Argument that depends on implementation (i.e., allocation from the front, allocation from the back, etc.)
//------------------------------------------------------------------------------
typedef NNSGfdPlttKey (*NNSGfdFuncAllocPlttVram)(u32 szByte, BOOL is4pltt, u32 opt);




//------------------------------------------------------------------------------
// NNSGfdFuncFreePlttVram
// Designates the key and deallocates the texture image slot region.
// It needs to be implemented in a way it is not going to be vague even without specifying is4pltt.
// Normal return if the return value is 0. Any other value will result in an implementation dependency error.
//------------------------------------------------------------------------------
typedef int (*NNSGfdFuncFreePlttVram)(NNSGfdPlttKey plttKey);


//------------------------------------------------------------------------------
//
// This may also be changed by the user.
//
//------------------------------------------------------------------------------
extern NNSGfdFuncAllocPlttVram  NNS_GfdDefaultFuncAllocPlttVram; 
extern NNSGfdFuncFreePlttVram   NNS_GfdDefaultFuncFreePlttVram;  


//------------------------------------------------------------------------------
//
// The library code will only be able to be accessed via this function.
//
//------------------------------------------------------------------------------
NNS_GFD_INLINE NNSGfdPlttKey
NNS_GfdAllocPlttVram(u32 szByte, BOOL is4pltt, u32 opt)
{
    return (*NNS_GfdDefaultFuncAllocPlttVram)( szByte, is4pltt, opt );
}

NNS_GFD_INLINE int
NNS_GfdFreePlttVram(NNSGfdPlttKey plttKey)
{
    return (*NNS_GfdDefaultFuncFreePlttVram)(plttKey);
}


//------------------------------------------------------------------------------
//
// NNSGfdPlttKey operations-related
//
//
//------------------------------------------------------------------------------


//------------------------------------------------------------------------------
// Gets the rounded size so that NNSGfdPlttKey can be expressed.
NNS_GFD_INLINE u32
NNSi_GfdGetPlttKeyRoundupSize( u32 size )
{
    if( size == 0 )
    {
        return NNS_GFD_PLTTSIZE_MIN;
    }else{
        return (((u32)(size) + ( NNS_GFD_PLTTSIZE_MIN-1 )) & ~( NNS_GFD_PLTTSIZE_MIN-1 ) );
    }
}

//------------------------------------------------------------------------------
NNS_GFD_INLINE NNSGfdPlttKey
NNS_GfdMakePlttKey( u32 addr, u32 size )
{
    // Whether a rounding error has been generated
    SDK_ASSERT( (addr & (u32)((0x1 << NNS_GFD_PLTTKEY_ADDR_SHIFT) - 1 )) == 0 );
    SDK_ASSERT( (size & (u32)((0x1 << NNS_GFD_PLTTKEY_SIZE_SHIFT) - 1 )) == 0 );
    
    // Whether an overflow has been generated
    SDK_ASSERT( ( (size >> NNS_GFD_PLTTKEY_SIZE_SHIFT) & ~NNS_GFD_PLTTMASK_16BIT ) == 0 );
    SDK_ASSERT( ( (addr >> NNS_GFD_PLTTKEY_ADDR_SHIFT) & ~NNS_GFD_PLTTMASK_16BIT ) == 0 );
    
    return    ( ( size >> NNS_GFD_PLTTKEY_SIZE_SHIFT ) << 16 ) 
            | ( 0xFFFF & ( addr >> NNS_GFD_PLTTKEY_ADDR_SHIFT ) );
}

//------------------------------------------------------------------------------
NNS_GFD_INLINE u32
NNS_GfdGetPlttKeyAddr( NNSGfdPlttKey plttKey )
{
    return (u32)( ( 0x0000FFFF & plttKey )  << NNS_GFD_PLTTKEY_ADDR_SHIFT );
}

//------------------------------------------------------------------------------
NNS_GFD_INLINE u32
NNS_GfdGetPlttKeySize( NNSGfdPlttKey plttKey )
{
    return (u32)( ( ( 0xFFFF0000 & plttKey ) >> 16 ) << NNS_GFD_PLTTKEY_SIZE_SHIFT );
}


#ifdef __cplusplus
} /* extern "C" */
#endif

#endif // NNS_GFD_PLTTVRAMMAN_TYPES_H_
