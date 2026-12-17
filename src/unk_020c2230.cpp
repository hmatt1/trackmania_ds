// 0x020c2230..0x020c4640 (.text), 0x020db5bc..0x020db5d8 (.rodata), 0x020e3c48..0x020e3e18 (.data): one translation
// unit, Thumb code with ARM copies of its inline functions.
//
// Unk_020c4580, one of the classes 0x02042b70 creates (src/unk_02042a10.cpp, its index 0x6d), derived from
// MenuScreen (src/unk_020bb914.h): the editor's track settings ("Editor/cell/EditorTop"). Its vf26 makes nine choice
// nodes (Unk_0208f1e8): the challenge type ("RaceMode", "PlatformMode"), the difficulty, the number of laps (2..50)
// and two rows of three arrow nodes, one row for three times (minutes:seconds:hundredths) and one for three counts;
// vf4 moves the times by 0x19a (a tenth of a second) or the counts by one as the arrows are pressed, and vf5 writes
// them back to overlay 2's settings (data_ov002_0212e598's unk_0004). The copies of its inline functions come first
// (D1, vf23, D0), then its functions in the reverse of their order here.
// The object's last function, after C1, is Unk_Ptr<Unk_0208f1e8>'s destructor (0x020c45f8, ARM; overlay 3 uses it).
// Names are placeholders except where the code shows what a thing is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "unk_020bb914.h"
#include "unk_02042600.h"
#include <cstdio>

// ---- what the unit uses from elsewhere (dsd's names) ----

struct Unk_ov002_0212e598_Elem;
struct Unk_ov002_0212e674;
struct Unk_ov002_0212e240;
struct Unk_020ffcac;

struct Unk_ov002_0212e598 {
    u8 unk_0000[4];
    Unk_02093828 unk_0004;
    u8 unk_0058[0x24a9 - 0x58];
    bool unk_24A9;
    u8 unk_24AA[2];
    u32 unk_24AC;
};

extern "C" {
extern Unk_ov002_0212e598* data_ov002_0212e598;
extern Unk_ov002_0212e674* data_ov002_0212e674;
extern Unk_ov002_0212e240* data_ov002_0212e240;
extern Unk_020ffcac* data_020ffcac;

Unk_0208e034* func_02090e0c(Unk_020ffc08* m, u32 kind, const Unk_Vec2& pos);
Unk_Ptr<Unk_0208afe0> func_020910a4(Unk_020ffc08* m, int i);
Unk_0208fd8c* func_02090fa4(Unk_020ffc08* m, const char* s, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);
Unk_0208e034* func_020acd98(Unk_020ffcac* p, int i);
// REVISIT: 0x0208f868 makes the counted pointer to the node from the text's (src/unk_0208a960.h, Unk_ptrFrom); its
// real form is not known.
Unk_Ptr<Unk_0208e034> func_0208f868(Unk_0208fd8c* p);

Unk_ov002_0212e598_Elem* func_ov002_021253b8(Unk_ov002_0212e674* p);
BOOL func_ov002_02106bc0(Unk_ov002_0212e598_Elem* elem);
void func_ov002_02105bac(Unk_ov002_0212e240* p, int arg);  // as src/unk_020c45f8.cpp calls it
}

// ---- the unit ----

// The rows' y positions.
static const fx32 data_020db5bc[7] = {0x12000, 0x2e000, 0x4b000, 0x6a000, 0x7d000, 0x90000, 0xa0000};

struct Unk_020c4580 : MenuScreen {
    u8 unk_B4;
    Unk_Ptr<Unk_0208f1e8> unk_B8;  // the challenge type
    Unk_Ptr<Unk_0208f1e8> unk_BC;  // the difficulty
    Unk_Ptr<Unk_0208f1e8> unk_C0;  // the number of laps
    Unk_Ptr<Unk_0208f1e8> unk_C4;  // the arrows of the three times
    Unk_Ptr<Unk_0208f1e8> unk_C8;
    Unk_Ptr<Unk_0208f1e8> unk_CC;
    Unk_Ptr<Unk_0208f1e8> unk_D0;  // the arrows of the three counts
    Unk_Ptr<Unk_0208f1e8> unk_D4;
    Unk_Ptr<Unk_0208f1e8> unk_D8;
    Unk_Ptr<Unk_0208e034> unk_DC;
    Unk_Ptr<Unk_0208e034> unk_E0;
    Unk_Ptr<Unk_0208e034> unk_E4;
    Unk_Ptr<Unk_0208fd8c> unk_E8;  // the three values' texts
    Unk_Ptr<Unk_0208fd8c> unk_EC;
    Unk_Ptr<Unk_0208fd8c> unk_F0;
    s32 unk_F4;
    s32 unk_F8;  // the challenge type: 0 times, 1 counts
    fx32 unk_FC[3];
    u8 unk_108[3];
    u8 unk_10B;

