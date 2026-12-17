// 0x020b00e8..0x020b0cb0 (.text), 0x020db480..0x020db504 (.rodata), 0x020e2e1c..0x020e2e84 (.data),
// 0x020ffd00..0x020ffd1c (.bss), __sinit 0x020d4194: one translation unit, Thumb code except where marked.
//
// The on-screen keyboard (OnScreenKeyboard, vtable 0x020e2e54; uiSpriteTable's makeKeyboard gives it): a node of the
// texts' tree (src/unk_0208a960.h) with 41 keys (KeyboardKey, vtable 0x020e2e34), each a node holding the text of
// its character; the layout (unk_144) is one of three strings of 41 characters (by the language: data_020e2e1c), the
// third the accented letters vf7 switches to. unk_140 is the node moved onto a key when it is pressed (shown for 10
// frames, unk_14C), unk_13C and the local nodes of ids 0x100..0x102 are the three other keys, unk_138 the text on the
// accent key.
// The functions are in the reverse of their order here. Names are placeholders except where the code shows what a
// thing is.
#include "unk_0208a960.h"
#include "unk_020ded30.h"

// ---- what the unit uses from elsewhere (dsd's names) ----

struct SoundEffectNames {
    u8 unk_00[0x28];
    Unk_02060e30_Name menuBack;  // See src/unk_0203ddb0.cpp ("MENU_BACK"). Was unk_28.
    Unk_02060e30_Name menuError;  // See src/unk_0203ddb0.cpp ("MENU_ERROR"). Was unk_2C.
    u8 unk_30[4];
    Unk_02060e30_Name menuKeypress;  // See src/unk_0203ddb0.cpp ("MENU_KEYPRESS"). Was unk_34.
    u8 unk_38[0x30];

    SoundEffectNames();
};
extern SoundEffectNames* soundEffectNames;

static inline SoundEffectNames* soundEffectNamesGetInstance() {
    if (soundEffectNames == 0) {
        soundEffectNames = new SoundEffectNames();
    }
    return soundEffectNames;
}

extern "C" {
u8* func_0208a398(char* s);
MenuNode* makeEntryNode(UiFactory* m, u32 kind, const Unk_Vec2& pos);
MenuNode* makeButton(UiFactory* m, u32 kind, u32 id, u32 keys, const Unk_Vec2& pos);
TextNode* makeText(UiFactory* m, const char* s, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);
// REVISIT: 0x0208f868 makes the counted pointer to the node from the text's (src/unk_0208e9e0.cpp); its real form is
// not known.
Unk_Ptr<MenuNode> func_0208f868(TextNode* p);
}

// ---- the unit ----

// A key: a node of 0x18 by 0x18 with the key's number as its id.
// REVISIT: defined in ARM code only because that gives the ROM's ARM destructors (0x020b00e8, 0x020b0108).
#include <nitro/code32.h>
// EVIDENCE: a key of the OnScreenKeyboard: a 0x18 by 0x18 MenuNode with the key's number as its id and the text of
//   its character. Was Unk_020b0130.
struct KeyboardKey : MenuNode {
    KeyboardKey(fx32 x, fx32 y, u32 id) : MenuNode(x, y, 0x18000, 0x18000, id) {
        selectSound = uiFactory->selectSound;
        moveSound = uiFactory->moveSound;
        keys = 0;
        unk_50 = 1;
        unk_51 = 1;
    }
    virtual ~KeyboardKey() {}
    virtual void activate();
};
#include <nitro/codereset.h>

// EVIDENCE: 41 keys laid out from "0123456789QWERTYUIOP..." or "...AZERTYUIOP..." by language (data_020e2e1c), a
//   third layout of accented letters; makeKeyboard makes it (callers: the name entry screens src/unk_020caeec.cpp,
//   src/unk_020d2f14.cpp, src/unk_ov003_0211c938.cpp). Was Unk_020aca90.
struct OnScreenKeyboard : MenuNode {
    Unk_Ptr<TextNode> unk_94[41];
    Unk_Ptr<TextNode> unk_138;
    Unk_Ptr<MenuNode> unk_13C;
    Unk_Ptr<MenuNode> unk_140;
    const u8* unk_144;
    u8 unk_148;
    s32 unk_14C;

