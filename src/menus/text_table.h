// textTable: the game's texts (0x438 bytes; src/menus/text_table.cpp). Application::start creates it and
// loadTokens reads "strings/Main/tokens.dat" (the three parts' text counts and sizes, then the names of the
// texts, in 256 lists by a hash of the name) and sets the region (0 "eu", 1 "us"). textTableLoad reads part 0's
// texts and another part's for the language ("strings/Main/<part>/<language>.str"), textTableFindId gives the
// number of a text by its name and textTableGetText the text of a number (src/network/network_game.cpp reads "NetErrorLeft" so).
#ifndef UNK_020FFBE0_H
#define UNK_020FFBE0_H

#include <nitro/types.h>

// EVIDENCE: TextTable: the localized texts: reads "strings/Main/tokens.dat" (the texts' names) and
//   "strings/Main/<"Common"|"FrontEnd"|"BackEnd">/<"gb".."es">.str" (the texts of a part in a language), finds a
//   text's number by its name (djb2 hash of the name) and gives the text of a number; the screens look up every
//   shown text so ("HotseatDefault", "NetErrorLeft", ...). Was Unk_020ffbe0.
struct TextTable {
    s32 language;        // an index into "gb", "us", "fr", "it", "de", "es"; -1 none (textTableSetLanguage; the
                         // language select). EVIDENCE. Was unk_00.
    s32 region;          // 0 "eu", 1 "us" (loadTokens' argument; which languages textTableDefaultLanguage picks).
                         // EVIDENCE. Was unk_04.
    s32 loadedPart;      // the part read with part 0 (textTableLoad; -1 none). EVIDENCE. Was unk_08.
    s32 loadedLanguage;  // the language read (textTableLoad; -1 none). EVIDENCE. Was unk_0C.
    char* buffer;        // the texts read (textTableLoad allocates it). EVIDENCE. Was unk_10.
    char* bufferNext;    // where textTableReadPart puts the next text. EVIDENCE. Was unk_14.
    u32 partSizes[3];    // each part's size ("tokens.dat"). EVIDENCE. Was unk_18.
    u32 partCounts[3];   // each part's number of texts ("tokens.dat"). EVIDENCE. Was unk_24.
    char* names;         // the texts' names ("tokens.dat"). EVIDENCE. Was unk_30.
    u16 bucketOffsets[0x100];   // each hash list's offset in names. EVIDENCE. Was unk_34.
    char** texts;               // each text by its number (textTableGetText). EVIDENCE. Was unk_234.
    u16 bucketFirstIds[0x100];  // the number of each hash list's first text. EVIDENCE. Was unk_238.

    TextTable();
    void loadTokens(int region_);
};

extern "C" {
extern TextTable* textTable;

BOOL textTableHasConsoleLanguage(TextTable* self);
int textTableDefaultLanguage(TextTable* self);
const char* textTableGetText(TextTable* self, int id);
int textTableFindId(TextTable* self, const char* name);
void textTableReadPart(TextTable* self, const char* path, int part);
const char* textTableGetLanguageCode(TextTable* self);
void textTableSetLanguage(TextTable* self, int language);
void textTableUnload(TextTable* self);
void textTableLoad(TextTable* self, int part);
}

// textTable->language as a call's argument, evaluated before the call's object pointer.
// REVISIT: the loop is a stand-in. mwcc evaluates a call's arguments before its object pointer only when an argument
// has control flow in it (even control flow the optimiser removes later); a plain `keyboard->func_vf6(textTable->language)`
// loads `keyboard` first. The ROM's keyboard calls (0x020cb3ec+0xee, 0x020d33bc+0x104) load the language first. What the
// original wrote is not known (docs/2026-11-30_mwcc_compiler_behaviour.md, "Argument before the object").
// EVIDENCE: returns textTable->language (named so when written; it had no other name).
static inline s32 textTableLanguageArg() {
    for (int i = 0; i < 1; i++) {
        return textTable->language;
    }
    return 0;
}

#endif