    Unk_020c4580();
    virtual void update(int arg);
    virtual void leave(int arg);
    virtual BOOL onBack();
    virtual void onConfirmNoItem();
    virtual void makeItems(Unk_020bb914_Items* items, Unk_020bb914_15* p);
    virtual void makeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b);
    virtual void freeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b);

    void func_020c291c();
    void func_020c2b8c();

    // REVISIT: inline for the order of its copies (D1, vf23, D0 at the start of the object); their bodies are read
    // at the end of the class, in ARM.
    virtual ~Unk_020c4580() {}
    virtual const char* topScreenCells() { return "Editor/cell/EditorTop"; }
#include <nitro/code32.h>
};
#include <nitro/codereset.h>

// REVISIT: the settings' mode and what follows from it, as vf5 and vf26 both write them.
static inline void Unk_020c4580_setMode(u8* p) {
    u8 b = *p;
    Unk_ov002_0212e598* g = data_ov002_0212e598;
    g->unk_24AC = b;
    g->unk_24A9 = b != 1;
}

// The three values' texts; both are inlined into func_020c291c. They are defined at the end of the file, the counts'
// last: the string pool has "--" and "%d" before "--:--:--", and it is filled in the order the functions are
// compiled, the file's last first.
static void Unk_020c4580_count(u8 n, char* buf);
static void Unk_020c4580_time(fx32 time, char* buf);

Unk_020c4580::Unk_020c4580() : MenuScreen(0x6d), unk_B4(0) {}

void Unk_020c4580::leave(int arg) {
    if (unk_B4 != 0) {
        Unk_02093828* s = &data_ov002_0212e598->unk_0004;
        s->unk_0C = unk_BC->unk_A0;
        s->unk_01 = unk_B8->unk_A0;
        s->unk_44 = unk_FC[0];
        s->unk_48 = unk_FC[1];
        s->unk_4C = unk_FC[2];
        s->unk_50 = unk_108[0];
        s->unk_51 = unk_108[1];
        s->unk_52 = unk_108[2];
        if (unk_10B != 0) {
            u8 v = unk_C0->unk_A0 + 2;
            if (v != s->unk_00) {
                s->func_020935fc(0xff);
                s->func_02093648(0);
                s->unk_00 = v;
            }
        } else {
            s->unk_00 = 1;
        }
        Unk_020c4580_setMode(&s->unk_00);
    }
    MenuScreen::leave(arg);
}

void Unk_020c4580::onConfirmNoItem() {
    unk_B4 = 1;
    goTo(0x56, 2, 0, 0, 1);
}

BOOL Unk_020c4580::onBack() {
    unk_B4 = 0;
    return 1;
}

