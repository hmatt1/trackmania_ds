// 0x0205c348..0x0205cb28 (.text), 0x020db3bc..0x020db3e4 (.rodata), 0x020de600..0x020de6b8 (.data), 0x020f572c (.bss,
// data_020f572c): one translation unit, Thumb.
//
// Unk_0205ca80 reads text into a tree of Unk_020de370 (src/unk_020de370.h): func_0205ca20 makes the root and
// func_0205c5a4 reads one element (its name, its name="value" pairs, then its children up to the closing tag, or a
// text up to the next '<' as an element "__EmbeddedData"), with Unk_0205c594's functions reading names, quoted values
// and fixed strings and skipping spaces. func_0205c964 turns &lt; &gt; &amp; &quot; back into characters. The
// object's functions come in the reverse of their order here, then the copies of the pairs' vector code that
// 0x0205be40's object has not (append, construct_at_end).
// REVISIT: the object's start and end are read off the string pools (0x0205be40's pool ends where this one starts)
// and the calls: the tree's insert and remove (0x0205cb78, 0x0205cb28) are taken as the next object's, with the
// tree's constructor and destructors.
// Names are placeholders: an address, a vtable slot or an offset, nothing about what a thing is for.
#include <nitro.h>
#include <stdio.h>
#include <string.h>
#include <string>
#include <vector>

#include "unk_020de370.h"

// MSL Extras (extras_string.h).
extern "C" int strnicmp(const char*, const char*, size_t);

// REVISIT: no auto-inlining in this file: the ROM calls every function of the object that its other functions use,
// even those with one caller (func_0205c594, func_0205c964, func_0205c4c4), while the functions in the class body
// (and the library's) are inlined. The pragma stands for whatever the original had (a project setting for the
// file, or functions too big to inline).
#pragma auto_inline off

// The reader of the .pvs files, made for each file and deleted after it (src/unk_02058474.cpp).
extern "C" {
Unk_0205ca80* data_020f572c;
}

Unk_0205ca80::Unk_0205ca80() {}

Unk_0205ca80::~Unk_0205ca80() {}

Unk_020de370* Unk_0205ca80::func_0205ca20(const char* str, int len) {
    Unk_0205c594 p;
    p.func_0205c594(str, len);
    Unk_020de370* e = new Unk_020de370;
    p.func_0205c4f0();
    if (!func_0205c5a4(&p, e)) {
        delete e;
        e = 0;
    }
    return e;
}

struct Unk_0205c964_Ent {
    const char* unk_00;
    char unk_04;
};

// REVISIT: the end test is an inline function only so that the loop reads the character again (the ROM does; with
// `*str != 0` in the loop the compiler keeps it in a register). The original may have had a helper or macro here.
static inline bool func_0205c964_a(const char* s) { return *s != 0; }

void Unk_0205ca80::func_0205c964(char* str) {
    char* d = str;
    while (func_0205c964_a(str)) {
        if (*str == '&') {
            Unk_0205c964_Ent t[] = {{"&lt;", '<'}, {"&gt;", '>'}, {"&amp;", '&'}, {"&quot;", '"'}, {0, 0}};
            int i;
            for (i = 0; t[i].unk_00 != 0; i++) {
                if (strncmp(str, t[i].unk_00, strlen(t[i].unk_00)) == 0) {
                    *d++ = t[i].unk_04;
                    str += strlen(t[i].unk_00);
                    break;
                }
            }
            if (t[i].unk_00 == 0) {
                *d++ = *str++;
            }
        } else {
            *d++ = *str++;
        }
    }
    *d = 0;
}

// Stand-in (nothing calls it; the link drops it) for the writer whose strings the object's pool has after the
// reader's (tab, ' %s="%s"', '/>' and '>' each with a newline; "<", "</" and ">" shared).
// REVISIT: stand-in. The original wrote the tree out (to a file or the debug output); its code is gone, only its
// strings are left. What it called is not known: printf here is a guess that only puts the strings in order.
void func_0205c348_standin(Unk_020de370* e, int depth) {
    int i;
    for (i = 0; i < depth; i++) {
        std::printf("\t");
    }
    std::printf("<");
    std::printf(e->unk_14.func_020444e4());
    for (u32 j = 0; j < e->unk_18.size(); j++) {
        std::printf(" %s=\"%s\"", e->unk_18[j].unk_00.func_020444e4(), e->unk_18[j].unk_04.c_str());
    }
    if (e->unk_04 == 0) {
        std::printf("/>\n");
        return;
    }
    std::printf(">\n");
    for (Unk_0205cc88* c = e->unk_04; c != 0; c = c->unk_08) {
        func_0205c348_standin((Unk_020de370*)c, depth + 1);
    }
    for (i = 0; i < depth; i++) {
        std::printf("\t");
    }
    std::printf("</");
    std::printf(e->unk_14.func_020444e4());
    std::printf(">\n");
}

