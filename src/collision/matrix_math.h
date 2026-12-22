// The matrix helpers of src/collision/matrix_math.cpp (C linkage), with the SDK's types their callers use.
// NOTE: the owner defines them on its own layout twins (RowMtx43 for MtxFx43, FxVec3 for VecFx32) and does not include
//   this file; the parameters here are the callers'.
#ifndef MATRIX_MATH_H
#define MATRIX_MATH_H

#include <nitro/types.h>
#include <nitro/fx/fx.h>

extern "C" {
// dst: a basis whose rows follow dir and up, at pos
void mtxBasisFromDirection(MtxFx43* dst, const VecFx32* pos, const VecFx32* dir, const VecFx32* up);
BOOL mtxInvert43(MtxFx43* m);
void mtxInterpolate43(MtxFx43* dst, const MtxFx43* a, const MtxFx43* b, fx32 t);
// dst: a camera matrix at pos looking at target
void mtxLookAt(MtxFx43* dst, const VecFx32* pos, const VecFx32* target, const VecFx32* up);
}

#endif
