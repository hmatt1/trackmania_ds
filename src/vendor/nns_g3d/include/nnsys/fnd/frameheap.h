/*---------------------------------------------------------------------------*
  Project:  NITRO-System - Foundation library
  File:     frameheap.h

  Copyright 2004,2005 Nintendo.  All rights reserved.

  These coded instructions, statements, and computer programs contain
  proprietary information of Nintendo of America Inc. and/or Nintendo
  Company Ltd., and are protected by Federal copyright law.  They may
  not be disclosed to third parties or copied or duplicated in any form,
  in whole or in part, without the prior written consent of Nintendo.

  $Log: frameheap.h,v $
  Revision 1.9  2005/01/21 04:59:49  kitamurs
  Changed year

  Revision 1.8  2004/10/19 01:19:43  kitamurs
  Changed SDK_*** to NNS_***

  Revision 1.7  2004/07/26 04:56:00  kitamurs
  Added NNS_FndResizeForMBlockFrmHeap().

  Revision 1.6  2004/06/22 08:24:38  kitamurs
  In the Dump function, made the package empty out during FINALROM.

  Revision 1.5  2004/03/23 00:23:42  kitamurs
  Deleted NNS_FndGetFreeSizeForFrmHeap()

  Revision 1.4  2004/03/22 01:26:56  kitamurs
  Made Dump function common among heaps

  Revision 1.3  2004/03/10 07:11:38  kitamurs
  Added function to get address of free area

  Revision 1.2  2004/03/05 00:05:45  kitamurs
  - Changed the type of heap handle
  - Changed so that flag can be set when heap is created.

  Revision 1.1  2004/03/01 00:15:44  kitamurs
  Initial registration.

  $NoKeywords: $
 *---------------------------------------------------------------------------*/

#ifndef NNS_FND_FRAMEHEAP_H_
#define NNS_FND_FRAMEHEAP_H_

#include <nnsys/fnd/heapcommon.h>

#ifdef __cplusplus
extern "C" {
#endif


/* =======================================================================
    constant definitions
   ======================================================================== */

#define NNS_FND_FRMHEAP_FREE_HEAD (1 <<0)
#define NNS_FND_FRMHEAP_FREE_TAIL (1 <<1)
#define NNS_FND_FRMHEAP_FREE_ALL  (NNS_FND_FRMHEAP_FREE_HEAD | NNS_FND_FRMHEAP_FREE_TAIL)


/* =======================================================================
    Type Definitions
   ======================================================================== */

typedef struct NNSiFndFrmHeapState NNSiFndFrmHeapState;

// Structure for state storage
struct NNSiFndFrmHeapState
{
	u32						tagName;        // Tag name
	void*					headAllocator;  // Head location of frame heap
	void*					tailAllocator;  // Tail location of frame heap
	NNSiFndFrmHeapState*    pPrevState;     // Pointer for previous state storage
};

typedef struct NNSiFndFrmHeapHead NNSiFndFrmHeapHead;

// Header information for frame heap
struct NNSiFndFrmHeapHead
{
	void*				    headAllocator;  // Pointer for head memory reserve
	void*				    tailAllocator;  // Pointer for tail memory reserve

	NNSiFndFrmHeapState*	pState;         // State storage parameter
};


/* =======================================================================
    Macro functions
   ======================================================================== */

/*---------------------------------------------------------------------------*
  Name:         NNS_FndCreateFrmHeap

  Description:  Creates a frame heap.

  Arguments:    startAddress: Start address of heap area
                size:         Size of heap area

  Returns:      Returns the handle for the created frame heap if the function succeeds.
                If function fails, NNS_FND_INVALID_HEAP_HANDLE is returned.
 *---------------------------------------------------------------------------*/
#define             NNS_FndCreateFrmHeap(startAddress, size) \
                        NNS_FndCreateFrmHeapEx(startAddress, size, 0)

/*---------------------------------------------------------------------------*
  Name:         NNS_FndAllocFromFrmHeap

  Description:  Allocates a memory block from the frame heap.
                Alignment of the memory block is 4-byte fixed.

  Arguments:    heap:   Handle for frame heap
                size:   Size of the memory block to be allocated (in bytes)

  Returns:      Returns the pointer to the allocated memory block if the allocation is successful.
                
                If fails, NULL is returned.
 *---------------------------------------------------------------------------*/
#define             NNS_FndAllocFromFrmHeap(heap, size) \
                        NNS_FndAllocFromFrmHeapEx(heap, size, NNS_FND_HEAP_DEFAULT_ALIGNMENT)

/*---------------------------------------------------------------------------*
  Name:         NNS_FndGetAllocatableSizeForFrmHeap

  Description:  Get the maximum allocatable size in the frame heap.
                Alignment of the memory block is 4-byte fixed.

  Arguments:    heap:      Handle for frame heap

  Returns:      Returns the maximum allocatable size in the frame heap (in bytes)
 *---------------------------------------------------------------------------*/
#define             NNS_FndGetAllocatableSizeForFrmHeap(heap) \
                        NNS_FndGetAllocatableSizeForFrmHeapEx(heap, NNS_FND_HEAP_DEFAULT_ALIGNMENT)


/* =======================================================================
    Function Prototype
   ======================================================================== */

void*               NNSi_FndGetFreeStartForFrmHeap(
                        NNSFndHeapHandle    heap);

void*               NNSi_FndGetFreeEndForFrmHeap(
                        NNSFndHeapHandle    heap);

#if ! defined(NNS_FINALROM)

    void                NNSi_FndDumpFrmHeap(
                            NNSFndHeapHandle    heap);

// #if ! defined(NNS_FINALROM)
#endif

NNSFndHeapHandle    NNS_FndCreateFrmHeapEx(
                        void*   startAddress,
                        u32     size,
                        u16     optFlag);

void                NNS_FndDestroyFrmHeap(
                        NNSFndHeapHandle    heap);

void*               NNS_FndAllocFromFrmHeapEx(
                        NNSFndHeapHandle    heap,
                        u32                 size,
                        int                 alignment);

void                NNS_FndFreeToFrmHeap(
                        NNSFndHeapHandle    heap,
                        int                 mode);

u32                 NNS_FndGetAllocatableSizeForFrmHeapEx(
                        NNSFndHeapHandle    heap,
                        int                 alignment);

BOOL                NNS_FndRecordStateForFrmHeap(
                        NNSFndHeapHandle    heap,
                        u32                 tagName);

BOOL                NNS_FndFreeByStateToFrmHeap(
                        NNSFndHeapHandle    heap,
                        u32                 tagName);

u32                 NNS_FndAdjustFrmHeap(
                        NNSFndHeapHandle    heap);

u32                 NNS_FndResizeForMBlockFrmHeap(
                        NNSFndHeapHandle    heap,
                        void*               memBlock,
                        u32                 newSize);


#ifdef __cplusplus
} /* extern "C" */
#endif

/* NNS_FND_FRAMEHEAP_H_ */
#endif
