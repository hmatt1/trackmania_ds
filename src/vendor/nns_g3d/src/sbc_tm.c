/*---------------------------------------------------------------------------*
  Project:  NITRO-System - G3D(Hokotate) -
  File:     sbc.c

  Copyright 2004, 2005 Nintendo.  All rights reserved.

  These coded instructions, statements, and computer programs contain
  proprietary information of Nintendo of America Inc. and/or Nintendo
  Company Ltd., and are protected by Federal copyright law.  They may
  not be disclosed to third parties or copied or duplicated in any form,
  in whole or in part, without the prior written consent of Nintendo.

  $Log: sbc.c,v $
  Revision 1.48.4.1  2007/04/05 02:50:38  nishida
  fixed comments.

  Revision 1.48  2005/02/25 05:38:42  takano_makoto
  Warning measures for signed<->unsigned casts

  Revision 1.47  2005/02/22 02:53:48  hatamoto_minoru
  In NODEDESC, BBY the NNS_G3D_RSFLAG_SKIP flag was not processed with a timing C callback. This was fixed.
  In NODEDESC, BBY, BB, the command address was out of alignment when processing after timing C was skipped. This was fixed.

  Revision 1.46  2005/01/20 05:17:29  nishida_kenji
  small fix.

  Revision 1.45  2005/01/19 06:20:14  nishida_kenji
  small fix.

  Revision 1.44  2005/01/06 05:54:54  nishida_kenji
  small fix

  Revision 1.43  2004/12/22 01:54:16  nishida_kenji
  small fix.

  Revision 1.42  2004/12/21 08:27:11  nishida_kenji
  supports env map & proj map.

  Revision 1.41  2004/12/01 06:30:14  nishida_kenji
  fixed NNSi_G3dFuncSbc_BBY.

  Revision 1.40  2004/11/09 02:15:48  nishida_kenji
  fixed comments.

  Revision 1.39  2004/11/04 07:19:02  nishida_kenji
  fixed NNSi_G3dFuncSbc_NODEMIX(fx32 overflow).

  Revision 1.38  2004/10/28 05:20:15  nishida_kenji
  NNSi_G3dFuncSbc_NODEMIX now faster.

  Revision 1.37  2004/10/21 02:15:25  nishida_kenji
  NODEDESC now saves idxNode on NNSG3dRS::currentNodeDesc.

  Revision 1.36  2004/10/07 02:10:43  nishida_kenji
  Added comments.

  Revision 1.35  2004/10/06 04:44:23  nishida_kenji
  workaround for NNSi_G3dFuncSbc_NODEMIX.

  Revision 1.34  2004/09/27 09:57:51  nishida_kenji
  improved callback checking.

  Revision 1.33  2004/09/16 02:47:11  nishida_kenji
  reduced overhead for callbacks.

  Revision 1.32  2004/09/10 09:14:48  nishida_kenji
  kept up with NNS_G3dGlbFlushVP.

  Revision 1.31  2004/09/03 12:04:54  nishida_kenji
  small fix on NNSi_G3dFuncSbc_BBY.

  Revision 1.30  2004/09/01 01:32:30  nishida_kenji
  checked limits (numMat, numNode, numShp).

  Revision 1.29  2004/08/30 11:45:51  nishida_kenji
  dealt with NITRO-CPU Geometry FIFO glitch (2004/08/26).

  Revision 1.28  2004/08/24 09:33:00  nishida_kenji
  bug fix (updateHintVec_).

  Revision 1.27  2004/08/05 08:39:31  nishida_kenji
  split SBC exec loop as G3dDrawInternal_Loop_.

  Revision 1.26  2004/08/05 01:24:43  nishida_kenji
  small bug fix

  Revision 1.25  2004/08/02 12:34:57  nishida_kenji
  bug fix (in the case of texture SRT animation).

  Revision 1.24  2004/07/26 02:21:59  nishida_kenji
  bug fix (if NNS_G3D_RSFLAG_OPT_SKIP_SBCMTXCALC)

  Revision 1.23  2004/07/24 09:14:47  nishida_kenji
  added comments

  Revision 1.22  2004/07/22 07:24:31  nishida_kenji
  fix bugs when billboards are scaled.

  Revision 1.21  2004/07/21 06:34:18  nishida_kenji
  fix glitches (timing of callback) for NODE, MAT, NODEDESC

  Revision 1.20  2004/07/21 02:26:11  nishida_kenji
  NNS_G3dDraw now checks hintvec obsoleteness

  Revision 1.19  2004/07/20 10:45:39  nishida_kenji
  (none)

  Revision 1.18  2004/07/20 07:26:51  nishida_kenji
  small fix.

  Revision 1.17  2004/07/20 01:37:05  nishida_kenji
  fixed comments

  Revision 1.16  2004/07/17 12:54:59  nishida_kenji
  NODEDESC_BB @-> BB
  NODEDESC_BBY -> BBY

  Revision 1.15  2004/07/16 07:26:03  nishida_kenji
  NNS_G3dDraw now runs without cmd buffer.

  Revision 1.13  2004/07/15 02:39:59  nishida_kenji
  added magW on matAnmResult.

  Revision 1.12  2004/07/14 11:32:29  nishida_kenji
  changed sbc function name.
  revised runtime flags

  Revision 1.11  2004/07/13 07:17:28  nishida_kenji
  fixed glitches on sbc's callback.

  Revision 1.10  2004/07/13 01:02:43  nishida_kenji
  Added NNS_G3D_RENDEROBJ_FLAG_NOGECMD
        NNS_G3D_RENDEROBJ_FLAG_SKIP_SBC_DRAW
        NNS_G3D_RENDEROBJ_FLAG_SKIP_SBC_MTXCALC.

  Revision 1.7  2004/07/12 06:44:17  nishida_kenji
  revised callback interface.

  Revision 1.1  2004/07/07 12:41:36  nishida_kenji
  Initial check in.

  $NoKeywords: $
 *---------------------------------------------------------------------------*/
/* TM: this is the game's copy of sbc.c, linked with the game's own objects (its code, ITCM code and DTCM data lie
   between theirs, not with libnnsg3d's). The SBC callbacks have no timing here. */
#define NNS_G3D_SBC_CALLBACK_TIMING_A_DISABLE
#define NNS_G3D_SBC_CALLBACK_TIMING_B_DISABLE
#define NNS_G3D_SBC_CALLBACK_TIMING_C_DISABLE

/* TM: these functions are in ITCM. A function's code goes to the section its first declaration is in, so they
   are declared here, before sbc.h declares them. */
#include <nitro.h>
struct NNSG3dRS_;
struct NNSG3dResMatData_;
#include <nitro/itcm_begin.h>
void NNSi_G3dFuncSbc_NOP(struct NNSG3dRS_*, u32);
void NNSi_G3dFuncSbc_RET(struct NNSG3dRS_*, u32);
void NNSi_G3dFuncSbc_NODE(struct NNSG3dRS_*, u32);
void NNSi_G3dFuncSbc_MTX(struct NNSG3dRS_*, u32);
void NNSi_G3dFuncSbc_MAT(struct NNSG3dRS_*, u32);
void NNSi_G3dFuncSbc_SHP(struct NNSG3dRS_*, u32);
void NNSi_G3dFuncSbc_NODEDESC(struct NNSG3dRS_*, u32);
void NNSi_G3dFuncSbc_POSSCALE(struct NNSG3dRS_*, u32);
void NNSi_G3dFuncSbc_ENVMAP(struct NNSG3dRS_*, u32);
void NNSi_G3dFuncSbc_MAT_InternalDefault(struct NNSG3dRS_* rs,
                                         u32 opt,
                                         const struct NNSG3dResMatData_* mat,
                                         u32 idxMat);
#include <nitro/itcm_end.h>

#include <nnsys/g3d/sbc.h>

#include <nnsys/g3d/kernel.h>
#include <nnsys/g3d/binres/res_struct.h>
#include <nnsys/g3d/glbstate.h>
#include <nnsys/g3d/gecom.h>
#include <nnsys/g3d/binres/res_struct_accessor.h>
#include <nnsys/g3d/util.h>


/* TM: a DTCM flag of the game's, defined elsewhere: BB and BBY write -FX32_ONE to the matrix's _00 while it is set */
extern u8 data_027e049c;

/* TM: a DTCM flag, set by drawRenderObj from the visual it draws: MAT swaps the two cull bits while it is set */
#include <nitro/dtcm_begin.h>
u8 data_027e08a4;
#include <nitro/dtcm_end.h>
#define REG_G3_POLYGON_ATTR_BK_MASK_TM 0xc0   /* the two cull bits (FR and BK) */

/* TM: the game's camera and 3D visual (C++ classes of the game's), the parts drawRenderObj reads */
typedef struct TMCamera_
{
    u8       unk_00[0x10];
    VecFx32  sidePlaneNormals[2];  /* TM: the game's names (Camera); were unk_10 and unk_28 */
    MtxFx43  matrix;
}
TMCamera;

typedef struct TMVisual3d_
{
    u8       unk_00[0x20];
    MtxFx43  matrix;        /* TM: the game's names (Visual3d); were unk_20, unk_50 and unk_86_6 */
    VecFx32  scale;
    u8       unk_5C[0x2a];
    u8       unk_86_0 : 6;
    u8       swapCulling : 1;
}
TMVisual3d;


#include <nitro/itcm_begin.h>
static void
G3dDrawInternal_(NNSG3dRS* pRS, NNSG3dRenderObj* pRenderObj)
{
    NNS_G3D_NULL_ASSERT(pRS);
    NNS_G3D_NULL_ASSERT(pRenderObj);

    /* TM: no flags are set from the render object, no user SBC, no texture matrix function, no callback timing,
       no initialization callback; the command loop is here and does not clear NNS_G3D_RSFLAG_SKIP */
    MI_CpuClearFast(pRS, sizeof(*pRS));

    pRS->isScaleCacheOne[0] = 1; // Depends on endian method

    pRS->c = (u8*)pRenderObj->resMdl + pRenderObj->resMdl->ofsSbc;

    pRS->pRenderObj   = pRenderObj;
    pRS->pResNodeInfo = NNS_G3dGetNodeInfo(pRenderObj->resMdl);
    pRS->pResMat      = NNS_G3dGetMat(pRenderObj->resMdl);
    pRS->pResShp      = NNS_G3dGetShp(pRenderObj->resMdl);
    pRS->funcJntScale = NNS_G3dGetJointScale_FuncArray[pRenderObj->resMdl->info.scalingRule];
    pRS->funcJntMtx   = NNS_G3dSendJointSRT_FuncArray[pRenderObj->resMdl->info.scalingRule];
    pRS->posScale     = pRenderObj->resMdl->info.posScale;
    pRS->invPosScale  = pRenderObj->resMdl->info.invPosScale;

    if (pRenderObj->cbFunc && pRenderObj->cbCmd < NNS_G3D_SBC_COMMAND_NUM)
    {
        pRS->cbVecFunc[pRenderObj->cbCmd] = pRenderObj->cbFunc;
    }

    do
    {
        (*NNS_G3dFuncSbcTable[(*pRS->c) & NNS_G3D_SBCCMD_MASK])
                                (pRS, (*pRS->c) & (u32)NNS_G3D_SBCFLG_MASK);
    }
    while(!(pRS->flag & NNS_G3D_RSFLAG_RETURN));
}


