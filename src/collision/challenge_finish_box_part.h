// ChallengeFinishBoxPart: the box trigger's part, a TriggerMarker (src/collision/challenge_finish_box_part.cpp has its
// functions; overlay 2's ChallengeFinishBoxTrigger, src/overlay2/ov002_track_object_setup.cpp, holds one).
#ifndef CHALLENGE_FINISH_BOX_PART_H
#define CHALLENGE_FINISH_BOX_PART_H

#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "ov002_trigger_marker.h"

struct Trigger;

// EVIDENCE: the part (at 0xf0) of ChallengeFinishBoxTrigger (src/overlay2/ov002_track_object_setup.cpp), as CheckpointTriggerPart
//   is CheckpointTrigger's: a TriggerMarker with the model "Misc/Marker/Marker"; the trigger's testPoint calls
//   onEnter/onStay/onLeave (empty), its reset calls reset (place the marker again, setMarkerVisible(1)), its update
//   update (TriggerMarker::updateVisible). Was Unk_020a72a4; its functions were func_020a7258, func_020a7254,
//   func_020a7250, func_020a7234, func_020a7228.
struct ChallengeFinishBoxPart : TriggerMarker {
    Trigger* boxTrigger;  // EVIDENCE: the constructor's trigger (the box trigger, as the base's trigger), whose setMarkerVisible(1) the constructor and reset call. Was unk_0C.

    // NOTE: the box trigger's name and matrix (overlay 2's ChallengeFinishBoxTrigger passes them); were int.
    ChallengeFinishBoxPart(Trigger* boxTrigger_, const char* triggerName, const MtxFx43* placeMatrix);
    virtual ~ChallengeFinishBoxPart();
    void update();
    // REVISIT: the parameters are read from overlay 2's box trigger, which passes its matrix and the index of the
    // point; these functions do not use them.
    void reset(const MtxFx43* matrix);
    void onLeave(int playerIndex);
    void onStay(int playerIndex);
    void onEnter(int playerIndex);
};

#endif
