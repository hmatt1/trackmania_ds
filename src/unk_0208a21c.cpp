// 0x0208a21c..0x0208a960 (.text), 0x020e105c..0x020e10d8 (.data), 0x020ffbe0..0x020ffbe4 (.bss): one translation unit, Thumb.
//
// The game's texts (src/unk_020ffbe0.h: reading "tokens.dat" and the parts' ".str" files, finding a text by name)
// and some string functions (formatting, copying, an upper-casing that knows Latin-1's accented letters).
// func_0208a21c says whether the console's language has texts in the region, func_0208a2b0 which language to use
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

// The console's owner settings (src/unk_0207a998.cpp); vf2 gives the language.
struct Unk_020f3630 {
    virtual void vf0();
    virtual void vf1();
    virtual u32 vf2() = 0;  // the language
};
extern Unk_020f3630* data_020f3630;

Unk_020ffbe0* data_020ffbe0;

const char* data_020e105c[1] = {"strings/Main"};
const char* data_020e1060[3] = {"Common", "FrontEnd", "BackEnd"};
const char* data_020e106c[6] = {"gb", "us", "fr", "it", "de", "es"};

Unk_020ffbe0::Unk_020ffbe0() {
    unk_00 = -1;
    unk_04 = 2;
    unk_08 = -1;
    unk_0C = -1;
    unk_10 = 0;
    unk_14 = 0;
    unk_30 = 0;
    unk_234 = 0;
    for (u32 i = 0; i < 3; i++) {
        unk_18[i] = 0;
        unk_24[i] = 0;
    }
    for (u32 i = 0; i < 0x100; i++) {
        unk_34[i] = 0;
        unk_238[i] = 0;
    }
}

void Unk_020ffbe0::func_0208a7c0(int region) {
    u16 n;
    u16 counts[0x100];
    char path[128];
    snprintf(path, sizeof(path), "%s/tokens.dat", data_020e105c[0]);
    Unk_020dd150* f = data_020f5720->vf0(path, 1);
    u32 total = 0;
    for (u32 i = 0; i < 3; i++) {
        f->vf3(&n, 2);
        unk_24[i] = n;
        total += n;
        f->vf3(&unk_18[i], 4);
    }
    f->vf3(counts, sizeof(counts));
    s32 size = f->vf6() - 0x212;
    unk_30 = new char[size];
    f->vf3(unk_30, size);
    unk_234 = new char*[total];
    memset(unk_234, 0, total * 4);
    f->vf5();
    delete f;
    u16 off = 0;
    u16 idx = 0;
    for (u32 i = 0; i < 0x100; i++) {
        unk_34[i] = off;
        off += counts[i];
        unk_238[i] = idx;
        const char* s = unk_30 + unk_34[i] + 1;
        const char* end = unk_30 + off + 1;
        while (s != end) {
            s += strlen(s) + 2;
            idx++;
        }
    }
    unk_04 = region;
}

