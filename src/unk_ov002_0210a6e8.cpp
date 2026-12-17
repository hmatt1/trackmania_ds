// Overlay 2, 0x0210a6e8..0x0210af48 (.text), 0x0212b688..0x0212b72c (.rodata): one translation unit, all ARM code.
//
// Unk_0209d25c_58 (0x2c bytes): the puzzle/track editor's road painter (src/unk_020986dc.cpp's PuzzleMode::unk_58).
// While the stylus drags over the grid (func_ov002_0210ab34, the new and the previous grid position) it lays road
// pieces: the piece under the old position is replaced by the one that joins it to its neighbours in the direction
// of the move, and a new piece goes under the new position. unk_02 is the first id of the chosen piece family (0:
// the default family through the table data_ov002_0212b6a8), unk_03 the families allowed per environment.
// The functions come in the reverse of their order here. Names are placeholders except where the code shows what a
// thing is.
#include <nitro.h>

#include <nitro/code32.h>

// ---- what the unit uses from elsewhere (dsd's names) ----

// A track piece (src/unk_ov002_0212437c.cpp has more of it).
struct TrackPiece {
    s32 id;  // piece id See src/unk_ov002_02106a20.cpp. Was unk_00.
    u8 unk_04[0x9c - 0x04];
    u8 rotation;  // rotation (0..3) See src/unk_ov002_02106a20.cpp. Was unk_9C.
    u8 collisionEnabled;  // See src/unk_ov002_02106a20.cpp. Was unk_9D.
    u8 raised;  // See src/unk_ov002_02106a20.cpp. Was unk_9E.
    u8 unk_9F;  // locked
    u8 unk_A0[0xc0 - 0xa0];

    TrackPiece(u32 pieceId, VecFx32* pos, int rot);
    ~TrackPiece();
};

// The grid's undo record (src/unk_ov002_0212437c.cpp).
struct Unk_ov002_0212e674_Undo {
    s32 action;
    VecFx32 pos;
    u32 pieceId;
    u8 rot;
};

struct Unk_ov002_0212e674;

struct RaceSetup {
    u8 unk_00[0x20];
    s32 environment;  // environment See src/unk_02093890.cpp. Was unk_20.
};

extern "C" {
extern Unk_ov002_0212e674* data_ov002_0212e674;
extern RaceSetup* raceSetup;

u16 func_ov002_0212574c(Unk_ov002_0212e674* self);
TrackPiece* func_ov002_02124f30(Unk_ov002_0212e674* self, TrackPiece* piece);
BOOL func_ov002_02125788(Unk_ov002_0212e674* self, TrackPiece* piece, BOOL recordUndo, u16 groupId);
Unk_ov002_0212e674_Undo* func_ov002_02125cf8(Unk_ov002_0212e674* self, TrackPiece* piece, BOOL recordUndo,
                                              u16 groupId);
TrackPiece* func_ov002_02125414(Unk_ov002_0212e674* self, VecFx32* pos);
void trackPieceRotate(TrackPiece* p, int dir);
}

// ---- the unit ----

// Per rotation, the directions (bit 0: +z, 1: -x, 2: -z, 3: +x) each of the four kinds of piece joins.
static const u8 data_ov002_0212b688[4][4] = {
    {0x0a, 0x06, 0x0d, 0x0f},
    {0x05, 0x03, 0x0e, 0x0f},
    {0x0a, 0x09, 0x07, 0x0f},
    {0x05, 0x0c, 0x0b, 0x0f},
};

// The default family's piece id of each kind.
static const u32 data_ov002_0212b698[4] = {2, 1, 6, 3};

// The kind of each piece id of the default family.
static const u8 data_ov002_0212b6a8[0x84] = {0, 1, 0, 3, 1, 1, 2};

struct Unk_0209d25c_58 {
    u8 unk_00;  // set: no previous position
    u8 unk_01;  // set: the grid changed
    u8 unk_02;  // the family's first piece id, 0 for the default family
    u8 unk_03[3][10];  // the families allowed, per environment
    Unk_ov002_0212e674_Undo* unk_24;
    TrackPiece* unk_28;

    Unk_0209d25c_58();
};