/* TM: NNS_G3dDraw and updateHintVec_ are gone. In their place, the game's draw function: when radius is not 0 and
   a is 0, it first tests a sphere around the visual (center, in the visual's coordinates) against the camera, and
   returns 1 without drawing when it is outside. Then it sets the base matrix and scale from the visual and runs the
   SBC. The name drawRenderObj is ours (it draws pRenderObj, as NNS_G3dDraw did); was func_01ffd518. */
/* the dot product of (dx, dy, dz), 64-bit variables, with a vector */
#define TM_DOT(v) ((fx32)((dx * (v).x + dy * (v).y + dz * (v).z + 0x800) >> FX32_SHIFT))

int
drawRenderObj(NNSG3dRenderObj* pRenderObj, const TMCamera* camera, const TMVisual3d* v, const VecFx32* center,
              fx32 radius, u8 a)
{
    NNSG3dRS rs;

    if (radius != 0 && !a)
    {
        VecFx32 p;
        fx64 dx, dy, dz;
        const VecFx32* trans;
        const VecFx32* camPos;
        const VecFx32* axis;

        p.x = center->x;
        p.y = center->y;
        p.z = center->z;
        MTX_MultVec33(&p, (const MtxFx33*)&v->matrix, &p);
        trans = (const VecFx32*)&v->matrix.m[3];
        p.x += trans->x;
        p.y += trans->y;
        p.z += trans->z;

        camPos = (const VecFx32*)&camera->matrix.m[3];
        axis = (const VecFx32*)&camera->matrix.m[2];
        dy = camPos->y - p.y;   /* y first, as the ROM computes them */
        dx = camPos->x - p.x;
        dz = camPos->z - p.z;
        if (TM_DOT(*axis) > radius)
        {
            return 1;
        }
        if (TM_DOT(camera->sidePlaneNormals[0]) < -radius)
        {
            return 1;
        }
        if (TM_DOT(camera->sidePlaneNormals[1]) < -radius)
        {
            return 1;
        }
        if (radius < 0xa000)
        {
            dy = camPos->y - trans->y;
            dx = camPos->x - trans->x;
            dz = camPos->z - trans->z;
            if ((fx32)((dx * dx + dy * dy + dz * dz + 0x800) >> FX32_SHIFT) > 0x02ee0000)
            {
                return 1;
            }
        }
    }

    data_027e08a4 = v->swapCulling;
    MI_Copy48B(&v->matrix, &NNS_G3dGlb.prmBaseRot);
    {
        const VecFx32* scale = &v->scale;
        NNS_G3dGlb.prmBaseScale.x = scale->x;
        NNS_G3dGlb.prmBaseScale.y = scale->y;
        NNS_G3dGlb.prmBaseScale.z = scale->z;
    }
    NNS_G3dGlb.flag &= ~(NNS_G3D_GLB_FLAG_FLUSH_WVP | NNS_G3D_GLB_FLAG_FLUSH_VP | NNS_G3D_GLB_FLAG_INVBASE_UPTODATE |
                         NNS_G3D_GLB_FLAG_INVBASECAMERA_UPTODATE | NNS_G3D_GLB_FLAG_BASECAMERA_UPTODATE);
    NNS_G3dGlbFlushP_TM();

    NNS_G3dRS = &rs;
    G3dDrawInternal_(&rs, pRenderObj);
    NNS_G3dRS = NULL;
    data_027e08a4 = 0;
    return 0;
}
#include <nitro/itcm_end.h>



//
// Evokes warning regarding the coding of the callback-determination code
// NOTICE:
// Be aware that the callback conditions inside the callback function can be overwritten by the user.
//  In other words, the determination whether or not there is a callback is stored in the auto variable and must not be carried forward when making a determination about the next callback.
// 
//

/*---------------------------------------------------------------------------*
    NNSi_G3dFuncSbc_NOP

    mnemonic:   NNS_G3D_SBC_NOP
    operands:   none
    callbacks:  A/B/C

    Explanation of operations:
    Does nothing.

    Remarks:
    Callback is valid, but the timing specification is meaningless.
 *---------------------------------------------------------------------------*/
void
NNSi_G3dFuncSbc_NOP(NNSG3dRS* rs, u32)
{
    NNS_G3D_NULL_ASSERT(rs);

#if !defined(NNS_G3D_SBC_CALLBACK_TIMING_A_DISABLE) || \
    !defined(NNS_G3D_SBC_CALLBACK_TIMING_B_DISABLE) || \
    !defined(NNS_G3D_SBC_CALLBACK_TIMING_C_DISABLE)
    
    if (rs->cbVecFunc[NNS_G3D_SBC_NOP])
    {
        (*rs->cbVecFunc[NNS_G3D_SBC_NOP])(rs);
    }
#endif

    rs->c++;
}


/*---------------------------------------------------------------------------*
    NNSi_G3dFuncSbc_RET

    mnemonic:   NNS_G3D_SBC_RET
    operands:   none
    callbacks:  A/B/C

    Explanation of operations:
    Returns NNS_G3D_FUNCSBC_STATUS_RETURN and ends execution of Sbc.

    Remarks:
    This is the command at the end of the SBC.
    Callback is valid, but the timing specification is meaningless.
    This command does not increment NNS_G3dRS->c.
 *---------------------------------------------------------------------------*/
void
NNSi_G3dFuncSbc_RET(NNSG3dRS* rs, u32)
{
    NNS_G3D_NULL_ASSERT(rs);

#if !defined(NNS_G3D_SBC_CALLBACK_TIMING_A_DISABLE) || \
    !defined(NNS_G3D_SBC_CALLBACK_TIMING_B_DISABLE) || \
    !defined(NNS_G3D_SBC_CALLBACK_TIMING_C_DISABLE)

    if (rs->cbVecFunc[NNS_G3D_SBC_RET])
    {
        (*rs->cbVecFunc[NNS_G3D_SBC_RET])(rs);
    }
#endif

    rs->flag |= NNS_G3D_RSFLAG_RETURN;
}


/*---------------------------------------------------------------------------*
    NNSi_G3dFuncSbc_NODE

    mnemonic:   NNS_G3D_SBC_NODE
    operands:   nodeID
                flags(1byte)
                    visible if 0x01 is on
    callbacks:  A: before
                B: none
                C: after
    
    Explanation of operations:
    - Calls the TIMING_A callback
    - Performs check before execution of visibility animation
       If visibility animation exists:
           - Sets the NNS_G3D_RSFLAG_NODE_VISIBLE bit in accordance with the result (not the returned value) of the visibility animation blend function
           
       If visibility animation does not exist:
           References "flags" to set the NNS_G3D_RSFLAG_NODE_VISIBLE bit
    - Calls the TIMING_B callback
    - Adds rs->c

    Remarks:
    The NNS_G3D_RSFLAG_NODE_VISIBLE bit is only used inside this function.
 *---------------------------------------------------------------------------*/
void
NNSi_G3dFuncSbc_NODE(NNSG3dRS* rs, u32)
{
    /* TM: the node's visibility is not looked at; only the command is skipped */
    rs->c += 3;
}


/*---------------------------------------------------------------------------*
    NNSi_G3dFuncSbc_MTX

    mnemonic:   NNS_G3D_SBC_MTX
    operands:   idxMtx
    callbacks:  A: before
                B: none
                C: after

    Explanation of operations:
    - Skip this command entirely if NNS_G3D_RSFLAG_NODE_VISIBLE is OFF
    - Calls the TIMING_A callback
    - Load the current matrix from the matrix stack
    - Calls the TIMING_B callback
    - Adds rs->c

    Remarks:
    Everything including the callback is skipped if NNS_G3D_RSFLAG_NODE_VISIBLE is OFF.
    The mode must be set to POSITION_VECTOR before these operations start.
 *---------------------------------------------------------------------------*/
void
NNSi_G3dFuncSbc_MTX(NNSG3dRS* rs, u32)
{
    /* TM: no flag checks and no callbacks */
    u32 arg = *(rs->c + 1);

    NNS_G3dGeBufferOP_N(G3OP_MTX_RESTORE,
                        &arg,
                        G3OP_MTX_RESTORE_NPARAMS);

    rs->c += 2;
}


