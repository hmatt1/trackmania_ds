// 0x020aca90..0x020af860 (.text), 0x020d40f4..0x020d4194 (.init), 0x020db658..0x020db65c (.ctor),
// 0x020e2bb4..0x020e2dfc (.data: the string pool), 0x020ffcac..0x020ffd00 (.bss): one translation unit, Thumb except
// func_020ace10.
//
// Unk_020ffcac (data_020ffcac; src/unk_0203df5c.cpp creates it): the table of the interface's sprites, 162 entries
// (Unk_020af860: a cell resource, a size and the cells of four states) that func_020ace10 fills and hands to the font
// set (data_020ffc08) with the script "config/ui" and the font sprite "fonts/cell/font". The functions before it make
// texts and buttons at fixed places (the .bss positions): func_020acabc/func_020acaec a text (by its string or by its
// name in the string table), func_020acb1c/func_020acbd8 the same with the biggest font the width allows, the six
// after them the buttons of the pad's keys (func_02090de8's kinds), func_020aca90 the on-screen keyboard.
// The functions come in the reverse of their order here. Names are placeholders except where the code shows what a
// thing is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "unk_0208a960.h"
#include "unk_020ffbe0.h"

// ---- what the unit uses from elsewhere (dsd's names) ----

// The on-screen keyboard (src/unk_020b00e8.cpp); only its size and the functions used here.
struct Unk_020aca90 : Unk_0208e034 {
    u8 unk_94[0x150 - 0x94];

    Unk_020aca90();
    virtual ~Unk_020aca90();
    virtual s32 vf2();
    virtual void vf6(s32 language);
    virtual void vf7();
};

extern "C" {
Unk_Ptr<Unk_0208afe0> func_020910a4(Unk_020ffc08* m, int i);
Unk_0208fd8c* func_02090fa4(Unk_020ffc08* m, const char* s, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);
Unk_0208fd8c* func_02091010(Unk_020ffc08* m, const char* name, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);
Unk_0208e034* func_02090de8(Unk_020ffc08* m, u32 kind, u32 id, u32 keys, const Unk_Vec2& pos);
void func_020910bc(Unk_020ffc08* m, const Unk_02044310& path, const Unk_H& h, Unk_02091090_Entry* entries,
                   u32 count);
}

// ---- the unit ----

// REVISIT: an Unk_02091090_Entry (src/unk_0208a960.h), the type func_020910bc takes; named so for its constructor,
// which the next object has (0x020af860, src/unk_020af860.cpp).
struct Unk_020af860 {
    Unk_H unk_00;
    u16 unk_04;
    u16 unk_06;
    u8 unk_08;
    u8 unk_09;
    u8 unk_0A;
    u8 unk_0B;
    u8 unk_0C;
    s8 unk_0D;
    u8 unk_0E[2];

    Unk_020af860();
    ~Unk_020af860();
};

struct Unk_020ffcac {
    Unk_020af860 unk_00[162];

    Unk_020ffcac();
    void func_020ace10();
};

extern "C" {
Unk_020ffcac* data_020ffcac;
}

