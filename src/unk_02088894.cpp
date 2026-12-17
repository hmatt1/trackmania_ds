// 0x02088894..0x02088b78 (.text), no data: one translation unit, Thumb.
//
// PackedFileIndex (src/unk_020f5720.h): the zip's index, a tree of entries (PackedFileEntry) under a root, with the
// names in one block. A path's parts are separated by '\'. PackedFileIndex::find finds a path's entry and gives its word
// in entryWords; listDir puts the names of the entries below a path into a vector.
#include <nitro.h>
#include <string.h>
#include <vector>

#include "unk_020f5720.h"

PackedFileIndex::PackedFileIndex(int entryCount, int wordCount, int namesSize)
    : entries(entryCount), entryWords(wordCount), names(namesSize) {}

static inline char* Unk_02088b08_name(char* names, const PackedFileEntry* entry) {
    return names + (entry->nameOffset | ((entry->wordIndex & 0x8000) << 1));
}

// The entry called `name` below dir, or 0.
static inline PackedFileEntry* Unk_02088b08_find(PackedFileIndex* self, PackedFileEntry* dir, const char* name) {
    u16 i = dir->firstChild;
    if (i != 0xffff) {
        PackedFileEntry* entries = self->entries.data;
        char* names = self->names.data;
        do {
            PackedFileEntry* entry = &entries[i];
            if (strcmp(Unk_02088b08_name(names, entry), name) == 0) {
                return entry;
            }
            i = entry->nextSibling;
        } while (i != 0xffff);
    }
    return 0;
}

u32* PackedFileIndex::find(const char* name) {
    u32 k;
    u32 n;
    char buf[0x200];
    u32 len = strlen(name);
    strcpy(buf, name);
    n = 0;
    for (u32 i = 0; i < len; i++) {
        if (buf[i] == '\\') {
            buf[i] = 0;
            n++;
        }
    }
    PackedFileEntry* entry = &root;
    char* part = buf;
    for (k = 0; k <= n; k++) {
        entry = Unk_02088b08_find(this, entry, part);
        if (entry == 0) {
            return 0;
        }
        part += strlen(part) + 1;
    }
    return &entryWords.data[entry->wordIndex & 0x7fff];
}

// EVIDENCE: see the file's head: the names of the entries below path a (split at '\'); FileSystem's listDir passes
//   its vector. Was func_020888b4.
void PackedFileIndex::listDir(u32 dirName, void* out) {
    u32 k;
    u32 n;
    char buf[0x200];
    const char* name = (const char*)dirName;
    std::vector<u32>* vec = (std::vector<u32>*)out;
    u32 len = strlen(name);
    strcpy(buf, name);
    n = 0;
    for (u32 i = 0; i < len; i++) {
        if (buf[i] == '\\') {
            buf[i] = 0;
            n++;
        }
    }
    PackedFileEntry* entry = &root;
    char* cursor = buf;
    for (k = 0; k <= n; k++) {
        entry = Unk_02088b08_find(this, entry, cursor);
        if (entry == 0) {
            return;
        }
        cursor += strlen(cursor) + 1;
    }
    // REVISIT: as the ROM has it: with no entry below `entry`, this lists the entries after it at its level.
    if (entry->firstChild != 0xffff) {
        entry = &entries.data[entry->firstChild];
        vec->push_back((u32)Unk_02088b08_name(names.data, entry));
    }
    while (entry != 0 && entry->nextSibling != 0xffff) {
        entry = &entries.data[entry->nextSibling];
        vec->push_back((u32)Unk_02088b08_name(names.data, entry));
    }
}

// EVIDENCE: the entries' array (FileSystem reads the index file's entries into it). Was func_020888b0.
void* PackedFileIndex::getEntries() {
    return entries.data;
}

// EVIDENCE: the words array find returns into (read in after the entries). Was func_020888ac.
u32* PackedFileIndex::getEntryWords() {
    return entryWords.data;
}

// EVIDENCE: the names block. Was func_020888a8.
void* PackedFileIndex::getNames() {
    return names.data;
}

// EVIDENCE: sizeof an entry (FileSystem multiplies the entry count by it). Was func_020888a4.
s32 PackedFileIndex::entryByteSize() {
    return sizeof(PackedFileEntry);
}

// EVIDENCE: sizeof a word (FileSystem multiplies the word count by it). Was func_020888a0.
s32 PackedFileIndex::wordByteSize() {
    return sizeof(u32);
}

void PackedFileIndex::func_0208889c(int size) {
    entries.size = size;
}

void PackedFileIndex::func_02088898(int size) {
    entryWords.size = size;
}

void PackedFileIndex::func_02088894(int size) {
    names.size = size;
}
