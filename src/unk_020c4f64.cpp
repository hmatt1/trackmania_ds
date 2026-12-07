// 0x020c4f64..0x020c5718 (.text), 0x020e3f18..0x020e4018 (.data): one translation unit, all ARM code.
//
// Unk_020c56ec, one of the classes 0x02042b70 creates (src/unk_02042a10.cpp, its index 0x58), derived from
// Unk_020bb914 (src/unk_020bb914.h), with a slot of its own (vf28). Its vf15 adds five items ("GhostAll", "GhostGold",
// "GhostSilver", "GhostBronze", "GhostNone"), each with a time written as minutes:seconds:hundredths (func_020c4fac);
// its vf26 adds the title "SelectGhostTitle" and a text made by overlay 2. vf3 and vf5 tell the players (overlay 2's
// data_027e0bb4) which of them are on. The functions come in the reverse of their order here, after the destructor's
// copies.
// Names are placeholders except where the code shows what a thing is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "unk_020bb914.h"
#include "unk_020ffc58.h"
#include "unk_02042600.h"
#include "unk_027e0bb4.h"
#include "unk_ov002_0212e5c0.h"

#include <nitro/code32.h>

// ---- what the unit uses from elsewhere (dsd's names) ----

struct Unk_ov002_0212e598;
struct Unk_020ffcac;
extern "C" {
extern Unk_ov002_0212e598* data_ov002_0212e598;
extern Unk_020ffcac* data_020ffcac;

Unk_0208fd8c* func_02091010(Unk_020ffc08* m, const char* name, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);
// REVISIT: 0x0208f868 makes the counted pointer to the node from the text's (src/unk_0208a960.h, Unk_ptrFrom); its
// real form is not known.
Unk_Ptr<Unk_0208e034> func_0208f868(Unk_0208fd8c* p);
Unk_0208e034* func_020acabc(Unk_020ffcac* p, const char* s);
void func_020cbf78(Unk_02042710* p, s32 a, s32 b, u8 c);
void func_01fffa74(Unk_ov002_0212e598* p);

void func_ov002_0211ad24(s32* a, s32* b, s32* c);
void func_ov002_0211a9fc(char* a, u32 aSize, char* b, u32 bSize);
void func_ov002_0211b318(Unk_0212e5c0* p, u32 i);
void func_ov002_0211ab18(Unk_0212e5c0* p, int a, int b, int c);
void func_ov002_0211b66c(Unk_0212e5c0* p);
void func_ov002_0211b3b0(Unk_0212e5c0* p);
void func_ov002_0211b50c(Unk_0212e5c0* p);
void func_ov002_0211b320(Unk_0212e5c0* p);
void func_ov002_02115bac(Unk_ov002_0212e598* p);
}

// ---- the unit ----

struct Unk_020c56ec : Unk_020bb914 {
    u32 unk_B4;

    Unk_020c56ec();
    // REVISIT: inline for the order of its copies (D1, D0 at the start of the object), as in src/unk_02091efc.cpp.
    virtual ~Unk_020c56ec() {}
    virtual void vf3(int arg);
    virtual void vf4(int arg);
    virtual void vf5(int arg);
    virtual void vf15(Unk_020bb914_Items* items, Unk_020bb914_15* p);
    virtual void vf26(Unk_Ptr<Unk_020bb914_26> a, Unk_Ptr<Unk_02090a08> b);
    virtual void vf28(const char* name, s32 a, fx32 time, Unk_020bb914_Items* items);

    void func_020c4fac(fx32 time, char* buf);
};

// REVISIT: a stand-in for the string pool, as in src/unk_020c5718.cpp: the ROM's pool ends with "vector length
// error" (most likely from a std::vector<Unk_020bb9d0>::push_back copy the link dropped).
const char* func_020c4f64_standin() {
    return "vector length error";
}

Unk_020c56ec::Unk_020c56ec() : Unk_020bb914(0x58), unk_B4(0) {}

void Unk_020c56ec::vf3(int arg) {
    Unk_020bb914::vf3(arg);
    Unk_0212e5c0* p = data_ov002_0212e5c0;
    func_ov002_0211b50c(p);
    func_ov002_0211b320(p);
    func_ov002_0211ab18(data_ov002_0212e5c0, 1, 0, 1);
    Unk_027e0bb4* players;
    for (s32 i = 0; i < (s32)(players = data_027e0bb4)->unk_00.size(); i++) {
        players->unk_00[i]->vf4(i == players->unk_34 ? 1 : 0);
    }
}

