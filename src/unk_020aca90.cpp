// 0x020aca90..0x020af860 (.text), 0x020d40f4..0x020d4194 (.init), 0x020db658..0x020db65c (.ctor),
// 0x020e2bb4..0x020e2dfc (.data: the string pool), 0x020ffcac..0x020ffd00 (.bss): one translation unit, Thumb except
// fillUiSprites.
//
// UiSpriteTable (uiSpriteTable; src/unk_0203df5c.cpp creates it): the table of the interface's sprites, 162 entries
// (Unk_020af860: a cell resource, a size and the cells of four states) that fillUiSprites fills and hands to the font
// set (uiFactory) with the script "config/ui" and the font sprite "fonts/cell/font". The functions before it make
// texts and buttons at fixed places (the .bss positions): makeSubtitle/makeSubtitleByName a text (by its string or by its
// name in the string table), makeFittedText/makeFittedTextByName the same with the biggest font the width allows, the six
// after them the buttons of the pad's keys (makeButton's kinds), makeKeyboard the on-screen keyboard.
// The functions come in the reverse of their order here. Names are placeholders except where the code shows what a
// thing is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "unk_0208a960.h"
#include "unk_020ffbe0.h"

// ---- what the unit uses from elsewhere (dsd's names) ----

// The on-screen keyboard (src/unk_020b00e8.cpp); only its size and the functions used here.
struct OnScreenKeyboard : MenuNode {
    u8 unk_94[0x150 - 0x94];

    OnScreenKeyboard();
    virtual ~OnScreenKeyboard();
    virtual s32 update();
    virtual void setLanguage(s32 language);
    virtual void toggleAccents();
};

extern "C" {
Unk_Ptr<Font> getFont(UiFactory* self, int fontIndex);
TextNode* makeText(UiFactory* self, const char* s, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);
TextNode* makeTextByName(UiFactory* self, const char* name, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);
MenuNode* makeButton(UiFactory* self, u32 kind, u32 id, u32 keys, const Unk_Vec2& pos);
void loadFonts(UiFactory* self, const ScriptName& path, const Unk_H& paletteName, UiSpriteEntry* entries,
                   u32 count);
}

// ---- the unit ----

// REVISIT: a UiSpriteEntry (src/unk_0208a960.h), the type loadFonts takes; named so for its constructor,
// which the next object has (0x020af860, src/unk_020af860.cpp).
// NOTE: the same 16-byte entry as UiSpriteEntry (src/unk_0208a960.h), declared here for its
//   constructor/destructor symbols (0x020af860); fields named as UiSpriteEntry's.
struct Unk_020af860 {
    Unk_H cellsName;
    u16 width;
    u16 height;
    u8 idleCell;
    u8 selectedCell;
    u8 pressedCell;
    u8 unk_0B;
    u8 animated;
    s8 depth;
    u8 unk_0E[2];

    Unk_020af860();
    ~Unk_020af860();
};

// EVIDENCE: fills the 162 UI sprite entries ("FE/Cell/Wireless", "FE/Cell/AB", "FE/Cell/LR", "HUD/Cell/Coppers", ...)
//   and hands them to loadFonts with "config/ui" and "fonts/cell/font". Was Unk_020ffcac.
struct UiSpriteTable {
    Unk_020af860 entries[162];  // EVIDENCE: the 162 entries. Was unk_00.

    UiSpriteTable();
    void fillUiSprites();
};

extern "C" {
// EVIDENCE: the one UiSpriteTable (src/unk_0203df5c.cpp makes it). Was data_020ffcac.
UiSpriteTable* uiSpriteTable;
}

