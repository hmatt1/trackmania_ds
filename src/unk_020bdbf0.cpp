// 0x020bdbf0..0x020c2054 (.text), 0x020e3500..0x020e3b78 (.data), 0x020db5ac..0x020db5bc (.rodata): one translation
// unit, Thumb code but the base's destructor and three classes' inline virtuals (ARM).
//
// The race result screens: eight classes 0x02042b70 creates (indexes 0x2b..0x32), derived from one abstract base
// (Unk_020e38c0, named for its vtable; its constructor is inlined into theirs), itself derived from Unk_020bb914
// (src/unk_020bb914.h). See docs/2026-12-07_object_020bdbf0_notes.md.
// Names are placeholders except where the code shows what a thing is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "unk_020065f0.h"
#include "unk_0203ff90.h"
#include "unk_0208a344.h"
#include "unk_020ffbe0.h"
#include "unk_020bb914.h"
#include "unk_020f35d0.h"
#include "unk_020f35ec.h"
#include "unk_02042600.h"
#include "unk_02042aa4.h"
#include "unk_020ffc58.h"
#include "unk_027e0bb4.h"
#include "unk_ov002_0212e5c0.h"
#include "unk_020b7f00.h"

#include <algorithm>
#include <vector>

// ---- what the unit uses from elsewhere (dsd's names) ----

struct Unk_ov002_0212e598_58 {
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(int arg);
};

struct Unk_ov002_0212e598 {
    u8 unk_0000[4];
    Unk_02093828 unk_0004;
    Unk_ov002_0212e598_58* unk_0058;
    u8 unk_005C[0x24a4 - 0x5c];
    s32 unk_24A4;
};

struct Unk_ov002_02119484 {
    u8 unk_00[0x318];
    Unk_ov002_02119484();
};

struct Unk_020a79ac {
    u8 unk_00[0x48];
    Unk_020a79ac();
};

// The class with constructor 0x0209f3d8 (src/unk_0209d598.cpp); only its base is needed here.
struct Unk_0209f3d8 : Unk_020065f0 {};

// src/unk_0209d598.cpp.
struct Unk_020ffc60 {
    u8 unk_00[0x14];
    Unk_Ptr<Unk_0209f3d8> unk_14;

    void func_0209d690(BOOL keep, BOOL b);
    void func_0209d5dc();
};

// The object of index 0x56 (one of the classes 0x02042b70 creates); only the byte set here is known.
struct Unk_020bdbf0_56 {
    u8 unk_00[0xe6];
    u8 unk_E6;
};

// What a save record's object (data_020f361c's) keeps at 0x38: names of 11 characters.
struct Unk_020bdbf0_Names {
    u8 unk_00[0x38];
    char unk_38[1][11];
};

// What data_027e0bac points to (overlay 2's); 0x0211dc34 gives one of its parts.
struct Unk_027e0bac_Part {
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
};

struct Unk_027e0bac {
    u8 unk_00[0x28];
    s32 unk_28;
    u8 unk_2C;
};

extern "C" {
extern Unk_ov002_0212e598* data_ov002_0212e598;
extern Unk_020ffc08* data_020ffc08;
extern Unk_027e0bac* data_027e0bac;

u32 func_020bce00(Unk_020ffd2c* p);
void func_ov002_021201e0(Unk_027e0bb4* p);
Unk_027e0bac_Part* func_ov002_0211dc34(Unk_027e0bac* p, int i);

void func_01fffa74(Unk_ov002_0212e598* p, int arg);

Unk_0208e034* func_02090e0c(Unk_020ffc08* m, u32 kind, const Unk_Vec2& pos);
u32 func_020bd368(Unk_020ffd2c* t, s32 mode, s32 a, s32 b, s32 c, u32 medal, u32 players);
void func_020bd440(Unk_020ffd2c* t, s32* a, s32* b, s32* c, s32 mode, s32 x, s32 y);
void func_020bd480(Unk_020ffd2c* t, u32* a, u32* b, u32* c, s32 mode, s32 x, s32 y);
extern Unk_Vec2 data_020ffd30;
extern Unk_Vec2 data_020ffd38;
extern Unk_Vec2 data_020ffd40;
extern Unk_Vec2 data_020ffd48;

Unk_Ptr<Unk_0208afe0> func_020910a4(Unk_020ffc08* m, int i);
Unk_0208fd8c* func_02090fa4(Unk_020ffc08* m, const char* s, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);
Unk_0208fd8c* func_02091010(Unk_020ffc08* m, const char* name, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);
// REVISIT: as in src/unk_020c6010.cpp (src/unk_0208a960.h, Unk_ptrFrom); its real form is not known.
Unk_Ptr<Unk_0208e034> func_0208f868(Unk_0208e034* p);
extern Unk_020ffc60* data_020ffc60;
extern u8 data_020dd334;
extern Unk_ov002_02119484* data_ov002_0212e5bc;
extern Unk_020a79ac* data_020ffca4;

void func_020a75d0(Unk_020a79ac* p);
void func_ov002_02118028(Unk_ov002_02119484* p);
void func_ov002_0211ab18(Unk_0212e5c0* p, int a, int b, int c);

BOOL func_020bd234(Unk_020ffd2c* p, s32 mode, s32 a, s32 b, s32 c);
BOOL func_02093b8c(Unk_020ffc58* p);
void func_020942c0(Unk_020ffc58* p, s32 mode, s32 a, s32 b, s32 c, s32 d);
void func_0209e46c(Unk_0209f3d8* p);
void func_ov002_02115c18(Unk_ov002_0212e598* p);
void func_ov002_02115bec(Unk_ov002_0212e598* p, s32 a);
void func_ov002_02115bac(Unk_ov002_0212e598* p);
void func_ov002_021144d8(Unk_ov002_0212e598* p, int a);
}

// The HUD (src/unk_020c6010.cpp); only what this file calls.
struct Unk_020c6ffc {
    s32 func_020c63a8(int i);
};

static inline Unk_020c6ffc* Unk_020bdbf0_hud(Unk_0212e5c0* p) {
    return (Unk_020c6ffc*)((u8*)p + 0x4ec);
}

// 20 bytes: a player's place in a network race (0x020c04d0 sorts them by time).
struct Unk_020bdbf0_Rank {
    s32 unk_00;
    s32 unk_04;  // the medal
    s32 unk_08;  // the player
    s32 unk_0C;  // the time
    u8 unk_10;

    Unk_020bdbf0_Rank() : unk_00(0), unk_04(0), unk_08(0), unk_0C(0), unk_10(1) {}
    bool operator<(const Unk_020bdbf0_Rank& o) const {
        if (unk_10) {
            return unk_0C < o.unk_0C;
        }
        return unk_00 > o.unk_00;
    }
};

// A counter of overlay 2's (84 bytes; as in src/unk_020c6010.cpp).
struct Unk_ov002_0210f04c {
    u8 unk_00[0x54];

    Unk_ov002_0210f04c();
    ~Unk_ov002_0210f04c();
    void func_0210e8e0(s32 v);
    void func_0210e918(int v);
    void func_0210eb34(u8 show);
    void func_0210ec5c();
    void func_0210ed60(const Unk_Vec2& pos, int a, int b, int c, int d, int e);
};

// ---- the unit ----

#include <nitro/code32.h>

struct Unk_020e38c0 : Unk_020bb914 {
    u8 unk_B4;
    u8 unk_B5;
    s32 unk_B8;
    Unk_ov002_0210f04c unk_BC;
    Unk_ov002_0210f04c unk_110;
    Unk_ov002_0210f04c unk_164;
    s32 unk_1B8;  // the race time
    u32 unk_1BC;
    u32 unk_1C0;  // the open entries (0x020c0260) before the race

