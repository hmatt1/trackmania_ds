// Overlay 2, 0x0212437c..0x021267d4 (.text), 0x0212b784..0x0212b7d0 (.rodata),
// 0x0212e674..0x0212e678 (.bss): one translation unit, all ARM code.
//
// Unk_ov002_0212e674 (track editor grid/placement & undo/redo manager, singleton data_ov002_0212e674).
#include <nitro.h>

#include <string.h>
#include <vector>

#include <nitro/code32.h>

// ---- external types & declarations ----

template <typename T>
class Unk_020dec44_T {
public:
    static T* s_instance;
};

class Unk_020debe8 : public Unk_020dec44_T<Unk_020debe8> {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
};

struct Unk_0210a098_GridPos {
    s32 x;
    s32 y;
    s32 z;
};

struct Unk_0210a098 {
    s32 unk_00;       // piece id
    s32 unk_04;       // shape id
    u8 unk_08[0x20];
    VecFx32 unk_28;   // world pos
    Unk_0210a098_GridPos unk_34; // grid x, y, z
    u8 unk_40[0x5c];
    u8 unk_9c;        // rotation (0..3)
    u8 unk_9d;
    u8 unk_9e;
    u8 unk_9f;        // locked / fixed flag
    u8 unk_a0;
    u8 unk_a1;
    u8 unk_a2;        // full cost flag
    u8 unk_a3;
    u8 unk_a4[0x0c];
    s32 unk_b0;       // has pillar / supports
    u8 unk_b4[0x0c];

    const VecFx32& getPos() const { return unk_28; }

    Unk_0210a098(u32 pieceId, VecFx32* pos, int rot); // int: symbols.txt / src/unk_020986dc.cpp mangle it `i`
    ~Unk_0210a098();
};

struct Unk_ov002_0212e678_Shape {
    s32 id;
    u8 sx;
    u8 sy;
    u8 sz;
    u8 unk_0b;
    virtual const u8* getGrid() const = 0;
};

struct Unk_ov002_0212e678_Piece {
    s32 id;
    s32 shapeId;
    u8 unk_08;
    u8 unk_09;
};

struct Unk_ov002_0212e678 {
    u8 pad[24];
    Unk_ov002_0212e678();
    Unk_ov002_0212e678_Shape* func_ov002_02126f2c(s32 shapeId);
    Unk_ov002_0212e678_Piece* func_ov002_02126ee4(s32 pieceId);
    bool func_ov002_02126e44(s32 pieceId);
};

struct Unk_020ffc58 {
    u8 unk_00[0x10];
    s32 unk_10; // mode (7 = puzzle?)
    u8 unk_14[0x0c];
    s32 unk_20; // environment (0, 1, 2)
};

struct Unk_020e54c4 {
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
};

extern "C" {
extern Unk_020e54c4* data_020e54c4;
extern Unk_020ffc58* data_020ffc58;
extern u8* progression;
extern void* data_ov002_0212e240;
extern u8 data_ov002_0212e244;
extern void* raceTrack;
extern Unk_ov002_0212e678* data_ov002_0212e678;

void func_ov002_021034cc(void* mgr, Unk_0210a098* piece);
void func_ov002_02103554(void* mgr, Unk_0210a098* piece);
void func_ov002_021035dc(void* mgr);
void func_ov002_0210369c(void* mgr, s32 enable);
void func_ov002_021036ec(void* mgr, s32 enable);
BOOL func_ov002_02106bc0(Unk_0210a098* piece);
BOOL func_ov002_02106c90(Unk_0210a098* piece);
void func_ov002_02106cec(Unk_0210a098* piece, s32* x, s32* y, s32* z);
void func_ov002_02106d48(Unk_0210a098* piece);
void func_ov002_02107bb4(Unk_0210a098* piece, VecFx32* pos, s32 flag);
void raceTrackOnFinishLine(void* p, s32 arg);
const u8* func_ov002_021284e0(u8 rot, Unk_ov002_0212e678_Shape* shape);
}

// ---- rodata ----

static const s32 data_ov002_0212b784[3] = { 310, 300, 290 };
static const s32 data_ov002_0212b790[16] = {
    0, 2, 2, 4, 2, 4, 4, 5, 2, 4, 4, 5, 4, 5, 4, 6
};

// ---- types ----

struct Unk_ov002_0212e674_Undo {
    s32 action;    // 0x00: 0 = add, 1 = remove
    VecFx32 pos;   // 0x04
    u32 pieceId;   // 0x10
    u8 rot;        // 0x14
    u8 pad_15;     // 0x15
    u16 groupId;   // 0x16
};