extern "C" {
void func_ov002_0210a6e8(Unk_0209d25c_58* self, TrackPiece* piece);
void func_ov002_0210a774(Unk_0209d25c_58* self);
BOOL func_ov002_0210a790(Unk_0209d25c_58* self, TrackPiece* a, TrackPiece* b);
TrackPiece* func_ov002_0210a86c(Unk_0209d25c_58* self, VecFx32* pos, int dir);
void func_ov002_0210ab34(Unk_0209d25c_58* self, VecFx32* pos, VecFx32* old);
void func_ov002_0210ae80(Unk_0209d25c_58* self, u8 family);
}

static inline void Unk_0209d25c_58_reset(Unk_0209d25c_58* self) {
    self->unk_00 = 1;
    self->unk_01 = 0;
    self->unk_28 = 0;
    self->unk_24 = 0;
}

Unk_0209d25c_58::Unk_0209d25c_58() : unk_00(1), unk_01(0), unk_24(0), unk_28(0) {
    unk_02 = 0;
    for (int i = 0; i < 10; i++) {
        unk_03[0][i] = 0;
        unk_03[1][i] = 0;
        unk_03[2][i] = 0;
    }
    unk_03[2][0] = 45;
    unk_03[2][1] = 34;
    Unk_0209d25c_58_reset(this);
}

void func_ov002_0210ae80(Unk_0209d25c_58* self, u8 family) {
    self->unk_02 = 0;
    if (family == 0) {
        return;
    }
    for (int i = 0; i < 10; i++) {
        if (family == self->unk_03[(u8)raceSetup->environment][i]) {
            self->unk_02 = family;
            return;
        }
    }
}

// Puts the piece n where e is (or nothing is): e stays when it is the same piece the same way round.
// REVISIT: an inline function because the ROM has its code twice (after both branches that set n).
static inline void Unk_0209d25c_58_put(Unk_0209d25c_58* self, Unk_ov002_0212e674* grid, TrackPiece* e,
                                       TrackPiece* n) {
    if (e != 0) {
        if (!func_ov002_0210a790(self, e, n)) {
            u16 k = func_ov002_0212574c(grid);
            func_ov002_0210a6e8(self, n);
            func_ov002_02125cf8(grid, n, 1, k);
            self->unk_01 = 1;
        } else {
            delete n;
        }
    } else {
        func_ov002_0210a6e8(self, n);
        func_ov002_02125cf8(grid, n, 1, 0);
        self->unk_01 = 1;
    }
}

void func_ov002_0210ab34(Unk_0209d25c_58* self, VecFx32* pos, VecFx32* old) {
    // REVISIT: dir declared before grid (register order).
    u8 dir = 0;
    Unk_ov002_0212e674* grid = data_ov002_0212e674;
    if (self->unk_00 == 0) {
        if (pos->x < old->x) {
            dir = 2;
        } else if (pos->x > old->x) {
            dir = 8;
        } else if (pos->z < old->z) {
            dir = 4;
        } else if (pos->z > old->z) {
            dir = 1;
        }
    }
    self->unk_00 = 0;
    if (self->unk_28 != 0) {
        if (dir == 1 || dir == 4) {
            trackPieceRotate(self->unk_28, 0);
            self->unk_24->rot = self->unk_28->rotation;
        }
        self->unk_28 = 0;
        self->unk_24 = 0;
    }
    TrackPiece* n = func_ov002_0210a86c(self, old, dir);
    if (n != 0) {
        TrackPiece* e = func_ov002_02125414(grid, old);
        if (e != 0) {
            if (!func_ov002_0210a790(self, e, n)) {
                u16 k = func_ov002_0212574c(grid);
                func_ov002_02125788(grid, e, 1, k);
                func_ov002_02125cf8(grid, n, 1, k);
                self->unk_01 = 1;
            } else {
                delete n;
            }
        } else {
            func_ov002_02125cf8(grid, n, 1, 0);
            self->unk_01 = 1;
        }
    }
    n = func_ov002_0210a86c(self, pos, 0);
    TrackPiece* e = func_ov002_02125414(grid, pos);
    if (n != 0) {
        Unk_0209d25c_58_put(self, grid, e, n);
    } else {
        if (self->unk_02 != 0) {
            n = new TrackPiece(self->unk_02, pos, 0);
        } else {
            n = new TrackPiece(2, pos, 0);
        }
        if (dir == 4 || dir == 1) {
            trackPieceRotate(n, 0);
        }
        Unk_0209d25c_58_put(self, grid, e, n);
    }
}