    Unk_020e38c0(u32 index) : Unk_020bb914(index), unk_B4(1), unk_B8(-1) {}
    void func_020bff34(Unk_Ptr<Unk_02090a08> a, BOOL b, const char* name);
    void func_020c0020();
    void func_020c011c();
    u32 func_020c0260();
    void func_020c02f0(Unk_Ptr<Unk_02090a08> a, s32 before, s32 after);
    s32 func_020c04d0(s32 player);
    s32 func_020c0604();
    s32 func_020c0664();
    s32 func_020c06c4();
    s32 func_020c089c();
    void func_020c0914(u32 medal);
    void func_020c09fc(Unk_Ptr<Unk_02090a08> a, u32 n, fx32* x);
    void func_020c0a94(Unk_Ptr<Unk_02090a08> a, u32 medal, fx32* x);
    void func_020c0b24(Unk_Ptr<Unk_02090a08> a);
    void func_020c0ec4(Unk_Ptr<Unk_02090a08> a);
    virtual ~Unk_020e38c0() {}
    virtual void vf3(int arg);
    virtual void vf5(int arg);
    virtual void vf25(int arg);
    virtual void vf26(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b);
};

struct Unk_020bfee4 : Unk_020e38c0 {
    Unk_020bfee4();
    virtual void vf5(int arg);
    virtual void vf15(Unk_020bb914_Items* items, Unk_020bb914_15* p);
};

struct Unk_020bfb78 : Unk_020e38c0 {
    Unk_020bfb78();
    virtual void vf5(int arg);
    virtual void vf15(Unk_020bb914_Items* items, Unk_020bb914_15* p);
    virtual const char* vf23() { return "HUD/cell/HUD_UI_palette"; }
};

struct Unk_020bf780 : Unk_020e38c0 {
    Unk_020bf780();
    virtual void vf5(int arg);
    virtual void vf15(Unk_020bb914_Items* items, Unk_020bb914_15* p);
};

struct Unk_020bf4a0 : Unk_020e38c0 {
    Unk_020bf4a0();
    virtual void vf5(int arg);
    virtual void vf15(Unk_020bb914_Items* items, Unk_020bb914_15* p);
};

struct Unk_020bf804 : Unk_020e38c0 {
    Unk_020bf804();
    virtual void vf11();
    virtual void vf15(Unk_020bb914_Items* items, Unk_020bb914_15* p);
    virtual const char* vf21() { return 0; }
    virtual const char* vf22() { return 0; }
};

struct Unk_020bf250 : Unk_020e38c0 {
    Unk_020bf250();
    virtual BOOL vf9(u32 i);
    virtual void vf15(Unk_020bb914_Items* items, Unk_020bb914_15* p);
    virtual void vf26(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b);
};

struct Unk_020bef3c : Unk_020e38c0 {
    Unk_Ptr<Unk_0208fd8c> unk_1C4;

    Unk_020bef3c();
    virtual void vf4(int arg);
    virtual BOOL vf9(u32 i);
    virtual void vf15(Unk_020bb914_Items* items, Unk_020bb914_15* p);
    virtual void vf25(int arg);
    virtual void vf26(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b);
    virtual void vf27(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b);
};

struct Unk_020be9b8 : Unk_020e38c0 {
    Unk_Ptr<Unk_0208fd8c> unk_1C4[4];
    Unk_Ptr<Unk_0208fd8c> unk_1D4[4];
    Unk_ov002_0210f04c unk_1E4[4];

    Unk_020be9b8();
    void func_020be184();
    virtual void vf4(int arg);
    virtual void vf11();
    virtual void vf15(Unk_020bb914_Items* items, Unk_020bb914_15* p);
    virtual const char* vf21() { return "hud/screen/singlemulticardendofracebottombg"; }
    virtual const char* vf22() { return "hud/screen/hud_palette8bit"; }
    virtual void vf25(int arg);
    virtual void vf26(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b);
    virtual void vf27(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b);
};

#include <nitro/codereset.h>

// Whether a later entry of the table `mode` (of the progression tables, src/unk_020bc444.cpp) than i is still open
// for `kind` (5 and 6 have none); i is left at it.
static inline BOOL Unk_020bdbf0_nextIn(Unk_020ffd2c* t, s32 mode, s32 kind, u32& i) {
    if (kind != 5 && kind != 6) {
        for (i++; i < 3; i++) {
            if (!func_020bd234(t, mode, kind, i, 0)) {
                return TRUE;
            }
        }
        return FALSE;
    }
    return FALSE;
}

static inline BOOL Unk_020bdbf0_nextRace(Unk_020ffd2c* t, Unk_020ffc58* s, s32 kind, u32& i) {
    if (kind != 6) {
        for (i++; i < 5; i++) {
            if (!func_020bd234(t, 1, kind, i, s->unk_20)) {
                return TRUE;
            }
        }
        return FALSE;
    }
    return FALSE;
}

static inline const char* Unk_020bdbf0_text(const char* name) {
    Unk_020ffbe0* t = data_020ffbe0;
    return func_0208a4a4(t, func_0208a4c8(t, name));
}

// The next player of a hot seat game (data_020f3618's unk_914, unk_928).
static inline void Unk_020bdbf0_nextPlayer(Unk_020f3618* g) {
    s32 n = g->unk_928 + 1;
    if (n >= 5) {
        n = 0;
    }
    if (data_020ffc58->unk_28 == 6) {
        data_020f35d0->unk_2C[1] = 1;
    }
    g->unk_928 = n;
    data_020ffc58->unk_2C = g->unk_914[n];
    g->func_0204037c();
}

static inline void Unk_020bdbf0_wait(Unk_020bb914* self, Unk_020f3618* g) {
    if (g->unk_B8 != 0) {
        data_020f35d0->unk_2C[1] = 1;
        self->vf7(61, 2, 1, 0, 1);
    } else {
        s32 a = 39;
        if (data_020ffc58->unk_28 == 6) {
            a = 62;
            data_020f35d0->unk_2C[1] = 1;
        }
        self->vf7(a, 2, 1, 1, 1);
    }
}

static inline void Unk_020bdbf0_end(Unk_020bb914* self) {
    if (!data_020ffc5c->func_02095484()) {
        data_020f35d0->unk_2C[1] = 1;
        Unk_020f3618* g = data_020f3618;
        g->unk_B3 = 0;
        g->unk_B8 = 0;
        g->unk_B7 = 0;
        self->vf7(60, 2, 1, 2, 1);
    }
}

// ---- the base ----

// REVISIT: no auto-inlining here: the ROM calls the base's helpers even where they have one caller (0x020c0604,
// 0x020c0914, 0x020c0b24, ...), as in src/unk_0205c348.cpp; the pragma stands for whatever the original had.
#pragma auto_inline off

void Unk_020e38c0::vf3(int arg) {
    if (data_020ffca4 == 0) {
        data_020ffca4 = new Unk_020a79ac();
    }
    func_020a75d0(data_020ffca4);
    func_ov002_0211ab18(data_ov002_0212e5c0, 1, 0, 1);
    Unk_020bb914::vf3(arg);
    unk_B5 = 0;
}

void Unk_020e38c0::vf5(int arg) {
    unk_BC.func_0210eb34(0);
    unk_BC.func_0210ec5c();
    unk_110.func_0210eb34(0);
    unk_110.func_0210ec5c();
    unk_164.func_0210eb34(0);
    unk_164.func_0210ec5c();
    if (unk_B5 != 0) {
        unk_B4 = 0;
    } else {
        unk_B4 = 1;
    }
    if (arg != 82) {
        if (data_ov002_0212e5bc == 0) {
            data_ov002_0212e5bc = new Unk_ov002_02119484();
        }
        func_ov002_02118028(data_ov002_0212e5bc);
    }
    func_ov002_0211ab18(data_ov002_0212e5c0, 0, 1, 1);
    Unk_020bb914::vf5(arg);
}

