// Overlay 2, 0x021267d4..0x02128c58 (.text), 0x0212b7d0..0x0212bd60 (.rodata),
// 0x0212dd60..0x0212e0e6 (.data), 0x0212e678..0x0212e778 (.bss): one translation unit.
//
// Unk_ov002_0212e678 (track piece catalog singleton data_ov002_0212e678): owns the 58 track piece
// occupancy shapes (Unk_ov002_0212e678_Shape0..57), the rotated-grid scratch buffer, and the map
// of track piece metadata loaded from Lua (TrackPieceLayout / PieceData).
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <map>
#include <vector>

#include "unk_02053a78.h"
#include "unk_02060598.h"
#include "unk_02060a0c.h"


static const u8 s_grid_0[1] = { 6 };
static const u8 s_grid_1[2] = { 3, 1 };
static const u8 s_grid_56[2] = { 1, 1 };
static const u8 s_grid_57[3] = { 1, 1, 1 };
static const u8 s_grid_20[3] = { 3, 1, 1 };
static const u8 s_grid_2[4] = { 1, 1, 1, 1 };
static const u8 s_grid_23[4] = { 1, 1, 1, 1 };
static const u8 s_grid_11[4] = { 1, 1, 1, 1 };
static const u8 s_grid_21[4] = { 3, 1, 1, 1 };
static const u8 s_grid_34[5] = { 1, 1, 1, 1, 1 };
static const u8 s_grid_13[6] = { 1, 1, 1, 1, 1, 1 };
static const u8 s_grid_28[6] = { 1, 1, 1, 1, 1, 1 };
static const u8 s_grid_45[6] = { 1, 1, 1, 1, 1, 1 };
static const u8 s_grid_19[6] = { 1, 1, 1, 1, 1, 1 };
static const u8 s_grid_39[8] = { 1, 1, 1, 1, 1, 1, 1, 1 };
static const u8 s_grid_35[8] = { 1, 1, 1, 1, 1, 1, 1, 1 };
static const u8 s_grid_46[8] = { 1, 1, 1, 1, 1, 1, 1, 1 };
static const u8 s_grid_10[8] = { 1, 1, 1, 1, 1, 1, 1, 1 };
static const u8 s_grid_33[9] = { 1, 1, 1, 1, 1, 1, 1, 1, 1 };
static const u8 s_grid_4[9] = { 1, 1, 1, 1, 1, 1, 1, 1, 1 };
static const u8 s_grid_32[12] = { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 };
static const u8 s_grid_14[12] = { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 };
static const u8 s_grid_7[12] = { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 };
static const u8 s_grid_12[12] = { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 };
static const u8 s_grid_54[12] = { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 };
static const u8 s_grid_43[12] = { 1, 0, 1, 1, 0, 1, 1, 1, 1, 1, 1, 1 };
static const u8 s_grid_40[12] = { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 };
static const u8 s_grid_25[12] = { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 };
static const u8 s_grid_26[12] = { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 };
static const u8 s_grid_3[16] = { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 };
static const u8 s_grid_53[16] = { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 };
static const u8 s_grid_48[16] = { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 };
static const u8 s_grid_8[18] = { 1, 1, 1, 1, 1, 1, 1, 1, 0, 1, 1, 1, 1, 1, 1, 1, 1, 0 };
static const u8 s_grid_36[18] = { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 };
static const u8 s_grid_24[18] = { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 };
static const u8 s_grid_22[20] = { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 };
static const u8 s_grid_30[24] = { 0, 1, 1, 0, 0, 1, 1, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 };
static const u8 s_grid_31[24] = { 1, 0, 0, 1, 1, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 };
static const u8 s_grid_16[24] = { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 };
static const u8 s_grid_18[24] = { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 };
static const u8 s_grid_55[24] = { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 };
static const u8 s_grid_6[25] = { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 };
static const u8 s_grid_37[27] = { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 };
static const u8 s_grid_9[32] = { 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 1, 1, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 1, 0, 0, 0 };
static const u8 s_grid_49[32] = { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 };
static const u8 s_grid_29[32] = { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 };
static const u8 s_grid_5[32] = { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 };
static const u8 s_grid_38[36] = { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 };
static const u8 s_grid_41[36] = { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 };
static const u8 s_grid_50[48] = { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 };
static const u8 s_grid_51[48] = { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 };
static const u8 s_grid_27[50] = { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 };
static const u8 s_grid_47[54] = { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 };
static const u8 s_grid_17[60] = { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 };
static const u8 s_grid_15[66] = { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 };
static const u8 s_grid_52[72] = { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 };
static const u8 s_grid_42[108] = { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 };
static const u8 s_grid_44[168] = { 1, 1, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 };

#include <nitro/code32.h>

struct Unk_ov002_0212e678_Shape {
    s32 id;
    u8 sx;
    u8 sy;
    u8 sz;
    u8 unk_0b;