void
NNSi_G3dFuncSbc_MAT_InternalDefault(NNSG3dRS* rs,
                                    u32 opt,
                                    const NNSG3dResMatData* mat,
                                    u32 idxMat)
{
    /* TM: in DTCM, and not const (const data stays in .rodata) */
#include <nitro/dtcm_begin.h>
    static u32 matColorMask_[8] =
    {
        0x00000000,
        0x00007fff,
        0x7fff0000,
        0x7fff7fff,
        0x00008000,
        0x0000ffff,
        0x7fff8000,
        0x7fffffff
    };
#include <nitro/dtcm_end.h>

    NNS_G3D_NULL_ASSERT(rs);
    NNS_G3D_NULL_ASSERT(mat);

    rs->currentMat = (u8)idxMat;
    rs->flag |= NNS_G3D_RSFLAG_CURRENT_MAT_VALID;
    rs->pMatAnmResult = &rs->tmpMatAnmResult;

    /* TM: no callbacks with timings, no recorded material animation (recMatAnm), no wireframe flag; the
       result's flag is not cleared */
    {
        NNSG3dMatAnmResult* pResult;

        if ((opt == NNS_G3D_SBCFLG_001 || opt == NNS_G3D_SBCFLG_010) &&
            NNSi_G3dBitVecCheck(&rs->isMatCached[0], idxMat))
        {
            pResult = &NNS_G3dRSOnGlb.matCache[idxMat];
        }
        else
        {
            if (opt == NNS_G3D_SBCFLG_010)
            {
                NNSi_G3dBitVecSet(&rs->isMatCached[0], idxMat);
                pResult = &NNS_G3dRSOnGlb.matCache[idxMat];
            }
            else
            {
                pResult = &rs->tmpMatAnmResult;
            }

            {
                // Diffuse & Ambient & VtxColor
                u32 mask = matColorMask_[(mat->flag >> 6) & 7];
                pResult->prmMatColor0 = (NNS_G3dGlb.prmMatColor0 & ~mask) |
                                        (mat->diffAmb & mask);
            }

            {
                // Specular & Emission & Shininess
                u32 mask = matColorMask_[(mat->flag >> 9) & 7];
                pResult->prmMatColor1 = (NNS_G3dGlb.prmMatColor1 & ~mask) |
                                        (mat->specEmi & mask);
            }

            pResult->prmPolygonAttr = (NNS_G3dGlb.prmPolygonAttr & ~mat->polyAttrMask) |
                                      (mat->polyAttr & mat->polyAttrMask);

            /* TM: while data_027e08a4 is set, front and back culling are swapped */
            if (data_027e08a4)
            {
                switch (pResult->prmPolygonAttr & REG_G3_POLYGON_ATTR_BK_MASK_TM)
                {
                case 0x00:
                    break;
                case 0x80:
                    pResult->prmPolygonAttr &= ~REG_G3_POLYGON_ATTR_BK_MASK_TM;
                    pResult->prmPolygonAttr |= 0x40;
                    break;
                case 0x40:
                    pResult->prmPolygonAttr &= ~REG_G3_POLYGON_ATTR_BK_MASK_TM;
                    pResult->prmPolygonAttr |= 0x80;
                    break;
                case 0xc0:
                    break;
                }
            }

            pResult->prmTexImage = mat->texImageParam;
            pResult->prmTexPltt  = mat->texPlttBase;

            if (mat->flag & NNS_G3D_MATFLAG_TEXMTX_USE)
            {
                const u8* p = (const u8*)mat + sizeof(NNSG3dResMatData);

                if (!(mat->flag & NNS_G3D_MATFLAG_TEXMTX_SCALEONE))
                {
                    pResult->scaleS = *((fx32*)(p));
                    pResult->scaleT = *((fx32*)(p + 4));
                    p += 8;
                }
                else
                {
                    pResult->flag |= NNS_G3D_MATANM_RESULTFLAG_TEXMTX_SCALEONE;
                }

                if (!(mat->flag & NNS_G3D_MATFLAG_TEXMTX_ROTZERO))
                {
                    pResult->sinR = *((fx16*)(p));
                    pResult->cosR = *((fx16*)(p + 2));
                    p += 4;
                }
                else
                {
                    pResult->flag |= NNS_G3D_MATANM_RESULTFLAG_TEXMTX_ROTZERO;
                }

                if (!(mat->flag & NNS_G3D_MATFLAG_TEXMTX_TRANSZERO))
                {
                    pResult->transS = *((fx32*)(p));
                    pResult->transT = *((fx32*)(p + 4));
                }
                else
                {
                    pResult->flag |= NNS_G3D_MATANM_RESULTFLAG_TEXMTX_TRANSZERO;
                }

                pResult->flag |= NNS_G3D_MATANM_RESULTFLAG_TEXMTX_SET;
            }

            NNS_G3D_NULL_ASSERT(rs->pRenderObj->funcBlendMat);
            if (rs->pRenderObj->anmMat &&
                NNSi_G3dBitVecCheck(&rs->pRenderObj->hintMatAnmExist[0], idxMat))
            {
                (void)(*rs->pRenderObj->funcBlendMat)(pResult, rs->pRenderObj->anmMat, idxMat);
            }

            if ( pResult->flag & (NNS_G3D_MATANM_RESULTFLAG_TEXMTX_SET |
                                  NNS_G3D_MATANM_RESULTFLAG_TEXMTX_MULT))
            {
                pResult->origWidth  = mat->origWidth;
                pResult->origHeight = mat->origHeight;
                pResult->magW = mat->magW;
                pResult->magH = mat->magH;
            }
        }
        rs->pMatAnmResult = pResult;
    }

    /* TM: the MAT command's callback is called when set, whatever its timing */
    if (rs->cbVecFunc[NNS_G3D_SBC_MAT])
    {
        (*rs->cbVecFunc[NNS_G3D_SBC_MAT])(rs);
    }

    {
        NNSG3dMatAnmResult* pResult;

        NNS_G3D_NULL_ASSERT(rs->pMatAnmResult);

        pResult = rs->pMatAnmResult;

        if (pResult->prmPolygonAttr & REG_G3_POLYGON_ATTR_ALPHA_MASK)
        {
            u32 cmd[7];

            rs->flag &= ~NNS_G3D_RSFLAG_MAT_TRANSPARENT;

            cmd[0] = (G3OP_DIF_AMB      << 0) |
                     (G3OP_SPE_EMI      << 8) |
                     (G3OP_POLYGON_ATTR << 16);
            cmd[1] = pResult->prmMatColor0;
            cmd[2] = pResult->prmMatColor1;
            cmd[3] = pResult->prmPolygonAttr;
            cmd[4] = (G3OP_TEXIMAGE_PARAM << 0) |
                     (G3OP_TEXPLTT_BASE << 8);
            cmd[5] = pResult->prmTexImage;
            cmd[6] = pResult->prmTexPltt;

            NNS_G3dGeBufferData_N(&cmd[0], 7);

            if (pResult->flag & (NNS_G3D_MATANM_RESULTFLAG_TEXMTX_SET |
                                 NNS_G3D_MATANM_RESULTFLAG_TEXMTX_MULT))
            {
                /* TM: Maya's function is called directly (rs->funcTexMtx is not used) */
                NNSi_G3dSendTexSRTMaya(pResult);
            }
        }
        else
        {
            rs->flag |= NNS_G3D_RSFLAG_MAT_TRANSPARENT;
        }
    }
}


/*---------------------------------------------------------------------------*
    NNSi_G3dFuncSbc_MAT

    mnemonic:   NNS_G3D_SBC_MAT([000], [001], [010])
    operands:   idxMat
    callbacks:  A: before
                B: during
                C: after

    Explanation of operations:
    - Skip this command entirely if NNS_G3D_RSFLAG_NODE_VISIBLE is OFF
    - Calls the TIMING_A callback
    - Get/calculate the material information
       Operations relating to the MAT cache will differ, depending on the "opt" settings:
       If the nth bit of rs->isMatCached is standing (where n = idxMat), then the material information can be cached in MAT cache and used.
       

       [000] Do not reference MAT cache
       [001] Read/write to MAT cache
       [010] Read MAT cache

       Set to NNS_G3D_RSFLAG_MAT_TRANSPARENT
       When set, the process up to adding rs->c is skipped.
    - Calls the TIMING_B callback
    - Send the material information to the geometry engine
    - Call the TIMING_C callback
    - Adds rs->c

    Remarks:
    Deciding how best to use [000], [001], [010] is done at time of conversion.
 *---------------------------------------------------------------------------*/
void
NNSi_G3dFuncSbc_MAT(NNSG3dRS* rs, u32 opt)
{
    /* TM: no flag checks but the current material's; the default handler is called directly */
    u32 idxMat;
    idxMat = *(rs->c + 1);

    if (!((rs->flag & NNS_G3D_RSFLAG_CURRENT_MAT_VALID) &&
        (idxMat == rs->currentMat)))
    {
        const NNSG3dResMatData* mat =
            NNS_G3dGetMatDataByIdx(rs->pResMat, idxMat);

        NNSi_G3dFuncSbc_MAT_InternalDefault(rs, opt, mat, idxMat);
    }
    rs->c += 2;
}


/*---------------------------------------------------------------------------*
    NNSi_G3dFuncSbc_SHP

    mnemonic:   NNS_G3D_SBC_SHP
    operands:   idxShp
    callbacks:  A: before
                B: during
                C: after

    Explanation of operations:
    - Skip this entire command if NNS_G3D_RSFLAG_NODE_VISIBLE is OFF and NNS_G3D_RSFLAG_MAT_TRANSPARENT is ON
       
    - Calls the TIMING_A callback
    - Call display list
    - Calls the TIMING_B callback
    - Return the state changed by the display list
    - Call the TIMING_C callback
    - Add rs->c

    Remarks:
 *---------------------------------------------------------------------------*/
void
NNSi_G3dFuncSbc_SHP(NNSG3dRS* rs, u32 opt)
{
    /* TM: only NNS_G3D_RSFLAG_MAT_TRANSPARENT is checked; the SHP command's callback is called when set, and
       what it returns says whether to skip the display list (no timing, no NNS_G3D_RSFLAG_SKIP) */
    if (!(rs->flag & NNS_G3D_RSFLAG_MAT_TRANSPARENT))
    {
        u32 idxShp = *(rs->c + 1);
        const NNSG3dResShpData* shp =
            NNS_G3dGetShpDataByIdx(rs->pResShp, idxShp);
        BOOL skip = FALSE;

        if (rs->cbVecFunc[NNS_G3D_SBC_SHP])
        {
            skip = (*(BOOL (*)(NNSG3dRS*))rs->cbVecFunc[NNS_G3D_SBC_SHP])(rs);
        }
        if (!skip)
        {
            NNS_G3dGeSendDL((u8*)shp + shp->ofsDL, shp->sizeDL);
        }
    }
    rs->c += 2;
}


/*---------------------------------------------------------------------------*
    NNSi_G3dFuncSbc_NODEDESC([000], [001], [010], [011])

    mnemonic:   NNS_G3D_SBC_NODEDESC
    operands:   [000]: idxNode, idxNodeParent, flags
                [001]: idxNode, idxNodeParent, flags, idxMtxDest
                [010]: idxNode, idxNodeParent, flags, idxMtxSrc
                [011]: idxNode, idxNodeParent, flags, idxMtxDest, idxMtxSrc
                0 <= idxMtxSrc, idxMtxDest <= 30
                x = 0 --> checks visibility anm and change currentNode
                x = 1 --> no
    callbacks:  A: before
                B: during
                C: after

    Explanation of operations:
    - If [010], [011] restore idxMtxSrc to current matrix
    - Calls the TIMING_A callback
    - Multiply the current matrix by the model/animation matrix
    - Calls the TIMING_B callback
    - If [001], [011] store current matrix in idxMtxDest
    - Call the TIMING_C callback
    - Add rs->c

    Remarks:
    Unlike with NNS_G3dFuncSbc_NODE, the NODE state is not changed
 *---------------------------------------------------------------------------*/

/* TM: the rotation part of a node's data, as a function of its own (not in ITCM, where NODEDESC is). The name is
   ours. It reads the rotation at *pp into pAnmResult->rot and moves *pp past it. */
