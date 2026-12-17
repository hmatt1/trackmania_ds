// 0x0207a998..0x0207acdc (.text), 0x020e0c8c..0x020e0cf4 (.data): one translation unit, Thumb.
//
// The object behind ownerInfo, which NitroMain makes (createOwnerInfo): the console's owner settings, read once
// from OS_GetOwnerInfo. getLanguage/setLanguage (vf2/vf3) get and set the language (the game's numbering: 0
// English, 2 French, 3 German, 4 Italian, 5 Spanish, 6 Chinese, 7 Japanese), getNickname (vf4) gives the nickname
// as the firmware has it (UTF-16), getNicknameChars (vf5) as 8-bit characters (Latin-1 and the four Windows-1252
// extras; '_' for the rest), upper-cased by toUpperCase (vf8); getDate and getTime (vf6, vf7) give the RTC's date
// and time. Its interface OwnerInfoBase has those slots pure; OwnerInfoHolder under it keeps
// ownerInfo pointing at the one object, as src/unk_0205cc9c.cpp's base does. The object's functions come in the
// reverse of their order here, then the copies of the inline functions its vtables need.
#include <nitro.h>

struct OwnerInfoBase;
extern OwnerInfoBase* ownerInfo;

// REVISIT: a class template only as src/unk_0205cc9c.cpp's base is one (for the order of its destructor copies).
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

// EVIDENCE: the console's owner settings: the constructor reads OS_GetOwnerInfo's language and nickname; the
//   date and time come from RTC_GetDate/RTC_GetTime. Was Unk_020e0c94.
struct OwnerInfo : OwnerInfoBase {
    u32 language;          // EVIDENCE: from OSOwnerInfo.language, in the game's numbering. Was unk_04.
    u16 nickname[12];      // EVIDENCE: OSOwnerInfo.nickName as it is (UTF-16). Was unk_08.
    u8 nicknameChars[12];  // EVIDENCE: the nickname as 8-bit characters ('_' for the rest). Was unk_20.

    OwnerInfo();
    virtual ~OwnerInfo() {}
    virtual u32 getLanguage();
    virtual void setLanguage(u32 language_);
    virtual u16* getNickname();
    virtual u8* getNicknameChars();
    virtual void getDate(u32* year, u32* month, u32* day);
    virtual void getTime(u32* hour, u32* minute, u32* second);
    virtual void toUpperCase(u8* str);
};

// EVIDENCE: creates the OwnerInfo (NitroMain calls it). Was func_0207ac4c.
extern "C" void createOwnerInfo() { new OwnerInfo(); }

OwnerInfo::OwnerInfo() {
    OSOwnerInfo info;
    OS_GetOwnerInfo(&info);
    switch (info.language) {
    case OS_LANGUAGE_FRENCH:
        language = 2;
        break;
    case OS_LANGUAGE_GERMAN:
        language = 3;
        break;
    case OS_LANGUAGE_ITALIAN:
        language = 4;
        break;
    case OS_LANGUAGE_SPANISH:
        language = 5;
        break;
    case OS_LANGUAGE_CHINESE:
        language = 6;
        break;
    case OS_LANGUAGE_JAPANESE:
        language = 7;
        break;
    default:
        language = 0;
        break;
    }
    u16 i = 0;
    if (info.nickNameLength != 0) {
        for (; i < info.nickNameLength; i++) {
            u16 ch = info.nickName[i];
            if (ch < 0x20 || ch >= 0x100) {
                if (ch == 0x152) {
                    ch = 0x8c;
                } else if (ch == 0x153) {
                    ch = 0x9c;
                } else if (ch == 0x20ac) {
                    ch = 0x80;
                } else if (ch == 0x2122) {
                    ch = 0x99;
                } else {
                    ch = '_';
                }
            }
            nicknameChars[i] = ch;
            nickname[i] = info.nickName[i];
        }
    }
    nickname[i] = 0;
    nicknameChars[i] = 0;
    toUpperCase(nicknameChars);
}

// EVIDENCE: gives language. Was vf2.
u32 OwnerInfo::getLanguage() { return language; }

// EVIDENCE: sets language. Was vf3.
void OwnerInfo::setLanguage(u32 language_) { this->language = language_; }

// EVIDENCE: RTC_GetDate's year, month, day. Was vf6.
void OwnerInfo::getDate(u32* year, u32* month, u32* day) {
    RTCDate date;
    RTC_GetDate(&date);
    *year = date.year;
    *month = date.month;
    *day = date.day;
}

// EVIDENCE: RTC_GetTime's hour, minute, second. Was vf7.
void OwnerInfo::getTime(u32* hour, u32* minute, u32* second) {
    RTCTime time;
    RTC_GetTime(&time);
    *hour = time.hour;
    *minute = time.minute;
    *second = time.second;
}

// EVIDENCE: upper-cases a nul-ended 8-bit string in place ('a'..'z' and the accented Latin-1 letters). Was vf8.
void OwnerInfo::toUpperCase(u8* str) {
    while (*str != 0) {
        u8 ch = *str;
        if (ch >= 'a' && ch <= 'z') {
            ch -= 'a' - 'A';
        } else if (ch == 0xe4) {
            ch = 0xc4;
        } else if (ch == 0xeb) {
            ch = 0xcb;
        } else if (ch == 0xef) {
            ch = 0xcf;
        } else if (ch == 0xf6) {
            ch = 0xd6;
        } else if (ch == 0xfc) {
            ch = 0xdc;
        } else if (ch == 0xe0) {
            ch = 0xc0;
        } else if (ch == 0xe8) {
            ch = 0xc8;
        } else if (ch == 0xec) {
            ch = 0xcc;
        } else if (ch == 0xf2) {
            ch = 0xd2;
        } else if (ch == 0xf9) {
            ch = 0xd9;
        } else if (ch == 0xe1) {
            ch = 0xc1;
        } else if (ch == 0xe9) {
            ch = 0xc9;
        } else if (ch == 0xed) {
            ch = 0xcd;
        } else if (ch == 0xf3) {
            ch = 0xd3;
        } else if (ch == 0xfa) {
            ch = 0xda;
        } else if (ch == 0xe2) {
            ch = 0xc2;
        } else if (ch == 0xea) {
            ch = 0xca;
        } else if (ch == 0xee) {
            ch = 0xce;
        } else if (ch == 0xf4) {
            ch = 0xd4;
        } else if (ch == 0xfb) {
            ch = 0xdb;
        } else if (ch == 0x9c) {
            ch = 0x8c;
        } else if (ch == 0xe7) {
            ch = 0xc7;
        } else if (ch == 0xf1) {
            ch = 0xd1;
        } else if (ch == 0xe6) {
            ch = 0xc6;
        } else if (ch == 0xe5) {
            ch = 0xc5;
        } else if (ch == 0xf8) {
            ch = 0xd8;
        }
        *str = ch;
        str++;
    }
}

// EVIDENCE: gives nicknameChars. Was vf5.
u8* OwnerInfo::getNicknameChars() { return nicknameChars; }

// EVIDENCE: gives nickname. Was vf4.
u16* OwnerInfo::getNickname() { return nickname; }
