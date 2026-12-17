// 0x020c6010..0x020c70c0 (.text), 0x020e4218..0x020e42b0 (.data): one translation unit, ARM code (the class's
// small functions, between nitro/code32.h and nitro/codereset.h) then Thumb code.
//
// Unk_020c6ffc: the texts and sprites shown over a network race (not a class 0x02042b70 creates; overlay 2 and the
// ARM code at 0x020a7a78.. use it). func_020c6694 sets it up for unk_1D4 players: their names (data_020f3618's,
// 0x02041104) in unk_1AC with an overlay 2 counter each (unk_08), a points limit ("PointsLimitText") or a time
// ("TimeRemainingText", with overlay 2's counter unk_158), "NetRaceComplete", "NetRaceWait"/"NetRaceWaitRetry",
// "NetRetired" and two digit sprites ("HUD/cell/HUD_Small", unk_1CC) that func_020c6010 sets. The functions come in
// the reverse of their order here.
// Names are placeholders except where the code shows what a thing is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "unk_0203df5c.h"
#include "unk_0203ff90.h"
#include "unk_02046e5c.h"
#include "unk_02070894.h"
#include "unk_0208a960.h"
#include "unk_0208a344.h"
#include "unk_020ffbe0.h"
#include "unk_027e0bb4.h"
#include "unk_ov002_0212e5c0.h"

// ---- what the unit uses from elsewhere (dsd's names) ----

extern "C" {
extern UiFactory* uiFactory;
extern Unk_020f3618* data_020f3618;

Unk_Ptr<Font> getFont(UiFactory* m, int i);
TextNode* makeText(UiFactory* m, const char* s, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);
TextNode* makeTextByName(UiFactory* m, const char* name, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);
// REVISIT: 0x0208f868 makes the counted pointer to the node from the text's (src/unk_0208a960.h, Unk_ptrFrom); its
// real form is not known.
Unk_Ptr<MenuNode> func_0208f868(MenuNode* p);
void func_ov002_0211a91c(RaceHud* p, int v);
}

// A counter of overlay 2's (84 bytes; its functions are overlay 2's: 0x0210f04c constructs it, 0x0210efa0 destroys
// it).
struct HudTimer {
    u8 unk_00[0x54];

    HudTimer();
    ~HudTimer();
    void setTime(s32 v);
    void setDashes(int v);
    void setShown(u8 show);
    void removeSprites();
    void createSprites(const Unk_Vec2& pos, int a, int b, u8 c, int d, u8 e);
};

// ---- the unit ----

struct Unk_020c6ffc {
    Unk_Ptr<Menu> unk_00;
    Unk_Ptr<Menu> unk_04;
    HudTimer unk_08[4];
    HudTimer unk_158;
    Unk_Ptr<TextNode> unk_1AC[4];
    Unk_Ptr<TextNode> unk_1BC;
    Unk_Ptr<TextNode> unk_1C0;
    Unk_Ptr<TextNode> unk_1C4;
    Unk_Ptr<TextNode> unk_1C8;
    Unk_0203fb84_T<Visual2dSprite> unk_1CC[2];
    s32 unk_1D4;
    s32 unk_1D8[4];
    u8 unk_1E8[0x10];
    u8 unk_1F8;
    u8 unk_1F9;
    u8 unk_1FA;
    s32 unk_1FC;
    s32 unk_200;

    Unk_020c6ffc();
    ~Unk_020c6ffc();
    void func_020c6694(s32 count, u8 points, s32 limit);
    void func_020c6468();
    void func_020c6438();
    void func_020c63b4();
    s32 func_020c63a8(int i);
    void func_020c639c(int i, s32 v);
    void func_020c6374(s32 v);
    void func_020c62fc(s32 v);
    void func_020c6260();
    void func_020c6168();
    void func_020c6140();
    void func_020c60c8(u8 v);
    void func_020c6010(fx32 v);

    void setLimit(s32 v) {
        unk_1FC = v;
        unk_158.setTime(unk_1FC);
        unk_158.setShown(unk_1F9);
    }
    void updatePoints();
};

// Defined out of the class body: its strings then open the unit's one string pool (0x020e4218), as in the ROM;
// in the body they get pools of their own. The calls inline it, and the link drops the unreferenced copy.
void Unk_020c6ffc::updatePoints() {
    const char* name = unk_1FC == 0 ? "PointsLimitText2" : "PointsLimitText";
    Unk_020ffbe0* t = data_020ffbe0;
    const char* fmt = func_0208a4a4(t, func_0208a4c8(t, name));
    char buf[128];
    func_0208a344(buf, sizeof(buf), fmt, unk_200, unk_1FC);
    unk_1BC->setText(buf);
}


