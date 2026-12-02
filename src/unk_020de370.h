// The tree of parsed elements and the reader that makes it (src/unk_0205be40.cpp, src/unk_0205c348.cpp).
//
// Unk_0205cc88 is a node of a tree: first child (unk_04), next sibling (unk_08), parent (unk_0C), last child
// (unk_10); its constructor, destructors and its two list functions (insert 0x0205cb78, remove 0x0205cb28) are
// another object's (0x0205cb28..). Unk_020de370 (vtable 0x020de370) is such a node with a name (unk_14) and a list
// of name/value pairs (unk_18); its vtable and destructors are the first user's copies (0x02058474's object).
// Unk_0205ca80 (0x400 bytes, a buffer for names and values) reads text into a tree of Unk_020de370, with
// Unk_0205c594 holding the place in the text (unk_04 up to unk_08) and the line (unk_0C).
// Names are placeholders: an address, a vtable slot or an offset, nothing about what a thing is for.
#ifndef UNK_020DE370_H
#define UNK_020DE370_H

#include <nitro/types.h>
#include <string>
#include <vector>

#include "unk_020069b8.h"

struct Unk_0205cc88 {
    Unk_0205cc88* unk_04;
    Unk_0205cc88* unk_08;
    Unk_0205cc88* unk_0C;
    Unk_0205cc88* unk_10;

    Unk_0205cc88();
    virtual ~Unk_0205cc88();
    BOOL func_0205cb28(Unk_0205cc88* child);
    BOOL func_0205cb78(Unk_0205cc88* child, Unk_0205cc88* after);
};

struct Unk_020de370_Attr {
    Unk_020069b8_T<Unk_020f35f4> unk_00;
    std::string unk_04;
};

struct Unk_020de370 : Unk_0205cc88 {
    Unk_020069b8_T<Unk_020f35f4> unk_14;
    std::vector<Unk_020de370_Attr> unk_18;

    const char* func_0205be40(const Unk_020069b8_T<Unk_020f35f4>& key) const;
};

struct Unk_0205c594 {
    const char* unk_00;
    const char* unk_04;
    const char* unk_08;
    s32 unk_0C;

    // REVISIT: the end test and the skipping of spaces are inline functions only so that the compiler reads
    // unk_04 and unk_08 again where the ROM does; func_0205c564 (called once, from func_0205c5a4) is the skipping
    // out of line, which the ROM has as a function of its own.
    bool func_0205c594_a() const { return unk_04 < unk_08; }
    void func_0205c564_a() {
        while (unk_04 < unk_08 && *unk_04 <= ' ') {
            if (*unk_04 == '\n') {
                unk_0C++;
            }
            unk_04++;
        }
    }
    void func_0205c594(const char* str, int len);
    BOOL func_0205c564();
    void func_0205c4f0();
    void func_0205c4c4();
    BOOL func_0205c468(const char* str);
    BOOL func_0205c3d4(char* out, int max);
    BOOL func_0205c348(char* out, int max);
};

struct Unk_0205ca80 {
    char unk_000[0x400];

    Unk_0205ca80();
    ~Unk_0205ca80();
    Unk_020de370* func_0205ca20(const char* str, int len);
    void func_0205c964(char* str);
    BOOL func_0205c5a4(Unk_0205c594* p, Unk_020de370* e);
};

#endif