void Unk_020c4580::update(int arg) {
    func_ov002_02105bac(data_ov002_0212e240, arg);
    MenuScreen::update(arg);
    s32 id;
    // The selected node's id. The node is released right after its pointer was read: the ROM decrements through a
    // second read of the pointer and tests the count through the first (Unk_020ba574_Ptr, src/unk_0208a960.h).
    {
        Unk_Ptr<Unk_02090a08> t = func_020b9428();
        Unk_020ba574_Ptr<Unk_0208e034> n = t.ptr->func_020ba574();
        id = n.ptr != 0 ? n->unk_08 : -1;
    }
    Unk_02093828* g = &data_ov002_0212e598->unk_0004;
    if (id == 0 && unk_F8 != unk_B8->unk_A0) {
        func_020c2b8c();
        func_020c291c();
    }
    if (unk_F8 == 0 && g->unk_10 != 0) {
        s32 min = g->unk_10;
        u32 cC4 = unk_C4->unk_A0;
        if (cC4 > 1) {
            if (unk_FC[0] + 0x19a <= unk_FC[1] - 0x19a) {
                unk_FC[0] += 0x19a;
            } else {
                unk_FC[0] = unk_FC[1] - 0x19a;
            }
            func_020c291c();
        } else if (cC4 < 1) {
            if (unk_FC[0] - 0x19a >= min) {
                unk_FC[0] -= 0x19a;
            } else {
                unk_FC[0] = min;
            }
            func_020c291c();
        }
        u32 cC8 = unk_C8->unk_A0;
        if (cC8 > 1) {
            if (unk_FC[1] + 0x19a <= unk_FC[2] - 0x19a) {
                unk_FC[1] += 0x19a;
            } else {
                unk_FC[1] = unk_FC[2] - 0x19a;
            }
            func_020c291c();
        } else if (cC8 < 1) {
            if (unk_FC[1] - 0x19a >= unk_FC[0] + 0x19a) {
                unk_FC[1] -= 0x19a;
            } else {
                unk_FC[1] = unk_FC[0] + 0x19a;
            }
            func_020c291c();
        }
        u32 cCC = unk_CC->unk_A0;
        if (cCC > 1) {
            unk_FC[2] += 0x19a;
            func_020c291c();
        } else if (cCC < 1) {
            if (unk_FC[2] - 0x19a >= unk_FC[1] + 0x19a) {
                unk_FC[2] -= 0x19a;
            } else {
                unk_FC[2] = unk_FC[1] + 0x19a;
            }
            func_020c291c();
        }
    } else if (unk_F8 == 1 && g->unk_02 != 0xff) {
        u32 min = g->unk_02;
        u32 cD0 = unk_D0->unk_A0;
        if (cD0 > 1) {
            if (unk_108[0] + 1 <= unk_108[1]) {
                unk_108[0] = unk_108[0] + 1;
            }
            func_020c291c();
        } else if (cD0 < 1) {
            if (unk_108[0] - 1 >= (s32)min) {
                unk_108[0] = unk_108[0] - 1;
            }
            func_020c291c();
        }
        u32 cD4 = unk_D4->unk_A0;
        if (cD4 > 1) {
            if (unk_108[1] + 1 <= unk_108[2]) {
                unk_108[1] = unk_108[1] + 1;
            }
            func_020c291c();
        } else if (cD4 < 1) {
            if (unk_108[1] - 1 >= unk_108[0]) {
                unk_108[1] = unk_108[1] - 1;
            }
            func_020c291c();
        }
        u32 cD8 = unk_D8->unk_A0;
        if (cD8 > 1) {
            if (unk_108[2] + 1 <= 0xfe) {
                unk_108[2] = unk_108[2] + 1;
            }
            func_020c291c();
        } else if (cD8 < 1) {
            if (unk_108[2] - 1 >= unk_108[1]) {
                unk_108[2] = unk_108[2] - 1;
            }
            func_020c291c();
        }
    }
}

void Unk_020c4580::makeItems(Unk_020bb914_Items* items, Unk_020bb914_15* p) {
    p->unk_04 = 0x56;
    p->unk_0C = 2;
}

// REVISIT: the counted pointer to the node from a choice node's (ARM, as 0x020b06d8 in src/unk_020b00e8.cpp); its
// real form is not known (see func_0208f868).
#include <nitro/code32.h>
Unk_Ptr<Unk_0208e034> func_020c4198(Unk_0208f1e8* p) { return Unk_Ptr<Unk_0208e034>(p); }
#include <nitro/codereset.h>