    OnScreenKeyboard();
    virtual ~OnScreenKeyboard();
    virtual s32 update();
    virtual void setLanguage(s32 language);
    virtual void vf7();
    void func_020b020c(s32 language);
};

static const u8 data_020db480[] = "0123456789QWERTYUIOPASDFGHJKL'!ZXCVBNM,.?";
static const u8 data_020db4ac[] = "0123456789AZERTYUIOPQSDFGHJKLM!WXCVBN',.?";
static const u8 data_020db4d8[] = "          \xc1\xc0\xc2\xc4\xc9\xc8\xca\xcb  \xcd\xcc\xce\xcf\xd3\xd2\xd4\xd6   "
                                  "\xda\xd9\xdb\xdc\xc7\xd1\xdf\xbf\xa1 ";

static const u8* data_020e2e1c[] = {data_020db480, data_020db480, data_020db4ac,
                                    data_020db480, data_020db4ac, data_020db480};

// REVISIT: this order of definition gives the ROM's order of the .bss items and of their initialisation.
static Unk_Vec2 data_020ffd14(0xcc000, 0x1e000);
static u8 data_020ffd00;
static Unk_Vec2 data_020ffd0c(0x1a000, 0x72000);
static Unk_Vec2 data_020ffd04(0x48000, 0x72000);

OnScreenKeyboard::OnScreenKeyboard() : MenuNode(0, 0, 0, 0, 0), unk_140(0) {
    unk_144 = data_020db480;
    unk_148 = 0;
    unk_14C = 0;
    func_020b020c(0);
    data_020ffd00 = 0;
}

OnScreenKeyboard::~OnScreenKeyboard() {
    unk_138 = 0;
    unk_13C = 0;
    unk_140 = 0;
    for (u32 i = 0; i < 41; i++) {
        unk_94[i] = 0;
    }
}

s32 OnScreenKeyboard::update() {
    if (unk_14C > 0) {
        unk_14C--;
        if (unk_14C <= 0) {
            unk_14C = 0;
            unk_140->setVisible(0);
        }
    }
    return MenuNode::update();
}

// EVIDENCE: takes the layout of the language (data_020e2e1c[language]) and sets each key's text from it; makeKeyboard
//   calls it with the language. Was vf6.
void OnScreenKeyboard::setLanguage(s32 language) {
    if (language >= 0 && language <= 6) {
        unk_144 = data_020e2e1c[language];
        if (unk_148 != 0) {
            char s[2];
            s[1] = 0;
            for (u32 i = 0; i < 41; i++) {
                s[0] = unk_144[i];
                unk_94[i]->setText(s);
            }
            if (unk_144 == data_020db4d8) {
                unk_138->setText("A 1");
            } else {
                unk_138->setText("\xc4 \xca");
            }
        }
    }
}

void OnScreenKeyboard::vf7() {
    if (unk_144 == data_020db4d8) {
        unk_144 = data_020e2e1c[data_020ffbe0->unk_00];
    } else {
        unk_144 = data_020db4d8;
    }
    char s[2];
    s[1] = 0;
    for (u32 i = 0; i < 41; i++) {
        s[0] = unk_144[i];
        unk_94[i]->setText(s);
    }
    if (unk_144 == data_020db4d8) {
        unk_138->setText("A 1");
    } else {
        unk_138->setText("\xc4 \xca");
    }
}

extern "C" u8 func_020b07c0(OnScreenKeyboard* p, s32 key) { return p->unk_144[key]; }

// Every character of s (made upper case) that is on no layout becomes '?'.
extern "C" void func_020b0750(char* s) {
    func_0208a398(s);
    u32 n = func_0208a390(s);
    for (u32 i = 0; i < n; i++) {
        BOOL found = FALSE;
        for (u32 j = 0; j < 41; j++) {
            if (data_020db480[j] == (u8)s[i]) {
                found = TRUE;
                break;
            }
        }
        if (!found) {
            for (u32 j = 0; j < 41; j++) {
                if (data_020db4d8[j] == (u8)s[i]) {
                    found = TRUE;
                    break;
                }
            }
        }
        if (!found) {
            s[i] = '?';
        }
    }
}

