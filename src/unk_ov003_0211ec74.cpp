// Overlay 3, 0x0211ec74..0x021217ec (.text), 0x02126c74..0x02126de0 (.data), 0x02121b74..0x02121c14 (.init),
// 0x02121c48..0x02121c4c (.ctor), 0x02126ea0..0x02126f00 (.bss; the last 0x18 bytes are the section's alignment):
// one translation unit, Thumb code.
//
// FrontEndSavedTrackScreen (src/unk_ov003_0211fbb0.h), the list of the saved tracks that the load challenge screen
// (src/unk_020c5d20.cpp) and the share host menu (src/unk_ov003_0210c0b0.cpp) derive from: the twin of the main
// module's SavedTrackScreen (src/unk_020c70c0.cpp). vf25 adds an item per record of data_020ffdc8 (func_0211ee2c; with
// unk_E8 only those whose func_020936dc is true; not the environments unk_F0 leaves out) and sorts them by name, by
// name backwards or by date (unk_EC). vf21 takes the bottom screen's two buttons: 0x1f4 changes the order, 0x1f6 the
// environment filter, and both fill the items again. vf28 shows the chosen track's name, date, environment and mode,
// and blocks. The object has its Thumb functions in the reverse of their order here, then the copies of std::sort for
// its items (with plain and with reverse iterators) and their helpers.
// See docs/2026-12-10_object_ov003_0211ec74_notes.md. Names are placeholders except where the code shows what a thing
// is.
#include <nitro/types.h>
#include <string.h>
#include <nitro/fx/fx.h>

#include "unk_0208a960.h"
#include "unk_0208a344.h"
#include "unk_0203df5c.h"
#include "unk_02042600.h"
#include "unk_020ffbe0.h"
#include "unk_020ffc58.h"

#include <nitro/code32.h>
#include "unk_ov003_0211fbb0.h"
#include <nitro/codereset.h>

// ---- what the unit uses from elsewhere (dsd's names) ----

extern "C" {
Unk_0208fd8c* func_02090fa4(Unk_020ffc08* m, const char* s, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);
Unk_0208e034* func_02090e0c(Unk_020ffc08* m, u32 kind, const Unk_Vec2& pos);
Unk_0208e034* func_02090d94(Unk_020ffc08* m, u32 kind, u32 id, u32 keys, const Unk_Vec2& pos);
void func_02090c38(Unk_0208b3b8* g, const Unk_02091090_Entry* e);
Unk_02091090_Entry* func_02091090(Unk_020ffc08* m, u32 i);
// REVISIT: see src/unk_020c70c0.cpp; 0x0208f868's real form is not known.
Unk_Ptr<Unk_0208e034> func_0208f868(Unk_0208e034* p);
int func_0208a368(const char* a, const char* b);

// Non-virtual functions of FrontEndMenuScreen (src/unk_ov003_0210f570.cpp, which declares them the same way). What
// vf21 calls around vf25 and vf26 to fill the items again (as SavedTrackScreen::onButton's clearItems, updateScrollArrows).
// REVISIT: C names; their real names (and whether they are members) are not known.
void func_ov003_0210fb18(FrontEndMenuScreen* p);
void func_ov003_021103a0(FrontEndMenuScreen* p);
void func_ov003_02110324(FrontEndMenuScreen* p);

// The two orders (0x0211ed3c: the names; 0x0211ec74: the saved dates, newest first). They take the items by value,
// as SavedTrackScreen's. REVISIT: C names, as their real names are not known.
bool func_ov003_0211ec74(Unk_020d1c4c a, Unk_020d1c4c b);
bool func_ov003_0211ed3c(Unk_020d1c4c a, Unk_020d1c4c b);
}

