// 0x0207a998..0x0207acdc (.text), 0x020e0c8c..0x020e0cf4 (.data): one translation unit, Thumb.
//
// The object behind data_020f3630, which NitroMain makes (func_0207ac4c): the console's owner settings, read once
// from OS_GetOwnerInfo. vf2/vf3 get and set the language (the game's numbering: 0 English, 2 French, 3 German,
// 4 Italian, 5 Spanish, 6 Chinese, 7 Japanese), vf4 gives the nickname as the firmware has it (UTF-16), vf5 as
// 8-bit characters (Latin-1 and the four Windows-1252 extras; '_' for the rest), upper-cased by vf8; vf6 and vf7 give
// the RTC's date and time. Its interface Unk_020f3630 has those slots pure; Unk_020e0cec_T under it keeps
// data_020f3630 pointing at the one object, as src/unk_0205cc9c.cpp's base does. The object's functions come in the
// reverse of their order here, then the copies of the inline functions its vtables need.
#include <nitro.h>

struct Unk_020f3630;
extern Unk_020f3630* data_020f3630;

// REVISIT: a class template only as src/unk_0205cc9c.cpp's base is one (for the order of its destructor copies).
template <class T>
struct Unk_020e0cec_T {
    Unk_020e0cec_T() { data_020f3630 = (T*)this; }
    virtual ~Unk_020e0cec_T() { data_020f3630 = 0; }
};

struct Unk_020f3630 : Unk_020e0cec_T<Unk_020f3630> {
    virtual u32 vf2() = 0;
    virtual void vf3(u32 language) = 0;
    virtual u16* vf4() = 0;
    virtual u8* vf5() = 0;
    virtual void vf6(u32* year, u32* month, u32* day) = 0;
    virtual void vf7(u32* hour, u32* minute, u32* second) = 0;
    virtual void vf8(u8* s) = 0;
};

struct Unk_020e0c94 : Unk_020f3630 {
    u32 unk_04;     // the language
    u16 unk_08[12]; // the nickname
    u8 unk_20[12];  // the nickname as 8-bit characters

    Unk_020e0c94();
    virtual ~Unk_020e0c94() {}
    virtual u32 vf2();
    virtual void vf3(u32 language);
    virtual u16* vf4();
    virtual u8* vf5();
    virtual void vf6(u32* year, u32* month, u32* day);
    virtual void vf7(u32* hour, u32* minute, u32* second);
    virtual void vf8(u8* s);
};

extern "C" void func_0207ac4c() { new Unk_020e0c94(); }

Unk_020e0c94::Unk_020e0c94() {
    OSOwnerInfo info;
    OS_GetOwnerInfo(&info);
    switch (info.language) {
    case OS_LANGUAGE_FRENCH:
        unk_04 = 2;
        break;
    case OS_LANGUAGE_GERMAN:
        unk_04 = 3;
        break;
    case OS_LANGUAGE_ITALIAN:
        unk_04 = 4;
        break;
    case OS_LANGUAGE_SPANISH:
        unk_04 = 5;
        break;
    case OS_LANGUAGE_CHINESE:
        unk_04 = 6;
        break;
    case OS_LANGUAGE_JAPANESE:
        unk_04 = 7;
        break;
    default:
        unk_04 = 0;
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
            unk_20[i] = c;
            unk_08[i] = info.nickName[i];
        }
    }
    unk_08[i] = 0;
    unk_20[i] = 0;
    vf8(unk_20);
}

u32 Unk_020e0c94::vf2() { return unk_04; }

void Unk_020e0c94::vf3(u32 language) { unk_04 = language; }

void Unk_020e0c94::vf6(u32* year, u32* month, u32* day) {
    RTCDate d;
    RTC_GetDate(&d);
    *year = d.year;
    *month = d.month;
    *day = d.day;
}

void Unk_020e0c94::vf7(u32* hour, u32* minute, u32* second) {
    RTCTime t;
    RTC_GetTime(&t);
    *hour = t.hour;
    *minute = t.minute;
    *second = t.second;
}

void Unk_020e0c94::vf8(u8* s) {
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

u8* Unk_020e0c94::vf5() { return unk_20; }

u16* Unk_020e0c94::vf4() { return unk_08; }
