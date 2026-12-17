// Overlay 2, 0x021267d4..0x02128c58 (.text), 0x0212b7d0..0x0212bd60 (.rodata),
// 0x0212dd60..0x0212e0e6 (.data), 0x0212e678..0x0212e778 (.bss): one translation unit.
//
// TrackPieceCatalog (track piece catalog singleton trackPieceCatalog): owns the 58 track piece
// occupancy shapes (TrackPieceShape0..57), the rotated-grid scratch buffer, and the map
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

// EVIDENCE: TrackPieceShape<N> is the shape whose id is N (its constructor passes N; TrackPieceCatalog::getShape
//   returns it for a piece's shapeId), with its size and grid s_grid_<N>. Were Unk_ov002_0212e678_Shape0..57.
struct TrackPieceShape0 : TrackPieceShape {
    TrackPieceShape0() : TrackPieceShape(0, 1, 1, 1) {}
    virtual const u8* getGrid() const { return s_grid_0; }
};
struct TrackPieceShape1 : TrackPieceShape {
    TrackPieceShape1() : TrackPieceShape(1, 1, 2, 1) {}
    virtual const u8* getGrid() const { return s_grid_1; }
};
struct TrackPieceShape2 : TrackPieceShape {
    TrackPieceShape2() : TrackPieceShape(2, 2, 1, 2) {}
    virtual const u8* getGrid() const { return s_grid_2; }
};
struct TrackPieceShape3 : TrackPieceShape {
    TrackPieceShape3() : TrackPieceShape(3, 4, 1, 4) {}
    virtual const u8* getGrid() const { return s_grid_3; }
};
struct TrackPieceShape4 : TrackPieceShape {
    TrackPieceShape4() : TrackPieceShape(4, 3, 1, 3) {}
    virtual const u8* getGrid() const { return s_grid_4; }
};
struct TrackPieceShape5 : TrackPieceShape {
    TrackPieceShape5() : TrackPieceShape(5, 4, 2, 4) {}
    virtual const u8* getGrid() const { return s_grid_5; }
};
struct TrackPieceShape6 : TrackPieceShape {
    TrackPieceShape6() : TrackPieceShape(6, 5, 1, 5) {}
    virtual const u8* getGrid() const { return s_grid_6; }
};
struct TrackPieceShape7 : TrackPieceShape {
    TrackPieceShape7() : TrackPieceShape(7, 3, 1, 4) {}
    virtual const u8* getGrid() const { return s_grid_7; }
};
struct TrackPieceShape8 : TrackPieceShape {
    TrackPieceShape8() : TrackPieceShape(8, 3, 2, 3) { unk_0b = 1; }
    virtual const u8* getGrid() const { return s_grid_8; }
};
struct TrackPieceShape9 : TrackPieceShape {
    TrackPieceShape9() : TrackPieceShape(9, 4, 2, 4) { unk_0b = 1; }
    virtual const u8* getGrid() const { return s_grid_9; }
};
struct TrackPieceShape10 : TrackPieceShape {
    TrackPieceShape10() : TrackPieceShape(10, 2, 2, 2) {}
    virtual const u8* getGrid() const { return s_grid_10; }
};
struct TrackPieceShape11 : TrackPieceShape {
    TrackPieceShape11() : TrackPieceShape(11, 1, 2, 2) {}
    virtual const u8* getGrid() const { return s_grid_11; }
};
struct TrackPieceShape12 : TrackPieceShape {
    TrackPieceShape12() : TrackPieceShape(12, 2, 3, 2) {}
    virtual const u8* getGrid() const { return s_grid_12; }
};
struct TrackPieceShape13 : TrackPieceShape {
    TrackPieceShape13() : TrackPieceShape(13, 3, 1, 2) {}
    virtual const u8* getGrid() const { return s_grid_13; }
};
struct TrackPieceShape14 : TrackPieceShape {
    TrackPieceShape14() : TrackPieceShape(14, 4, 1, 3) {}
    virtual const u8* getGrid() const { return s_grid_14; }
};
struct TrackPieceShape15 : TrackPieceShape {
    TrackPieceShape15() : TrackPieceShape(15, 2, 11, 3) {}
    virtual const u8* getGrid() const { return s_grid_15; }
};
struct TrackPieceShape16 : TrackPieceShape {
    TrackPieceShape16() : TrackPieceShape(16, 3, 4, 2) {}
    virtual const u8* getGrid() const { return s_grid_16; }
};
struct TrackPieceShape17 : TrackPieceShape {
    TrackPieceShape17() : TrackPieceShape(17, 4, 5, 3) {}
    virtual const u8* getGrid() const { return s_grid_17; }
};
struct TrackPieceShape18 : TrackPieceShape {
    TrackPieceShape18() : TrackPieceShape(18, 2, 4, 3) {}
    virtual const u8* getGrid() const { return s_grid_18; }
};
struct TrackPieceShape19 : TrackPieceShape {
    TrackPieceShape19() : TrackPieceShape(19, 2, 1, 3) {}
    virtual const u8* getGrid() const { return s_grid_19; }
};
struct TrackPieceShape20 : TrackPieceShape {
    TrackPieceShape20() : TrackPieceShape(20, 1, 3, 1) {}
    virtual const u8* getGrid() const { return s_grid_20; }
};
struct TrackPieceShape21 : TrackPieceShape {
    TrackPieceShape21() : TrackPieceShape(21, 1, 4, 1) {}
    virtual const u8* getGrid() const { return s_grid_21; }
};
struct TrackPieceShape22 : TrackPieceShape {
    TrackPieceShape22() : TrackPieceShape(22, 2, 5, 2) {}
    virtual const u8* getGrid() const { return s_grid_22; }
};
struct TrackPieceShape23 : TrackPieceShape {
    TrackPieceShape23() : TrackPieceShape(23, 2, 2, 1) {}
    virtual const u8* getGrid() const { return s_grid_23; }
};
struct TrackPieceShape24 : TrackPieceShape {
    TrackPieceShape24() : TrackPieceShape(24, 3, 2, 3) {}
    virtual const u8* getGrid() const { return s_grid_24; }
};
struct TrackPieceShape25 : TrackPieceShape {
    TrackPieceShape25() : TrackPieceShape(25, 3, 2, 2) {}
    virtual const u8* getGrid() const { return s_grid_25; }
};
struct TrackPieceShape26 : TrackPieceShape {
    TrackPieceShape26() : TrackPieceShape(26, 2, 2, 3) {}
    virtual const u8* getGrid() const { return s_grid_26; }
};
struct TrackPieceShape27 : TrackPieceShape {
    TrackPieceShape27() : TrackPieceShape(27, 5, 2, 5) {}
    virtual const u8* getGrid() const { return s_grid_27; }
};
struct TrackPieceShape28 : TrackPieceShape {
    TrackPieceShape28() : TrackPieceShape(28, 1, 2, 3) {}
    virtual const u8* getGrid() const { return s_grid_28; }
};
struct TrackPieceShape29 : TrackPieceShape {
    TrackPieceShape29() : TrackPieceShape(29, 4, 4, 2) {}
    virtual const u8* getGrid() const { return s_grid_29; }
};
struct TrackPieceShape30 : TrackPieceShape {
    TrackPieceShape30() : TrackPieceShape(30, 2, 6, 2) { unk_0b = 1; }
    virtual const u8* getGrid() const { return s_grid_30; }
};
struct TrackPieceShape31 : TrackPieceShape {
    TrackPieceShape31() : TrackPieceShape(31, 2, 6, 2) { unk_0b = 1; }
    virtual const u8* getGrid() const { return s_grid_31; }
};
struct TrackPieceShape32 : TrackPieceShape {
    TrackPieceShape32() : TrackPieceShape(32, 1, 12, 1) {}
    virtual const u8* getGrid() const { return s_grid_32; }
};
struct TrackPieceShape33 : TrackPieceShape {
    TrackPieceShape33() : TrackPieceShape(33, 1, 3, 3) {}
    virtual const u8* getGrid() const { return s_grid_33; }
};
struct TrackPieceShape34 : TrackPieceShape {
    TrackPieceShape34() : TrackPieceShape(34, 1, 5, 1) {}
    virtual const u8* getGrid() const { return s_grid_34; }
};
struct TrackPieceShape35 : TrackPieceShape {
    TrackPieceShape35() : TrackPieceShape(35, 1, 8, 1) {}
    virtual const u8* getGrid() const { return s_grid_35; }
};
struct TrackPieceShape36 : TrackPieceShape {
    TrackPieceShape36() : TrackPieceShape(36, 1, 3, 6) {}
    virtual const u8* getGrid() const { return s_grid_36; }
};
struct TrackPieceShape37 : TrackPieceShape {
    TrackPieceShape37() : TrackPieceShape(37, 3, 3, 3) {}
    virtual const u8* getGrid() const { return s_grid_37; }
};
struct TrackPieceShape38 : TrackPieceShape {
    TrackPieceShape38() : TrackPieceShape(38, 1, 6, 6) {}
    virtual const u8* getGrid() const { return s_grid_38; }
};
struct TrackPieceShape39 : TrackPieceShape {
    TrackPieceShape39() : TrackPieceShape(39, 2, 4, 1) {}
    virtual const u8* getGrid() const { return s_grid_39; }
};
struct TrackPieceShape40 : TrackPieceShape {
    TrackPieceShape40() : TrackPieceShape(40, 3, 4, 1) {}
    virtual const u8* getGrid() const { return s_grid_40; }
};
struct TrackPieceShape41 : TrackPieceShape {
    TrackPieceShape41() : TrackPieceShape(41, 3, 4, 3) {}
    virtual const u8* getGrid() const { return s_grid_41; }
};
struct TrackPieceShape42 : TrackPieceShape {
    TrackPieceShape42() : TrackPieceShape(42, 3, 12, 3) {}
    virtual const u8* getGrid() const { return s_grid_42; }
};
struct TrackPieceShape43 : TrackPieceShape {
    TrackPieceShape43() : TrackPieceShape(43, 3, 4, 1) { unk_0b = 1; }
    virtual const u8* getGrid() const { return s_grid_43; }
};
struct TrackPieceShape44 : TrackPieceShape {
    TrackPieceShape44() : TrackPieceShape(44, 7, 6, 4) { unk_0b = 1; }
    virtual const u8* getGrid() const { return s_grid_44; }
};
struct TrackPieceShape45 : TrackPieceShape {
    TrackPieceShape45() : TrackPieceShape(45, 2, 3, 1) {}
    virtual const u8* getGrid() const { return s_grid_45; }
};
struct TrackPieceShape46 : TrackPieceShape {
    TrackPieceShape46() : TrackPieceShape(46, 1, 4, 2) {}
    virtual const u8* getGrid() const { return s_grid_46; }
};
struct TrackPieceShape47 : TrackPieceShape {
    TrackPieceShape47() : TrackPieceShape(47, 3, 6, 3) {}
    virtual const u8* getGrid() const { return s_grid_47; }
};
struct TrackPieceShape48 : TrackPieceShape {
    TrackPieceShape48() : TrackPieceShape(48, 2, 4, 2) {}
    virtual const u8* getGrid() const { return s_grid_48; }
};
struct TrackPieceShape49 : TrackPieceShape {
    TrackPieceShape49() : TrackPieceShape(49, 2, 8, 2) {}
    virtual const u8* getGrid() const { return s_grid_49; }
};
struct TrackPieceShape50 : TrackPieceShape {
    TrackPieceShape50() : TrackPieceShape(50, 2, 8, 3) {}
    virtual const u8* getGrid() const { return s_grid_50; }
};
struct TrackPieceShape51 : TrackPieceShape {
    TrackPieceShape51() : TrackPieceShape(51, 3, 8, 2) {}
    virtual const u8* getGrid() const { return s_grid_51; }
};
struct TrackPieceShape52 : TrackPieceShape {
    TrackPieceShape52() : TrackPieceShape(52, 3, 8, 3) {}
    virtual const u8* getGrid() const { return s_grid_52; }
};
struct TrackPieceShape53 : TrackPieceShape {
    TrackPieceShape53() : TrackPieceShape(53, 1, 8, 2) {}
    virtual const u8* getGrid() const { return s_grid_53; }
};
struct TrackPieceShape54 : TrackPieceShape {
    TrackPieceShape54() : TrackPieceShape(54, 1, 4, 3) {}
    virtual const u8* getGrid() const { return s_grid_54; }
};
struct TrackPieceShape55 : TrackPieceShape {
    TrackPieceShape55() : TrackPieceShape(55, 1, 8, 3) {}
    virtual const u8* getGrid() const { return s_grid_55; }
};
struct TrackPieceShape56 : TrackPieceShape {
    TrackPieceShape56() : TrackPieceShape(56, 1, 1, 2) {}
    virtual const u8* getGrid() const { return s_grid_56; }
};
struct TrackPieceShape57 : TrackPieceShape {
    TrackPieceShape57() : TrackPieceShape(57, 1, 1, 3) {}
    virtual const u8* getGrid() const { return s_grid_57; }
};