struct Unk_ov002_0212e674 {
    Unk_0210a098* pieces[127];                  // 0x000..0x1fc
    std::vector<Unk_ov002_0212e674_Undo*> unk_1fc; // 0x1fc: undo stack
    std::vector<Unk_ov002_0212e674_Undo*> unk_208; // 0x208: redo stack
    std::vector<Unk_ov002_0212e674_Undo*> unk_214; // 0x214: undo entry pool
    std::vector<u32> unk_220;                      // 0x220: deleted piece ids
    s32 unk_22c;                                   // 0x22c: cleanup timer (300)
    u8 grid[20][20][20];                           // 0x230..0x2170 (y, x, z)
    s32 unk_2170;                                  // 0x2170: piece count
    s32 unk_2174;                                  // 0x2174: memory/poly cost 1
    s32 unk_2178;                                  // 0x2178: memory/poly cost 2
    u16 unk_217c;                                  // 0x217c: undo group id counter

    Unk_ov002_0212e674();
    ~Unk_ov002_0212e674();
};

Unk_ov002_0212e674* data_ov002_0212e674;

// ---- forward declarations ----

extern "C" {
void func_ov002_021267d0();
void finishLinePartOnEnter();
void func_ov002_021267b0();
void func_ov002_021267ac();
void func_ov002_021267a8();
void func_ov002_021267a4();
void func_ov002_021267a0();
void func_ov002_0212679c();
void func_ov002_0212647c(Unk_ov002_0212e674* self);
void func_ov002_0212632c(Unk_ov002_0212e674* self, std::vector<Unk_0210a098*>* list, BOOL locked);
Unk_ov002_0212e674_Undo* func_ov002_02125cf8(Unk_ov002_0212e674* self, Unk_0210a098* piece, BOOL recordUndo, u16 groupId);
BOOL func_ov002_02125c80(Unk_ov002_0212e674* self, VecFx32* pos, BOOL recordUndo, u16 groupId);
BOOL func_ov002_02125788(Unk_ov002_0212e674* self, Unk_0210a098* piece, BOOL recordUndo, u16 groupId);
u16 func_ov002_0212574c(Unk_ov002_0212e674* self);
void func_ov002_0212547c(Unk_ov002_0212e674* self, BOOL forceAll);
Unk_0210a098* func_ov002_02125414(Unk_ov002_0212e674* self, VecFx32* pos);
Unk_0210a098* func_ov002_021253b8(Unk_ov002_0212e674* self);
BOOL func_ov002_02125360(Unk_ov002_0212e674* self, VecFx32* pos);
s32 func_ov002_021252d8(Unk_ov002_0212e674* self);
s32 func_ov002_02125208(Unk_ov002_0212e674* self);
BOOL func_ov002_02125124(Unk_ov002_0212e674* self, Unk_0210a098* piece);
Unk_0210a098* func_ov002_02124f30(Unk_ov002_0212e674* self, Unk_0210a098* piece);
BOOL func_ov002_02124d94(Unk_ov002_0212e674* self, Unk_0210a098* piece);
BOOL func_ov002_02124d00(Unk_ov002_0212e674* self);
void func_ov002_02124ba4(Unk_ov002_0212e674* self, Unk_ov002_0212e674_Undo* entry);
void func_ov002_02124954(Unk_ov002_0212e674* self);
void func_ov002_021247e8(Unk_ov002_0212e674* self);
void func_ov002_021247a8(Unk_ov002_0212e674* self, u8 flag);
BOOL func_ov002_0212464c(Unk_ov002_0212e674* self, Unk_0210a098* piece);
BOOL func_ov002_02124540(Unk_ov002_0212e674* self, VecFx32* pos, s32* outX, s32* outY, s32* outZ);
Unk_0210a098* func_ov002_0212437c(Unk_ov002_0212e674* self, Unk_ov002_0212e674_Undo* entry);
}

// ---- trailing stubs (emitted at 0x0212679c..0x021267d4) ----

extern "C" void func_ov002_021267d0() {}

// EVIDENCE: the finish line trigger's vf6 calls it when a point comes inside its plane square (the slot that is
//   CameraTriggerPart::onEnter in gaTrigger; src/unk_ov002_021134b8.cpp's FinishLineTrigger); it reports the finish
//   line to raceTrackOnFinishLine. Was func_ov002_021267b4.
extern "C" void finishLinePartOnEnter() {
    raceTrackOnFinishLine(raceTrack, 1);
}

extern "C" void func_ov002_021267b0() {}
extern "C" void func_ov002_021267ac() {}
extern "C" void func_ov002_021267a8() {}
extern "C" void func_ov002_021267a4() {}
extern "C" void func_ov002_021267a0() {}
extern "C" void func_ov002_0212679c() {}

// ---- Unk_ov002_0212e674 implementation (in reverse ROM order) ----

