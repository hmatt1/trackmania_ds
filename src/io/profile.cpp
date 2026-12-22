// 0x020af860..0x020b00e8 (.text), 0x020e2dfc..0x020e2e20 (.data): one translation unit, all ARM code.
//
// Profile, the first of the objects of the save tables (src/io/save_tables.h; SaveTables's constructor makes
// three): flags, small numbers and nine texts of up to 10 characters. vf2 sets the defaults, vf3 reads the fields,
// vf4 writes them, vf5 gives 22; the setters mark the object changed (unk_04). The functions come in the reverse of
// their order here.
// Names are placeholders except where the code shows what a thing is.
#include <nitro/types.h>
#include <string.h>

#include "save_tables.h"

// ---- what the unit uses from elsewhere (dsd's names) ----

extern "C" {
u32 stringLength(const char* str);
int compareStrings(const char* a, const char* b);
void copyString(char* dst, const char* src);
// The buffer vf3's texts are read into. Not this file's: the link order puts it in src/io/save_tables_load.cpp's .bss
// (picked there, see that file), between saveTables and cardBackup.
extern char saveTextBuffer[11];
}

// ---- the unit ----

// The element of the array of 162 that UiSpriteTable's constructor makes (0x020af838; src/unk_020aa68c.cpp's range).
// SpriteEntry: a cell resource, a size and the cells of four states (fields match UiSpriteEntry in src/menus/ui_nodes.h).
// Was Unk_020af860: symbols.txt kept the constructor/destructor mangled names _ZN12Unk_020af860C1Ev/D1Ev at fixed
// addresses, and MWCC will not define a constructor through a typedef alias, so the alias trick cannot rename it.
struct SpriteEntry {
    s32 unk_00;
    SpriteEntry();
};

extern "C" {
void profileSetCarSkin(Profile* self, u32 environment, s32 skin);
u32 profileGetCarSkins(Profile* self);
s32 profileGetCarSkin(Profile* self, u32 environment);
void profileSetUnk90(Profile* self, u8 v);
void profileSetHotSeatName(Profile* self, u32 playerIndex, const char* name);
void profileSetName(Profile* self, const char* name);
void profileSetInUse(Profile* self, u8 inUse);
void profileSetSoundMode(Profile* self, s32 soundMode);
void profileSetShowOpponentNames(Profile* self, u8 showOpponentNames);
void profileSetCamera(Profile* self, u32 environment, s32 cameraChoice);
void profileSetRumble(Profile* self, u8 rumble);
void profileSetRightHanded(Profile* self, u8 rightHanded);
void profileSetLanguage(Profile* self, s32 language);
}

#include <nitro/code32.h>

Profile::Profile() {
    reset();
}

// Out of line: its copies (D0, then D1) come just before the constructor.
Profile::~Profile() {}

void Profile::reset() {
    unk_06 = 1;
    language = -1;
    rightHanded = 1;
    unk_0D = 1;
    unk_0E = 0;
    rumble = 1;
    mainOnTop = 1;
    for (int i = 0; i < 3; i++) {
        cameras[i] = 0;
    }
    unk_20 = 1;
    unk_21 = 1;
    showOpponentNames = 1;
    menuMusic = 1;
    menuSounds = 1;
    raceMusic = 1;
    raceSounds = 1;
    ambient = 1;
    soundMode = 0;
    inUse = 0;
    name[0] = 0;
    unk_90 = 1;
    for (int i = 0; i < 8; i++) {
        hotSeatNames[i][0] = 0;
    }
    unk_94 = 0;
    for (int i = 0; i < 3; i++) {
        carSkins[i] = 0;
    }
    carSkins[0] = 2;
    nextTimeOfDay = 0;
    dirty = 1;
}

// Reads a text written by writeSaveText into the buffer.
// REVISIT: as writeSaveText, kept out of line by the pragma.
#pragma auto_inline off
// EVIDENCE: readSaveText: reads what writeSaveText writes (4-bit length, 10 characters) into the buffer. Was
//   func_020aff40.
static char* readSaveText(SaveReader* self) {
    u32 n = self->readBits(4);
    if (n > 10) {
        n = 10;
    }
    u32 i = 0;
    char* saveTextBuffer_ = saveTextBuffer;
    for (; i < 10; i++) {
        *saveTextBuffer_++ = self->readBits(8);
    }
    saveTextBuffer[n] = 0;
    return saveTextBuffer;
}
#pragma auto_inline reset

