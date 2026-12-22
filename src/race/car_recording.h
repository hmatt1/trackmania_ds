// CarRecording (0xbc bytes, counted): a recording of a car's matrix, frame by frame, as packed differences. In mode
// 0 (mode) stepFrame writes the local player's matrix to the buffer, in mode 1 it reads the next frame back
// into packedMatrix and makes matrix from it. RecordingManager (src/race/recording_manager.cpp) makes and keeps them;
// src/race/car_recording.cpp has the functions.
#ifndef UNK_0209F3D8_H
#define UNK_0209F3D8_H

#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include <vector>

#include "ref_counted.h"

// EVIDENCE: records the current player's car frame by frame (writeFrame: the matrix of getPlayerCarMatrix, packed as
//   differences) and plays it back (readFrame); the ghost player loads one from "ghosts/%s/%s/%d/%s.bin" (loadFile)
//   and drives its car from matrix; the hot seat race keeps one per player as their ghost. Was Unk_0209f3d8.
// EVIDENCE (methods): rewind: back to the first frame (clears the state, keeps the data's size). resume / pause:
//   set / clear running, which stepFrame needs. begin(mode, buf, size): sets the mode (0 write, 1 read), the buffer and
//   (to write) the checkpoint table's size from the race. stepFrame: one frame: writeFrame in mode 0, readFrame
//   otherwise. loadFile: reads the file (a word 4, finishTime, the data's size, the table, the data).
//   setCheckpointTime(checkpoint, lap, time) / getCheckpointTime(checkpoint, lap): word lap * checkpointCount +
//   checkpoint of checkpointTimes (the finish line counts in the lap before); localPlayerPassCheckpoint stores the race
//   clock there. (Each method's old name is on its declaration below.)
//   Its partial views, replaced by it (V3): Was Unk_027e0bb4_D4.
struct CarRecording : RefCounted {
    u32 frame;  // EVIDENCE: frames done, stepFrame counts it. Was unk_08.
    u32 unk_0C;  // NOTE: cleared with frame (constructor, rewind, begin: unk_0C = 0; frame = unk_0C); nothing reads it
    s32 mode;  // EVIDENCE: 0: write, 1: read (begin's argument, stepFrame's test). Was unk_10.
    u8 running;  // EVIDENCE: stepFrame does nothing unless it is set (resume / pause). Was unk_14.
    u8 unk_15;
    u8 atEnd;   // EVIDENCE: set when readFrame reaches dataSize. Was unk_16.
    u8 fromFile;   // EVIDENCE: set by loadFile; rewind and resume keep the file's size and finishTime then. Was unk_17.
    u32 unk_18;
    MtxFx43 packedMatrix;  // EVIDENCE: the matrix as packed so far (the differences are added to it). Was unk_1C.
    MtxFx43 matrix;  // EVIDENCE: packedMatrix with its rows made orthonormal; the ghost puts its car there. Was unk_4C.
    s32 steering;  // EVIDENCE: writing: the car's steering (PlayerCar::steering) >> 6, the byte last recorded (flag 0x40); reading: that byte << 6 sign-extended (full car scale); the ghost turns its front wheels by half of it (MTX_RotY43). Was unk_7C, then steerAngle.
    // EVIDENCE: writing: the car's bodyRoll >> 3, clamped to +-0x7f, the byte last recorded (writeFrame, flag 4); reading:
    //   readFrame stores it back << 3 sign-extended (full car scale) and the
    //   ghost writes it to its car's bodyRoll. Workbench sessions 20261217-141502/-142025: readFrame on the three ghosts'
    //   recordings, writeFrame on the player's, every frame; rewind clears it (restart f12896). Was unk_80.
    s32 bodyRoll;
    fx32 wheelAngle;  // EVIDENCE: goes down 0x800 (wrapping at 2 pi) each frame the car moved; the ghost turns its wheels by it (MTX_RotX43), as PlayerCar::wheelAngle. Was unk_84, then wheelRoll.
    u32 packedWheelCompressions;  // EVIDENCE: the four wheels packed a byte each (wheel i in bits i*8..i*8+7: the car's wheelCompression[i] >> 1, max 0xff; flag 0x80); the ghost raises each wheel by twice its byte. Was unk_88, then wheelHeights, then wheelCompression.
    u8 bufferNotOwned;   // EVIDENCE: the buffer is not this object's (the destructor does not delete it). Was unk_8C.
    u8* buffer;  // EVIDENCE: the frames (writeFrame / readFrame). Was unk_90.
    u32 position;  // EVIDENCE: the position in buffer. Was unk_94.
    u32 dataSize;  // EVIDENCE: the size of what was written or read from the file; readFrame stops there. Was unk_98.
    u32 checkpointCount;  // EVIDENCE: begin: raceTrack->checkpointCount (the checkpoints "cp%d" RaceState counts, finish line included). Was unk_9C, then numCheckpoints.
    u32 lapCount;  // EVIDENCE: begin: raceTrack->lapCount (RaceState's laps to drive). Was unk_A0, then numLaps.
    std::vector<u32> checkpointTimes;  // EVIDENCE: checkpointCount * lapCount race clock values (setCheckpointTime). Was unk_A4.
    u32 finishTime;  // EVIDENCE: LocalPlayer::setFinishTime stores the player's time here; the file's second word. Was unk_B0.
    u32 bufferSize;  // EVIDENCE: writeFrame stops 0x30 bytes before it. Was unk_B4.
    // EVIDENCE: set (constructor): writeFrame also records steering, bodyRoll and packedWheelCompressions; the hot seat race
    //   clears it on its recordings. Session 20261217-142025 f10804: the constructor's 1. Was unk_B8.
    u8 recordDetail;

    CarRecording();
    virtual ~CarRecording();
    void rewind();  // Was func_0209f2e4.
    void resume();  // Was func_0209f2c8.
    void pause();  // Was func_0209f2bc.
    void begin(s32 mode_, u8* buf, u32 size);  // Was func_0209f148.
    void stepFrame();  // Was func_0209f10c.
    void writeFrame();  // Was func_0209e9b8.
    void readFrame();  // Was func_0209e470.
    void func_0209e46c();
    void loadFile(const char* path);  // Was func_0209e254.
    u32 getCheckpointTime(u32 checkpoint, u32 lap);  // Was func_0209e220.
    void setCheckpointTime(u32 checkpoint, u32 lap, u32 time);  // Was func_0209e1e4.
};

#endif
