// 0x0208a960..0x0208b8a4 (.text), 0x020e10d8..0x020e1174 (.data): one translation unit, Thumb. The font
// (Unk_0208afe0), the text layout into glyphs and the glyph vector's copies. An object of its own: it has its own
// string pool (0x020e1104, after the font's vtable and allocate's string), and the node's object
// (src/unk_0208b8a4.cpp) has another and copies of the glyph vector of its own (0x0208e2ec..).
#include "unk_0208a960.h"

// A character's width in fx32. REVISIT: a macro, not an inline function: as a function the layout keeps the font
// in a register and its frame is smaller than the ROM's.
#define Unk_fx(w) ((s32)(0.5 + (double)((w) << 12)))

Unk_0208afe0::Unk_0208afe0(const Unk_H& a, const Unk_H& b, u32 c, fx32 space, bool upper, const u8* widths,
                           const u8* cells)
    : unk_08(a), unk_0C(b), unk_10(c) {
    for (u32 i = 0; i < 0x100; i++) {
        unk_14[i] = widths[i] + 1;
    }
    memcpy(unk_114, cells, 0x100);
    unk_14[' '] = space >> 12;
    if (upper) {
        for (int i = 'a'; i <= 'z'; i++) {
            unk_114[i] = unk_114[i - 0x20];
            unk_14[i] = unk_14[i - 0x20];
        }
        copy(0xe4, 0xc4);
        copy(0xeb, 0xcb);
        copy(0xef, 0xcf);
        copy(0xf6, 0xd6);
        copy(0xfc, 0xdc);
        copy(0xe0, 0xc0);
        copy(0xe8, 0xc8);
        copy(0xec, 0xcc);
        copy(0xf2, 0xd2);
        copy(0xf9, 0xd9);
        copy(0xe1, 0xc1);
        copy(0xe9, 0xc9);
        copy(0xed, 0xcd);
        copy(0xf3, 0xd3);
        copy(0xfa, 0xda);
        copy(0xe2, 0xc2);
        copy(0xea, 0xca);
        copy(0xee, 0xce);
        copy(0xf4, 0xd4);
        copy(0xfb, 0xdb);
    }
}

// REVISIT: stand-ins for functions the link dropped. The ROM has the font's D0 and D1 between the layout and the
// constructor (0x0208af88, 0x0208afb8), so something compiled between them needed them first, D0 before D1. These
// two do that; nothing calls them.
void func_0208afb8_standin(const Unk_H& a) {
    Unk_0208afe0 t(a, a, 0, 0, false, 0, 0);
}

// REVISIT: see above.
void func_0208af88_standin(Unk_0208afe0* f) {
    delete f;
}

