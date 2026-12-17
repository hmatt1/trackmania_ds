// 0x020052cc..0x02006600 (.text), 0x020db6a0..0x020db6f4 (.data), 0x020e54c0..0x020e54cc (.bss): one translation unit.
//
// RaceState is a base class: the classes with vtables at 0x020e2088, 0x020e2e88, ... reuse its functions and
// their constructors call its constructor. All of the unit is ARM code. The object's functions come in the reverse of
// their order here, after the copies of the inline virtual functions its vtable needs (0x020052cc..0x020052e0).
// The angles are radians in fx32 (0x6488 is 2 pi); the sine table is read as NitroSDK's SDK_FX_DYNAMIC_TABLE declares
// it (not const, so each value is loaded before the next call).
// Names here are placeholders: an address, a vtable slot or an offset, nothing about what a thing is for.
// REVISIT: <algorithm> first only for the order of its two nibble tables (count_trailing_zero's, then
// count_leading_zero's, .rodata 0x020d8490): this object is the first in link order with them, so its copies are the
// ones the ROM keeps, and with <algorithm> read later they come the other way round. What the original included is
// not known.
#include <algorithm>
#include <nitro.h>

#include "unk_02042600.h"

#include <nitro/code32.h>

#include "unk_02006588.h"
#include "unk_020065f0.h"
#include "unk_020e54c0.h"
#include "unk_020f35d0.h"
#include "unk_02042aa4.h"
#include "unk_020ffc44.h"
#include "unk_020ffc58.h"
#include "unk_027e0bb4.h"
#include "unk_ov002_0212e5c0.h"

#include <stdio.h>

// ---- what the unit uses from elsewhere (dsd's names) ----

struct Unk_02126ee4_Entry {
    u8 unk_00[0xc];
    VecFx32 unk_0C;
    VecFx32 unk_18;
    VecFx32 unk_24;
};

struct Unk_ov002_0212e598_Elem {
    u32 unk_00;
    u8 unk_04[0x24];
    VecFx32 unk_28;
    u8 unk_34[0x68];
    u8 unk_9C;
    u8 unk_9D;
    u8 unk_9E;
};

struct RaceState;

struct Unk_ov002_0212e598 {
    u8 unk_0000[0x58];
    RaceState* unk_0058;
    u8 unk_005C[4];
    Unk_ov002_0212e598_Elem* unk_0060[(0x2498 - 0x60) / 4];
    u8 unk_2498;
    u8 unk_2499[7];
    u8 unk_24A0;
    u8 unk_24A1[3];
    s32 unk_24A4;
    u8 unk_24A8[4];
    s32 unk_24AC;
};

struct Unk_ov002_0211015c_Obj {
    u8 unk_00[0xf8];
    u8 unk_F8;
};

struct Unk_027e0bb8_9C_18 {
    u8 unk_00[4];
    u8 unk_04;
    u8 unk_05;
    u8 unk_06;
};

struct Unk_027e0bb8_9C : virtual Unk_020065f0 {
    u8 unk_04[0x14];
    Unk_027e0bb8_9C_18* unk_18;
};

struct Unk_02005a3c {
    Unk_027e0bb8_9C* ptr;
    Unk_02005a3c(const Unk_02005a3c& other) : ptr(other.ptr) {
        if (ptr != 0) {
            ptr->refCount++;
        }
    }
    ~Unk_02005a3c() {
        if (ptr != 0) {
            Unk_020065f0& p = *ptr;
            p.refCount--;
            if (p.refCount == 0) {
                delete &p;
            }
        }
    }
};

struct Unk_027e0bb8 {
    u8 unk_00[0x9c];
    Unk_02005a3c unk_9C;
};

struct Unk_0203ddb0 {
    u8 unk_00[4];
    u8 unk_04[0x64];
    Unk_0203ddb0();
};

struct Unk_020a79ac {
    u8 unk_00[0x48];
    Unk_020a79ac();
};

struct Unk_ov002_02119484 {
    u8 unk_00[0x318];
    Unk_ov002_02119484();
};

struct Unk_020dd5c8;

