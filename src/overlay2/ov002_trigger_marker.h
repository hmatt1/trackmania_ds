// TriggerMarker: the base of the box trigger's marker (src/overlay2/ov002_trigger_marker.cpp has its functions and says
// what it is; src/collision/challenge_finish_box_part.h derives ChallengeFinishBoxPart from it).
#ifndef OV002_TRIGGER_MARKER_H
#define OV002_TRIGGER_MARKER_H

#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "ref_counted.h"

struct Visual3d;
struct Trigger;
struct GraphicsNames;
template <class T>
struct NameId;

// EVIDENCE: a trigger's visible marker: ChallengeFinishBoxPart makes it with the model "Misc/Marker/Marker"; it
//   puts the model in the first layer at the trigger's matrix and shows it while the trigger's markerVisible is set
//   (updateVisible). Was Unk_ov002_0210f624.
// EVIDENCE: place: copies the matrix to the model with its rows normalised (was func_0210f128); updateVisible: the
//   model's visibility from trigger->markerVisible (was func_0210f228); triggerMarkerSetMatrix/SetPosition: the
//   model's matrix/position, from ChallengeFinishBoxTrigger's setMatrix/setPosition (were func_ov002_0210f0e8,
//   func_ov002_0210f104).
struct TriggerMarker {
    RefPtr<Visual3d> model;  // EVIDENCE: the Visual3d the constructor makes for the id and puts in the first layer; place and the setters move it, updateVisible shows it. Was unk_04.
    Trigger* trigger;  // EVIDENCE: the constructor's trigger; updateVisible shows the model as its markerVisible says. Was unk_08.

    // NOTE: triggerName is the box trigger's name (unused here); placeMatrix the matrix place() puts the model at.
    //   Both were int (the symbol _ZN13TriggerMarkerC2EP7Triggerii6NameIdI13GraphicsNamesE).
    TriggerMarker(Trigger* trigger_, const char* triggerName, const MtxFx43* placeMatrix, NameId<GraphicsNames> id);
    virtual ~TriggerMarker();
    void place(const MtxFx43* matrix);
    u8 updateVisible();
};

extern "C" {
void triggerMarkerSetMatrix(TriggerMarker* self, const MtxFx43* matrix);
void triggerMarkerSetPosition(TriggerMarker* self, const VecFx32* pos);
}

#endif
