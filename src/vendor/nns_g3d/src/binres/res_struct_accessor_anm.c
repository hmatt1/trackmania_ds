/*---------------------------------------------------------------------------*
  Project:  NitroSystem - G3D(Hokotate) -
  File:     res_struct_accessor_anm.c

  Copyright 2004,2005 Nintendo.  All rights reserved.

  These coded instructions, statements, and computer programs contain
  proprietary information of Nintendo of America Inc. and/or Nintendo
  Company Ltd., and are protected by Federal copyright law.  They may
  not be disclosed to third parties or copied or duplicated in any form,
  in whole or in part, without the prior written consent of Nintendo.

  $Log: res_struct_accessor_anm.c,v $
  Revision 1.31  2005/09/09 02:21:02  hatamoto_minoru
  Added the ability to compile as C++ code

  Revision 1.30  2005/02/25 05:38:56  takano_makoto
  Warning measures for signed<->unsigned casts

  Revision 1.29  2004/11/09 02:15:48  nishida_kenji
  fix comments.

  Revision 1.28  2004/10/25 01:27:42  nishida_kenji
  Removed unused code.

  Revision 1.27  2004/09/22 05:44:47  nishida_kenji
  Removed unused code.

  Revision 1.26  2004/09/13 11:01:55  nishida_kenji
  removed unused code

  Revision 1.25  2004/08/03 09:03:20  nishida_kenji
  small fix

  Revision 1.24  2004/08/03 08:44:03  nishida_kenji
  Add NNS_G3dGetAnmByIdx, NNS_G3dGetAnmByName

  Revision 1.23  2004/08/03 04:26:08  nishida_kenji
  Add NNSi_G3dIsValidAnmRes

  Revision 1.22  2004/07/26 01:33:14  hatamoto_minoru
  Changed function name.
  NNS_G3dGetNNSG3dResJntAnmByIdx -> NNS_G3dGetJntAnmByIdx

  Revision 1.21  2004/07/22 09:16:34  kitani_toshikazu
  Renamed NNS_G3dGetTexPatAnm() to NNS_G3dGetTexPatAnmByIdx()

  Revision 1.20  2004/07/22 06:02:59  kitani_toshikazu
  Renamed functions:
  NNS_G3dGetTexPatAnmDataByIdx()
      => NNSi_G3dGetTexPatAnmDataByIdx()
  NNSi_G3dGetTexNameByIdx()
      => NNSi_G3dGetTexPatAnmTexNameByIdx()
  NNSi_G3dGetPlttNameByIdx()
      => NNSi_G3dGetTexPatAnmPlttNameByIdx()

  Revision 1.19  2004/07/22 04:33:12  kitani_toshikazu
  Implemented visibility animation refactoring.

  Revision 1.18  2004/07/22 03:05:23  kitani_toshikazu
  Fixed comments.

  Revision 1.17  2004/07/22 02:57:23  kitani_toshikazu
  Implemented texture pattern animation refactoring.

  Revision 1.16  2004/07/21 13:21:24  kitani_toshikazu
  Added comments

  Revision 1.15  2004/07/21 11:54:32  kitani_toshikazu
  Changed the argument format of NNS_G3dGetJntSRTAnmResult()

  Revision 1.14  2004/07/21 09:06:28  kitani_toshikazu
  Added NNS_G3dGetJntSRTAnmResult().

  Revision 1.13  2004/07/21 01:05:11  kitani_toshikazu
  Added assert.

  Revision 1.12  2004/07/20 01:37:06  nishida_kenji
  fix comments

  Revision 1.11  2004/07/08 23:51:23  kitani_toshikazu
  Fixed GetMatColAnmValue_().

  Revision 1.10  2004/07/07 12:28:23  kitani_toshikazu
  Fixed bug in GetNextFrameIdx_() (calculation part of supplemental candidate index)

  Revision 1.9  2004/07/07 11:54:37  kitani_toshikazu
  Fixed bug with supplemental portion of rgb value.

  Revision 1.8  2004/07/07 07:21:22  kitani_toshikazu
  Fixed bug that occurred when index gotten.

  Revision 1.7  2004/07/06 04:25:35  kitani_toshikazu
  Corrected warning part of CalcBlendMtx_().

  Revision 1.6  2004/07/06 04:19:18  kitani_toshikazu
  Added NNSi_G3dGetTexPatAnmFVByFVIndex()

  Revision 1.5  2004/07/06 02:57:43  kitani_toshikazu
  Implemented linear interpolation.
  Fixed NNS_G3dGetTexPatAnmFV() bug.

  Revision 1.4  2004/07/02 07:23:30  kitani_toshikazu
  Fixed bug in GetJntAnmFrameIdx_().

  Revision 1.3  2004/07/02 01:31:02  kitani_toshikazu
  Fixed access method during frame step 2 or 4.

  Revision 1.2  2004/06/28 09:28:03  kitani_toshikazu
  Avoided warning in NNSi_G3dGetBinaryBlockFromFile().

  Revision 1.1  2004/06/28 08:57:00  kitani_toshikazu
  Described the animation type related to the accessor

  $NoKeywords: $
 *---------------------------------------------------------------------------*/