// The places of the texts and buttons, in the order the static initialiser (0x020d40f4) sets them (cb0 and cd8 are
// used by no function here).
// REVISIT: the eight unused statics among them only steer the .bss order to the ROM's (cb0, cb8, .., cf8): the
// compiler sorts the file's data by size with an unstable heapsort, so the ten equal-sized vectors come out in an
// order that depends on every item made before and after them (docs/2026-11-30_mwcc_compiler_behaviour.md). Without
// them the order is cf8, cc8, cb8, cd0, ce0, cd8, ce8, cf0, cb0, cc0; a search of the sort found no way with fewer
// than eight items. They stand in for whatever else the original file had (other headers' items, other data);
// nothing refers to them and the link drops them.
// EVIDENCE: the positions the static initialiser gives the buttons below: A (208, 162) and B (0, 162) at the bottom
//   corners, L (0, 0) and R (209, 0) at the top ones, up (0, 4), down (0, 134); fittedTextPos (247, 70) for
//   makeFittedText. Were data_020ffce0, data_020ffcd0, data_020ffcf8, data_020ffcb8, data_020ffce8, data_020ffcc0,
//   data_020ffcf0.
static Unk_Vec2 aButtonPos(FX32_CONST(208), FX32_CONST(162));
static Unk_Vec2 bButtonPos(0, FX32_CONST(162));
static Unk_Vec2 data_020ffcd8(FX32_CONST(240), 0);
static Unk_Vec2 data_020ffcb0(0, 0);
static int Unk_020aca90_unused0;
static int Unk_020aca90_unused1[2];
static int Unk_020aca90_unused2[2];
static Unk_Vec2 lButtonPos(0, 0);
static int Unk_020aca90_unused3[8];
static int Unk_020aca90_unused4[2];
static int Unk_020aca90_unused5[2];
static int Unk_020aca90_unused6;
static Unk_Vec2 rButtonPos(FX32_CONST(209), 0);
static int Unk_020aca90_unused7[2];
static Unk_Vec2 upButtonPos(0, FX32_CONST(4));
static Unk_Vec2 downButtonPos(0, FX32_CONST(134));
static Unk_Vec2 fittedTextPos(FX32_CONST(247), FX32_CONST(70));
// EVIDENCE: where makeSubtitle/makeSubtitleByName put their text. Was data_020ffcc8.
static Unk_Vec2 subtitlePos(FX32_CONST(247), FX32_CONST(78));

UiSpriteTable::UiSpriteTable() {
    fillUiSprites();
}

// REVISIT: defined here, out of line, for its place before the constructor; it may be the inline copy of an
// UiSpriteEntry's destructor.
Unk_020af860::~Unk_020af860() {}

#include <nitro/code32.h>

static inline void set(Unk_020af860& e, const Unk_H& h, u16 w, u16 ht, u8 idleCell, u8 selectedCell, u8 pressedCell, u8 d, u8 animated, s8 depth) {
    e.cellsName = h;
    e.width = w;
    e.height = ht;
    e.idleCell = idleCell;
    e.selectedCell = selectedCell;
    e.pressedCell = pressedCell;
    e.unk_0B = d;
    e.animated = animated;
    e.depth = depth;
}