void Unk_020c4580::makeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b) {
    MenuScreen::makeMenus(a, b);
    Unk_02093828* g = &data_ov002_0212e598->unk_0004;
    Unk_ov002_0212e598_Elem* e = func_ov002_021253b8(data_ov002_0212e674);
    unk_10B = (e != 0 && func_ov002_02106bc0(e)) ? 1 : 0;
    if (unk_10B == 0) {
        g->unk_00 = 1;
        Unk_020c4580_setMode(&g->unk_00);
    }
    unk_F4 = 0;
    unk_FC[0] = g->unk_44;
    unk_FC[1] = g->unk_48;
    unk_FC[2] = g->unk_4C;
    unk_108[0] = g->unk_50;
    unk_108[1] = g->unk_51;
    unk_108[2] = g->unk_52;
    unk_F8 = g->unk_01;

    unk_B8 = new Unk_0208f1e8(0x80000, data_020db5bc[0], 0xd2000, 0, 3, 0, 0x80000);
    unk_B8->func_0208f024("ChallengeType");
    unk_B8->func_0208ef8c("RaceMode");
    unk_B8->func_0208ef8c("PlatformMode");
    unk_B8->func_0208ea54(unk_F8);
    unk_B8->unk_52 = 0;
    b.ptr->func_0209073c(func_020c4198(unk_B8.ptr));

    unk_BC = new Unk_0208f1e8(0x80000, data_020db5bc[1], 0xd2000, 1, 5, 0, 0x80000);
    unk_BC->func_0208f024("DifficultyType");
    unk_BC->func_0208ef8c("DifficultyPractice");
    unk_BC->func_0208ef8c("DifficultyEasy");
    unk_BC->func_0208ef8c("DifficultyMedium");
    unk_BC->func_0208ef8c("DifficultyHard");
    unk_BC->func_0208ef8c("DifficultyExtreme");
    unk_BC->unk_52 = 0;
    unk_BC->func_0208ea54(g->unk_0C);
    b.ptr->func_0209073c(func_020c4198(unk_BC.ptr));

    u32 laps;
    if (g->unk_00 < 2) {
        laps = 0;
    } else {
        laps = g->unk_00 - 2;
    }
    unk_C0 = new Unk_0208f1e8(0x80000, data_020db5bc[2], 0xd2000, 2, 99, 0, 0x80000);
    unk_C0->func_0208f024("NumberOfLaps");
    unk_C0->func_0208eeec("2");
    unk_C0->func_0208eeec("3");
    unk_C0->func_0208eeec("4");
    unk_C0->func_0208eeec("5");
    unk_C0->func_0208eeec("6");
    unk_C0->func_0208eeec("7");
    unk_C0->func_0208eeec("8");
    unk_C0->func_0208eeec("9");
    unk_C0->func_0208eeec("10");
    unk_C0->func_0208eeec("11");
    unk_C0->func_0208eeec("12");
    unk_C0->func_0208eeec("13");
    unk_C0->func_0208eeec("14");
    unk_C0->func_0208eeec("15");
    unk_C0->func_0208eeec("16");
    unk_C0->func_0208eeec("17");
    unk_C0->func_0208eeec("18");
    unk_C0->func_0208eeec("19");
    unk_C0->func_0208eeec("20");
    unk_C0->func_0208eeec("21");
    unk_C0->func_0208eeec("22");
    unk_C0->func_0208eeec("23");
    unk_C0->func_0208eeec("24");
    unk_C0->func_0208eeec("25");
    unk_C0->func_0208eeec("26");
    unk_C0->func_0208eeec("27");
    unk_C0->func_0208eeec("28");
    unk_C0->func_0208eeec("29");
    unk_C0->func_0208eeec("30");
    unk_C0->func_0208eeec("31");
    unk_C0->func_0208eeec("32");
    unk_C0->func_0208eeec("33");
    unk_C0->func_0208eeec("34");
    unk_C0->func_0208eeec("35");
    unk_C0->func_0208eeec("36");
    unk_C0->func_0208eeec("37");
    unk_C0->func_0208eeec("38");
    unk_C0->func_0208eeec("39");
    unk_C0->func_0208eeec("40");
    unk_C0->func_0208eeec("41");
    unk_C0->func_0208eeec("42");
    unk_C0->func_0208eeec("43");
    unk_C0->func_0208eeec("44");
    unk_C0->func_0208eeec("45");
    unk_C0->func_0208eeec("46");
    unk_C0->func_0208eeec("47");
    unk_C0->func_0208eeec("48");
    unk_C0->func_0208eeec("49");
    unk_C0->func_0208eeec("50");
    unk_C0->func_0208ea54(laps);
    unk_C0->unk_52 = 1;
    bool locked = unk_10B == 0;
    unk_C0->func_0208e9fc(locked, locked);
    b.ptr->func_0209073c(func_020c4198(unk_C0.ptr));

    unk_D0 = new Unk_0208f1e8(0x80000, data_020db5bc[3], 0xd2000, 3, 20, 1, 0x80000);
    unk_D0->unk_52 = 1;
    unk_D0->func_0208e9fc(0, 0);
    unk_D0->func_0208c4d8(unk_F8 == 1);
    unk_D0->func_0208eeec("");
    unk_D0->func_0208eeec("");
    unk_D0->func_0208eeec("");
    unk_D0->func_0208ea54(1);
    b.ptr->func_0209073c(func_020c4198(unk_D0.ptr));

    unk_D4 = new Unk_0208f1e8(0x80000, data_020db5bc[4], 0xd2000, 4, 20, 1, 0x80000);
    unk_D4->unk_52 = 1;
    unk_D4->func_0208e9fc(0, 0);
    unk_D4->func_0208c4d8(unk_F8 == 1);
    unk_D4->func_0208eeec("");
    unk_D4->func_0208eeec("");
    unk_D4->func_0208eeec("");
    unk_D4->func_0208ea54(1);
    b.ptr->func_0209073c(func_020c4198(unk_D4.ptr));

    unk_D8 = new Unk_0208f1e8(0x80000, data_020db5bc[5], 0xd2000, 5, 20, 1, 0x80000);
    unk_D8->unk_52 = 1;
    unk_D8->func_0208e9fc(0, 0);
    unk_D8->func_0208c4d8(unk_F8 == 1);
    unk_D8->func_0208eeec("");
    unk_D8->func_0208eeec("");
    unk_D8->func_0208eeec("");
    unk_D8->func_0208ea54(1);
    b.ptr->func_0209073c(func_020c4198(unk_D8.ptr));

    unk_C4 = new Unk_0208f1e8(0x80000, data_020db5bc[3], 0xd2000, 6, 1, 1, 0x80000);
    unk_C4->unk_52 = 1;
    unk_C4->func_0208e9fc(0, 0);
    unk_C4->func_0208c4d8(unk_F8 == 0);
    unk_C4->func_0208eeec("");
    unk_C4->func_0208eeec("");
    unk_C4->func_0208eeec("");
    unk_C4->func_0208ea54(1);
    b.ptr->func_0209073c(func_020c4198(unk_C4.ptr));

    unk_C8 = new Unk_0208f1e8(0x80000, data_020db5bc[4], 0xd2000, 7, 1, 1, 0x80000);
    unk_C8->unk_52 = 1;
    unk_C8->func_0208e9fc(0, 0);
    unk_C8->func_0208c4d8(unk_F8 == 0);
    unk_C8->func_0208eeec("");
    unk_C8->func_0208eeec("");
    unk_C8->func_0208eeec("");
    unk_C8->func_0208ea54(1);
    b.ptr->func_0209073c(func_020c4198(unk_C8.ptr));

    unk_CC = new Unk_0208f1e8(0x80000, data_020db5bc[5], 0xd2000, 8, 1, 1, 0x80000);
    unk_CC->unk_52 = 1;
    unk_CC->func_0208e9fc(0, 0);
    unk_CC->func_0208c4d8(unk_F8 == 0);
    unk_CC->func_0208eeec("");
    unk_CC->func_0208eeec("");
    unk_CC->func_0208eeec("");
    unk_CC->func_0208ea54(1);
    b.ptr->func_0209073c(func_020c4198(unk_CC.ptr));

    b.ptr->func_0209073c(func_020acd98(data_020ffcac, 25));

    Unk_020ffc08* m = data_020ffc08;
    unk_DC = func_02090e0c(m, 0x87, Unk_Vec2(0x55000, data_020db5bc[3] + 0x11000));
    unk_E0 = func_02090e0c(m, 0x86, Unk_Vec2(0x55000, data_020db5bc[4] + 0x11000));
    unk_E4 = func_02090e0c(m, 0x85, Unk_Vec2(0x55000, data_020db5bc[5] + 0x11000));
    b.ptr->func_0209073c(unk_DC);
    b.ptr->func_0209073c(unk_E0);
    b.ptr->func_0209073c(unk_E4);

    Unk_Ptr<Unk_0208afe0> font = func_020910a4(m, 0);
    fx32 h = font->unk_10;
    unk_E8 = func_02090fa4(m, "", 0x80000, data_020db5bc[3] + h, 0, 1, 0, 0xfc000);
    unk_EC = func_02090fa4(m, "", 0x80000, data_020db5bc[4] + h, 0, 1, 0, 0xfc000);
    unk_F0 = func_02090fa4(m, "", 0x80000, data_020db5bc[5] + h, 0, 1, 0, 0xfc000);
    b.ptr->func_0209073c(func_0208f868(unk_E8.ptr));
    b.ptr->func_0209073c(func_0208f868(unk_EC.ptr));
    b.ptr->func_0209073c(func_0208f868(unk_F0.ptr));
    func_020c291c();
    func_020c2b8c();
}