// The places of the nodes (built by the file's __sinit in this order; 0x02126ed0 and 0x02126ea0 are not used).
// REVISIT: the unused statics (dropped by the link) only steer the size sort's heapsort to the ROM's .bss order
// (docs/2026-11-30_mwcc_compiler_behaviour.md, "The .bss order is the size sort's heapsort"); the fewest found are six.
static int Unk_ov003_0211ec74_unused0[2];
static Unk_Vec2 data_ov003_02126ed8(FX32_CONST(88), FX32_CONST(163));
static Unk_Vec2 data_ov003_02126ed0(FX32_CONST(115), FX32_CONST(163));
static int Unk_ov003_0211ec74_unused1[4];
static Unk_Vec2 data_ov003_02126ea8(FX32_CONST(138), FX32_CONST(163));
static Unk_Vec2 data_ov003_02126ec0(FX32_CONST(128), FX32_CONST(163));
static Unk_Vec2 data_ov003_02126ea0(FX32_CONST(152), FX32_CONST(163));
static int Unk_ov003_0211ec74_unused2[2];
static Unk_Vec2 data_ov003_02126ee0(FX32_CONST(247), FX32_CONST(130));
static int Unk_ov003_0211ec74_unused3[6];
static Unk_Vec2 data_ov003_02126ec8(FX32_CONST(247), FX32_CONST(145));
static int Unk_ov003_0211ec74_unused4[6];
static Unk_Vec2 data_ov003_02126eb8(FX32_CONST(247), FX32_CONST(160));
static Unk_Vec2 data_ov003_02126eb0(FX32_CONST(247), FX32_CONST(175));
static int Unk_ov003_0211ec74_unused5[2];

// A text by its name (data_020ffbe0's).
inline const char* Unk_ov003_0211fbb0_text(Unk_020ffbe0* t, const char* name) {
    return func_0208a4a4(t, func_0208a4c8(t, name));
}

// ---- the unit ----

FrontEndSavedTrackScreen::FrontEndSavedTrackScreen(u32 index) : FrontEndMenuScreen(index), unk_E8(0), unk_EC(0), unk_F0(0) {}

FrontEndSavedTrackScreen::~FrontEndSavedTrackScreen() {}

void FrontEndSavedTrackScreen::enter(int arg) {
    FrontEndMenuScreen::enter(arg);
    unk_EC = 0;
    unk_F0 = 0;
}

void FrontEndSavedTrackScreen::leave(int arg) {
    unk_3D4 = (Unk_0208e034*)0;
    unk_3D8 = (Unk_0208e034*)0;
    unk_3C4 = (Unk_0208fd8c*)0;
    unk_3CC = (Unk_0208fd8c*)0;
    unk_3C8 = (Unk_0208fd8c*)0;
    unk_3D0 = (Unk_0208fd8c*)0;
    FrontEndMenuScreen::leave(arg);
}

void FrontEndSavedTrackScreen::makeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b) {
    FrontEndMenuScreen::makeMenus(a, b);
    Unk_020ffc08* m = data_020ffc08;
    unk_3D4 = func_02090d94(m, 0x9c, 0x1f4, 0, data_ov003_02126ed8);
    b.ptr->func_0209073c(unk_3D4);
    b.ptr->func_0209073c(func_02090e0c(data_020ffc08, 0x9f, data_ov003_02126ec0));
    unk_3D8 = func_02090d94(m, 0x95, 0x1f6, 0, data_ov003_02126ea8);
    b.ptr->func_0209073c(unk_3D8);
    unk_3C4 = func_02090fa4(m, "", data_ov003_02126ee0.x, data_ov003_02126ee0.y, 0, 2, 0, 0xfc000);
    unk_3CC = func_02090fa4(m, "", data_ov003_02126eb0.x, data_ov003_02126eb0.y, 0, 2, 0, 0xfc000);
    unk_3C8 = func_02090fa4(m, "", data_ov003_02126eb8.x, data_ov003_02126eb8.y, 0, 2, 0, 0xfc000);
    unk_3D0 = func_02090fa4(m, "", data_ov003_02126ec8.x, data_ov003_02126ec8.y, 0, 2, 0, 0xfc000);
    a.ptr->func_0209073c(func_0208f868(unk_3C4.ptr));
    a.ptr->func_0209073c(func_0208f868(unk_3CC.ptr));
    a.ptr->func_0209073c(func_0208f868(unk_3C8.ptr));
    a.ptr->func_0209073c(func_0208f868(unk_3D0.ptr));
    showItemDetails(selected);
}