static void
getRotDataByNodeData_(const NNSG3dResNodeData* pNd, NNSG3dJntAnmResult* pAnmResult, u8** pp)
{
    /* TM: in DTCM, and not const */
#include <nitro/dtcm_begin.h>
    static u8 pivotUtil_[9][4] =
    {
        {4, 5, 7, 8},
        {3, 5, 6, 8},
        {3, 4, 6, 7},

        {1, 2, 7, 8},
        {0, 2, 6, 8},
        {0, 1, 6, 7},

        {1, 2, 4, 5},
        {0, 2, 3, 5},
        {0, 1, 3, 4}
    };
#include <nitro/dtcm_end.h>
    u8* p = *pp;

    if (pNd->flag & NNS_G3D_SRTFLAG_PIVOT_EXIST)
    {
        fx32 A = *(fx16*)(p + 0);
        fx32 B = *(fx16*)(p + 2);
        u32 idxPivot = (u32)( (pNd->flag & NNS_G3D_SRTFLAG_IDXPIVOT_MASK) >>
                                        NNS_G3D_SRTFLAG_IDXPIVOT_SHIFT );
        // clear anmResult.rot
        MI_Zero36B(&pAnmResult->rot);

        pAnmResult->rot.a[idxPivot] =
            (pNd->flag & NNS_G3D_SRTFLAG_PIVOT_MINUS) ?
                -FX32_ONE :
                FX32_ONE;

        pAnmResult->rot.a[pivotUtil_[idxPivot][0]] = A;
        pAnmResult->rot.a[pivotUtil_[idxPivot][1]] = B;

        pAnmResult->rot.a[pivotUtil_[idxPivot][2]] =
            (pNd->flag & NNS_G3D_SRTFLAG_SIGN_REVC) ? -B : B;

        pAnmResult->rot.a[pivotUtil_[idxPivot][3]] =
            (pNd->flag & NNS_G3D_SRTFLAG_SIGN_REVD) ? -A : A;

        p += 2 * sizeof(fx16);
    }
    else
    {
        fx16* pp_ = (fx16*)p;

        pAnmResult->rot.a[0] = pNd->_00;
        pAnmResult->rot.a[1] = *(pp_ + 0);
        pAnmResult->rot.a[2] = *(pp_ + 1);
        pAnmResult->rot.a[3] = *(pp_ + 2);
        pAnmResult->rot.a[4] = *(pp_ + 3);
        pAnmResult->rot.a[5] = *(pp_ + 4);
        pAnmResult->rot.a[6] = *(pp_ + 5);
        pAnmResult->rot.a[7] = *(pp_ + 6);
        pAnmResult->rot.a[8] = *(pp_ + 7);

        p += 8 * sizeof(fx16);
    }
    *pp = p;
}

void
NNSi_G3dFuncSbc_NODEDESC(NNSG3dRS* rs, u32 opt)
{
    /* TM: no flag checks, no callbacks with timings, no recorded joint animation (recJntAnm), no joint animation
       blend; currentNodeDesc is not set */
    u32 cmdLen = 4;
    u32 idxNode = *(rs->c + 1);

    NNS_G3D_NULL_ASSERT(rs);

    {
        if (opt == NNS_G3D_SBCFLG_010 ||
            opt == NNS_G3D_SBCFLG_011)
        {
            u32 idxMtxSrc;

            ++cmdLen;

            if (opt == NNS_G3D_SBCFLG_010)
            {
                idxMtxSrc = *(rs->c + 4);
            }
            else
            {
                idxMtxSrc = *(rs->c + 5);
            }
            NNS_G3D_ASSERT(idxMtxSrc < 31);

            NNS_G3dGeBufferOP_N(G3OP_MTX_RESTORE,
                                &idxMtxSrc,
                                G3OP_MTX_RESTORE_NPARAMS);
        }
    }

    {
        NNSG3dJntAnmResult* pAnmResult;

        pAnmResult = &rs->tmpJntAnmResult;
        rs->pJntAnmResult = pAnmResult;

        pAnmResult->flag = (NNSG3dJntAnmResultFlag) 0;

        {
            NNSG3dResNodeData* pNd =
                NNS_G3dGetNodeDataByIdx(rs->pResNodeInfo, idxNode);
            u8* p = (u8*)pNd + sizeof(*pNd);

            //
            // Translation
            //
            if (pNd->flag & NNS_G3D_SRTFLAG_TRANS_ZERO)
            {
                pAnmResult->flag |= NNS_G3D_JNTANM_RESULTFLAG_TRANS_ZERO;
            }
            else
            {
                pAnmResult->trans.x = *(fx32*)(p + 0);
                pAnmResult->trans.y = *(fx32*)(p + 4);
                pAnmResult->trans.z = *(fx32*)(p + 8);
                p += 12;
            }

            //
            // Rotation
            //
            if (pNd->flag & NNS_G3D_SRTFLAG_ROT_ZERO)
            {
                pAnmResult->flag |= NNS_G3D_JNTANM_RESULTFLAG_ROT_ZERO;
            }
            else
            {
                getRotDataByNodeData_(pNd, pAnmResult, &p);
            }

            //
            // Scale
            //
            NNS_G3D_NULL_ASSERT(rs->funcJntScale);
            (*rs->funcJntScale)(pAnmResult, (fx32*)p, rs->c, pNd->flag);
        }
        rs->pJntAnmResult = pAnmResult;
    }

    /* TM: the NODEDESC command's callback is called when set, whatever its timing */
    if (rs->cbVecFunc[NNS_G3D_SBC_NODEDESC])
    {
        (*rs->cbVecFunc[NNS_G3D_SBC_NODEDESC])(rs);
    }

    NNS_G3D_NULL_ASSERT(rs->pJntAnmResult);
    NNS_G3D_NULL_ASSERT(rs->funcJntMtx);
    (*rs->funcJntMtx)(rs->pJntAnmResult);

    rs->pJntAnmResult = NULL;

    if (opt == NNS_G3D_SBCFLG_001 ||
        opt == NNS_G3D_SBCFLG_011)
    {
        u32 idxMtxDest;

        ++cmdLen;

        idxMtxDest = *(rs->c + 4);
        NNS_G3D_ASSERT(idxMtxDest < 31);

        NNS_G3dGeBufferOP_N(G3OP_MTX_STORE,
                            &idxMtxDest,
                            G3OP_MTX_STORE_NPARAMS);
    }

    rs->c += cmdLen;
}


/*---------------------------------------------------------------------------*
    NNSi_G3dFuncSbc_BB([000], [001], [010], [011])

    mnemonic:   NNS_G3D_SBC_BB
    operands:   [000]: idxNode
                [001]: idxNode, idxMtxDest
                [010]: idxNode, idxMtxSrc
                [011]: idxNode, idxMtxDest, idxMtxSrc
                0 <= idxMtxSrc, idxMtxDest <= 30
    callbacks:  A: before
                B: during
                C: after

    Explanation of operations:
    - If [010], [011] restore idxMtxSrc to current matrix
    - Calls the TIMING_A callback
    - push the projection matrix and set the unit matrix
    - wait for the geometry engine to stop, and take out the current matrix
    - use the CPU to process so that this becomes the billboard matrix, then store in the current matrix
    - Calls the TIMING_B callback
    - If [001], [011] store current matrix in idxMtxDest
    - Call the TIMING_C callback
    - Add rs->c

    Remarks:
 *---------------------------------------------------------------------------*/
void
NNSi_G3dFuncSbc_BB(NNSG3dRS* rs, u32 opt)
{
    //
    // parallel billboard display in the camera projection plane
    //
    u32 cmdLen = 2;

    /* TM: in DTCM */
#include <nitro/dtcm_begin.h>
    static u32 bbcmd1[] =
    {
        ((G3OP_MTX_POP << 0)       |
         (G3OP_MTX_MODE << 8)      |
         (G3OP_MTX_LOAD_4x3 << 16) |
         (G3OP_MTX_SCALE << 24)),
        1,
        GX_MTXMODE_POSITION_VECTOR,
        FX32_ONE, 0, 0, 
        0, FX32_ONE, 0,
        0, 0, FX32_ONE,
        0, 0, 0,   // This is subject to change (Trans)
        0, 0, 0    // This is subject to change (Scale)
    };
#include <nitro/dtcm_end.h>
    
    VecFx32* trans = (VecFx32*)&bbcmd1[12];
    VecFx32* scale = (VecFx32*)&bbcmd1[15];
    MtxFx44 m;
    BOOL cbFlag;
    NNSG3dSbcCallBackTiming cbTiming;

    NNS_G3D_NULL_ASSERT(rs);

    /* TM: no NNS_G3D_RSFLAG_OPT_SKIP_SBCDRAW test */
    {
        if (opt == NNS_G3D_SBCFLG_010 ||
            opt == NNS_G3D_SBCFLG_011)
        {
            ++cmdLen;

            if (!(rs->flag & NNS_G3D_RSFLAG_OPT_NOGECMD))
            {
                u32 idxMtxSrc;
                if (opt == NNS_G3D_SBCFLG_010)
                {
                    idxMtxSrc = *(rs->c + 2);
                }
                else
                {
                    idxMtxSrc = *(rs->c + 3);
                }
                NNS_G3D_ASSERT(idxMtxSrc < 31);

                NNS_G3dGeBufferOP_N(G3OP_MTX_RESTORE,
                                    &idxMtxSrc,
                                    1);
            }
        }
    }

    // Callback A
    // If NNS_G3D_RSFLAG_SKIP is set internally, the billboard matrix configuration operations can be replaced.
    // 
    cbFlag = NNSi_G3dCallBackCheck_A(rs, NNS_G3D_SBC_BB, &cbTiming);

    if (!cbFlag)   /* TM: no NNS_G3D_RSFLAG_OPT_NOGECMD test */
    {
        // flush the buffer
        NNS_G3dGeFlushBuffer();

        //
        // immediate sending is possible up to next callback point
        //

        // command transmission:
        // change to PROJ mode
        // save the projection matrix
        // set the unit matrix
        reg_G3X_GXFIFO = ((G3OP_MTX_MODE << 0) |
                          (G3OP_MTX_PUSH << 8) |
                          (G3OP_MTX_IDENTITY << 16));
        reg_G3X_GXFIFO = (u32)GX_MTXMODE_PROJECTION;
        reg_G3X_GXFIFO = 0; // 2004/08/26 geometry fifo glitch

        // Wait further for the geometry engine to stop
        // Get the current matrix
        while (G3X_GetClipMtx(&m))
            ;

        if (NNS_G3dGlb.flag & NNS_G3D_GLB_FLAG_FLUSH_WVP)
        {
            // If the camera matrix is in the projection matrix, the camera matrix with SRT must be multiplied from the back in advance.
            // 
            const MtxFx43* cam = NNS_G3dGlbGetSrtCameraMtx();
            MtxFx44 tmp;

            MTX_Copy43To44(cam, &tmp);
            MTX_Concat44(&m, &tmp, &m);
        }
        else if (NNS_G3dGlb.flag & NNS_G3D_GLB_FLAG_FLUSH_VP)
        {
            const MtxFx43* cam = NNS_G3dGlbGetCameraMtx();
            MtxFx44 tmp;

            MTX_Copy43To44(cam, &tmp);
            MTX_Concat44(&m, &tmp, &m);
        }

        // billboard matrix calculation
        /* TM: the game's mirror flag (data_027e049c, set by the frame code) flips the billboard */
        {
            MtxFx43* mtx = (MtxFx43*)&bbcmd1[3];
            mtx->_00 = data_027e049c ? -FX32_ONE : FX32_ONE;
        }

        trans->x = m._30;
        trans->y = m._31;
        trans->z = m._32;

        scale->x = VEC_Mag((VecFx32*)&m._00);
        scale->y = VEC_Mag((VecFx32*)&m._10);
        scale->z = VEC_Mag((VecFx32*)&m._20);

        if (NNS_G3dGlb.flag & NNS_G3D_GLB_FLAG_FLUSH_WVP)
        {
            // projection matrix POP
            // restore to POS_VEC
            // set the inverse matrix of the camera with SRT
            reg_G3X_GXFIFO = (G3OP_MTX_POP << 0)  |
                             (G3OP_MTX_MODE << 8) |
                             (G3OP_MTX_LOAD_4x3 << 16);
            MI_CpuSend32(&bbcmd1[1],
                         &reg_G3X_GXFIFO,
                         2 * sizeof(u32));
            MI_CpuSend32(NNS_G3dGlbGetInvSrtCameraMtx(),
                         &reg_G3X_GXFIFO,
                         G3OP_MTX_LOAD_4x3_NPARAMS * sizeof(u32));

            // multiply by current matrix
            // multiply the calculated scale
            reg_G3X_GXFIFO = (G3OP_MTX_MULT_4x3 << 0) | (G3OP_MTX_SCALE << 8);
            MI_CpuSend32(&bbcmd1[3],
                         &reg_G3X_GXFIFO,
                         sizeof(MtxFx43) + sizeof(VecFx32));
        }
        else if (NNS_G3dGlb.flag & NNS_G3D_GLB_FLAG_FLUSH_VP)
        {
            // projection matrix POP
            // restore to POS_VEC
            // set the inverse matrix of the camera
            reg_G3X_GXFIFO = (G3OP_MTX_POP << 0)  |
                             (G3OP_MTX_MODE << 8) |
                             (G3OP_MTX_LOAD_4x3 << 16);
            MI_CpuSend32(&bbcmd1[1],
                         &reg_G3X_GXFIFO,
                         2 * sizeof(u32));
            MI_CpuSend32(NNS_G3dGlbGetInvCameraMtx(),
                         &reg_G3X_GXFIFO,
                         G3OP_MTX_LOAD_4x3_NPARAMS * sizeof(u32));

            // multiply by current matrix
            // multiply the calculated scale
            reg_G3X_GXFIFO = (G3OP_MTX_MULT_4x3 << 0) | (G3OP_MTX_SCALE << 8);
            MI_CpuSend32(&bbcmd1[3],
                         &reg_G3X_GXFIFO,
                         sizeof(MtxFx43) + sizeof(VecFx32));
        }
        else
        {
            // projection matrix POP
            // restore to POS_VEC
            // store in the current matrix
            // multiply the calculated scale
            MI_CpuSend32(&bbcmd1[0],
                         &reg_G3X_GXFIFO,
                         18 * sizeof(u32));
        }
    }

    // Callback C
    // You can insert any process before the next command.
    // Also, by turning ON NNS_G3D_RSFLAG_SKIP, the current matrix store operations can be replaced
    // 
    cbFlag = NNSi_G3dCallBackCheck_C(rs, NNS_G3D_SBC_BB, cbTiming);

    if (opt == NNS_G3D_SBCFLG_001 ||
        opt == NNS_G3D_SBCFLG_011)
    {
        ++cmdLen;

        if (!cbFlag)
        {
            {   /* TM: no NNS_G3D_RSFLAG_OPT_NOGECMD test */
                u32 idxMtxDest;
                idxMtxDest = *(rs->c + 2);

                NNS_G3D_ASSERT(idxMtxDest < 31);

                // Here, it may not be possible to immediately send.
                NNS_G3dGeBufferOP_N(G3OP_MTX_STORE,
                                    &idxMtxDest,
                                    G3OP_MTX_STORE_NPARAMS);
            }
        }
    }

    rs->c += cmdLen;
}