    Unk_ov002_0212e678_Shape(s32 id_, u8 sx_, u8 sy_, u8 sz_)
        : id(id_), sx(sx_), sy(sy_), sz(sz_), unk_0b(0) {}
    virtual const u8* getGrid() const = 0;
};

struct Unk_ov002_0212e678_Shape0 : Unk_ov002_0212e678_Shape {
    Unk_ov002_0212e678_Shape0() : Unk_ov002_0212e678_Shape(0, 1, 1, 1) {}
    virtual const u8* getGrid() const { return s_grid_0; }
};
struct Unk_ov002_0212e678_Shape1 : Unk_ov002_0212e678_Shape {
    Unk_ov002_0212e678_Shape1() : Unk_ov002_0212e678_Shape(1, 1, 2, 1) {}
    virtual const u8* getGrid() const { return s_grid_1; }
};
struct Unk_ov002_0212e678_Shape2 : Unk_ov002_0212e678_Shape {
    Unk_ov002_0212e678_Shape2() : Unk_ov002_0212e678_Shape(2, 2, 1, 2) {}
    virtual const u8* getGrid() const { return s_grid_2; }
};
struct Unk_ov002_0212e678_Shape3 : Unk_ov002_0212e678_Shape {
    Unk_ov002_0212e678_Shape3() : Unk_ov002_0212e678_Shape(3, 4, 1, 4) {}
    virtual const u8* getGrid() const { return s_grid_3; }
};
struct Unk_ov002_0212e678_Shape4 : Unk_ov002_0212e678_Shape {
    Unk_ov002_0212e678_Shape4() : Unk_ov002_0212e678_Shape(4, 3, 1, 3) {}
    virtual const u8* getGrid() const { return s_grid_4; }
};
struct Unk_ov002_0212e678_Shape5 : Unk_ov002_0212e678_Shape {
    Unk_ov002_0212e678_Shape5() : Unk_ov002_0212e678_Shape(5, 4, 2, 4) {}
    virtual const u8* getGrid() const { return s_grid_5; }
};
struct Unk_ov002_0212e678_Shape6 : Unk_ov002_0212e678_Shape {
    Unk_ov002_0212e678_Shape6() : Unk_ov002_0212e678_Shape(6, 5, 1, 5) {}
    virtual const u8* getGrid() const { return s_grid_6; }
};
struct Unk_ov002_0212e678_Shape7 : Unk_ov002_0212e678_Shape {
    Unk_ov002_0212e678_Shape7() : Unk_ov002_0212e678_Shape(7, 3, 1, 4) {}
    virtual const u8* getGrid() const { return s_grid_7; }
};
struct Unk_ov002_0212e678_Shape8 : Unk_ov002_0212e678_Shape {
    Unk_ov002_0212e678_Shape8() : Unk_ov002_0212e678_Shape(8, 3, 2, 3) { unk_0b = 1; }
    virtual const u8* getGrid() const { return s_grid_8; }
};
struct Unk_ov002_0212e678_Shape9 : Unk_ov002_0212e678_Shape {
    Unk_ov002_0212e678_Shape9() : Unk_ov002_0212e678_Shape(9, 4, 2, 4) { unk_0b = 1; }
    virtual const u8* getGrid() const { return s_grid_9; }
};
struct Unk_ov002_0212e678_Shape10 : Unk_ov002_0212e678_Shape {
    Unk_ov002_0212e678_Shape10() : Unk_ov002_0212e678_Shape(10, 2, 2, 2) {}
    virtual const u8* getGrid() const { return s_grid_10; }
};
struct Unk_ov002_0212e678_Shape11 : Unk_ov002_0212e678_Shape {
    Unk_ov002_0212e678_Shape11() : Unk_ov002_0212e678_Shape(11, 1, 2, 2) {}
    virtual const u8* getGrid() const { return s_grid_11; }
};
struct Unk_ov002_0212e678_Shape12 : Unk_ov002_0212e678_Shape {
    Unk_ov002_0212e678_Shape12() : Unk_ov002_0212e678_Shape(12, 2, 3, 2) {}
    virtual const u8* getGrid() const { return s_grid_12; }
};
struct Unk_ov002_0212e678_Shape13 : Unk_ov002_0212e678_Shape {
    Unk_ov002_0212e678_Shape13() : Unk_ov002_0212e678_Shape(13, 3, 1, 2) {}
    virtual const u8* getGrid() const { return s_grid_13; }
};
struct Unk_ov002_0212e678_Shape14 : Unk_ov002_0212e678_Shape {
    Unk_ov002_0212e678_Shape14() : Unk_ov002_0212e678_Shape(14, 4, 1, 3) {}
    virtual const u8* getGrid() const { return s_grid_14; }
};
struct Unk_ov002_0212e678_Shape15 : Unk_ov002_0212e678_Shape {
    Unk_ov002_0212e678_Shape15() : Unk_ov002_0212e678_Shape(15, 2, 11, 3) {}
    virtual const u8* getGrid() const { return s_grid_15; }
};
struct Unk_ov002_0212e678_Shape16 : Unk_ov002_0212e678_Shape {
    Unk_ov002_0212e678_Shape16() : Unk_ov002_0212e678_Shape(16, 3, 4, 2) {}
    virtual const u8* getGrid() const { return s_grid_16; }
};
struct Unk_ov002_0212e678_Shape17 : Unk_ov002_0212e678_Shape {
    Unk_ov002_0212e678_Shape17() : Unk_ov002_0212e678_Shape(17, 4, 5, 3) {}
    virtual const u8* getGrid() const { return s_grid_17; }
};
struct Unk_ov002_0212e678_Shape18 : Unk_ov002_0212e678_Shape {
    Unk_ov002_0212e678_Shape18() : Unk_ov002_0212e678_Shape(18, 2, 4, 3) {}
    virtual const u8* getGrid() const { return s_grid_18; }
};
struct Unk_ov002_0212e678_Shape19 : Unk_ov002_0212e678_Shape {
    Unk_ov002_0212e678_Shape19() : Unk_ov002_0212e678_Shape(19, 2, 1, 3) {}
    virtual const u8* getGrid() const { return s_grid_19; }
};
struct Unk_ov002_0212e678_Shape20 : Unk_ov002_0212e678_Shape {
    Unk_ov002_0212e678_Shape20() : Unk_ov002_0212e678_Shape(20, 1, 3, 1) {}
    virtual const u8* getGrid() const { return s_grid_20; }
};
struct Unk_ov002_0212e678_Shape21 : Unk_ov002_0212e678_Shape {
    Unk_ov002_0212e678_Shape21() : Unk_ov002_0212e678_Shape(21, 1, 4, 1) {}
    virtual const u8* getGrid() const { return s_grid_21; }
};
struct Unk_ov002_0212e678_Shape22 : Unk_ov002_0212e678_Shape {
    Unk_ov002_0212e678_Shape22() : Unk_ov002_0212e678_Shape(22, 2, 5, 2) {}
    virtual const u8* getGrid() const { return s_grid_22; }
};
struct Unk_ov002_0212e678_Shape23 : Unk_ov002_0212e678_Shape {
    Unk_ov002_0212e678_Shape23() : Unk_ov002_0212e678_Shape(23, 2, 2, 1) {}
    virtual const u8* getGrid() const { return s_grid_23; }
};
struct Unk_ov002_0212e678_Shape24 : Unk_ov002_0212e678_Shape {
    Unk_ov002_0212e678_Shape24() : Unk_ov002_0212e678_Shape(24, 3, 2, 3) {}
    virtual const u8* getGrid() const { return s_grid_24; }
};
struct Unk_ov002_0212e678_Shape25 : Unk_ov002_0212e678_Shape {
    Unk_ov002_0212e678_Shape25() : Unk_ov002_0212e678_Shape(25, 3, 2, 2) {}
    virtual const u8* getGrid() const { return s_grid_25; }
};
struct Unk_ov002_0212e678_Shape26 : Unk_ov002_0212e678_Shape {
    Unk_ov002_0212e678_Shape26() : Unk_ov002_0212e678_Shape(26, 2, 2, 3) {}
    virtual const u8* getGrid() const { return s_grid_26; }
};
struct Unk_ov002_0212e678_Shape27 : Unk_ov002_0212e678_Shape {
    Unk_ov002_0212e678_Shape27() : Unk_ov002_0212e678_Shape(27, 5, 2, 5) {}
    virtual const u8* getGrid() const { return s_grid_27; }
};
struct Unk_ov002_0212e678_Shape28 : Unk_ov002_0212e678_Shape {
    Unk_ov002_0212e678_Shape28() : Unk_ov002_0212e678_Shape(28, 1, 2, 3) {}
    virtual const u8* getGrid() const { return s_grid_28; }
};
struct Unk_ov002_0212e678_Shape29 : Unk_ov002_0212e678_Shape {
    Unk_ov002_0212e678_Shape29() : Unk_ov002_0212e678_Shape(29, 4, 4, 2) {}
    virtual const u8* getGrid() const { return s_grid_29; }
};
struct Unk_ov002_0212e678_Shape30 : Unk_ov002_0212e678_Shape {
    Unk_ov002_0212e678_Shape30() : Unk_ov002_0212e678_Shape(30, 2, 6, 2) { unk_0b = 1; }
    virtual const u8* getGrid() const { return s_grid_30; }
};
struct Unk_ov002_0212e678_Shape31 : Unk_ov002_0212e678_Shape {
    Unk_ov002_0212e678_Shape31() : Unk_ov002_0212e678_Shape(31, 2, 6, 2) { unk_0b = 1; }
    virtual const u8* getGrid() const { return s_grid_31; }
};
struct Unk_ov002_0212e678_Shape32 : Unk_ov002_0212e678_Shape {
    Unk_ov002_0212e678_Shape32() : Unk_ov002_0212e678_Shape(32, 1, 12, 1) {}
    virtual const u8* getGrid() const { return s_grid_32; }
};
struct Unk_ov002_0212e678_Shape33 : Unk_ov002_0212e678_Shape {
    Unk_ov002_0212e678_Shape33() : Unk_ov002_0212e678_Shape(33, 1, 3, 3) {}
    virtual const u8* getGrid() const { return s_grid_33; }
};
struct Unk_ov002_0212e678_Shape34 : Unk_ov002_0212e678_Shape {
    Unk_ov002_0212e678_Shape34() : Unk_ov002_0212e678_Shape(34, 1, 5, 1) {}
    virtual const u8* getGrid() const { return s_grid_34; }
};
struct Unk_ov002_0212e678_Shape35 : Unk_ov002_0212e678_Shape {
    Unk_ov002_0212e678_Shape35() : Unk_ov002_0212e678_Shape(35, 1, 8, 1) {}
    virtual const u8* getGrid() const { return s_grid_35; }
};
struct Unk_ov002_0212e678_Shape36 : Unk_ov002_0212e678_Shape {
    Unk_ov002_0212e678_Shape36() : Unk_ov002_0212e678_Shape(36, 1, 3, 6) {}
    virtual const u8* getGrid() const { return s_grid_36; }
};
struct Unk_ov002_0212e678_Shape37 : Unk_ov002_0212e678_Shape {
    Unk_ov002_0212e678_Shape37() : Unk_ov002_0212e678_Shape(37, 3, 3, 3) {}
    virtual const u8* getGrid() const { return s_grid_37; }
};
struct Unk_ov002_0212e678_Shape38 : Unk_ov002_0212e678_Shape {
    Unk_ov002_0212e678_Shape38() : Unk_ov002_0212e678_Shape(38, 1, 6, 6) {}
    virtual const u8* getGrid() const { return s_grid_38; }
};
struct Unk_ov002_0212e678_Shape39 : Unk_ov002_0212e678_Shape {
    Unk_ov002_0212e678_Shape39() : Unk_ov002_0212e678_Shape(39, 2, 4, 1) {}
    virtual const u8* getGrid() const { return s_grid_39; }
};
struct Unk_ov002_0212e678_Shape40 : Unk_ov002_0212e678_Shape {
    Unk_ov002_0212e678_Shape40() : Unk_ov002_0212e678_Shape(40, 3, 4, 1) {}
    virtual const u8* getGrid() const { return s_grid_40; }
};
struct Unk_ov002_0212e678_Shape41 : Unk_ov002_0212e678_Shape {
    Unk_ov002_0212e678_Shape41() : Unk_ov002_0212e678_Shape(41, 3, 4, 3) {}
    virtual const u8* getGrid() const { return s_grid_41; }
};
struct Unk_ov002_0212e678_Shape42 : Unk_ov002_0212e678_Shape {
    Unk_ov002_0212e678_Shape42() : Unk_ov002_0212e678_Shape(42, 3, 12, 3) {}
    virtual const u8* getGrid() const { return s_grid_42; }
};
struct Unk_ov002_0212e678_Shape43 : Unk_ov002_0212e678_Shape {
    Unk_ov002_0212e678_Shape43() : Unk_ov002_0212e678_Shape(43, 3, 4, 1) { unk_0b = 1; }
    virtual const u8* getGrid() const { return s_grid_43; }
};
struct Unk_ov002_0212e678_Shape44 : Unk_ov002_0212e678_Shape {
    Unk_ov002_0212e678_Shape44() : Unk_ov002_0212e678_Shape(44, 7, 6, 4) { unk_0b = 1; }
    virtual const u8* getGrid() const { return s_grid_44; }
};
struct Unk_ov002_0212e678_Shape45 : Unk_ov002_0212e678_Shape {
    Unk_ov002_0212e678_Shape45() : Unk_ov002_0212e678_Shape(45, 2, 3, 1) {}
    virtual const u8* getGrid() const { return s_grid_45; }
};
struct Unk_ov002_0212e678_Shape46 : Unk_ov002_0212e678_Shape {
    Unk_ov002_0212e678_Shape46() : Unk_ov002_0212e678_Shape(46, 1, 4, 2) {}
    virtual const u8* getGrid() const { return s_grid_46; }
};
struct Unk_ov002_0212e678_Shape47 : Unk_ov002_0212e678_Shape {
    Unk_ov002_0212e678_Shape47() : Unk_ov002_0212e678_Shape(47, 3, 6, 3) {}
    virtual const u8* getGrid() const { return s_grid_47; }
};
struct Unk_ov002_0212e678_Shape48 : Unk_ov002_0212e678_Shape {
    Unk_ov002_0212e678_Shape48() : Unk_ov002_0212e678_Shape(48, 2, 4, 2) {}
    virtual const u8* getGrid() const { return s_grid_48; }
};
struct Unk_ov002_0212e678_Shape49 : Unk_ov002_0212e678_Shape {
    Unk_ov002_0212e678_Shape49() : Unk_ov002_0212e678_Shape(49, 2, 8, 2) {}
    virtual const u8* getGrid() const { return s_grid_49; }
};
struct Unk_ov002_0212e678_Shape50 : Unk_ov002_0212e678_Shape {
    Unk_ov002_0212e678_Shape50() : Unk_ov002_0212e678_Shape(50, 2, 8, 3) {}
    virtual const u8* getGrid() const { return s_grid_50; }
};
struct Unk_ov002_0212e678_Shape51 : Unk_ov002_0212e678_Shape {
    Unk_ov002_0212e678_Shape51() : Unk_ov002_0212e678_Shape(51, 3, 8, 2) {}
    virtual const u8* getGrid() const { return s_grid_51; }
};
struct Unk_ov002_0212e678_Shape52 : Unk_ov002_0212e678_Shape {
    Unk_ov002_0212e678_Shape52() : Unk_ov002_0212e678_Shape(52, 3, 8, 3) {}
    virtual const u8* getGrid() const { return s_grid_52; }
};
struct Unk_ov002_0212e678_Shape53 : Unk_ov002_0212e678_Shape {
    Unk_ov002_0212e678_Shape53() : Unk_ov002_0212e678_Shape(53, 1, 8, 2) {}
    virtual const u8* getGrid() const { return s_grid_53; }
};
struct Unk_ov002_0212e678_Shape54 : Unk_ov002_0212e678_Shape {
    Unk_ov002_0212e678_Shape54() : Unk_ov002_0212e678_Shape(54, 1, 4, 3) {}
    virtual const u8* getGrid() const { return s_grid_54; }
};
struct Unk_ov002_0212e678_Shape55 : Unk_ov002_0212e678_Shape {
    Unk_ov002_0212e678_Shape55() : Unk_ov002_0212e678_Shape(55, 1, 8, 3) {}
    virtual const u8* getGrid() const { return s_grid_55; }
};
struct Unk_ov002_0212e678_Shape56 : Unk_ov002_0212e678_Shape {
    Unk_ov002_0212e678_Shape56() : Unk_ov002_0212e678_Shape(56, 1, 1, 2) {}
    virtual const u8* getGrid() const { return s_grid_56; }
};
struct Unk_ov002_0212e678_Shape57 : Unk_ov002_0212e678_Shape {
    Unk_ov002_0212e678_Shape57() : Unk_ov002_0212e678_Shape(57, 1, 1, 3) {}
    virtual const u8* getGrid() const { return s_grid_57; }
};

