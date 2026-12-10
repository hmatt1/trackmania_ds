// 0x02090c14..0x020912f8 (.text), 0x020e1284..0x020e1300 (.data), 0x020ffc08 (.bss): one translation unit, Thumb.
//
// The font set behind data_020ffc08 (Unk_020ffc08, src/unk_0208a960.h): its constructor (NitroMain calls it), the
// loader that reads five fonts from a script ("font20" to "font48": "resource", "height", "spaceWidth",
// "upperCaseOnly" and the "glyphs" table, a character and its width each), and the functions that make the texts'
// nodes from it; and three functions of a text's character (Unk_0208b3b8) that set its sprite from an entry.
// The object has the functions in the reverse of this file's order.
// The object has no -1 halfwords of src/unk_020069b8.h's func_02044db4 (see there).
#define UNK_020069B8_NO_FUNC_02044DB4
#include "unk_0208a960.h"
#include "unk_02053a78.h"
#include "unk_02060a0c.h"

extern "C" void* func_0207a784(Unk_020fbef4* pool, u32 size, u32 b);
inline void* operator new(size_t size, Unk_020fbef4& pool) {
    return func_0207a784(&pool, size, size);
}

static inline void setCell(Unk_02070894* s, u16 cell) {
    s->unk_4E_6 = 0;
    s->unk_46 = cell;
}

extern "C" {
Unk_020ffc08* data_020ffc08;


// REVISIT: a stand-in for the order of the strings in the pool (the ROM's: the five font names, then "resource",
// "height", "spaceWidth", "upperCaseOnly", "glyphs"). The pointers below are defined in the order that gives the
// ROM's order of them in .data (the size sort's, with this array in the batch), which alone would put their strings
// in another order; this array, which nothing reads (the link drops it), has the strings first. What the original
// source had is not known.
static const char* s_strings_standin[10] = {"font20", "font28", "font32", "font40", "font48",
                                           "resource", "height", "spaceWidth", "upperCaseOnly", "glyphs"};

const char* data_020e1298[5] = {"font20", "font28", "font32", "font40", "font48"};
const char* data_020e128c = "height";
const char* data_020e1284 = "spaceWidth";
const char* data_020e1294 = "upperCaseOnly";
const char* data_020e1288 = "glyphs";
const char* data_020e1290 = "resource";
}

Unk_020ffc08::Unk_020ffc08() : unk_18(0), unk_1C(0), unk_20(1) {}

