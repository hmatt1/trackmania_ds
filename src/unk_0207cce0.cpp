// 0x0207cce0..0x0207d01c (.text), 0x020e0d68..0x020e0dd0 (.data), 0x020fc1b4..0x020fc1c4 (.bss): one translation
// unit, Thumb.
//
// VideoPlayer (src/unk_020fc1b4.h): open opens the file, stop stops (sound, alarm, buffer, file), play/pause set the
// state, isPlaying/isPaused/isOpen test it; swapFrame (each frame, from the graphics manager) swaps the VRAM shown and drains the
// sound replies. The object's functions come in the reverse of their order here, then the copies of the inline
// functions its vtables need.
#include "unk_020fc1b4.h"

// REVISIT: defined in this order only for .bss's (0x020fc1b4 first; defined first it comes out second); what the
// two words at 0x020fc1b8/0x020fc1bc are (only the constructor clears them) is not known.
extern "C" {
u32 data_020fc1b8;
VideoPlayer* data_020fc1b4;
u32 data_020fc1bc[2];
}

VideoPlayer::VideoPlayer() {
    unk_08 = 0;
    unk_0C = 0;
    unk_18 = 0;
    unk_30 = 0;
    unk_34 = 0;
    unk_38 = 0;
    unk_44 = 0;
    unk_48 = 0;
    unk_50 = 0;
    unk_9C = -1;
    MI_CpuClearFast(&unk_A0, sizeof(unk_A0));
    MI_CpuClearFast(&unk_54, sizeof(unk_54));
    if ((OS_GetConsoleType() & OS_CONSOLE_ISDEBUGGER) || (OS_GetConsoleType() & OS_CONSOLE_NITRO)) {
        unk_51 = 1;
    } else {
        unk_51 = 0;
    }
    unk_14 = 1;
    data_020fc1b8 = 0;
    unk_10 = 0;
    data_020fc1bc[0] = 0;
    data_020fc1bc[1] = 0;
}

VideoPlayer::~VideoPlayer() {}

int VideoPlayer::open(const char* path) {
    FS_InitFile(&unk_54);
    FS_OpenFile(&unk_54, path);
    return 0;
}

void VideoPlayer::stop() {
    if (unk_9C == -1) {
        return;
    }
    if (unk_51 != 0 && unk_50 == 1) {
        if (unk_2C == 1) {
            SND_StopTimer(0x30, 0, 1, 0);
            SND_UnlockChannel(0x30, 0);
        } else if (unk_2C == 2) {
            SND_StopTimer(0x30, 0, 1, 0);
            SND_UnlockChannel(0x30, 0);
        }
        SND_FlushCommand(SND_COMMAND_NOBLOCK);
        unk_50 = 0;
    }
    OS_CancelAlarm(&unk_A0);
    delete[] unk_38;
    unk_38 = 0;
    FS_CloseFile(&unk_54);
    if (unk_08 == 1) {
        GX_SetDispSelect(GX_DISP_SELECT_MAIN_SUB);
    }
    unk_9C = -1;
}

void VideoPlayer::play() { unk_9C = 2; }

void VideoPlayer::pause() {
    if (unk_9C == 2 && unk_51 != 0 && unk_50 == 1) {
        if (unk_2C == 1) {
            SND_StopTimer(0x30, 0, 1, 0);
            SND_UnlockChannel(0x30, 0);
        } else if (unk_2C == 2) {
            SND_StopTimer(0x30, 0, 1, 0);
            SND_UnlockChannel(0x30, 0);
        }
        SND_FlushCommand(SND_COMMAND_NOBLOCK);
        unk_50 = 0;
    }
    unk_9C = 1;
}

BOOL VideoPlayer::func_0207cd60() {
    isPlaying();
    return FALSE;
}

void VideoPlayer::swapFrame() {
    if (isPlaying()) {
        if (unk_14 == 0) {
            unk_14 = 1;
            if (unk_08 <= 1) {
                if (unk_10 == 0) {
                    GX_SetGraphicsMode(GX_DISPMODE_VRAM_B, GX_BGMODE_0, GX_BG0_AS_2D);
                } else {
                    GX_SetGraphicsMode(GX_DISPMODE_VRAM_A, GX_BGMODE_0, GX_BG0_AS_2D);
                }
            }
            unk_10 ^= 1;
        }
        while (SND_RecvCommandReply(SND_COMMAND_NOBLOCK) != NULL) {
        }
    }
}

BOOL VideoPlayer::isOpen() { return unk_9C != -1; }

BOOL VideoPlayer::isPaused() {
    if (unk_9C == 1) {
        return TRUE;
    }
    return FALSE;
}

BOOL VideoPlayer::isPlaying() {
    if (unk_9C == 2) {
        return TRUE;
    }
    return FALSE;
}
