// 0x02091efc..0x02092e38 (.text), 0x020e13c0..0x020e1450 (.data): one translation unit. All of it is ARM code. Its
// .bss is empty in the ROM (0x020ffc54): its copies of three tag tables' s_instance are dropped by the link.
//
// Unk_02092da0, one of the three objects behind Unk_02091eb0's interface (src/unk_02091d48.cpp). Its vf0 creates
// the singletons of a mode (most of them overlay 2's objects), sets them up from data_020ffc58's list and the save
// tables' record, and starts the screen fade; its vf1 deletes them again and clears three tag tables. The functions
// come in the reverse of their order here, then the interface's destructor copies and the list's at().
// Names are placeholders except where the code shows what a thing is.
#define UNK_020069B8_NO_FUNC_02044DB4
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "unk_0203df5c.h"
#include "unk_02042600.h"
#include "unk_02042aa4.h"
#include "unk_02046e5c.h"
#include "unk_020f35d0.h"
#include "unk_020ffbe0.h"
#include "unk_020ffc44.h"
#include "unk_027e0bb4.h"
#include "unk_ov002_0212e5c0.h"
#include "unk_ov002_02110e00.h"

#include <nitro/code32.h>

#include "unk_020923ac.h"

// ---- what the unit uses from elsewhere (dsd's names) ----

// data_020ffc58's list (src/unk_020ffc58.h): 16-byte entries of a type (0..2), a name's number and two values.
struct Unk_020ffc58_Entry {
    s32 unk_00;
    s32 unk_04;
    s32 unk_08;
    s32 unk_0C;
};

struct Unk_020ffc58 {
    u8 unk_00[4];
    std::vector<Unk_020ffc58_Entry> unk_04;
    s32 unk_10;
    u8 unk_14[0xc];
    s32 unk_20;
};

extern "C" Unk_020ffc58* data_020ffc58;

// The save tables' record of the current profile (Unk_02042600::unk_04[unk_02 * 3]); only what this file reads.
// REVISIT: which of the Unk_02042710 classes this is is not known; the fields are read through a cast.
struct Unk_02092458_Rec {
    u8 unk_00[0xf];
    u8 unk_0F;
    u8 unk_10;
    u8 unk_11[0x14];
    u8 unk_25;
    u8 unk_26;
    u8 unk_27;
    s32 unk_28;
};

struct Unk_020e061c_I {
    virtual void vf0(int a);
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
};
extern "C" Unk_020e061c_I* data_020ffc48;

// The collision world's interface (src/unk_0205e334.h); only its slot 15 is called here.
struct Unk_020debe8 {
    virtual ~Unk_020debe8();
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
};
template <class T>
struct Unk_020dec44_T {
    static T* s_instance;
};

struct Unk_ov002_0212e598 {
    u8 unk_0000[0x24c4];
    Unk_ov002_0212e598();
    ~Unk_ov002_0212e598();
};

struct Unk_ov002_0212e518 {
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual ~Unk_ov002_0212e518();
    u8 unk_04[0x40];
    u8 unk_44;
    u8 unk_45[0x13];
    Unk_ov002_0212e518();
};

struct Unk_ov002_0212e670 {
    virtual ~Unk_ov002_0212e670();
    u8 unk_04[0xc];
    Unk_ov002_0212e670();
};

struct Unk_ov002_0212e678 {
    u8 unk_00[0x18];
    Unk_ov002_0212e678();
    ~Unk_ov002_0212e678();
    void func_ov002_02126f50();
};

struct Unk_ov002_0212e778 {
    u8 unk_000[0x2b4];
    u32 unk_2B4;
    u32 unk_2B8;
    Unk_ov002_0212e778() : unk_2B4(0), unk_2B8(0) {}
    // REVISIT: declared only so that delete tests the pointer first, as the ROM does (with none, it does not).
    ~Unk_ov002_0212e778() {}
};

struct VehicleConfig {
    virtual ~VehicleConfig();
    u8 unk_004[0x2e8];
    VehicleConfig();
};

// src/unk_0209d598.cpp.
struct Unk_020ffc60 {
    u8 unk_00[0x18];
    Unk_020ffc60();
    ~Unk_020ffc60();
    void func_0209d984();
};

struct Unk_020a79ac {
    virtual ~Unk_020a79ac();
    u8 unk_04[0x44];
    Unk_020a79ac();
};

struct Unk_027e0ba4 {
    virtual ~Unk_027e0ba4();
    u8 unk_04[0x30];
    s32 unk_34;
    Unk_027e0ba4();
};

struct Unk_027e0ba8 {
    u8 unk_00[0x10];
    Unk_027e0ba8();
    ~Unk_027e0ba8();
};

