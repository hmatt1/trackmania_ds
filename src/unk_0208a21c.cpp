// 0x0208a21c..0x0208a960 (.text), 0x020e105c..0x020e10d8 (.data), 0x020ffbe0..0x020ffbe4 (.bss): one translation unit, Thumb.
//
// The game's texts (src/unk_020ffbe0.h: reading "tokens.dat" and the parts' ".str" files, finding a text by name)
// and some string functions (formatting, copying, an upper-casing that knows Latin-1's accented letters).
// textTableHasConsoleLanguage says whether the console's language has texts in the region, textTableDefaultLanguage which language to use
// (the first of "gb"/"us" otherwise). The functions come in the reverse of their order here.
#include <nitro.h>
#include <new>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

#include "unk_020ffbe0.h"
#include "unk_0208a344.h"
#include "unk_020dd150.h"
#include "unk_020f5720.h"

// The console's owner settings (src/unk_0207a998.cpp).
struct OwnerInfoBase {
    virtual void vf0();
    virtual void vf1();
    virtual u32 getLanguage() = 0;  // the language
};
extern OwnerInfoBase* ownerInfo;

// EVIDENCE: textTable: the one TextTable (src/unk_020ffbe0.h). Was data_020ffbe0.
TextTable* textTable;

// EVIDENCE: "strings/Main": TextTable reads "%s/tokens.dat" and "%s/%s/%s.str" under it. Was data_020e105c.
const char* stringsFolder[1] = {"strings/Main"};
// EVIDENCE: "Common", "FrontEnd", "BackEnd": the middle part of the "%s/%s/%s.str" path, by loadedPart. Was
//   data_020e1060.
const char* stringPartFolders[3] = {"Common", "FrontEnd", "BackEnd"};
// EVIDENCE: "gb", "us", "fr", "it", "de", "es": the .str file name by language; the language code getters return them.
//   Was data_020e106c.
const char* languageCodes[6] = {"gb", "us", "fr", "it", "de", "es"};

TextTable::TextTable() {
    language = -1;
    region = 2;
    loadedPart = -1;
    loadedLanguage = -1;
    buffer = 0;
    bufferNext = 0;
    names = 0;
    texts = 0;
    for (u32 i = 0; i < 3; i++) {
        partSizes[i] = 0;
        partCounts[i] = 0;
    }
    for (u32 i = 0; i < 0x100; i++) {
        bucketOffsets[i] = 0;
        bucketFirstIds[i] = 0;
    }
}

// EVIDENCE: loadTokens: reads "%s/tokens.dat" ("strings/Main"): the parts' counts and sizes, the names and their
//   hash lists; sets the region. Was func_0208a7c0.
void TextTable::loadTokens(int region_) {
    u16 n;
    u16 counts[0x100];
    char path[128];
    snprintf(path, sizeof(path), "%s/tokens.dat", stringsFolder[0]);
    FileStream* stream = fileSystem->open(path, 1);
    u32 total = 0;
    for (u32 i = 0; i < 3; i++) {
        stream->read(&n, 2);
        partCounts[i] = n;
        total += n;
        stream->read(&partSizes[i], 4);
    }
    stream->read(counts, sizeof(counts));
    s32 size = stream->getSize() - 0x212;
    names = new char[size];
    stream->read(names, size);
    texts = new char*[total];
    memset(texts, 0, total * 4);
    stream->close();
    delete stream;
    u16 off = 0;
    u16 idx = 0;
    for (u32 i = 0; i < 0x100; i++) {
        bucketOffsets[i] = off;
        off += counts[i];
        bucketFirstIds[i] = idx;
        const char* name = names + bucketOffsets[i] + 1;
        const char* end = names + off + 1;
        while (name != end) {
            name += strlen(name) + 2;
            idx++;
        }
    }
    this->region = region_;
}