#ifdef _CVTR
#include <stdlib.h>
#include "g3dcvtr.h"
#else

#endif

#include <nitro/gx.h>
#include <nnsys/g3d/binres/res_struct_accessor.h>

#include "res_print_internal.h"




#define NNS_G3D_SIZE_NNSG3DRESJNTANM    sizeof( NNSG3dResJntAnm )
#define NNS_G3D_SIZE_ROTMTX3            ( 3 * sizeof( u16 ) )
#define NNS_G3D_SIZE_ROTMTX5            ( 5 * sizeof( u16 ) )


BOOL NNSi_G3dIsValidAnmRes(const void* pRes)
{
    const NNSG3dResAnmCommon* p;
    NNS_G3D_NULL_ASSERT(pRes);

    p = (const NNSG3dResAnmCommon*) pRes;
    if (p->anmHeader.category0 == 'M' ||
        p->anmHeader.category0 == 'J' ||
        p->anmHeader.category0 == 'V')
    {
        if (p->anmHeader.category1 == 'CA' ||
            p->anmHeader.category1 == 'VA' ||
            p->anmHeader.category1 == 'MA' ||
            p->anmHeader.category1 == 'TP' ||
            p->anmHeader.category1 == 'TA')
            return TRUE;
    }
    return FALSE;
}


/*---------------------------------------------------------------------------*
    NNS_G3dGetAnmByIdx

    Gets idx level animation resource from animation resource file.
    The animation type is not required.
 *---------------------------------------------------------------------------*/
void*
NNS_G3dGetAnmByIdx(const void* pRes, u32 idx)
{
    const NNSG3dResFileHeader* header;
    const NNSG3dResAnmSet* anmSet;
    const NNSG3dResDictAnmSetData* anmSetData;
    u32* blks;
    NNS_G3D_NULL_ASSERT(pRes);

    header = (const NNSG3dResFileHeader*) pRes;
    blks = (u32*)((u8*)header + header->headerSize);

    anmSet = (const NNSG3dResAnmSet*)((u8*)header + blks[0]);
    anmSetData = (const NNSG3dResDictAnmSetData*)NNS_G3dGetResDataByIdx(&anmSet->dict, idx);

    if (anmSetData)
    {
        return (void*)((u8*)anmSet + anmSetData->offset);
    }
    else
    {
        return NULL;
    }
}


/*---------------------------------------------------------------------------*
    NNS_G3dGetAnmByName

    Gets animation resource that can be referenced with *pName from the animation resource file.
    The animation type is not required.
 *---------------------------------------------------------------------------*/
