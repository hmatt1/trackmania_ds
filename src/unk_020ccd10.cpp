// 0x020ccd10..0x020cd1b0 (.text), 0x020e48f0..0x020e4a2c (.data): one translation unit, all ARM code.
//
// Unk_020cd184, one of the classes 0x02042b70 creates (src/unk_02042a10.cpp, its index 0x75), derived from
// MenuScreen (src/unk_020bb914.h). Its vf19..vf22 return the names "Editor/Screen/PauseTopBG",
// "Editor/Screen/help_all", "hud/screen/pausebottomscreen" and "hud/screen/hud_palette8bit"; its vf26 adds a node made from
// "FileNameEntryTitle" to the first tree and the texts "CustomDataNameEntryAlreadyUsed" and
// "CustomDataNameEntryPleaseReenter" and a node from uiSpriteTable to the second; src/unk_020cc8d8.cpp is its twin. The
// copies of its inline functions come first (D1, the inline virtual functions, D0), then its functions in the reverse
// of their order here.
// Names are placeholders except where the code shows what a thing is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "unk_020bb914.h"

#include <nitro/code32.h>

// ---- what the unit uses from elsewhere (dsd's names) ----

struct UiSpriteTable;
extern "C" {
extern UiSpriteTable* uiSpriteTable;

TextNode* makeTextByName(UiFactory* m, const char* name, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);
MenuNode* makeFittedTextByName(UiSpriteTable* p, const char* s);
MenuNode* makeBButton(UiSpriteTable* p, int i);
}

// ---- the unit ----

struct Unk_020cd184 : MenuScreen {
    Unk_020cd184();
    // REVISIT: inline for the order of its copies (D1, the inline virtual functions, D0 at the start of the object).
    virtual ~Unk_020cd184() {}
    virtual void makeItems(Unk_020bb914_Items* items, Unk_020bb914_15* p) {}
    virtual const char* topScreenBackground() { return "Editor/Screen/PauseTopBG"; }
    virtual const char* topScreenPalette() { return "Editor/Screen/help_all"; }
    virtual const char* bottomScreenBackground() { return "hud/screen/pausebottomscreen"; }
    virtual const char* bottomScreenPalette() { return "hud/screen/hud_palette8bit"; }
    virtual void updateScreen(int arg);
    virtual void makeMenus(Unk_Ptr<Menu> a, Unk_Ptr<Menu> b);
};

Unk_020cd184::Unk_020cd184() : MenuScreen(0x75) {
    unk_7C = 1;
}

void Unk_020cd184::updateScreen(int arg) {
    func_020ba594().ptr->update();
    s32 r = func_020b9428().ptr->update();
    // REVISIT: the ROM tests -1, 1000 and 1001 one after the other; an if with || gives a range test.
    switch (r) {
    case -1:
        break;
    case 1000:
    case 1001:
        goTo(0x74, 2, 0, 0, 1);
        break;
    }
    MenuScreen::updateScreen(arg);
}

void Unk_020cd184::makeMenus(Unk_Ptr<Menu> a, Unk_Ptr<Menu> b) {
    MenuScreen::makeMenus(a, b);
    UiFactory* m = uiFactory;
    a.ptr->addNode(makeFittedTextByName(uiSpriteTable, "FileNameEntryTitle"));
    b.ptr->addNode(makeTextByName(m, "CustomDataNameEntryAlreadyUsed", 0xf7000, 0x23000, 1, 2, 1, 0xf2000));
    b.ptr->addNode(makeTextByName(m, "CustomDataNameEntryPleaseReenter", 0xf7000, 0x64000, 1, 2, 1, 0xf2000));
    b.ptr->addNode(makeBButton(uiSpriteTable, 25));
}