void Unk_020e38c0::vf25(int arg) {
    data_ov002_0212e598->unk_0058->vf4(arg);
    Unk_020bb914::vf25(arg);
}
void Unk_020e38c0::vf26(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b) {
    Unk_020bb914::vf26(a, b);
    BOOL single = data_020ffc58->unk_10 == 6;
    Unk_Ptr<Unk_02090a08> to = single ? b : a;
    if (!single) {
        s32 w = func_0208a960(func_020910a4(data_020ffc08, 3).ptr, Unk_020bdbf0_text("RaceResultsTitle"));
        to.ptr->func_0209073c(func_02091010(data_020ffc08, "RaceResultsTitle", 0xf7000, 0x28000, w < 0xf8000 ? 3 : 2, 2,
                                            0, 0xfc000));
    }
    func_020c0ec4(to);
    func_020c0020();
}

void Unk_020e38c0::func_020c0ec4(Unk_Ptr<Unk_02090a08> a) {
    Unk_020ffc58* s = data_020ffc58;
    Unk_020ffc08* m = data_020ffc08;
    if (unk_B4) {
        unk_1C0 = func_020c0260();
        unk_1BC = ((Unk_020b86ec*)data_ov002_0212e5c0->unk_264)->func_020b7f80();
        unk_1B8 = data_ov002_0212e5c0->unk_150;
    }
    s32 medal = func_020c089c();
    Unk_020ffc58* s2 = data_020ffc58;
    u32 points = func_020bd368(data_020ffd2c, s2->unk_10, s2->unk_28, s2->unk_2C, s2->unk_20, medal,
                               data_027e0bb4->unk_00.size());
    if (s2->unk_10 != 2) {
        if (medal == 1) {
            points >>= 2;
        } else if (medal == 2) {
            points >>= 1;
        } else if (medal == 0) {
            points = 0;
        }
    }
    fx32 x = 0;
    func_020c09fc(a, points, &x);
    func_020c0a94(a, medal, &x);
    if (unk_B4) {
        func_020c0914(medal);
        if (points != 0 && unk_04 != 50) {
            Unk_020cc8b0* rec = (Unk_020cc8b0*)data_020f361c->unk_04[data_020f361c->unk_02 * 3 + 2].unk_00;
            rec->func_020cc200(points, data_020ffc58->unk_10);
        }
        func_020c011c();
    }
    u32 bits = func_020c0260();
    if (bits != unk_1C0) {
        func_020c02f0(a, unk_1C0, bits);
    } else if (medal == 4) {
        a.ptr->func_0209073c(func_02091010(data_020ffc08, "AuthorMedalAwarded", 0xf7000, 0x50000, 0, 2, 0, 0xfc000));
    }
    s32 mode = s->unk_10;
    switch (mode) {
    case 1:
    case 3:
    case 7: {
        Unk_Vec2 pos(data_020ffd40.x + x, data_020ffd40.y);
        Unk_Vec2 at(x + 0x64000, 0x40000);
        a.ptr->func_0209073c(func_02090e0c(m, 139, pos));
        unk_BC.func_0210ed60(at, mode == 7 ? 1 : 0, 17, 0, 0, 1);
        unk_BC.func_0210e8e0(unk_1B8);
        unk_BC.func_0210eb34(1);
        break;
    }
    case 8: {
        char buf[4];
        func_0208a344(buf, sizeof(buf), "%d", unk_1BC);
        a.ptr->func_0209073c(func_02090fa4(m, buf, x + 0xa0000, 0x40000, 1, 2, 0, 0xfc000));
        break;
    }
    case 6:
        func_020c0b24(a);
        break;
    }
}

void Unk_020e38c0::func_020c0b24(Unk_Ptr<Unk_02090a08> a) {
    Unk_Vec2 text = data_020ffd38;
    Unk_Vec2 icon = data_020ffd30;
    Unk_02093828* r = &data_ov002_0212e598->unk_0004;
    Unk_020ffc08* m = data_020ffc08;
    if (r->unk_01 == 1) {
        text.x += 0x28000;
        icon.x += 0x28000;
        char buf[10];
        func_0208a344(buf, sizeof(buf), "%u", r->unk_50);
        a.ptr->func_0209073c(func_02090fa4(m, buf, text.x, text.y, 1, 0, 0, 0xfc000));
        a.ptr->func_0209073c(func_02090e0c(m, 135, icon));
        text.y += 0x14000;
        icon.y += 0x14000;
        func_0208a344(buf, sizeof(buf), "%u", r->unk_51);
        a.ptr->func_0209073c(func_02090fa4(m, buf, text.x, text.y, 1, 0, 0, 0xfc000));
        a.ptr->func_0209073c(func_02090e0c(m, 134, icon));
        text.y += 0x14000;
        icon.y += 0x14000;
        func_0208a344(buf, sizeof(buf), "%u", r->unk_52);
        a.ptr->func_0209073c(func_02090fa4(m, buf, text.x, text.y, 1, 0, 0, 0xfc000));
        a.ptr->func_0209073c(func_02090e0c(m, 133, icon));
    } else {
        unk_BC.func_0210ed60(text, 0, 17, 0, 0, 1);
        unk_BC.func_0210e8e0(r->unk_44);
        unk_BC.func_0210eb34(1);
        a.ptr->func_0209073c(func_02090e0c(m, 135, icon));
        text.y += 0x14000;
        icon.y += 0x14000;
        unk_110.func_0210ed60(text, 0, 17, 0, 0, 1);
        unk_110.func_0210e8e0(r->unk_48);
        unk_110.func_0210eb34(1);
        a.ptr->func_0209073c(func_02090e0c(m, 134, icon));
        text.y += 0x14000;
        icon.y += 0x14000;
        unk_164.func_0210ed60(text, 0, 17, 0, 0, 1);
        unk_164.func_0210e8e0(r->unk_4C);
        unk_164.func_0210eb34(1);
        a.ptr->func_0209073c(func_02090e0c(m, 133, icon));
    }
}

void Unk_020e38c0::func_020c0a94(Unk_Ptr<Unk_02090a08> a, u32 medal, fx32* x) {
    if (medal == 0) {
        *x += 0x28000;
        return;
    }
    u32 kind;
    if (medal == 1) {
        kind = 142;
    } else if (medal == 2) {
        kind = 143;
    } else if (medal == 3) {
        kind = 144;
    } else if (medal == 4) {
        kind = 146;
    }
    Unk_Vec2 pos(data_020ffd48.x + *x, data_020ffd48.y);
    a.ptr->func_0209073c(func_02090e0c(data_020ffc08, kind, pos));
}

void Unk_020e38c0::func_020c09fc(Unk_Ptr<Unk_02090a08> a, u32 n, fx32* x) {
    if (n == 0) {
        *x += 0x28000;
        return;
    }
    char buf[7];
    func_0208a344(buf, sizeof(buf), "%uc", n);
    a.ptr->func_0209073c(func_02090fa4(data_020ffc08, buf, *x + 0xf7000, 0x40000, 1, 2, 0, 0xfc000));
}