extern "C" void func_020b06f4(OnScreenKeyboard* p, int v) {
    SoundEffectNames* sfx = soundEffectNamesGetInstance();
    data_020ffd00 = v;
    if (v != 0) {
        p->unk_13C->selectSound = sfx->menuError;
    } else {
        p->unk_13C->selectSound = sfx->menuKeypress;
    }
}

#include <nitro/code32.h>
// REVISIT: the counted pointer to the node from a key's (ARM); its real form is not known (see func_0208f868).
Unk_Ptr<MenuNode> func_020b06d8(KeyboardKey* p) { return Unk_Ptr<MenuNode>(p); }
#include <nitro/codereset.h>

void OnScreenKeyboard::func_020b020c(s32 language) {
    // REVISIT: declared first and set after the sound object only because that gives the ROM's stack slots.
    Unk_02060e30_Name* s34;
    UiFactory* m = uiFactory;
    SoundEffectNames* sfx = soundEffectNamesGetInstance();
    s34 = &sfx->menuKeypress;
    setLanguage(language);
    Unk_Vec2 pos(0xc000, 0x1e000);
    unk_140 = makeEntryNode(m, 126, pos);
    unk_140->setVisible(0);
    addChild(unk_140);
    for (u32 i = 0; i < 41; i++) {
        char s[2];
        s[1] = 0;
        s[0] = unk_144[i];
        unk_94[i] = makeText(m, s, 0x8000, 0x9000, 0, 1, 1, 0xfc000);
        Unk_Ptr<KeyboardKey> key(new KeyboardKey(pos.x, pos.y, i));
        key->addChild(func_0208f868(unk_94[i].ptr));
        addChild(func_020b06d8(key.ptr));
        pos.x += 0x13000;
        if (i == 9) {
            pos.x = 0x15000;
            pos.y += 0x14000;
        } else if (i == 19) {
            pos.x = 0x1f000;
            pos.y += 0x14000;
        } else if (i == 29) {
            pos.x = 0x15000;
            pos.y += 0x14000;
        }
    }
    Unk_Ptr<MenuNode> n(makeButton(m, 127, 0x102, 0, data_020ffd14));
    n->selectSound = sfx->menuBack;
    addChild(n);
    unk_13C = makeButton(m, 128, 0x100, 0, data_020ffd04);
    unk_13C->selectSound = *s34;
    addChild(unk_13C);
    n = makeButton(m, 129, 0x101, 0, data_020ffd0c);
    n->selectSound = *s34;
    unk_138 = makeText(m, "\xc4 \xca", 0x6000, 0xe000, 0, 0, 0, 0xfc000);
    n->addChild(func_0208f868(unk_138.ptr));
    addChild(n);
    unk_148 = 1;
}

void KeyboardKey::activate() {
    SoundEffectNames* sfx = soundEffectNamesGetInstance();
    u8 locked = data_020ffd00;
    if (locked == 0 && selectSound.id >= 0 && uiFactory->soundsOn != 0) {
        for (int i = 0; i < selectSoundCount; i++) {
            soundSystem->play(selectSound);
        }
    } else if (locked != 0 && selectSound.id >= 0 && uiFactory->soundsOn != 0) {
        for (int i = 0; i < selectSoundCount; i++) {
            soundSystem->play(sfx->menuError);
        }
    }
    setState(3);
    MenuNode* p = parent;
    if (p != 0) {
        // REVISIT: the second test of the parent is in the ROM; a checked cast of the original's, not known.
        OnScreenKeyboard* kb = (OnScreenKeyboard*)p;
        if (kb != 0) {
            kb->unk_140->setPos(pos.x, pos.y);
            kb->unk_140->setVisible(1);
            kb->unk_14C = 10;
        }
    }
}

// REVISIT: an unused function (the link drops it) only because it gives the ROM's order of the two strings ("A 1"
// first); the functions are compiled in the reverse of their order here and the strings pooled as they are met, so
// something compiled before the keyboard's build function used "A 1". What it was is not known.
static const char* func_020b00e8_unused() { return "A 1"; }