extern "C" {
extern Unk_ov002_0212e598* data_ov002_0212e598;
extern void* data_ov002_0212e678;
extern void* data_ov002_0212e518;
extern Unk_ov002_02119484* data_ov002_0212e5bc;
extern void* cameraManager;
extern Unk_027e0bb8* data_027e0bb8;
extern Unk_0203ddb0* data_020f35dc;
extern Unk_020a79ac* data_020ffca4;

// The object's .bss has these at 0x020e54c0, 0x020e54c4, 0x020e54c8. The compiler's order for them depends on
// every name the file declares (not only on this order); with the headers included above, this order gives it.
// REVISIT: why these three come out in this order is not understood (with <algorithm> included first they had to
// be reversed). If a header change moves them in .bss, reorder these three definitions first.
// EVIDENCE: holds the VehicleAndTrackNames src/unk_02092e38.cpp news (and deletes); a word here. Was data_020e54c8.
u32 vehicleAndTrackNames;
Unk_020dd5c8* data_020e54c4;  // the graphics manager (src/unk_02046e5c.cpp)
Unk_020e54c0* data_020e54c0;
}

struct Unk_ov002_0212e678 {
    Unk_02126ee4_Entry* func_ov002_02126ee4(s32 id);
};
static inline Unk_02126ee4_Entry* func_ov002_02126ee4(void* table, u32 id) {
    return ((Unk_ov002_0212e678*)table)->func_ov002_02126ee4((s32)id);
}
extern "C" {
s32 func_ov002_021150ac(Unk_ov002_0212e598* p, Unk_ov002_0212e598_Elem* elem);
void func_ov002_02120bf4(Unk_027e0bb8* p, VecFx32* a, VecFx32* b);
void func_ov002_0210e8a0(void* p);
void func_ov002_0210e8c4(void* p);
void func_ov002_0210eb60(void* p);
void func_ov002_021201e0(Unk_027e0bb4* p);
void func_ov002_021200f8(Unk_027e0bb4* p);
void localPlayerPassCheckpoint(Unk_027e0bb4_Elem* p, int idx, int arg);
Unk_ov002_0212e598_Elem* func_ov002_02113e48(Unk_ov002_0212e598* p);
void func_ov002_02113d18(Unk_ov002_0212e598* p);
void func_ov002_02113844(Unk_ov002_0212e598* p);
BOOL func_ov002_02106bc0(Unk_ov002_0212e598_Elem* elem);
void func_ov002_0211d078(Unk_0212e5c0* p);
Unk_ov002_0211015c_Obj* func_ov002_0211015c(void* p, const char* str);
void func_ov002_02115b54(Unk_ov002_0212e598* p, s32 a);
void func_ov002_02115730(Unk_ov002_0212e598* p, s32 a, int b, int c);
void func_ov002_0211d3ac(Unk_0212e5c0* p, u8 a);
void cameraManagerSetSwitchEnabled(void* p, int a);
int cameraManagerGetChosenKind(void* p);
void cameraManagerSwitchTo(void* p, int a, int b);
void func_ov002_0210faa0(void* p);
void func_ov002_0211b66c(Unk_0212e5c0* p);
void func_ov002_0211b3b0(Unk_0212e5c0* p);
void func_ov002_02116ee4(Unk_ov002_02119484* p, int a);
void func_0203d9a0(Unk_020f35d0* p, void* a, int b);
void func_020a759c(Unk_020a79ac* p);
}

static inline Unk_0203ddb0* Unk_0203ddb0_getInstance() {
    if (data_020f35dc == 0) {
        data_020f35dc = new Unk_0203ddb0();
    }
    return data_020f35dc;
}

static inline Unk_020a79ac* Unk_020a79ac_getInstance() {
    if (data_020ffca4 == 0) {
        data_020ffca4 = new Unk_020a79ac();
    }
    return data_020ffca4;
}

static inline Unk_ov002_02119484* Unk_ov002_02119484_getInstance() {
    if (data_ov002_0212e5bc == 0) {
        data_ov002_0212e5bc = new Unk_ov002_02119484();
    }
    return data_ov002_0212e5bc;
}

// An angle in radians (fx32) to sine and cosine by NitroSDK's table.
static inline int RAD_TO_IDX(fx32 rad) {
    s32 r = FX_ModS32(rad, 0x6488);
    return r * 0xffff / 0x6488;
}