/*---------------------------------------------------------------------------*
    NNSi_G3dFuncSbc_BBY([000], [001], [010], [011])

    mnemonic:   NNS_G3D_SBC_BBY
    operands:   [000]: idxNode
                [001]: idxNode, idxMtxDest
                [010]: idxNode, idxMtxSrc
                [011]: idxNode, idxMtxDest, idxMtxSrc
                0 <= idxMtxSrc, idxMtxDest <= 30
    callbacks:  A: before
                B: during
                C: after

    Explanation of operations:
    - If [010], [011] restore idxMtxSrc to current matrix
    - Calls the TIMING_A callback
    - push the projection matrix and set the unit matrix
    - wait for the geometry engine to stop, and take out the current matrix
    - use the CPU to process so that it becomes the Y-axis billboard matrix, then store it in the current matrix
    - Calls the TIMING_B callback
    - If [001], [011] store current matrix in idxMtxDest
    - Call the TIMING_C callback
    - Add rs->c

    Remarks:
 *---------------------------------------------------------------------------*/
void
NNSi_G3dFuncSbc_BBY(NNSG3dRS* rs, u32 opt)
{
    u32 cmdLen = 2;
    MtxFx44 m;

    /* TM: in DTCM */
#include <nitro/dtcm_begin.h>
    static u32 bbcmd1[] =
    {
        ((G3OP_MTX_POP << 0)       |
         (G3OP_MTX_MODE << 8)      |
         (G3OP_MTX_LOAD_4x3 << 16) |
         (G3OP_MTX_SCALE << 24)),
        1,
        GX_MTXMODE_POSITION_VECTOR,
        FX32_ONE, 0, 0, // This is subject to change (4x3Mtx)
        0, FX32_ONE, 0,
        0, 0, FX32_ONE,
        0, 0, 0,   
        0, 0, 0    // This is subject to change (Scale)
    };
#include <nitro/dtcm_end.h>
    VecFx32* trans = (VecFx32*)&bbcmd1[12];
    VecFx32* scale = (VecFx32*)&bbcmd1[15];
    MtxFx43* mtx   = (MtxFx43*)&bbcmd1[3];
    BOOL cbFlag;
    NNSG3dSbcCallBackTiming cbTiming;

    NNS_G3D_NULL_ASSERT(rs);

    /* TM: no NNS_G3D_RSFLAG_OPT_SKIP_SBCDRAW test */
    {
        if (opt == NNS_G3D_SBCFLG_010 ||
            opt == NNS_G3D_SBCFLG_011)
        {
            ++cmdLen;
            if (!(rs->flag & NNS_G3D_RSFLAG_OPT_NOGECMD))
            {
                u32 idxMtxSrc;
                if (opt == NNS_G3D_SBCFLG_010)
                {
                    idxMtxSrc = *(rs->c + 2);
                }
                else
                {
                    idxMtxSrc = *(rs->c + 3);
                }
                NNS_G3D_ASSERT(idxMtxSrc < 31);
                NNS_G3dGeBufferOP_N(G3OP_MTX_RESTORE,
                                    &idxMtxSrc,
                                    1);
            }
        }
    }

    // Callback A
    // If NNS_G3D_RSFLAG_SKIP is set internally, the billboard matrix configuration operations can be replaced
    // 
    cbFlag = NNSi_G3dCallBackCheck_A(rs, NNS_G3D_SBC_BBY, &cbTiming);

    if (!cbFlag)   /* TM: no NNS_G3D_RSFLAG_OPT_NOGECMD test */
    {
        // flush the buffer
        NNS_G3dGeFlushBuffer();

        //
        // immediate sending is possible up to next callback point
        //

        // command transmission:
        // change to PROJ mode
        // save the projection matrix
        // set the unit matrix
        reg_G3X_GXFIFO = ((G3OP_MTX_MODE << 0) |
                          (G3OP_MTX_PUSH << 8) |
                          (G3OP_MTX_IDENTITY << 16));
        reg_G3X_GXFIFO = (u32)GX_MTXMODE_PROJECTION;
        reg_G3X_GXFIFO = 0; // 2004/08/26 geometry fifo glitch

        // Wait further for the geometry engine to stop
        // Get the current matrix (clip matrix)
        while (G3X_GetClipMtx(&m))
            ;

        if (NNS_G3dGlb.flag & NNS_G3D_GLB_FLAG_FLUSH_WVP)
        {
            // If the camera matrix is in the projection matrix, the camera matrix with SRT must be multiplied from the back in advance.
            // 
            const MtxFx43* cam = NNS_G3dGlbGetSrtCameraMtx();
            MtxFx44 tmp;

            MTX_Copy43To44(cam, &tmp);
            MTX_Concat44(&m, &tmp, &m);
        }
        else if (NNS_G3dGlb.flag & NNS_G3D_GLB_FLAG_FLUSH_VP)
        {
            // If the camera matrix is in the projection matrix, the camera matrix must be multiplied from the back in advance.
            // 
            const MtxFx43* cam = NNS_G3dGlbGetCameraMtx();
            MtxFx44 tmp;

            MTX_Copy43To44(cam, &tmp);
            MTX_Concat44(&m, &tmp, &m);
        }

        // billboard matrix calculation

        // 1: divert the translation
        /* TM: the game's mirror flag (data_027e049c, set by the frame code) flips the billboard */
        mtx->_00 = data_027e049c ? -FX32_ONE : FX32_ONE;

        trans->x = m._30;
        trans->y = m._31;
        trans->z = m._32;

        // 2: approximate the scale with the size of the vector on each line
        scale->x = VEC_Mag((VecFx32*)&m._00);
        scale->y = VEC_Mag((VecFx32*)&m._10);
        scale->z = VEC_Mag((VecFx32*)&m._20);

        // 3: the rotation  matrix will be the rotation matrix for the X-axis as a the result, so set an appropriate value
        //    
        if (m._11 != 0 || m._12 != 0)
        {
            VEC_Normalize((VecFx32*)&m._10, (VecFx32*)&mtx->_10);

            mtx->_21 = -mtx->_12;
            mtx->_22 = mtx->_11;
        }
        else
        {
            VEC_Normalize((VecFx32*)&m._20, (VecFx32*)&mtx->_20);
            
            mtx->_12 = -mtx->_21;
            mtx->_11 = mtx->_22;
        }

        if (NNS_G3dGlb.flag & NNS_G3D_GLB_FLAG_FLUSH_WVP)
        {
            // projection matrix POP
            // restore to POS_VEC
            // set the inverse matrix of the camera with SRT
            reg_G3X_GXFIFO = (G3OP_MTX_POP << 0)  |
                             (G3OP_MTX_MODE << 8) |
                             (G3OP_MTX_LOAD_4x3 << 16);
            MI_CpuSend32(&bbcmd1[1],
                         &reg_G3X_GXFIFO,
                         2 * sizeof(u32));
            MI_CpuSend32(NNS_G3dGlbGetInvSrtCameraMtx(),
                         &reg_G3X_GXFIFO,
                         G3OP_MTX_LOAD_4x3_NPARAMS * sizeof(u32));
            
            // multiply by current matrix
            // multiply the calculated scale        
            reg_G3X_GXFIFO = (G3OP_MTX_MULT_4x3 << 0) | (G3OP_MTX_SCALE << 8);
            MI_CpuSend32(&bbcmd1[3],
                         &reg_G3X_GXFIFO,
                         sizeof(MtxFx43) + sizeof(VecFx32));
        }
        else if (NNS_G3dGlb.flag & NNS_G3D_GLB_FLAG_FLUSH_VP)
        {
            // projection matrix POP
            // restore to POS_VEC
            // set the inverse matrix of the camera
            reg_G3X_GXFIFO = (G3OP_MTX_POP << 0)  |
                             (G3OP_MTX_MODE << 8) |
                             (G3OP_MTX_LOAD_4x3 << 16);
            MI_CpuSend32(&bbcmd1[1],
                         &reg_G3X_GXFIFO,
                         2 * sizeof(u32));
            MI_CpuSend32(NNS_G3dGlbGetInvCameraMtx(),
                         &reg_G3X_GXFIFO,
                         G3OP_MTX_LOAD_4x3_NPARAMS * sizeof(u32));
            
            // multiply by current matrix
            // multiply the calculated scale        
            reg_G3X_GXFIFO = (G3OP_MTX_MULT_4x3 << 0) | (G3OP_MTX_SCALE << 8);
            MI_CpuSend32(&bbcmd1[3],
                         &reg_G3X_GXFIFO,
                         sizeof(MtxFx43) + sizeof(VecFx32));
        }
        else
        {
            // projection matrix POP
            // restore to POS_VEC
            // store in the current matrix
            // multiply the calculated scale
            MI_CpuSend32(&bbcmd1[0], &reg_G3X_GXFIFO, 18 * sizeof(u32));
        }
    }

    // Callback C
    // You can insert any process before the next command.
    // Also, by turning ON NNS_G3D_RSFLAG_SKIP, the current matrix store operations can be replaced
    // 
    cbFlag = NNSi_G3dCallBackCheck_C(rs, NNS_G3D_SBC_BBY, cbTiming);

    if (opt == NNS_G3D_SBCFLG_001 ||
        opt == NNS_G3D_SBCFLG_011)
    {
        ++cmdLen;

        if (!cbFlag)
        {
            {   /* TM: no NNS_G3D_RSFLAG_OPT_NOGECMD test */
                u32 idxMtxDest;
                idxMtxDest = *(rs->c + 2);

                NNS_G3D_ASSERT(idxMtxDest < 31);
                // Here, it may not be possible to immediately send.
                NNS_G3dGeBufferOP_N(G3OP_MTX_STORE,
                                    &idxMtxDest,
                                    G3OP_MTX_STORE_NPARAMS);
            }
        }
    }

    rs->c += cmdLen;
}