Unk_ov002_0212e674::Unk_ov002_0212e674() {
    unk_1fc.reserve(36);
    unk_208.reserve(36);
    unk_214.reserve(36);
    for (u32 i = 0; i < 35; i++) {
        unk_214.push_back(new Unk_ov002_0212e674_Undo);
    }
    memset(grid, 0, sizeof(grid));
    memset(pieces, 0, sizeof(pieces));
    unk_2170 = 0;
    unk_2174 = 0;
    unk_2178 = 0;
    unk_217c = 0;
    unk_220.reserve(127);
    unk_22c = 300;
    if (data_ov002_0212e678 == NULL) {
        data_ov002_0212e678 = new Unk_ov002_0212e678();
    }
}

Unk_ov002_0212e674::~Unk_ov002_0212e674() {
    func_ov002_0212547c(this, TRUE);
    while (!unk_214.empty()) {
        Unk_ov002_0212e674_Undo* e = unk_214.back();
        unk_214.pop_back();
        if (e != NULL) {
            delete e;
        }
    }
}

static inline void pushRedo(Unk_ov002_0212e674* self, Unk_ov002_0212e674_Undo* e) {
    self->unk_208.push_back(e);
    func_ov002_0210369c(data_ov002_0212e240, 1);
}

static inline void clearRedo(Unk_ov002_0212e674* self) {
    if (!self->unk_208.empty()) {
        for (s32 i = 0; i < self->unk_208.size(); i++) {
            Unk_ov002_0212e674_Undo* e = self->unk_208[i];
            self->unk_214.push_back(e);
        }
        self->unk_208.clear();
    }
    func_ov002_0210369c(data_ov002_0212e240, 0);
}

static inline s32 countPiecesById(Unk_ov002_0212e674* self, u32 id) {
    s32 count = 0;
    for (s32 i = 0; i < 127; i++) {
        if (self->pieces[i] != NULL && id == (u32)self->pieces[i]->unk_00) {
            count++;
        }
    }
    return count;
}

extern "C" void func_ov002_0212647c(Unk_ov002_0212e674* self) {
    self->unk_22c--;
    if (self->unk_22c > 0) {
        return;
    }
    if (!self->unk_220.empty()) {
        s32 count = 0;
        s32 i = 0;
        u32 id = self->unk_220.back();
        self->unk_220.pop_back();
        for (; i < 127; i++) {
            if (self->pieces[i] != NULL && id == (u32)self->pieces[i]->unk_00) {
                count++;
            }
        }
        if (count == 0) {
            data_020e54c4->vf40();
            Unk_020debe8::s_instance->vf16();
        }
    }
    self->unk_22c = 300;
}

extern "C" void func_ov002_0212632c(Unk_ov002_0212e674* self, std::vector<Unk_0210a098*>* list, BOOL locked) {
    s32 n = list->size();
    if (data_020ffc58->unk_20 == 2) {
        for (s32 i = 0; i < n; i++) {
            Unk_0210a098* p = (*list)[i];
            if (p->unk_00 == 57) {
                func_ov002_02125cf8(self, p, FALSE, 0);
            }
        }
        for (s32 i = 0; i < n; i++) {
            Unk_0210a098* p = (*list)[i];
            if (p->unk_00 != 57) {
                func_ov002_02125cf8(self, p, FALSE, 0);
            }
        }
    } else {
        for (s32 i = 0; i < list->size(); i++) {
            func_ov002_02125cf8(self, (*list)[i], FALSE, 0);
        }
    }
    if (locked) {
        for (s32 i = 0; i < list->size(); i++) {
            (*list)[i]->unk_9f = 1;
        }
    }
    func_ov002_0210369c(data_ov002_0212e240, 0);
    func_ov002_021036ec(data_ov002_0212e240, 0);
}