void Unk_020e38c0::func_020c0914(u32 medal) {
    if (medal == 0 || medal > 4 || unk_04 == 50) {
        return;
    }
    Unk_020cc8b0* rec = (Unk_020cc8b0*)data_020f361c->unk_04[data_020f361c->unk_02 * 3 + 2].unk_00;
    Unk_020ffc58* s = data_020ffc58;
    if (s->unk_28 == 6) {
        return;
    }
    u8 bits = rec->func_020cbfa8(s->unk_10, s->unk_20, s->unk_28, s->unk_2C);
    if (bits & 1) {
        return;
    }
    if (medal == 4) {
        rec->func_020cc070(3, s->unk_10, s->unk_20, s->unk_28, s->unk_2C);
    }
    if (bits & 2) {
        return;
    }
    if (medal >= 3) {
        rec->func_020cc070(0, s->unk_10, s->unk_20, s->unk_28, s->unk_2C);
    }
    if (bits & 4) {
        return;
    }
    if (medal >= 2) {
        rec->func_020cc070(1, s->unk_10, s->unk_20, s->unk_28, s->unk_2C);
    }
    if (bits & 8) {
        return;
    }
    if (medal >= 1) {
        rec->func_020cc070(2, s->unk_10, s->unk_20, s->unk_28, s->unk_2C);
    }
}

s32 Unk_020e38c0::func_020c089c() {
    switch (data_020ffc58->unk_10) {
    case 6:
        return 0;
    case 7:
        return func_020c0604();
    case 1:
        return func_020c06c4();
    case 3:
        return func_020c06c4();
    case 2:
        return func_020c04d0(data_027e0bb4->unk_34);
    case 8:
        return func_020c0664();
    case 4:
    case 5:
        return 0;
    default:
        return func_020c06c4();
    }
}

// REVISIT: a stand-in copy of Unk_02093828 (the record, src/unk_02042600.h) for the medal function. The ROM
// copies the record member by member into the stack and drops only the copies of bytes 0..3: the compiler drops
// the scalar members before the first aggregate one, so unk_04 is wrapped in a one-member struct here; the
// declared (never defined) constructor keeps the copy member by member instead of a block copy.
struct Unk_020c06c4_Word { s32 v; };
struct Unk_020c06c4_Rec {
    u8 unk_00, unk_01, unk_02, unk_03;
    Unk_020c06c4_Word unk_04;
    s32 unk_08;
    s32 unk_0C;
    s32 unk_10;
    char unk_14[12];
    char unk_20[12];
    u32 unk_2C;
    u32 unk_30;
    u32 unk_34;
    u32 unk_38;
    u32 unk_3C;
    u32 unk_40;
    s32 unk_44;
    s32 unk_48;
    s32 unk_4C;
    u8 unk_50;
    u8 unk_51;
    u8 unk_52;
    Unk_020c06c4_Rec();
};
s32 Unk_020e38c0::func_020c06c4() {
    s32 author;
    s32 gold;
    s32 silver;
    s32 bronze;
    Unk_027e0bb4* pl = data_027e0bb4;
    bronze = (s32)0xf423f001;
    if (data_020ffc58->unk_28 == 6) {
        Unk_020c06c4_Rec r = *(const Unk_020c06c4_Rec*)&data_ov002_0212e598->unk_0004;
        author = r.unk_10;
        gold = r.unk_44;
        silver = r.unk_48;
        bronze = r.unk_4C;
    } else {
        Unk_020c06c4_Rec r = *(const Unk_020c06c4_Rec*)&data_ov002_0212e598->unk_0004;
        author = r.unk_10;
        if (pl->unk_28 > 2 && func_ov002_02120068(pl, 2)->unk_D4 != 0) {
            gold = func_ov002_02120068(pl, 2)->unk_D4->unk_B0;
        }
        if (pl->unk_28 > 1 && func_ov002_02120068(pl, 1)->unk_D4 != 0) {
            silver = func_ov002_02120068(pl, 1)->unk_D4->unk_B0;
        }
        s32 k = 0;  // REVISIT: a constant 0 compares as `!= 0`; the ROM keeps `> 0` (bls)
        if (pl->unk_28 > k && func_ov002_02120068(pl, k)->unk_D4 != 0) {
            bronze = func_ov002_02120068(pl, k)->unk_D4->unk_B0;
        }
    }
    s32 t = unk_1B8;
    if (t < author) {
        return 4;
    }
    if (t < gold) {
        return 3;
    }
    if (t < silver) {
        return 2;
    }
    if (t < bronze) {
        return 1;
    }
    return 0;
}

s32 Unk_020e38c0::func_020c0664() {
    Unk_020ffc58* s = data_020ffc58;
    u32 gold, silver, bronze;
    func_020bd480(data_020ffd2c, &gold, &silver, &bronze, s->unk_10, s->unk_28, s->unk_2C);
    if (unk_1BC <= gold) {
        return 3;
    }
    if (unk_1BC <= silver) {
        return 2;
    }
    if (unk_1BC <= bronze) {
        return 1;
    }
    return 0;
}

s32 Unk_020e38c0::func_020c0604() {
    Unk_020ffc58* s = data_020ffc58;
    s32 gold, silver, bronze;
    func_020bd440(data_020ffd2c, &gold, &silver, &bronze, s->unk_10, s->unk_28, s->unk_2C);
    if (unk_1B8 < gold) {
        return 3;
    }
    if (unk_1B8 < silver) {
        return 2;
    }
    if (unk_1B8 < bronze) {
        return 1;
    }
    return 0;
}

s32 Unk_020e38c0::func_020c04d0(s32 player) {
    s32 n = data_027e0bb4->unk_00.size();
    std::vector<Unk_020bdbf0_Rank> v(n);
    for (s32 i = 0; i < n; i++) {
        v[i].unk_08 = i;
        v[i].unk_0C = Unk_020bdbf0_hud(data_ov002_0212e5c0)->func_020c63a8(i);
        if (v[i].unk_0C == 0) {
            v[i].unk_0C = 0x7fffffff;
        }
    }
    std::sort(v.begin(), v.end());
    for (s32 i = 0; i < n; i++) {
        v[i].unk_04 = 3 - i;
        if (v[i].unk_04 < 0 || v[i].unk_0C >= data_020f3618->func_02040064()) {
            v[i].unk_04 = 0;
        }
    }
    for (s32 i = 0; i < n; i++) {
        for (s32 j = 1; j < n; j++) {
            if (i != j && v[j].unk_0C == v[i].unk_0C) {
                v[j].unk_04 = v[i].unk_04;
            }
        }
    }
    for (s32 i = 0; i < n; i++) {
        if (v[i].unk_08 == player) {
            return v[i].unk_04;
        }
    }
    return 0;
}

void Unk_020e38c0::func_020c02f0(Unk_Ptr<Unk_02090a08> a, s32 before, s32 after) {
    Unk_020ffc58* s = data_020ffc58;
    s32 kind = s->unk_10;
    if (kind == 3) {
        kind = 1;
    }
    s32 level = 7;
    s32 bit = 0;
    BOOL found = FALSE;
    BOOL found2 = FALSE;
    if (s->unk_10 == 1 || s->unk_10 == 3) {
        if ((before & 1) != (after & 1)) {
            kind = 8;
            level = 0;
            found = TRUE;
        }
        bit++;
    }
    if (!found) {
        for (s32 i = 0; i < 6; i++) {
            for (s32 j = 0; j < 3; j++) {
                if (((before >> bit) & 1) != ((after >> bit) & 1)) {
                    level = i;
                    found2 = TRUE;
                    break;
                }
                if (found2) {
                    break;
                }
                bit++;
            }
            if (found2) {
                break;
            }
        }
    }
    const char* levelName;
    switch (level) {
    case 0:
        levelName = "DifficultyPractice";
        break;
    case 1:
        levelName = "DifficultyEasy";
        break;
    case 2:
        levelName = "DifficultyMedium";
        break;
    case 3:
        levelName = "DifficultyHard";
        break;
    case 4:
        levelName = "DifficultyExtreme";
        break;
    case 5:
        levelName = "DifficultyInsane";
        break;
    }
    const char* kindName;
    switch (kind) {
    case 7:
        kindName = "PuzzleMode";
        break;
    case 8:
        kindName = "PlatformMode";
        break;
    case 1:
    case 3:
        kindName = "UnlockRaces";
        break;
    }
    char buf[100];
    func_0208a344(buf, sizeof(buf), Unk_020bdbf0_text("UnlockChallenges"), Unk_020bdbf0_text(levelName),
                  Unk_020bdbf0_text(kindName));
    a.ptr->func_0209073c(func_02090fa4(data_020ffc08, buf, 0xf7000, 0x50000, 0, 2, 0, 0xfc000));
}