// EVIDENCE: sets each entry's cells resource, size and cells, then loadFonts(uiFactory, "config/ui",
//   "fonts/cell/font", entries, 162). Was func_020ace10.
void UiSpriteTable::fillUiSprites() {
    set(entries[0], Unk_H(""), 0, 0, 0, 0, 0, 0, 0, 0);
    Unk_H h0("FE/Cell/Wireless");
    set(entries[1], h0, 16, 16, 0, 0, 0, 0, 0, 0);
    set(entries[2], h0, 16, 16, 1, 1, 1, 1, 0, 0);
    set(entries[3], h0, 16, 16, 2, 2, 2, 2, 0, 0);
    set(entries[4], h0, 16, 16, 3, 3, 3, 3, 0, 0);
    set(entries[5], h0, 16, 16, 4, 4, 4, 4, 0, 0);
    set(entries[6], h0, 16, 16, 5, 5, 5, 5, 0, 0);
    set(entries[7], h0, 16, 16, 6, 6, 6, 6, 0, 0);
    set(entries[8], h0, 16, 16, 7, 7, 7, 7, 0, 0);
    set(entries[9], h0, 16, 16, 8, 8, 8, 8, 0, 0);
    set(entries[10], h0, 16, 16, 9, 9, 9, 9, 0, 0);
    set(entries[11], h0, 16, 16, 10, 10, 10, 10, 0, 0);
    set(entries[12], h0, 16, 16, 11, 11, 11, 11, 0, 0);
    set(entries[13], h0, 16, 16, 12, 12, 12, 12, 0, 0);
    set(entries[14], h0, 16, 16, 13, 13, 13, 13, 0, 0);
    set(entries[15], h0, 16, 16, 14, 14, 14, 14, 0, 0);
    set(entries[16], h0, 16, 16, 15, 15, 15, 15, 0, 0);
    set(entries[17], h0, 16, 16, 16, 16, 16, 16, 0, 0);
    set(entries[18], h0, 16, 16, 17, 17, 17, 17, 0, 0);
    Unk_H h1("FE/Cell/arrows_cursor");
    set(entries[130], h1, 24, 16, 255, 0, 0, 255, 0, 0);
    set(entries[131], h1, 24, 16, 255, 5, 5, 255, 0, 0);
    set(entries[21], h1, 18, 8, 1, 1, 1, 1, 0, 0);
    set(entries[22], h1, 18, 8, 2, 2, 2, 2, 0, 0);
    set(entries[19], h1, 18, 8, 4, 4, 4, 4, 0, 0);
    set(entries[20], h1, 18, 8, 3, 3, 3, 3, 0, 0);
    Unk_H h2("Editor/Cell/A");
    set(entries[24], h2, 48, 30, 0, 0, 1, 2, 0, 0);
    Unk_H h3("FE/Cell/AB");
    set(entries[23], h3, 48, 30, 1, 1, 3, 5, 0, 0);
    set(entries[25], h3, 48, 30, 0, 0, 2, 4, 0, 0);
    Unk_H h4("FE/Cell/BottomBarSprite");
    set(entries[28], h4, 255, 31, 0, 0, 0, 0, 0, 0);
    Unk_H h5("FE/Cell/TopBarSprite");
    set(entries[29], h5, 255, 31, 0, 0, 0, 0, 0, 0);
    Unk_H h6("FE/Cell/Coppers");
    set(entries[133], h6, 19, 19, 0, 0, 0, 0, 0, 0);
    set(entries[134], h6, 19, 19, 1, 1, 1, 1, 0, 0);
    set(entries[135], h6, 19, 19, 2, 2, 2, 2, 0, 0);
    set(entries[136], h6, 28, 19, 4, 4, 4, 4, 0, 0);
    set(entries[137], h6, 37, 19, 3, 3, 3, 3, 0, 0);
    set(entries[138], h6, 19, 19, 6, 6, 6, 6, 0, 0);
    Unk_H h7("FE/Cell/ShopSprites");
    set(entries[97], h7, 38, 28, 2, 2, 2, 2, 0, 0);
    set(entries[98], h7, 26, 23, 1, 1, 1, 1, 0, 0);
    set(entries[99], h7, 41, 25, 0, 0, 0, 0, 0, 0);
    Unk_H h8("FE/Cell/LR");
    set(entries[26], h8, 46, 28, 0, 0, 2, 0, 0, 0);
    set(entries[27], h8, 46, 28, 1, 1, 3, 1, 0, 0);
    Unk_H h9("FE/Cell/ShopButtons");
    set(entries[30], h9, 73, 19, 0, 0, 2, 4, 0, 0);
    set(entries[31], h9, 73, 19, 1, 1, 3, 5, 0, 0);
    set(entries[32], h9, 73, 19, 4, 4, 4, 4, 0, 0);
    set(entries[33], h9, 73, 19, 5, 5, 5, 5, 0, 0);
    Unk_H h10("FE/Cell/UpDownMenuButtons");
    set(entries[34], h10, 256, 24, 0, 0, 2, 4, 0, 0);
    set(entries[35], h10, 256, 24, 1, 1, 3, 5, 0, 0);
    set(entries[36], h10, 256, 24, 4, 4, 4, 4, 0, 0);
    set(entries[37], h10, 256, 24, 5, 5, 5, 5, 0, 0);
    Unk_H h11("FE/Cell/UpDownMenuButtons_1bit");
    set(entries[38], h11, 15, 8, 0, 0, 4, 2, 0, 0);
    set(entries[39], h11, 15, 8, 1, 1, 5, 3, 0, 0);
    set(entries[40], h11, 15, 8, 2, 2, 2, 2, 0, 0);
    set(entries[41], h11, 15, 8, 3, 3, 3, 3, 0, 0);
    Unk_H h12("FE/Cell/MenuIcons");
    set(entries[42], h12, 24, 24, 0, 0, 0, 0, 0, 0);
    set(entries[43], h12, 24, 24, 1, 1, 1, 1, 0, 0);
    set(entries[44], h12, 24, 24, 2, 2, 2, 2, 0, 0);
    set(entries[45], h12, 24, 24, 3, 3, 3, 3, 0, 0);
    set(entries[46], h12, 24, 24, 4, 4, 4, 4, 0, 0);
    set(entries[47], h12, 24, 24, 5, 5, 5, 5, 0, 0);
    set(entries[48], h12, 24, 24, 6, 6, 6, 6, 0, 0);
    set(entries[49], h12, 24, 24, 7, 7, 7, 7, 0, 0);
    set(entries[50], h12, 24, 24, 8, 8, 8, 8, 0, 0);
    set(entries[51], h12, 24, 24, 9, 9, 9, 9, 0, 0);
    set(entries[52], h12, 24, 24, 10, 10, 10, 10, 0, 0);
    set(entries[53], h12, 24, 24, 11, 11, 11, 11, 0, 0);
    set(entries[54], h12, 24, 24, 12, 12, 12, 12, 0, 0);
    set(entries[55], h12, 24, 24, 13, 13, 13, 13, 0, 0);
    set(entries[56], h12, 24, 24, 14, 14, 14, 14, 0, 0);
    set(entries[57], h12, 24, 24, 15, 15, 15, 15, 0, 0);
    set(entries[58], h12, 24, 24, 16, 16, 16, 16, 0, 0);
    set(entries[59], h12, 24, 24, 17, 17, 17, 17, 0, 0);
    set(entries[60], h12, 24, 24, 18, 18, 18, 18, 0, 0);
    set(entries[61], h12, 24, 24, 19, 19, 19, 19, 0, 0);
    set(entries[62], h12, 24, 24, 20, 20, 20, 20, 0, 0);
    set(entries[63], h12, 24, 24, 21, 21, 21, 21, 0, 0);
    set(entries[64], h12, 24, 24, 22, 22, 22, 22, 0, 0);
    set(entries[65], h12, 24, 24, 23, 23, 23, 23, 0, 0);
    set(entries[66], h12, 24, 24, 24, 24, 24, 24, 0, 0);
    set(entries[67], h12, 24, 24, 25, 25, 25, 25, 0, 0);
    set(entries[68], h12, 24, 24, 26, 26, 26, 26, 0, 0);
    set(entries[69], h12, 24, 24, 27, 27, 27, 27, 0, 0);
    set(entries[70], h12, 24, 24, 28, 28, 28, 28, 0, 0);
    set(entries[71], h12, 24, 24, 29, 29, 29, 29, 0, 0);
    set(entries[72], h12, 24, 24, 30, 30, 30, 30, 0, 0);
    set(entries[73], h12, 24, 24, 31, 31, 31, 31, 0, 0);
    set(entries[74], h12, 24, 24, 32, 32, 32, 32, 0, 0);
    set(entries[75], h12, 24, 24, 33, 33, 33, 33, 0, 0);
    set(entries[76], h12, 24, 24, 34, 34, 34, 34, 0, 0);
    set(entries[77], h12, 24, 24, 35, 35, 35, 35, 0, 0);
    set(entries[78], h12, 24, 24, 36, 36, 36, 36, 0, 0);
    set(entries[79], h12, 24, 24, 37, 37, 37, 37, 0, 0);
    set(entries[80], h12, 24, 24, 38, 38, 38, 38, 0, 0);
    set(entries[81], h12, 24, 24, 39, 39, 39, 39, 0, 0);
    set(entries[82], h12, 24, 24, 40, 40, 40, 40, 0, 0);
    set(entries[83], h12, 24, 24, 41, 41, 41, 41, 0, 0);
    set(entries[84], h12, 24, 24, 42, 42, 42, 42, 0, 0);
    set(entries[85], h12, 24, 24, 43, 43, 43, 43, 0, 0);
    set(entries[86], h12, 24, 24, 44, 44, 44, 44, 0, 0);
    set(entries[87], h12, 24, 24, 45, 45, 45, 45, 0, 0);
    set(entries[88], h12, 24, 24, 46, 46, 46, 46, 0, 0);
    set(entries[89], h12, 24, 24, 47, 47, 47, 47, 0, 0);
    set(entries[90], h12, 24, 24, 48, 48, 48, 48, 0, 0);
    set(entries[91], h12, 24, 24, 49, 49, 49, 49, 0, 0);
    set(entries[92], h12, 24, 24, 50, 50, 50, 50, 0, 0);
    set(entries[93], h12, 24, 24, 51, 51, 51, 51, 0, 0);
    set(entries[94], h12, 24, 24, 52, 52, 52, 52, 0, 0);
    set(entries[95], h12, 24, 24, 53, 53, 53, 53, 0, 0);
    set(entries[96], h12, 24, 24, 54, 54, 54, 54, 0, 0);
    Unk_H h13("FE/Cell/DataFilters_1Bit");
    set(entries[149], h13, 29, 29, 0, 1, 0, 0, 0, 0);
    set(entries[150], h13, 29, 29, 2, 3, 2, 2, 0, 0);
    set(entries[151], h13, 29, 29, 4, 5, 4, 4, 0, 0);
    set(entries[152], h13, 29, 29, 6, 7, 6, 6, 0, 0);
    set(entries[153], h13, 29, 29, 10, 11, 10, 10, 0, 0);
    set(entries[154], h13, 29, 29, 10, 11, 10, 10, 0, 0);
    set(entries[155], h13, 29, 29, 8, 9, 8, 8, 0, 0);
    set(entries[156], h13, 29, 29, 15, 16, 15, 15, 0, 0);
    set(entries[157], h13, 29, 29, 13, 14, 13, 13, 0, 0);
    set(entries[158], h13, 29, 29, 10, 11, 10, 10, 0, 0);
    set(entries[159], h13, 1, 29, 12, 12, 12, 12, 0, 0);
    set(entries[161], Unk_H("fe/cell/wificonnectionframes"), 16, 16, 0, 0, 0, 0, 0, 0);
    Unk_H h14("FE/Cell/LanguageSelectHighlight");
    set(entries[132], h14, 58, 44, 255, 0, 0, 255, 0, 0);
    Unk_H h15("FE/Cell/NameEntryBGSprites");
    set(entries[126], h15, 16, 16, 5, 5, 5, 5, 0, 0);
    set(entries[129], h15, 35, 16, 3, 3, 7, 7, 0, 0);
    set(entries[127], h15, 40, 16, 0, 0, 4, 4, 0, 0);
    set(entries[128], h15, 102, 16, 2, 2, 6, 6, 0, 0);
    Unk_H h16("Editor/Cell/EditorSprites");
    set(entries[100], h16, 21, 32, 255, 255, 14, 20, 0, 0);
    set(entries[108], h16, 22, 23, 255, 255, 9, 18, 0, 0);
    set(entries[109], h16, 22, 23, 255, 255, 10, 19, 0, 0);
    set(entries[112], h16, 22, 32, 255, 11, 11, 255, 0, 0);
    set(entries[113], h16, 22, 32, 255, 12, 12, 43, 0, 0);
    set(entries[114], h16, 24, 32, 255, 13, 13, 255, 0, 0);
    set(entries[115], h16, 24, 24, 17, 17, 17, 17, 0, 0);
    set(entries[120], h16, 32, 32, 41, 41, 41, 41, 0, 0);
    set(entries[101], h16, 23, 24, 29, 29, 0, 29, 0, 0);
    set(entries[102], h16, 23, 24, 30, 30, 1, 30, 0, 0);
    set(entries[103], h16, 23, 24, 31, 31, 2, 31, 0, 0);
    set(entries[104], h16, 23, 24, 32, 32, 3, 32, 0, 0);
    set(entries[105], h16, 23, 24, 33, 33, 4, 33, 0, 0);
    set(entries[106], h16, 23, 24, 34, 34, 5, 34, 0, 0);
    set(entries[107], h16, 23, 24, 35, 35, 6, 35, 0, 0);
    set(entries[111], h16, 24, 22, 255, 255, 7, 255, 0, 0);
    set(entries[110], h16, 24, 22, 255, 255, 8, 255, 0, 0);
    set(entries[116], h16, 23, 26, 16, 16, 15, 16, 0, 0);
    set(entries[121], h16, 20, 31, 21, 21, 23, 21, 0, 0);
    set(entries[122], h16, 20, 31, 22, 22, 24, 22, 0, 0);
    set(entries[123], h16, 29, 27, 25, 25, 27, 25, 0, 0);
    set(entries[124], h16, 29, 27, 26, 26, 28, 26, 0, 0);
    Unk_H h17("Editor/Cell/EditorLeftRightButtons");
    set(entries[118], h17, 32, 32, 2, 2, 4, 0, 0, 0);
    set(entries[119], h17, 32, 32, 3, 3, 5, 1, 0, 0);
    Unk_H h18("Editor/Cell/ContextSensitiveSprites");
    set(entries[125], h18, 32, 32, 0, 0, 0, 0, 0, 0);
    Unk_H h19("Editor/Cell/MemoryUsage");
    set(entries[117], h19, 128, 8, 0, 0, 0, 0, 0, 0);
    Unk_H h20("HUD/Cell/AB");
    set(entries[140], h20, 48, 30, 0, 0, 1, 0, 0, 0);
    set(entries[141], h20, 48, 30, 2, 2, 3, 2, 0, 0);
    Unk_H h21("HUD/Cell/Coppers");
    set(entries[142], h21, 19, 19, 0, 0, 0, 0, 0, 0);
    set(entries[143], h21, 19, 19, 1, 1, 1, 1, 0, 0);
    set(entries[144], h21, 19, 19, 2, 2, 2, 2, 0, 0);
    set(entries[145], h21, 48, 19, 3, 3, 3, 3, 0, 0);
    set(entries[139], h21, 24, 24, 4, 4, 4, 4, 0, 0);
    set(entries[146], h21, 19, 19, 6, 6, 6, 6, 0, 0);
    Unk_H h22("HUD/Cell/PauseDividers");
    set(entries[147], h22, 128, 8, 0, 0, 0, 0, 0, 0);
    set(entries[148], h22, 128, 8, 1, 1, 1, 1, 0, 0);
    Unk_H h23("FE/Cell/PlayerIcon");
    set(entries[160], h23, 21, 23, 0, 0, 0, 0, 0, 0);
    loadFonts(uiFactory, ScriptName("config/ui"), Unk_H("fonts/cell/font"), (UiSpriteEntry*)entries, 162);

}