// The font for a text: `font` if the text fits in it, else `smaller`.
static inline const char* Unk_020c6010_text(const char* name) {
    Unk_020ffbe0* t = data_020ffbe0;
    return func_0208a4a4(t, func_0208a4c8(t, name));
}

// REVISIT: the font set read through an inline getter: its value then takes the last spill slot (sp+44), as in the
// ROM's func_020c6694; read directly it is slotted with the declared locals.
static inline UiFactory* Unk_020c6010_fonts() { return uiFactory; }
static inline s32 Unk_020c6010_width(const Unk_Ptr<Font>& f, const char* s) {
    return getTextWidth(f.ptr, s);
}

Unk_020c6ffc::Unk_020c6ffc() {
    unk_1D4 = 0;
    unk_1F9 = 1;
    unk_1FA = 0;
    unk_1FC = 0;
    unk_200 = 0;
}

Unk_020c6ffc::~Unk_020c6ffc() {
    func_020c6468();
}

void Unk_020c6ffc::func_020c6694(s32 count, u8 points, s32 limit) {
    fx32 step;
    UiFactory* fonts;
    fonts = Unk_020c6010_fonts();
    Unk_0203fb84_T<Layer> layer = data_020f35e0->func_0203dc64(0);
    unk_00 = new Menu(layer, 0);
    unk_04 = new Menu(layer, 1);
    unk_1F9 = 1;
    unk_1D4 = count;
    Unk_Vec2 pos;
    pos.x = 0xaa000;
    pos.y = 0x64000;
    // REVISIT: the names' position as a struct: its y is then slotted after the scalar locals and temporaries
    // (sp+40), as in the ROM; as a plain fx32 it takes the slot after step.
    Unk_Vec2 namePos;
    namePos.x = 0x1a000;
    namePos.y = 0x60000;
    step = 0x14000;
    if (unk_1D4 == 2) {
        pos.y += 0xe000;
        namePos.y += 0xe000;
        step = 0x20000;
    } else if (unk_1D4 == 3) {
        pos.y += 0x8000;
        namePos.y += 0x8000;
        step = 0x16000;
    }
    for (int i = 0; i < unk_1D4; i++) {
        unk_08[i].createSprites(pos, 1, 0, 0, 0, 1);
        unk_08[i].setDashes(1);
        unk_1AC[i] = makeText(fonts, data_020f3618->func_02041104(i)->unk_00, namePos.x, namePos.y, 0, 0, 0, 0xfc000);
        unk_1AC[i]->setPaletteOffset(i == playerManagerGetLocalPlayer(playerManager)->unk_50 ? (u8)4 : (u8)0);
        unk_04->addNode(func_0208f868(unk_1AC[i].ptr));
        pos.y += step;
        namePos.y += step;
    }
    for (int i = 0; i < unk_1D4; i++) {
        unk_1D8[i] = 0;
    }
    unk_1FA = points;
    unk_1FC = limit;
    if (unk_1FA) {
        unk_1BC = makeText(fonts, "", 0xf4000, 0x42000, 0, 2, 0, 0xfc000);
        unk_04->addNode(func_0208f868(unk_1BC.ptr));
        updatePoints();
    } else {
        unk_1BC = makeTextByName(fonts, "TimeRemainingText", 0xaa000, 0x44000, 0, 2, 0, 0xfc000);
        unk_04->addNode(func_0208f868(unk_1BC.ptr));
        unk_158.createSprites(Unk_Vec2(0xae000, 0x46000), 1, 0, 0, 0, 1);
        setLimit(unk_1FC);
    }
    s32 w;
    w = Unk_020c6010_width(getFont(uiFactory, 3), Unk_020c6010_text("NetRaceComplete"));
    unk_1C8 = makeTextByName(fonts, "NetRaceComplete", 0xf7000, 0x28000, w < 0xf8000 ? 3 : 2, 2, 0, 0xfc000);
    unk_00->addNode(func_0208f868(unk_1C8.ptr));
    unk_1C8->setVisible(0);
    const char* wait = points ? "NetRaceWait" : "NetRaceWaitRetry";
    w = Unk_020c6010_width(getFont(uiFactory, 1), Unk_020c6010_text(wait));
    unk_1C4 = makeTextByName(fonts, wait, 0xf7000, 0x4e000, w < 0xf8000 ? 1 : 0, 2, 0, 0xfc000);
    unk_00->addNode(func_0208f868(unk_1C4.ptr));
    unk_1C4->setVisible(0);
    unk_1C0 = makeTextByName(fonts, "NetRetired", 0x80000, 0x60000, 1, 1, 0, 0xfc000);
    unk_04->addNode(func_0208f868(unk_1C0.ptr));
    unk_1C0->setVisible(0);
    for (int i = 0; i < 2; i++) {
        unk_1CC[i] = new (spritePool)
            Visual2dSprite(Visual2dSprite::H("HUD/cell/HUD_Small"), Visual2dSprite::H("HUD/cell/HUD_UI_palette"), 0, 50, 0);
        fx32 x = i == 0 ? 0x79000 : 0x84000;
        unk_1CC[i]->setPos(x, 0xbe000);
        unk_1CC[i]->unk_10 = 0;
        layer->func_02057ba4(unk_1CC[i].ptr);
    }
}