struct CameraManager {
    u8 unk_00[0x58];
    CameraManager();
    ~CameraManager();
};

struct Unk_027e0bb0 {
    u8 unk_00[0xc];
    Unk_027e0bb0();
    ~Unk_027e0bb0();
};

struct Unk_027e0bb8 {
    u8 unk_00[0x104];
    Unk_027e0bb8();
    ~Unk_027e0bb8();
};

// A player: one of the classes derived from the players' base class (src/unk_ov002_02110e00.h).
struct Unk_02092458_Obj : Unk_ov002_02110e00 {
    u8 unk_B4[0xd0 - 0xb4];
    s32 unk_D0;
};

struct Unk_02092458_308 {
    u8 unk_00[0x10];
    u8 unk_10;
    u8 unk_11[0xb];
    s32 unk_1C;
};

extern "C" {
extern Unk_ov002_0212e598* data_ov002_0212e598;
extern Unk_ov002_0212e518* data_ov002_0212e518;
extern Unk_ov002_0212e670* data_ov002_0212e670;
extern Unk_ov002_0212e678* data_ov002_0212e678;
extern Unk_ov002_0212e778* data_ov002_0212e778;
extern VehicleConfig* vehicleConfig;
extern Unk_020ffc60* data_020ffc60;
extern Unk_020a79ac* data_020ffca4;
extern Unk_027e0ba4* data_027e0ba4;
extern Unk_027e0ba8* data_027e0ba8;
extern CameraManager* cameraManager;
extern Unk_027e0bb0* data_027e0bb0;
extern Unk_027e0bb8* data_027e0bb8;

void func_0203d2a0(Unk_020f35d0* self, u8 enable, fx32 fadeSeconds);
void func_0203d318(Unk_020f35d0* self, u8 enable);
void func_0203d324(Unk_020f35d0* self, u8 enable, fx32 fadeSeconds, s32 track);
void func_0203d350(Unk_020f35d0* self);
void func_0203d44c(Unk_020f35d0* self, s32 env, s32 horn, s32 arg3);
// REVISIT: src/unk_0203d16c.cpp defines it with no parameter (it is empty); the ROM passes data_020f35d0 here.
void func_0203d930(Unk_020f35d0* self);
void func_02093d14(Unk_020ffc58* p);
const char* func_02094bdc(Unk_020ffc58* p, s32 n);
void func_02094c14(Unk_020ffc58* p);
void func_020a7338(Unk_027e0ba4* p, int a, int b);
void func_020a7518(Unk_027e0ba4* p);
void func_020a75d0(Unk_020a79ac* p);
void func_ov002_02115bec(Unk_ov002_0212e598* p, s32 a);
void func_ov002_02115c74(Unk_ov002_0212e598* p);
void func_ov002_02116030(Unk_ov002_0212e598* p);
void func_ov002_0211d454(Unk_0212e5c0* p);
void func_ov002_0211e7ac(Unk_027e0bb0* p);
Unk_02092458_Obj* func_ov002_0211fb90(Unk_027e0bb4* p, BOOL a);
Unk_02092458_Obj* func_ov002_0211fd7c(Unk_027e0bb4* p);
Unk_02092458_Obj* func_ov002_0211feec(Unk_027e0bb4* p);
void func_ov002_02120258(Unk_027e0bb4* p);
void func_ov002_021220d8(Unk_027e0bb8* p);
void func_ov002_021224f4(Unk_027e0bb8* p);
void func_ov002_02122338(Unk_027e0bb8* p);
}
static inline void func_ov002_02126f50(Unk_ov002_0212e678* p) {
    p->func_ov002_02126f50();
}

// ---- the unit ----

// Rumble (data_020ffc48) is used while this is set.
u8 data_020e13c0 = 1;

// The interface of Unk_02091eb0's objects (src/unk_02091d48.cpp declares only its first two functions; its vtable
// 0x020e13dc and destructor copies are this object's, the first in link order).
// REVISIT: a shared header for the interface and its three classes would replace the two partial declarations.
// unk_04: the object's number in that list (this one 1; 0x02093408's 0, 0x0209d574's 2).
struct Unk_02091eb0_Elem {
    u32 unk_04;

    Unk_02091eb0_Elem(u32 n) : unk_04(n) {}
    virtual void vf0() = 0;
    virtual void vf1() = 0;
    virtual ~Unk_02091eb0_Elem() {}
};

struct Unk_02092da0 : Unk_02091eb0_Elem {
    Unk_02092da0();
    virtual void vf0();
    virtual void vf1();
    // REVISIT: inline only for the order of its copies (D1, D0, at the start of the object as in the ROM); defined
    // out of line it gives D0 before D1.
    virtual ~Unk_02092da0() {}
};

