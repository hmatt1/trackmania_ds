// TriggerPlane (src/collision/trigger_plane.cpp, which describes it): a plane through a matrix's position and the sides of it
// eight points were last on. gaTrigger (src/collision/camera_trigger_handler.cpp) holds one at 0x80.
#ifndef UNK_020A6A88_H
#define UNK_020A6A88_H

#include <nitro.h>

// EVIDENCE: the plane every plane trigger holds (gaTrigger, CheckpointTrigger, FinishLineTrigger,
//   ChallengeFinishLineTrigger at 0x80): their testPoint asks crossedInside whether the point went through it, their
//   drawDebug draws it. Was Unk_020a6a88.
struct TriggerPlane {
    fx32 radius;  // EVIDENCE: half the first two rows' length: crossedInside's distance limit. Was unk_04.
    VecFx32 center;  // EVIDENCE: the matrix's position row (setCenter). Was unk_08.
    VecFx32 normal;  // EVIDENCE: the third row normalised. Was unk_14.
    fx32 distance;  // EVIDENCE: minus normal . center (the plane's equation). Was unk_20.
    MtxFx43 inverse;  // EVIDENCE: the matrix inverted (mtxInvert43), to take points into the square's space. Was unk_24.
    fx32 sides[8];  // EVIDENCE: which side of the plane each point index was last on (-0xfff, 0, FX32_ONE). Was unk_54.

    TriggerPlane(const MtxFx43* matrix);
    // EVIDENCE: hands a square through m and a sphere to debugDraw; the triggers' drawDebug calls it. Was vf0.
    virtual void drawDebug(const MtxFx43* matrix);
    // EVIDENCE: computes center, normal, distance, radius and inverse from the matrix; the constructor and the
    //   triggers' reset (with the saved matrix) call it. Was func_020a674c.
    void setFromMatrix(const MtxFx43* matrix);
    // EVIDENCE: sets center; the triggers' setPosition calls it. Was func_020a68b4.
    void setCenter(const VecFx32* center_);
    void func_020a68d0();
    // REVISIT: gaTrigger passes a pointer to a 0 byte as a third argument that nothing here reads.
    // EVIDENCE: records the side player playerIndex's point is on; TRUE when it changed side within radius of center and inside the
    //   square (|x|, |y| < 0.55 through inverse); the triggers' testPoint calls it. Was func_020a68d4.
    BOOL crossedInside(const VecFx32* point, int playerIndex, u8* unused);
    // EVIDENCE: records the side player playerIndex's point is on (no test); the triggers' resetPoint calls it. Was func_020a6a18.
    void recordSide(int playerIndex, const VecFx32* point);
};

#endif
