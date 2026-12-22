// 0x020aac48..0x020aacb0 (.text): one translation unit, ARM, no data.
//
// CheckpointTriggerPart: a part (at 0xf4) of a class of overlay 2 derived from Trigger (constructed at ov002 0x02113b40,
// next to an TriggerPlane at 0x80), the twin of gaTrigger's CameraTriggerPart (src/collision/camera_trigger_part.cpp): its functions are
// called once each from that class's slots with what they were given (ov002 0x021167a4..0x02116940), so they are
// another file's. It keeps a piece index (pieceIndex, -1 for none) and a flag (armed) and, when the flag is set,
// onEnter hands the index to overlay 2's raceTrack. The functions come in the reverse of their order
// here.
#include <nitro.h>

// ---- what the unit uses from elsewhere (dsd's names) ----

struct Trigger;
// REVISIT: overlay 2's object (src/race/race_state.cpp declares more of it); only the name is needed here.
struct RaceTrack;
extern "C" RaceTrack* raceTrack;
// REVISIT: overlay 2's function, declared as src/race/race_state.cpp has it.
extern "C" void raceTrackOnCheckpoint(RaceTrack* self, s32 pieceIndex);

// ---- the unit ----

// EVIDENCE: the part of overlay 2's checkpoint triggers (CheckpointTrigger, made by raceTrackMakeCheckpoints with
//   the names "cp%d", src/overlay2/ov002_track_editor.cpp): when a car point enters the trigger it reports the checkpoint
//   piece to raceTrackOnCheckpoint (0x02115b54). Was Unk_020aac9c.
struct CheckpointTriggerPart {
    s32 pieceIndex;  // EVIDENCE: raceTrackMakeCheckpoints stores the checkpoint piece's index (-1 until then); onEnter passes it to raceTrackOnCheckpoint. Was unk_00.
    u8 armed;  // EVIDENCE: onEnter reports only while it is set and clears it; the trigger's reset (CheckpointTriggerPart::reset, was func_020aac50) sets it. Was unk_04.

    // REVISIT: the parameters are what the caller passes (as for CameraTriggerPart); none is used.
    CheckpointTriggerPart(Trigger* base, const char* name, const MtxFx43* matrix);
    // EVIDENCE: called from the trigger's slot of the same name with what it was given (setMatrix, setPosition, reset
    //   with the saved matrix, update). Were func_020aac48, func_020aac4c, func_020aac50, func_020aac5c.
    void setMatrix(const MtxFx43* matrix);
    void setPosition(const VecFx32* position);
    void reset(const MtxFx43* matrix);
    void update();
    // EVIDENCE: the checkpoint trigger's testPoint calls onEnter when point i comes inside its plane square, onStay while
    //   it stays inside, onLeave when it leaves, as gaTrigger's CameraTriggerPart. Were func_020aac68, func_020aac64,
    //   func_020aac60.
    void onLeave(int playerIndex);
    void onStay(int playerIndex);
    void onEnter(int playerIndex);
};

#include <nitro/code32.h>

CheckpointTriggerPart::CheckpointTriggerPart(Trigger* base, const char* name, const MtxFx43* matrix) {
    pieceIndex = -1;
    armed = 1;
}

void CheckpointTriggerPart::onEnter(int playerIndex) {
    if (armed) {
        raceTrackOnCheckpoint(raceTrack, pieceIndex);
    }
    armed = 0;
}

void CheckpointTriggerPart::onStay(int playerIndex) {}

void CheckpointTriggerPart::onLeave(int playerIndex) {}

void CheckpointTriggerPart::update() {}

void CheckpointTriggerPart::reset(const MtxFx43* matrix) {
    armed = 1;
}

void CheckpointTriggerPart::setPosition(const VecFx32* position) {}

void CheckpointTriggerPart::setMatrix(const MtxFx43* matrix) {}

#include <nitro/codereset.h>