static u8 data_ov002_0212e67c[0xFC];

extern "C" u8* func_ov002_021284e0(int rot, Unk_ov002_0212e678_Shape* shape) {
    const u8* src = shape->getGrid();
    int size = shape->sx * shape->sy * shape->sz;
    if (shape->sx == 1 && shape->sz == 1) {
        memcpy(data_ov002_0212e67c, src, size);
        return data_ov002_0212e67c;
    }
    int idx = 0;
    switch (rot) {
    case 0:
        memcpy(data_ov002_0212e67c, src, size);
        break;
    case 1:
        for (int y = 0; y < shape->sy; y++) {
            for (int x = shape->sx - 1; x >= 0; x--) {
                for (int z = 0; z < shape->sz; z++) {
                    data_ov002_0212e67c[idx++] = src[(u32)((y * shape->sz + z) * shape->sx + x)];
                }
            }
        }
        break;
    case 2: {
        int layerSize = shape->sx * shape->sz;
        for (int y = 0; y < shape->sy; y++) {
            int base = idx;
            for (int i = 0; i < layerSize; i++) {
                data_ov002_0212e67c[idx++] = src[(u32)(base + layerSize - i - 1)];
            }
        }
        break;
    }
    case 3:
        for (int y = 0; y < shape->sy; y++) {
            for (int x = 0; x < shape->sx; x++) {
                for (int z = shape->sz - 1; z >= 0; z--) {
                    data_ov002_0212e67c[idx++] = src[(u32)((y * shape->sz + z) * shape->sx + x)];
                }
            }
        }
        break;
    }
    return data_ov002_0212e67c;
}