extern "C" Unk_ov002_0212e674_Undo* func_ov002_02125cf8(
    Unk_ov002_0212e674* self, Unk_0210a098* piece, BOOL recordUndo, u16 groupId) {
    s32 gx, gy, gz;
    func_ov002_02124540(self, &piece->unk_28, &gx, &gy, &gz);

    u8 slot;
    for (slot = 1; slot < 127; slot++) {
        if (self->pieces[slot] == NULL) {
            self->pieces[slot] = piece;
            self->unk_2170++;
            break;
        }
    }

    Unk_ov002_0212e678_Shape* shape = data_ov002_0212e678->func_ov002_02126f2c(piece->unk_04);
    const u8* occ = func_ov002_021284e0(piece->unk_9c, shape);
    u8 rot = piece->unk_9c;
    s32 sx = shape->sx;
    s32 sz = shape->sz;
    if (rot == 1 || rot == 3) {
        sx = shape->sz;
        sz = shape->sx;
    }

    if (piece->unk_b0 != 0) {
        BOOL isEnv2 = (data_020ffc58->unk_20 == 2);
        s32 pid = piece->unk_00;
        for (s32 y = 0; y < gy; y++) {
            s32 idx = 0;
            for (s32 z = 0; z < sz; z++) {
                for (s32 x = 1 - sx; x <= 0; x++) {
                    if (isEnv2 && pid == 45) {
                        u8 cell = self->grid[y][(u32)(gx + x)][(u32)(gz + z)];
                        if (cell != 0 && self->pieces[cell]->unk_00 == 57) {
                            func_ov002_02107bb4(piece, &piece->unk_28, 1);
                            idx++;
                            continue;
                        }
                    }
                    if (occ[idx] != 0) {
                        self->grid[y][(u32)(gx + x)][(u32)(gz + z)] = slot;
                    }
                    idx++;
                }
            }
        }
    }

    s32 idx = 0;
    for (s32 y = 0; y < shape->sy; y++) {
        for (s32 z = 0; z < sz; z++) {
            for (s32 x = 1 - sx; x <= 0; x++) {
                if (occ[idx] != 0) {
                    self->grid[(u32)(gy + y)][(u32)(gx + x)][(u32)(gz + z)] = slot;
                }
                idx++;
            }
        }
    }

    Unk_ov002_0212e674_Undo* undo = NULL;
    if (recordUndo) {
        if (groupId == 0) {
            self->unk_217c++;
            if (self->unk_217c == 0) {
                self->unk_217c++;
            }
            groupId = self->unk_217c;
        }
        undo = self->unk_214.back();
        self->unk_214.pop_back();
        undo->action = 0;
        const VecFx32& ppos = piece->getPos();
        undo->pos.x = ppos.x;
        undo->pos.y = ppos.y;
        undo->pos.z = ppos.z;
        undo->pieceId = piece->unk_00;
        undo->rot = piece->unk_9c;
        undo->groupId = groupId;
        func_ov002_02124ba4(self, undo);
        clearRedo(self);
    }

    if (piece->unk_b0 != 0) {
        s32 add2 = 0;
        s32 add1 = 0;
        Unk_ov002_0212e678* cat = data_ov002_0212e678;
        Unk_ov002_0212e678_Piece* pinfo = cat->func_ov002_02126ee4(piece->unk_00);
        if (cat->func_ov002_02126e44(piece->unk_00)) {
            s32 y = piece->unk_34.y;
            if (y >= 16) {
                y = 15;
            }
            if (pinfo->unk_09 > 5) {
                add2 += data_ov002_0212b790[y];
                add1 += data_ov002_0212b790[y];
            } else {
                add2 += data_ov002_0212b790[y] * 2;
                add1 += data_ov002_0212b790[y] * 2;
            }
        }
        self->unk_2174 += add1;
        self->unk_2178 += add2;
    }

    Unk_ov002_0212e678_Piece* pinfo = data_ov002_0212e678->func_ov002_02126ee4(piece->unk_00);
    self->unk_2174 += pinfo->unk_08;
    s32 count = 0;
    s32 pid = piece->unk_00;
    for (s32 i = 0; i < 127; i++) {
        if (self->pieces[i] != NULL && self->pieces[i]->unk_00 == pid) {
            count++;
        }
    }
    if (count == 1) {
        self->unk_2178 += pinfo->unk_09;
        piece->unk_a2 = 1;
    } else if (func_ov002_0212464c(self, piece)) {
        self->unk_2178 += pinfo->unk_09;
        piece->unk_a2 = 1;
    } else {
        self->unk_2178 += 1;
    }
    func_ov002_021035dc(data_ov002_0212e240);
    return undo;
}

extern "C" BOOL func_ov002_02125c80(
    Unk_ov002_0212e674* self, VecFx32* pos, BOOL recordUndo, u16 groupId) {
    s32 gx, gy, gz;
    func_ov002_02124540(self, pos, &gx, &gy, &gz);
    u8 slot = self->grid[gy][gx][gz];
    if (slot == 0) {
        return FALSE;
    }
    return func_ov002_02125788(self, self->pieces[slot], recordUndo, groupId);
}

