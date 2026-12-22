// CameraTriggerPart (src/collision/camera_trigger_part.cpp): a part of gaTrigger (at 0xf4, src/collision/camera_trigger_handler.cpp) that keeps the trigger's
// base (trigger), a camera name (cameraName), a mode (mode: 0 with a name, 1..7, 8 with the two numbers in
// newFov/lerpDuration). Its other functions are empty; gaTrigger's slots call them with what they were given.
#ifndef UNK_020A6B1C_H
#define UNK_020A6B1C_H

#include <nitro.h>

#include "name_table.h"
#include "trigger.h"

// EVIDENCE: what a camera trigger holds: CameraTriggerHandler (the handler of "CameraTrigger", "CarCamTrigger" and
//   "CameraFovTrigger", src/overlay2/ov002_track_object_handlers_data.cpp:409-411) fills it from the trigger's Lua table: "CameraName"
//   (setCameraName), "CamMode" (setMode), "NewFOV" and "LERPDuration" (setFovLerp). Only gaTrigger has one.
//   Was Unk_020a6b1c.
struct CameraTriggerPart {
    Trigger* trigger;  // EVIDENCE: the gaTrigger it is part of (the constructor's base). Was unk_00.
    NameId<CameraNames> cameraName;  // EVIDENCE: "CameraName" (setCameraName). Was unk_04.
    s32 mode;  // EVIDENCE: 0 for "CameraName", 1..7 for "CamMode", 8 for "NewFOV". Was unk_08.
    fx32 newFov;  // EVIDENCE: "NewFOV" (65.0 by default). Was unk_0C.
    fx32 lerpDuration;  // EVIDENCE: "LERPDuration" (1.0 by default). Was unk_10.

    CameraTriggerPart(Trigger* base, const char* name, const MtxFx43* matrix);
    // EVIDENCE: called from the trigger's slot of the same name with what it was given (setMatrix, setPosition, reset
    //   with the saved matrix, update). Were func_020a6acc, func_020a6ad0, func_020a6ad4, func_020a6ad8 (all empty).
    void setMatrix(const MtxFx43* matrix);
    void setPosition(const VecFx32* position);
    void reset(const MtxFx43* matrix);
    void update();
    // EVIDENCE: gaTrigger::testPoint calls onEnter when point i comes inside the trigger's plane square, onStay while it
    //   stays inside, onLeave when it leaves (its bit in insideMask). All three are empty. Were func_020a6adc,
    //   func_020a6ae0, func_020a6ae4.
    void onLeave(int playerIndex);
    void onStay(int playerIndex);
    void onEnter(int playerIndex);
    // EVIDENCE: sets mode; CameraTriggerHandler passes the "CamMode" value's number. Was func_020a6ae8.
    void setMode(s32 kind);
    // EVIDENCE: mode 8 and the two numbers; CameraTriggerHandler passes "NewFOV" and "LERPDuration". Was func_020a6af0.
    void setFovLerp(fx32 newFov_, fx32 lerpDuration_);
    // EVIDENCE: mode 0 and the name; CameraTriggerHandler passes "CameraName". Was func_020a6b04.
    void setCameraName(const NameId<CameraNames>& id);
};

#endif