/*---------------------------------------------------------------------------*
    NNSi_G3dFuncSbc_NODEMIX

    mnemonic:   NNS_G3D_SBC_NODEMIX
    operands:   idxMtxDest, numMtx, idxStack1, idxMtx1, ratio1, ... ,
                                    idxStackN, idxMtxN, ratioN
    callbacks:  none

    Explanation of operations:
    - Calculates the sum (ratio * InvM(InvN) * AnmM), then stores it in the matrix stack idxMtxDest.
      In other words, it blends with the matrix that performs the operation for returning the vertex to each joint local coordinate via the inverse matrix (InvM, InvN) and multiplies by the animation matrix.
      
    - The inverse matrix of the modeling conversion matrix (InvM, InvN) is stored in the model resource.
      It is calculated when converting using g3dcvtr.
    - matrix multiplication is performed using the geometry engine.
    - vertices with applied weighted envelopes are stored with global coordinates.

    Remarks:
 *---------------------------------------------------------------------------*/
void
NNSi_G3dFuncSbc_NODEMIX(NNSG3dRS* rs, u32)
{
    fx64 w = 0;
    const NNSG3dResEvpMtx* evpMtx =
        (const NNSG3dResEvpMtx*)((u8*)rs->pRenderObj->resMdl +
                                    rs->pRenderObj->resMdl->ofsEvpMtx);
    u32 numMtx = *(rs->c + 2);
    u8* p = rs->c + 3;

    NNS_G3D_ASSERT(numMtx >= 2);

#if (NNS_G3D_USE_EVPCACHE)
    {
        u32 i;
        struct
        {
            MtxFx43 M;
            MtxFx33 N;
        } sum;
        MtxFx44* pX;
        MtxFx33* pY;

        MI_CpuClearFast(&sum, sizeof(sum));
        NNS_G3dGeFlushBuffer();

        G3_MtxMode(GX_MTXMODE_PROJECTION);
        G3_StoreMtx(1);
        G3_Identity();
        G3_MtxMode(GX_MTXMODE_POSITION_VECTOR);

        for (i = 0; i < numMtx; ++i)
        {
            u32 idxJnt = *(p + 1);
            BOOL evpCached = NNSi_G3dBitVecCheck(&rs->isEvpCached[0], idxJnt);

            pX = &NNS_G3dRSOnGlb.evpCache[idxJnt].M;
            if (!evpCached)
            {
                NNSi_G3dBitVecSet(&rs->isEvpCached[0], idxJnt);

                G3_RestoreMtx(*p);
                G3_MtxMode(GX_MTXMODE_POSITION);
                G3_MultMtx43(&evpMtx[idxJnt].invM);
            }

            if (i != 0)
            {
                sum.N.m[0][0] += (w * pY->m[0][0]) >> FX32_SHIFT;
                sum.N.m[0][1] += (w * pY->m[0][1]) >> FX32_SHIFT;
                sum.N.m[0][2] += (w * pY->m[0][2]) >> FX32_SHIFT;

                sum.N.m[1][0] += (w * pY->m[1][0]) >> FX32_SHIFT;
                sum.N.m[1][1] += (w * pY->m[1][1]) >> FX32_SHIFT;
                sum.N.m[1][2] += (w * pY->m[1][2]) >> FX32_SHIFT;

                sum.N.m[2][0] += (w * pY->m[2][0]) >> FX32_SHIFT;
                sum.N.m[2][1] += (w * pY->m[2][1]) >> FX32_SHIFT;
                sum.N.m[2][2] += (w * pY->m[2][2]) >> FX32_SHIFT;
            }

            if (!evpCached)
            {
                while (G3X_GetClipMtx(pX))
                    ;
                G3_MtxMode(GX_MTXMODE_POSITION_VECTOR);
                G3_MultMtx33(&evpMtx[idxJnt].invN);
            }

            w = *(p + 2) << 4;

            sum.M.m[0][0] += (w * pX->m[0][0]) >> FX32_SHIFT;
            sum.M.m[0][1] += (w * pX->m[0][1]) >> FX32_SHIFT;
            sum.M.m[0][2] += (w * pX->m[0][2]) >> FX32_SHIFT;

            sum.M.m[1][0] += (w * pX->m[1][0]) >> FX32_SHIFT;
            sum.M.m[1][1] += (w * pX->m[1][1]) >> FX32_SHIFT;
            sum.M.m[1][2] += (w * pX->m[1][2]) >> FX32_SHIFT;

            sum.M.m[2][0] += (w * pX->m[2][0]) >> FX32_SHIFT;
            sum.M.m[2][1] += (w * pX->m[2][1]) >> FX32_SHIFT;
            sum.M.m[2][2] += (w * pX->m[2][2]) >> FX32_SHIFT;

            sum.M.m[3][0] += (w * pX->m[3][0]) >> FX32_SHIFT;
            sum.M.m[3][1] += (w * pX->m[3][1]) >> FX32_SHIFT;
            sum.M.m[3][2] += (w * pX->m[3][2]) >> FX32_SHIFT;

            p += 3;
            pY = &NNS_G3dRSOnGlb.evpCache[idxJnt].N;

            if (!evpCached)
            {
                while (G3X_GetVectorMtx(pY))
                    ;
            }
        }
        sum.N.m[0][0] += (w * pY->m[0][0]) >> FX32_SHIFT;
        sum.N.m[0][1] += (w * pY->m[0][1]) >> FX32_SHIFT;
        sum.N.m[0][2] += (w * pY->m[0][2]) >> FX32_SHIFT;

        sum.N.m[1][0] += (w * pY->m[1][0]) >> FX32_SHIFT;
        sum.N.m[1][1] += (w * pY->m[1][1]) >> FX32_SHIFT;
        sum.N.m[1][2] += (w * pY->m[1][2]) >> FX32_SHIFT;

        sum.N.m[2][0] += (w * pY->m[2][0]) >> FX32_SHIFT;
        sum.N.m[2][1] += (w * pY->m[2][1]) >> FX32_SHIFT;
        sum.N.m[2][2] += (w * pY->m[2][2]) >> FX32_SHIFT;

        G3_LoadMtx43((const MtxFx43*)&sum.N); // This gets overwritten, so it's OK if the garbage data gets mixed up
        G3_MtxMode(GX_MTXMODE_POSITION);
        G3_LoadMtx43(&sum.M);
        G3_MtxMode(GX_MTXMODE_PROJECTION);
        G3_RestoreMtx(1);
        G3_MtxMode(GX_MTXMODE_POSITION_VECTOR);
    }
#else
    {
        u32 i;
        struct
        {
            MtxFx43 M;
            MtxFx33 N;
        } sum;
        MtxFx44 X;
        MtxFx33 Y;

        MI_CpuClearFast(&sum, sizeof(sum));
        NNS_G3dGeFlushBuffer();

        G3_MtxMode(GX_MTXMODE_PROJECTION);
        G3_StoreMtx(1);
        G3_Identity();
        G3_MtxMode(GX_MTXMODE_POSITION_VECTOR);

        for (i = 0; i < numMtx; ++i)
        {
            u32 idxJnt = *(p + 1);
            
            G3_RestoreMtx(*p);
            G3_MtxMode(GX_MTXMODE_POSITION);
            G3_MultMtx43(&evpMtx[idxJnt].invM);

            if (i != 0)
            {
                sum.N.m[0][0] += (w * Y.m[0][0]) >> FX32_SHIFT;
                sum.N.m[0][1] += (w * Y.m[0][1]) >> FX32_SHIFT;
                sum.N.m[0][2] += (w * Y.m[0][2]) >> FX32_SHIFT;

                sum.N.m[1][0] += (w * Y.m[1][0]) >> FX32_SHIFT;
                sum.N.m[1][1] += (w * Y.m[1][1]) >> FX32_SHIFT;
                sum.N.m[1][2] += (w * Y.m[1][2]) >> FX32_SHIFT;

                sum.N.m[2][0] += (w * Y.m[2][0]) >> FX32_SHIFT;
                sum.N.m[2][1] += (w * Y.m[2][1]) >> FX32_SHIFT;
                sum.N.m[2][2] += (w * Y.m[2][2]) >> FX32_SHIFT;
            }

            while (G3X_GetClipMtx(&X))
                ;
            G3_MtxMode(GX_MTXMODE_POSITION_VECTOR);
            G3_MultMtx33(&evpMtx[idxJnt].invN);

            w = *(p + 2) << 4;
            sum.M.m[0][0] += (w * X.m[0][0]) >> FX32_SHIFT;
            sum.M.m[0][1] += (w * X.m[0][1]) >> FX32_SHIFT;
            sum.M.m[0][2] += (w * X.m[0][2]) >> FX32_SHIFT;

            sum.M.m[1][0] += (w * X.m[1][0]) >> FX32_SHIFT;
            sum.M.m[1][1] += (w * X.m[1][1]) >> FX32_SHIFT;
            sum.M.m[1][2] += (w * X.m[1][2]) >> FX32_SHIFT;

            sum.M.m[2][0] += (w * X.m[2][0]) >> FX32_SHIFT;
            sum.M.m[2][1] += (w * X.m[2][1]) >> FX32_SHIFT;
            sum.M.m[2][2] += (w * X.m[2][2]) >> FX32_SHIFT;

            sum.M.m[3][0] += (w * X.m[3][0]) >> FX32_SHIFT;
            sum.M.m[3][1] += (w * X.m[3][1]) >> FX32_SHIFT;
            sum.M.m[3][2] += (w * X.m[3][2]) >> FX32_SHIFT;
            p += 3;

            while (G3X_GetVectorMtx(&Y))
                ;
        }
        sum.N.m[0][0] += (w * Y.m[0][0]) >> FX32_SHIFT;
        sum.N.m[0][1] += (w * Y.m[0][1]) >> FX32_SHIFT;
        sum.N.m[0][2] += (w * Y.m[0][2]) >> FX32_SHIFT;

        sum.N.m[1][0] += (w * Y.m[1][0]) >> FX32_SHIFT;
        sum.N.m[1][1] += (w * Y.m[1][1]) >> FX32_SHIFT;
        sum.N.m[1][2] += (w * Y.m[1][2]) >> FX32_SHIFT;

        sum.N.m[2][0] += (w * Y.m[2][0]) >> FX32_SHIFT;
        sum.N.m[2][1] += (w * Y.m[2][1]) >> FX32_SHIFT;
        sum.N.m[2][2] += (w * Y.m[2][2]) >> FX32_SHIFT;

        G3_LoadMtx43((const MtxFx43*)&sum.N); // This gets overwritten, so it's OK if the garbage data gets mixed up
        G3_MtxMode(GX_MTXMODE_POSITION);
        G3_LoadMtx43(&sum.M);
        G3_MtxMode(GX_MTXMODE_PROJECTION);
        G3_RestoreMtx(1);
        G3_MtxMode(GX_MTXMODE_POSITION_VECTOR);
    }
#endif
    G3_StoreMtx(*(rs->c + 1));
    rs->c += 3 + *(rs->c + 2) * 3;
}