extern "C" BOOL func_ov002_02125788(
    Unk_ov002_0212e674* self, Unk_0210a098* piece, BOOL recordUndo, u16 groupId) {
    u8 slot = 0;
    for (u8 i = 0; i < 127; i++) {
        if (self->pieces[i] != NULL && self->pieces[i] == piece) {
            slot = i;
            break;
        }
    }
    if (slot == 0) {
        return FALSE;
    }

    u8* g = &self->grid[0][0][0];
    for (s32 i = 0; i < 8000; i++) {
        if (*g == slot) {
            *g = 0;
        }
        g++;
    }

    if (recordUndo) {
        if (groupId == 0) {
            self->unk_217c++;
            if (self->unk_217c == 0) {
                self->unk_217c++;
            }
            groupId = self->unk_217c;
        }
        Unk_ov002_0212e674_Undo* undo = self->unk_214.back();
        self->unk_214.pop_back();
        Unk_0210a098* p = self->pieces[slot];
        undo->action = 1;
        const VecFx32& ppos = p->getPos();
        undo->pos.x = ppos.x;
        undo->pos.y = ppos.y;
        undo->pos.z = ppos.z;
        undo->pieceId = p->unk_00;
        undo->rot = p->unk_9c;
        undo->groupId = groupId;
        func_ov002_02124ba4(self, undo);
        clearRedo(self);
    }

    Unk_0210a098* p = self->pieces[slot];
    BOOL restorePillar = FALSE;
    Unk_0210a098* above = NULL;
    u8 pid = (u8)p->unk_00;
    Unk_ov002_0212e678_Piece* pinfo;
    u8 fullCost = p->unk_a2;
    if (p->unk_00 == 57 && data_020ffc58->unk_20 == 2) {
        const VecFx32& ppos = p->getPos();
        VecFx32 abovePos;
        abovePos.x = ppos.x;
        abovePos.y = ppos.y;
        abovePos.z = ppos.z;
        abovePos.y += 16 * FX32_ONE;
        above = func_ov002_02125414(self, &abovePos);
        if (above != NULL && above->unk_b0 != 0) {
            restorePillar = TRUE;
        }
    }

    if (self->pieces[slot]->unk_b0 != 0) {
        s32 sub2 = 0;
        s32 sub1 = 0;
        Unk_ov002_0212e678* cat = data_ov002_0212e678;
        pinfo = cat->func_ov002_02126ee4(piece->unk_00);
        if (cat->func_ov002_02126e44(piece->unk_00)) {
            s32 y = piece->unk_34.y;
            if (y >= 16) {
                y = 15;
            }
            if (pinfo->unk_09 > 5) {
                sub2 += data_ov002_0212b790[y];
                sub1 += data_ov002_0212b790[y];
            } else {
                sub2 += data_ov002_0212b790[y] * 2;
                sub1 += data_ov002_0212b790[y] * 2;
            }
        }
        self->unk_2174 -= sub1;
        self->unk_2178 -= sub2;
    }

    delete self->pieces[slot];
    self->pieces[slot] = NULL;
    self->unk_2170--;

    if (restorePillar) {
        func_ov002_02107bb4(above, &above->unk_28, 1);
        s32 ax, ay, az;
        func_ov002_02106cec(above, &ax, &ay, &az);
        s32 y;
        u8 aboveSlot = self->grid[ay][ax][az];
        for (y = 0; y < ay; y++) {
            self->grid[y][ax][az] = aboveSlot;
        }
    }

    s32 count = 0;
    for (s32 i = 0; i < 127; i++) {
        if (self->pieces[i] != NULL && (u32)self->pieces[i]->unk_00 == pid) {
            count++;
        }
    }
    if (count == 0) {
        self->unk_220.push_back(pid);
        self->unk_22c = 300;
    }

    pinfo = data_ov002_0212e678->func_ov002_02126ee4(pid);
    self->unk_2174 -= pinfo->unk_08;
    self->unk_2178 -= (fullCost != 0) ? pinfo->unk_09 : 1;
    func_ov002_021035dc(data_ov002_0212e240);
    return TRUE;
}

extern "C" u16 func_ov002_0212574c(Unk_ov002_0212e674* self) {
    self->unk_217c++;
    if (self->unk_217c == 0) {
        self->unk_217c++;
    }
    return self->unk_217c;
}

extern "C" void func_ov002_0212547c(Unk_ov002_0212e674* self, BOOL forceAll) {
    if (forceAll || data_020ffc58->unk_10 != 7) {
        for (s32 i = 0; i < 127; i++) {
            if (self->pieces[i] != NULL) {
                delete self->pieces[i];
                self->pieces[i] = NULL;
            }
        }
        memset(self->pieces, 0, sizeof(self->pieces));
        memset(self->grid, 0, sizeof(self->grid));
        self->unk_2170 = 0;
        self->unk_2174 = 0;
        self->unk_2178 = 0;
        self->unk_220.clear();
    } else {
        for (s32 i = 0; i < 127; i++) {
            if (self->pieces[i] != NULL && !self->pieces[i]->unk_9f) {
                func_ov002_021034cc(data_ov002_0212e240, self->pieces[i]);
                func_ov002_02125788(self, self->pieces[i], FALSE, 0);
            }
        }
    }

    for (s32 i = 0; i < self->unk_1fc.size(); i++) {
        Unk_ov002_0212e674_Undo* e = self->unk_1fc[i];
        self->unk_214.push_back(e);
    }
    self->unk_1fc.clear();
    func_ov002_021036ec(data_ov002_0212e240, 0);

    clearRedo(self);

    if (!forceAll) {
        func_ov002_021035dc(data_ov002_0212e240);
    }
}