void Unk_020c56ec::vf5(int arg) {
    u32 mask = 0;
    switch (unk_10) {
    case 0:
        mask = 7;
        break;
    case 1:
        mask = 4;
        break;
    case 2:
        mask = 2;
        break;
    case 3:
        mask = 1;
        break;
    case 4:
        break;
    }
    for (s32 i = 0; i < 4; i++) {
        if (i < data_027e0bb4->unk_28) {
            Unk_027e0bb4_Elem* e = func_ov002_02120068(data_027e0bb4, i);
            e->vf4((mask & (1 << i)) ? 1 : 0);
        }
    }
    func_ov002_0211b318(data_ov002_0212e5c0, unk_10);
    func_ov002_0211ab18(data_ov002_0212e5c0, 0, 0, 1);
    Unk_0212e5c0* p = data_ov002_0212e5c0;
    func_ov002_0211b66c(p);
    func_ov002_0211b3b0(p);
    func_ov002_02115bac(data_ov002_0212e598);
    unk_B4 = unk_10;
    Unk_020bb914::vf5(arg);
}

void Unk_020c56ec::vf4(int arg) {
    func_01fffa74(data_ov002_0212e598);
    Unk_020bb914::vf4(arg);
}

void Unk_020c56ec::vf26(Unk_Ptr<Unk_020bb914_26> a, Unk_Ptr<Unk_02090a08> b) {
    Unk_020bb914::vf26(a, b);
    // REVISIT: the title is held by the other counted pointer (src/unk_020065f0.h): its release does not reload it.
    Unk_0203fb84_T<Unk_0208fd8c> title = func_02091010(data_020ffc08, "SelectGhostTitle", 0xf7000, 0x28000, 2, 2, 2, 0xfc000);
    // REVISIT: the ROM calls 0x0209073c on a (src/unk_020c5718.cpp on b); the base's parameter types are guesses.
    ((Unk_02090a08*)a.ptr)->func_0209073c(func_0208f868(title.ptr));
    char text[30];
    char text2[11];
    func_ov002_0211a9fc(text, sizeof(text), text2, sizeof(text2));
    ((Unk_02090a08*)a.ptr)->func_0209073c(func_020acabc(data_020ffcac, text));
    b.ptr->func_020900a8(unk_B4);
}

// REVISIT: a stand-in for whatever zeroed the bronze time between reading the arguments and the call (the ROM stores
// the 0 there); inlined, it gives that order. The real form is not known.
inline void func_020c5174_inline(Unk_02042600* m, Unk_020ffc58* s, s32* out) {
    Unk_02042710* e = m->unk_04[m->unk_02 * 3 + 2].unk_00;
    s32 a = s->unk_20;
    s32 b = s->unk_28;
    s32 c = s->unk_2C;
    *out = 0;
    func_020cbf78(e, a, b, c);
}

void Unk_020c56ec::vf15(Unk_020bb914_Items* items, Unk_020bb914_15* p) {
    s32 gold;
    s32 silver;
    s32 bronze;
    func_020c5174_inline(data_020f361c, data_020ffc58, &bronze);
    func_ov002_0211ad24(&bronze, &silver, &gold);
    vf28("GhostAll", 145, 0, items);
    vf28("GhostGold", 144, gold, items);
    vf28("GhostSilver", 143, silver, items);
    vf28("GhostBronze", 142, bronze, items);
    vf28("GhostNone", 0, 0, items);
    p->unk_10 = 5;
    p->unk_18 = FX32_CONST(19);
    p->unk_1C = FX32_CONST(30);
}

void Unk_020c56ec::vf28(const char* name, s32 a, fx32 time, Unk_020bb914_Items* items) {
    s32 b = 87;
    if (data_020ffc58->unk_10 == 3) {
        b = 89;
    }
    char buf[12];
    Unk_020bb9d0 item(name, b, 0, 0);
    item.unk_30 = a;
    item.unk_34 = FX32_CONST(20);
    item.unk_38 = FX32_CONST(19);
    func_020c4fac(time, buf);
    func_0208a388(item.unk_19, buf);
    item.unk_28 = FX32_CONST(46);
    item.unk_2C = 0;
    if (a == 145 || a == 0) {
        item.unk_18 = 0;
    } else {
        item.unk_18 = 1;
    }
    func_020b9448(items, &item);
}

void Unk_020c56ec::func_020c4fac(fx32 time, char* buf) {
    BOOL negative = FALSE;
    if (time < 0) {
        time *= -1;
        negative = TRUE;
    }
    if (time < 0) {
        time = 0;
    } else if (time >= 0x176ffd7) {
        time = 0x176ffd7;
    }
    if (time == 0) {
        func_0208a344(buf, 12, "-- :-- :--");
        return;
    }
    s32 seconds = time >> FX32_SHIFT;
    time -= seconds << FX32_SHIFT;
    s32 minutes = seconds / 60;
    seconds -= minutes * 60;
    s32 hundredths = FX_Mul(time, FX32_CONST(100)) >> FX32_SHIFT;
    if (negative) {
        func_0208a344(buf, 10, "-%.2d:%.2d:%.2d", minutes, seconds, hundredths);
    } else {
        func_0208a344(buf, 10, "%.2d:%.2d:%.2d", minutes, seconds, hundredths);
    }
}