void Unk_020c6ffc::func_020c6468() {
    Unk_0203fb84_T<Layer> layer = data_020f35e0->func_0203dc64(0);
    unk_00 = 0;
    unk_04 = 0;
    for (int i = 0; i < 4; i++) {
        unk_08[i].removeSprites();
    }
    unk_158.removeSprites();
    for (int i = 0; i < 4; i++) {
        unk_1AC[i] = 0;
    }
    unk_1BC = 0;
    for (int i = 0; i < 2; i++) {
        if (unk_1CC[i].ptr != 0) {
            layer->func_02057a10(unk_1CC[i].ptr);
        }
        unk_1CC[i] = 0;
    }
    unk_1D4 = 0;
    unk_1FA = 0;
    unk_1FC = 0;
    unk_1C4 = 0;
    unk_1C8 = 0;
}

#include <nitro/code32.h>

void Unk_020c6ffc::func_020c6438() {
    for (int i = 0; i < unk_1D4; i++) {
        unk_1D8[i] = 0;
    }
}

void Unk_020c6ffc::func_020c63b4() {
    for (int i = 0; i < unk_1D4; i++) {
        unk_08[i].setTime(unk_1D8[i]);
        if (unk_1D8[i] != 0 && unk_1D8[i] < data_020f3618->func_02040064()) {
            unk_08[i].setDashes(0);
        }
    }
}

s32 Unk_020c6ffc::func_020c63a8(int i) {
    return unk_1D8[i];
}

void Unk_020c6ffc::func_020c639c(int i, s32 v) {
    unk_1D8[i] = v;
}

void Unk_020c6ffc::func_020c6374(s32 v) {
    setLimit(v);
}

void Unk_020c6ffc::func_020c62fc(s32 v) {
    unk_200 = v;
    updatePoints();
}

void Unk_020c6ffc::func_020c6260() {
    if (unk_1C0.ptr != 0 && unk_1C0->visible != 0) {
        return;
    }
    for (int i = 0; i < unk_1D4; i++) {
        unk_08[i].setShown(1);
        if (unk_1AC[i].ptr != 0) {
            unk_1AC[i]->setVisible(1);
        }
    }
    if (unk_1BC.ptr != 0) {
        unk_1BC->setVisible(1);
    }
    unk_1F9 = 1;
}

void Unk_020c6ffc::func_020c6168() {
    for (int i = 0; i < unk_1D4; i++) {
        unk_08[i].setShown(0);
        if (unk_1AC[i].ptr != 0) {
            unk_1AC[i]->setVisible(0);
        }
    }
    if (unk_1BC.ptr != 0) {
        unk_1BC->setVisible(0);
    }
    if (unk_1C0.ptr != 0) {
        unk_1C0->setVisible(0);
    }
    if (unk_1C4.ptr != 0) {
        unk_1C4->setVisible(0);
    }
    if (unk_1C8.ptr != 0) {
        unk_1C8->setVisible(0);
    }
    if (unk_1CC[0].ptr != 0) {
        unk_1CC[0]->unk_10 = 0;
    }
    if (unk_1CC[1].ptr != 0) {
        unk_1CC[1]->unk_10 = 0;
    }
    func_ov002_0211a91c(raceHud, 0);
    unk_158.setShown(0);
    unk_1F9 = 0;
}

void Unk_020c6ffc::func_020c6140() {
    if (unk_1C0.ptr != 0) {
        unk_1C0->setVisible(1);
    }
}

void Unk_020c6ffc::func_020c60c8(u8 v) {
    unk_1F8 = v;
    if (unk_1C4.ptr != 0) {
        unk_1C4->setVisible(v && unk_1F9);
    }
    if (unk_1C8.ptr != 0) {
        unk_1C8->setVisible(v && unk_1F9);
    }
}

void Unk_020c6ffc::func_020c6010(fx32 v) {
    s32 n = v >> FX32_SHIFT;
    if (unk_1CC[0].ptr != 0) {
        s32 tens = n / 10;
        unk_1CC[0]->setCell(tens);
        unk_1CC[0]->unk_10 = tens != 0;
    }
    if (unk_1CC[1].ptr != 0) {
        unk_1CC[1]->setCell(n % 10);
        unk_1CC[1]->unk_10 = 1;
    }
    func_ov002_0211a91c(raceHud, 1);
}

#include <nitro/codereset.h>