#include <nitro/codereset.h>

struct Unk_ov002_0212e678_Piece {
    u8 id;
    s32 shapeId;
    u8 unk_08;
    u8 unk_09;
    fx32 unk_0c;
    fx32 unk_10;
    fx32 unk_14;
    fx32 unk_18;
    fx32 unk_1c;
    fx32 unk_20;
    fx32 unk_24;
    fx32 unk_28;
    fx32 unk_2c;
    u8 unk_30[4];
    char* name1;
    char* name2;
    fx32 unk_3c;
    fx32 unk_40;
    fx32 unk_44;
    fx32 unk_48;

    Unk_ov002_0212e678_Piece(u8 id_, s32 shapeId_, u8 u8_, u8 u9_, char* n1, char* n2)
        : id(id_), shapeId(shapeId_), unk_08(u8_), unk_09(u9_),
          unk_0c(0), unk_10(0), unk_14(0),
          unk_18(0), unk_1c(0), unk_20(0),
          unk_24(0), unk_28(0), unk_2c(-0xFFF),
          name1(n1), name2(n2),
          unk_3c(0), unk_40(0), unk_44(0x20000), unk_48(0x18000) {
        memset(unk_30, 0xFF, sizeof(unk_30));
    }

    ~Unk_ov002_0212e678_Piece() {
        if (name1 != NULL) {
            delete[] name1;
        }
        if (name2 != NULL) {
            delete[] name2;
        }
        name1 = NULL;
        name2 = NULL;
    }
};

