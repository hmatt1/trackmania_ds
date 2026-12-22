// 0x020b00e8..0x020b0cb0 (.text), 0x020db480..0x020db504 (.rodata), 0x020e2e1c..0x020e2e84 (.data),
// 0x020ffd00..0x020ffd1c (.bss), __sinit 0x020d4194: one translation unit, Thumb code except where marked.
//
// The on-screen keyboard (OnScreenKeyboard, vtable 0x020e2e54; uiSpriteTable's makeKeyboard gives it): a node of the
// texts' tree (src/menus/ui_nodes.h) with 41 keys (KeyboardKey, vtable 0x020e2e34), each a node holding the text of
// its character; the layout (layout) is one of three strings of 41 characters (by the language: keyLayoutsByLanguage), the
// third the accented letters toggleAccents switches to. pressMarker is the node moved onto a key when it is pressed
// (shown for 10 frames, markerFrames), spaceKey and the local nodes of ids 0x100..0x102 are the three other keys,
// accentKeyText the text on the accent key.
// The functions are in the reverse of their order here. Names are placeholders except where the code shows what a
// thing is.
#include "menus/ui_nodes.h"
#include "sound_system.h"

// ---- what the unit uses from elsewhere (dsd's names) ----

struct SoundEffectNames {
    u8 unk_00[0x28];
    SoundNameId menuBack;  // See src/sound/sound_effect_names.cpp ("MENU_BACK"). Was unk_28.
    SoundNameId menuError;  // See src/sound/sound_effect_names.cpp ("MENU_ERROR"). Was unk_2C.
    u8 unk_30[4];
    SoundNameId menuKeypress;  // See src/sound/sound_effect_names.cpp ("MENU_KEYPRESS"). Was unk_34.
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
u8* toUpperLatin1(char* str);
MenuNode* makeEntryNode(UiFactory* self, u32 kind, const FxVec2& pos);
MenuNode* makeButton(UiFactory* self, u32 kind, u32 id, u32 keys, const FxVec2& pos);
TextNode* makeText(UiFactory* self, const char* text, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);
// NOTE: 0x0208f868 (toNodePtr): see the REVISIT at PtrFrom in src/menus/ui_nodes.h.
Ptr<MenuNode> toNodePtr(TextNode* text);
}

// ---- the unit ----