#define RotY(m, rad) MTX_RotY43((m), FX_SinIdx(RAD_TO_IDX(rad)), FX_CosIdx(RAD_TO_IDX(rad)))

// ---- RaceState ----

RaceState::RaceState(u32 a) : GameState(a, 2) {
    unk_10 = 100;
    countdownRunning = 1;
    countdownStep = -1;
    lapsLeft = 2;
    unk_20 = 1;
    finished = 0;
    respawnCheckpoint = 0;
    checkpointsPassed = 0;
    unk_44 = 0;
    unk_45 = 0;
}

RaceState::~RaceState() {
}

void RaceState::enter(int arg) {
    if (arg == 0x23) {
        lapsLeft = 2;
        unk_20 = 1;
        finished = 0;
        respawnCheckpoint = 0;
        checkpointsPassed = 0;
        unk_44 = 0;
        unk_45 = 0;
        respawnPosition.x = 0;
        respawnPosition.y = 0;
        respawnPosition.z = 0;
        respawnDirection.x = 0;
        respawnDirection.y = 0;
        respawnDirection.z = 0;
        unk_22 = 1;
        restart(TRUE);
        Unk_0212e5c0* p = data_ov002_0212e5c0;
        func_ov002_0211b66c(p);
        func_ov002_0211b3b0(p);
        countdownRunning = 1;
        countdownStep = -1;
        Unk_020f35d0* q = data_020f35d0;
        func_0203d9a0(q, q->unk_14, 0xc00);
        func_0203d9a0(q, q->unk_20, 0xc00);
        func_ov002_02116ee4(Unk_ov002_02119484_getInstance(), 0xf);
    }
}

void RaceState::restart(BOOL arg) {
    Unk_ov002_0212e598* p598 = data_ov002_0212e598;
    Unk_027e0bb4* p0bb4 = data_027e0bb4;
    p598->unk_0058 = this;
    Unk_020ffc58* pffc58 = data_020ffc58;
    if (finished) {
        arg = TRUE;
    }
    if (!arg && checkpointsPassed == 0) {
        arg = TRUE;
    }
    if (pffc58->unk_10 != 2 && pffc58->unk_10 != 4 && pffc58->unk_10 != 5) {
        Unk_0212e5c0* p = data_ov002_0212e5c0;
        if (arg) {
            func_ov002_021200f8(p0bb4);
            countdownRunning = p598->unk_24A4 == 0;
            countdownStep = -1;
            func_ov002_0211d3ac(p, countdownRunning);
        } else {
            func_ov002_021201e0(p0bb4);
        }
    }
    if (pffc58->unk_10 != 6 && pffc58->unk_10 != 7) {
        cameraManagerSetSwitchEnabled(cameraManager, 1);
        void* q = cameraManager;
        cameraManagerSwitchTo(q, cameraManagerGetChosenKind(q), 1);
    }
    Unk_ov002_0212e598_Elem* elem = 0;
    finished = 0;
    if (arg) {
        checkpointsPassed = 0;
        lapsLeft = p598->unk_24AC;
        func_ov002_0210faa0(data_ov002_0212e518);
        elem = func_ov002_02113e48(p598);
        func_ov002_02113d18(p598);
        func_ov002_02113844(p598);
    }
    if (arg || checkpointsPassed == 0) {
        unk_20 = 1;
        if (elem != 0) {
            func_ov002_02115730(p598, func_ov002_021150ac(p598, elem), 0, 0);
            setRespawnPoint(&elem->unk_28, elem->unk_9C, elem);
        }
        if (p598->unk_24A4 == 2) {
            countdownRunning = 0;
            func_ov002_02120074(p0bb4)->vf8();
            func_ov002_021201e0(p0bb4);
        } else {
            func_ov002_02120074(p0bb4)->vf8();
        }
    } else {
        func_ov002_02115730(p598, respawnCheckpoint, 0, 0);
        func_ov002_02120bf4(data_027e0bb8, &respawnPosition, &respawnDirection);
        func_ov002_02120074(p0bb4)->vf8();
        func_ov002_021201e0(p0bb4);
    }
    if (p598->unk_24A4 == 0) {
        func_020a759c(Unk_020a79ac_getInstance());
    }
    func_02091a58(data_020ffc44, 0x3f, 0x3f, 0xf6);
}