u32 Unk_020e38c0::func_020c0260() {
    Unk_020ffc58* s = data_020ffc58;
    s32 n;
    Unk_020ffd2c* t = data_020ffd2c;
    u32 bits = 0;
    s32 bit = 0;
    s32 mode = s->unk_10;
    if (mode == 4 || mode == 5 || mode == 2) {
        return 0;
    }
    n = 4;
    if (mode == 1 || mode == 3) {
        n = 5;
        bits |= func_020bce00(t);
        bit++;
    }
    for (s32 i = 0; i <= n; i++) {
        for (s32 j = 0; j < 3; j++) {
            bits |= (func_020bd234(t, s->unk_10, i, 0, j) ? 0 : 1) << bit;
            bit++;
        }
    }
    return bits;
}

void Unk_020e38c0::func_020c011c() {
    Unk_020ffc58* s = data_020ffc58;
    Unk_020cc8b0* rec = (Unk_020cc8b0*)data_020f361c->unk_04[data_020f361c->unk_02 * 3 + 2].unk_00;
    s32 mode = s->unk_10;
    if (mode == 8) {
        s32 v = ((Unk_020b86ec*)data_ov002_0212e5c0->unk_264)->func_020b7f80();
        rec->func_020cbc9c(mode);
        rec->func_020cbd98(mode, data_ov002_0212e5c0->unk_150);
        if (rec->func_020cbe6c(mode, s->unk_28, (u8)s->unk_2C, v)) {
            unk_1A = 1;
        }
    } else {
        s32 time = data_ov002_0212e5c0->unk_150;
        BOOL best = FALSE;
        if (mode == 3 || mode == 1) {
            rec->func_020cbc9c(mode);
            rec->func_020cbd98(mode, time);
            best = rec->func_020cbf18(s->unk_20, s->unk_28, (u8)s->unk_2C, time);
        } else if (mode == 7) {
            rec->func_020cbc9c(mode);
            rec->func_020cbd98(mode, time);
            best = rec->func_020cbdf4(s->unk_28, (u8)s->unk_2C, time);
        } else if (mode == 6) {
            Unk_ov002_0212e598* r = data_ov002_0212e598;
            Unk_02093828* e = &r->unk_0004;
            if (e->unk_01 == 0) {
                if (s->unk_18 == 0 || s->unk_18 > time) {
                    r->unk_0004.func_02093648(time);
                    data_020ffc58->unk_18 = time;
                    best = TRUE;
                }
            } else {
                u8 v = ((Unk_020b86ec*)data_ov002_0212e5c0->unk_264)->func_020b7f80();
                if (e->unk_02 == 255 || e->unk_02 > v) {
                    e->func_020935fc(v);
                }
            }
        }
        if (best) {
            unk_1A = 1;
        }
    }
}

void Unk_020e38c0::func_020c0020() {
    unk_B8 = -1;
    if (data_020dd334 != 0) {
        s32 m = data_020ffc58->unk_10;
        if (m == 1 || m == 3 || m == 8) {
            switch (m) {
            case 1:
            case 3:
                unk_B8 = 3;
                break;
            case 8:
                unk_B8 = 0;
                break;
            }
            data_020ffc60->func_0209d690(1, 0);
            Unk_027e0bb4* pl = data_027e0bb4;
            Unk_ov002_0212e598* r = data_ov002_0212e598;
            Unk_027e0bac* x = data_027e0bac;
            func_ov002_02120074(pl)->vf4(0);
            func_ov002_02120068(pl, unk_B8)->vf8();
            func_ov002_02120068(pl, unk_B8)->vf4(1);
            func_ov002_02115bec(r, unk_B8 + 1);
            r->unk_24A4 = 1;
            func_ov002_02115bac(r);
            func_ov002_021201e0(pl);
            func_ov002_0211dc34(x, 1)->vf6();
            func_ov002_0211dc34(x, 2)->vf6();
            x->unk_2C = 0;
            x->unk_28 = 0;
        }
    }
}

void Unk_020e38c0::func_020bff34(Unk_Ptr<Unk_02090a08> a, BOOL draw, const char* name) {
    Unk_020ffc08* m = data_020ffc08;
    if (draw) {
        a.ptr->func_0209073c(func_02091010(m, "HotSeatDraw", 0xf7000, 0x50000, 0, 2, 0, 0xfc000));
    } else {
        char buf[100];
        func_0208a344(buf, sizeof(buf), Unk_020bdbf0_text("HotSeatWinner"), name);
        a.ptr->func_0209073c(func_02090fa4(m, buf, 0xf7000, 0x50000, 0, 2, 0, 0xfc000));
    }
}


// ---- Unk_020bfee4 ----

Unk_020bfee4::Unk_020bfee4() : Unk_020e38c0(0x2b) {}
void Unk_020bfee4::vf15(Unk_020bb914_Items* items, Unk_020bb914_15* p) {
    func_ov002_02115c18(data_ov002_0212e598);
    Unk_020ffc58* s = data_020ffc58;
    s32 kind = s->unk_28;
    u32 i = s->unk_2C;
    s32 next = Unk_020bdbf0_nextRace(data_020ffd2c, s, kind, i) ? 87 : 152;
    s32 change = kind == 6 ? 104 : 100;
    s32 retry = kind == 6 ? 87 : 88;
    func_020b9448(items, &Unk_020bb9d0("RetryButton", retry, 2, 0));
    func_020b9448(items, &Unk_020bb9d0("NextRaceButton", next, 2, 1));
    func_020b9448(items, &Unk_020bb9d0("ChangeTrackButton", change, 2, 1));
    func_020b9448(items, &Unk_020bb9d0("ViewReplayButton", 87, 0, 0));
    func_020b9448(items, &Unk_020bb9d0("MainMenuButton", 5, 2, 1));
    p->unk_10 = 5;
    p->unk_18 = FX32_CONST(20);
    p->unk_1C = FX32_CONST(29);
}

void Unk_020bfee4::vf5(int arg) {
    Unk_027e0bb4* pl = data_027e0bb4;
    Unk_ov002_0212e598* r = data_ov002_0212e598;
    func_ov002_02115c18(r);
    if (unk_B8 < pl->unk_28) {
        func_ov002_02120068(pl, unk_B8)->vf4(0);
    }
    func_ov002_02120074(pl)->vf4(1);
    r->unk_24A4 = 0;
    func_ov002_02115bec(r, 0);
    switch (unk_10) {
    case 0:
        {
            Unk_020ffc60* m = data_020ffc60;
            m->unk_14 = (Unk_0209f3d8*)0;
        }
        data_020ffc60->func_0209d5dc();
        func_ov002_02115bac(r);
        func_ov002_021144d8(r, 1);
        break;
    case 1: {
        // REVISIT: declared first for the ROM's registers.
        u32 i;
        s32 kind;
        Unk_020ffc58* s = data_020ffc58;
        kind = s->unk_28;
        i = s->unk_2C;
        if (Unk_020bdbf0_nextRace(data_020ffd2c, s, kind, i)) {
            func_020942c0(s, 1, i, kind, s->unk_20, 3);
            data_020ffc60->func_0209d690(0, 0);
        }
        break;
    }
    case 3:
        unk_B8 = 3;
        pl->unk_00[0]->vf4(0);
        func_ov002_02120068(pl, unk_B8)->vf8();
        func_ov002_02120068(pl, unk_B8)->vf4(1);
        func_ov002_02120074(pl)->vf4(0);
        r->unk_24A4 = 2;
        func_ov002_02115bec(r, unk_B8 + 1);
        func_ov002_02115bac(r);
        unk_B5 = 1;
        break;
    case 5:
        if (data_020dd334 != 0) {
            Unk_Ptr<Unk_0209f3d8> q = data_020ffc60->unk_14;
            if (q.ptr != 0) {
                func_0209e46c(q.ptr);
            }
        }
        break;
    default:
        if (data_020dd334 != 0) {
            data_020ffc60->func_0209d5dc();
        }
        break;
    }
    Unk_020e38c0::vf5(arg);
}