// A key: a node of 0x18 by 0x18 with the key's number as its id.
// REVISIT: defined in ARM code only because that gives the ROM's ARM destructors (0x020b00e8, 0x020b0108).
#include <nitro/code32.h>
// EVIDENCE: a key of the OnScreenKeyboard: a 0x18 by 0x18 MenuNode with the key's number as its id and the text of
//   its character. Was Unk_020b0130.
struct KeyboardKey : MenuNode {
    KeyboardKey(fx32 x, fx32 y, u32 id_) : MenuNode(x, y, 0x18000, 0x18000, id_) {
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

// EVIDENCE: 41 keys laid out from "0123456789QWERTYUIOP..." or "...AZERTYUIOP..." by language (keyLayoutsByLanguage), a
//   third layout of accented letters; makeKeyboard makes it (callers: the name entry screens src/menus/file_name_entry_screen.cpp,
//   src/menus/share_name_entry_screen.cpp, src/overlay3/name_entry.cpp). Was Unk_020aca90.
struct OnScreenKeyboard : MenuNode {
    Ptr<TextNode> keyTexts[41];  // EVIDENCE: each key's character text (set from layout). Was unk_94.
    Ptr<TextNode> accentKeyText;  // EVIDENCE: the text on key 0x101: "A 1" on the accented layout, else an accented one. Was unk_138.
    Ptr<MenuNode> spaceKey;  // EVIDENCE: the button of id 0x100 (the name screens type a space for it); keyboardSetLocked gives it the error sound. Was unk_13C.
    Ptr<MenuNode> pressMarker;  // EVIDENCE: the entry node KeyboardKey::activate moves onto the key pressed and shows. Was unk_140.
    const u8* layout;  // EVIDENCE: the 41 characters of the keys (by language, or the accented ones). Was unk_144.
    u8 built;  // EVIDENCE: set at the end of buildKeys; setLanguage sets the keys' texts only then. Was unk_148.
    s32 markerFrames;  // EVIDENCE: frames left before update hides pressMarker (10 from activate). Was unk_14C.

    OnScreenKeyboard();
    virtual ~OnScreenKeyboard();
    virtual s32 update();
    virtual void setLanguage(s32 language);
    virtual void toggleAccents();
    void buildKeys(s32 language);
};

// EVIDENCE: the 41 key characters "0123456789QWERTYUIOP..."; keyLayoutsByLanguage gives it for gb, us, it, es;
//   OnScreenKeyboard's constructor starts with it. Was data_020db480.
static const u8 qwertyKeyLayout[] = "0123456789QWERTYUIOPASDFGHJKL'!ZXCVBNM,.?";
// EVIDENCE: the 41 key characters "0123456789AZERTYUIOP..."; keyLayoutsByLanguage gives it for fr and de (languages 2
//   and 4). Was data_020db4ac.
static const u8 azertyKeyLayout[] = "0123456789AZERTYUIOPQSDFGHJKLM!WXCVBN',.?";
// EVIDENCE: the accented letters' layout toggleAccents switches the keys to (and back from). Was data_020db4d8.
static const u8 accentKeyLayout[] = "          \xc1\xc0\xc2\xc4\xc9\xc8\xca\xcb  \xcd\xcc\xce\xcf\xd3\xd2\xd4\xd6   "
                                  "\xda\xd9\xdb\xdc\xc7\xd1\xdf\xbf\xa1 ";

// EVIDENCE: the keys' layout by the text language (textTable->language, gb us fr it de es): setLanguage and
//   toggleAccents index it. Was data_020e2e1c.
static const u8* keyLayoutsByLanguage[] = {qwertyKeyLayout, qwertyKeyLayout, azertyKeyLayout,
                                           qwertyKeyLayout, azertyKeyLayout, qwertyKeyLayout};

// REVISIT: this order of definition gives the ROM's order of the .bss items and of their initialisation.
// EVIDENCE: where buildKeys puts the button of id 0x102 (the name screens take a character off for it; menuBack
//   sound). Was data_020ffd14.
static FxVec2 deleteKeyPos(0xcc000, 0x1e000);
// EVIDENCE: set by keyboardSetLocked; KeyboardKey::activate plays the error sound instead while set. Was
//   data_020ffd00.
static u8 keyboardLocked;
// EVIDENCE: where buildKeys puts the button of id 0x101 (the accent key, accentKeyText on it). Was data_020ffd0c.
static FxVec2 accentKeyPos(0x1a000, 0x72000);
// EVIDENCE: where buildKeys puts the button of id 0x100 (spaceKey). Was data_020ffd04.
static FxVec2 spaceKeyPos(0x48000, 0x72000);

OnScreenKeyboard::OnScreenKeyboard() : MenuNode(0, 0, 0, 0, 0), pressMarker(0) {
    layout = qwertyKeyLayout;
    built = 0;
    markerFrames = 0;
    buildKeys(0);
    keyboardLocked = 0;
}

OnScreenKeyboard::~OnScreenKeyboard() {
    accentKeyText = 0;
    spaceKey = 0;
    pressMarker = 0;
    for (u32 i = 0; i < 41; i++) {
        keyTexts[i] = 0;
    }
}

s32 OnScreenKeyboard::update() {
    if (markerFrames > 0) {
        markerFrames--;
        if (markerFrames <= 0) {
            markerFrames = 0;
            pressMarker->setVisible(0);
        }
    }
    return MenuNode::update();
}

// EVIDENCE: takes the layout of the language (keyLayoutsByLanguage[language]) and sets each key's text from it; makeKeyboard
//   calls it with the language. Was vf6.
void OnScreenKeyboard::setLanguage(s32 language) {
    if (language >= 0 && language <= 6) {
        layout = keyLayoutsByLanguage[language];
        if (built != 0) {
            char str[2];
            str[1] = 0;
            for (u32 i = 0; i < 41; i++) {
                str[0] = layout[i];
                keyTexts[i]->setText(str);
            }
            if (layout == accentKeyLayout) {
                accentKeyText->setText("A 1");
            } else {
                accentKeyText->setText("\xc4 \xca");
            }
        }
    }
}

// EVIDENCE: switches layout between the language's and the accented letters and sets the keys' texts; the name
//   entry screens call it for key 0x101. Was vf7.
void OnScreenKeyboard::toggleAccents() {
    if (layout == accentKeyLayout) {
        layout = keyLayoutsByLanguage[textTable->language];
    } else {
        layout = accentKeyLayout;
    }
    char str[2];
    str[1] = 0;
    for (u32 i = 0; i < 41; i++) {
        str[0] = layout[i];
        keyTexts[i]->setText(str);
    }
    if (layout == accentKeyLayout) {
        accentKeyText->setText("A 1");
    } else {
        accentKeyText->setText("\xc4 \xca");
    }
}

// EVIDENCE: layout[key]: the name entry screens type the character of the key the menu returns. Was func_020b07c0.
extern "C" u8 keyboardGetChar(OnScreenKeyboard* self, s32 key) { return self->layout[key]; }

// Every character of text (made upper case) that is on no layout becomes '?'.
// EVIDENCE: as above; the lobby and the track receiving screens pass received names through it before showing them.
//   Was func_020b0750.
extern "C" void keyboardFilterText(char* text) {
    toUpperLatin1(text);
    u32 n = stringLength(text);
    for (u32 i = 0; i < n; i++) {
        BOOL found = FALSE;
        for (u32 j = 0; j < 41; j++) {
            if (qwertyKeyLayout[j] == (u8)text[i]) {
                found = TRUE;
                break;
            }
        }
        if (!found) {
            for (u32 j = 0; j < 41; j++) {
                if (accentKeyLayout[j] == (u8)text[i]) {
                    found = TRUE;
                    break;
                }
            }
        }
        if (!found) {
            text[i] = '?';
        }
    }
}

// EVIDENCE: sets keyboardLocked (keys then play the error sound), and the space key's sound; the name entry screens
//   lock at the most characters and unlock when one is deleted. Was func_020b06f4.
extern "C" void keyboardSetLocked(OnScreenKeyboard* self, int keyboardLocked_) {
    SoundEffectNames* sfx = soundEffectNamesGetInstance();
    keyboardLocked = keyboardLocked_;
    if (keyboardLocked_ != 0) {
        self->spaceKey->selectSound = sfx->menuError;
    } else {
        self->spaceKey->selectSound = sfx->menuKeypress;
    }
}

#include <nitro/code32.h>
// REVISIT: the counted pointer to the node from a key's (ARM); its real form is not known (see toNodePtr).
// EVIDENCE: Ptr<MenuNode>(key) for a KeyboardKey, as toNodePtr for a text node; makeKeys adds each key with it.
//   Was func_020b06d8.
Ptr<MenuNode> keyNodePtr(KeyboardKey* key) { return Ptr<MenuNode>(key); }
#include <nitro/codereset.h>

// EVIDENCE: makes the pressMarker, the 41 KeyboardKeys in four rows with their texts, and the back (0x102), space
//   (0x100) and accent (0x101) buttons; the constructor calls it. Was func_020b020c.
void OnScreenKeyboard::buildKeys(s32 language) {
    // REVISIT: declared first and set after the sound object only because that gives the ROM's stack slots.
    SoundNameId* keypressName;
    UiFactory* uiFactory_ = uiFactory;
    SoundEffectNames* sfx = soundEffectNamesGetInstance();
    keypressName = &sfx->menuKeypress;
    setLanguage(language);
    FxVec2 pos_(0xc000, 0x1e000);
    pressMarker = makeEntryNode(uiFactory_, 126, pos_);
    pressMarker->setVisible(0);
    addChild(pressMarker);
    for (u32 i = 0; i < 41; i++) {
        char str[2];
        str[1] = 0;
        str[0] = layout[i];
        keyTexts[i] = makeText(uiFactory_, str, 0x8000, 0x9000, 0, 1, 1, 0xfc000);
        Ptr<KeyboardKey> key(new KeyboardKey(pos_.x, pos_.y, i));
        key->addChild(toNodePtr(keyTexts[i].ptr));
        addChild(keyNodePtr(key.ptr));
        pos_.x += 0x13000;
        if (i == 9) {
            pos_.x = 0x15000;
            pos_.y += 0x14000;
        } else if (i == 19) {
            pos_.x = 0x1f000;
            pos_.y += 0x14000;
        } else if (i == 29) {
            pos_.x = 0x15000;
            pos_.y += 0x14000;
        }
    }
    Ptr<MenuNode> n(makeButton(uiFactory_, 127, 0x102, 0, deleteKeyPos));
    n->selectSound = sfx->menuBack;
    addChild(n);
    spaceKey = makeButton(uiFactory_, 128, 0x100, 0, spaceKeyPos);
    spaceKey->selectSound = *keypressName;
    addChild(spaceKey);
    n = makeButton(uiFactory_, 129, 0x101, 0, accentKeyPos);
    n->selectSound = *keypressName;
    accentKeyText = makeText(uiFactory_, "\xc4 \xca", 0x6000, 0xe000, 0, 0, 0, 0xfc000);
    n->addChild(toNodePtr(accentKeyText.ptr));
    addChild(n);
    built = 1;
}

void KeyboardKey::activate() {
    SoundEffectNames* sfx = soundEffectNamesGetInstance();
    u8 locked = keyboardLocked;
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
    MenuNode* parent_ = parent;
    if (parent_ != 0) {
        // REVISIT: the second test of the parent is in the ROM; a checked cast of the original's, not known.
        OnScreenKeyboard* kb = (OnScreenKeyboard*)parent_;
        if (kb != 0) {
            kb->pressMarker->setPos(pos.x, pos.y);
            kb->pressMarker->setVisible(1);
            kb->markerFrames = 10;
        }
    }
}

// REVISIT: an unused function (the link drops it) only because it gives the ROM's order of the two strings ("A 1"
// first); the functions are compiled in the reverse of their order here and the strings pooled as they are met, so
// something compiled before the keyboard's build function used "A 1". What it was is not known.
// Was func_020b00e8_unused: KeyboardKey::~KeyboardKey neighborhood stand-in — returns the string "A 1".
static const char* KeyboardKey_unused() { return "A 1"; }

