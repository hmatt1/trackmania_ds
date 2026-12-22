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

// TriggerMarker (overlay 2's, src/overlay2/ov002_trigger_marker.h; this file had its own partial copy) and the class:
// src/collision/challenge_finish_box_part.h.
#include "challenge_finish_box_part.h"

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
