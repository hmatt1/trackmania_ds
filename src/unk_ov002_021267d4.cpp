// Overlay 2, 0x021267d4..0x02128c58 (.text), 0x0212b7d0..0x0212bd60 (.rodata),
// 0x0212dd60..0x0212e0e6 (.data), 0x0212e678..0x0212e778 (.bss): one translation unit.
//
// TrackPieceCatalog (track piece catalog singleton trackPieceCatalog): owns the 58 track piece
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

// EVIDENCE: a piece's footprint on the grid: id, size in cells (sx, sy, sz) and the occupancy grid; TrackPiece
//   offsets its model by sx/sz (trackPieceUpdateTransform). Was Unk_ov002_0212e678_Shape.
struct TrackPieceShape {
    s32 id;
    u8 sx;
    u8 sy;
    u8 sz;
    u8 unk_0b;

    TrackPieceShape(s32 id_, u8 sx_, u8 sy_, u8 sz_)
        : id(id_), sx(sx_), sy(sy_), sz(sz_), unk_0b(0) {}
    virtual const u8* getGrid() const = 0;
};

struct Unk_ov002_0212e678_Shape0 : TrackPieceShape {
    Unk_ov002_0212e678_Shape0() : TrackPieceShape(0, 1, 1, 1) {}
    virtual const u8* getGrid() const { return s_grid_0; }
};
struct Unk_ov002_0212e678_Shape1 : TrackPieceShape {
    Unk_ov002_0212e678_Shape1() : TrackPieceShape(1, 1, 2, 1) {}
    virtual const u8* getGrid() const { return s_grid_1; }
};
struct Unk_ov002_0212e678_Shape2 : TrackPieceShape {
    Unk_ov002_0212e678_Shape2() : TrackPieceShape(2, 2, 1, 2) {}
    virtual const u8* getGrid() const { return s_grid_2; }
};
struct Unk_ov002_0212e678_Shape3 : TrackPieceShape {
    Unk_ov002_0212e678_Shape3() : TrackPieceShape(3, 4, 1, 4) {}
    virtual const u8* getGrid() const { return s_grid_3; }
};
struct Unk_ov002_0212e678_Shape4 : TrackPieceShape {
    Unk_ov002_0212e678_Shape4() : TrackPieceShape(4, 3, 1, 3) {}
    virtual const u8* getGrid() const { return s_grid_4; }
};
struct Unk_ov002_0212e678_Shape5 : TrackPieceShape {
    Unk_ov002_0212e678_Shape5() : TrackPieceShape(5, 4, 2, 4) {}
    virtual const u8* getGrid() const { return s_grid_5; }
};
struct Unk_ov002_0212e678_Shape6 : TrackPieceShape {
    Unk_ov002_0212e678_Shape6() : TrackPieceShape(6, 5, 1, 5) {}
    virtual const u8* getGrid() const { return s_grid_6; }
};
struct Unk_ov002_0212e678_Shape7 : TrackPieceShape {
    Unk_ov002_0212e678_Shape7() : TrackPieceShape(7, 3, 1, 4) {}
    virtual const u8* getGrid() const { return s_grid_7; }
};
struct Unk_ov002_0212e678_Shape8 : TrackPieceShape {
    Unk_ov002_0212e678_Shape8() : TrackPieceShape(8, 3, 2, 3) { unk_0b = 1; }
    virtual const u8* getGrid() const { return s_grid_8; }
};
struct Unk_ov002_0212e678_Shape9 : TrackPieceShape {
    Unk_ov002_0212e678_Shape9() : TrackPieceShape(9, 4, 2, 4) { unk_0b = 1; }
    virtual const u8* getGrid() const { return s_grid_9; }
};
struct Unk_ov002_0212e678_Shape10 : TrackPieceShape {
    Unk_ov002_0212e678_Shape10() : TrackPieceShape(10, 2, 2, 2) {}
    virtual const u8* getGrid() const { return s_grid_10; }
};
struct Unk_ov002_0212e678_Shape11 : TrackPieceShape {
    Unk_ov002_0212e678_Shape11() : TrackPieceShape(11, 1, 2, 2) {}
    virtual const u8* getGrid() const { return s_grid_11; }
};
struct Unk_ov002_0212e678_Shape12 : TrackPieceShape {
    Unk_ov002_0212e678_Shape12() : TrackPieceShape(12, 2, 3, 2) {}
    virtual const u8* getGrid() const { return s_grid_12; }
};
struct Unk_ov002_0212e678_Shape13 : TrackPieceShape {
    Unk_ov002_0212e678_Shape13() : TrackPieceShape(13, 3, 1, 2) {}
    virtual const u8* getGrid() const { return s_grid_13; }
};
struct Unk_ov002_0212e678_Shape14 : TrackPieceShape {
    Unk_ov002_0212e678_Shape14() : TrackPieceShape(14, 4, 1, 3) {}
    virtual const u8* getGrid() const { return s_grid_14; }
};
struct Unk_ov002_0212e678_Shape15 : TrackPieceShape {
    Unk_ov002_0212e678_Shape15() : TrackPieceShape(15, 2, 11, 3) {}
    virtual const u8* getGrid() const { return s_grid_15; }
};
struct Unk_ov002_0212e678_Shape16 : TrackPieceShape {
    Unk_ov002_0212e678_Shape16() : TrackPieceShape(16, 3, 4, 2) {}
    virtual const u8* getGrid() const { return s_grid_16; }
};
struct Unk_ov002_0212e678_Shape17 : TrackPieceShape {
    Unk_ov002_0212e678_Shape17() : TrackPieceShape(17, 4, 5, 3) {}
    virtual const u8* getGrid() const { return s_grid_17; }
};
struct Unk_ov002_0212e678_Shape18 : TrackPieceShape {
    Unk_ov002_0212e678_Shape18() : TrackPieceShape(18, 2, 4, 3) {}
    virtual const u8* getGrid() const { return s_grid_18; }
};
struct Unk_ov002_0212e678_Shape19 : TrackPieceShape {
    Unk_ov002_0212e678_Shape19() : TrackPieceShape(19, 2, 1, 3) {}
    virtual const u8* getGrid() const { return s_grid_19; }
};
struct Unk_ov002_0212e678_Shape20 : TrackPieceShape {
    Unk_ov002_0212e678_Shape20() : TrackPieceShape(20, 1, 3, 1) {}
    virtual const u8* getGrid() const { return s_grid_20; }
};
struct Unk_ov002_0212e678_Shape21 : TrackPieceShape {
    Unk_ov002_0212e678_Shape21() : TrackPieceShape(21, 1, 4, 1) {}
    virtual const u8* getGrid() const { return s_grid_21; }
};
struct Unk_ov002_0212e678_Shape22 : TrackPieceShape {
    Unk_ov002_0212e678_Shape22() : TrackPieceShape(22, 2, 5, 2) {}
    virtual const u8* getGrid() const { return s_grid_22; }
};
struct Unk_ov002_0212e678_Shape23 : TrackPieceShape {
    Unk_ov002_0212e678_Shape23() : TrackPieceShape(23, 2, 2, 1) {}
    virtual const u8* getGrid() const { return s_grid_23; }
};
struct Unk_ov002_0212e678_Shape24 : TrackPieceShape {
    Unk_ov002_0212e678_Shape24() : TrackPieceShape(24, 3, 2, 3) {}
    virtual const u8* getGrid() const { return s_grid_24; }
};
struct Unk_ov002_0212e678_Shape25 : TrackPieceShape {
    Unk_ov002_0212e678_Shape25() : TrackPieceShape(25, 3, 2, 2) {}
    virtual const u8* getGrid() const { return s_grid_25; }
};
struct Unk_ov002_0212e678_Shape26 : TrackPieceShape {
    Unk_ov002_0212e678_Shape26() : TrackPieceShape(26, 2, 2, 3) {}
    virtual const u8* getGrid() const { return s_grid_26; }
};
struct Unk_ov002_0212e678_Shape27 : TrackPieceShape {
    Unk_ov002_0212e678_Shape27() : TrackPieceShape(27, 5, 2, 5) {}
    virtual const u8* getGrid() const { return s_grid_27; }
};
struct Unk_ov002_0212e678_Shape28 : TrackPieceShape {
    Unk_ov002_0212e678_Shape28() : TrackPieceShape(28, 1, 2, 3) {}
    virtual const u8* getGrid() const { return s_grid_28; }
};
struct Unk_ov002_0212e678_Shape29 : TrackPieceShape {
    Unk_ov002_0212e678_Shape29() : TrackPieceShape(29, 4, 4, 2) {}
    virtual const u8* getGrid() const { return s_grid_29; }
};
struct Unk_ov002_0212e678_Shape30 : TrackPieceShape {
    Unk_ov002_0212e678_Shape30() : TrackPieceShape(30, 2, 6, 2) { unk_0b = 1; }
    virtual const u8* getGrid() const { return s_grid_30; }
};
struct Unk_ov002_0212e678_Shape31 : TrackPieceShape {
    Unk_ov002_0212e678_Shape31() : TrackPieceShape(31, 2, 6, 2) { unk_0b = 1; }
    virtual const u8* getGrid() const { return s_grid_31; }
};
struct Unk_ov002_0212e678_Shape32 : TrackPieceShape {
    Unk_ov002_0212e678_Shape32() : TrackPieceShape(32, 1, 12, 1) {}
    virtual const u8* getGrid() const { return s_grid_32; }
};
struct Unk_ov002_0212e678_Shape33 : TrackPieceShape {
    Unk_ov002_0212e678_Shape33() : TrackPieceShape(33, 1, 3, 3) {}
    virtual const u8* getGrid() const { return s_grid_33; }
};
struct Unk_ov002_0212e678_Shape34 : TrackPieceShape {
    Unk_ov002_0212e678_Shape34() : TrackPieceShape(34, 1, 5, 1) {}
    virtual const u8* getGrid() const { return s_grid_34; }
};
struct Unk_ov002_0212e678_Shape35 : TrackPieceShape {
    Unk_ov002_0212e678_Shape35() : TrackPieceShape(35, 1, 8, 1) {}
    virtual const u8* getGrid() const { return s_grid_35; }
};
struct Unk_ov002_0212e678_Shape36 : TrackPieceShape {
    Unk_ov002_0212e678_Shape36() : TrackPieceShape(36, 1, 3, 6) {}
    virtual const u8* getGrid() const { return s_grid_36; }
};
struct Unk_ov002_0212e678_Shape37 : TrackPieceShape {
    Unk_ov002_0212e678_Shape37() : TrackPieceShape(37, 3, 3, 3) {}
    virtual const u8* getGrid() const { return s_grid_37; }
};
struct Unk_ov002_0212e678_Shape38 : TrackPieceShape {
    Unk_ov002_0212e678_Shape38() : TrackPieceShape(38, 1, 6, 6) {}
    virtual const u8* getGrid() const { return s_grid_38; }
};
struct Unk_ov002_0212e678_Shape39 : TrackPieceShape {
    Unk_ov002_0212e678_Shape39() : TrackPieceShape(39, 2, 4, 1) {}
    virtual const u8* getGrid() const { return s_grid_39; }
};
struct Unk_ov002_0212e678_Shape40 : TrackPieceShape {
    Unk_ov002_0212e678_Shape40() : TrackPieceShape(40, 3, 4, 1) {}
    virtual const u8* getGrid() const { return s_grid_40; }
};
struct Unk_ov002_0212e678_Shape41 : TrackPieceShape {
    Unk_ov002_0212e678_Shape41() : TrackPieceShape(41, 3, 4, 3) {}
    virtual const u8* getGrid() const { return s_grid_41; }
};
struct Unk_ov002_0212e678_Shape42 : TrackPieceShape {
    Unk_ov002_0212e678_Shape42() : TrackPieceShape(42, 3, 12, 3) {}
    virtual const u8* getGrid() const { return s_grid_42; }
};
struct Unk_ov002_0212e678_Shape43 : TrackPieceShape {
    Unk_ov002_0212e678_Shape43() : TrackPieceShape(43, 3, 4, 1) { unk_0b = 1; }
    virtual const u8* getGrid() const { return s_grid_43; }
};
struct Unk_ov002_0212e678_Shape44 : TrackPieceShape {
    Unk_ov002_0212e678_Shape44() : TrackPieceShape(44, 7, 6, 4) { unk_0b = 1; }
    virtual const u8* getGrid() const { return s_grid_44; }
};
struct Unk_ov002_0212e678_Shape45 : TrackPieceShape {
    Unk_ov002_0212e678_Shape45() : TrackPieceShape(45, 2, 3, 1) {}
    virtual const u8* getGrid() const { return s_grid_45; }
};
struct Unk_ov002_0212e678_Shape46 : TrackPieceShape {
    Unk_ov002_0212e678_Shape46() : TrackPieceShape(46, 1, 4, 2) {}
    virtual const u8* getGrid() const { return s_grid_46; }
};
struct Unk_ov002_0212e678_Shape47 : TrackPieceShape {
    Unk_ov002_0212e678_Shape47() : TrackPieceShape(47, 3, 6, 3) {}
    virtual const u8* getGrid() const { return s_grid_47; }
};
struct Unk_ov002_0212e678_Shape48 : TrackPieceShape {
    Unk_ov002_0212e678_Shape48() : TrackPieceShape(48, 2, 4, 2) {}
    virtual const u8* getGrid() const { return s_grid_48; }
};
struct Unk_ov002_0212e678_Shape49 : TrackPieceShape {
    Unk_ov002_0212e678_Shape49() : TrackPieceShape(49, 2, 8, 2) {}
    virtual const u8* getGrid() const { return s_grid_49; }
};
struct Unk_ov002_0212e678_Shape50 : TrackPieceShape {
    Unk_ov002_0212e678_Shape50() : TrackPieceShape(50, 2, 8, 3) {}
    virtual const u8* getGrid() const { return s_grid_50; }
};
struct Unk_ov002_0212e678_Shape51 : TrackPieceShape {
    Unk_ov002_0212e678_Shape51() : TrackPieceShape(51, 3, 8, 2) {}
    virtual const u8* getGrid() const { return s_grid_51; }
};
struct Unk_ov002_0212e678_Shape52 : TrackPieceShape {
    Unk_ov002_0212e678_Shape52() : TrackPieceShape(52, 3, 8, 3) {}
    virtual const u8* getGrid() const { return s_grid_52; }
};
struct Unk_ov002_0212e678_Shape53 : TrackPieceShape {
    Unk_ov002_0212e678_Shape53() : TrackPieceShape(53, 1, 8, 2) {}
    virtual const u8* getGrid() const { return s_grid_53; }
};
struct Unk_ov002_0212e678_Shape54 : TrackPieceShape {
    Unk_ov002_0212e678_Shape54() : TrackPieceShape(54, 1, 4, 3) {}
    virtual const u8* getGrid() const { return s_grid_54; }
};
struct Unk_ov002_0212e678_Shape55 : TrackPieceShape {
    Unk_ov002_0212e678_Shape55() : TrackPieceShape(55, 1, 8, 3) {}
    virtual const u8* getGrid() const { return s_grid_55; }
};
struct Unk_ov002_0212e678_Shape56 : TrackPieceShape {
    Unk_ov002_0212e678_Shape56() : TrackPieceShape(56, 1, 1, 2) {}
    virtual const u8* getGrid() const { return s_grid_56; }
};
struct Unk_ov002_0212e678_Shape57 : TrackPieceShape {
    Unk_ov002_0212e678_Shape57() : TrackPieceShape(57, 1, 1, 3) {}
    virtual const u8* getGrid() const { return s_grid_57; }
};