void Unk_020c4580::freeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b) {
    unk_B8 = 0;
    unk_BC = 0;
    unk_C0 = 0;
    unk_D0 = 0;
    unk_D4 = 0;
    unk_D8 = 0;
    unk_C4 = 0;
    unk_C8 = 0;
    unk_CC = 0;
    unk_DC = 0;
    unk_E0 = 0;
    unk_E4 = 0;
    unk_E8 = 0;
    unk_EC = 0;
    unk_F0 = 0;
}

void Unk_020c4580::func_020c2b8c() {
    unk_F8 = unk_B8->unk_A0;
    switch (unk_F8) {
    case 0:
        unk_D0->func_0208c4d8(0);
        unk_D0->func_0208e9fc(1, 0);
        unk_D4->func_0208c4d8(0);
        unk_D4->func_0208e9fc(1, 0);
        unk_D8->func_0208c4d8(0);
        unk_D8->func_0208e9fc(1, 0);
        unk_C4->func_0208c4d8(1);
        unk_C4->func_0208e9e0(0);
        unk_C4->func_0208e9fc(0, 0);
        unk_C8->func_0208c4d8(1);
        unk_C8->func_0208e9fc(0, 0);
        unk_C8->func_0208e9e0(0);
        unk_CC->func_0208c4d8(1);
        unk_CC->func_0208e9fc(0, 0);
        unk_CC->func_0208e9e0(0);
        break;
    case 1:
        unk_D0->func_0208c4d8(1);
        unk_D0->func_0208e9fc(0, 0);
        unk_D0->func_0208e9e0(0);
        unk_D4->func_0208c4d8(1);
        unk_D4->func_0208e9fc(0, 0);
        unk_D4->func_0208e9e0(0);
        unk_D8->func_0208c4d8(1);
        unk_D8->func_0208e9fc(0, 0);
        unk_D8->func_0208e9e0(0);
        unk_C4->func_0208c4d8(0);
        unk_C4->func_0208e9fc(1, 0);
        unk_C8->func_0208c4d8(0);
        unk_C8->func_0208e9fc(1, 0);
        unk_CC->func_0208c4d8(0);
        unk_CC->func_0208e9fc(1, 0);
        break;
    }
}

