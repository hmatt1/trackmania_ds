// 0x020935ac..0x02093890 (.text): one translation unit, ARM code, no data.
//
// func_020935ac, which sets Unk_02093554 (src/unk_0209342c.cpp) up and switches to it, and the functions of
// TrackInfo (src/unk_02042600.h). The functions come in the reverse of their order here.
// Names are placeholders except where the code shows what a thing is.
#include <nitro/types.h>
#include <string.h>

#include "unk_02042600.h"
#include "unk_02042750.h"
#include "unk_02042aa4.h"
#include "unk_0203df5c.h"
#include "unk_020935ac.h"

#include <nitro/code32.h>

// ---- what the unit uses from elsewhere ----

// The console's owner settings (src/unk_0207a998.cpp).
struct Unk_020f3630 {
    virtual ~Unk_020f3630();
    virtual u32 vf2() = 0;
    virtual void vf3(u32 language) = 0;
    virtual u16* vf4() = 0;
    virtual u8* vf5() = 0;
    virtual void vf6(u32* year, u32* month, u32* day) = 0;
    virtual void vf7(u32* hour, u32* minute, u32* second) = 0;
};
extern Unk_020f3630* data_020f3630;

// src/unk_0209342c.cpp has the class.
struct Unk_02093554 : GameState {
    s32 unk_10;
    s32 unk_14;
    s32 unk_18;
    s32 unk_1C;
    u8 unk_20;
};

// ---- the unit ----

// EVIDENCE: see src/unk_02042600.h. Was Unk_02093828::Unk_02093828.
TrackInfo::TrackInfo()
    : lapCount(1), unk_01(0), unk_02(0xff), pieceCount(0), environment((Unk_02093828_04)0), timeOfDay(1), unk_0C(0), authorTime(0), year(0),
      month(0), day(0), hour(0), minute(0), second(0), goldTime(0), silverTime(0), bronzeTime(0), unk_50(0xff),
      unk_51(0xff), unk_52(0xff) {
    trackName[0] = 0;
    authorName[0] = 0;
}

void TrackInfo::func_02093808(u8 a, u8 b, s32 c, s32 d, s32 e) {
    lapCount = a;
    pieceCount = b;
    environment = (Unk_02093828_04)c;
    timeOfDay = d;
    unk_0C = e;
}

// Member by member, the two names with memcpy: the implicit copy (`*this = other`) copies them with the source
// address in the first register, the ROM with the destination's, as memcpy does.
// EVIDENCE: copies every member of other. Was func_02093718.
void TrackInfo::copyFrom(const TrackInfo& other) {
    lapCount = other.lapCount;
    unk_01 = other.unk_01;
    unk_02 = other.unk_02;
    pieceCount = other.pieceCount;
    environment = other.environment;
    timeOfDay = other.timeOfDay;
    unk_0C = other.unk_0C;
    authorTime = other.authorTime;
    memcpy(trackName, other.trackName, sizeof(trackName));
    memcpy(authorName, other.authorName, sizeof(authorName));
    year = other.year;
    month = other.month;
    day = other.day;
    hour = other.hour;
    minute = other.minute;
    second = other.second;
    goldTime = other.goldTime;
    silverTime = other.silverTime;
    bronzeTime = other.bronzeTime;
    unk_50 = other.unk_50;
    unk_51 = other.unk_51;
    unk_52 = other.unk_52;
}

BOOL TrackInfo::func_020936dc() {
    if (unk_01 == 0 && authorTime != 0) {
        return TRUE;
    }
    if (unk_01 == 1 && unk_02 != 0xff) {
        return TRUE;
    }
    return FALSE;
}

// EVIDENCE: stores the console's date and time (data_020f3630 vf6/vf7) in year..second. Was func_0209368c.
void TrackInfo::stampDate() {
    data_020f3630->vf6(&year, &month, &day);
    data_020f3630->vf7(&hour, &minute, &second);
}

// EVIDENCE: the "AuthorTime" key goes through it (trackLoaderLoadTrack); it derives the gold/silver/bronze times.
//   Was func_02093648.
void TrackInfo::setAuthorTime(s32 v) {
    authorTime = v;
    if (authorTime == 0) {
        goldTime = 0;
        silverTime = 0;
        bronzeTime = 0;
        return;
    }
    goldTime = authorTime + 0x2000;
    silverTime = goldTime + 0x3000;
    bronzeTime = silverTime + 0x5000;
}

void TrackInfo::func_020935fc(u8 v) {
    if (v != 0xff) {
        if (v > 250) {
            v = 250;
        }
        unk_50 = v + 1;
        unk_51 = unk_50 + 1;
        unk_52 = unk_51 + 1;
    } else {
        unk_50 = 0xff;
        unk_51 = 0xff;
        unk_52 = 0xff;
    }
    unk_02 = v;
}

extern "C" void func_020935ac(int a, int b, int c) {
    Unk_02093554* s = (Unk_02093554*)stateMachine->getState(0x23);
    s->unk_10 = s->unk_14;
    s->unk_14 = a;
    s->unk_18 = b;
    s->unk_20 = c;
    stateMachine->setNextState(s->index);
}
