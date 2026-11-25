/*---------------------------------------------------------------------------*
  Project:  NitroSystem - Snd - include
  File:     capture.h

  Copyright 2004-2006 Nintendo.  All rights reserved.

  These coded instructions, statements, and computer programs contain
  proprietary information of Nintendo of America Inc. and/or Nintendo
  Company Ltd., and are protected by Federal copyright law.  They may
  not be disclosed to third parties or copied or duplicated in any form,
  in whole or in part, without the prior written consent of Nintendo.

  $Log: capture.h,v $
  Revision 1.21  2006/07/27 07:40:49  ida
  Updated copyright year notation.

  Revision 1.20  2006/04/24 05:10:42  ida
  Added the NNS_SndCaptureDestroyThread function

  Revision 1.19  2005/08/18 07:03:38  ida
  Added NNS_SndCaptureIsActive function
  Added NNS_SndCaptureGetCaptureType function

  Revision 1.18  2004/10/21 02:11:17  ida
  NNS_SndCaptureInit and NNS_SndCaptureMain made private

  Revision 1.17  2004/09/13 06:38:50  ida
  added NNS_SndCaptureStartSampling

  Revision 1.16  2004/09/06 07:26:05  ida
  adjusted interface

  Revision 1.15  2004/08/19 06:42:38  ida
  for sleep mode

  Revision 1.14  2004/07/16 06:42:58  ida
  fixed Project name

  Revision 1.13  2004/07/13 00:56:53  ida
  include nitro/types.h

  Revision 1.12  2004/06/29 06:50:10  ida
  added interval argument

  Revision 1.11  2004/06/28 07:11:32  ida
  added effect library

  Revision 1.10  2004/06/11 01:54:49  ida
  removed NNSi_SndCaptureStop

  Revision 1.9  2004/06/09 08:46:25  ida
  added comments

  Revision 1.8  2004/03/26 11:08:26  ida
  brushups

  Revision 1.7  2004/03/26 04:22:47  ida
  workaround reverb

  Revision 1.6  2004/03/25 10:04:20  ida
  CapFormat -> CaptureFormat

  Revision 1.5  2004/03/22 02:19:18  ida
  added effect functions

  Revision 1.4  2004/02/20 05:03:08  ida
  changed directory

  Revision 1.2  2004/02/19 08:57:14  ida
  ARM7 -> SDK

  Revision 1.1  2004/02/13 01:44:09  ida
  initial version

  
  $NoKeywords: $
 *---------------------------------------------------------------------------*/

#ifndef NNS_SND_CAPTURE_H_
#define NNS_SND_CAPTURE_H_

#include <nitro/types.h>
#include <nitro/snd.h>

#ifdef __cplusplus
extern "C" {
#endif

/******************************************************************************
	enum definition
 ******************************************************************************/

typedef enum
{
    NNS_SND_CAPTURE_FORMAT_PCM16,
    NNS_SND_CAPTURE_FORMAT_PCM8
} NNSSndCaptureFormat;

typedef enum {
    NNS_SND_CAPTURE_TYPE_REVERB,
    NNS_SND_CAPTURE_TYPE_EFFECT,
    NNS_SND_CAPTURE_TYPE_SAMPLING
} NNSSndCaptureType;

/******************************************************************************
	type definition
 ******************************************************************************/

typedef void (*NNSSndCaptureCallback)(
    void* bufferL,
    void* bufferR,
    u32 len,
    NNSSndCaptureFormat format,
    void* arg
);
typedef NNSSndCaptureCallback NNSSndCaptureEffectCallback;

/******************************************************************************
	public function declaration
 ******************************************************************************/

void NNS_SndCaptureCreateThread( u32 threadPrio );
void NNS_SndCaptureDestroyThread( void );

BOOL NNS_SndCaptureStartReverb(    
    void* buffer_p,
    u32 bufSize,
    NNSSndCaptureFormat format,
    int sampleRate,
    int volume
);
void NNS_SndCaptureStopReverb( int frames );
void NNS_SndCaptureSetReverbVolume( int volume, int frames );

BOOL NNS_SndCaptureStartEffect(    
    void* buffer_p,
    u32 bufSize,
    NNSSndCaptureFormat format,
    int sampleRate,
    int interval,
    NNSSndCaptureEffectCallback callback,
    void* arg
);
void NNS_SndCaptureStopEffect( void );

BOOL NNS_SndCaptureStartSampling(    
    void* buffer_p,
    u32 bufSize,
    NNSSndCaptureFormat format,
    int sampleRate,
    int interval,
    NNSSndCaptureCallback callback,
    void* arg
);
void NNS_SndCaptureStopSampling( void );

BOOL NNS_SndCaptureIsActive( void );
NNSSndCaptureType NNS_SndCaptureGetCaptureType( void );

/******************************************************************************
	private function declaration
 ******************************************************************************/

void NNSi_SndCaptureInit( void );
void NNSi_SndCaptureMain( void );

BOOL NNSi_SndCaptureStart(
    NNSSndCaptureType type,
    void* buffer0,
    void* buffer1,
    u32 bufLen,
    NNSSndCaptureFormat format,
    SNDCaptureIn input,
    SNDCaptureOut output,
    BOOL loopFlag,
    int sampleRate,
    int volume,
    int pan0,
    int pan1,
    int interval,
    NNSSndCaptureCallback callback,
    void* arg    
);
void NNSi_SndCaptureStop( void );

void NNSi_SndCaptureBeginSleep( void );
void NNSi_SndCaptureEndSleep( void );

#ifdef __cplusplus
} /* extern "C" */
#endif

#endif /* NNS_SND_CAPTURE_H_ */