// EVIDENCE: the buffer rotateShapeGrid writes the turned grid into and returns. Was data_ov002_0212e67c.
static u8 rotatedShapeGrid[0xFC];

// EVIDENCE: the shape's occupancy grid turned by rot quarter turns (0..3) into rotatedShapeGrid; the editor grid and
//   the race track call it with a piece's rotation to mark its cells. Was func_ov002_021284e0.
extern "C" u8* rotateShapeGrid(int rot, TrackPieceShape* shape) {
    const u8* src = shape->getGrid();
    int size = shape->sx * shape->sy * shape->sz;
    if (shape->sx == 1 && shape->sz == 1) {
        memcpy(rotatedShapeGrid, src, size);
        return rotatedShapeGrid;
    }
    int idx = 0;
    switch (rot) {
    case 0:
        memcpy(rotatedShapeGrid, src, size);
        break;
    case 1:
        for (int y = 0; y < shape->sy; y++) {
            for (int x = shape->sx - 1; x >= 0; x--) {
                for (int z = 0; z < shape->sz; z++) {
                    rotatedShapeGrid[idx++] = src[(u32)((y * shape->sz + z) * shape->sx + x)];
                }
            }
        }
        break;
    case 2: {
        int layerSize = shape->sx * shape->sz;
        for (int y = 0; y < shape->sy; y++) {
            int base = idx;
            for (int i = 0; i < layerSize; i++) {
                rotatedShapeGrid[idx++] = src[(u32)(base + layerSize - i - 1)];
            }
        }
        break;
    }
    case 3:
        for (int y = 0; y < shape->sy; y++) {
            for (int x = 0; x < shape->sx; x++) {
                for (int z = shape->sz - 1; z >= 0; z--) {
                    rotatedShapeGrid[idx++] = src[(u32)((y * shape->sz + z) * shape->sx + x)];
                }
            }
        }
        break;
    }
    return rotatedShapeGrid;
}

