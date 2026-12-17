// 0x0209d598..0x0209e1e4 (.text), 0x020e1c40..0x020e1c74 (.data), 0x020ffc60 (.bss): one translation unit, ARM.
//
// RecordingManager (recordingManager; src/unk_02091efc.cpp creates it): keeps counted pointers to objects of the class
// CarRecording (src/unk_0209f3d8.h, 0xbc bytes, src/unk_0209e1e4.cpp): a vector of them (unk_00), the current one
// (unk_10) and the one before (unk_14), and a buffer of data_020e1c40 bytes (unk_0C). The vector's template code
// comes after the constructor. The functions come in the reverse of their order here. Names are placeholders
// except where the code shows what a thing is.
#include <nitro/types.h>

#include <vector>

#include "unk_020065f0.h"
#include "unk_0208a960.h"
#include "unk_0209f3d8.h"
#include "unk_027e0bb4.h"

#include <nitro/code32.h>

// ---- the unit ----

u32 data_020e1c40 = 0x1e000;

// EVIDENCE: makes and keeps the race's CarRecordings (newRecording; the ghost player's load takes one), the one being
//   written (unk_10, which LocalPlayer::setFinishTime and localPlayerPassCheckpoint fill) and the last race's (unk_14,
//   which a ghost with index -1 plays), and the shared write buffer (unk_0C). Was Unk_020ffc60.
struct RecordingManager {
    std::vector<Unk_Ptr<CarRecording> > unk_00;
    u8* unk_0C;
    Unk_Ptr<CarRecording> unk_10;
    Unk_Ptr<CarRecording> unk_14;

    RecordingManager();
    ~RecordingManager();
    void allocBuffer();
    // EVIDENCE: news a CarRecording, keeps it in unk_00 and returns it. Was func_0209d858.
    Unk_Ptr<CarRecording> newRecording();
    void startRecordingIn(int a, int b);
    void stopRecording(BOOL keep, BOOL b);
    void startRecording();
    void stepRecording();
    u8* getSharedBuffer(CarRecording* p);
};

extern "C" {
// EVIDENCE: the one RecordingManager (src/unk_02091efc.cpp news it before the race). Was data_020ffc60.
RecordingManager* recordingManager;
}

RecordingManager::RecordingManager() : unk_0C(0) {
    unk_00.reserve(8);
}

RecordingManager::~RecordingManager() {
    delete[] unk_0C;
}

// EVIDENCE: news the shared write buffer unk_0C (data_020e1c40 bytes); InGameMode::enter calls it but in modes 2, 4
//   and 5. Was func_0209d984.
void RecordingManager::allocBuffer() {
    unk_0C = new u8[data_020e1c40];
}

Unk_Ptr<CarRecording> RecordingManager::newRecording() {
    unk_00.push_back(Unk_Ptr<CarRecording>(new CarRecording()));
    return unk_00.back();
}

// REVISIT: `a` is declared int and passed on as the buffer through a cast; its real type (and so this function's
// mangled name) is probably a pointer.
// EVIDENCE: makes the current recording unk_10 if there is none (CarRecording::begin mode 0, write, into buffer a
//   of size b) and rewinds and resumes it; the race states call it (0, 0) at the start. Was func_0209d79c.
void RecordingManager::startRecordingIn(int a, int b) {
    if (unk_10.ptr == 0) {
        unk_10 = new CarRecording();
        unk_10.ptr->begin(0, (u8*)a, b);
    }
    unk_10.ptr->rewind();
    unk_10.ptr->resume();
}

// EVIDENCE: ends the current recording (begin mode 1, read) and, with keep, keeps it as the last race's (unk_14,
//   what a ghost of index -1 plays); the result screens and HotSeatRace call it. Was func_0209d690.
void RecordingManager::stopRecording(BOOL keep, BOOL b) {
    if (unk_10.ptr == 0) {
        return;
    }
    unk_10.ptr->rewind();
    if (b) {
        unk_10.ptr->func_0209e46c();
    }
    unk_10.ptr->begin(1, 0, 0);
    if (keep) {
        unk_14 = unk_10;
    }
    unk_10 = 0;
}

// EVIDENCE: as startRecordingIn with the shared buffer (begin(0, 0, 0)); the result screens' retry calls it. Was
//   func_0209d5dc.
void RecordingManager::startRecording() {
    if (unk_10.ptr == 0) {
        unk_10 = new CarRecording();
        unk_10.ptr->begin(0, 0, 0);
    }
    unk_10.ptr->rewind();
    unk_10.ptr->resume();
}

// EVIDENCE: once a frame (src/unk_01fffa74.cpp): the current recording's stepFrame while the local player's unk_E6
//   is set. Was func_0209d5a0.
void RecordingManager::stepRecording() {
    PlayerView* e = playerManagerGetLocalPlayer(playerManager);
    if (unk_10.ptr != 0 && e->unk_E6) {
        unk_10.ptr->stepFrame();
    }
}

// EVIDENCE: unk_0C; CarRecording takes it as its buffer when begun without one. Was func_0209d598.
u8* RecordingManager::getSharedBuffer(CarRecording* p) {
    return unk_0C;
}