void RaceState::update(int arg) {
    Unk_ov002_0212e598* p598 = data_ov002_0212e598;
    Unk_020e54c0* pe54c0 = data_020e54c0;
    if (finished) {
        return;
    }
    if (!p598->unk_24A0) {
        return;
    }
    if (pe54c0->vf2(0x100)) {
        return;
    }
    if (!pe54c0->vf4(8)) {
        return;
    }
    if (p598->unk_24A4 == 0) {
        stateMachine->setNextState(0x50);
    }
}

void RaceState::onFinishLine(int arg) {
    Unk_ov002_0212e598_Elem* elem = func_ov002_02113e48(data_ov002_0212e598);
    if (elem != 0 && !func_ov002_02106bc0(elem)) {
        if (checkpointsPassed == data_ov002_0212e598->unk_2498) {
            finished = 1;
            func_ov002_0211d078(data_ov002_0212e5c0);
        }
        return;
    }
    if (unk_20) {
        unk_20 = 0;
        return;
    }
    Unk_ov002_0212e598_Elem* elem2 = func_ov002_02113e48(data_ov002_0212e598);
    BOOL result = elem2 != 0 ? func_ov002_02106bc0(elem2) : FALSE;
    if (!result) {
        return;
    }
    BOOL flag = TRUE;
    Unk_ov002_0212e598* p598 = data_ov002_0212e598;
    for (u32 i = 0; i < p598->unk_2498 - 1; i++) {
        char buf[20];
        snprintf(buf, sizeof(buf), "cp%d", i);
        Unk_ov002_0211015c_Obj* obj = func_ov002_0211015c(data_ov002_0212e518, buf);
        if (obj == 0) {
            return;
        }
        if (obj->unk_F8) {
            flag = FALSE;
            break;
        }
    }
    if (!flag) {
        return;
    }
    lapsLeft--;
    if (lapsLeft == 0) {
        finished = 1;
        func_ov002_0211d078(data_ov002_0212e5c0);
    } else {
        Unk_ov002_0212e598* p598b = data_ov002_0212e598;
        func_ov002_02115b54(p598b, func_ov002_021150ac(p598b, elem));
    }
    for (u32 i = 0; i < p598->unk_2498 - 1; i++) {
        char buf[20];
        snprintf(buf, sizeof(buf), "cp%d", i);
        Unk_ov002_0211015c_Obj* obj = func_ov002_0211015c(data_ov002_0212e518, buf);
        if (obj == 0) {
            return;
        }
        obj->unk_F8 = 1;
    }
}

void RaceState::onCheckpoint(int index, int arg) {
    Unk_ov002_0212e598* p598 = data_ov002_0212e598;
    u32 unk;
    Unk_ov002_0212e598_Elem* elem = p598->unk_0060[index];
    unk = elem->unk_00 & 0xff;
    Unk_02126ee4_Entry* entry = func_ov002_02126ee4(data_ov002_0212e678, unk);
    checkpointsPassed++;
    if (data_020ffc58->unk_20 != 0 || (unk != 0x81 && unk != 0x80)) {
        respawnCheckpoint = index;
        const VecFx32* src = &elem->unk_28;
        respawnPosition.x = src->x;
        respawnPosition.y = src->y;
        respawnPosition.z = src->z;
        respawnDirection = entry->unk_24;
        const VecFx32* v = elem->unk_9E ? &entry->unk_18 : &entry->unk_0C;
        VecFx32 vAdd;
        vAdd.x = v->x;
        vAdd.y = v->y;
        vAdd.z = v->z;
        MtxFx43 m;
        switch (elem->unk_9C) {
        case 0:
            RotY(&m, 0);
            break;
        case 1:
            RotY(&m, 0x1922);
            break;
        case 2:
            RotY(&m, 0x3244);
            break;
        case 3:
            RotY(&m, 0x4b66);
            break;
        }
        MTX_MultVec33(&respawnDirection, (MtxFx33*)&m, &respawnDirection);
        MTX_MultVec33(&vAdd, (MtxFx33*)&m, &vAdd);
        respawnPosition.x += vAdd.x;
        respawnPosition.y += vAdd.y;
        respawnPosition.z += vAdd.z;
    }
    if (p598->unk_24A4 == 0) {
        localPlayerPassCheckpoint(func_ov002_02120074(data_027e0bb4), index, arg);
    }
}