#include <nitro/codereset.h>

// EVIDENCE: one piece of the environment's "screens/%s/TrackPieceLayout" (id, shape id, model names name1/name2)
//   with its "PieceData*" marker vectors and combo parts (comboParts). Was Unk_ov002_0212e678_Piece.
struct TrackPieceInfo {
    u8 id;
    s32 shapeId;
    u8 cost;  // EVIDENCE: the layout entry's 3rd number (1 by default); editorGridAddPiece/RemovePiece add/take it to/from EditorGrid::cost. Was unk_08.
    u8 envCost;  // EVIDENCE: the 4th number (1 by default); the first piece of an id adds it to EditorGrid::envCost (repeats 1). Was unk_09.
    fx32 groundOffsetX;  // EVIDENCE: PieceDataStart/Checkpoint/Finish entry's numbers 1..3: the offset (turned with the piece) from the piece's position of its arrow and arch (trackPieceUpdateMarkers) and of the respawn point (RaceState::onCheckpoint) when not raised. Was unk_0c.
    fx32 groundOffsetY;  // EVIDENCE: as groundOffsetX (y). Was unk_10.
    fx32 groundOffsetZ;  // EVIDENCE: as groundOffsetX (z). Was unk_14.
    fx32 raisedOffsetX;  // EVIDENCE: numbers 4..6: the same offset for a raised piece. Was unk_18.
    fx32 raisedOffsetY;  // EVIDENCE: as raisedOffsetX (y). Was unk_1c.
    fx32 raisedOffsetZ;  // EVIDENCE: as raisedOffsetX (z). Was unk_20.
    fx32 directionX;  // EVIDENCE: numbers 7..9 ((0, 0, -1) by default): the arrow's direction and RaceState's respawnDirection, turned with the piece. Was unk_24.
    fx32 directionY;  // EVIDENCE: as directionX (y). Was unk_28.
    fx32 directionZ;  // EVIDENCE: as directionX (z). Was unk_2c.
    u8 comboParts[4];  // EVIDENCE: "PieceDataCombo" sets base + 0..3 (0xff none: hasCombo tests [0]); TrackPiece makes a piece of each id as its pillars. Was unk_30.
    char* name1;
    char* name2;
    fx32 triggerOffsetZ;  // EVIDENCE: number 10: raceTrackMakeCheckpoints/MakeFinishLine move the trigger's matrix by (0, 0, it) turned with the piece. Was unk_3c.
    fx32 triggerOffsetY;  // EVIDENCE: number 11: added to the trigger matrix's y. Was unk_40.
    fx32 triggerScaleX;  // EVIDENCE: number 12 (2.0 by default): scales the trigger matrix's row 0. Was unk_44.
    fx32 triggerScaleY;  // EVIDENCE: number 13 (1.5 by default): scales the trigger matrix's row 1. Was unk_48.

