// 0x020a7228..0x020a7318 (.text), 0x020e2040..0x020e2064 (.data): one translation unit, ARM.
//
// ChallengeFinishBoxPart: a class derived from overlay 2's TriggerMarker (constructor 0x0210f624, destructor 0x0210f244),
// made from overlay 2. Its constructor hands the base the id of "Misc/Marker/Marker" and keeps the first argument,
// an Trigger (src/collision/trigger.h), at 0xc, whose flag it sets through setMarkerVisible. The
// functions come in the reverse of their order here. Names still in placeholder form (an address, a vtable slot or an
// offset) say nothing about what a thing is for.
#include <nitro/types.h>

#include "name_table.h"
#include "trigger.h"

// Only what this file uses; the class is overlay 2's.
struct TriggerMarker {
    u8 unk_04[8];

    TriggerMarker(Trigger* trigger_, const char* triggerName, const MtxFx43* placeMatrix, NameId<GraphicsNames> id);
    virtual ~TriggerMarker();
    void place(const MtxFx43* matrix);
    void updateVisible();
};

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

#include <nitro/code32.h>

ChallengeFinishBoxPart::ChallengeFinishBoxPart(Trigger* boxTrigger_, const char* triggerName, const MtxFx43* placeMatrix)
    : TriggerMarker(boxTrigger_, triggerName, placeMatrix, NameId<GraphicsNames>("Misc/Marker/Marker")) {
    boxTrigger = boxTrigger_;
    boxTrigger->setMarkerVisible(1);
}

ChallengeFinishBoxPart::~ChallengeFinishBoxPart() {}

void ChallengeFinishBoxPart::onEnter(int playerIndex) {}

void ChallengeFinishBoxPart::onStay(int playerIndex) {}

void ChallengeFinishBoxPart::onLeave(int playerIndex) {}

void ChallengeFinishBoxPart::reset(const MtxFx43* matrix) {
    place(matrix);
    boxTrigger->setMarkerVisible(1);
}

void ChallengeFinishBoxPart::update() {
    updateVisible();
}