void FrontEndSavedTrackScreen::onButton(s32 r) {
    switch (r) {
    case 0x1f4:
        unk_EC++;
        if (unk_EC >= 3) {
            unk_EC = 0;
        }
        if (unk_EC == 0) {
            func_02090c38(&unk_3D4->unk_88[0], func_02091090(data_020ffc08, 0x9c));
        } else if (unk_EC == 1) {
            func_02090c38(&unk_3D4->unk_88[0], func_02091090(data_020ffc08, 0x9d));
        } else if (unk_EC == 2) {
            func_02090c38(&unk_3D4->unk_88[0], func_02091090(data_020ffc08, 0x9e));
        }
        func_ov003_0210fb18(this);
        makeItems(&unk_64, &unk_7C);
        makeItemNodes(func_020d0714(), func_020d06f4());
        func_ov003_021103a0(this);
        func_ov003_02110324(this);
        showItemDetails(selected);
        break;
    case 0x1f5:
        break;
    case 0x1f6: {
        s32 k = (unk_F0 >> 2) & 7;
        // REVISIT: <= 0 for the ROM's bgt (as in SavedTrackScreen::onButton); 0 is the lowest k can be.
        if (k <= 0) {
            k = 6;
        } else if (k == 6) {
            k = 5;
        } else if (k == 5) {
            k = 3;
        } else if (k == 3) {
            k = 0;
        }
        unk_F0 = (unk_F0 | 0x1c) & (k << 2);
        if (k == 0) {
            func_02090c38(&unk_3D8->unk_88[0], func_02091090(data_020ffc08, 0x95));
        } else if (k == 6) {
            func_02090c38(&unk_3D8->unk_88[0], func_02091090(data_020ffc08, 0x98));
        } else if (k == 5) {
            func_02090c38(&unk_3D8->unk_88[0], func_02091090(data_020ffc08, 0x97));
        } else if (k == 3) {
            func_02090c38(&unk_3D8->unk_88[0], func_02091090(data_020ffc08, 0x96));
        }
        func_ov003_0210fb18(this);
        makeItems(&unk_64, &unk_7C);
        makeItemNodes(func_020d0714(), func_020d06f4());
        func_ov003_021103a0(this);
        func_ov003_02110324(this);
        showItemDetails(selected);
        break;
    }
    }
}

void FrontEndSavedTrackScreen::onSelectionChanged(int i) {
    showItemDetails(i);
}

void FrontEndSavedTrackScreen::showItemDetails(u32 i) {
    if (unk_64.size() == 0 || unk_70.size() == 0 || i >= unk_64.size()) {
        unk_3C4->func_0208fbfc("");
        unk_3CC->func_0208fbfc("");
        unk_3C8->func_0208fbfc("");
        unk_3D0->func_0208fbfc("");
        return;
    }
    Unk_020ffbe0* t = data_020ffbe0;
    Unk_020d1c4c* e = &unk_64[i];
    s32 kind = (e->unk_14 >> 2) & 7;
    u8 platform = 0;
    char blocks[0x100];
    char date[0x100];
    if ((e->unk_14 & 3) == 1) {
        Unk_02093828 r;
        data_020ffdc8->func_020d199c(e->unk_10, &r);
        s32 day = r.unk_34;
        s32 month = r.unk_30;
        if (data_020f35e0->func_0203e0a0() == 1) {
            day = r.unk_30;
            month = r.unk_34;
        }
        func_0208a344(date, 0x100, "%s %02u/%02u/%02u - %02u:%02u",
                      Unk_ov003_0211fbb0_text(t, "LoadChallengeLastUpdate"), day, month, r.unk_2C, r.unk_38,
                      r.unk_3C);
        u32 n = data_020ffdc8->func_020d19e0(e->unk_10);
        func_0208a344(blocks, 0x100, "%s %u", Unk_ov003_0211fbb0_text(t, "LoadChallengeBlocks"), n);
        platform = r.unk_01;
    }
    const char* envName;
    char envText[0x100];
    if (kind == 1) {
        envName = "TrackStadiumPrefix";
    } else if (kind == 2) {
        envName = "TrackDesertPrefix";
    } else if (kind == 4) {
        envName = "TrackRallyPrefix";
    } else {
        envName = "RallyEnvironment";
    }
    const char* modeName;
    if (platform == 0) {
        modeName = "TrackRacePrefix";
    } else if (platform == 1) {
        modeName = "TrackPlatformPrefix";
    } else {
        modeName = "PlatformMode";
    }
    const char* mode = Unk_ov003_0211fbb0_text(t, modeName);
    func_0208a344(envText, 0x100, "%s >> %s", Unk_ov003_0211fbb0_text(t, envName), mode);
    unk_3C4->func_0208fbfc((const char*)e->unk_00);
    unk_3CC->func_0208fbfc(date);
    unk_3C8->func_0208fbfc(envText);
    unk_3D0->func_0208fbfc(blocks);
}