// Lays the string out with the font into glyphs, from (x0, y0), wrapping at width; halign/valign: 0 left/top,
// 1 centre, 2 right/bottom. size gets the text's width and height.
extern "C" void func_0208a9fc(Unk_Size* size, Unk_0208afe0* f, const char* s, std::vector<Unk_0208b3b8>& glyphs,
                              fx32 x0, fx32 y0, int halign, int valign, fx32 width) {
    BOOL place;
    u32 len = func_0208a390(s);
    glyphs.resize(len);
    fx32 x = x0;
    fx32 y = y0;
    u32 count = 0;
    int lineStart = 0;
    int lineGlyph = 0;
    fx32 right = width + x0;
    size->x = count;
    size->y = count;
    for (u32 i = 0; i < len; i++) {
        u8 c = s[i];
        place = TRUE;
        BOOL newline = FALSE;
        if (f->unk_114[c] == 0xff) {
            if (c == '\n') {
                newline = TRUE;
                place = FALSE;
            } else if (c == ' ') {
                x += Unk_fx(f->unk_14[' ']);
                place = FALSE;
            } else {
                c = '1';
                if (f->unk_114['1'] == 0xff) {
                    place = FALSE;
                }
            }
        }
        if (place) {
            Unk_0208b3b8& g = glyphs[count];
            g.unk_00.x = x;
            g.unk_00.y = y;
            g.unk_10 = 0;
            g.unk_11 = f->unk_114[c];
            g.unk_12 = f->unk_114[c];
            g.unk_13 = f->unk_114[c];
            g.unk_15 = 0;
            g.unk_08 = f->unk_08;
            if (g.unk_0C != 0) {
                g.unk_0C->unk_10 = 1;
                g.unk_0C->func_0203e46c(g.unk_08);
                g.unk_0C->func_0203e450(g.unk_08);
                g.unk_0C->func_0203e434(f->unk_0C);
                g.unk_0C->setUnk46(g.unk_11);
            }
            x += Unk_fx(f->unk_14[c]);
        }
        fx32 wordWidth = 0;
        int breakGlyph = count;
        int j = i;
        if (x > right) {
            newline = TRUE;
            for (; j >= lineStart; j--) {
                u8 ch = s[j];
                if (ch == ' ' || ch == '\n') {
                    break;
                }
                if (f->unk_114[ch] == 0xff) {
                    wordWidth += Unk_fx(f->unk_14['1']);
                } else {
                    wordWidth += Unk_fx(f->unk_14[ch]);
                }
            }
            if (j < lineStart) {
                j = i;
                wordWidth = Unk_fx(f->unk_14[c]);
                breakGlyph = count;
            } else {
                breakGlyph = count - (i - j) + 1;
                if ((u8)s[i] == ' ' || (u8)s[i] == '\n') {
                    breakGlyph--;
                }
            }
            if ((u8)s[j] == ' ') {
                do {
                    j++;
                    wordWidth += Unk_fx(f->unk_14[' ']);
                } while ((u8)s[j] == ' ');
            }
        }
        if (newline) {
            s32 shift = 0;
            fx32 w = x - x0 - wordWidth;
            if (w > size->x) {
                size->x = w;
            }
            if (halign == 1) {
                shift = -w / 2;
            } else if (halign == 2) {
                shift = -w;
            }
            if (shift != 0) {
                for (; lineGlyph < breakGlyph; lineGlyph++) {
                    glyphs[lineGlyph].unk_00.x += shift;
                }
            }
            lineStart = i;
            x = x0;
            y += f->unk_10;
            lineGlyph = breakGlyph;
            for (; (u32)j <= i; j++) {
                Unk_0208b3b8& g = glyphs[breakGlyph];
                g.unk_00.x = x;
                g.unk_00.y = y;
                x += Unk_fx(f->unk_14[(u8)s[j]]);
                breakGlyph++;
            }
        }
        if (place) {
            count++;
        }
    }
    glyphs.erase(glyphs.begin() + count, glyphs.end());
    s32 shift = 0;
    fx32 w = x - x0;
    if (w > size->x) {
        size->x = w;
    }
    if (halign == 1) {
        shift = -w / 2;
    } else if (halign == 2) {
        shift = -w;
    }
    if (shift != 0) {
        for (u32 k = lineGlyph; k < glyphs.size(); k++) {
            glyphs[k].unk_00.x += shift;
        }
    }
    u32 k;
    s32 vshift = 0;
    size->y = f->unk_10 + (y - y0);
    if (valign == 1) {
        vshift = -size->y / 2 + f->unk_10;
    } else if (valign == 2) {
        vshift = f->unk_10 - size->y;
    }
    if (vshift != 0) {
        for (k = 0; k < glyphs.size(); k++) {
            glyphs[k].unk_00.y += vshift;
        }
    }
}

extern "C" s32 func_0208a960(Unk_0208afe0* f, const char* s) {
    s32 w = 0;
    while ((u8)*s != 0) {
        u8 c = *s++;
        if (f->unk_114[c] == 0xff) {
            if (c == ' ') {
                w += Unk_fx(f->unk_14[' ']);
            } else if (c != '\n') {
                w += Unk_fx(f->unk_14['1']);
            }
        } else {
            w += Unk_fx(f->unk_14[c]);
        }
    }
    return w;
}

// REVISIT: a stand-in for the dropped functions whose strings are in the pool before "vector length error" (the
// template copies' string, pooled last): a newline, then MSL's basic_string messages, in the ROM's order. The original
// functions used std::string and are not in the ROM; nothing calls this and the link drops it. Not defined
// anywhere: the name is never needed.
extern "C" void func_0208a960_use(const char* s);
void func_0208a960_standin() {
    func_0208a960_use("\n");
    func_0208a960_use("basic_string: out_of_range");
    func_0208a960_use("basic_string: length_error");
    func_0208a960_use("basic_string::reserve length_error");
}