// The places of the texts and buttons, in the order the static initialiser (0x020d40f4) sets them (cb0 and cd8 are
// used by no function here).
// REVISIT: the eight unused statics among them only steer the .bss order to the ROM's (cb0, cb8, .., cf8): the
// compiler sorts the file's data by size with an unstable heapsort, so the ten equal-sized vectors come out in an
// order that depends on every item made before and after them (docs/2026-11-30_mwcc_compiler_behaviour.md). Without
// them the order is cf8, cc8, cb8, cd0, ce0, cd8, ce8, cf0, cb0, cc0; a search of the sort found no way with fewer
// than eight items. They stand in for whatever else the original file had (other headers' items, other data);
// nothing refers to them and the link drops them.
static Unk_Vec2 data_020ffce0(FX32_CONST(208), FX32_CONST(162));
static Unk_Vec2 data_020ffcd0(0, FX32_CONST(162));
static Unk_Vec2 data_020ffcd8(FX32_CONST(240), 0);
static Unk_Vec2 data_020ffcb0(0, 0);
static int Unk_020aca90_unused0;
static int Unk_020aca90_unused1[2];
static int Unk_020aca90_unused2[2];
static Unk_Vec2 data_020ffcf8(0, 0);
static int Unk_020aca90_unused3[8];
static int Unk_020aca90_unused4[2];
static int Unk_020aca90_unused5[2];
static int Unk_020aca90_unused6;
static Unk_Vec2 data_020ffcb8(FX32_CONST(209), 0);
static int Unk_020aca90_unused7[2];
static Unk_Vec2 data_020ffce8(0, FX32_CONST(4));
static Unk_Vec2 data_020ffcc0(0, FX32_CONST(134));
static Unk_Vec2 data_020ffcf0(FX32_CONST(247), FX32_CONST(70));
static Unk_Vec2 data_020ffcc8(FX32_CONST(247), FX32_CONST(78));

Unk_020ffcac::Unk_020ffcac() {
    func_020ace10();
}

// REVISIT: defined here, out of line, for its place before the constructor; it may be the inline copy of an
// Unk_02091090_Entry's destructor.
Unk_020af860::~Unk_020af860() {}

#include <nitro/code32.h>

static inline void set(Unk_020af860& e, const Unk_H& h, u16 w, u16 ht, u8 a, u8 b, u8 c, u8 d, u8 f, s8 g) {
    e.unk_00 = h;
    e.unk_04 = w;
    e.unk_06 = ht;
    e.unk_08 = a;
    e.unk_09 = b;
    e.unk_0A = c;
    e.unk_0B = d;
    e.unk_0C = f;
    e.unk_0D = g;
}

