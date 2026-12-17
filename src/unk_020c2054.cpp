// 0x020c2054..0x020c2230 (.text), 0x020e3b78..0x020e3c48 (.data): one translation unit, Thumb code but vf23 (ARM).
//
// Unk_020c2218, one of the classes 0x02042b70 creates (src/unk_02042a10.cpp, its index 0x6a), derived from
// MenuScreen (src/unk_020bb914.h). Its vf15 adds two items ("YesButtonText", "NoButtonText"), its vf26 adds the
// text "QueryClearAll" to the tree; vf9 and vf10 set a byte of overlay 2's data_ov002_0212e240 (1 for the first
// item, else 0). A near twin of Unk_020cf070 (src/unk_020ced8c.cpp). The functions come in the reverse of their order
// here, after the destructor's copies.
// Names are placeholders except where the code shows what a thing is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "unk_020bb914.h"

// ---- what the unit uses from elsewhere (dsd's names) ----

struct Unk_ov002_0212e240 {
    u8 unk_00[0x148];
    u8 unk_148;
};
extern "C" {
extern Unk_ov002_0212e240* data_ov002_0212e240;
void func_ov002_02105bac(Unk_ov002_0212e240* p, int arg);
Unk_0208fd8c* func_02091010(Unk_020ffc08* m, const char* name, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);
}

// ---- the unit ----

struct Unk_020c2218 : MenuScreen {
    Unk_020c2218();
    // REVISIT: inline for the order of its copies (D1, D0 at the start of the object), as in src/unk_020ced8c.cpp.
    virtual ~Unk_020c2218() {}
    virtual void update(int arg);
    virtual BOOL onItemChosen(u32 i);
    virtual BOOL onBack();
    virtual void makeItems(Unk_020bb914_Items* items, Unk_020bb914_15* p);
    virtual const char* topScreenCells();
    virtual void makeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b);
};

// REVISIT: the string comes from an inline function, as in src/unk_020c5718.cpp (named for this file, so that the
// string copies do not share a name).
inline const char* func_020c2218_name() {
    return "Editor/cell/EditorTop";
}

Unk_020c2218::Unk_020c2218() : MenuScreen(0x6a) {}

void Unk_020c2218::update(int arg) {
    func_ov002_02105bac(data_ov002_0212e240, arg);
    MenuScreen::update(arg);
}

void Unk_020c2218::makeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b) {
    MenuScreen::makeMenus(a, b);
    b.ptr->func_0209073c(func_02091010(data_020ffc08, "QueryClearAll", 0xf7000, 0x32000, 1, 2, 1, 0xf2000));
}

void Unk_020c2218::makeItems(Unk_020bb914_Items* items, Unk_020bb914_15* p) {
    items->push_back(Unk_020bb9d0("YesButtonText", prevScreen, 2, 0));
    items->push_back(Unk_020bb9d0("NoButtonText", prevScreen, 2, 0));
    p->unk_04 = prevScreen;
    p->unk_08 = 1;
    p->unk_0C = 2;
    p->unk_10 = 2;
    p->unk_18 = FX32_CONST(100);
    p->unk_1C = FX32_CONST(30);
}

BOOL Unk_020c2218::onItemChosen(u32 i) {
    data_ov002_0212e240->unk_148 = i == 0 ? 1 : 0;
    return TRUE;
}

BOOL Unk_020c2218::onBack() {
    data_ov002_0212e240->unk_148 = 0;
    return TRUE;
}

#include <nitro/code32.h>

const char* Unk_020c2218::topScreenCells() {
    return func_020c2218_name();
}