struct Unk_ov002_0212e678 {
    std::vector<Unk_ov002_0212e678_Shape*> shapes;
    std::map<s32, Unk_ov002_0212e678_Piece*> pieces;

    Unk_ov002_0212e678();
    ~Unk_ov002_0212e678();
    void func_ov002_02126f50();
    Unk_ov002_0212e678_Shape* func_ov002_02126f2c(s32 shapeId);
    s32 func_ov002_02126efc(s32 pieceId);
    Unk_ov002_0212e678_Piece* func_ov002_02126ee4(s32 pieceId);
    void func_ov002_02126e84(Unk_ov002_0212e678_Piece* piece);
    bool func_ov002_02126e44(s32 pieceId);
    void func_ov002_02126bc0(const char* envName);
    void func_ov002_02126ad4(s32 unusedKind, Unk_02053a78* entry);
    void func_ov002_02126a44(const char* envName);
    void func_ov002_021267d4(Unk_02060598_Obj* script, const char* tableName);
};

Unk_ov002_0212e678* data_ov002_0212e678;

Unk_ov002_0212e678::Unk_ov002_0212e678() {
    shapes.reserve(50);
    shapes.push_back(new Unk_ov002_0212e678_Shape0());
    shapes.push_back(new Unk_ov002_0212e678_Shape1());
    shapes.push_back(new Unk_ov002_0212e678_Shape2());
    shapes.push_back(new Unk_ov002_0212e678_Shape3());
    shapes.push_back(new Unk_ov002_0212e678_Shape4());
    shapes.push_back(new Unk_ov002_0212e678_Shape5());
    shapes.push_back(new Unk_ov002_0212e678_Shape6());
    shapes.push_back(new Unk_ov002_0212e678_Shape7());
    shapes.push_back(new Unk_ov002_0212e678_Shape8());
    shapes.push_back(new Unk_ov002_0212e678_Shape9());
    shapes.push_back(new Unk_ov002_0212e678_Shape10());
    shapes.push_back(new Unk_ov002_0212e678_Shape11());
    shapes.push_back(new Unk_ov002_0212e678_Shape12());
    shapes.push_back(new Unk_ov002_0212e678_Shape13());
    shapes.push_back(new Unk_ov002_0212e678_Shape14());
    shapes.push_back(new Unk_ov002_0212e678_Shape15());
    shapes.push_back(new Unk_ov002_0212e678_Shape16());
    shapes.push_back(new Unk_ov002_0212e678_Shape17());
    shapes.push_back(new Unk_ov002_0212e678_Shape18());
    shapes.push_back(new Unk_ov002_0212e678_Shape19());
    shapes.push_back(new Unk_ov002_0212e678_Shape20());
    shapes.push_back(new Unk_ov002_0212e678_Shape21());
    shapes.push_back(new Unk_ov002_0212e678_Shape22());
    shapes.push_back(new Unk_ov002_0212e678_Shape23());
    shapes.push_back(new Unk_ov002_0212e678_Shape24());
    shapes.push_back(new Unk_ov002_0212e678_Shape25());
    shapes.push_back(new Unk_ov002_0212e678_Shape26());
    shapes.push_back(new Unk_ov002_0212e678_Shape27());
    shapes.push_back(new Unk_ov002_0212e678_Shape28());
    shapes.push_back(new Unk_ov002_0212e678_Shape29());
    shapes.push_back(new Unk_ov002_0212e678_Shape30());
    shapes.push_back(new Unk_ov002_0212e678_Shape31());
    shapes.push_back(new Unk_ov002_0212e678_Shape32());
    shapes.push_back(new Unk_ov002_0212e678_Shape33());
    shapes.push_back(new Unk_ov002_0212e678_Shape34());
    shapes.push_back(new Unk_ov002_0212e678_Shape35());
    shapes.push_back(new Unk_ov002_0212e678_Shape36());
    shapes.push_back(new Unk_ov002_0212e678_Shape37());
    shapes.push_back(new Unk_ov002_0212e678_Shape38());
    shapes.push_back(new Unk_ov002_0212e678_Shape39());
    shapes.push_back(new Unk_ov002_0212e678_Shape40());
    shapes.push_back(new Unk_ov002_0212e678_Shape41());
    shapes.push_back(new Unk_ov002_0212e678_Shape42());
    shapes.push_back(new Unk_ov002_0212e678_Shape43());
    shapes.push_back(new Unk_ov002_0212e678_Shape44());
    shapes.push_back(new Unk_ov002_0212e678_Shape45());
    shapes.push_back(new Unk_ov002_0212e678_Shape46());
    shapes.push_back(new Unk_ov002_0212e678_Shape47());
    shapes.push_back(new Unk_ov002_0212e678_Shape48());
    shapes.push_back(new Unk_ov002_0212e678_Shape49());
    shapes.push_back(new Unk_ov002_0212e678_Shape50());
    shapes.push_back(new Unk_ov002_0212e678_Shape51());
    shapes.push_back(new Unk_ov002_0212e678_Shape52());
    shapes.push_back(new Unk_ov002_0212e678_Shape53());
    shapes.push_back(new Unk_ov002_0212e678_Shape54());
    shapes.push_back(new Unk_ov002_0212e678_Shape55());
    shapes.push_back(new Unk_ov002_0212e678_Shape56());
    shapes.push_back(new Unk_ov002_0212e678_Shape57());
}

