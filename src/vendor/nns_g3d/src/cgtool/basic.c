/*---------------------------------------------------------------------------*
  Project:  NITRO-System - G3D(Hokotate) -
  File:     basic.c

  Copyright 2004 Nintendo.  All rights reserved.

  These coded instructions, statements, and computer programs contain
  proprietary information of Nintendo of America Inc. and/or Nintendo
  Company Ltd., and are protected by Federal copyright law.  They may
  not be disclosed to third parties or copied or duplicated in any form,
  in whole or in part, without the prior written consent of Nintendo.

  $Log: basic.c,v $
  Revision 1.8  2004/07/15 12:57:28  nishida_kenji
  renamed functions

  Revision 1.7  2004/07/12 09:26:33  nishida_kenji
  (none)

  Revision 1.6  2004/07/12 02:25:15  nishida_kenji
  (none)

  Revision 1.5  2004/07/10 08:48:00  nishida_kenji
  (none)

  Revision 1.4  2004/07/09 12:46:22  nishida_kenji
  added comments

  Revision 1.3  2004/07/09 07:17:27  nishida_kenji
  (none)

  Revision 1.2  2004/07/08 12:46:18  nishida_kenji
  (none)

  Revision 1.1  2004/07/07 12:42:23  nishida_kenji
  Initial check in.

  $NoKeywords: $
 *---------------------------------------------------------------------------*/
#include <nnsys/g3d/cgtool/basic.h>
#include <nnsys/g3d/gecom.h>
#include <nnsys/g3d/binres/res_struct.h>

/* TM: placed in ITCM (0x01ffe81c-0x01ffe8a4) */
#include <nitro/itcm_begin.h>


/*---------------------------------------------------------------------------*
    NNSi_G3dSendJointSRTBasic

    This configures the joint matrix in the geometry engine.
    Normally, the pointer is stored in NNS_G3dSendJointSRT_FuncArray and called when NNS_G3D_SCALINGRULE_STANDARD is specified (in cases where <model_info>::scaling_rule is "si3d.")
    
    

    When called, the mode must be Position/Vector and the matrix that is the subject of the process must be in the current matrix.
    
 *---------------------------------------------------------------------------*/
void NNSi_G3dSendJointSRTBasic(const NNSG3dJntAnmResult* result)
{
    NNS_G3D_NULL_ASSERT(result);

    // At this time, the mode must be Position/Vector.
    // 
    // The matrix that is the subject of the process must be in the current matrix.
    if (!(result->flag & NNS_G3D_JNTANM_RESULTFLAG_TRANS_ZERO))
    {
        if (!(result->flag & NNS_G3D_JNTANM_RESULTFLAG_ROT_ZERO))
        {
            // HACK ALERT
            // It is assumed that "rot" and "trans" are contiguous.
            // That is to say, the code depends on the order of the members of NNSG3dJntAnmResult.
            NNS_G3dGeBufferOP_N(G3OP_MTX_MULT_4x3,
                                (u32*)&result->rot._00,
                                G3OP_MTX_MULT_4x3_NPARAMS);
        }
        else
        {
            // Position/Vector mode is slow, but using a lot of CPU cycles to send a command to change the mode is not desirable.
            // 
            // 
            NNS_G3dGeBufferOP_N(G3OP_MTX_TRANS,
                                (u32*)&result->trans.x,
                                G3OP_MTX_TRANS_NPARAMS);
        }
    }
    else
    {
        if (!(result->flag & NNS_G3D_JNTANM_RESULTFLAG_ROT_ZERO))
        {
            NNS_G3dGeBufferOP_N(G3OP_MTX_MULT_3x3,
                                (u32*)&result->rot._00,
                                G3OP_MTX_MULT_3x3_NPARAMS);
        }
    }

    if (!(result->flag & NNS_G3D_JNTANM_RESULTFLAG_SCALE_ONE))
    {
        NNS_G3dGeBufferOP_N(G3OP_MTX_SCALE,
                            (u32*)&result->scale.x,
                            G3OP_MTX_SCALE_NPARAMS);
    }
}


/*---------------------------------------------------------------------------*
    NNSi_G3dGetJointScaleBasic

    Performs the most basic of scaling, without using *(p + 3), *(p + 4) or *(p + 5).
 *---------------------------------------------------------------------------*/
void NNSi_G3dGetJointScaleBasic(NNSG3dJntAnmResult* pResult,
                                const fx32* p,
                                const u8*,
                                u32 srtflag)
{
    // NOTICE:
    // cmd can be NULL
    // If NNS_G3D_SRTFLAG_SCALE_ONE is ON, p can be NULL

    NNS_G3D_NULL_ASSERT(pResult);
    
    if (srtflag & NNS_G3D_SRTFLAG_SCALE_ONE)
    {
        pResult->flag |= NNS_G3D_JNTANM_RESULTFLAG_SCALE_ONE;
    }
    else
    {
        NNS_G3D_NULL_ASSERT(p);

        pResult->scale.x = *(p + 0);
        pResult->scale.y = *(p + 1);
        pResult->scale.z = *(p + 2);
    }

    // Not used, but best to set anyway (to balance with blend)
    pResult->flag |= NNS_G3D_JNTANM_RESULTFLAG_SCALEEX0_ONE |
                     NNS_G3D_JNTANM_RESULTFLAG_SCALEEX1_ONE;
}
#include <nitro/itcm_end.h>