void*
NNS_G3dGetAnmByName(const void* pRes, const NNSG3dResName* pName)
{
    const NNSG3dResFileHeader* header;
    const NNSG3dResAnmSet* anmSet;
    const NNSG3dResDictAnmSetData* anmSetData;
    u32* blks;
    NNS_G3D_NULL_ASSERT(pRes);
    
    header = (const NNSG3dResFileHeader*) pRes;
    blks = (u32*)((u8*)header + header->headerSize);

    anmSet = (const NNSG3dResAnmSet*)((u8*)header + blks[0]);
    anmSetData = (const NNSG3dResDictAnmSetData*)NNS_G3dGetResDataByName(&anmSet->dict, pName);

    if (anmSetData)
    {
        return (void*)((u8*)anmSet + anmSetData->offset);
    }
    else
    {
        return NULL;
    }
}

//---------------------------------------------------------------------
// Pointer that expresses the function that accesses the data array.
typedef fx32  (*FrameIdxValueAccessFuncPtr)( const void* pDataHead, u32 frameIdx, u32 step, u32 offset );


/*---------------------------------------------------------------------------*
     Common Animation Related Functions
 *---------------------------------------------------------------------------*/

const void* 
NNSi_G3dGetBinaryBlockFromFile
( 
    const u8*  pFileHead, 
    u32        fileSignature, 
    u32        blockSignature 
)
{
    NNS_G3D_NULL_ASSERT( pFileHead );
    {
        u32 i = 0;
        const NNSG3dResFileHeader*   pHeader
           = (const NNSG3dResFileHeader*)&pFileHead[0];

        if( pHeader->sigVal == fileSignature )
        {        
            //
            // About all binary blocks
            //
            for( i = 0 ; i < pHeader->dataBlocks; i++ )
            {
               const NNSG3dResDataBlockHeader* blk 
                   = NNS_G3dGetDataBlockHeaderByIdx( pHeader, i );
               NNS_G3D_NULL_ASSERT( blk );

               if( blk->kind == blockSignature )
               {
                   return (const void*)blk;
               }
            }
        }
        //
        // could not be found
        //
        return NULL;
    }
}


//------------------------------------------------------------------------------
// Checks if the animation header has the specified category information.
static BOOL IsValidAnimHeader( const NNSG3dResAnmHeader* pAnmHeader, u8 cat0, u16 cat1 )
{
    NNS_G3D_NULL_ASSERT( pAnmHeader );
    return (BOOL)( pAnmHeader->category0 == cat0 && 
                   pAnmHeader->category1 == cat1 );
}





/*---------------------------------------------------------------------------*
    Visibility Animation Related Functions
 *---------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------*
  Name:         NNS_G3dGetVisAnmByIdx

  Description:  This function gets the visibility animation of the specified number from the visibility animation set.
                
                If an invalid number was input, the ASSERT will fail.
                
  Arguments:    pAnmSet:        visibility animation set
                idx:        file number
                
  Returns:      Visibility animation
  
 *---------------------------------------------------------------------------*/
const NNSG3dResVisAnm*
NNS_G3dGetVisAnmByIdx( const NNSG3dResVisAnmSet* pAnmSet, u8 idx  )
{
    NNS_G3D_NULL_ASSERT( pAnmSet );
    NNS_G3D_ASSERT( idx < pAnmSet->dict.numEntry );
    
    {
    const NNSG3dResDictVisAnmSetData* pSetData =
        (const NNSG3dResDictVisAnmSetData*)NNS_G3dGetResDataByIdx( &pAnmSet->dict, idx );
        
    return (const NNSG3dResVisAnm*)((u8*)pAnmSet + pSetData->offset);
    }
}

/*---------------------------------------------------------------------------*
  Name:         NNS_G3dGetVisAnmSet

  Description:  This function gets the visibility animation set.
                
  Arguments:    pFileHead   :        pointer to the beginning of nsbva
                
                
  Returns:      visibility animation set
  
 *---------------------------------------------------------------------------*/
const NNSG3dResVisAnmSet*
NNS_G3dGetVisAnmSet( const u8* pFileHead )
{
    const void *pVisBlk 
        = NNSi_G3dGetBinaryBlockFromFile( pFileHead,
                                          NNS_G3D_SIGNATURE_NSBVA,
                                          NNS_G3D_DATABLK_VIS_ANM );
    NNS_G3D_NULL_ASSERT( pVisBlk );
    return (const NNSG3dResVisAnmSet*)pVisBlk;
}