Unk_02092da0::Unk_02092da0() : Unk_02091eb0_Elem(1) {}

void Unk_02092da0::vf0() {
    s32 last;
    Unk_02092458_Rec* rec;
    Unk_020dd5c8* g;
    u32 i;
    Unk_020ffc58* list;
    Unk_027e0bb4* players;
    Unk_02042600* tables;
    data_020f35e0->func_0203e164();
    data_020f35e0->func_0203e0f4();
    tables = data_020f361c;
    rec = (Unk_02092458_Rec*)tables->unk_04[tables->unk_02 * 3].unk_00;
    g = data_020e54c4;
    list = data_020ffc58;
    g->vf2(1);
    if (list->unk_10 != 7 && list->unk_10 != 6) {
        g->vf4(rec->unk_10 == 0);
    }
    if (list->unk_10 == 3) {
        func_02094c14(list);
        list->unk_10 = 3;
        func_02093d14(list);
    }
    g->vf25(0);
    g->vf26(0);
    g->vf27(0);
    g->vf28(0);
    g->vf8(1);
    if (data_020e13c0) {
        data_020ffc48->vf0(2);
    }
    func_0203d2a0(data_020f35d0, rec->unk_26, 0);
    func_0203d324(data_020f35d0, rec->unk_25, 0, 0);
    func_0203d318(data_020f35d0, rec->unk_27);
    func_0203d930(data_020f35d0);
    data_020f35e0->func_0203e19c(TRUE, list->unk_20 + 1, 1);
    func_0208a728(data_020ffbe0, 2);
    if (data_ov002_0212e778 == 0) {
        data_ov002_0212e778 = new Unk_ov002_0212e778();
    }
    if (data_027e0ba4 == 0) {
        data_027e0ba4 = new Unk_027e0ba4();
    }
    if (data_ov002_0212e670 == 0) {
        data_ov002_0212e670 = new Unk_ov002_0212e670();
    }
    if (cameraManager == 0) {
        cameraManager = new CameraManager();
    }
    if (data_027e0bb0 == 0) {
        data_027e0bb0 = new Unk_027e0bb0();
    }
    if (data_027e0ba8 == 0) {
        data_027e0ba8 = new Unk_027e0ba8();
    }
    if (data_027e0bb4 == 0) {
        data_027e0bb4 = new Unk_027e0bb4();
    }
    if (data_ov002_0212e5c0 == 0) {
        data_ov002_0212e5c0 = new Unk_0212e5c0();
    }
    if (vehicleConfig == 0) {
        vehicleConfig = new VehicleConfig();
    }
    if (data_ov002_0212e518 == 0) {
        data_ov002_0212e518 = new Unk_ov002_0212e518();
    }
    if (data_027e0bb8 == 0) {
        data_027e0bb8 = new Unk_027e0bb8();
    }
    if (data_ov002_0212e678 == 0) {
        data_ov002_0212e678 = new Unk_ov002_0212e678();
    }
    if (data_020ffc60 == 0) {
        data_020ffc60 = new Unk_020ffc60();
    }
    if (list->unk_10 != 2 && list->unk_10 != 4 && list->unk_10 != 5) {
        data_020ffc60->func_0209d984();
    }
    if (data_027e0bb4 == 0) {
        data_027e0bb4 = new Unk_027e0bb4();
    }
    players = data_027e0bb4;
    last = 0;
    for (i = 0; i < list->unk_04.size(); i++) {
        Unk_020ffc58_Entry& e = list->unk_04.at(i);
        switch (e.unk_00) {
        case 0: {
            Unk_02092458_Obj* o = func_ov002_0211feec(players);
            o->func_ov002_02110d44(Unk_020069b8_T<Unk_020e54cc>(func_02094bdc(list, e.unk_04)), e.unk_08);
            o->func_ov002_02110d34("");
            last = e.unk_08;
            break;
        }
        case 1: {
            Unk_02092458_Obj* o = func_ov002_0211fb90(players, e.unk_0C == -1 ? TRUE : FALSE);
            o->func_ov002_02110d44(Unk_020069b8_T<Unk_020e54cc>(func_02094bdc(list, e.unk_04)), e.unk_08);
            o->func_ov002_02110d34("");
            o->unk_D0 = e.unk_0C;
            break;
        }
        case 2: {
            Unk_02092458_Obj* o = func_ov002_0211fd7c(players);
            o->func_ov002_02110d44(Unk_020069b8_T<Unk_020e54cc>(func_02094bdc(list, e.unk_04)), e.unk_08);
            o->func_ov002_02110d34("");
            break;
        }
        }
    }
    s32 horn = last % 8;
    s32 env = list->unk_20;
    if (list->unk_10 == 6) {
        switch (env) {
        case 0:
            env = 3;
            break;
        case 1:
            env = 4;
            break;
        case 2:
            env = 5;
            break;
        }
    }
    s32 mode = 1;
    switch (rec->unk_28) {
    case 1:
        mode = 2;
        break;
    case 2:
        mode = 3;
        break;
    }
    func_0203d44c(data_020f35d0, env, horn, mode);
    data_ov002_0212e518->unk_44 = 0;
    func_ov002_021224f4(data_027e0bb8);
    func_ov002_0211e7ac(data_027e0bb0);
    func_ov002_02120258(data_027e0bb4);
    g->vf52(Unk_020069b8_T<Unk_020f35f0>("particles/spray"), 0);
    g->vf52(Unk_020069b8_T<Unk_020f35f0>("particles/finesmoke"), 0);
    g->vf52(Unk_020069b8_T<Unk_020f35f0>("network/font"), 0);
    g->vf52(Unk_020069b8_T<Unk_020f35f0>("hud/backing"), 0);
    func_ov002_02122338(data_027e0bb8);
    if (data_ov002_0212e598 == 0) {
        data_ov002_0212e598 = new Unk_ov002_0212e598();
    }
    func_ov002_02116030(data_ov002_0212e598);
    if (data_020ffca4 == 0) {
        data_020ffca4 = new Unk_020a79ac();
    }
    if (rec->unk_0F == 0) {
        if (data_020ffca4 == 0) {
            data_020ffca4 = new Unk_020a79ac();
        }
        func_020a75d0(data_020ffca4);
    }
    data_020f3634->func_020428f0(2);
    Unk_027e0ba4* p = data_027e0ba4;
    Unk_02092458_308* q = ((Unk_02092458_308**)func_ov002_02120074(data_027e0bb4)->unk_B4)[0xc2];
    func_020a7518(p);
    p->unk_34 = q->unk_1C;
    func_020a7338(p, 0, 0);
    q->unk_10 = 1;
    Unk_0212e5c0* r = data_ov002_0212e5c0;
    r->vf0();
    func_ov002_02115c74(data_ov002_0212e598);
    func_ov002_02115bec(data_ov002_0212e598, data_027e0bb4->unk_34);
    Unk_020f35e0* s = data_020f35e0;
    s->func_0203e164();
    s->func_0203e19c(FALSE, 0, 1);
    func_ov002_0211d454(r);
    func_02091a58(data_020ffc44, 0x3f, 0x3f, 0xf6);
}

