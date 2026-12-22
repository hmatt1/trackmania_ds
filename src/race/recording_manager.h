// RecordingManager (recordingManager, 0x18 bytes): the race's car recordings. src/race/recording_manager.cpp has its
// functions and says what it is.
#ifndef RECORDING_MANAGER_H
#define RECORDING_MANAGER_H

#include <nitro/types.h>

#include <vector>

#include "menus/ui_ptr.h"
#include "car_recording.h"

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

// EVIDENCE: the one RecordingManager (src/core/in_game_mode.cpp news it before the race). Was data_020ffc60.
extern "C" {
extern RecordingManager* recordingManager;
}

#endif