#pragma dont_inline on
extern "C" Unk_0210a098* func_ov002_02125414(Unk_ov002_0212e674* self, VecFx32* pos) {
    s32 gx, gy, gz;
    if (func_ov002_02124540(self, pos, &gx, &gy, &gz)) {
        u8 slot = self->grid[gy][gx][gz];
        if (slot != 0) {
            return self->pieces[slot];
        }
    }
    return NULL;
}
#pragma dont_inline reset

extern "C" Unk_0210a098* func_ov002_021253b8(Unk_ov002_0212e674* self) {
    for (s32 i = 0; i < 127; i++) {
        if (self->pieces[i] != NULL) {
            if (func_ov002_02106c90(self->pieces[i]) || func_ov002_02106bc0(self->pieces[i])) {
                return self->pieces[i];
            }
        }
    }
    return NULL;
}

extern "C" BOOL func_ov002_02125360(Unk_ov002_0212e674* self, VecFx32* pos) {
    s32 gx, gy, gz;
    func_ov002_02124540(self, pos, &gx, &gy, &gz);
    return self->grid[gy][gx][gz] != 0;
}

extern "C" s32 func_ov002_021252d8(Unk_ov002_0212e674* self) {
    fx32 cur = (fx32)(self->unk_2174 * FX32_ONE + 0.5);
    fx32 ratio = FX_Div(cur, 260 * FX32_ONE);
    fx32 scaled = FX_Mul(ratio, 10 * FX32_ONE) + 0x800;
    if (scaled < 0) {
        scaled = 0;
    } else if (scaled >= 10 * FX32_ONE) {
        scaled = 10 * FX32_ONE;
    }
    return scaled >> FX32_SHIFT;
}

extern "C" s32 func_ov002_02125208(Unk_ov002_0212e674* self) {
    fx32 maxCost = (fx32)(data_ov002_0212b784[data_020ffc58->unk_20] * FX32_ONE + 0.5);
    fx32 cur = (fx32)(self->unk_2178 * FX32_ONE + 0.5);
    fx32 ratio = (maxCost != 0) ? FX_Div(cur, maxCost) : 0;
    fx32 scaled = FX_Mul(ratio, 10 * FX32_ONE) + 0x800;
    if (scaled < 0) {
        scaled = 0;
    } else if (scaled >= 10 * FX32_ONE) {
        scaled = 10 * FX32_ONE;
    }
    return scaled >> FX32_SHIFT;
}

extern "C" BOOL func_ov002_02125124(Unk_ov002_0212e674* self, Unk_0210a098* piece) {
    s32 gx, gy, gz;
    if (!func_ov002_02124540(self, &piece->unk_28, &gx, &gy, &gz)) {
        return FALSE;
    }
    Unk_ov002_0212e678_Shape* shape = data_ov002_0212e678->func_ov002_02126f2c(piece->unk_04);
    s32 sx = shape->sx;
    s32 sz = shape->sz;
    if (piece->unk_9c == 1 || piece->unk_9c == 3) {
        sx = shape->sz;
        sz = shape->sx;
    }
    if (gy + shape->sy > 20) {
        return FALSE;
    }
    if (gz < 0 || gz + (sz - 1) >= 20) {
        return FALSE;
    }
    if (gx < sx - 1 || gx >= 20) {
        return FALSE;
    }
    return TRUE;
}

extern "C" Unk_0210a098* func_ov002_02124f30(Unk_ov002_0212e674* self, Unk_0210a098* piece) {
    s32 gx, gy, gz;
    func_ov002_02124540(self, &piece->unk_28, &gx, &gy, &gz);
    Unk_ov002_0212e678_Shape* shape = data_ov002_0212e678->func_ov002_02126f2c(piece->unk_04);
    const u8* occ = func_ov002_021284e0(piece->unk_9c, shape);
    s32 sx = shape->sx;
    s32 sz = shape->sz;
    if (piece->unk_9c == 1 || piece->unk_9c == 3) {
        sx = shape->sz;
        sz = shape->sx;
    }

    s32 idx;
    s32 origY = gy;
    s32 yCount = (piece->unk_b0 != 0) ? gy : 0;
    while (yCount >= 0) {
        idx = 0;
        for (s32 y = 0; y < shape->sy; y++) {
            for (s32 z = 0; z < sz; z++) {
                for (s32 x = 1 - sx; x <= 0; x++) {
                    if (occ[idx] != 0) {
                        u8 slot = self->grid[(u32)(gy + y)][(u32)(gx + x)][(u32)(gz + z)];
                        if (slot != 0) {
                            if (data_020ffc58->unk_20 == 2 && piece->unk_00 == 45 &&
                                self->pieces[slot]->unk_00 == 57 && origY > yCount) {
                                return NULL;
                            }
                            if (self->pieces[slot] != piece) {
                                return self->pieces[slot];
                            }
                        }
                    }
                    idx++;
                }
            }
        }
        yCount--;
        gy--;
    }
    return NULL;
}