// ---- Unk_020bfb78 ----

Unk_020bfb78::Unk_020bfb78() : Unk_020e38c0(0x2c) {
    unk_18 = 1;
}
void Unk_020bfb78::vf15(Unk_020bb914_Items* items, Unk_020bb914_15* p) {
    func_ov002_02115c18(data_ov002_0212e598);
    data_020ffc60->func_0209d690(1, 0);
    Unk_020ffc58* s = data_020ffc58;
    s32 kind = s->unk_28;
    u32 i = s->unk_2C;
    s32 next = Unk_020bdbf0_nextIn(data_020ffd2c, 7, kind, i) ? 86 : 152;
    func_020b9448(items, &Unk_020bb9d0("NextPuzzleButton", next, 2, 1));
    func_020b9448(items, &Unk_020bb9d0("ModifyPuzzleButton", 86, 2, 0));
    func_020b9448(items, &Unk_020bb9d0("ChangeTrackButton", 101, 2, 1));
    func_020b9448(items, &Unk_020bb9d0("ViewReplayButton", 86, 2, 0));
    func_020b9448(items, &Unk_020bb9d0("MainMenuButton", 5, 2, 1));
    p->unk_10 = 5;
    p->unk_18 = FX32_CONST(20);
    p->unk_1C = FX32_CONST(29);
}

void Unk_020bfb78::vf5(int arg) {
    data_ov002_0212e598->unk_24A4 = 0;
    Unk_027e0bb4* pl = data_027e0bb4;
    Unk_ov002_0212e598* r = data_ov002_0212e598;
    if (unk_B8 < pl->unk_28) {
        func_ov002_02120068(pl, unk_B8)->vf4(0);
    }
    switch (unk_10) {
    case 0: {
        ((Unk_020bdbf0_56*)data_020f3634->func_020429f4(0x56))->unk_E6 = 1;
        Unk_020ffc58* s = data_020ffc58;
        s32 kind = s->unk_28;
        u32 i = s->unk_2C;
        if (Unk_020bdbf0_nextIn(data_020ffd2c, 7, kind, i)) {
            func_020942c0(s, 7, i, kind, 3, 3);
        }
        data_020ffc60->func_0209d690(0, 0);
        func_ov002_02115bec(r, 0);
        {
            Unk_020ffc60* m = data_020ffc60;
            m->unk_14 = (Unk_0209f3d8*)0;
        }
        data_020ffc60->func_0209d5dc();
        break;
    }
    case 1:
        {
            Unk_020ffc60* m = data_020ffc60;
            m->unk_14 = (Unk_0209f3d8*)0;
        }
        if (unk_B8 < pl->unk_28) {
            func_ov002_02120068(pl, unk_B8)->vf4(0);
        }
        func_ov002_02120074(pl)->vf4(1);
        func_ov002_02120068(pl, 0)->vf8();
        func_ov002_02115bec(r, 0);
        break;
    case 3: {
        Unk_ov002_0212e598* r2 = data_ov002_0212e598;
        unk_B8 = 0;
        pl->unk_00[0]->vf4(0);
        func_ov002_02120068(pl, unk_B8)->vf8();
        func_ov002_02120068(pl, unk_B8)->vf4(1);
        func_ov002_02120074(pl)->vf4(0);
        r2->unk_24A4 = 2;
        func_ov002_02115bec(r2, unk_B8 + 1);
        func_ov002_02115bac(r2);
        unk_B5 = 1;
        break;
    }
    }
    Unk_020e38c0::vf5(arg);
}

// ---- Unk_020bf804 ----

Unk_020bf804::Unk_020bf804() : Unk_020e38c0(0x2d) {
    unk_1B = 1;
}
void Unk_020bf804::vf15(Unk_020bb914_Items* items, Unk_020bb914_15* p) {
    func_ov002_02115c18(data_ov002_0212e598);
    p->unk_08 = 0;
}

void Unk_020bf804::vf11() {
    vf7(0x56, 2, 0, 0, 1);
}

// ---- Unk_020bf780 ----

Unk_020bf780::Unk_020bf780() : Unk_020e38c0(0x2e) {}
void Unk_020bf780::vf15(Unk_020bb914_Items* items, Unk_020bb914_15* p) {
    func_ov002_02115c18(data_ov002_0212e598);
    Unk_020ffc58* s = data_020ffc58;
    s32 kind = s->unk_28;
    u32 i = s->unk_2C;
    s32 next = Unk_020bdbf0_nextIn(data_020ffd2c, 8, kind, i) ? 90 : 152;
    s32 change = kind == 6 ? 104 : 102;
    func_020b9448(items, &Unk_020bb9d0("RetryButton", 90, 2, 0));
    func_020b9448(items, &Unk_020bb9d0("NextPlatformButton", next, 2, 1));
    func_020b9448(items, &Unk_020bb9d0("ChangeTrackButton", change, 2, 1));
    func_020b9448(items, &Unk_020bb9d0("ViewReplayButton", 90, 0, 0));
    func_020b9448(items, &Unk_020bb9d0("MainMenuButton", 5, 2, 1));
    p->unk_10 = 5;
    p->unk_18 = FX32_CONST(20);
    p->unk_1C = FX32_CONST(29);
}

void Unk_020bf780::vf5(int arg) {
    Unk_027e0bb4* pl = data_027e0bb4;
    if (unk_B8 < pl->unk_28) {
        func_ov002_02120068(pl, unk_B8)->vf4(0);
    }
    func_ov002_02120074(pl)->vf4(1);
    Unk_ov002_0212e598* r = data_ov002_0212e598;
    r->unk_24A4 = 0;
    func_ov002_02115bec(r, 0);
    switch (unk_10) {
    case 0:
        func_ov002_02115bac(r);
        func_ov002_021144d8(r, 1);
        break;
    case 1: {
        Unk_020ffc58* s = data_020ffc58;
        s32 kind = s->unk_28;
        u32 i = s->unk_2C;
        if (Unk_020bdbf0_nextIn(data_020ffd2c, 8, kind, i)) {
            func_020942c0(s, 8, i, kind, 3, 3);
        }
        Unk_020ffc60* m = data_020ffc60;
        m->unk_14 = (Unk_0209f3d8*)0;
        data_020ffc60->func_0209d5dc();
        break;
    }
    case 3:
        unk_B8 = 0;
        func_ov002_02120074(pl)->vf4(0);
        func_ov002_02120068(pl, unk_B8)->vf8();
        func_ov002_02120068(pl, unk_B8)->vf4(1);
        r->unk_24A4 = 2;
        func_ov002_02115bec(r, unk_B8 + 1);
        func_ov002_02115bac(r);
        unk_B5 = 1;
        break;
    }
    Unk_020e38c0::vf5(arg);
}

// ---- Unk_020bf4a0 ----