extern "C" {

// EVIDENCE: textTableLoad: reads "strings/Main/Common/<language>.str" and the part's ("FrontEnd" 1 when the front end
//   loads, "BackEnd" 2: src/unk_02092e38.cpp, src/unk_02091efc.cpp). Was func_0208a728.
void textTableLoad(TextTable* self, int part) {
    char path[128];
    self->buffer = new char[part == 0 ? self->partSizes[0] : self->partSizes[0] + self->partSizes[part]];
    self->loadedPart = part;
    self->bufferNext = self->buffer;
    snprintf(path, sizeof(path), "%s/%s/%s.str", stringsFolder[0], stringPartFolders[0], languageCodes[self->language]);
    textTableReadPart(self, path, 0);
    if (self->loadedPart != 0) {
        snprintf(path, sizeof(path), "%s/%s/%s.str", stringsFolder[0], stringPartFolders[self->loadedPart],
                 languageCodes[self->language]);
        textTableReadPart(self, path, self->loadedPart);
    }
    self->loadedLanguage = self->language;
}

// EVIDENCE: textTableUnload: frees what textTableLoad read (the same callers' unload). Was func_0208a6e0.
void textTableUnload(TextTable* self) {
    u32 n = 0;
    for (u32 i = 0; i < 3; i++) {
        n += self->partCounts[i];
    }
    self->loadedPart = -1;
    self->loadedLanguage = -1;
    delete[] self->buffer;
    self->buffer = 0;
    self->bufferNext = 0;
    for (u32 i = 0; i < n; i++) {
        self->texts[i] = 0;
    }
}

// EVIDENCE: textTableSetLanguage: sets language (the language select, the profile's language). Was func_0208a6dc.
void textTableSetLanguage(TextTable* self, int language) { self->language = language; }

// EVIDENCE: textTableGetLanguageCode: "gb".."es" for the language read (or chosen, or the region's default); the
//   2D map and sprite loaders append it to their paths. Was func_0208a684.
const char* textTableGetLanguageCode(TextTable* self) {
    if (self->loadedLanguage == -1) {
        if (self->language == -1) {
            switch (self->region) {
            case 0:
                return languageCodes[0];
            case 1:
                return languageCodes[1];
            }
        } else {
            switch (self->region) {
            case 0:
                return languageCodes[self->language];
            case 1:
                return languageCodes[self->language];
            }
        }
        return languageCodes[0];
    }
    return languageCodes[self->loadedLanguage];
}

// EVIDENCE: textTableReadPart: reads a ".str" file's texts of a part into buffer and texts. Was func_0208a5a4.
void textTableReadPart(TextTable* self, const char* path, int part) {
    FileStream* file = fileSystem->open(path, 1);
    const char* names = self->names;
    int idx = 0;
    for (u32 i = 0; i < self->partCounts[part]; i++) {
        u16 len = 0;
        if (file->read(&len, 2) != 2) {
            break;
        }
        while (names[0] != part) {
            names += strlen(names + 1) + 2;
            idx++;
        }
        if (file->read(self->bufferNext, len) != len) {
            break;
        }
        self->bufferNext[len] = 0;
        self->texts[idx] = self->bufferNext;
        self->bufferNext += len + 1;
        names += strlen(names + 1) + 2;
        idx++;
    }
    file->close();
    delete file;
}

// The hash of a text's name (djb2 of its upper-cased letters, low 8 bits).
static inline u32 textNameHash(const char* name) {
    u32 hash = 0x1505;
    while (*name != 0) {
        hash = (*name++ & 0xDF) + (hash + (hash << 5));
    }
    return hash & 0xFF;
}

// Whether name is candidate (case ignored); *len is candidate's length.
static inline BOOL textNameEquals(const char* candidate, const char* name, int* len) {
    const char* b;
    const char* a = name;
    b = candidate;
    for (;;) {
        if ((*b & 0xDF) != (*a & 0xDF)) {
            while (*b++ != 0) {
            }
            *len = b - candidate - 1;
            return FALSE;
        }
        if (*b == 0) {
            *len = b - candidate;
            return TRUE;
        }
        b++;
        a++;
    }
}

// EVIDENCE: textTableFindId: a text's number by its name (the hash list of the name; -1 none). Was func_0208a4c8.
int textTableFindId(TextTable* self, const char* name) {
    if (name[0] == 0) {
        return -1;
    }
    u32 bucket = textNameHash(name);
    const char* candidate = self->names + self->bucketOffsets[bucket] + 1;
    u16 idx = self->bucketFirstIds[bucket];
    int len;
    while (!textNameEquals(candidate, name, &len)) {
        if (bucket != textNameHash(candidate)) {
            return -1;
        }
        candidate += len + 2;
        idx++;
    }
    return idx;
}

// EVIDENCE: textTableGetText: the text of a number ("" for -1 or none). Was func_0208a4a4.
const char* textTableGetText(TextTable* self, int id) {
    if (id == -1) {
        return "";
    }
    const char* text = self->texts[id];
    if (text == 0) {
        return "";
    }
    return text;
}

// Upper-cases a Latin-1 character (and the Windows-1252 oe).
static inline u8 toUpperLatin1Char(u8 c) {
    if (c >= 'a' && c <= 'z') {
        c -= 0x20;
    } else if (c == 0xE4) {
        c = 0xC4;
    } else if (c == 0xEB) {
        c = 0xCB;
    } else if (c == 0xEF) {
        c = 0xCF;
    } else if (c == 0xF6) {
        c = 0xD6;
    } else if (c == 0xFC) {
        c = 0xDC;
    } else if (c == 0xE0) {
        c = 0xC0;
    } else if (c == 0xE8) {
        c = 0xC8;
    } else if (c == 0xEC) {
        c = 0xCC;
    } else if (c == 0xF2) {
        c = 0xD2;
    } else if (c == 0xF9) {
        c = 0xD9;
    } else if (c == 0xE1) {
        c = 0xC1;
    } else if (c == 0xE9) {
        c = 0xC9;
    } else if (c == 0xED) {
        c = 0xCD;
    } else if (c == 0xF3) {
        c = 0xD3;
    } else if (c == 0xFA) {
        c = 0xDA;
    } else if (c == 0xE2) {
        c = 0xC2;
    } else if (c == 0xEA) {
        c = 0xCA;
    } else if (c == 0xEE) {
        c = 0xCE;
    } else if (c == 0xF4) {
        c = 0xD4;
    } else if (c == 0xFB) {
        c = 0xDB;
    } else if (c == 0x9C) {
        c = 0x8C;
    } else if (c == 0xE7) {
        c = 0xC7;
    } else if (c == 0xF1) {
        c = 0xD1;
    } else if (c == 0xE6) {
        c = 0xC6;
    } else if (c == 0xE5) {
        c = 0xC5;
    } else if (c == 0xF8) {
        c = 0xD8;
    }
    return c;
}

// EVIDENCE: toUpperLatin1: upper-cases str in place (a-z and Latin-1's accented letters). Was func_0208a398.
char* toUpperLatin1(char* str) {
    char* cursor = str;
    while ((u8)*cursor != 0) {
        *cursor = toUpperLatin1Char((u8)*cursor);
        cursor++;
    }
    return str;
}

// EVIDENCE: stringLength: strlen. Was func_0208a390.
u32 stringLength(const char* str) { return strlen(str); }

// EVIDENCE: copyString: strcpy. Was func_0208a388.
void copyString(char* dst, const char* src) { strcpy(dst, src); }

// NOTE: strcpy too (as copyString).
void func_0208a380(char* dst, const char* src) { strcpy(dst, src); }

// EVIDENCE: compareStrings: strcmp (0 for the same pointer). Was func_0208a368.
int compareStrings(const char* a, const char* b) {
    if (a == b) {
        return 0;
    }
    return strcmp(a, b);
}

// EVIDENCE: formatString: vsnprintf into buf, returns buf. Was func_0208a344.
char* formatString(char* buf, u32 size, const char* fmt, ...) {
    va_list va;
    va_start(va, fmt);
    vsnprintf(buf, size, fmt, va);
    return buf;
}

// EVIDENCE: textTableDefaultLanguage: the language for the console's language (ownerInfo->getLanguage) in the region,
//   else "gb" (0) or "us" (1). Was func_0208a2b0.
int textTableDefaultLanguage(TextTable* self) {
    switch (self->region) {
    case 0:
        switch (ownerInfo->getLanguage()) {
        case 0:
            return 0;
        case 2:
            return 2;
        case 3:
            return 4;
        case 4:
            return 3;
        case 5:
            return 5;
        }
        return 0;
    case 1:
        switch (ownerInfo->getLanguage()) {
        case 0:
            return 1;
        case 2:
            return 2;
        case 5:
            return 5;
        }
        return 1;
    }
    return 0;
}

// EVIDENCE: textTableHasConsoleLanguage: whether the region has texts in the console's language (FrontEndEntryState
//   goes to LanguageSelectScreen (7) when not, else sets textTableDefaultLanguage's, src/unk_ov003_0211bb2c.cpp). Was func_0208a21c.
BOOL textTableHasConsoleLanguage(TextTable* self) {
    switch (self->region) {
    case 0:
        switch (ownerInfo->getLanguage()) {
        case 0:
            return TRUE;
        case 2:
            return TRUE;
        case 3:
            return TRUE;
        case 4:
            return TRUE;
        case 5:
            return TRUE;
        }
        return FALSE;
    case 1:
        switch (ownerInfo->getLanguage()) {
        case 0:
            return TRUE;
        case 2:
            return TRUE;
        case 5:
            return TRUE;
        }
        return FALSE;
    }
    return FALSE;
}

}