/*---------------------------------------------------------------------------*
    NNSi_G3dFuncSbc_CALLDL

    mnemonic:   NNS_G3D_SBC_CALLDL
    operands:   rel_addr(1 word), size(1 word)
    callbacks:  A: before
                B: none
                C: after
    Explanation of operations:
    - Calls the TIMING_A callback
    -  perform the display list transmission
    - Call the TIMING_C callback
    - Add rs->c

    Remarks:
    This command may be needed when first setting the matrices with NODEDESC, and implementing a conversion method that renders a simple model at high speed by calling CALLDL.
    
    This is one method for user hacking.
 *---------------------------------------------------------------------------*/
void
NNSi_G3dFuncSbc_CALLDL(NNSG3dRS* rs, u32)
{
    /* TM: no flag checks and no callbacks */
    u32 rel_addr;
    u32 size;
    rel_addr = (u32)( (*(rs->c + 1) << 0 ) |
                      (*(rs->c + 2) << 8 ) |
                      (*(rs->c + 3) << 16) |
                      (*(rs->c + 4) << 24) );

    size = (u32)( (*(rs->c + 5) << 0 ) |
                  (*(rs->c + 6) << 8 ) |
                  (*(rs->c + 7) << 16) |
                  (*(rs->c + 8) << 24) );

    NNS_G3dGeSendDL(rs->c + rel_addr, size);

    rs->c += 1 + sizeof(u32) + sizeof(u32);
}


/*---------------------------------------------------------------------------*
    NNSi_G3dFuncSbc_POSSCALE([000], [001])

    mnemonic:   NNS_G3D_SBC_POSSCALE
    operands:   none
    callbacks:  A: none
                B: none
                C: none

    Explanation of operations:
    - multiply the current matrix by the scaling matrix
       [000] multiply by the scaling matrix that has posScale within the model data set as an element
       [001] multiply by the scaling matrix that has invPosScale within the model data set as an element
    - Add rs->c

    Remarks:
    When the pos_scale of the imd file is non-zero, this command is output.
    It must be placed immediately before the render.
    It does not place a callback, since there is no need for user attention.
 *---------------------------------------------------------------------------*/
void
NNSi_G3dFuncSbc_POSSCALE(NNSG3dRS* rs, u32 opt)
{
    VecFx32 s;

    /* TM: no flag checks */
    if (opt == NNS_G3D_SBCFLG_000)
    {
        s.x = s.y = s.z = rs->posScale;
    }
    else
    {
        // NNS_G3D_SBCFLG_001
        s.x = s.y = s.z = rs->invPosScale;
    }
    NNS_G3dGeBufferOP_N(G3OP_MTX_SCALE,
                        (u32*)&s.x,
                        G3OP_MTX_SCALE_NPARAMS);

    rs->c += 1;
}


/*---------------------------------------------------------------------------*
    NNSi_G3dFuncSbc_ENVMAP

    mnemonic:   NNS_G3D_SBC_ENVMAP
    operands:   idxMat, flags (reserved)
    callbacks:  A: Customization for Normal -> texture coordinate mapping matrix
                B: Customization for effect_mtx settings
                C: Customization for normal transformation

    Explanation of operations:
    nrm * (C: normal transformation matrix) * (B: effect matrix set in .imd) * (A: mapping matrix) * (texture matrix set in material) is the calculation performed.  
           
     This calculation can be customized by setting your own callbacks to generate values A, B and C.
     Under default conditions, mapping is performed in such a way that a single texture image is applied to both the foreground and background, respectively.
    
 *---------------------------------------------------------------------------*/
void
NNSi_G3dFuncSbc_ENVMAP(NNSG3dRS* rs, u32)
{
    NNS_G3D_NULL_ASSERT(rs);

    // If not VISIBLE the instruction will be skipped.
    // Even if the MatID status is the same, if the node is different you must recalculate.
    {   /* TM: no NNS_G3D_RSFLAG_OPT_SKIP_SBCDRAW and NNS_G3D_RSFLAG_NODE_VISIBLE tests */
        BOOL cbFlag;
        NNSG3dSbcCallBackTiming cbTiming;

        // If texture SRI animation is attached, because TEXGEN will become GX_TEXGEN_TEXCOORD, it will reset to GX_TEXGEN_NORMAL.
        // 
        // 
        if ((rs->pMatAnmResult->prmTexImage & REG_G3_TEXIMAGE_PARAM_TGEN_MASK) !=
                (GX_TEXGEN_NORMAL << REG_G3_TEXIMAGE_PARAM_TGEN_SHIFT))
        {
            /* TM: in DTCM */
#include <nitro/dtcm_begin.h>
            static u32 cmd[] =
            {
                G3OP_TEXIMAGE_PARAM,
                0
            };
#include <nitro/dtcm_end.h>
            rs->pMatAnmResult->prmTexImage &= ~REG_G3_TEXIMAGE_PARAM_TGEN_MASK;
            rs->pMatAnmResult->prmTexImage |= GX_TEXGEN_NORMAL << REG_G3_TEXIMAGE_PARAM_TGEN_SHIFT;

            cmd[1] = rs->pMatAnmResult->prmTexImage;
            NNS_G3dGeBufferData_N(&cmd[0], 2);
        }

        // Sets the texture matrix as the operation target.
        NNS_G3dGeMtxMode(GX_MTXMODE_TEXTURE);

        // Callback A
        // If NNS_G3D_RSFLAG_SKIP is set internally, it is possible to overwrite the qMtx setting.
        // 
        cbFlag = NNSi_G3dCallBackCheck_A(rs, NNS_G3D_SBC_ENVMAP, &cbTiming);
        if (!cbFlag)
        {
            // Processes that can be customized with callback A
            s32 width, height;
            width = (s32)rs->pMatAnmResult->origWidth;
            height =(s32)rs->pMatAnmResult->origHeight;

            // NOTICE:
            // S,T coordinates cannot be not divided by q after transformation, therefore it will not be possible to implement Paraboloid Mapping.
            {
                //     0.5   0   0   0
                // m =  0  -0.5  0   0
                //      0    0   1   0
                //     0.5  0.5  0   1

                // Map so that one texture each is mapped respectively to the front and back faces.
                NNS_G3dGeScale(width << (FX32_SHIFT + 3), -height << (FX32_SHIFT + 3), FX32_ONE << 4);
                NNS_G3dGeTexCoord(width << (FX32_SHIFT - 1), height << (FX32_SHIFT - 1));
            }
        }

        // Callback B
        // If NNS_G3D_RSFLAG_SKIP is set internally, it is possible to overwrite the effect_mtx setting.
        // 
        cbFlag = NNSi_G3dCallBackCheck_B(rs, NNS_G3D_SBC_ENVMAP, &cbTiming);
        if (!cbFlag)
        {
            u32 idxMat = *(rs->c + 1);
            const NNSG3dResMatData* mat =
                NNS_G3dGetMatDataByIdx(rs->pResMat, idxMat);

            // If effect_mtx exists in a NITRO intermediate file, multiply by effect_mtx
            // 
            if (mat->flag & NNS_G3D_MATFLAG_EFFECTMTX)
            {
                // If effect_mtx exists in a NITRO intermediate file
                const MtxFx44* effect_mtx;
                const u8* p = (const u8*)mat + sizeof(NNSG3dResMatData);

                if (!(mat->flag & NNS_G3D_MATFLAG_TEXMTX_SCALEONE))
                {
                    p += sizeof(fx32) + sizeof(fx32); // scaleS, scaleT
                }

                if (!(mat->flag & NNS_G3D_MATFLAG_TEXMTX_ROTZERO))
                {
                    p += sizeof(fx16) + sizeof(fx16); // rotSin, rotCos
                }

                if (!(mat->flag & NNS_G3D_MATFLAG_TEXMTX_TRANSZERO))
                {
                    p += sizeof(fx32) + sizeof(fx32); // transS, transT
                }

                effect_mtx = (const MtxFx44*)p;
                NNS_G3dGeMultMtx44(effect_mtx);
            }
        }

        // Callback C
        // If NNS_G3D_RSFLAG_SKIP is set internally, you can overwrite the input normal vector's transformation matrix.
        // 
        cbFlag = NNSi_G3dCallBackCheck_C(rs, NNS_G3D_SBC_ENVMAP, cbTiming);
        if (!cbFlag)
        {
            MtxFx33 n;
            NNS_G3dGeMtxMode(GX_MTXMODE_POSITION_VECTOR);
            NNS_G3dGetCurrentMtx(NULL, &n);
            NNS_G3dGeMtxMode(GX_MTXMODE_TEXTURE);

            //
            // Transforms the input normal to world coordinate system directions.
            // The normal vector that is input has the same direction as the geometry command (joint coordinate system).
            //
            if (NNS_G3dGlb.flag & NNS_G3D_GLB_FLAG_FLUSH_WVP)
            {
                // In the case of NNS_G3dGlbFlushWVP, joint coordinate system -> local coordinate system -> view coordinate system conversions are performed.
                // 
                // 
                NNS_G3dGeMultMtx33((const MtxFx33*)NNS_G3dGlbGetCameraMtx()); // World coordinate system -> view coordinate system
                NNS_G3dGeMultMtx33(NNS_G3dGlbGetBaseRot());                   // Local coordinate system -> world coordinate system
                NNS_G3dGeMultMtx33(&n);                                       // Joint coordinate system -> local coordinate system

            }
            else if (NNS_G3dGlb.flag & NNS_G3D_GLB_FLAG_FLUSH_VP)
            {
                // In the case of NNS_G3dGlbFlushVP, it will become the world coordinate system directional vector as-is.
                // 
                NNS_G3dGeMultMtx33((const MtxFx33*)NNS_G3dGlbGetCameraMtx()); // World coordinate system -> view coordinate system
                NNS_G3dGeMultMtx33(&n);                                       // Joint coordinate system -> world coordinate system
            }
            else
            {
                NNS_G3dGeMultMtx33(&n);                            // Joint coordinate system -> view coordinate system
            }
        }

        // Returns the operation target matrix to its origin.
        NNS_G3dGeMtxMode(GX_MTXMODE_POSITION_VECTOR);
    }
    rs->c += 3;
}


