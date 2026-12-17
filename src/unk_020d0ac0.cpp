// 0x020d0ac0..0x020d0da0 (.text), 0x020e50b0..0x020e5180 (.data): one translation unit, all ARM code.
//
// Unk_020d0d7c, one of the classes 0x02042b70 creates (src/unk_02042a10.cpp, its index 0x6c), derived from
// MenuScreen (src/unk_020bb914.h); src/unk_020c5718.cpp's Unk_020d0d7c is its twin. Its vf15 adds two items
// ("NoButtonText", "YesButtonText"), its vf26 adds the text "QueryClearAll" to the tree. The functions come in the reverse of their order here, after the destructor's
// copies.
// Names are placeholders except where the code shows what a thing is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "unk_020bb914.h"

#include <nitro/code32.h>

// ---- what the unit uses from elsewhere (dsd's names) ----

struct Unk_ov002_0212e240;
extern "C" {
extern Unk_ov002_0212e240* data_ov002_0212e240;
void func_ov002_02105bac(Unk_ov002_0212e240* p, int arg);
Unk_0208fd8c* func_02091010(Unk_020ffc08* m, const char* name, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);
}

// ---- the unit ----

struct Unk_020d0d7c : MenuScreen {
    s32 unk_B4;

    Unk_020d0d7c();
    // REVISIT: inline for the order of its copies (D1, D0 at the start of the object), as in src/unk_02091efc.cpp.
    virtual ~Unk_020d0d7c() {}
    virtual void enter(int arg);
    virtual void update(int arg);
    virtual BOOL onItemChosen(u32 i);
    virtual BOOL onBack();
    virtual void makeItems(Unk_020bb914_Items* items, Unk_020bb914_15* p);
    virtual const char* topScreenCells();
    virtual void makeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b);
};

// REVISIT: the string comes from an inline function, as in src/unk_020c5718.cpp (named for this file, so that the
// two string copies do not share a name).
inline const char* func_020d0b08_name() {
    return "Editor/cell/EditorTop";
}

Unk_020d0d7c::Unk_020d0d7c() : MenuScreen(0x6c) {}

void Unk_020d0d7c::enter(int arg) {
    unk_B4 = 2;
    MenuScreen::enter(arg);
}

void Unk_020d0d7c::update(int arg) {
    func_ov002_02105bac(data_ov002_0212e240, arg);
    MenuScreen::update(arg);
}

void Unk_020d0d7c::makeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b) {
    MenuScreen::makeMenus(a, b);
    b.ptr->func_0209073c(func_02091010(data_020ffc08, "QueryClearAll", 0xf7000, 0x32000, 1, 2, 1, 0xf2000));
}

void Unk_020d0d7c::makeItems(Unk_020bb914_Items* items, Unk_020bb914_15* p) {
    p->unk_04 = prevScreen;
    p->unk_0C = 2;
    p->unk_08 = 1;
    p->unk_10 = 2;
    p->unk_18 = FX32_CONST(100);
    p->unk_1C = FX32_CONST(30);
    items->push_back(Unk_020bb9d0("NoButtonText", prevScreen, 2, 0));
    items->push_back(Unk_020bb9d0("YesButtonText", prevScreen, 2, 0));
}

BOOL Unk_020d0d7c::onItemChosen(u32 i) {
    unk_B4 = i;
    return TRUE;
}

BOOL Unk_020d0d7c::onBack() {
    unk_B4 = 2;
    return TRUE;
}

const char* Unk_020d0d7c::topScreenCells() {
    return func_020d0b08_name();
}