extern "C" {

void func_0208a728(Unk_020ffbe0* p, int part) {
    char path[128];
    p->unk_10 = new char[part == 0 ? p->unk_18[0] : p->unk_18[0] + p->unk_18[part]];
    p->unk_08 = part;
    p->unk_14 = p->unk_10;
    snprintf(path, sizeof(path), "%s/%s/%s.str", data_020e105c[0], data_020e1060[0], data_020e106c[p->unk_00]);
    func_0208a5a4(p, path, 0);
    if (p->unk_08 != 0) {
        snprintf(path, sizeof(path), "%s/%s/%s.str", data_020e105c[0], data_020e1060[p->unk_08],
                 data_020e106c[p->unk_00]);
        func_0208a5a4(p, path, p->unk_08);
    }
    p->unk_0C = p->unk_00;
}

void func_0208a6e0(Unk_020ffbe0* p) {
    u32 n = 0;
    for (u32 i = 0; i < 3; i++) {
        n += p->unk_24[i];
    }
    p->unk_08 = -1;
    p->unk_0C = -1;
    delete[] p->unk_10;
    p->unk_10 = 0;
    p->unk_14 = 0;
    for (u32 i = 0; i < n; i++) {
        p->unk_234[i] = 0;
    }
}

void func_0208a6dc(Unk_020ffbe0* p, int a) { p->unk_00 = a; }

const char* func_0208a684(Unk_020ffbe0* p) {
    if (p->unk_0C == -1) {
        if (p->unk_00 == -1) {
            switch (p->unk_04) {
            case 0:
                return data_020e106c[0];
            case 1:
                return data_020e106c[1];
            }
        } else {
            switch (p->unk_04) {
            case 0:
                return data_020e106c[p->unk_00];
            case 1:
                return data_020e106c[p->unk_00];
            }
        }
        return data_020e106c[0];
    }
    return data_020e106c[p->unk_0C];
}

void func_0208a5a4(Unk_020ffbe0* p, const char* path, int part) {
    Unk_020dd150* f = data_020f5720->vf0(path, 1);
    const char* s = p->unk_30;
    int idx = 0;
    for (u32 i = 0; i < p->unk_24[part]; i++) {
        u16 len = 0;
        if (f->vf3(&len, 2) != 2) {
            break;
        }
        while (s[0] != part) {
            s += strlen(s + 1) + 2;
            idx++;
        }
        if (f->vf3(p->unk_14, len) != len) {
            break;
        }
        p->unk_14[len] = 0;
        p->unk_234[idx] = p->unk_14;
        p->unk_14 += len + 1;
        s += strlen(s + 1) + 2;
        idx++;
    }
    f->vf5();
    delete f;
}

// The hash of a text's name (djb2 of its upper-cased letters, low 8 bits).
static inline u32 func_0208a4c8_hash(const char* c) {
    u32 h = 0x1505;
    while (*c != 0) {
        h = (*c++ & 0xDF) + (h + (h << 5));
    }
    return h & 0xFF;
}

// Whether name is s (case ignored); *len is s's length.
static inline BOOL func_0208a4c8_eq(const char* s, const char* name, int* len) {
    const char* b;
    const char* a = name;
    b = s;
    for (;;) {
        if ((*b & 0xDF) != (*a & 0xDF)) {
            while (*b++ != 0) {
            }
            *len = b - s - 1;
            return FALSE;
        }
        if (*b == 0) {
            *len = b - s;
            return TRUE;
        }
        b++;
        a++;
    }
}

int func_0208a4c8(Unk_020ffbe0* p, const char* name) {
    if (name[0] == 0) {
        return -1;
    }
    u32 h = func_0208a4c8_hash(name);
    const char* s = p->unk_30 + p->unk_34[h] + 1;
    u16 idx = p->unk_238[h];
    int len;
    while (!func_0208a4c8_eq(s, name, &len)) {
        if (h != func_0208a4c8_hash(s)) {
            return -1;
        }
        s += len + 2;
        idx++;
    }
    return idx;
}

const char* func_0208a4a4(Unk_020ffbe0* p, int id) {
    if (id == -1) {
        return "";
    }
    const char* s = p->unk_234[id];
    if (s == 0) {
        return "";
    }
    return s;
}

// Upper-cases a Latin-1 character (and the Windows-1252 oe).
static inline u8 func_0208a398_upper(u8 c) {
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

char* func_0208a398(char* str) {
    char* s = str;
    while ((u8)*s != 0) {
        *s = func_0208a398_upper((u8)*s);
        s++;
    }
    return str;
}

u32 func_0208a390(const char* s) { return strlen(s); }

void func_0208a388(char* dst, const char* src) { strcpy(dst, src); }

void func_0208a380(char* dst, const char* src) { strcpy(dst, src); }

int func_0208a368(const char* a, const char* b) {
    if (a == b) {
        return 0;
    }
    return strcmp(a, b);
}

char* func_0208a344(char* buf, u32 size, const char* fmt, ...) {
    va_list va;
    va_start(va, fmt);
    vsnprintf(buf, size, fmt, va);
    return buf;
}

int func_0208a2b0(Unk_020ffbe0* p) {
    switch (p->unk_04) {
    case 0:
        switch (data_020f3630->vf2()) {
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
        switch (data_020f3630->vf2()) {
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

BOOL func_0208a21c(Unk_020ffbe0* p) {
    switch (p->unk_04) {
    case 0:
        switch (data_020f3630->vf2()) {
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
        switch (data_020f3630->vf2()) {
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