/*---------------------------------------------------------------------------*
    Texture Pattern Animation Related Functions
 *---------------------------------------------------------------------------*/
/*---------------------------------------------------------------------------*
  Name:         NNSi_G3dGetTexNameByIdx

  Description:      This function gets the texture name.
                
  Arguments:    pAnm      :      Texture pattern animation
                idx       :      number of specified texture  (animation result: NNSG3dResTexPatAnmFV.idTex )
                
                
  Returns:      texture name
  
 *---------------------------------------------------------------------------*/
const NNSG3dResName* 
NNSi_G3dGetTexPatAnmTexNameByIdx( const NNSG3dResTexPatAnm* pPatAnm, u8 texIdx )
{
    NNS_G3D_NULL_ASSERT( pPatAnm );
    NNS_G3D_ASSERT( texIdx < pPatAnm->numTex );
    
    {
        const NNSG3dResName* pNameArray 
            = (const NNSG3dResName*)((const u8*)pPatAnm + pPatAnm->ofsTexName);
        
        return &pNameArray[texIdx];
    }
}

/*---------------------------------------------------------------------------*
  Name:         NNSi_G3dGetPlttNameByIdx

  Description:      This function gets the palette name.
                
  Arguments:    pAnm      :      Texture pattern animation
                idx       :      number of specified texture  (animation result: NNSG3dResTexPatAnmFV.idPltt )
                
                
  Returns:      palette name
  
 *---------------------------------------------------------------------------*/
const NNSG3dResName* 
NNSi_G3dGetTexPatAnmPlttNameByIdx( const NNSG3dResTexPatAnm* pPatAnm, u8 plttIdx )
{
    NNS_G3D_NULL_ASSERT( pPatAnm );
    NNS_G3D_ASSERT( plttIdx < pPatAnm->numPltt );
    
    {
        const NNSG3dResName* pNameArray 
            = (const NNSG3dResName*)((const u8*)pPatAnm + pPatAnm->ofsPlttName);
        
        return &pNameArray[plttIdx];
    }
}

/*---------------------------------------------------------------------------*
  Name:         NNSi_G3dGetTexPatAnmFVByFVIndex

  Description:  This function gets the animation result from the designated FV number of the specified number of the texture pattern animation.
                
                
  Arguments:    pAnm      :      Texture pattern animation
                idx       :      specified material number
                fvIdx     :      FV number
                
  Returns:      texture pattern animation, animation result
  
 *---------------------------------------------------------------------------*/
const NNSG3dResTexPatAnmFV* 
NNSi_G3dGetTexPatAnmFVByFVIndex( const NNSG3dResTexPatAnm* pPatAnm, u32 idx, u32 fvIdx )
{
    NNS_G3D_NULL_ASSERT( pPatAnm );
    NNS_G3D_ASSERT( IsValidAnimHeader( &pPatAnm->anmHeader, 'M', 'TP' ) );
    
    
    {
        // gets texture pattern animation
        const NNSG3dResDictTexPatAnmData* pAnmData = 
           NNSi_G3dGetTexPatAnmDataByIdx( pPatAnm, idx );
        
        
        NNS_G3D_ASSERT( fvIdx < pAnmData->numFV );
        {
           // frame->obtains (texture, palette) data array beginning
           const NNSG3dResTexPatAnmFV* pfvArray 
               = (const NNSG3dResTexPatAnmFV*)((u8*)pPatAnm + pAnmData->offset);

           return &pfvArray[fvIdx];
        }
    }
}


/*---------------------------------------------------------------------------*
  Name:         NNSi_G3dGetTexPatAnmFV

  Description:  This function gets the animation result from the designated frame of the specified number of the texture pattern animation.
                
                
  Arguments:    pAnm      :      Texture pattern animation
                idx       :      specified material number
                frame     :      specified frame
                
  Returns:      texture pattern animation, animation result
  
 *---------------------------------------------------------------------------*/
