// 0x02088894..0x02088b78 (.text), no data: one translation unit, Thumb.
//
// PackedFileIndex (src/unk_020f5720.h): the zip's index, a tree of entries (Unk_02088b08_E) under a root, with the
// names in one block. A path's parts are separated by '\'. func_02088a48 finds a path's entry and gives its word
// in unk_0C; func_020888b4 puts the names of the entries below a path into a vector.
#include <nitro.h>
#include <string.h>
#include <vector>

#include "unk_020f5720.h"

PackedFileIndex::PackedFileIndex(int w, int h, int d) : unk_00(w), unk_0C(h), unk_18(d) {}

static inline char* Unk_02088b08_name(char* names, const Unk_02088b08_E* e) {
    return names + (e->unk_00 | ((e->unk_06 & 0x8000) << 1));
}

// The entry named s below dir, or 0.
static inline Unk_02088b08_E* Unk_02088b08_find(PackedFileIndex* t, Unk_02088b08_E* dir, const char* s) {
    u16 i = dir->unk_04;
    if (i != 0xffff) {
        Unk_02088b08_E* entries = t->unk_00.unk_00;
        char* names = t->unk_18.unk_00;
        do {
            Unk_02088b08_E* e = &entries[i];
            if (strcmp(Unk_02088b08_name(names, e), s) == 0) {
                return e;
            }
            i = e->unk_02;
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
    Unk_02088b08_E* e = &unk_24;
    char* s = buf;
    for (k = 0; k <= n; k++) {
        e = Unk_02088b08_find(this, e, s);
        if (e == 0) {
            return 0;
        }
        s += strlen(s) + 1;
    }
    return &unk_0C.unk_00[e->unk_06 & 0x7fff];
}

void PackedFileIndex::func_020888b4(u32 a, void* v) {
    u32 k;
    u32 n;
    char buf[0x200];
    const char* name = (const char*)a;
    std::vector<u32>* vec = (std::vector<u32>*)v;
    u32 len = strlen(name);
    strcpy(buf, name);
    n = 0;
    for (u32 i = 0; i < len; i++) {
        if (buf[i] == '\\') {
            buf[i] = 0;
            n++;
        }
    }
    Unk_02088b08_E* e = &unk_24;
    char* s = buf;
    for (k = 0; k <= n; k++) {
        e = Unk_02088b08_find(this, e, s);
        if (e == 0) {
            return;
        }
        s += strlen(s) + 1;
    }
    // REVISIT: as the ROM has it: with no entry below e, this lists the entries after e at its level.
    if (e->unk_04 != 0xffff) {
        e = &unk_00.unk_00[e->unk_04];
        vec->push_back((u32)Unk_02088b08_name(unk_18.unk_00, e));
    }
    while (e != 0 && e->unk_02 != 0xffff) {
        e = &unk_00.unk_00[e->unk_02];
        vec->push_back((u32)Unk_02088b08_name(unk_18.unk_00, e));
    }
}

void* PackedFileIndex::func_020888b0() {
    return unk_00.unk_00;
}

u32* PackedFileIndex::func_020888ac() {
    return unk_0C.unk_00;
}

void* PackedFileIndex::func_020888a8() {
    return unk_18.unk_00;
}

s32 PackedFileIndex::func_020888a4() {
    return sizeof(Unk_02088b08_E);
}

s32 PackedFileIndex::func_020888a0() {
    return sizeof(u32);
}

void PackedFileIndex::func_0208889c(int w) {
    unk_00.unk_08 = w;
}

void PackedFileIndex::func_02088898(int h) {
    unk_0C.unk_08 = h;
}

void PackedFileIndex::func_02088894(int d) {
    unk_18.unk_08 = d;
}