extern "C" BOOL func_ov002_02124d94(Unk_ov002_0212e674* self, Unk_0210a098* piece) {
    s32 gx, gy, gz;
    func_ov002_02124540(self, &piece->unk_28, &gx, &gy, &gz);
    Unk_ov002_0212e678_Shape* shape = data_ov002_0212e678->func_ov002_02126f2c(piece->unk_04);
    const u8* occ = func_ov002_021284e0(piece->unk_9c, shape);
    s32 idx;
    s32 sx = shape->sx;
    s32 sz = shape->sz;
    if (piece->unk_9c == 1 || piece->unk_9c == 3) {
        sx = shape->sz;
        sz = shape->sx;
    }

    s32 yCount = (piece->unk_b0 != 0) ? gy : 0;
    while (yCount >= 0) {
        idx = 0;
        for (s32 y = 0; y < shape->sy; y++) {
            for (s32 z = 0; z < sz; z++) {
                for (s32 x = 1 - sx; x <= 0; x++) {
                    if (occ[idx] != 0) {
                        u8 slot = self->grid[(u32)(gy + y)][(u32)(gx + x)][(u32)(gz + z)];
                        if (slot != 0 && self->pieces[slot]->unk_9f != 0) {
                            return TRUE;
                        }
                    }
                    idx++;
                }
            }
        }
        yCount--;
        gy--;
    }
    return FALSE;
}

extern "C" BOOL func_ov002_02124d00(Unk_ov002_0212e674* self) {
    BOOL full = (self->unk_2170 >= 126);
    if (data_020ffc58->unk_10 != 7 && *progression == 0) {
        if (!full) {
            full = (self->unk_2174 >= 260);
        }
        if (!full) {
            // REVISIT: the no-op `env = (s32)env;` (a second assignment with a cast) gives the ROM's registers
            // (env r3, count r2); one assignment, every operand/local order, types and helpers give them swapped.
            s32 env = data_020ffc58->unk_20;
            env = (s32)env;
            full = (self->unk_2178 >= data_ov002_0212b784[env]);
        }
    }
    return full;
}

extern "C" void func_ov002_02124ba4(Unk_ov002_0212e674* self, Unk_ov002_0212e674_Undo* entry) {
    self->unk_1fc.push_back(entry);
    if (self->unk_1fc.size() >= 35) {
        Unk_ov002_0212e674_Undo* first = self->unk_1fc[0];
        self->unk_1fc.erase(self->unk_1fc.begin());
        self->unk_214.push_back(first);
    }
    func_ov002_021036ec(data_ov002_0212e240, 1);
}

extern "C" void func_ov002_02124954(Unk_ov002_0212e674* self) {
    if (self->unk_1fc.empty()) {
        return;
    }
    Unk_ov002_0212e674_Undo* entry = self->unk_1fc.back();
    self->unk_1fc.pop_back();
    if (self->unk_1fc.empty()) {
        func_ov002_021036ec(data_ov002_0212e240, 0);
    }
    switch (entry->action) {
    case 0: {
        Unk_0210a098* piece = func_ov002_0212437c(self, entry);
        if (data_020ffc58->unk_10 == 7) {
            func_ov002_021034cc(data_ov002_0212e240, piece);
        }
        func_ov002_02125788(self, piece, FALSE, entry->groupId);
        pushRedo(self, entry);
        break;
    }
    case 1: {
        Unk_0210a098* piece = new Unk_0210a098(entry->pieceId, &entry->pos, entry->rot);
        func_ov002_02125cf8(self, piece, FALSE, entry->groupId);
        pushRedo(self, entry);
        func_ov002_02103554(data_ov002_0212e240, piece);
        break;
    }
    }
    if (!self->unk_1fc.empty()) {
        Unk_ov002_0212e674_Undo* next = self->unk_1fc.back();
        if (next->groupId == entry->groupId) {
            func_ov002_02124954(self);
        }
    }
}

extern "C" void func_ov002_021247e8(Unk_ov002_0212e674* self) {
    if (self->unk_208.empty()) {
        return;
    }
    Unk_ov002_0212e674_Undo* entry = self->unk_208.back();
    self->unk_208.pop_back();
    if (self->unk_208.empty()) {
        func_ov002_0210369c(data_ov002_0212e240, 0);
    }
    switch (entry->action) {
    case 0: {
        Unk_0210a098* piece = new Unk_0210a098(entry->pieceId, &entry->pos, entry->rot);
        func_ov002_02103554(data_ov002_0212e240, piece);
        func_ov002_02125cf8(self, piece, FALSE, entry->groupId);
        func_ov002_02124ba4(self, entry);
        break;
    }
    case 1: {
        Unk_0210a098* piece = func_ov002_0212437c(self, entry);
        if (data_020ffc58->unk_10 == 7) {
            func_ov002_021034cc(data_ov002_0212e240, piece);
        }
        func_ov002_02125788(self, piece, FALSE, entry->groupId);
        func_ov002_02124ba4(self, entry);
        break;
    }
    }
    if (!self->unk_208.empty()) {
        Unk_ov002_0212e674_Undo* next = self->unk_208.back();
        if (next->groupId == entry->groupId) {
            func_ov002_021247e8(self);
        }
    }
}