Unk_ov002_0212e678::~Unk_ov002_0212e678() {
    func_ov002_02126f50();
    for (u32 i = 0; i < shapes.size(); i++) {
        delete shapes[i];
    }
    shapes.clear();
}

void Unk_ov002_0212e678::func_ov002_02126f50() {
    if (pieces.size() != 0) {
        for (std::map<s32, Unk_ov002_0212e678_Piece*>::const_iterator it = pieces.begin();
             it != pieces.end(); ++it) {
            delete it->second;
        }
        pieces.clear();
    }
}

Unk_ov002_0212e678_Shape* Unk_ov002_0212e678::func_ov002_02126f2c(s32 shapeId) {
    for (std::vector<Unk_ov002_0212e678_Shape*>::iterator it = shapes.begin();
         it != shapes.end(); ++it) {
        if (shapeId == (*it)->id) {
            return *it;
        }
    }
    return shapes[0];
}

s32 Unk_ov002_0212e678::func_ov002_02126efc(s32 pieceId) {
    if (pieceId == -1) {
        return 0;
    }
    return pieces[pieceId]->shapeId;
}

Unk_ov002_0212e678_Piece* Unk_ov002_0212e678::func_ov002_02126ee4(s32 pieceId) {
    return pieces[pieceId];
}

void Unk_ov002_0212e678::func_ov002_02126e84(Unk_ov002_0212e678_Piece* piece) {
    if (pieces.find(piece->id) == pieces.end()) {
        pieces[piece->id] = piece;
    } else {
        delete piece;
    }
}