BOOL Unk_0205ca80::func_0205c5a4(Unk_0205c594* p, Unk_020de370* e) {
    p->func_0205c564();
    if (!p->func_0205c468("<")) {
        e->unk_14 = Unk_020069b8_T<Unk_020f35f4>("__EmbeddedData");
        e->unk_18.push_back(Unk_020de370_Attr());
        Unk_020de370_Attr& a = e->unk_18.front();
        a.unk_00 = Unk_020069b8_T<Unk_020f35f4>("data");
        a.unk_04 = "";
        p->func_0205c4c4();
        return TRUE;
    }
    if (!p->func_0205c3d4(unk_000, 0x3ff)) {
        return FALSE;
    }
    e->unk_14 = Unk_020069b8_T<Unk_020f35f4>(unk_000);
    while (p->func_0205c3d4(unk_000, 0x3ff)) {
        e->unk_18.push_back(Unk_020de370_Attr());
        Unk_020de370_Attr& a = e->unk_18.back();
        a.unk_00 = Unk_020069b8_T<Unk_020f35f4>(unk_000);
        if (!p->func_0205c468("=")) {
            e->unk_18.resize(e->unk_18.size() - 1);
            return FALSE;
        }
        if (!p->func_0205c348(unk_000, 0x3ff)) {
            e->unk_18.resize(e->unk_18.size() - 1);
            return FALSE;
        }
        func_0205c964(unk_000);
        a.unk_04 = unk_000;
    }
    BOOL empty = p->func_0205c468("/");
    if (!p->func_0205c468(">")) {
        return FALSE;
    }
    if (empty) {
        return TRUE;
    }
    while (!p->func_0205c468("</")) {
        Unk_020de370* c = new Unk_020de370;
        p->func_0205c4f0();
        if (!func_0205c5a4(p, c)) {
            delete c;
            c = 0;
        }
        if (c == 0) {
            return FALSE;
        }
        e->func_0205cb78(c, 0);
    }
    if (!p->func_0205c3d4(unk_000, 0x3ff)) {
        return FALSE;
    }
    if (e->unk_14 != Unk_020069b8_T<Unk_020f35f4>(unk_000)) {
        return FALSE;
    }
    return p->func_0205c468(">");
}

void Unk_0205c594::func_0205c594(const char* str, int len) {
    unk_00 = str;
    unk_04 = str;
    unk_08 = str + len;
    unk_0C = 0;
}

BOOL Unk_0205c594::func_0205c564() {
    func_0205c564_a();
    return TRUE;
}

void Unk_0205c594::func_0205c4f0() {
    func_0205c564_a();
    if (unk_08 - unk_04 >= 2 && unk_04[0] == '<' && unk_04[1] == '?') {
        while (func_0205c594_a()) {
            unk_04++;
            if (*unk_04 == '>') {
                unk_04++;
                return;
            }
        }
    }
}

void Unk_0205c594::func_0205c4c4() {
    while (unk_04 < unk_08) {
        unk_04++;
        if (*unk_04 == '<') {
            return;
        }
    }
}

BOOL Unk_0205c594::func_0205c468(const char* str) {
    int len = strlen(str);
    if (func_0205c594_a() && strnicmp(unk_04, str, len) == 0) {
        unk_04 += len;
        func_0205c564_a();
        return TRUE;
    }
    return FALSE;
}

BOOL Unk_0205c594::func_0205c3d4(char* out, int max) {
    const char* q = unk_04;
    if (q >= unk_08 || !((*q >= 'a' && *q <= 'z') || (*q >= 'A' && *q <= 'Z') || *q == '_')) {
        return FALSE;
    }
    do {
        if (--max == 0) {
            return FALSE;
        }
        *out++ = *q++;
    } while (q < unk_08 && ((*q >= 'a' && *q <= 'z') || (*q >= 'A' && *q <= 'Z') || *q == '_' ||
                            (*q >= '0' && *q <= '9')));
    *out = 0;
    unk_04 = q;
    func_0205c564_a();
    return TRUE;
}

BOOL Unk_0205c594::func_0205c348(char* out, int max) {
    if (!func_0205c594_a() || *unk_04 != '"') {
        return FALSE;
    }
    unk_04++;
    while (*unk_04 != '"') {
        if (unk_04 >= unk_08) {
            return FALSE;
        }
        if (max-- == 0) {
            return FALSE;
        }
        *out++ = *unk_04;
        unk_04++;
    }
    *out = 0;
    unk_04++;
    func_0205c564_a();
    return TRUE;
}