const NNSG3dResTexPatAnmFV* 
NNSi_G3dGetTexPatAnmFV( const NNSG3dResTexPatAnm* pPatAnm, u32 idx, u32 frame )
{
    NNS_G3D_ASSERT( IsValidAnimHeader( &pPatAnm->anmHeader, 'M', 'TP' ) );
    {
        // gets texture pattern animation
        const NNSG3dResDictTexPatAnmData* pAnmData = 
           NNSi_G3dGetTexPatAnmDataByIdx( pPatAnm, idx );
        {
            //
            // frame->obtains (texture, palette) data array beginning
            //
            const NNSG3dResTexPatAnmFV* pfvArray 
                = (const NNSG3dResTexPatAnmFV*)((u8*)pPatAnm + pAnmData->offset);
           
            //
            // Searches FV index.
            // Requests initial search value of index based on hint.
            // Starts search from initial value and gets actual index value.
            //                
            const u32 fvIdx = (u32)( (fx32)pAnmData->ratioDataFrame * frame >> FX32_SHIFT);
            NNS_G3D_ASSERT( fvIdx < pAnmData->numFV );
            //
            // Starts search from initial value and gets actual index value.
            //
            {
                u32 realFvIdx = fvIdx;
                
                // Until the frame value of NNSG3dResTexPatAnmFV becomes smaller than the current frame
                while( realFvIdx > 0 && pfvArray[ realFvIdx ].idxFrame >= frame )
                {
                    realFvIdx--;
                }
                
                // Until the frame of the next FV after the current NNSG3dResTexPatAnmFV becomes larger than the current frame
                while( realFvIdx + 1 < pAnmData->numFV && pfvArray[ realFvIdx + 1 ].idxFrame <= frame )
                {
                    realFvIdx++;
                }    
                NNS_G3D_ASSERT( realFvIdx < pAnmData->numFV );

                
                return &pfvArray[realFvIdx];
            }
        }
    }
}


/*---------------------------------------------------------------------------*
  Name:         NNSi_G3dGetTexPatAnmDataByIdx

  Description:  This function gets the texture pattern animation structure of the specified number material from the texture pattern animation data.
                
                
  Arguments:    pPatAnm   :      Texture pattern animation
                idx       :      specified material number

                
  Returns:      texture pattern animation data
  
 *---------------------------------------------------------------------------*/
const NNSG3dResDictTexPatAnmData* 
NNSi_G3dGetTexPatAnmDataByIdx( const NNSG3dResTexPatAnm* pPatAnm, u32 idx )
{
    NNS_G3D_ASSERT( IsValidAnimHeader( &pPatAnm->anmHeader, 'M', 'TP' ) );
    return (const NNSG3dResDictTexPatAnmData*)NNS_G3dGetResDataByIdx( &pPatAnm->dict, idx );
}


/*---------------------------------------------------------------------------*
  Name:         NNS_G3dGetTexPatAnmByIdx

  Description:  This function gets the texture pattern animation of the specified number from the texture pattern animation set.
                
                If an invalid number was input, the ASSERT will fail.
                
  Arguments:    pAnmSet   :        texture pattern animation set
                idx       :        file number
                
  Returns:      Texture pattern animation
  
 *---------------------------------------------------------------------------*/
const NNSG3dResTexPatAnm*
NNS_G3dGetTexPatAnmByIdx( const NNSG3dResTexPatAnmSet* pAnmSet, u8 idx )
{
    NNS_G3D_NULL_ASSERT( pAnmSet );
    NNS_G3D_ASSERT( idx < pAnmSet->dict.numEntry );
    {
    const NNSG3dResDictTexPatAnmSetData* pSetData =
        (const NNSG3dResDictTexPatAnmSetData*)NNS_G3dGetResDataByIdx( &pAnmSet->dict, idx );

    
    return (const NNSG3dResTexPatAnm*)((u8*)pAnmSet + pSetData->offset);
    }
}