bool Unk_ov002_0212e678::func_ov002_02126e44(s32 pieceId) {
    if (pieceId == -1) {
        return false;
    }
    return pieces[pieceId]->unk_30[0] != 0xFF;
}

void Unk_ov002_0212e678::func_ov002_02126bc0(const char* envName) {
    char path[200];
    snprintf(path, sizeof(path), "screens/%s/PieceData", envName);
    Unk_02060598_Ptr script = Unk_02060a0c::getInstance()->func_02060598(Unk_02044310(path));

    Unk_02053a78 table = script->getGlobal("PieceDataCombo");
    if (table.count() != 0) {
        for (Unk_02053a78 key = table.first(); key.type != 0; key = table.next(key)) {
            Unk_02053a78 entry = table.get(key);
            Unk_ov002_0212e678_Piece* piece = pieces[(s32)strtod(entry.getString(0), NULL)];
            u8 base = (u8)strtod(entry.getString(1), NULL);
            for (u8 i = 0; i < 4; i++) {
                piece->unk_30[i] = base + i;
            }
        }
    }

    table = script->getGlobal("PieceDataStart");
    if (table.count() != 0) {
        for (Unk_02053a78 key = table.first(); key.type != 0; key = table.next(key)) {
            Unk_02053a78 entry = table.get(key);
            func_ov002_02126ad4(4, &entry);
        }
    }

    table = script->getGlobal("PieceDataCheckpoint");
    if (table.count() != 0) {
        for (Unk_02053a78 key = table.first(); key.type != 0; key = table.next(key)) {
            Unk_02053a78 entry = table.get(key);
            func_ov002_02126ad4(2, &entry);
        }
    }

    table = script->getGlobal("PieceDataFinish");
    if (table.count() != 0) {
        for (Unk_02053a78 key = table.first(); key.type != 0; key = table.next(key)) {
            Unk_02053a78 entry = table.get(key);
            func_ov002_02126ad4(3, &entry);
        }
    }
}