void FrontEndSavedTrackScreen::func_0211ee2c(Unk_ov003_0211113c_Items* items, int kind, int i) {
    Unk_02042720* d = data_020ffdc8;
    s32 flags = 0;
    if (kind == 0) {
        Unk_02093828 r;
        d->func_020d199c(i, &r);
        if (unk_E8 != 0 && !r.func_020936dc()) {
            return;
        }
        flags = ((1 << d->func_020d1a30(i)) << 2) | 1;
    } else if (kind == 1) {
        // REVISIT: the one-pass loop stands for whatever made the ROM load the constant 1 before the environment (as in
        // SavedTrackScreen::func_020c767c).
        s32 env;
        for (int k = 0; k < 1; k++) {
            env = data_020ffc58->unk_20;
        }
        flags = ((1 << env) << 2) | 2;
    }
    if ((unk_F0 & flags) == 0 && kind == 0) {
        Unk_02093828 r;
        d->func_020d199c(i, &r);
        memcpy(unk_F4[i].unk_00, r.unk_14, 12);
        Unk_020d1c4c item(nameOf(i), vf27(), 2, 0, 0, 0);
        item.unk_10 = i;
        item.unk_14 = flags;
        items->push_back(item);
    }
}

void FrontEndSavedTrackScreen::makeItems(Unk_ov003_0211113c_Items* items, Unk_ov003_0211113c_25* p) {
    p->unk_04 = prevScreen;
    p->unk_08 = 1;
    p->unk_0C = 0;
    p->unk_10 = 4;
    p->unk_18 = 0x21000;
    p->unk_1C = 0x1a000;
    p->unk_14 = 0;
    s32 n = data_020ffdc8->func_020d1ad8();
    for (s32 i = 0; i < n; i++) {
        func_0211ee2c(items, 0, i);
    }
    if (unk_EC == 0) {
        std::sort(items->begin(), items->end(), func_ov003_0211ed3c);
    } else if (unk_EC == 1) {
        std::sort(items->rbegin(), items->rend(), func_ov003_0211ed3c);
    } else if (unk_EC == 2) {
        std::sort(items->begin(), items->end(), func_ov003_0211ec74);
    }
}

bool func_ov003_0211ed3c(Unk_020d1c4c a, Unk_020d1c4c b) {
    if (func_0208a368((const char*)a.unk_00, (const char*)b.unk_00) < 0) {
        return 1;
    }
    return 0;
}

bool func_ov003_0211ec74(Unk_020d1c4c a, Unk_020d1c4c b) {
    Unk_02042720* d = data_020ffdc8;
    Unk_02093828 ra;
    d->func_020d199c(a.unk_10, &ra);
    Unk_02093828 rb;
    d->func_020d199c(b.unk_10, &rb);
    if (ra.unk_2C > rb.unk_2C) {
        return 1;
    }
    if (ra.unk_2C < rb.unk_2C) {
        return 0;
    }
    if (ra.unk_30 > rb.unk_30) {
        return 1;
    }
    if (ra.unk_30 < rb.unk_30) {
        return 0;
    }
    if (ra.unk_34 > rb.unk_34) {
        return 1;
    }
    if (ra.unk_34 < rb.unk_34) {
        return 0;
    }
    if (ra.unk_38 > rb.unk_38) {
        return 1;
    }
    if (ra.unk_38 < rb.unk_38) {
        return 0;
    }
    if (ra.unk_3C > rb.unk_3C) {
        return 1;
    }
    if (ra.unk_3C < rb.unk_3C) {
        return 0;
    }
    if (ra.unk_40 > rb.unk_40) {
        return 1;
    }
    if (ra.unk_40 < rb.unk_40) {
        return 0;
    }
    return 1;
}