static u8 data_ov002_0212e67c[0xFC];

extern "C" u8* func_ov002_021284e0(int rot, TrackPieceShape* shape) {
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

// EVIDENCE: one piece of the environment's "screens/%s/TrackPieceLayout" (id, shape id, model names name1/name2)
//   with its "PieceData*" marker vectors and combo parts (unk_30). Was Unk_ov002_0212e678_Piece.
struct TrackPieceInfo {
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

    TrackPieceInfo(u8 id_, s32 shapeId_, u8 u8_, u8 u9_, char* n1, char* n2)
        : id(id_), shapeId(shapeId_), unk_08(u8_), unk_09(u9_),
          unk_0c(0), unk_10(0), unk_14(0),
          unk_18(0), unk_1c(0), unk_20(0),
          unk_24(0), unk_28(0), unk_2c(-0xFFF),
          name1(n1), name2(n2),
          unk_3c(0), unk_40(0), unk_44(0x20000), unk_48(0x18000) {
        memset(unk_30, 0xFF, sizeof(unk_30));
    }

    ~TrackPieceInfo() {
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

// EVIDENCE: the catalog of the track pieces: the 58 shapes and a map id -> TrackPieceInfo read from
//   "screens/<env>/TrackPieceLayout" ("TopFolder", "PillarList") and "screens/<env>/PieceData". Was
//   Unk_ov002_0212e678.
struct TrackPieceCatalog {
    std::vector<TrackPieceShape*> shapes;
    std::map<s32, TrackPieceInfo*> pieces;

    TrackPieceCatalog();
    ~TrackPieceCatalog();
    void clearPieces();
    TrackPieceShape* getShape(s32 shapeId);
    s32 getShapeId(s32 pieceId);
    TrackPieceInfo* getPiece(s32 pieceId);
    void addPiece(TrackPieceInfo* piece);
    bool hasCombo(s32 pieceId);
    void loadPieceData(const char* envName);
    void readMarkerData(s32 unusedKind, LuaRef* entry);
    void loadLayout(const char* envName);
    void loadFolder(LuaScript* script, const char* tableName);
};

// EVIDENCE: the one TrackPieceCatalog. Was data_ov002_0212e678.
TrackPieceCatalog* trackPieceCatalog;

// EVIDENCE: see the class. Was Unk_ov002_0212e678::Unk_ov002_0212e678.
TrackPieceCatalog::TrackPieceCatalog() {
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

TrackPieceCatalog::~TrackPieceCatalog() {
    clearPieces();
    for (u32 i = 0; i < shapes.size(); i++) {
        delete shapes[i];
    }
    shapes.clear();
}

// EVIDENCE: deletes every TrackPieceInfo of the map and clears it. Was func_ov002_02126f50.
void TrackPieceCatalog::clearPieces() {
    if (pieces.size() != 0) {
        for (std::map<s32, TrackPieceInfo*>::const_iterator it = pieces.begin();
             it != pieces.end(); ++it) {
            delete it->second;
        }
        pieces.clear();
    }
}

// EVIDENCE: the shape whose id is shapeId (else shape 0). Was func_ov002_02126f2c.
TrackPieceShape* TrackPieceCatalog::getShape(s32 shapeId) {
    for (std::vector<TrackPieceShape*>::iterator it = shapes.begin();
         it != shapes.end(); ++it) {
        if (shapeId == (*it)->id) {
            return *it;
        }
    }
    return shapes[0];
}

// EVIDENCE: the shape id of piece pieceId (0 for -1). Was func_ov002_02126efc.
s32 TrackPieceCatalog::getShapeId(s32 pieceId) {
    if (pieceId == -1) {
        return 0;
    }
    return pieces[pieceId]->shapeId;
}

// EVIDENCE: pieces[pieceId]. Was func_ov002_02126ee4.
TrackPieceInfo* TrackPieceCatalog::getPiece(s32 pieceId) {
    return pieces[pieceId];
}

// EVIDENCE: puts piece in the map under its id (deletes it if the id is there). Was func_ov002_02126e84.
void TrackPieceCatalog::addPiece(TrackPieceInfo* piece) {
    if (pieces.find(piece->id) == pieces.end()) {
        pieces[piece->id] = piece;
    } else {
        delete piece;
    }
}

// EVIDENCE: whether the piece has combo parts (unk_30 set from "PieceDataCombo"). Was func_ov002_02126e44.
bool TrackPieceCatalog::hasCombo(s32 pieceId) {
    if (pieceId == -1) {
        return false;
    }
    return pieces[pieceId]->unk_30[0] != 0xFF;
}

// EVIDENCE: reads "screens/%s/PieceData": "PieceDataCombo", "PieceDataStart", "PieceDataCheckpoint",
//   "PieceDataFinish". Was func_ov002_02126bc0.
void TrackPieceCatalog::loadPieceData(const char* envName) {
    char path[200];
    snprintf(path, sizeof(path), "screens/%s/PieceData", envName);
    LuaScriptPtr script = ScriptLoader::getInstance()->load(Unk_02044310(path));

    LuaRef table = script->getGlobal("PieceDataCombo");
    if (table.count() != 0) {
        for (LuaRef key = table.first(); key.type != 0; key = table.next(key)) {
            LuaRef entry = table.get(key);
            TrackPieceInfo* piece = pieces[(s32)strtod(entry.getString(0), NULL)];
            u8 base = (u8)strtod(entry.getString(1), NULL);
            for (u8 i = 0; i < 4; i++) {
                piece->unk_30[i] = base + i;
            }
        }
    }

    table = script->getGlobal("PieceDataStart");
    if (table.count() != 0) {
        for (LuaRef key = table.first(); key.type != 0; key = table.next(key)) {
            LuaRef entry = table.get(key);
            readMarkerData(4, &entry);
        }
    }

    table = script->getGlobal("PieceDataCheckpoint");
    if (table.count() != 0) {
        for (LuaRef key = table.first(); key.type != 0; key = table.next(key)) {
            LuaRef entry = table.get(key);
            readMarkerData(2, &entry);
        }
    }

    table = script->getGlobal("PieceDataFinish");
    if (table.count() != 0) {
        for (LuaRef key = table.first(); key.type != 0; key = table.next(key)) {
            LuaRef entry = table.get(key);
            readMarkerData(3, &entry);
        }
    }
}

// EVIDENCE: reads one PieceDataStart/Checkpoint/Finish entry: the three vectors TrackPiece places its arrow and arch
//   by (unk_0c ground offset, unk_18 raised offset, unk_24 direction; trackPieceUpdateMarkers). Was
//   func_ov002_02126ad4.
void TrackPieceCatalog::readMarkerData(s32, LuaRef* entry) {
    s32 pieceId = (s32)strtod(entry->getString(0), NULL);
    TrackPieceInfo* piece = pieces[pieceId];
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

// EVIDENCE: reads "screens/%s/TrackPieceLayout" (tables "TopFolder" and "PillarList"). Was func_ov002_02126a44.
void TrackPieceCatalog::loadLayout(const char* envName) {
    char path[200];
    snprintf(path, sizeof(path), "screens/%s/TrackPieceLayout", envName);
    clearPieces();
    LuaScriptPtr script = ScriptLoader::getInstance()->load(Unk_02044310(path));
    loadFolder(script.ptr, "TopFolder");
    loadFolder(script.ptr, "PillarList");
}

// EVIDENCE: walks a layout table: a string entry is a sub-folder (walked), a table entry a piece (addPiece). Was
//   func_ov002_021267d4.
void TrackPieceCatalog::loadFolder(LuaScript* script, const char* tableName) {
    LuaRef table = script->getGlobal(tableName);
    if (table.isNil()) {
        return;
    }
    for (LuaRef key = table.first(); key.type != 0; key = table.next(key)) {
        LuaRef entry = table.get(key);
        if (entry.isNil()) {
            return;
        }
        entry.getNumber(0);
        if (entry.getType(1) == 3) {
            loadFolder(script, entry.getString(1));
        } else if (entry.getType(1) == 4) {
            LuaRef sub = entry.get(1);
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
            TrackPieceCatalog* inst = trackPieceCatalog;
            inst->addPiece(
                new TrackPieceInfo((u8)pieceId, shapeId, u8Val, u9Val, n1, n2));
        }
    }
}