extern "C" {

void func_020910bc(Unk_020ffc08* m, const Unk_02044310& path, const Unk_H& h, Unk_02091090_Entry* entries,
                   u32 count) {
    Unk_02060598_Ptr obj = Unk_02060a0c::getInstance()->func_02060598(path);
    for (u32 i = 0; i < 5; i++) {
        Unk_02053a78 font = obj->getGlobal(data_020e1298[i]);
        Unk_H res(font.getString(data_020e1290));
        fx32 height = font.getNumber(data_020e128c);
        fx32 space = font.getNumber(data_020e1284);
        bool upper = font.getBool(data_020e1294);
        u8 widths[0x100];
        u8 cells[0x100];
        memset(widths, 0, sizeof(widths));
        memset(cells, 0xff, sizeof(cells));
        Unk_02053a78 glyphs = font.get(data_020e1288);
        u8 n = 0;
        for (Unk_02053a78 key = glyphs.first(); key.type != 0; key = glyphs.next(key)) {
            Unk_02053a78 g = glyphs.get(key);
            u8 c = *g.getString(0);
            widths[c] = g.getNumber(1) >> FX32_SHIFT;
            cells[c] = n++;
        }
        m->unk_04[i] = new Unk_0208afe0(res, h, height, space, upper, widths, cells);
    }
    m->unk_00 = h;
    m->unk_18 = entries;
    m->unk_1C = count;
}

Unk_Ptr<Unk_0208afe0> func_020910a4(Unk_020ffc08* m, int i) {
    return m->unk_04[i];
}

Unk_02091090_Entry* func_02091090(Unk_020ffc08* m, u32 i) {
    if (i >= m->unk_1C) {
        return m->unk_18;
    }
    return &m->unk_18[i];
}

Unk_0208fd8c* func_02090fa4(Unk_020ffc08* m, const char* s, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);

Unk_0208fd8c* func_02091010(Unk_020ffc08* m, const char* name, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width) {
    Unk_020ffbe0* t = data_020ffbe0;
    const char* s = func_0208a4a4(t, func_0208a4c8(t, name));
    return func_02090fa4(m, s, x, y, font, halign, valign, width);
}

Unk_0208fd8c* func_02090fa4(Unk_020ffc08* m, const char* s, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width) {
    return new Unk_0208fd8c(s, x, y, func_020910a4(m, font), halign, valign, width);
}

Unk_0208e034* func_02090f14(Unk_020ffc08* m, const Unk_H& res, int cell, const Unk_Vec2& pos) {
    Unk_0208b3b8 g;
    g.unk_00 = Unk_Vec2(0, 0);
    g.unk_10 = 0;
    g.unk_11 = cell;
    g.unk_12 = cell;
    g.unk_13 = cell;
    g.unk_14 = cell;
    g.unk_15 = 0;
    g.unk_08 = res;
    Unk_0208e034* n = new Unk_0208e034(pos.x, pos.y, 0, 0, -1);
    n->func_0208db68(g);
    n->unk_50 = 0;
    n->unk_51 = 0;
    return n;
}

Unk_0208e034* func_02090e0c(Unk_020ffc08* m, u32 kind, const Unk_Vec2& pos) {
    Unk_02091090_Entry* e = func_02091090(m, kind);
    Unk_0208e034* n = new Unk_0208e034(pos.x, pos.y, (fx32)(0.5 + (double)(e->unk_04 << FX32_SHIFT)),
                                       (fx32)(0.5 + (double)(e->unk_06 << FX32_SHIFT)), -1);
    n->unk_70 = m->unk_24;
    n->unk_74 = m->unk_2C;
    n->unk_50 = 0;
    n->unk_51 = 0;
    if (kind != 0) {
        Unk_0208b3b8 g;
        g.unk_00 = Unk_Vec2(0, 0);
        g.unk_10 = e->unk_0D;
        g.unk_11 = e->unk_08;
        g.unk_12 = e->unk_09;
        g.unk_13 = e->unk_0A;
        g.unk_14 = e->unk_0B;
        g.unk_15 = e->unk_0C;
        g.unk_08 = e->unk_00;
        n->func_0208db68(g);
    }
    return n;
}

Unk_0208e034* func_02090de8(Unk_020ffc08* m, u32 kind, u32 id, u32 keys, const Unk_Vec2& pos) {
    Unk_0208e034* n = func_02090e0c(m, kind, pos);
    n->unk_38 = keys;
    n->unk_08 = id;
    n->unk_50 = 1;
    n->unk_51 = 1;
    return n;
}

Unk_0208e034* func_02090d94(Unk_020ffc08* m, u32 kind, u32 id, u32 keys, const Unk_Vec2& pos) {
    Unk_0208e034* n = func_02090e0c(m, kind, pos);
    n->unk_70 = Unk_02060e30_Name();
    n->unk_74 = Unk_02060e30_Name();
    n->unk_38 = keys;
    n->unk_08 = id;
    n->unk_50 = 0;
    n->unk_51 = 0;
    return n;
}

}  // extern "C"

static inline void setOtherCell(Unk_02070894* s, u16 cell) {
    s->unk_4E_6 = 1;
    s->unk_42 = cell;
}

extern "C" {

// Makes the character's sprite.
void func_02090cd4(Unk_0208b3b8* g) {
    g->unk_0C = new (data_020fbef4) Unk_02070894(g->unk_08, data_020ffc08->unk_00, 0, 0, g->unk_11);
    if (g->unk_15 != 0) {
        Unk_02070894* s = g->unk_0C;
        s->unk_20 = g->unk_08;
        s->unk_4E_3 = 1;
        setOtherCell(g->unk_0C, g->unk_11);
    }
    g->unk_0C->unk_10 = g->unk_11 != 0xff;
}

}  // extern "C"

extern "C" {

// Takes the entry's cells and depth; the sprite keeps showing the cell of the same state.
void func_02090c38(Unk_0208b3b8* g, const Unk_02091090_Entry* e) {
    g->unk_10 = e->unk_0D;
    Unk_02070894* s = g->unk_0C;
    if (s != 0) {
        u16 cur = s->unk_46;
        if (g->unk_12 == cur) {
            setCell(s, e->unk_09);
        } else if (g->unk_13 == cur) {
            setCell(s, e->unk_0A);
        } else if (g->unk_14 == cur) {
            setCell(s, e->unk_0B);
        } else {
            setCell(s, e->unk_08);
        }
    }
    g->unk_11 = e->unk_08;
    g->unk_12 = e->unk_09;
    g->unk_13 = e->unk_0A;
    g->unk_14 = e->unk_0B;
    g->unk_15 = e->unk_0C;
}

void func_02090c14(Unk_0208b3b8* g, u8 cell) {
    g->unk_11 = cell;
    g->unk_12 = cell;
    g->unk_13 = cell;
    g->unk_14 = cell;
    Unk_02070894* s = g->unk_0C;
    if (s != 0) {
        setCell(s, cell);
    }
}

}  // extern "C"
