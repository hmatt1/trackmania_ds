/*---------------------------------------------------------------------------*
  Project:  NITRO-System - Multiple Channel Stream library
  File:     mcs.h

  Copyright 2004, 2005 Nintendo.  All rights reserved.

  These coded instructions, statements, and computer programs contain
  proprietary information of Nintendo of America Inc. and/or Nintendo
  Company Ltd., and are protected by Federal copyright law.  They may
  not be disclosed to third parties or copied or duplicated in any form,
  in whole or in part, without the prior written consent of Nintendo.

  $Log: mcs.h,v $
  Revision 1.5.8.1  2007/04/04 01:25:39  nishida
  fixed comments.

  Revision 1.5  2005/01/21 05:00:13  kitamurs
  Changed year

  Revision 1.4  2005/01/17 00:26:07  kitamurs
  Added win32 header

  Revision 1.3  2004/12/15 06:07:30  kitamurs
  Print features

  Revision 1.2  2004/06/14 00:26:20  kitamurs
  Added file I/O header

  Revision 1.1  2004/05/25 07:00:37  kitamurs
  Moved directories

  Revision 1.1  2004/05/24 02:17:22  kitamurs
  Moved directories

  Revision 1.1  2004/04/14 07:02:51  kitamurs
  Registration of the initial version

  $NoKeywords: $
 *---------------------------------------------------------------------------*/

#ifndef NNS_MCS_H_
#define NNS_MCS_H_

#if defined(_WIN32)

#include <nnsys/mcs/base_win32.h>

/* _WIN32 */
#else

#include <nnsys/mcs/base.h>
#include <nnsys/mcs/fileIOcommon.h>
#include <nnsys/mcs/fileIObase.h>
#include <nnsys/mcs/print.h>

/* _WIN32 */
#endif

/* NNS_MCS_H_ */
#endif
