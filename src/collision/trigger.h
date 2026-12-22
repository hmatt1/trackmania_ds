// Trigger (vtable 0x020e1f48, src/collision/trigger.cpp): a base class with a name and two matrices, the one in use
// (matrix) and a copy to go back to (savedMatrix), and flag bits at 0x7e. Seven of its twelve slots are pure; the class at
// vtable 0x020e1fac (src/collision/camera_trigger_handler.cpp) implements them.
#ifndef UNK_020A6154_H
#define UNK_020A6154_H

#include <nitro.h>
#include <string>

// EVIDENCE: the base of every track trigger: gaTrigger (camera triggers, pool "gaTrigger"), CheckpointTrigger
//   ("cp%d"), FinishLineTrigger ("finish"), ChallengeFinishLine/BoxTrigger; all are handed to triggerList
//   (src/overlay2/ov002_trigger_list.cpp), which tests the local player's car against each one every frame (testPoint) and
//   finds them by name. Was Unk_020a6154.
struct Trigger {
    std::string name;  // EVIDENCE: the constructor's name ("cp%d", "finish", ...); triggerListFind compares it. Was unk_04.
    MtxFx43 matrix;  // EVIDENCE: the matrix in use: setMatrix copies into it, setPosition writes its position row; drawDebug is passed it. Was unk_10.
    MtxFx43 savedMatrix;  // EVIDENCE: the constructor's copy that reset puts back into matrix; TriggerList::moveGroup moves it. Was unk_40.
    s32 playerMask;  // EVIDENCE: triggerListUpdate tests only the players whose bit is set (-1 from the constructor). Was unk_70.
    u16 unk_74;
    s32 insideMask;  // EVIDENCE: testPoint sets bit i when point i comes inside, clears it when it leaves. Was unk_78.
    // EVIDENCE: the trigger table's "CullIndex" (setCullIndex, src/overlay2/ov002_track_object_setup.cpp); 0xffff (none) from the
    //   constructor. Nothing in the sessions' tracks set it. Was unk_7C.
    u16 cullIndex;
    u8 enabled : 1;  // EVIDENCE: testPoint does nothing (clears insideMask) unless set; reset sets it. Was unk_7E_0.
    u8 unk_7E_1 : 1;
    u8 markerVisible : 1;  // EVIDENCE: TriggerMarker::updateVisible shows its model as this says; ChallengeFinishBoxPart sets it (setMarkerVisible); reset clears it. Was unk_7E_2.
    // EVIDENCE: set only by CameraTriggerPart's constructor (setCameraTrigger(1)); triggerListUpdate skips these
    //   triggers unless TriggerList::testCameraTriggers. Was unk_7E_3.
    u8 cameraTrigger : 1;
    u8 unk_7E_4 : 1;

    Trigger(const char* name_, const MtxFx43* matrix_);
    virtual ~Trigger();
    // EVIDENCE: writes v into the matrix's position row (matrix.m[3]); the derived classes pass it on to their plane
    //   and part. Was vf2.
    virtual void setPosition(const VecFx32* position);
    // EVIDENCE: copies m into the matrix in use (matrix). Was vf3.
    virtual void setMatrix(const MtxFx43* matrix_);
    // REVISIT: the parameter is read from the box trigger's (overlay 2), which passes it on to a scale.
    virtual void vf4(fx32 scale) = 0;
    // EVIDENCE: triggerListResetPoint calls it for every trigger with a player's index and position when the player
    //   is loaded, placed at the start or reset (Player::load/placeAtStart/reset); the derived classes give the point
    //   to their plane and clear the player's bit in insideMask. Was vf5.
    virtual void resetPoint(int playerIndex, const VecFx32* point) = 0;
    // EVIDENCE: triggerListUpdate calls it every frame with the local player's index and car position; the derived
    //   classes test the point against their plane and call their part's onEnter/onStay/onLeave. Was vf6.
    virtual void testPoint(int playerIndex, const VecFx32* point) = 0;
    // EVIDENCE: triggerListUpdate calls it every frame for every trigger, after testPoint, with the position of the
    //   local player's car (playerManagerGetLocalPlayer's matrix row 3) in r1. Was vf7.
    // NOTE: no override in the ROM reads localPlayerPos (each passes the call on to its part).
    virtual void update(const VecFx32* localPlayerPos) = 0;
    // EVIDENCE: puts back the saved matrix (savedMatrix) and the flags (enabled = 1); triggerListReset (race restart) calls
    //   it for every trigger. Was vf8.
    virtual void reset();
    // EVIDENCE: the derived classes draw their plane (TriggerPlane::drawDebug, through DebugDraw); triggerListUpdate calls it
    //   only when its debug flag (unk_54) and isDebugDrawn are set. Was vf9.
    virtual void drawDebug(const MtxFx43* matrix_) = 0;
    // EVIDENCE: get/set a per-class static byte whose only reader is triggerListUpdate's drawDebug test;
    //   raceTrackMakeCheckpoints/MakeFinishLine set it to 1. Were vf10, vf11.
    virtual u8 isDebugDrawn() = 0;
    virtual void setDebugDrawn(u8 drawn) = 0;

    // EVIDENCE: sets cullIndex; the challenge handlers pass the table's "CullIndex" (src/overlay2/ov002_track_object_setup.cpp).
    //   Was func_020a60a0.
    void setCullIndex(u16 cullIndex_);
    // EVIDENCE: sets markerVisible; ChallengeFinishBoxPart calls it with 1 on construction and reset. Was
    //   func_020a60ec.
    void setMarkerVisible(u8 markerVisible_);
    // EVIDENCE: sets cameraTrigger; its only caller is CameraTriggerPart's constructor, with 1 (src/collision/camera_trigger_part.cpp).
    //   Was func_020a6104.
    void setCameraTrigger(u8 cameraTrigger_);
};

// ARM code in the ROM (copies in src/collision/trigger.cpp, inlined in src/collision/camera_trigger_handler.cpp).
#include <nitro/code32.h>
inline Trigger::~Trigger() {}
#include <nitro/codereset.h>

#endif