Unk_020bf4a0::Unk_020bf4a0() : Unk_020e38c0(0x2f) {}
void Unk_020bf4a0::vf15(Unk_020bb914_Items* items, Unk_020bb914_15* p) {
    func_ov002_02115c18(data_ov002_0212e598);
    func_020b9448(items, &Unk_020bb9d0("RetryButton", 89, 2, 0));
    if (func_02093b8c(data_020ffc58)) {
        func_020b9448(items, &Unk_020bb9d0("NextRaceButton", 89, 2, 1));
    } else {
        func_020b9448(items, &Unk_020bb9d0("NextRaceButton", 82, 0, 0));
    }
    func_020b9448(items, &Unk_020bb9d0("ViewReplayButton", 89, 0, 0));
    func_020b9448(items, &Unk_020bb9d0("MainMenuButton", 5, 2, 1));
    p->unk_10 = 4;
    p->unk_18 = FX32_CONST(18);
    p->unk_1C = FX32_CONST(30);
}

void Unk_020bf4a0::vf5(int arg) {
    Unk_027e0bb4* pl = data_027e0bb4;
    Unk_ov002_0212e598* r = data_ov002_0212e598;
    if (arg == 82) {
        r->unk_24A4 = 1;
    } else {
        if (unk_B8 < pl->unk_28) {
            func_ov002_02120068(pl, unk_B8)->vf4(0);
        }
        func_ov002_02120074(pl)->vf4(1);
        r->unk_24A4 = 0;
        func_ov002_02115bec(r, 0);
    }
    switch (unk_10) {
    case 0:
        {
            Unk_020ffc60* m = data_020ffc60;
            m->unk_14 = (Unk_0209f3d8*)0;
        }
        data_020ffc60->func_0209d5dc();
        func_ov002_02115bac(r);
        func_ov002_021144d8(r, 1);
        break;
    case 1:
        if (data_020dd334 != 0) {
            data_020ffc60->func_0209d5dc();
        }
        break;
    case 2:
        unk_B8 = 3;
        pl->unk_00[0]->vf4(0);
        func_ov002_02120068(pl, unk_B8)->vf8();
        func_ov002_02120068(pl, unk_B8)->vf4(1);
        r->unk_24A4 = 2;
        func_ov002_02115bec(r, unk_B8 + 1);
        func_ov002_02115bac(r);
        unk_B5 = 1;
        break;
    }
    Unk_020e38c0::vf5(arg);
}

// REVISIT: a view of the hot seat race (class index 0x29, src/unk_020b2570.cpp): only the member this file calls.
struct Unk_020b39f4 {
    s32 func_020b25d8();  // the winner's index, -1 for a draw
};

// ---- Unk_020bf250 ----

Unk_020bf250::Unk_020bf250() : Unk_020e38c0(0x30) {}
void Unk_020bf250::vf26(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b) {
    Unk_020e38c0::vf26(a, b);
    Unk_02042750* o = data_020f3634->func_020429f4(0x29);
    if (o != 0) {
        s32 w = ((Unk_020b39f4*)o)->func_020b25d8();
        char buf[256];
        if (w == -1) {
            func_0208a344(buf, sizeof(buf), Unk_020bdbf0_text("HotSeatDraw"));
        } else {
            Unk_020bdbf0_Names* n = (Unk_020bdbf0_Names*)data_020f361c->unk_04[data_020f361c->unk_02 * 3].unk_00;
            func_0208a344(buf, sizeof(buf), Unk_020bdbf0_text("HotSeatWinner"), n->unk_38[w]);
        }
        BOOL big = func_0208a960(func_020910a4(data_020ffc08, 2).ptr, buf) > 0xf2000;
        Unk_Ptr<Unk_0208fd8c> t(func_02090fa4(data_020ffc08, buf, 0xf7000, 0x40000, big ? 2 : 1, 2, 0, 0xfc000));
        a.ptr->func_0209073c(func_0208f868(t.ptr));
    }
}

void Unk_020bf250::vf15(Unk_020bb914_Items* items, Unk_020bb914_15* p) {
    Unk_020f3618* g = data_020f3618;
    s32 n = g->unk_928;
    if (n == 4 || g->unk_914[++n] == -1) {
        func_020b9448(items, &Unk_020bb9d0("HotSeatNext", 152, 2, 1));
    } else {
        func_020b9448(items, &Unk_020bb9d0("HotSeatNext", 41, 2, 1));
    }
    func_020b9448(items, &Unk_020bb9d0("HotSeatRevenge", 41, 2, 1));
    func_020b9448(items, &Unk_020bb9d0("HotSeatMain", 5, 2, 1));
    p->unk_10 = 3;
    p->unk_18 = FX32_CONST(40);
    p->unk_1C = FX32_CONST(40);
}

BOOL Unk_020bf250::vf9(u32 i) {
    Unk_020f3618* g = data_020f3618;
    s32 n = g->unk_928;
    if (i == 0) {
        n++;
    }
    g->unk_928 = n;
    data_020ffc58->unk_2C = g->unk_914[n];
    g->func_0204037c();
    return TRUE;
}

// ---- Unk_020bef3c ----

Unk_020bef3c::Unk_020bef3c() : Unk_020e38c0(0x32) {}
void Unk_020bef3c::vf15(Unk_020bb914_Items* items, Unk_020bb914_15* p) {
    if (data_020ffc5c->func_02095580()) {
        Unk_020f3618* g = data_020f3618;
        s32 a = 39;
        if (data_020ffc58->unk_28 == 6) {
            a = 62;
        }
        s32 n = g->unk_928;
        s32 out = 0;
        if (n == 4 || g->unk_914[++n] == -1 || g->func_0203ff90(&out)) {
            func_020b9448(items, &Unk_020bb9d0("NextRaceButton", 152, 2, 1));
        } else if (g->unk_B8 != 0) {
            func_020b9448(items, &Unk_020bb9d0("NextRaceButton", 61, 2, 1));
        } else {
            func_020b9448(items, &Unk_020bb9d0("NextRaceButton", a, 2, 1));
        }
        func_020b9448(items, &Unk_020bb9d0("MainMenuButton", 5, 2, 1));
        p->unk_10 = 2;
        p->unk_18 = FX32_CONST(40);
        p->unk_1C = FX32_CONST(40);
    } else {
        p->unk_10 = 0;
    }
}

// The number of players (src/unk_027e0bb4.h); as an int, the loop's compare is signed.
static inline int Unk_020bdbf0_players(Unk_027e0bb4* p) {
    return p->unk_00.size();
}

static inline BOOL Unk_020bdbf0_isIdle(Unk_020f3618* g) {
    BOOL r = TRUE;
    u8 s = g->unk_8DC.unk_0F;
    if (s != 0 && s != 2) {
        r = FALSE;
    }
    return r;
}

void Unk_020bef3c::vf26(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b) {
    Unk_020e38c0::vf26(a, b);
    if (!data_020ffc5c->func_02095580()) {
        unk_1C4 = func_02091010(data_020ffc08, "NetClientResult", 0x80000, 0x5a000, 1, 1, 0, 0xfc000);
        b.ptr->func_0209073c(func_0208f868(unk_1C4.ptr));
        if (unk_24 != 0) {
            unk_24->func_0208c4d8(0);
        }
    }
    if (unk_28 != 0) {
        unk_28->func_0208c4d8(0);
    }
    Unk_020f3618* g = data_020f3618;
    if (Unk_020bdbf0_isIdle(g)) {
        s32 out = -2;
        if (g->func_0203ff90(&out)) {
            func_020bff34(a, out < 0, out >= 0 ? g->func_02041104(out)->unk_00 : "");
        }
    }
}

void Unk_020bef3c::vf27(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b) {
    unk_1C4 = (Unk_0208fd8c*)0;
}

