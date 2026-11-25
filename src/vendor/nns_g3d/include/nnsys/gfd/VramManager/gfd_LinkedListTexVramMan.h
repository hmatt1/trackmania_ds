/*---------------------------------------------------------------------------*
  Project:  NITRO-System - Graphics foundation
  File:     gfd_LinkedListTexVramMan.h

  Copyright 2004,2005 Nintendo.  All rights reserved.

  These coded instructions, statements, and computer programs contain
  proprietary information of Nintendo of America Inc. and/or Nintendo
  Company Ltd., and are protected by Federal copyright law.  They may
  not be disclosed to third parties or copied or duplicated in any form,
  in whole or in part, without the prior written consent of Nintendo.

  $Log: gfd_LinkedListTexVramMan.h,v $
  Revision 1.7  2006/12/27 04:37:25  kitani_toshikazu
  Added a debug output function

  Revision 1.6  2005/08/17 23:53:48  kitani_toshikazu
  Revised copyright notation

  Revision 1.5  2005/08/17 08:08:55  kitani_toshikazu
  Added a function for debug display

  Revision 1.4  2004/10/18 12:28:23  kitani_toshikazu
  Standardized parameter names. Fixed comments.

  Revision 1.3  2004/09/24 09:37:05  kitani_toshikazu
  Name of NNS_GfdGetLnkPlttVramManagerManagementWorkSize() was changed to NNS_GfdGetLnkPlttVramManagerWorkSize().


  Revision 1.2  2004/09/17 11:35:12  kitani_toshikazu
  Erased the header include for internal module

  Revision 1.1  2004/09/10 10:46:31  kitani_toshikazu
  Registration of the initial version

  $NoKeywords: $
 *---------------------------------------------------------------------------*/
#ifndef NNS_GFD_LINKEDLISTTEXVRAMMAN_H_ 
#define NNS_GFD_LINKEDLISTTEXVRAMMAN_H_

#ifdef __cplusplus
extern "C" {
#endif

#include <nitro.h>
#include <nnsys/gfd/VramManager/gfd_VramMan.h>
#include <nnsys/gfd/VramManager/gfd_TexVramMan_Types.h>
#include <nnsys/gfd/VramManager/gfd_LinkedListVramMan.h>


//------------------------------------------------------------------------------
// Function Declarations
//------------------------------------------------------------------------------
void NNS_GfdDumpLnkTexVramManager();
void NNS_GfdDumpLnkTexVramManagerEx( 
    NNSGfdLnkDumpCallBack           pFuncForNrm, 
    NNSGfdLnkDumpCallBack           pFuncFor4x4, 
    void*                           pUserData );

u32 NNS_GfdGetLnkTexVramManagerWorkSize( u32 numMemBlk );

void NNS_GfdInitLnkTexVramManager
( 
    u32     szByte, 
    u32     szByteFor4x4,
    void*   pManagementWork, 
    u32     szByteManagementWork,
    BOOL    useAsDefault
);

NNSGfdTexKey    NNS_GfdAllocLnkTexVram( u32 szByte, BOOL is4x4comp, u32 opt );
int             NNS_GfdFreeLnkTexVram( NNSGfdTexKey memKey );
void            NNS_GfdResetLnkTexVramState( void );


#ifdef __cplusplus
} /* extern "C" */
#endif

#endif // NNS_GFD_LINKEDLISTTEXVRAMMAN_H_