extern "C" void func_ov002_021247a8(Unk_ov002_0212e674* self, u8 flag) {
    data_ov002_0212e244 = flag;
    for (s32 i = 0; i < 127; i++) {
        if (self->pieces[i] != NULL) {
            func_ov002_02106d48(self->pieces[i]);
        }
    }
}

extern "C" BOOL func_ov002_0212464c(Unk_ov002_0212e674* self, Unk_0210a098* piece) {
    s32 y;
    const Unk_0210a098_GridPos& gp = piece->unk_34;
    u8 pid = (u8)piece->unk_00;
    for (y = gp.y; y < gp.y + 1; y++) {
        for (s32 x = 0; x < 20; x++) {
            for (s32 z = 0; z < 20; z++) {
                u8 slot = self->grid[y][x][z];
                if (slot != 0 && self->pieces[slot] == piece) {
                    s32 xMin = (x > 0) ? (x - 1) : x;
                    s32 zMin = (z > 0) ? (z - 1) : z;
                    s32 xMax = xMin + 2;
                    s32 zMax = zMin + 2;
                    if (xMax >= 20) {
                        xMax = 19;
                    }
                    if (zMax >= 20) {
                        zMax = 19;
                    }
                    for (s32 nx = xMin; nx <= xMax; nx++) {
                        for (s32 nz = zMin; nz <= zMax; nz++) {
                            u8 nslot = self->grid[y][nx][nz];
                            if (nslot != 0 && self->pieces[nslot] != piece &&
                                self->pieces[nslot]->unk_00 == pid) {
                                return TRUE;
                            }
                        }
                    }
                }
            }
        }
    }
    return FALSE;
}

static inline fx32 fxSign(fx32 v) {
    if (v < 0) return -0xfff;
    if (v > 0) return FX32_ONE;
    return 0;
}

#pragma dont_inline on
extern "C" BOOL func_ov002_02124540(
    Unk_ov002_0212e674* self, VecFx32* pos, s32* outX, s32* outY, s32* outZ) {
    if (fxSign(pos->x) == -0xfff || fxSign(pos->y) == -0xfff || fxSign(pos->z) == -0xfff) {
        return FALSE;
    }
    *outX = FX_Div(pos->x, 32 * FX32_ONE) >> FX32_SHIFT;
    *outY = FX_Div(pos->y, 8 * FX32_ONE) >> FX32_SHIFT;
    *outZ = FX_Div(pos->z, 32 * FX32_ONE) >> FX32_SHIFT;
    if (*outX >= 20 || *outY >= 20 || *outZ >= 20) {
        return FALSE;
    }
    return TRUE;
}
#pragma dont_inline reset

extern "C" Unk_0210a098* func_ov002_0212437c(
    Unk_ov002_0212e674* self, Unk_ov002_0212e674_Undo* entry) {
    Unk_ov002_0212e678_Piece* pinfo = data_ov002_0212e678->func_ov002_02126ee4(entry->pieceId);
    Unk_ov002_0212e678_Shape* shape = data_ov002_0212e678->func_ov002_02126f2c(pinfo->shapeId);
    s32 gx, gy, gz;
    func_ov002_02124540(self, &entry->pos, &gx, &gy, &gz);
    if (shape->unk_0b == 0) {
        return self->pieces[self->grid[gy][gx][gz]];
    }
    u8 rot = entry->rot;
    const u8* occ = func_ov002_021284e0(rot, shape);
    s32 idx = 0;
    s32 sx = shape->sx;
    s32 sz = shape->sz;
    if (rot == 1 || rot == 3) {
        sx = shape->sz;
        sz = shape->sx;
    }
    for (s32 y = 0; y < shape->sy; y++) {
        for (s32 z = 0; z < sz; z++) {
            for (s32 x = 1 - sx; x <= 0; x++) {
                if (occ[idx] != 0 && self->grid[(u32)(gy + y)][(u32)(gx + x)][(u32)(gz + z)] != 0) {
                    return self->pieces[self->grid[(u32)(gy + y)][(u32)(gx + x)][(u32)(gz + z)]];
                }
                idx++;
            }
        }
    }
    return NULL;
}