/*---------------------------------------------------------------------------*
    NNSi_G3dFuncSbc_PRJMAP

    mnemonic:   NNS_G3D_SBC_PRJMAP([000], [001], [010])
    operands:   idxMat
    callbacks:  A: Customization for vertex coordinate -> texture coordinate mapping matrix.
                B: Customization for effect_mtx settings
                C: Customization for vertex coordinate transformation.

    Explanation of operations:
    Since it must extract values from a calculated texture matrix and set them in TexCoord, it calculates using a position coordinate matrix from which it can extract.
    
    After that it extracts and sets to the texture matrix and TexCoord.
    The texture matrix that was set by the MAT command will be overwritten, and become invalid.
 *---------------------------------------------------------------------------*/
void
NNSi_G3dFuncSbc_PRJMAP(NNSG3dRS* rs, u32 )
{
    //
    // TexCoord must be set for part of the texture matrix. Therefore, extraction is done after NNS_G3D_MTXSTACK_SYS is used for calculation.
    // 
    //

    NNS_G3D_NULL_ASSERT(rs);

    // If not VISIBLE the instruction will be skipped.
    // Even if the MatID status is the same, if the node is different you must recalculate.
    {   /* TM: no NNS_G3D_RSFLAG_OPT_SKIP_SBCDRAW and NNS_G3D_RSFLAG_NODE_VISIBLE tests */
        BOOL cbFlag;
        NNSG3dSbcCallBackTiming cbTiming;

        // Extracts a current position coordinate matrix that will be used later.
        MtxFx43 m;
        NNS_G3dGetCurrentMtx(&m, NULL);
        NNS_G3dGeStoreMtx(NNS_G3D_MTXSTACK_SYS);

        // If texture SRI animation is attached, because TEXGEN will become GX_TEXGEN_TEXCOORD, it will be reset to GX_TEXGEN_VERTEX.
        // 
        // 
        if ((rs->pMatAnmResult->prmTexImage & REG_G3_TEXIMAGE_PARAM_TGEN_MASK) !=
                (GX_TEXGEN_VERTEX << REG_G3_TEXIMAGE_PARAM_TGEN_SHIFT))
        {
            static u32 cmd[] =
            {
                G3OP_TEXIMAGE_PARAM,
                0
            };
            rs->pMatAnmResult->prmTexImage &= ~REG_G3_TEXIMAGE_PARAM_TGEN_MASK;
            rs->pMatAnmResult->prmTexImage |= GX_TEXGEN_VERTEX << REG_G3_TEXIMAGE_PARAM_TGEN_SHIFT;

            cmd[1] = rs->pMatAnmResult->prmTexImage;
            NNS_G3dGeBufferData_N(&cmd[0], 2);
        }

        // Callback A
        // If NNS_G3D_RSFLAG_SKIP is set internally, it is possible to overwrite the qMtx setting.
        // 
        cbFlag = NNSi_G3dCallBackCheck_A(rs, NNS_G3D_SBC_PRJMAP, &cbTiming);
        if (!cbFlag)
        {
            // Processes that can be customized with callback A
            s32 width, height;
            width = (s32)rs->pMatAnmResult->origWidth;
            height = (s32)rs->pMatAnmResult->origHeight;

            {
                static MtxFx44 mtx = {
                    0, 0, 0, 0,
                    0, 0, 0, 0,
                    0, 0, FX32_ONE << 4, 0,
                    0, 0, 0, FX32_ONE << 4
                };

                mtx._00 = width << (FX32_SHIFT + 3);
                mtx._11 = -height << (FX32_SHIFT + 3);
                mtx._30 = width << (FX32_SHIFT + 3);
                mtx._31 = height << (FX32_SHIFT + 3);

                //        0.5   0   0   0
                // mtx =   0  -0.5  0   0
                //         0    0   1   0
                //        0.5  0.5  0   1
                NNS_G3dGeLoadMtx44(&mtx);
            }
        }

        // Callback B
        // If NNS_G3D_RSFLAG_SKIP is set internally, it is possible to overwrite the effect_mtx setting.
        // 
        cbFlag = NNSi_G3dCallBackCheck_B(rs, NNS_G3D_SBC_PRJMAP, &cbTiming);
        if (!cbFlag)
        {
            u32 idxMat = *(rs->c + 1);
            const NNSG3dResMatData* mat =
                NNS_G3dGetMatDataByIdx(rs->pResMat, idxMat);

            // If effect_mtx exists in a NITRO intermediate file, multiply by effect_mtx
            // 
            if (mat->flag & NNS_G3D_MATFLAG_EFFECTMTX)
            {
                // If effect_mtx exists in a NITRO intermediate file
                const MtxFx44* effect_mtx;
                const u8* p = (const u8*)mat + sizeof(NNSG3dResMatData);

                if (!(mat->flag & NNS_G3D_MATFLAG_TEXMTX_SCALEONE))
                {
                    p += sizeof(fx32) + sizeof(fx32); // scaleS, scaleT
                }

                if (!(mat->flag & NNS_G3D_MATFLAG_TEXMTX_ROTZERO))
                {
                    p += sizeof(fx16) + sizeof(fx16); // rotSin, rotCos
                }

                if (!(mat->flag & NNS_G3D_MATFLAG_TEXMTX_TRANSZERO))
                {
                    p += sizeof(fx32) + sizeof(fx32); // transS, transT
                }

                effect_mtx = (const MtxFx44*)p;
                NNS_G3dGeMultMtx44(effect_mtx);
            }
        }

        // Callback C
        // If NNS_G3D_RSFLAG_SKIP is set internally, you can overwrite the input normal vector's transformation matrix.
        // 
        cbFlag = NNSi_G3dCallBackCheck_C(rs, NNS_G3D_SBC_PRJMAP, cbTiming);
        if (!cbFlag)
        {
            MtxFx44 tex_mtx;

            //
            // Transforms the input coordinates to world coordinate system coordinates.
            // The normal vector that is input has the same direction as the geometry command (joint coordinate system).
            //
            if (NNS_G3dGlb.flag & NNS_G3D_GLB_FLAG_FLUSH_WVP)
            {
                // In the case of NNS_G3dGlbFlushWVP, joint coordinate system -> local coordinate system -> world coordinate system conversions are performed.
                // 
                // 
                NNS_G3dGeTranslateVec(NNS_G3dGlbGetBaseTrans());
                NNS_G3dGeMultMtx33(NNS_G3dGlbGetBaseRot());  // Local coordinate system -> world coordinate system
                NNS_G3dGeMultMtx43(&m);                      // Joint coordinate system -> local coordinate system

            }
            else if (NNS_G3dGlb.flag & NNS_G3D_GLB_FLAG_FLUSH_VP)
            {
                // In the case of NNS_G3dGlbFlushVP, it will become the world coordinate system directional vector as-is.
                // 
                NNS_G3dGeMultMtx43(&m);                      // Joint coordinate system -> world coordinate system
            }
            else
            {
                // In the case of NNS_G3dGlbFlushP, joint coordinate system -> camera coordinate system -> world coordinate system conversions are performed.
                // 
                // 
                NNS_G3dGeMultMtx43(NNS_G3dGlbGetInvV()); // Camera coordinate system -> world coordinate system
                NNS_G3dGeMultMtx43(&m);                            // Joint coordinate system -> camera coordinate system
            }

            //
            // Reads back the calculated texture matrix from the position coordinate matrix stack.
            //
            {
                NNS_G3dGeFlushBuffer();

                G3_MtxMode(GX_MTXMODE_PROJECTION);
                G3_PushMtx();
                G3_Identity();

                while(G3X_GetClipMtx(&tex_mtx))
                    ;

                G3_PopMtx(1);
                G3_MtxMode(GX_MTXMODE_TEXTURE);
            }

            NNS_G3dGeLoadMtx44(&tex_mtx);
            NNS_G3dGeTexCoord(tex_mtx._30 >> 4, tex_mtx._31 >> 4);
        }

        // Returns the operation target matrix to its origin.
        NNS_G3dGeMtxMode(GX_MTXMODE_POSITION_VECTOR);
        NNS_G3dGeRestoreMtx(NNS_G3D_MTXSTACK_SYS);
    }
    rs->c += 3;
}




////////////////////////////////////////////////////////////////////////////////
//
// Global Variables
//

/* TM: NNS_G3dRS and NNS_G3dRSOnGlb are sbc.c's */

/*---------------------------------------------------------------------------*
    NNS_G3dFuncSbcTable

    The SBC code handler is registered.
    This is not a const because the user can re-write it.
 *---------------------------------------------------------------------------*/
#include <nitro/dtcm_begin.h>
NNSG3dFuncSbc NNS_G3dFuncSbcTable[NNS_G3D_SBC_COMMAND_NUM] =
{
    &NNSi_G3dFuncSbc_NOP,
    &NNSi_G3dFuncSbc_RET,
    &NNSi_G3dFuncSbc_NODE,
    &NNSi_G3dFuncSbc_MTX,
    &NNSi_G3dFuncSbc_MAT,
    &NNSi_G3dFuncSbc_SHP,
    &NNSi_G3dFuncSbc_NODEDESC,
    &NNSi_G3dFuncSbc_BB,

    &NNSi_G3dFuncSbc_BBY,
    &NNSi_G3dFuncSbc_NODEMIX,
    &NNSi_G3dFuncSbc_CALLDL,
    &NNSi_G3dFuncSbc_POSSCALE,
    &NNSi_G3dFuncSbc_ENVMAP,
    &NNSi_G3dFuncSbc_PRJMAP
};
#include <nitro/dtcm_end.h>