void Unk_020ffcac::func_020ace10() {
    set(unk_00[0], Unk_H(""), 0, 0, 0, 0, 0, 0, 0, 0);
    Unk_H h0("FE/Cell/Wireless");
    set(unk_00[1], h0, 16, 16, 0, 0, 0, 0, 0, 0);
    set(unk_00[2], h0, 16, 16, 1, 1, 1, 1, 0, 0);
    set(unk_00[3], h0, 16, 16, 2, 2, 2, 2, 0, 0);
    set(unk_00[4], h0, 16, 16, 3, 3, 3, 3, 0, 0);
    set(unk_00[5], h0, 16, 16, 4, 4, 4, 4, 0, 0);
    set(unk_00[6], h0, 16, 16, 5, 5, 5, 5, 0, 0);
    set(unk_00[7], h0, 16, 16, 6, 6, 6, 6, 0, 0);
    set(unk_00[8], h0, 16, 16, 7, 7, 7, 7, 0, 0);
    set(unk_00[9], h0, 16, 16, 8, 8, 8, 8, 0, 0);
    set(unk_00[10], h0, 16, 16, 9, 9, 9, 9, 0, 0);
    set(unk_00[11], h0, 16, 16, 10, 10, 10, 10, 0, 0);
    set(unk_00[12], h0, 16, 16, 11, 11, 11, 11, 0, 0);
    set(unk_00[13], h0, 16, 16, 12, 12, 12, 12, 0, 0);
    set(unk_00[14], h0, 16, 16, 13, 13, 13, 13, 0, 0);
    set(unk_00[15], h0, 16, 16, 14, 14, 14, 14, 0, 0);
    set(unk_00[16], h0, 16, 16, 15, 15, 15, 15, 0, 0);
    set(unk_00[17], h0, 16, 16, 16, 16, 16, 16, 0, 0);
    set(unk_00[18], h0, 16, 16, 17, 17, 17, 17, 0, 0);
    Unk_H h1("FE/Cell/arrows_cursor");
    set(unk_00[130], h1, 24, 16, 255, 0, 0, 255, 0, 0);
    set(unk_00[131], h1, 24, 16, 255, 5, 5, 255, 0, 0);
    set(unk_00[21], h1, 18, 8, 1, 1, 1, 1, 0, 0);
    set(unk_00[22], h1, 18, 8, 2, 2, 2, 2, 0, 0);
    set(unk_00[19], h1, 18, 8, 4, 4, 4, 4, 0, 0);
    set(unk_00[20], h1, 18, 8, 3, 3, 3, 3, 0, 0);
    Unk_H h2("Editor/Cell/A");
    set(unk_00[24], h2, 48, 30, 0, 0, 1, 2, 0, 0);
    Unk_H h3("FE/Cell/AB");
    set(unk_00[23], h3, 48, 30, 1, 1, 3, 5, 0, 0);
    set(unk_00[25], h3, 48, 30, 0, 0, 2, 4, 0, 0);
    Unk_H h4("FE/Cell/BottomBarSprite");
    set(unk_00[28], h4, 255, 31, 0, 0, 0, 0, 0, 0);
    Unk_H h5("FE/Cell/TopBarSprite");
    set(unk_00[29], h5, 255, 31, 0, 0, 0, 0, 0, 0);
    Unk_H h6("FE/Cell/Coppers");
    set(unk_00[133], h6, 19, 19, 0, 0, 0, 0, 0, 0);
    set(unk_00[134], h6, 19, 19, 1, 1, 1, 1, 0, 0);
    set(unk_00[135], h6, 19, 19, 2, 2, 2, 2, 0, 0);
    set(unk_00[136], h6, 28, 19, 4, 4, 4, 4, 0, 0);
    set(unk_00[137], h6, 37, 19, 3, 3, 3, 3, 0, 0);
    set(unk_00[138], h6, 19, 19, 6, 6, 6, 6, 0, 0);
    Unk_H h7("FE/Cell/ShopSprites");
    set(unk_00[97], h7, 38, 28, 2, 2, 2, 2, 0, 0);
    set(unk_00[98], h7, 26, 23, 1, 1, 1, 1, 0, 0);
    set(unk_00[99], h7, 41, 25, 0, 0, 0, 0, 0, 0);
    Unk_H h8("FE/Cell/LR");
    set(unk_00[26], h8, 46, 28, 0, 0, 2, 0, 0, 0);
    set(unk_00[27], h8, 46, 28, 1, 1, 3, 1, 0, 0);
    Unk_H h9("FE/Cell/ShopButtons");
    set(unk_00[30], h9, 73, 19, 0, 0, 2, 4, 0, 0);
    set(unk_00[31], h9, 73, 19, 1, 1, 3, 5, 0, 0);
    set(unk_00[32], h9, 73, 19, 4, 4, 4, 4, 0, 0);
    set(unk_00[33], h9, 73, 19, 5, 5, 5, 5, 0, 0);
    Unk_H h10("FE/Cell/UpDownMenuButtons");
    set(unk_00[34], h10, 256, 24, 0, 0, 2, 4, 0, 0);
    set(unk_00[35], h10, 256, 24, 1, 1, 3, 5, 0, 0);
    set(unk_00[36], h10, 256, 24, 4, 4, 4, 4, 0, 0);
    set(unk_00[37], h10, 256, 24, 5, 5, 5, 5, 0, 0);
    Unk_H h11("FE/Cell/UpDownMenuButtons_1bit");
    set(unk_00[38], h11, 15, 8, 0, 0, 4, 2, 0, 0);
    set(unk_00[39], h11, 15, 8, 1, 1, 5, 3, 0, 0);
    set(unk_00[40], h11, 15, 8, 2, 2, 2, 2, 0, 0);
    set(unk_00[41], h11, 15, 8, 3, 3, 3, 3, 0, 0);
    Unk_H h12("FE/Cell/MenuIcons");
    set(unk_00[42], h12, 24, 24, 0, 0, 0, 0, 0, 0);
    set(unk_00[43], h12, 24, 24, 1, 1, 1, 1, 0, 0);
    set(unk_00[44], h12, 24, 24, 2, 2, 2, 2, 0, 0);
    set(unk_00[45], h12, 24, 24, 3, 3, 3, 3, 0, 0);
    set(unk_00[46], h12, 24, 24, 4, 4, 4, 4, 0, 0);
    set(unk_00[47], h12, 24, 24, 5, 5, 5, 5, 0, 0);
    set(unk_00[48], h12, 24, 24, 6, 6, 6, 6, 0, 0);
    set(unk_00[49], h12, 24, 24, 7, 7, 7, 7, 0, 0);
    set(unk_00[50], h12, 24, 24, 8, 8, 8, 8, 0, 0);
    set(unk_00[51], h12, 24, 24, 9, 9, 9, 9, 0, 0);
    set(unk_00[52], h12, 24, 24, 10, 10, 10, 10, 0, 0);
    set(unk_00[53], h12, 24, 24, 11, 11, 11, 11, 0, 0);
    set(unk_00[54], h12, 24, 24, 12, 12, 12, 12, 0, 0);
    set(unk_00[55], h12, 24, 24, 13, 13, 13, 13, 0, 0);
    set(unk_00[56], h12, 24, 24, 14, 14, 14, 14, 0, 0);
    set(unk_00[57], h12, 24, 24, 15, 15, 15, 15, 0, 0);
    set(unk_00[58], h12, 24, 24, 16, 16, 16, 16, 0, 0);
    set(unk_00[59], h12, 24, 24, 17, 17, 17, 17, 0, 0);
    set(unk_00[60], h12, 24, 24, 18, 18, 18, 18, 0, 0);
    set(unk_00[61], h12, 24, 24, 19, 19, 19, 19, 0, 0);
    set(unk_00[62], h12, 24, 24, 20, 20, 20, 20, 0, 0);
    set(unk_00[63], h12, 24, 24, 21, 21, 21, 21, 0, 0);
    set(unk_00[64], h12, 24, 24, 22, 22, 22, 22, 0, 0);
    set(unk_00[65], h12, 24, 24, 23, 23, 23, 23, 0, 0);
    set(unk_00[66], h12, 24, 24, 24, 24, 24, 24, 0, 0);
    set(unk_00[67], h12, 24, 24, 25, 25, 25, 25, 0, 0);
    set(unk_00[68], h12, 24, 24, 26, 26, 26, 26, 0, 0);
    set(unk_00[69], h12, 24, 24, 27, 27, 27, 27, 0, 0);
    set(unk_00[70], h12, 24, 24, 28, 28, 28, 28, 0, 0);
    set(unk_00[71], h12, 24, 24, 29, 29, 29, 29, 0, 0);
    set(unk_00[72], h12, 24, 24, 30, 30, 30, 30, 0, 0);
    set(unk_00[73], h12, 24, 24, 31, 31, 31, 31, 0, 0);
    set(unk_00[74], h12, 24, 24, 32, 32, 32, 32, 0, 0);
    set(unk_00[75], h12, 24, 24, 33, 33, 33, 33, 0, 0);
    set(unk_00[76], h12, 24, 24, 34, 34, 34, 34, 0, 0);
    set(unk_00[77], h12, 24, 24, 35, 35, 35, 35, 0, 0);
    set(unk_00[78], h12, 24, 24, 36, 36, 36, 36, 0, 0);
    set(unk_00[79], h12, 24, 24, 37, 37, 37, 37, 0, 0);
    set(unk_00[80], h12, 24, 24, 38, 38, 38, 38, 0, 0);
    set(unk_00[81], h12, 24, 24, 39, 39, 39, 39, 0, 0);
    set(unk_00[82], h12, 24, 24, 40, 40, 40, 40, 0, 0);
    set(unk_00[83], h12, 24, 24, 41, 41, 41, 41, 0, 0);
    set(unk_00[84], h12, 24, 24, 42, 42, 42, 42, 0, 0);
    set(unk_00[85], h12, 24, 24, 43, 43, 43, 43, 0, 0);
    set(unk_00[86], h12, 24, 24, 44, 44, 44, 44, 0, 0);
    set(unk_00[87], h12, 24, 24, 45, 45, 45, 45, 0, 0);
    set(unk_00[88], h12, 24, 24, 46, 46, 46, 46, 0, 0);
    set(unk_00[89], h12, 24, 24, 47, 47, 47, 47, 0, 0);
    set(unk_00[90], h12, 24, 24, 48, 48, 48, 48, 0, 0);
    set(unk_00[91], h12, 24, 24, 49, 49, 49, 49, 0, 0);
    set(unk_00[92], h12, 24, 24, 50, 50, 50, 50, 0, 0);
    set(unk_00[93], h12, 24, 24, 51, 51, 51, 51, 0, 0);
    set(unk_00[94], h12, 24, 24, 52, 52, 52, 52, 0, 0);
    set(unk_00[95], h12, 24, 24, 53, 53, 53, 53, 0, 0);
    set(unk_00[96], h12, 24, 24, 54, 54, 54, 54, 0, 0);
    Unk_H h13("FE/Cell/DataFilters_1Bit");
    set(unk_00[149], h13, 29, 29, 0, 1, 0, 0, 0, 0);
    set(unk_00[150], h13, 29, 29, 2, 3, 2, 2, 0, 0);
    set(unk_00[151], h13, 29, 29, 4, 5, 4, 4, 0, 0);
    set(unk_00[152], h13, 29, 29, 6, 7, 6, 6, 0, 0);
    set(unk_00[153], h13, 29, 29, 10, 11, 10, 10, 0, 0);
    set(unk_00[154], h13, 29, 29, 10, 11, 10, 10, 0, 0);
    set(unk_00[155], h13, 29, 29, 8, 9, 8, 8, 0, 0);
    set(unk_00[156], h13, 29, 29, 15, 16, 15, 15, 0, 0);
    set(unk_00[157], h13, 29, 29, 13, 14, 13, 13, 0, 0);
    set(unk_00[158], h13, 29, 29, 10, 11, 10, 10, 0, 0);
    set(unk_00[159], h13, 1, 29, 12, 12, 12, 12, 0, 0);
    set(unk_00[161], Unk_H("fe/cell/wificonnectionframes"), 16, 16, 0, 0, 0, 0, 0, 0);
    Unk_H h14("FE/Cell/LanguageSelectHighlight");
    set(unk_00[132], h14, 58, 44, 255, 0, 0, 255, 0, 0);
    Unk_H h15("FE/Cell/NameEntryBGSprites");
    set(unk_00[126], h15, 16, 16, 5, 5, 5, 5, 0, 0);
    set(unk_00[129], h15, 35, 16, 3, 3, 7, 7, 0, 0);
    set(unk_00[127], h15, 40, 16, 0, 0, 4, 4, 0, 0);
    set(unk_00[128], h15, 102, 16, 2, 2, 6, 6, 0, 0);
    Unk_H h16("Editor/Cell/EditorSprites");
    set(unk_00[100], h16, 21, 32, 255, 255, 14, 20, 0, 0);
    set(unk_00[108], h16, 22, 23, 255, 255, 9, 18, 0, 0);
    set(unk_00[109], h16, 22, 23, 255, 255, 10, 19, 0, 0);
    set(unk_00[112], h16, 22, 32, 255, 11, 11, 255, 0, 0);
    set(unk_00[113], h16, 22, 32, 255, 12, 12, 43, 0, 0);
    set(unk_00[114], h16, 24, 32, 255, 13, 13, 255, 0, 0);
    set(unk_00[115], h16, 24, 24, 17, 17, 17, 17, 0, 0);
    set(unk_00[120], h16, 32, 32, 41, 41, 41, 41, 0, 0);
    set(unk_00[101], h16, 23, 24, 29, 29, 0, 29, 0, 0);
    set(unk_00[102], h16, 23, 24, 30, 30, 1, 30, 0, 0);
    set(unk_00[103], h16, 23, 24, 31, 31, 2, 31, 0, 0);
    set(unk_00[104], h16, 23, 24, 32, 32, 3, 32, 0, 0);
    set(unk_00[105], h16, 23, 24, 33, 33, 4, 33, 0, 0);
    set(unk_00[106], h16, 23, 24, 34, 34, 5, 34, 0, 0);
    set(unk_00[107], h16, 23, 24, 35, 35, 6, 35, 0, 0);
    set(unk_00[111], h16, 24, 22, 255, 255, 7, 255, 0, 0);
    set(unk_00[110], h16, 24, 22, 255, 255, 8, 255, 0, 0);
    set(unk_00[116], h16, 23, 26, 16, 16, 15, 16, 0, 0);
    set(unk_00[121], h16, 20, 31, 21, 21, 23, 21, 0, 0);
    set(unk_00[122], h16, 20, 31, 22, 22, 24, 22, 0, 0);
    set(unk_00[123], h16, 29, 27, 25, 25, 27, 25, 0, 0);
    set(unk_00[124], h16, 29, 27, 26, 26, 28, 26, 0, 0);
    Unk_H h17("Editor/Cell/EditorLeftRightButtons");
    set(unk_00[118], h17, 32, 32, 2, 2, 4, 0, 0, 0);
    set(unk_00[119], h17, 32, 32, 3, 3, 5, 1, 0, 0);
    Unk_H h18("Editor/Cell/ContextSensitiveSprites");
    set(unk_00[125], h18, 32, 32, 0, 0, 0, 0, 0, 0);
    Unk_H h19("Editor/Cell/MemoryUsage");
    set(unk_00[117], h19, 128, 8, 0, 0, 0, 0, 0, 0);
    Unk_H h20("HUD/Cell/AB");
    set(unk_00[140], h20, 48, 30, 0, 0, 1, 0, 0, 0);
    set(unk_00[141], h20, 48, 30, 2, 2, 3, 2, 0, 0);
    Unk_H h21("HUD/Cell/Coppers");
    set(unk_00[142], h21, 19, 19, 0, 0, 0, 0, 0, 0);
    set(unk_00[143], h21, 19, 19, 1, 1, 1, 1, 0, 0);
    set(unk_00[144], h21, 19, 19, 2, 2, 2, 2, 0, 0);
    set(unk_00[145], h21, 48, 19, 3, 3, 3, 3, 0, 0);
    set(unk_00[139], h21, 24, 24, 4, 4, 4, 4, 0, 0);
    set(unk_00[146], h21, 19, 19, 6, 6, 6, 6, 0, 0);
    Unk_H h22("HUD/Cell/PauseDividers");
    set(unk_00[147], h22, 128, 8, 0, 0, 0, 0, 0, 0);
    set(unk_00[148], h22, 128, 8, 1, 1, 1, 1, 0, 0);
    Unk_H h23("FE/Cell/PlayerIcon");
    set(unk_00[160], h23, 21, 23, 0, 0, 0, 0, 0, 0);
    func_020910bc(data_020ffc08, Unk_02044310("config/ui"), Unk_H("fonts/cell/font"), (Unk_02091090_Entry*)unk_00, 162);

}

