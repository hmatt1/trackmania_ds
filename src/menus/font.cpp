// 0x0208a960..0x0208b8a4 (.text), 0x020e10d8..0x020e1174 (.data): one translation unit, Thumb. The font
// (Font), the text layout into glyphs and the glyph vector's copies. An object of its own: it has its own
// string pool (0x020e1104, after the font's vtable and allocate's string), and the node's object
// (src/menus/menu_node.cpp) has another and copies of the glyph vector of its own (0x0208e2ec..).
#include "menus/ui_nodes.h"

// A character's width in fx32. REVISIT: a macro, not an inline function: as a function the layout keeps the font
// in a register and its frame is smaller than the ROM's.
#define INT_TO_FX(w) ((s32)(0.5 + (double)((w) << 12)))

Font::Font(const SpriteNameId& cellsName_, const SpriteNameId& paletteName_, u32 lineHeight_, fx32 space, bool upper, const u8* widths_,
                           const u8* cells_)
    : cellsName(cellsName_), paletteName(paletteName_), lineHeight(lineHeight_) {
    for (u32 i = 0; i < 0x100; i++) {
        this->widths[i] = widths_[i] + 1;
    }
    memcpy(this->cells, cells_, 0x100);
    this->widths[' '] = space >> 12;
    if (upper) {
        for (int i = 'a'; i <= 'z'; i++) {
            this->cells[i] = this->cells[i - 0x20];
            this->widths[i] = this->widths[i - 0x20];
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
// Was func_0208afb8_standin: Font::~Font D1 stand-in — constructs a temporary Font.
void Font_D1_standin(const SpriteNameId& a) {
    Font t(a, a, 0, 0, false, 0, 0);
}

// REVISIT: see above.
// Was func_0208af88_standin: Font::~Font D0 stand-in — deletes a Font.
void Font_D0_standin(Font* font) {
    delete font;
}

// Lays the string out with the font into glyphs, from (x0, y0), wrapping at width; halign/valign: 0 left/top,
// 1 centre, 2 right/bottom. size gets the text's width and height.
// EVIDENCE: lays a string out with a Font into NodeSprites (word wrap at the width, alignment) and returns its size.
//   Was func_0208a9fc.
extern "C" void layoutText(FxSize2* size, Font* font, const char* text, std::vector<NodeSprite>& glyphs,
                              fx32 x0, fx32 y0, int halign, int valign, fx32 width) {
    BOOL place;
    u32 len = stringLength(text);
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
        u8 code = text[i];
        place = TRUE;
        BOOL newline = FALSE;
        if (font->cells[code] == 0xff) {
            if (code == '\n') {
                newline = TRUE;
                place = FALSE;
            } else if (code == ' ') {
                x += INT_TO_FX(font->widths[' ']);
                place = FALSE;
            } else {
                code = '1';
                if (font->cells['1'] == 0xff) {
                    place = FALSE;
                }
            }
        }
        if (place) {
            NodeSprite& glyph = glyphs[count];
            glyph.offset.x = x;
            glyph.offset.y = y;
            glyph.depth = 0;
            glyph.idleCell = font->cells[code];
            glyph.selectedCell = font->cells[code];
            glyph.pressedCell = font->cells[code];
            glyph.animated = 0;
            glyph.cellsName = font->cellsName;
            if (glyph.sprite != 0) {
                glyph.sprite->visible = 1;
                glyph.sprite->setCellsName(glyph.cellsName);
                glyph.sprite->setCharsName(glyph.cellsName);
                glyph.sprite->setPaletteName(font->paletteName);
                glyph.sprite->setCell(glyph.idleCell);
            }
            x += INT_TO_FX(font->widths[code]);
        }
        fx32 wordWidth = 0;
        int breakGlyph = count;
        int j = i;
        if (x > right) {
            newline = TRUE;
            for (; j >= lineStart; j--) {
                u8 ch = text[j];
                if (ch == ' ' || ch == '\n') {
                    break;
                }
                if (font->cells[ch] == 0xff) {
                    wordWidth += INT_TO_FX(font->widths['1']);
                } else {
                    wordWidth += INT_TO_FX(font->widths[ch]);
                }
            }
            if (j < lineStart) {
                j = i;
                wordWidth = INT_TO_FX(font->widths[code]);
                breakGlyph = count;
            } else {
                breakGlyph = count - (i - j) + 1;
                if ((u8)text[i] == ' ' || (u8)text[i] == '\n') {
                    breakGlyph--;
                }
            }
            if ((u8)text[j] == ' ') {
                do {
                    j++;
                    wordWidth += INT_TO_FX(font->widths[' ']);
                } while ((u8)text[j] == ' ');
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
                    glyphs[lineGlyph].offset.x += shift;
                }
            }
            lineStart = i;
            x = x0;
            y += font->lineHeight;
            lineGlyph = breakGlyph;
            for (; (u32)j <= i; j++) {
                NodeSprite& glyph = glyphs[breakGlyph];
                glyph.offset.x = x;
                glyph.offset.y = y;
                x += INT_TO_FX(font->widths[(u8)text[j]]);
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
            glyphs[k].offset.x += shift;
        }
    }
    u32 k;
    s32 vshift = 0;
    size->y = font->lineHeight + (y - y0);
    if (valign == 1) {
        vshift = -size->y / 2 + font->lineHeight;
    } else if (valign == 2) {
        vshift = font->lineHeight - size->y;
    }
    if (vshift != 0) {
        for (k = 0; k < glyphs.size(); k++) {
            glyphs[k].offset.y += vshift;
        }
    }
}

// EVIDENCE: the width of a string in a Font (the sum of its characters' widths). Was func_0208a960.
extern "C" s32 getTextWidth(Font* self, const char* text) {
    s32 w = 0;
    while ((u8)*text != 0) {
        u8 ch = *text++;
        if (self->cells[ch] == 0xff) {
            if (ch == ' ') {
                w += INT_TO_FX(self->widths[' ']);
            } else if (ch != '\n') {
                w += INT_TO_FX(self->widths['1']);
            }
        } else {
            w += INT_TO_FX(self->widths[ch]);
        }
    }
    return w;
}

// REVISIT: a stand-in for the dropped functions whose strings are in the pool before "vector length error" (the
// template copies' string, pooled last): a newline, then MSL's basic_string messages, in the ROM's order. The original
// functions used std::string and are not in the ROM; nothing calls this and the link drops it. Not defined
// anywhere: the name is never needed.
// Was func_0208a960_use: extern "C" declaration used to place getTextWidth's string-pool strings (getTextWidth was func_0208a960).
extern "C" void getTextWidth_use(const char* s);
// Was func_0208a960_standin: getTextWidth stand-in — references the string-pool strings via getTextWidth_use.
void getTextWidth_standin() {
    getTextWidth_use("\n");
    getTextWidth_use("basic_string: out_of_range");
    getTextWidth_use("basic_string: length_error");
    getTextWidth_use("basic_string::reserve length_error");
}