void Profile::load(SaveReader* reader) {
    unk_06 = reader->readBits(1) ? 1 : 0;
    language = reader->readBits(3);
    if (language == 7) {
        language = -1;
    }
    rightHanded = reader->readBits(1) ? 1 : 0;
    unk_0D = reader->readBits(1) ? 1 : 0;
    unk_0E = reader->readBits(1) ? 1 : 0;
    rumble = reader->readBits(1) ? 1 : 0;
    mainOnTop = reader->readBits(1) ? 1 : 0;
    for (int i = 0; i < 3; i++) {
        cameras[i] = reader->readBits(2);
    }
    unk_20 = reader->readBits(1) ? 1 : 0;
    unk_21 = reader->readBits(1) ? 1 : 0;
    showOpponentNames = reader->readBits(1) ? 1 : 0;
    menuMusic = reader->readBits(1) ? 1 : 0;
    menuSounds = reader->readBits(1) ? 1 : 0;
    raceMusic = reader->readBits(1) ? 1 : 0;
    soundMode = reader->readBits(2);
    if (soundMode == 3) {
        soundMode = 0;
    }
    inUse = reader->readBits(1) ? 1 : 0;
    copyString(name, readSaveText(reader));
    unk_90 = reader->readBits(1) ? 1 : 0;
    for (int i = 0; i < 8; i++) {
        copyString(hotSeatNames[i], readSaveText(reader));
    }
    unk_94 = reader->readBits(7);
    for (int i = 0; i < 3; i++) {
        carSkins[i] = reader->readBits(4);
    }
    nextTimeOfDay = reader->readBits(3);
}

// Writes a text: its length in 4 bits, then 10 characters, spaces after the text.
// REVISIT: the ROM calls it from save; without the pragma the compiler inlines it there.
#pragma auto_inline off
// EVIDENCE: writeSaveText: writes a text: its length in 4 bits, then 10 characters (spaces after the text). Was
//   func_020afc2c.
static void writeSaveText(SaveWriter* self, const char* text) {
    s32 n = stringLength(text);
    self->writeByteBits(n, 4);
    for (u32 i = 0; i < n; i++) {
        self->writeByteBits(text[i], 8);
    }
    for (; n < 10; n++) {
        self->writeByteBits(' ', 8);
    }
}
#pragma auto_inline reset

void Profile::save(SaveWriter* writer) {
    writer->writeByteBits(unk_06, 1);
    s32 language_ = language;
    if (language_ == -1) {
        language_ = 7;
    }
    writer->writeByteBits(language_, 3);
    writer->writeByteBits(rightHanded, 1);
    writer->writeByteBits(unk_0D, 1);
    writer->writeByteBits(unk_0E, 1);
    writer->writeByteBits(rumble, 1);
    writer->writeByteBits(mainOnTop, 1);
    for (int i = 0; i < 3; i++) {
        writer->writeByteBits(cameras[i], 2);
    }
    writer->writeByteBits(unk_20, 1);
    writer->writeByteBits(unk_21, 1);
    writer->writeByteBits(showOpponentNames, 1);
    writer->writeByteBits(menuMusic, 1);
    writer->writeByteBits(menuSounds, 1);
    writer->writeByteBits(raceMusic, 1);
    writer->writeByteBits(soundMode, 2);
    writer->writeByteBits(inUse, 1);
    writeSaveText(writer, name);
    writer->writeByteBits(unk_90, 1);
    for (int i = 0; i < 8; i++) {
        writeSaveText(writer, hotSeatNames[i]);
    }
    writer->writeByteBits(unk_94, 7);
    for (int i = 0; i < 3; i++) {
        writer->writeByteBits(carSkins[i], 4);
    }
    writer->writeByteBits(nextTimeOfDay, 3);
}

// EVIDENCE: profileSetLanguage: sets language (the language select, the profile screens). Was func_020afa38.
void profileSetLanguage(Profile* self, s32 language) {
    if (self->language != language) {
        self->dirty = 1;
        self->language = language;
    }
}