/*---------------------------------------------------------------------------*
  Name:         NNS_G3dGetTexPatAnmSet

  Description:  This function gets the texture pattern animation set.
                
  Arguments:    pFileHead   :        pointer to the beginning of nsbtp
                
                
  Returns:      texture pattern animation set
  
 *---------------------------------------------------------------------------*/
const NNSG3dResTexPatAnmSet*
NNS_G3dGetTexPatAnmSet( const u8* pFileHead )
{
    const void *pVisBlk 
        = NNSi_G3dGetBinaryBlockFromFile( pFileHead,
                                          NNS_G3D_SIGNATURE_NSBTP,
                                          NNS_G3D_DATABLK_TEXPAT_ANM );
    NNS_G3D_NULL_ASSERT( pVisBlk );
    return (const NNSG3dResTexPatAnmSet*)pVisBlk;
}







/*---------------------------------------------------------------------------*
    Texture SRT Animation Related Functions
 *---------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------*
  Name:         NNS_G3dGetTexSRTAnmByIdx

  Description:  This function gets the texture SRT animation of the specified number from the texture SRT animation set.
                If an invalid number was input, the ASSERT will fail.
                
  Arguments:    pTexSRTSet:        texture SRT animation set
                idx:        file number
                
  Returns:      Texture SRT Animation
  
 *---------------------------------------------------------------------------*/
const NNSG3dResTexSRTAnm*
NNS_G3dGetTexSRTAnmByIdx( const NNSG3dResTexSRTAnmSet* pTexSRTSet, u8 idx )
{
    NNS_G3D_NULL_ASSERT( pTexSRTSet );
    NNS_G3D_ASSERT( idx < pTexSRTSet->dict.numEntry );
    {
        const NNSG3dResDictTexSRTAnmSetData* pSetData = 
            (const NNSG3dResDictTexSRTAnmSetData*)NNS_G3dGetResDataByIdx( &pTexSRTSet->dict, idx );
        
        return (const NNSG3dResTexSRTAnm*)((u8*)pTexSRTSet + pSetData->offset );
    }
}

/*---------------------------------------------------------------------------*
  Name:         NNS_G3dGetTexSRTAnmSet

  Description:  This function gets the binary block that expresses the texture SRT animation set.
                
  Arguments:    pFileHead   :        pointer to the beginning of nsbta
                
                
  Returns:      texture SRT animation set
  
 *---------------------------------------------------------------------------*/
const NNSG3dResTexSRTAnmSet*
NNS_G3dGetTexSRTAnmSet( const u8* pFileHead )
{
    const void *pVisBlk 
        = NNSi_G3dGetBinaryBlockFromFile( pFileHead,
                                          NNS_G3D_SIGNATURE_NSBTA,
                                          NNS_G3D_DATABLK_TEXSRT_ANM );
    NNS_G3D_NULL_ASSERT( pVisBlk );
    return (const NNSG3dResTexSRTAnmSet*)pVisBlk;
}


/*---------------------------------------------------------------------------*
  Name:         NNS_G3dGetMatCAnmByIdx

  Description:  This function gets the material color animation of the specified number from the material color animation set.
                If an invalid number was input, the ASSERT will fail.
                
  Arguments:    pAnmSet   :        material color animation set
                idx       :        file number
                
  Returns:      material color animation
  
 *---------------------------------------------------------------------------*/
const NNSG3dResMatCAnm*
NNS_G3dGetMatCAnmByIdx( const NNSG3dResMatCAnmSet* pAnmSet, u8 idx )
{
    NNS_G3D_NULL_ASSERT( pAnmSet );
    NNS_G3D_ASSERT( idx < pAnmSet->dict.numEntry );
    
    {
    const NNSG3dResDictMatCAnmSetData* pSetData = 
        (const NNSG3dResDictMatCAnmSetData*)NNS_G3dGetResDataByIdx( &pAnmSet->dict, idx );
        
    return (const NNSG3dResMatCAnm*)((u8*)pAnmSet + pSetData->offset );
    }
}