void Unk_ov002_0212e678::func_ov002_02126ad4(s32, Unk_02053a78* entry) {
    s32 pieceId = (s32)strtod(entry->getString(0), NULL);
    Unk_ov002_0212e678_Piece* piece = pieces[pieceId];
    fx32 a0 = entry->getNumber(1);
    fx32 a1 = entry->getNumber(2);
    fx32 a2 = entry->getNumber(3);
    piece->unk_0c = a0;
    piece->unk_10 = a1;
    piece->unk_14 = a2;
    fx32 b0 = entry->getNumber(4);
    fx32 b1 = entry->getNumber(5);
    fx32 b2 = entry->getNumber(6);
    piece->unk_18 = b0;
    piece->unk_1c = b1;
    piece->unk_20 = b2;
    fx32 c0 = entry->getNumber(7);
    fx32 c1 = entry->getNumber(8);
    fx32 c2 = entry->getNumber(9);
    piece->unk_24 = c0;
    piece->unk_28 = c1;
    piece->unk_2c = c2;
    if (entry->inRange(10)) {
        piece->unk_3c = entry->getNumber(10);
        if (entry->inRange(11)) {
            piece->unk_40 = entry->getNumber(11);
            if (entry->inRange(12)) {
                piece->unk_44 = entry->getNumber(12);
                if (entry->inRange(13)) {
                    piece->unk_48 = entry->getNumber(13);
                }
            }
        }
    }
}

void Unk_ov002_0212e678::func_ov002_02126a44(const char* envName) {
    char path[200];
    snprintf(path, sizeof(path), "screens/%s/TrackPieceLayout", envName);
    func_ov002_02126f50();
    Unk_02060598_Ptr script = Unk_02060a0c::getInstance()->func_02060598(Unk_02044310(path));
    func_ov002_021267d4(script.ptr, "TopFolder");
    func_ov002_021267d4(script.ptr, "PillarList");
}

void Unk_ov002_0212e678::func_ov002_021267d4(Unk_02060598_Obj* script, const char* tableName) {
    Unk_02053a78 table = script->getGlobal(tableName);
    if (table.isNil()) {
        return;
    }
    for (Unk_02053a78 key = table.first(); key.type != 0; key = table.next(key)) {
        Unk_02053a78 entry = table.get(key);
        if (entry.isNil()) {
            return;
        }
        entry.getNumber(0);
        if (entry.getType(1) == 3) {
            func_ov002_021267d4(script, entry.getString(1));
        } else if (entry.getType(1) == 4) {
            Unk_02053a78 sub = entry.get(1);
            s32 pieceId = (s32)strtod(sub.getString(0), NULL);
            u8 u8Val;
            u8 u9Val;
            char* n1;
            char* n2;
            s32 idx = 0;
            idx += 2;
            s32 shapeId = sub.getNumber(1) >> 12;
            u8Val = 1;
            if (sub.getType(idx) == 2) {
                u8Val = (u8)(sub.getNumber(idx++) >> 12);
            }
            u9Val = 1;
            if (sub.getType(idx) == 2) {
                u9Val = (u8)(sub.getNumber(idx++) >> 12);
            }
            const char* s1 = sub.getString(idx);
            const char* s2 = NULL;
            idx = (s32)(idx + 1);
            if (sub.inRange(idx)) {
                s2 = sub.getString(idx);
                if (s2[0] == 0) {
                    s2 = NULL;
                }
            }
            n1 = NULL;
            u32 len1 = strlen(s1);
            if (len1 != 0) {
                n1 = new char[len1 + 1];
                strncpy(n1, s1, len1);
                n1[len1] = 0;
            }
            n2 = NULL;
            if (s2 != NULL) {
                u32 len2 = strlen(s2);
                n2 = new char[len2 + 1];
                strncpy(n2, s2, len2);
                n2[len2] = 0;
            }
            Unk_ov002_0212e678* inst = data_ov002_0212e678;
            inst->func_ov002_02126e84(
                new Unk_ov002_0212e678_Piece((u8)pieceId, shapeId, u8Val, u9Val, n1, n2));
        }
    }
}