void RaceState::updateCountdown() {
    Unk_0212e5c0* p = data_ov002_0212e5c0;
    if (!p->unk_161) {
        func_ov002_0210e8a0(p->unk_128);
    }
    s32 n150 = p->unk_150;
    Unk_02005a3c ref(data_027e0bb8->unk_9C);
    if (n150 > 0x2000) {
        if (ref.ptr != 0) {
            ref.ptr->unk_18->unk_04 = 13;
            ref.ptr->unk_18->unk_05 = 0;
            ref.ptr->unk_18->unk_06 = 0;
        }
        if (countdownStep != 0) {
            Unk_020f35d0* q = data_020f35d0;
            q->func_0203d16c(Unk_0203ddb0_getInstance());
            countdownStep = 0;
        }
    } else if (n150 > 0x1000) {
        if (ref.ptr != 0) {
            ref.ptr->unk_18->unk_04 = 13;
            ref.ptr->unk_18->unk_05 = 0;
            ref.ptr->unk_18->unk_06 = 0;
        }
        if (countdownStep != 1) {
            Unk_020f35d0* q = data_020f35d0;
            q->func_0203d16c(Unk_0203ddb0_getInstance());
            countdownStep = 1;
        }
    } else if (n150 > 0) {
        if (ref.ptr != 0) {
            ref.ptr->unk_18->unk_04 = 0;
            ref.ptr->unk_18->unk_05 = 13;
            ref.ptr->unk_18->unk_06 = 0;
        }
        if (countdownStep != 2) {
            Unk_020f35d0* q = data_020f35d0;
            q->func_0203d16c(Unk_0203ddb0_getInstance());
            countdownStep = 2;
        }
    } else if (n150 == 0) {
        if (ref.ptr != 0) {
            ref.ptr->unk_18->unk_04 = 0;
            ref.ptr->unk_18->unk_05 = 0;
            ref.ptr->unk_18->unk_06 = 13;
        }
        countdownRunning = 0;
        func_ov002_0210e8c4(p->unk_128);
        func_ov002_0210eb60(p->unk_128);
        func_ov002_0210e8a0(p->unk_128);
        func_ov002_021201e0(data_027e0bb4);
        SaveTables* q = saveTables;
        ((Unk_020cc8b0*)q->tables[q->profile * 3 + 2].table)->func_020cbcf0(data_020ffc58->unk_10);
        if (countdownStep != 3) {
            Unk_020f35d0* q2 = data_020f35d0;
            q2->func_0203d16c(Unk_0203ddb0_getInstance()->unk_04);
            countdownStep = 3;
        }
    }
}

void RaceState::setRespawnPoint(const VecFx32* src, int rot, Unk_ov002_0212e598_Elem* elem) {
    VecFx32 v30;
    VecFx32 vAdd;
    VecFx32 v24;
    v30.x = 0;
    v30.y = 0;
    v30.z = -0xfff;
    vAdd.x = 0;
    vAdd.y = 0;
    vAdd.z = 0;
    v24.x = src->x;
    v24.y = src->y;
    v24.z = src->z;
    if (elem != 0) {
        Unk_02126ee4_Entry* entry = func_ov002_02126ee4(data_ov002_0212e678, elem->unk_00);
        v30 = entry->unk_24;
        vAdd = elem->unk_9E ? entry->unk_18 : entry->unk_0C;
    }
    MtxFx43 m;
    switch (rot) {
    case 0:
        RotY(&m, 0);
        break;
    case 1:
        RotY(&m, 0x1922);
        break;
    case 2:
        RotY(&m, 0x3244);
        break;
    case 3:
        RotY(&m, 0x4b66);
        break;
    }
    MTX_MultVec33(&v30, (MtxFx33*)&m, &v30);
    MTX_MultVec33(&vAdd, (MtxFx33*)&m, &vAdd);
    v24.x += vAdd.x;
    v24.y += vAdd.y;
    v24.z += vAdd.z;
    respawnPosition = v24;
    respawnDirection = v30;
    respawnCheckpoint = func_ov002_021150ac(data_ov002_0212e598, elem);
    func_ov002_02120bf4(data_027e0bb8, &v24, &v30);
}