void Unk_020c4580::func_020c291c() {
    char buf[12];
    switch (unk_F8) {
    case 0:
        Unk_020c4580_time(unk_FC[0], buf);
        unk_E8->func_0208fbfc(buf);
        Unk_020c4580_time(unk_FC[1], buf);
        unk_EC->func_0208fbfc(buf);
        Unk_020c4580_time(unk_FC[2], buf);
        unk_F0->func_0208fbfc(buf);
        unk_C4->func_0208ea54(1);
        unk_C8->func_0208ea54(1);
        unk_CC->func_0208ea54(1);
        break;
    case 1:
        Unk_020c4580_count(unk_108[0], buf);
        unk_E8->func_0208fbfc(buf);
        Unk_020c4580_count(unk_108[1], buf);
        unk_EC->func_0208fbfc(buf);
        Unk_020c4580_count(unk_108[2], buf);
        unk_F0->func_0208fbfc(buf);
        unk_D0->func_0208ea54(1);
        unk_D4->func_0208ea54(1);
        unk_D8->func_0208ea54(1);
        break;
    }
}

// minutes:seconds:hundredths, as 0x020c4fac (src/unk_020c4f64.cpp) without the sign.
static void Unk_020c4580_time(fx32 time, char* buf) {
    if (time < 0) {
        time = 0;
    } else if (time >= 0x176ffd7) {
        time = 0x176ffd7;
    }
    if (time == 0) {
        snprintf(buf, 10, "--:--:--");
    } else {
        s32 seconds = time >> FX32_SHIFT;
        fx32 frac = time - (seconds << FX32_SHIFT);
        s32 minutes = seconds / 60;
        seconds -= minutes * 60;
        snprintf(buf, 10, "%.2d:%.2d:%.2d", minutes, seconds, FX_MulInline(frac, FX32_CONST(100)) >> FX32_SHIFT);
    }
}

static void Unk_020c4580_count(u8 n, char* buf) {
    if (n == 0xff) {
        snprintf(buf, 4, "--");
    } else {
        snprintf(buf, 4, "%d", n);
    }
}
