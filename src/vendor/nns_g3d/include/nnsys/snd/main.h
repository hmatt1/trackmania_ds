/*---------------------------------------------------------------------------*
  Project:  NitroSystem - Snd - include
  File:     main.h

  Copyright 2004-2006 Nintendo.  All rights reserved.

  These coded instructions, statements, and computer programs contain
  proprietary information of Nintendo of America Inc. and/or Nintendo
  Company Ltd., and are protected by Federal copyright law.  They may
  not be disclosed to third parties or copied or duplicated in any form,
  in whole or in part, without the prior written consent of Nintendo.

  $Log: main.h,v $
  Revision 1.18  2006/10/12 10:53:32  hatamoto_minoru
  static inline -> inline

  Revision 1.17  2005/02/17 07:51:33  ida
  Changed function name Get to Read

  Revision 1.16  2005/02/16 07:46:27  ida
  Added functions to obtain driver information

  Revision 1.15  2004/10/07 08:44:41  ida
  auto sleep process

  Revision 1.14  2004/10/07 05:57:40  ida
  added NNS_SndSetMonoFlag

  Revision 1.13  2004/08/19 06:43:49  ida
  for sleep mode

  Revision 1.12  2004/08/10 02:28:30  ida
  added NNS_SndStopSoundAll

  Revision 1.11  2004/07/16 06:42:58  ida
  fixed Project name

  Revision 1.10  2004/06/23 06:36:51  ida
  workaround shared work

  Revision 1.9  2004/06/21 01:21:21  ida
  removed NNSi_SndSetOutputMode

  Revision 1.8  2004/06/09 08:45:58  ida
  added NNS_SndStopChannelAll

  Revision 1.7  2004/05/06 04:47:32  ida
  workaround SNDSharedWork

  Revision 1.6  2004/04/28 07:47:26  ida
  fixed comments

  Revision 1.5  2004/04/02 06:49:15  ida
  hid SetOutputMode

  Revision 1.4  2004/03/25 10:06:35  ida
  added SetOutputMode

  Revision 1.3  2004/02/20 05:03:08  ida
  changed directory

  Revision 1.1  2004/02/13 01:44:09  ida
  initial version
  
  $NoKeywords: $
 *---------------------------------------------------------------------------*/

#ifndef NNS_SND_MAIN_H_
#define NNS_SND_MAIN_H_

#include <nitro/snd.h>
#include <nnsys/snd/config.h>

#ifdef __cplusplus
extern "C" {
#endif

/******************************************************************************
	public function declaration
 ******************************************************************************/

void NNS_SndInit( void );
void NNS_SndMain( void );

void NNS_SndStopSoundAll( void );
void NNS_SndStopChannelAll( void );
void NNS_SndSetMasterVolume( int volume );
void NNS_SndSetMonoFlag( BOOL flag );

BOOL NNS_SndUpdateDriverInfo( void );
BOOL NNS_SndReadDriverChannelInfo( int chNo, SNDChannelInfo* info );

/******************************************************************************
	private function declaration
 ******************************************************************************/
BOOL NNSi_SndReadDriverPlayerInfo( int playerNo, SNDPlayerInfo* info );
BOOL NNSi_SndReadDriverTrackInfo( int playerNo, int trackNo, SNDTrackInfo* info );

/******************************************************************************
	ghost functions
 ******************************************************************************/

NNS_SND_INLINE void NNS_SndBeginSleep( void ) {}
NNS_SND_INLINE void NNS_SndEndSleep( void ) {}


#ifdef __cplusplus
} /* extern "C" */
#endif

#endif /* NNS_SND_MAIN_H_ */

