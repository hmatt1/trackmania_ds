// ownerInfo: the console's owner settings (language, nickname, date and time). The interface OwnerInfoBase and its
// holder; the object OwnerInfo and its functions are src/core/owner_info.cpp's (EVIDENCE there). No instruction-mode
// pragmas: the including file chooses.
#ifndef UNK_0207A998_H
#define UNK_0207A998_H

#include <nitro/types.h>

struct OwnerInfoBase;
extern OwnerInfoBase* ownerInfo;

// REVISIT: a class template only as src/io/game_card_backup.cpp's base is one (for the order of its destructor copies).
// EVIDENCE: its constructor points ownerInfo at the object, its destructor clears it. Was Unk_020e0cec_T.
template <class T>
struct OwnerInfoHolder {
    OwnerInfoHolder() { ownerInfo = (T*)this; }
    virtual ~OwnerInfoHolder() { ownerInfo = 0; }
};

// EVIDENCE: OwnerInfo's interface (all slots pure); ownerInfo points at the object through it. Was Unk_020f3630.
struct OwnerInfoBase : OwnerInfoHolder<OwnerInfoBase> {
    virtual u32 getLanguage() = 0;  // EVIDENCE: see OwnerInfo. Was vf2.
    virtual void setLanguage(u32 language) = 0;  // EVIDENCE: see OwnerInfo. Was vf3.
    virtual u16* getNickname() = 0;  // EVIDENCE: see OwnerInfo. Was vf4.
    virtual u8* getNicknameChars() = 0;  // EVIDENCE: see OwnerInfo. Was vf5.
    virtual void getDate(u32* year, u32* month, u32* day) = 0;  // EVIDENCE: see OwnerInfo. Was vf6.
    virtual void getTime(u32* hour, u32* minute, u32* second) = 0;  // EVIDENCE: see OwnerInfo. Was vf7.
    virtual void toUpperCase(u8* str) = 0;  // EVIDENCE: see OwnerInfo. Was vf8.
};

#endif