static inline u8 Unk_0209d25c_58_kind(Unk_0209d25c_58* self, TrackPiece* p) {
    u8 base = self->unk_02;
    if (base != 0) {
        return p->id - base;
    }
    return data_ov002_0212b6a8[p->id];
}

TrackPiece* func_ov002_0210a86c(Unk_0209d25c_58* self, VecFx32* pos, int dir) {
    u8 dirs = dir;
    VecFx32 v;
    Unk_ov002_0212e674* grid;
    TrackPiece* p;

    v = *pos;
    grid = data_ov002_0212e674;
    v.z -= 0x20000;
    p = func_ov002_02125414(grid, &v);
    if (p != 0) {
        dirs |= data_ov002_0212b688[p->rotation][Unk_0209d25c_58_kind(self, p)] & 4;
    }
    v = *pos;
    v.x += 0x20000;
    p = func_ov002_02125414(grid, &v);
    if (p != 0) {
        dirs |= data_ov002_0212b688[p->rotation][Unk_0209d25c_58_kind(self, p)] & 8;
    }
    v = *pos;
    v.z += 0x20000;
    p = func_ov002_02125414(grid, &v);
    if (p != 0) {
        dirs |= data_ov002_0212b688[p->rotation][Unk_0209d25c_58_kind(self, p)] & 1;
    }
    v = *pos;
    v.x -= 0x20000;
    p = func_ov002_02125414(grid, &v);
    if (p != 0) {
        dirs |= data_ov002_0212b688[p->rotation][Unk_0209d25c_58_kind(self, p)] & 2;
    }
    if (dirs != 0) {
        for (u8 r = 0; r < 4; r++) {
            for (u8 k = 0; k < 4; k++) {
                if (dirs == data_ov002_0212b688[r][k]) {
                    TrackPiece* n;
                    if (self->unk_02 != 0) {
                        u8 id = k + self->unk_02;
                        n = new TrackPiece(id, pos, r);
                    } else {
                        n = new TrackPiece(data_ov002_0212b698[k], pos, r);
                    }
                    trackPieceRotate(n, 1);
                    trackPieceRotate(n, 1);
                    return n;
                }
            }
        }
    }
    return 0;
}

BOOL func_ov002_0210a790(Unk_0209d25c_58* self, TrackPiece* a, TrackPiece* b) {
    if (a->id != b->id) {
        return FALSE;
    }
    u8 base = self->unk_02;
    BOOL straight;
    if (base != 0) {
        straight = a->id - base == 0;
    } else {
        straight = a->id == 2;
    }
    if (straight) {
        switch (a->rotation) {
        case 0:
        case 2:
            return b->rotation == 0 || b->rotation == 2;
        case 1:
        case 3:
            return b->rotation == 1 || b->rotation == 3;
        }
    }
    if (base != 0) {
        if (a->id - base == 3) {
            return TRUE;
        }
    } else if (a->id == 3) {
        return TRUE;
    }
    return a->rotation == b->rotation;
}

void func_ov002_0210a774(Unk_0209d25c_58* self) {
    Unk_0209d25c_58_reset(self);
}

// REVISIT: the ROM calls it from func_ov002_0210ab34; with -inline auto it would be inlined there.
#pragma auto_inline off
void func_ov002_0210a6e8(Unk_0209d25c_58* self, TrackPiece* piece) {
    Unk_ov002_0212e674* grid = data_ov002_0212e674;
    u16 k = func_ov002_0212574c(grid);
    BOOL ok = TRUE;
    if (func_ov002_02124f30(grid, piece)) {
        for (TrackPiece* q = func_ov002_02124f30(grid, piece); q != 0; q = func_ov002_02124f30(grid, piece)) {
            if (q->unk_9F) {
                ok = FALSE;
                break;
            }
            func_ov002_02125788(grid, q, 1, k);
        }
    }
    // REVISIT: the ROM tests ok after the loop and returns nothing (r0 is not set): an early return with nothing
    // after it. Probably the end of a longer function in the original.
    if (!ok) {
        return;
    }
}
#pragma auto_inline reset