    TrackPieceInfo(u8 id_, s32 shapeId_, u8 cost_, u8 envCost_, char* name1_, char* name2_)
        : id(id_), shapeId(shapeId_), cost(cost_), envCost(envCost_),
          groundOffsetX(0), groundOffsetY(0), groundOffsetZ(0),
          raisedOffsetX(0), raisedOffsetY(0), raisedOffsetZ(0),
          directionX(0), directionY(0), directionZ(-0xFFF),
          name1(name1_), name2(name2_),
          triggerOffsetZ(0), triggerOffsetY(0), triggerScaleX(0x20000), triggerScaleY(0x18000) {
        memset(comboParts, 0xFF, sizeof(comboParts));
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
    shapes.push_back(new TrackPieceShape0());
    shapes.push_back(new TrackPieceShape1());
    shapes.push_back(new TrackPieceShape2());
    shapes.push_back(new TrackPieceShape3());
    shapes.push_back(new TrackPieceShape4());
    shapes.push_back(new TrackPieceShape5());
    shapes.push_back(new TrackPieceShape6());
    shapes.push_back(new TrackPieceShape7());
    shapes.push_back(new TrackPieceShape8());
    shapes.push_back(new TrackPieceShape9());
    shapes.push_back(new TrackPieceShape10());
    shapes.push_back(new TrackPieceShape11());
    shapes.push_back(new TrackPieceShape12());
    shapes.push_back(new TrackPieceShape13());
    shapes.push_back(new TrackPieceShape14());
    shapes.push_back(new TrackPieceShape15());
    shapes.push_back(new TrackPieceShape16());
    shapes.push_back(new TrackPieceShape17());
    shapes.push_back(new TrackPieceShape18());
    shapes.push_back(new TrackPieceShape19());
    shapes.push_back(new TrackPieceShape20());
    shapes.push_back(new TrackPieceShape21());
    shapes.push_back(new TrackPieceShape22());
    shapes.push_back(new TrackPieceShape23());
    shapes.push_back(new TrackPieceShape24());
    shapes.push_back(new TrackPieceShape25());
    shapes.push_back(new TrackPieceShape26());
    shapes.push_back(new TrackPieceShape27());
    shapes.push_back(new TrackPieceShape28());
    shapes.push_back(new TrackPieceShape29());
    shapes.push_back(new TrackPieceShape30());
    shapes.push_back(new TrackPieceShape31());
    shapes.push_back(new TrackPieceShape32());
    shapes.push_back(new TrackPieceShape33());
    shapes.push_back(new TrackPieceShape34());
    shapes.push_back(new TrackPieceShape35());
    shapes.push_back(new TrackPieceShape36());
    shapes.push_back(new TrackPieceShape37());
    shapes.push_back(new TrackPieceShape38());
    shapes.push_back(new TrackPieceShape39());
    shapes.push_back(new TrackPieceShape40());
    shapes.push_back(new TrackPieceShape41());
    shapes.push_back(new TrackPieceShape42());
    shapes.push_back(new TrackPieceShape43());
    shapes.push_back(new TrackPieceShape44());
    shapes.push_back(new TrackPieceShape45());
    shapes.push_back(new TrackPieceShape46());
    shapes.push_back(new TrackPieceShape47());
    shapes.push_back(new TrackPieceShape48());
    shapes.push_back(new TrackPieceShape49());
    shapes.push_back(new TrackPieceShape50());
    shapes.push_back(new TrackPieceShape51());
    shapes.push_back(new TrackPieceShape52());
    shapes.push_back(new TrackPieceShape53());
    shapes.push_back(new TrackPieceShape54());
    shapes.push_back(new TrackPieceShape55());
    shapes.push_back(new TrackPieceShape56());
    shapes.push_back(new TrackPieceShape57());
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

// EVIDENCE: whether the piece has combo parts (comboParts set from "PieceDataCombo"). Was func_ov002_02126e44.
bool TrackPieceCatalog::hasCombo(s32 pieceId) {
    if (pieceId == -1) {
        return false;
    }
    return pieces[pieceId]->comboParts[0] != 0xFF;
}

// EVIDENCE: reads "screens/%s/PieceData": "PieceDataCombo", "PieceDataStart", "PieceDataCheckpoint",
//   "PieceDataFinish". Was func_ov002_02126bc0.
void TrackPieceCatalog::loadPieceData(const char* envName) {
    char path[200];
    snprintf(path, sizeof(path), "screens/%s/PieceData", envName);
    LuaScriptPtr script = ScriptLoader::getInstance()->load(ScriptName(path));

    LuaRef table = script->getGlobal("PieceDataCombo");
    if (table.count() != 0) {
        for (LuaRef key = table.first(); key.type != 0; key = table.next(key)) {
            LuaRef entry = table.get(key);
            TrackPieceInfo* piece = pieces[(s32)strtod(entry.getString(0), NULL)];
            u8 base = (u8)strtod(entry.getString(1), NULL);
            for (u8 i = 0; i < 4; i++) {
                piece->comboParts[i] = base + i;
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
//   by (groundOffset*, raisedOffset*, direction*; trackPieceUpdateMarkers). Was
//   func_ov002_02126ad4.
void TrackPieceCatalog::readMarkerData(s32, LuaRef* entry) {
    s32 pieceId = (s32)strtod(entry->getString(0), NULL);
    TrackPieceInfo* piece = pieces[pieceId];
    fx32 groundX = entry->getNumber(1);
    fx32 groundY = entry->getNumber(2);
    fx32 groundZ = entry->getNumber(3);
    piece->groundOffsetX = groundX;
    piece->groundOffsetY = groundY;
    piece->groundOffsetZ = groundZ;
    fx32 raisedX = entry->getNumber(4);
    fx32 raisedY = entry->getNumber(5);
    fx32 raisedZ = entry->getNumber(6);
    piece->raisedOffsetX = raisedX;
    piece->raisedOffsetY = raisedY;
    piece->raisedOffsetZ = raisedZ;
    fx32 dirX = entry->getNumber(7);
    fx32 dirY = entry->getNumber(8);
    fx32 dirZ = entry->getNumber(9);
    piece->directionX = dirX;
    piece->directionY = dirY;
    piece->directionZ = dirZ;
    if (entry->inRange(10)) {
        piece->triggerOffsetZ = entry->getNumber(10);
        if (entry->inRange(11)) {
            piece->triggerOffsetY = entry->getNumber(11);
            if (entry->inRange(12)) {
                piece->triggerScaleX = entry->getNumber(12);
                if (entry->inRange(13)) {
                    piece->triggerScaleY = entry->getNumber(13);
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
    LuaScriptPtr script = ScriptLoader::getInstance()->load(ScriptName(path));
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
            char* name1;
            char* name2;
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
            const char* str1 = sub.getString(idx);
            const char* str2 = NULL;
            idx = (s32)(idx + 1);
            if (sub.inRange(idx)) {
                str2 = sub.getString(idx);
                if (str2[0] == 0) {
                    str2 = NULL;
                }
            }
            name1 = NULL;
            u32 len1 = strlen(str1);
            if (len1 != 0) {
                name1 = new char[len1 + 1];
                strncpy(name1, str1, len1);
                name1[len1] = 0;
            }
            name2 = NULL;
            if (str2 != NULL) {
                u32 len2 = strlen(str2);
                name2 = new char[len2 + 1];
                strncpy(name2, str2, len2);
                name2[len2] = 0;
            }
            TrackPieceCatalog* inst = trackPieceCatalog;
            inst->addPiece(
                new TrackPieceInfo((u8)pieceId, shapeId, u8Val, u9Val, name1, name2));
        }
    }
}