// EVIDENCE: profileSetRightHanded: ControlOptionsScreen's hand choice. Was func_020afa20.
void profileSetRightHanded(Profile* self, u8 rightHanded) {
    if (self->rightHanded != rightHanded) {
        self->dirty = 1;
        self->rightHanded = rightHanded;
    }
}

// EVIDENCE: profileSetRumble: ControlOptionsScreen's rumble choice. Was func_020afa08.
void profileSetRumble(Profile* self, u8 rumble) {
    if (self->rumble != rumble) {
        self->dirty = 1;
        self->rumble = rumble;
    }
}

// EVIDENCE: profileSetCamera: DisplayOptionsScreen's camera choice per environment; the race's camera switch. Was
//   func_020af9ec.
void profileSetCamera(Profile* self, u32 environment, s32 cameraChoice) {
    if (self->cameras[environment] != cameraChoice) {
        self->dirty = 1;
        self->cameras[environment] = cameraChoice;
    }
}

// EVIDENCE: profileSetShowOpponentNames: DisplayOptionsScreen's "OpponentNamesPrefix" choice. Was func_020af9d4.
void profileSetShowOpponentNames(Profile* self, u8 showOpponentNames) {
    if (self->showOpponentNames != showOpponentNames) {
        self->dirty = 1;
        self->showOpponentNames = showOpponentNames;
    }
}

// EVIDENCE: profileSetSoundMode: SoundOptionsScreen's "SoundModePrefix" choice. Was func_020af9bc.
void profileSetSoundMode(Profile* self, s32 soundMode) {
    if (self->soundMode != soundMode) {
        self->dirty = 1;
        self->soundMode = soundMode;
    }
}

// EVIDENCE: profileSetInUse: set when the name entry stored a new profile's name (NameEntryScreen, the profile
//   screens). Was func_020af9a4.
void profileSetInUse(Profile* self, u8 inUse) {
    if (self->inUse != inUse) {
        self->dirty = 1;
        self->inUse = inUse;
    }
}

// EVIDENCE: profileSetName: the name entry's name (up to 10 characters); DeleteDataScreen clears it. Was
//   func_020af948.
void profileSetName(Profile* self, const char* name) {
    u32 n = stringLength(name);
    if (compareStrings(self->name, name) != 0) {
        self->dirty = 1;
        if (n > 10) {
            n = 10;
        }
        memcpy(self->name, name, n);
        self->name[n] = 0;
    }
}

// EVIDENCE: profileSetHotSeatName: a hot seat player's name (HotSeatPlayersScreen, HotSeatSetupScreen). Was
//   func_020af8cc.
void profileSetHotSeatName(Profile* self, u32 playerIndex, const char* name) {
    u32 n = stringLength(name);
    if (compareStrings(self->hotSeatNames[playerIndex], name) != 0) {
        self->dirty = 1;
        if (n > 10) {
            n = 10;
        }
        memcpy(self->hotSeatNames[playerIndex], name, n);
        self->hotSeatNames[playerIndex][n] = 0;
    }
}

// NOTE: sets unk_90 (DeleteDataScreen, after resetting a profile); what unk_90 is is not known.
// Was func_020af8b4.
void profileSetUnk90(Profile* self, u8 v) {
    if (self->unk_90 != v) {
        self->dirty = 1;
        self->unk_90 = v;
    }
}

// EVIDENCE: profileGetCarSkin: an environment's car skin (VehicleSelectScreen, raceSetupSetRace). Was func_020af8a8.
s32 profileGetCarSkin(Profile* self, u32 environment) {
    return self->carSkins[environment];
}

// EVIDENCE: profileGetCarSkins: the three car skins packed a byte each; the network game's playerCars. Was
//   func_020af890.
u32 profileGetCarSkins(Profile* self) {
    return self->carSkins[0] | (self->carSkins[1] << 8) | (self->carSkins[2] << 16);
}

// EVIDENCE: profileSetCarSkin: VehicleSelectScreen's choice. Was func_020af874.
void profileSetCarSkin(Profile* self, u32 environment, s32 skin) {
    if (self->carSkins[environment] != skin) {
        self->dirty = 1;
        self->carSkins[environment] = skin;
    }
}

u32 Profile::vf5() {
    return 22;
}

SpriteEntry::SpriteEntry() {
    unk_00 = -1;
}
