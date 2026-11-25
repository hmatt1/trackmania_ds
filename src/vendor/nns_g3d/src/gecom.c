/*---------------------------------------------------------------------------*
  Project:  NITRO-System - G3D(Hokotate) -
  File:     gecom.c

  Copyright 2004,2005 Nintendo.  All rights reserved.

  These coded instructions, statements, and computer programs contain
  proprietary information of Nintendo of America Inc. and/or Nintendo
  Company Ltd., and are protected by Federal copyright law.  They may
  not be disclosed to third parties or copied or duplicated in any form,
  in whole or in part, without the prior written consent of Nintendo.

  $Log: gecom.c,v $
  Revision 1.19  2005/10/04 04:30:07  nishida_kenji
  Revised comments regarding NNS_G3dGeUseFastDma.

  Revision 1.18  2005/02/25 04:07:41  takano_makoto
  small fix

  Revision 1.17  2004/11/09 02:15:48  nishida_kenji
  fix comments.

  Revision 1.16  2004/10/15 01:32:24  nishida_kenji
  Added comments.

  Revision 1.15  2004/09/22 06:11:41  nishida_kenji
  Added NNS_G3dGeUseFastDma(read warning).

  Revision 1.14  2004/09/16 07:03:29  nishida_kenji
  bugfix NNS_G3dGeSendDL(freeze if GX_DMAID is GX_DMA_NOT_USE).

  Revision 1.13  2004/09/02 02:38:51  nishida_kenji
  Do not DMA if DL is small.

  Revision 1.12  2004/08/30 11:45:55  nishida_kenji
  Dealt with NITRO-CPU Geometry FIFO glitch (2004/08/26).

  Revision 1.11  2004/08/27 07:12:39  nishida_kenji
  added NNS_G3D_USE_FASTGXDMA

  Revision 1.10  2004/07/21 04:27:17  nishida_kenji
  small fix

  Revision 1.9  2004/07/21 02:16:58  nishida_kenji
  use MI_CopyFast

  Revision 1.8  2004/07/19 10:56:34  nishida_kenji
  add sendNB

  Revision 1.7  2004/07/17 12:59:20  nishida_kenji
  revise NNS_G3dGeBufferOP_N

  Revision 1.6  2004/07/12 12:50:46  nishida_kenji
  refactoring

  Revision 1.5  2004/07/12 02:24:53  nishida_kenji
  (none)

  Revision 1.4  2004/07/10 10:45:28  nishida_kenji
  (none)

  Revision 1.3  2004/07/10 08:48:00  nishida_kenji
  (none)

  Revision 1.2  2004/07/07 12:38:32  nishida_kenji
  REVISED

  Revision 1.1  2004/07/02 05:57:00  nishida_kenji
  Initial check in.

  $NoKeywords: $
 *---------------------------------------------------------------------------*/
#include <nnsys/g3d/gecom.h>

//
// NOTICE:
// ONLY FOR SINGLE THREADED CODE
//


////////////////////////////////////////////////////////////////////////////////
//
// Static Variables
//

/*---------------------------------------------------------------------------*
    NNS_G3dFlagGXDmaAsync

    When the flag used by the MI_SendGXCommandAsync used with G3D is not zero, the DMA transfer has not completed.
    
 *---------------------------------------------------------------------------*/
static volatile int NNS_G3dFlagGXDmaAsync  = 0;

//
// NOTICE:
// Even if the buffer for the Ge-related functions is NULL, this must operate correctly.
//

/*---------------------------------------------------------------------------*
    NNS_G3dGeBuffer

    Pointer to the geometry command buffer used by G3D.
    Allocated from the normal stack (DTCM) region memory.

    When a geometry command send request is received during a display list DMA transfer, the CPU processing can proceed by writing the command to this buffer.
    
     Valid for objects with large display lists.
 *---------------------------------------------------------------------------*/
static NNSG3dGeBuffer* NNS_G3dGeBuffer = NULL;


////////////////////////////////////////////////////////////////////////////////
//
// APIs
//