#include <nitro/codereset.h>

// A text of the string table by its name, as makeTextByName takes it.
static inline const char* text(const char* name) {
    TextTable* t = textTable;
    return textTableGetText(t, textTableFindId(t, name));
}

extern "C" {

// EVIDENCE: makeButton with id 1000 and key 0x1 (PAD_BUTTON_A), at the bottom right. Was func_020acddc.
MenuNode* makeAButton(UiSpriteTable* self, u32 kind) {
    MenuNode* n = makeButton(uiFactory, kind, 0x3e8, 1, aButtonPos);
    n->unk_50 = 0;
    n->unk_51 = 0;
    return n;
}

// EVIDENCE: makeButton with id 1001 and key 0x2 (PAD_BUTTON_B), at the bottom left, playing backSound. Was
//   func_020acd98.
MenuNode* makeBButton(UiSpriteTable* self, u32 kind) {
    MenuNode* n = makeButton(uiFactory, kind, 0x3e9, 2, bButtonPos);
    n->unk_50 = 0;
    n->unk_51 = 0;
    n->selectSound = uiFactory->backSound;
    return n;
}

// EVIDENCE: makeButton with id 1004 and key 0x200 (PAD_BUTTON_L), top left. Was func_020acd60.
MenuNode* makeLButton(UiSpriteTable* self, u32 kind) {
    MenuNode* n = makeButton(uiFactory, kind, 0x3ec, 0x200, lButtonPos);
    n->unk_50 = 0;
    n->unk_51 = 0;
    return n;
}

// EVIDENCE: makeButton with id 1005 and key 0x100 (PAD_BUTTON_R), top right. Was func_020acd28.
MenuNode* makeRButton(UiSpriteTable* self, u32 kind) {
    MenuNode* n = makeButton(uiFactory, kind, 0x3ed, 0x100, rButtonPos);
    n->unk_50 = 0;
    n->unk_51 = 0;
    return n;
}

// EVIDENCE: makeButton with id 1006 and key 0x40 (PAD_KEY_UP). Was func_020accf4.
MenuNode* makeUpButton(UiSpriteTable* self, u32 kind) {
    MenuNode* n = makeButton(uiFactory, kind, 0x3ee, 0x40, upButtonPos);
    n->unk_50 = 0;
    n->unk_51 = 0;
    return n;
}

// EVIDENCE: makeButton with id 1007 and key 0x80 (PAD_KEY_DOWN). Was func_020accc0.
MenuNode* makeDownButton(UiSpriteTable* self, u32 kind) {
    MenuNode* n = makeButton(uiFactory, kind, 0x3ef, 0x80, downButtonPos);
    n->unk_50 = 0;
    n->unk_51 = 0;
    return n;
}

// EVIDENCE: makeFittedText of the string table's text of that name. Was func_020acbd8.
TextNode* makeFittedTextByName(UiSpriteTable* self, const char* name) {
    int w = getTextWidth(getFont(uiFactory, 4).ptr, text(name));
    int font;
    if (w < 0xf8000) {
        font = 4;
    } else {
        font = 3;
    }
    if (font == 3) {
        int w3 = getTextWidth(getFont(uiFactory, 3).ptr, text(name));
        if (w3 > 0xf7000) {
            font = 2;
        }
    }
    return makeTextByName(uiFactory, name, fittedTextPos.x, fittedTextPos.y, font, 2, 2, 0xfc000);
}

// EVIDENCE: a TextNode in the biggest font (4, 3 or 2) whose getTextWidth fits. Was func_020acb1c.
TextNode* makeFittedText(UiSpriteTable* self, const char* s) {
    int w = getTextWidth(getFont(uiFactory, 4).ptr, s);
    int font;
    if (w < 0xf8000) {
        font = 4;
    } else {
        font = 3;
    }
    if (font == 3) {
        int w3 = getTextWidth(getFont(uiFactory, 3).ptr, s);
        if (w3 > 0xf7000) {
            font = 2;
        }
    }
    return makeText(uiFactory, s, fittedTextPos.x, fittedTextPos.y, font, 2, 2, 0xfc000);
}

// EVIDENCE: the string table's text of that name at subtitlePos (247, 78) under a title; EditorMessageScreen passes
//   its subtitle, the shop and difficulty screens their list title. Was func_020acaec.
TextNode* makeSubtitleByName(UiSpriteTable* self, const char* name) {
    return makeTextByName(uiFactory, name, subtitlePos.x, subtitlePos.y, 1, 2, 2, 0xfc000);
}

// EVIDENCE: as makeSubtitleByName for a string (MessageScreen's text under its title moved up to y 56,
//   GhostSelectScreen's track name and author). Was func_020acabc.
TextNode* makeSubtitle(UiSpriteTable* self, const char* s) {
    return makeText(uiFactory, s, subtitlePos.x, subtitlePos.y, 1, 2, 2, 0xfc000);
}

// EVIDENCE: a new OnScreenKeyboard set to a language (setLanguage). Was func_020aca90.
OnScreenKeyboard* makeKeyboard(UiSpriteTable* self, s32 language) {
    OnScreenKeyboard* k = new OnScreenKeyboard;
    k->setLanguage(language);
    return k;
}
}
