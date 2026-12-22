// VideoPlayer (0x0207cce0..0x0207d01c, src/graphics/video_player.cpp): an object that plays from a file opened with
// FS_OpenFile, showing frames from VRAM A or B (GX_SetGraphicsMode with GX_DISPMODE_VRAM_A/_B, swapped each frame) and
// streaming sound on channels 4 and 5. videoPlayerInstance is the one the graphics manager makes on first use; its
// interface VideoPlayerBase has slots 2..8 pure, and VideoPlayerHolder under it keeps videoPlayer pointing at the one
// object, as the owner settings' base does (src/core/owner_info.cpp).
#ifndef UNK_020FC1B4_H
#define UNK_020FC1B4_H

#include <nitro.h>

struct VideoPlayerBase;
// EVIDENCE: VideoPlayerHolder keeps it pointing at the video player; SplashScreen opens a "video" record's path
//   through it (open, play) and stops it (stop). Was data_020f363c.
extern "C" VideoPlayerBase* videoPlayer;

// REVISIT: a class template only as the owner settings' base is one (for the order of its destructor copies).
// EVIDENCE: its constructor points videoPlayer at the object, its destructor clears it. Was Unk_020e0dc8_T.
template <class T>
struct VideoPlayerHolder {
    VideoPlayerHolder() { videoPlayer = (T*)this; }
    virtual ~VideoPlayerHolder() { videoPlayer = 0; }
};

// EVIDENCE: VideoPlayer's interface (slots 2..8 pure); videoPlayer points at the object through it.
//   Was Unk_020f363c.
struct VideoPlayerBase : VideoPlayerHolder<VideoPlayerBase> {
    // EVIDENCE: FS_OpenFile(path). Was vf2. Two more parameters: SplashScreen::showPage (overlay 3, 0x0211bf74)
    //   passes (path, 0, 0) in r1..r3; VideoPlayer::open (0x0207ce84) reads neither.
    virtual int open(const char* path, int unused, int unused2) = 0;
    virtual void stop() = 0;  // EVIDENCE: stops the sound and alarm, frees the buffer, FS_CloseFile; state -1. Was vf3.
    virtual void play() = 0;  // EVIDENCE: state 2, which isPlaying tests (SplashScreen calls it after open). Was vf4.
    // EVIDENCE: from playing (state 2, play's) stops the sound timers and goes to state 1, the file kept open (stop
    //   closes it, state -1); no caller in the ROM's recorded sessions. Was vf5.
    virtual void pause() = 0;
    // EVIDENCE: state 2; SplashScreen ends a video record when it turns FALSE; the frame swap runs only then. Was vf6.
    virtual BOOL isPlaying() = 0;
    virtual BOOL isPaused() = 0;  // EVIDENCE: state 1, what pause sets. Was vf7.
    virtual BOOL isOpen() = 0;  // EVIDENCE: state != -1 (-1 after the constructor and stop). Was vf8.
};

// EVIDENCE: plays a file: opened with FS_OpenFile, frames shown from VRAM A or B swapped each frame
//   (GX_SetGraphicsMode GX_DISPMODE_VRAM_A/_B), sound streamed on channels 4 and 5; SplashScreen plays its "video"
//   records through it. Was Unk_020fc1b4.
struct VideoPlayer : VideoPlayerBase {
    u32 unk_04;
    u32 displayMode;  // Was unk_08. display target/mode: <=1 shows frames (swapFrame calls GX_SetGraphicsMode); ==1 swaps LCDs back on stop (GX_SetDispSelect); 2+ does neither. Constructor stores 0; nothing else writes it.
    u32 unk_0C;
    u32 shownVram;  // EVIDENCE: which of VRAM A/B shows: swapFrame calls GX_SetGraphicsMode with GX_DISPMODE_VRAM_B for 0, _A for 1, then flips it. Was unk_10.
    u8 frameShown;  // EVIDENCE: swapFrame swaps the VRAM only while it is 0, then sets it (the constructor sets 1). Was unk_14.
    u8 unk_15[3];
    u32 unk_18;
    u32 unk_1C[4];
    u32 unk_2C;  // 1 or 2: sound is playing on channels 4 and 5
    u32 unk_30;
    u32 unk_34;
    u8* buffer;  // EVIDENCE: stop delete[]s it (stop's note: "frees the buffer"); 0 from the constructor. Was unk_38.
    u32 unk_3C[2];
    u32 unk_44;
    u32 unk_48;
    u32 unk_4C;
    u8 soundStarted;  // EVIDENCE: at 1 stop/pause stop the sound timers (SND_StopTimer, SND_UnlockChannel) and clear it. Was unk_50.
    u8 isNitroConsole;  // EVIDENCE: the constructor sets it when OS_GetConsoleType() has OS_CONSOLE_ISDEBUGGER or OS_CONSOLE_NITRO; the sound is stopped only then. Was unk_51.
    u8 unk_52[2];
    FSFile file;  // EVIDENCE: open does FS_InitFile/FS_OpenFile(path) on it, stop FS_CloseFile. Was unk_54.
    s32 state;  // EVIDENCE: -1 nothing open (constructor, stop), 1 paused (pause), 2 playing (play); isOpen/isPaused/isPlaying test it. Was unk_9C.
    OSAlarm alarm;  // EVIDENCE: stop calls OS_CancelAlarm on it. Was unk_A0.

    VideoPlayer();
    virtual ~VideoPlayer();
    virtual int open(const char* path, int unused, int unused2);
    virtual void stop();
    virtual void play();
    virtual void pause();
    virtual BOOL isPlaying();
    virtual BOOL isPaused();
    virtual BOOL isOpen();
    // EVIDENCE: while playing, shows the other of VRAM A/B (GX_SetGraphicsMode) and drains the sound replies;
    //   GraphicsManager::drawFrame calls it after the VBlank wait. Was func_0207cd10.
    void swapFrame();
    BOOL func_0207cd60();  // NOTE: calls isPlaying and returns FALSE; drawFrame calls it before the swap.
};

extern "C" VideoPlayer* videoPlayerInstance;

#endif