#include <nitro/codereset.h>

// A text of the string table by its name, as func_02091010 takes it.
static inline const char* text(const char* name) {
    Unk_020ffbe0* t = data_020ffbe0;
    return func_0208a4a4(t, func_0208a4c8(t, name));
}

extern "C" {

Unk_0208e034* func_020acddc(Unk_020ffcac* p, u32 kind) {
    Unk_0208e034* n = func_02090de8(data_020ffc08, kind, 0x3e8, 1, data_020ffce0);
    n->unk_50 = 0;
    n->unk_51 = 0;
    return n;
}

Unk_0208e034* func_020acd98(Unk_020ffcac* p, u32 kind) {
    Unk_0208e034* n = func_02090de8(data_020ffc08, kind, 0x3e9, 2, data_020ffcd0);
    n->unk_50 = 0;
    n->unk_51 = 0;
    n->unk_70 = data_020ffc08->unk_28;
    return n;
}

Unk_0208e034* func_020acd60(Unk_020ffcac* p, u32 kind) {
    Unk_0208e034* n = func_02090de8(data_020ffc08, kind, 0x3ec, 0x200, data_020ffcf8);
    n->unk_50 = 0;
    n->unk_51 = 0;
    return n;
}

Unk_0208e034* func_020acd28(Unk_020ffcac* p, u32 kind) {
    Unk_0208e034* n = func_02090de8(data_020ffc08, kind, 0x3ed, 0x100, data_020ffcb8);
    n->unk_50 = 0;
    n->unk_51 = 0;
    return n;
}

Unk_0208e034* func_020accf4(Unk_020ffcac* p, u32 kind) {
    Unk_0208e034* n = func_02090de8(data_020ffc08, kind, 0x3ee, 0x40, data_020ffce8);
    n->unk_50 = 0;
    n->unk_51 = 0;
    return n;
}

Unk_0208e034* func_020accc0(Unk_020ffcac* p, u32 kind) {
    Unk_0208e034* n = func_02090de8(data_020ffc08, kind, 0x3ef, 0x80, data_020ffcc0);
    n->unk_50 = 0;
    n->unk_51 = 0;
    return n;
}

Unk_0208fd8c* func_020acbd8(Unk_020ffcac* p, const char* name) {
    int w = func_0208a960(func_020910a4(data_020ffc08, 4).ptr, text(name));
    int font;
    if (w < 0xf8000) {
        font = 4;
    } else {
        font = 3;
    }
    if (font == 3) {
        int w3 = func_0208a960(func_020910a4(data_020ffc08, 3).ptr, text(name));
        if (w3 > 0xf7000) {
            font = 2;
        }
    }
    return func_02091010(data_020ffc08, name, data_020ffcf0.x, data_020ffcf0.y, font, 2, 2, 0xfc000);
}

Unk_0208fd8c* func_020acb1c(Unk_020ffcac* p, const char* s) {
    int w = func_0208a960(func_020910a4(data_020ffc08, 4).ptr, s);
    int font;
    if (w < 0xf8000) {
        font = 4;
    } else {
        font = 3;
    }
    if (font == 3) {
        int w3 = func_0208a960(func_020910a4(data_020ffc08, 3).ptr, s);
        if (w3 > 0xf7000) {
            font = 2;
        }
    }
    return func_02090fa4(data_020ffc08, s, data_020ffcf0.x, data_020ffcf0.y, font, 2, 2, 0xfc000);
}

Unk_0208fd8c* func_020acaec(Unk_020ffcac* p, const char* name) {
    return func_02091010(data_020ffc08, name, data_020ffcc8.x, data_020ffcc8.y, 1, 2, 2, 0xfc000);
}

Unk_0208fd8c* func_020acabc(Unk_020ffcac* p, const char* s) {
    return func_02090fa4(data_020ffc08, s, data_020ffcc8.x, data_020ffcc8.y, 1, 2, 2, 0xfc000);
}

Unk_020aca90* func_020aca90(Unk_020ffcac* p, s32 language) {
    Unk_020aca90* k = new Unk_020aca90;
    k->vf6(language);
    return k;
}
}