void Unk_02092da0::vf1() {
    delete data_ov002_0212e598;
    data_ov002_0212e598 = 0;
    data_020f3634->func_0204288c(2);
    data_ov002_0212e5c0->vf1();
    delete data_ov002_0212e5c0;
    data_ov002_0212e5c0 = 0;
    delete data_ov002_0212e518;
    data_ov002_0212e518 = 0;
    delete data_ov002_0212e670;
    data_ov002_0212e670 = 0;
    delete vehicleConfig;
    vehicleConfig = 0;
    delete data_027e0bb4;
    data_027e0bb4 = 0;
    delete data_027e0ba8;
    data_027e0ba8 = 0;
    delete cameraManager;
    cameraManager = 0;
    delete data_027e0bb0;
    data_027e0bb0 = 0;
    delete data_027e0ba4;
    data_027e0ba4 = 0;
    delete data_020ffc60;
    data_020ffc60 = 0;
    func_ov002_02126f50(data_ov002_0212e678);
    delete data_ov002_0212e678;
    data_ov002_0212e678 = 0;
    func_ov002_021220d8(data_027e0bb8);
    delete data_027e0bb8;
    data_027e0bb8 = 0;
    delete data_ov002_0212e778;
    data_ov002_0212e778 = 0;
    func_0208a6e0(data_020ffbe0);
    func_0203d350(data_020f35d0);
    delete data_027e0bb4;
    data_027e0bb4 = 0;
    delete data_020ffca4;
    data_020ffca4 = 0;
    data_020f35e0->func_0203e970();
    Unk_020dec44_T<Unk_020debe8>::s_instance->vf15();
    Unk_020dd5c8* g = data_020e54c4;
    g->vf4(0);
    g->vf53();
    g->vf40();
    g->vf42();
    g->vf43();
    g->vf44();
    func_clearTable<Unk_020f35f8>();
    func_clearTable<Unk_020f35f0>();
    func_clearTable<Unk_020f3604>();
    data_020ffc48->vf3();
    if (data_020e13c0) {
        data_020ffc48->vf1();
    }
    data_020f35e0->func_0203e490(TRUE, 0, 0);
    g->vf4(0);
}

