// 0x020935ac..0x02093890 (.text): one translation unit, ARM code, no data.
//
// switchMode, which sets ModeSwitchState (src/unk_0209342c.cpp) up and switches to it, and the functions of
// TrackInfo (src/unk_02042600.h). The functions come in the reverse of their order here.
// Names are placeholders except where an EVIDENCE comment gives the reason for one.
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
struct OwnerInfoBase {
    virtual ~OwnerInfoBase();
    virtual u32 getLanguage() = 0;
    virtual void setLanguage(u32 language) = 0;
    virtual u16* getNickname() = 0;
    virtual u8* getNicknameChars() = 0;
    virtual void getDate(u32* year, u32* month, u32* day) = 0;
    virtual void getTime(u32* hour, u32* minute, u32* second) = 0;
};
extern OwnerInfoBase* ownerInfo;

// src/unk_0209342c.cpp has the class (and the fields' EVIDENCE).
struct ModeSwitchState : GameState {
    s32 fromMode;
    s32 toMode;
    s32 nextState;
    s32 updates;
    u8 leaveFromMode;
};

// ---- the unit ----

// EVIDENCE: see src/unk_02042600.h. Was Unk_02093828::Unk_02093828.
TrackInfo::TrackInfo()
    : lapCount(1), isPlatform(0), authorRetries(0xff), pieceCount(0), environment((Unk_02093828_04)0), timeOfDay(1), difficulty(0), authorTime(0), year(0),
      month(0), day(0), hour(0), minute(0), second(0), goldTime(0), silverTime(0), bronzeTime(0), goldRetries(0xff),
      silverRetries(0xff), bronzeRetries(0xff) {
    trackName[0] = 0;
    authorName[0] = 0;
}

void TrackInfo::setup(u8 lapCount_, u8 pieceCount_, s32 environment_, s32 timeOfDay_, s32 difficulty_) {
    lapCount = lapCount_;
    pieceCount = pieceCount_;
    environment = (Unk_02093828_04)environment_;
    timeOfDay = timeOfDay_;
    difficulty = difficulty_;
}

// Member by member, the two names with memcpy: the implicit copy (`*this = other`) copies them with the source
// address in the first register, the ROM with the destination's, as memcpy does.
// EVIDENCE: copies every member of other. Was func_02093718.
void TrackInfo::copyFrom(const TrackInfo& other) {
    lapCount = other.lapCount;
    isPlatform = other.isPlatform;
    authorRetries = other.authorRetries;
    pieceCount = other.pieceCount;
    environment = other.environment;
    timeOfDay = other.timeOfDay;
    difficulty = other.difficulty;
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
    goldRetries = other.goldRetries;
    silverRetries = other.silverRetries;
    bronzeRetries = other.bronzeRetries;
}

// EVIDENCE: a race track (isPlatform 0) with an author time, or a platform track (isPlatform 1, StartRaceState runs it as
//   0x5a) with authorRetries set; the editor saves only such a track (else "CustomDataSaveValidateMsg") and the saved-track
//   lists offer only them. Was func_020936dc.
BOOL TrackInfo::isValidated() {
    if (isPlatform == 0 && authorTime != 0) {
        return TRUE;
    }
    if (isPlatform == 1 && authorRetries != 0xff) {
        return TRUE;
    }
    return FALSE;
}

// EVIDENCE: stores the console's date and time (ownerInfo's getDate/getTime) in year..second. Was func_0209368c.
void TrackInfo::stampDate() {
    ownerInfo->getDate(&year, &month, &day);
    ownerInfo->getTime(&hour, &minute, &second);
}

// EVIDENCE: the "AuthorTime" key goes through it (trackLoaderLoadTrack); it derives the gold/silver/bronze times.
//   Was func_02093648.
void TrackInfo::setAuthorTime(s32 authorTime_) {
    authorTime = authorTime_;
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

void TrackInfo::setAuthorRetries(u8 authorRetries_) {
    if (authorRetries_ != 0xff) {
        if (authorRetries_ > 250) {
            authorRetries_ = 250;
        }
        goldRetries = authorRetries_ + 1;
        silverRetries = goldRetries + 1;
        bronzeRetries = silverRetries + 1;
    } else {
        goldRetries = 0xff;
        silverRetries = 0xff;
        bronzeRetries = 0xff;
    }
    authorRetries = authorRetries_;
}

// EVIDENCE: fills ModeSwitchState (state 0x23) with the mode to enter (toMode: 0 FrontEndMode, which loads overlay 3,
//   1 the mode that loads overlay 2 and the race; 3 none), the state to go to after (nextState) and whether to leave the
//   current mode (leaveFromMode), and switches to it. Was func_020935ac.
extern "C" void switchMode(int toMode, int nextState, int leaveFromMode) {
    ModeSwitchState* state = (ModeSwitchState*)stateMachine->getState(0x23);
    state->fromMode = state->toMode;
    state->toMode = toMode;
    state->nextState = nextState;
    state->leaveFromMode = leaveFromMode;
    stateMachine->setNextState(state->index);
}
