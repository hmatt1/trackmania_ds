// 0x0207cce0..0x0207d01c (.text), 0x020e0d68..0x020e0dd0 (.data), 0x020fc1b4..0x020fc1c4 (.bss): one translation
// unit, Thumb.
//
// VideoPlayer (src/graphics/video_player.h): open opens the file, stop stops (sound, alarm, buffer, file), play/pause set the
// state, isPlaying/isPaused/isOpen test it; swapFrame (each frame, from the graphics manager) swaps the VRAM shown and drains the
// sound replies. The object's functions come in the reverse of their order here, then the copies of the inline
// functions its vtables need.
#include "video_player.h"

// REVISIT: defined in this order only for .bss's (0x020fc1b4 first; defined first it comes out second); what the
// two words at 0x020fc1b8/0x020fc1bc are (only the constructor clears them) is not known.
extern "C" {
u32 data_020fc1b8;
// EVIDENCE: the VideoPlayer getVideoPlayer makes on first use. Was data_020fc1b4.
VideoPlayer* videoPlayerInstance;
u32 data_020fc1bc[2];
}

VideoPlayer::VideoPlayer() {
    displayMode = 0;
    unk_0C = 0;
    unk_18 = 0;
    unk_30 = 0;
    unk_34 = 0;
    buffer = 0;
    unk_44 = 0;
    unk_48 = 0;
    soundStarted = 0;
    state = -1;
    MI_CpuClearFast(&alarm, sizeof(alarm));
    MI_CpuClearFast(&file, sizeof(file));
    if ((OS_GetConsoleType() & OS_CONSOLE_ISDEBUGGER) || (OS_GetConsoleType() & OS_CONSOLE_NITRO)) {
        isNitroConsole = 1;
    } else {
        isNitroConsole = 0;
    }
    frameShown = 1;
    data_020fc1b8 = 0;
    shownVram = 0;
    data_020fc1bc[0] = 0;
    data_020fc1bc[1] = 0;
}

VideoPlayer::~VideoPlayer() {}

int VideoPlayer::open(const char* path, int unused, int unused2) {
    FS_InitFile(&file);
    FS_OpenFile(&file, path);
    return 0;
}

void VideoPlayer::stop() {
    if (state == -1) {
        return;
    }
    if (isNitroConsole != 0 && soundStarted == 1) {
        if (unk_2C == 1) {
            SND_StopTimer(0x30, 0, 1, 0);
            SND_UnlockChannel(0x30, 0);
        } else if (unk_2C == 2) {
            SND_StopTimer(0x30, 0, 1, 0);
            SND_UnlockChannel(0x30, 0);
        }
        SND_FlushCommand(SND_COMMAND_NOBLOCK);
        soundStarted = 0;
    }
    OS_CancelAlarm(&alarm);
    delete[] buffer;
    buffer = 0;
    FS_CloseFile(&file);
    if (displayMode == 1) {
        GX_SetDispSelect(GX_DISP_SELECT_MAIN_SUB);
    }
    state = -1;
}

void VideoPlayer::play() { state = 2; }

void VideoPlayer::pause() {
    if (state == 2 && isNitroConsole != 0 && soundStarted == 1) {
        if (unk_2C == 1) {
            SND_StopTimer(0x30, 0, 1, 0);
            SND_UnlockChannel(0x30, 0);
        } else if (unk_2C == 2) {
            SND_StopTimer(0x30, 0, 1, 0);
            SND_UnlockChannel(0x30, 0);
        }
        SND_FlushCommand(SND_COMMAND_NOBLOCK);
        soundStarted = 0;
    }
    state = 1;
}

BOOL VideoPlayer::func_0207cd60() {
    isPlaying();
    return FALSE;
}

void VideoPlayer::swapFrame() {
    if (isPlaying()) {
        if (frameShown == 0) {
            frameShown = 1;
            if (displayMode <= 1) {
                if (shownVram == 0) {
                    GX_SetGraphicsMode(GX_DISPMODE_VRAM_B, GX_BGMODE_0, GX_BG0_AS_2D);
                } else {
                    GX_SetGraphicsMode(GX_DISPMODE_VRAM_A, GX_BGMODE_0, GX_BG0_AS_2D);
                }
            }
            shownVram ^= 1;
        }
        while (SND_RecvCommandReply(SND_COMMAND_NOBLOCK) != NULL) {
        }
    }
}

BOOL VideoPlayer::isOpen() { return state != -1; }

BOOL VideoPlayer::isPaused() {
    if (state == 1) {
        return TRUE;
    }
    return FALSE;
}

BOOL VideoPlayer::isPlaying() {
    if (state == 2) {
        return TRUE;
    }
    return FALSE;
}
