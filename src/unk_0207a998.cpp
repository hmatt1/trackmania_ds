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
    virtual void toUpperCase(u8* s) = 0;  // EVIDENCE: see OwnerInfo. Was vf8.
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
    virtual void setLanguage(u32 language);
    virtual u16* getNickname();
    virtual u8* getNicknameChars();
    virtual void getDate(u32* year, u32* month, u32* day);
    virtual void getTime(u32* hour, u32* minute, u32* second);
    virtual void toUpperCase(u8* s);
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
            u16 c = info.nickName[i];
            if (c < 0x20 || c >= 0x100) {
                if (c == 0x152) {
                    c = 0x8c;
                } else if (c == 0x153) {
                    c = 0x9c;
                } else if (c == 0x20ac) {
                    c = 0x80;
                } else if (c == 0x2122) {
                    c = 0x99;
                } else {
                    c = '_';
                }
            }
            nicknameChars[i] = c;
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
void OwnerInfo::setLanguage(u32 language) { this->language = language; }

// EVIDENCE: RTC_GetDate's year, month, day. Was vf6.
void OwnerInfo::getDate(u32* year, u32* month, u32* day) {
    RTCDate d;
    RTC_GetDate(&d);
    *year = d.year;
    *month = d.month;
    *day = d.day;
}

// EVIDENCE: RTC_GetTime's hour, minute, second. Was vf7.
void OwnerInfo::getTime(u32* hour, u32* minute, u32* second) {
    RTCTime t;
    RTC_GetTime(&t);
    *hour = t.hour;
    *minute = t.minute;
    *second = t.second;
}

// EVIDENCE: upper-cases a nul-ended 8-bit string in place ('a'..'z' and the accented Latin-1 letters). Was vf8.
void OwnerInfo::toUpperCase(u8* s) {
    while (*s != 0) {
        u8 c = *s;
        if (c >= 'a' && c <= 'z') {
            c -= 'a' - 'A';
        } else if (c == 0xe4) {
            c = 0xc4;
        } else if (c == 0xeb) {
            c = 0xcb;
        } else if (c == 0xef) {
            c = 0xcf;
        } else if (c == 0xf6) {
            c = 0xd6;
        } else if (c == 0xfc) {
            c = 0xdc;
        } else if (c == 0xe0) {
            c = 0xc0;
        } else if (c == 0xe8) {
            c = 0xc8;
        } else if (c == 0xec) {
            c = 0xcc;
        } else if (c == 0xf2) {
            c = 0xd2;
        } else if (c == 0xf9) {
            c = 0xd9;
        } else if (c == 0xe1) {
            c = 0xc1;
        } else if (c == 0xe9) {
            c = 0xc9;
        } else if (c == 0xed) {
            c = 0xcd;
        } else if (c == 0xf3) {
            c = 0xd3;
        } else if (c == 0xfa) {
            c = 0xda;
        } else if (c == 0xe2) {
            c = 0xc2;
        } else if (c == 0xea) {
            c = 0xca;
        } else if (c == 0xee) {
            c = 0xce;
        } else if (c == 0xf4) {
            c = 0xd4;
        } else if (c == 0xfb) {
            c = 0xdb;
        } else if (c == 0x9c) {
            c = 0x8c;
        } else if (c == 0xe7) {
            c = 0xc7;
        } else if (c == 0xf1) {
            c = 0xd1;
        } else if (c == 0xe6) {
            c = 0xc6;
        } else if (c == 0xe5) {
            c = 0xc5;
        } else if (c == 0xf8) {
            c = 0xd8;
        }
        *s = c;
        s++;
    }
}

// EVIDENCE: gives nicknameChars. Was vf5.
u8* OwnerInfo::getNicknameChars() { return nicknameChars; }

// EVIDENCE: gives nickname. Was vf4.
u16* OwnerInfo::getNickname() { return nickname; }