/*---------------------------------------------------------------------------*
    NNS_G3dGeIsSendDLBusy

    Returns whether the geometry command DMA transfer to the geometry engine executed by G3D is in progress.
    
 *---------------------------------------------------------------------------*/
BOOL
NNS_G3dGeIsSendDLBusy(void)
{
    return NNS_G3dFlagGXDmaAsync;
}


/*---------------------------------------------------------------------------*
    NNS_G3dGeIsBufferExist

    Returns whether or nor the command buffer exists.
 *---------------------------------------------------------------------------*/
BOOL
NNS_G3dGeIsBufferExist(void)
{
    return (NNS_G3dGeBuffer != NULL);
}


/*---------------------------------------------------------------------------*
    NNS_G3dGeSetBuffer

    If the command buffer is not yet set in the NNS_G3dGeBuffer, sets p as the buffer.
    
 *---------------------------------------------------------------------------*/
void
NNS_G3dGeSetBuffer(NNSG3dGeBuffer* p)
{
    NNS_G3D_NULL_ASSERT(p);

    if (NNS_G3dGeBuffer == NULL)
    {
        p->idx = 0;
        NNS_G3dGeBuffer = p;
    }
}


/*---------------------------------------------------------------------------*
    NNS_G3dGeReleaseBuffer

    Safely removes the command buffer.
    The return value is a pointer to the removed command buffer.
 *---------------------------------------------------------------------------*/
NNSG3dGeBuffer*
NNS_G3dGeReleaseBuffer(void)
{
    NNSG3dGeBuffer* p;

    NNS_G3dGeFlushBuffer();

    p = NNS_G3dGeBuffer;
    NNS_G3dGeBuffer = NULL;
    return p;
}


NNS_G3D_INLINE void
sendNB(const void* src, void* dst, u32 szByte)
{
    MI_CpuSend32(src, dst, szByte);
}


/*---------------------------------------------------------------------------*
    NNS_G3dGeFlushBuffer

    If the geometry engine is performing DMA transfer, this waits until the process finishes. If there is a geometry command buffer, write the buffer contents to the geometry engine.

    
    After this function ends, geometry commands can be sent directly to the geometry engine. (The G3_XXX functions in the SDK can be used safely.)

 *---------------------------------------------------------------------------*/
void
NNS_G3dGeFlushBuffer(void)
{
    if (NNS_G3dFlagGXDmaAsync)
    {
        NNS_G3dGeWaitSendDL();
    }

    if (NNS_G3dGeBuffer &&
        NNS_G3dGeBuffer->idx > 0)
    {
        sendNB(&NNS_G3dGeBuffer->data[0],
               (void*)&reg_G3X_GXFIFO,
               NNS_G3dGeBuffer->idx << 2);
        NNS_G3dGeBuffer->idx = 0;
    }
}


/*---------------------------------------------------------------------------*
    NNS_G3dGeWaitSendDL

    Waits until geometry command DMA transfer (using NNS_G3dGeSendDL) is complete.

 *---------------------------------------------------------------------------*/
void
NNS_G3dGeWaitSendDL(void)
{
    while(NNS_G3dFlagGXDmaAsync)
        ;
}


/*---------------------------------------------------------------------------*
    NNS_G3dGeIsImmOK

    Returns whether it is OK to send a command directly to FIFO (g3imm.h).
    Returns TRUE if it is OK to send the command.
    The conditions here are that the command buffer does not exist or is empty, and GXDMA transfer is not currently underway.
 *---------------------------------------------------------------------------*/
BOOL
NNS_G3dGeIsImmOK(void)
{
    return (NNS_G3dGeBuffer == NULL || NNS_G3dGeBuffer->idx == 0) &&
           !NNS_G3dGeIsSendDLBusy();
}


/*---------------------------------------------------------------------------*
    NNS_G3dGeIsBufferOK

    Returns whether or not an amount of data equal to numWord can be added to the geometry command buffer.
    Returns TRUE if the data can be added.
 *---------------------------------------------------------------------------*/
BOOL
NNS_G3dGeIsBufferOK(u32 numWord)
{
    return (NNS_G3dGeBuffer != NULL) &&
           (NNS_G3dGeBuffer->idx + numWord <= NNS_G3D_SIZE_COMBUFFER);
}


