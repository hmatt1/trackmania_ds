// 0x0209d598..0x0209e1e4 (.text), 0x020e1c40..0x020e1c74 (.data), 0x020ffc60 (.bss): one translation unit, ARM.
//
// RecordingManager (recordingManager; src/core/in_game_mode.cpp creates it): keeps counted pointers to objects of the class
// CarRecording (src/race/car_recording.h, 0xbc bytes, src/race/car_recording.cpp): a vector of them (recordings), the current one
// (currentRecording) and the one before (lastRecording), and a buffer of recordingBufferSize bytes (sharedBuffer). The vector's template code
// comes after the constructor. The functions come in the reverse of their order here. Names are placeholders
// except where the code shows what a thing is.
#include <nitro/types.h>

#include <vector>

#include "ref_counted.h"
#include "menus/ui_nodes.h"
#include "car_recording.h"
#include "player_manager.h"

#include <nitro/code32.h>

// ---- the unit ----

// EVIDENCE: 0x1e000: RecordingManager's shared buffer is this many bytes, and a CarRecording on it takes it as
//   bufferSize. Was data_020e1c40.
u32 recordingBufferSize = 0x1e000;

// EVIDENCE: makes and keeps the race's CarRecordings (newRecording; the ghost player's load takes one), the one being
//   written (currentRecording, which LocalPlayer::setFinishTime and localPlayerPassCheckpoint fill) and the last
//   race's (lastRecording, which a ghost with index -1 plays), and the shared write buffer (sharedBuffer). Was Unk_020ffc60.
struct RecordingManager {
    std::vector<Ptr<CarRecording> > recordings;  // EVIDENCE: every CarRecording newRecording made. Was unk_00.
    u8* sharedBuffer;  // EVIDENCE: allocBuffer's recordingBufferSize bytes; getSharedBuffer returns it. Was unk_0C.
    // EVIDENCE: the recording being written: startRecording/startRecordingIn make it (begin mode 0), stepRecording
    //   steps it, LocalPlayer::setFinishTime and localPlayerPassCheckpoint write into it. Was unk_10.
    Ptr<CarRecording> currentRecording;
    // EVIDENCE: stopRecording(keep) moves currentRecording here; the ghost with index -1 plays it, the hot seat and
    //   result screens keep it. Was unk_14.
    Ptr<CarRecording> lastRecording;

    RecordingManager();
    ~RecordingManager();
    void allocBuffer();
    // EVIDENCE: news a CarRecording, keeps it in recordings and returns it. Was func_0209d858.
    Ptr<CarRecording> newRecording();
    void startRecordingIn(int buffer, int size);
    void stopRecording(BOOL keep, BOOL b);
    void startRecording();
    void stepRecording();
    u8* getSharedBuffer(CarRecording* recording);
};

extern "C" {
// EVIDENCE: the one RecordingManager (src/core/in_game_mode.cpp news it before the race). Was data_020ffc60.
RecordingManager* recordingManager;
}

RecordingManager::RecordingManager() : sharedBuffer(0) {
    recordings.reserve(8);
}

RecordingManager::~RecordingManager() {
    delete[] sharedBuffer;
}

// EVIDENCE: news the shared write buffer sharedBuffer (recordingBufferSize bytes); InGameMode::enter calls it but in modes 2, 4
//   and 5. Was func_0209d984.
void RecordingManager::allocBuffer() {
    sharedBuffer = new u8[recordingBufferSize];
}

Ptr<CarRecording> RecordingManager::newRecording() {
    recordings.push_back(Ptr<CarRecording>(new CarRecording()));
    return recordings.back();
}

// REVISIT: `buffer` is declared int and passed on as the buffer through a cast; its real type (and so this function's
// mangled name) is probably a pointer.
// EVIDENCE: makes the current recording currentRecording if there is none (CarRecording::begin mode 0, write, into buffer,
//   size bytes) and rewinds and resumes it; the race states call it (0, 0) at the start. Was func_0209d79c.
void RecordingManager::startRecordingIn(int buffer, int size) {
    if (currentRecording.ptr == 0) {
        currentRecording = new CarRecording();
        currentRecording.ptr->begin(0, (u8*)buffer, size);
    }
    currentRecording.ptr->rewind();
    currentRecording.ptr->resume();
}

// EVIDENCE: ends the current recording (begin mode 1, read) and, with keep, keeps it as the last race's (lastRecording,
//   what a ghost of index -1 plays); the result screens and HotSeatRace call it. Was func_0209d690.
void RecordingManager::stopRecording(BOOL keep, BOOL b) {
    if (currentRecording.ptr == 0) {
        return;
    }
    currentRecording.ptr->rewind();
    if (b) {
        currentRecording.ptr->func_0209e46c();
    }
    currentRecording.ptr->begin(1, 0, 0);
    if (keep) {
        lastRecording = currentRecording;
    }
    currentRecording = 0;
}

// EVIDENCE: as startRecordingIn with the shared buffer (begin(0, 0, 0)); the result screens' retry calls it. Was
//   func_0209d5dc.
void RecordingManager::startRecording() {
    if (currentRecording.ptr == 0) {
        currentRecording = new CarRecording();
        currentRecording.ptr->begin(0, 0, 0);
    }
    currentRecording.ptr->rewind();
    currentRecording.ptr->resume();
}

// EVIDENCE: once a frame (src/race/update_race.cpp): the current recording's stepFrame while the local player's started
//   is set. Was func_0209d5a0.
void RecordingManager::stepRecording() {
    PlayerView* localPlayer = playerManagerGetLocalPlayer(playerManager);
    if (currentRecording.ptr != 0 && localPlayer->started) {
        currentRecording.ptr->stepFrame();
    }
}

// EVIDENCE: sharedBuffer; CarRecording takes it as its buffer when begun without one. Was func_0209d598.
u8* RecordingManager::getSharedBuffer(CarRecording* recording) {
    return sharedBuffer;
}