void Unk_020bef3c::vf4(int arg) {
    Unk_020f3618* g = data_020f3618;
    g->func_02040f70(arg);
    func_01fffa74(data_ov002_0212e598, arg);
    g->func_02040f28(arg);
    Unk_020bb914::vf4(arg);
}

void Unk_020bef3c::vf25(int arg) {
    Unk_020bb914::vf25(arg);
    if (!data_020ffc5c->func_02095580()) {
        Unk_020f3618* g = data_020f3618;
        if (g->unk_14[0].unk_18 & 0x80000000) {
            Unk_020bdbf0_nextPlayer(g);
            Unk_020bdbf0_wait(this, g);
        } else if (g->unk_14[0].unk_18 & 0x40000000) {
            if (data_020f35ec->vf6()) {
                vf7(63, 2, 1, 2, 1);
            } else {
                vf7(5, 2, 1, 2, 1);
            }
        }
    }
    Unk_020bdbf0_end(this);
}

BOOL Unk_020bef3c::vf9(u32 i) {
    Unk_020f3618* g = data_020f3618;
    if (i == 1) {
        g->func_020400b4();
    } else {
        g->func_020400a8();
        Unk_020bdbf0_nextPlayer(data_020f3618);
    }
    return TRUE;
}

// ---- Unk_020be9b8 ----

Unk_020be9b8::Unk_020be9b8() : Unk_020e38c0(0x31) {}
void Unk_020be9b8::vf15(Unk_020bb914_Items* items, Unk_020bb914_15* p) {
    p->unk_10 = 0;
}
void Unk_020be9b8::vf26(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b) {
    Unk_020e38c0::vf26(a, b);
    Unk_020ffc08* m = data_020ffc08;
    s32 n = data_027e0bb4->unk_00.size();
    Unk_Vec2 pos(0xaa000, 0x3e000);
    // REVISIT: the name and points rows' y positions (x = name, y = points) as one
    // Unk_Vec2; two fx32 locals give the wrong stack slots.
    Unk_Vec2 ys(0x3c000, 0x3c000);
    fx32 step = 0x14000;
    if (n == 2) {
        pos.y += 0xe000;
        ys.y = ys.x += 0xe000;
        step = 0x20000;
    } else if (n == 3) {
        pos.y += 0x8000;
        ys.y = ys.x += 0x8000;
        step = 0x16000;
    }
    Unk_020f3618* g = data_020f3618;
    BOOL idle = Unk_020bdbf0_isIdle(g);
    if (idle) {
        pos.x -= 0x46000;
        for (s32 i = 0; i < n; i++) {
            s32 points[4] = {0, 4, 6, 10};
            s32 cur = g->unk_92C[i];
            g->unk_92C[i] = cur + points[func_020c04d0(i)];
        }
    }
    std::vector<Unk_020bdbf0_Rank> v(n);
    for (s32 i = 0; i < n; i++) {
        v[i].unk_10 = !idle;
        v[i].unk_00 = g->unk_92C[i];
        v[i].unk_08 = i;
        v[i].unk_0C = Unk_020bdbf0_hud(data_ov002_0212e5c0)->func_020c63a8(i);
        if (v[i].unk_0C == 0) {
            v[i].unk_0C = 0x7fffffff;
        }
    }
    std::sort(v.begin(), v.end());
    for (s32 k = 0; k < n; k++) {
        s32 player = v[k].unk_08;
        s32 time = Unk_020bdbf0_hud(data_ov002_0212e5c0)->func_020c63a8(player);
        unk_1E4[k].func_0210ed60(pos, 1, 0, 0, 0, 1);
        unk_1E4[k].func_0210e8e0(time);
        if (time == 0 || time >= g->func_02040064()) {
            unk_1E4[k].func_0210e918(1);
        }
        if (idle) {
            char buf[64];
            func_0208a388(buf, g->func_02041104(player)->unk_00);
            u32 len = func_0208a390(buf);
            char* p = buf + len;
            while (func_0208a960(func_020910a4(data_020ffc08, 0).ptr, buf) > 0x42000) {
                if (len == 1) {
                    break;
                }
                p--;
                len--;
                *p = 0;
            }
            unk_1D4[k] = func_02090fa4(m, buf, 0x1a000, ys.x, 0, 0, 0, 0xfc000);
            s32 points = g->unk_92C[player];
            func_0208a344(buf, sizeof(buf), Unk_020bdbf0_text("PointsResult"), points);
            unk_1C4[k] = func_02090fa4(m, buf, 0xf2000, ys.y, 0, 2, 0, 0xfc000);
            b.ptr->func_0209073c(func_0208f868(unk_1C4[k].ptr));
        } else {
            unk_1D4[k] = func_02090fa4(m, g->func_02041104(player)->unk_00, 0x1a000, ys.x, 0, 0, 0, 0xfc000);
        }
        unk_1D4[k].ptr->func_0208c494(player == func_ov002_02120074(data_027e0bb4)->unk_50 ? 4 : 0);
        b.ptr->func_0209073c(func_0208f868(unk_1D4[k].ptr));
        pos.y += step;
        ys.x += step;
        ys.y += step;
    }
    if (idle) {
        s32 out = -2;
        if (g->func_0203ff90(&out)) {
            func_020bff34(a, out < 0, out >= 0 ? g->func_02041104(out)->unk_00 : "");
        }
    }
    Unk_020cc8b0* rec = (Unk_020cc8b0*)data_020f361c->unk_04[data_020f361c->unk_02 * 3 + 2].unk_00;
    rec->func_020cbd98(data_020ffc58->unk_10, data_ov002_0212e5c0->unk_150);
    Unk_027e0bb4_Elem* me = func_ov002_02120074(data_027e0bb4);
    s32 w = v[0].unk_08;
    if (w == me->unk_50) {
        rec->func_020cb9c0();
    } else {
        rec->func_020cb9ac();
    }
    if (!data_020ffc5c->func_02095580()) {
        if (unk_24 != 0) {
            unk_24->func_0208c4d8(0);
        }
    }
    if (unk_28 != 0) {
        unk_28->func_0208c4d8(0);
    }
}
void Unk_020be9b8::vf27(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b) {
    for (int i = 0; i < 4; i++) {
        unk_1C4[i] = (Unk_0208fd8c*)0;
        unk_1D4[i] = (Unk_0208fd8c*)0;
        unk_1E4[i].func_0210ec5c();
    }
}

void Unk_020be9b8::vf4(int arg) {
    Unk_020f3618* g = data_020f3618;
    g->func_02040f70(arg);
    func_01fffa74(data_ov002_0212e598, arg);
    g->func_02040f28(arg);
    Unk_020bb914::vf4(arg);
}

void Unk_020be9b8::vf25(int arg) {
    Unk_020bb914::vf25(arg);
    if (!data_020ffc5c->func_02095580()) {
        if (data_020f3618->unk_14[0].unk_18 & 0x20000000) {
            func_020be184();
        }
    }
    Unk_020bdbf0_end(this);
}

void Unk_020be9b8::vf11() {
    data_020f3618->func_0204009c();
    func_020be184();
}

void Unk_020be9b8::func_020be184() {
    Unk_020f3618* g = data_020f3618;
    Unk_020f3618_8DC* e = &g->unk_8DC;
    if (e->unk_0F == 0) {
        s32 need = e->unk_10 * 10;
        BOOL found = FALSE;
        for (int i = 0; i < Unk_020bdbf0_players(data_027e0bb4); i++) {
            if (g->unk_92C[i] >= need) {
                found = TRUE;
            }
        }
        if (found) {
            g->func_02040044();
            vf7(50, 0, 0, 0, 1);
        } else {
            Unk_020bdbf0_wait(this, g);
        }
    } else {
        vf7(50, 0, 0, 0, 1);
    }
}