//
// Exclusively used by NNS_G3dGeSendDL
//
static void
simpleUnlock_(void* arg)
{
    *((volatile int*)arg) = 0;
}

#ifdef NNS_G3D_USE_FASTGXDMA
static BOOL NNS_G3dFlagUseFastDma = TRUE;
#else
static BOOL NNS_G3dFlagUseFastDma = FALSE;
#endif


/*---------------------------------------------------------------------------*
    NNS_G3dGeUseFastDma

    When specifying an argument other than FALSE, the MI_SendGXCommandAsyncFast function is used for the DMA transmission of the geometry command.
    
     In that case, be sure to use it in accordance with "Cautions for DMA Multiple-Channel Parallel Startup in the ARM9 System Bus", Chapter 7 of the Programming Manual.
    
 *---------------------------------------------------------------------------*/
void
NNS_G3dGeUseFastDma(BOOL cond)
{
#ifndef NNS_G3D_USE_FASTGXDMA
    NNS_G3dFlagUseFastDma = (cond);
#endif
}


/*---------------------------------------------------------------------------*
    NNS_G3dGeSendDL

    Safely writes the display list to the Geometry Engine.
 *---------------------------------------------------------------------------*/
void
NNS_G3dGeSendDL(const void* src, u32 szByte)
{
    NNS_G3D_NULL_ASSERT(src);
    NNS_G3D_ASSERT(szByte >= 4);

    // Start transmission
    if (szByte < 256 || GX_DMAID == GX_DMA_NOT_USE)
    {
        NNS_G3dGeBufferOP_N(*(const u32*)src,
                            (const u32*)src + 1,
                            (szByte >> 2) - 1);
    }
    else
    {
        // The command buffer must be flushed in advance
        NNS_G3dGeFlushBuffer();
        NNS_G3dFlagGXDmaAsync = 1;

        if (NNS_G3dFlagUseFastDma)
        {
            MI_SendGXCommandAsyncFast(GX_DMAID,
                                      src,
                                      szByte,
                                      &simpleUnlock_,
                                      (void*)&NNS_G3dFlagGXDmaAsync);
        }
        else
        {
            MI_SendGXCommandAsync(GX_DMAID,
                                  src,
                                  szByte,
                                  &simpleUnlock_,
                                  (void*)&NNS_G3dFlagGXDmaAsync);
        }
    }
}


/*---------------------------------------------------------------------------*
    NNS_G3dGeBufferOP_N

    Sends a geometry command with N arguments.
 *---------------------------------------------------------------------------*/
void
NNS_G3dGeBufferOP_N(u32 op, const u32* args, u32 num)
{
    if (NNS_G3dGeBuffer)
    {
        if (NNS_G3dFlagGXDmaAsync)
        {
            // Is there sufficient empty space in the buffer?
            if (NNS_G3dGeBuffer->idx + 1 + num <= NNS_G3D_SIZE_COMBUFFER)
            {
                NNS_G3dGeBuffer->data[NNS_G3dGeBuffer->idx++] = op;
                if (num > 0)
                {
                    MI_CpuCopyFast(args,
                                   &NNS_G3dGeBuffer->data[NNS_G3dGeBuffer->idx],
                                   num << 2);

                    NNS_G3dGeBuffer->idx += num;
                }
                // Buffering complete
                return;
            }
        }

        // In the end, nothing has been added to the buffer
        // Write immediately after emptying the buffer
        if (NNS_G3dGeBuffer->idx != 0)
        {
            NNS_G3dGeFlushBuffer();
        }
        else
        {
            if (NNS_G3dFlagGXDmaAsync)
            {
                NNS_G3dGeWaitSendDL();
            }
        }
    }
    else
    {
        if (NNS_G3dFlagGXDmaAsync)
        {
            NNS_G3dGeWaitSendDL();
        }
    }

    reg_G3X_GXFIFO = op;
    sendNB(args, (void*)&reg_G3X_GXFIFO, num << 2);
}