/*---------------------------------------------------------------------------*
  Name:         NNS_G3dGetMatCAnmSet

  Description:  This function gets the binary block that expresses the material color animation set.
                
  Arguments:    pFileHead   :        pointer to the beginning of nsbma
                
                
  Returns:      material color animation set
  
 *---------------------------------------------------------------------------*/
const NNSG3dResMatCAnmSet*
NNS_G3dGetMatCAnmSet(const u8* pFileHead)
{
    const void *pVisBlk 
        = NNSi_G3dGetBinaryBlockFromFile( pFileHead,
                                          NNS_G3D_SIGNATURE_NSBMA,
                                          NNS_G3D_DATABLK_MATC_ANM );
    NNS_G3D_NULL_ASSERT( pVisBlk );
    return (const NNSG3dResMatCAnmSet*)pVisBlk;
}


/*---------------------------------------------------------------------------*
  Name:         NNS_G3dGetJntAnmSRTTag

  Description:  This function gets the NNSG3dResJntAnmSRTTag (describing the properties of the SRT data) of the specified node number.
                
                
                
  Arguments:    pJntAnm   :           joint animation
                nodeIdx   :           node number
                
                  
  Returns:      NNSG3dResJntAnmSRTTag of specified node number
  
 *---------------------------------------------------------------------------*/
const NNSG3dResJntAnmSRTTag*
NNS_G3dGetJntAnmSRTTag(const NNSG3dResJntAnm* pJntAnm, 
                       int                    nodeIdx)
{
    NNS_G3D_NULL_ASSERT( pJntAnm );
    NNS_G3D_ASSERT( nodeIdx < pJntAnm->numNode );
    {
        const u16*    pTagOffset 
            = (const u16*)((u8*)pJntAnm + NNS_G3D_SIZE_NNSG3DRESJNTANM);
        const u16     tagOffset  
            = pTagOffset[nodeIdx];

        return (const NNSG3dResJntAnmSRTTag*)((u8*)pJntAnm + tagOffset );
    }
}


/*---------------------------------------------------------------------------*
  Name:         NNS_G3dGetJntAnmByIdx

  Description:  This function gets the joint animation of the specified number from the joint animation set.
                If an invalid number was input, the ASSERT will fail.
                
  Arguments:    pJntAnmSet:           joint animation set
                idx       :           joint animation number
                
  Returns:      joint animation
  
 *---------------------------------------------------------------------------*/
const NNSG3dResJntAnm*
NNS_G3dGetJntAnmByIdx
( 
    const NNSG3dResJntAnmSet*    pJntAnmSet, 
    int                          idx 
)
{
    NNS_G3D_NULL_ASSERT( pJntAnmSet );
    NNS_G3D_ASSERT( idx < pJntAnmSet->dict.numEntry );
    {
        const NNSG3dResDictJntAnmSetData* pJntAnmData = 
            (const NNSG3dResDictJntAnmSetData*)NNS_G3dGetResDataByIdx( &pJntAnmSet->dict, (u32)idx );

        return (const NNSG3dResJntAnm*)((u8*)pJntAnmSet + pJntAnmData->offset);
    }
}


/*---------------------------------------------------------------------------*
  Name:         NNS_G3dGetJntAnmSet

  Description:  This function gets the binary block that expresses the joint animation set.
                
  Arguments:    pFileHead   :        pointer to the beginning of nsbca
                
                
  Returns:      joint animation set
  
 *---------------------------------------------------------------------------*/
const NNSG3dResJntAnmSet*
NNS_G3dGetJntAnmSet( const u8* pFileHead )
{
    const void *pVisBlk 
        = NNSi_G3dGetBinaryBlockFromFile( pFileHead,
                                          NNS_G3D_SIGNATURE_NSBCA,
                                          NNS_G3D_DATABLK_JNT_ANM );
    NNS_G3D_NULL_ASSERT( pVisBlk );
    return (const NNSG3dResJntAnmSet*)pVisBlk;
}
