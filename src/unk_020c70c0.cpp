// Unk_020c846c (0x020c70c0..0x020ca350, .data 0x020e42b0..0x020e443c), linked: the base of
// the save and load screens (src/unk_020ca350.cpp, src/unk_020ca6cc.cpp, src/unk_020cac14.cpp); see
// docs/2026-12-07_object_020c70c0_notes.md.
//
// One translation unit: the class's inline functions are ARM copies first (src/unk_020c846c.h defines the class between
// nitro/code32.h and nitro/codereset.h: D1, vf10, vf19, vf20, vf29, D0), then its Thumb functions in the reverse of their
// order here, then the copies of std::sort for its items (with plain and with reverse iterators). The two orders take
// their items by value; UNK_020BB9D0_COPY gives the item the member types the ROM's copies need (src/unk_020bb914.h).
// Names are placeholders except where the code shows what a thing is.
#include <nitro/types.h>
#include <string.h>
#include <nitro/fx/fx.h>

#define UNK_020C846C_OWN
#define UNK_020BB9D0_COPY
#include "unk_020c846c.h"
#include "unk_0203df5c.h"
#include "unk_020578d4.h"
#include "unk_02046e5c.h"
#include "unk_020ffc58.h"

// ---- what the unit uses from elsewhere (dsd's names) ----

extern "C" {
extern Unk_Vec2 data_020ffd50;
extern Unk_Vec2 data_020ffd58;
extern Unk_Vec2 data_020ffd60;
extern Unk_Vec2 data_020ffd68;
extern Unk_Vec2 data_020ffd78;
extern Unk_Vec2 data_020ffd80;

Unk_0208fd8c* func_02090fa4(Unk_020ffc08* m, const char* s, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);
Unk_0208e034* func_02090e0c(Unk_020ffc08* m, u32 kind, const Unk_Vec2& pos);
Unk_0208e034* func_02090d94(Unk_020ffc08* m, u32 kind, u32 id, u32 keys, const Unk_Vec2& pos);
void func_02090c38(Unk_0208b3b8* g, const Unk_02091090_Entry* e);
Unk_02091090_Entry* func_02091090(Unk_020ffc08* m, u32 i);
// REVISIT: 0x0208f868 makes the counted pointer to the node from the text's (src/unk_0208a960.h, Unk_ptrFrom); its
// real form is not known.
Unk_Ptr<Unk_0208e034> func_0208f868(Unk_0208e034* p);
int func_0208a368(const char* a, const char* b);
u32 func_02057a08(Unk_02057d90* p);
Unk_0203fb84_T<Unk_020578d4>* func_02057a0c(Unk_02057d90* p);
// The base's (docs/drafts/unk_020b8b00.cpp.txt), not declared for the derived files.
void func_020b92c4(Unk_020bb914* p);
void func_020b9bb8(Unk_020bb914* p);
}

// A text by its name (data_020ffbe0's).
inline const char* func_020c846c_text(const char* name) {
    Unk_020ffbe0* t = data_020ffbe0;
    return func_0208a4a4(t, func_0208a4c8(t, name));
}

// ---- the unit ----

// REVISIT: a stand-in for the string pool, as in src/unk_020c5718.cpp: the ROM's pool ends with "vector length
// error" (most likely from a std::vector<Unk_020bb9d0>::push_back copy the link dropped).
const char* func_020c70c0_standin() {
    return "vector length error";
}

Unk_020c846c::Unk_020c846c(u32 index)
    : Unk_020bb914(index), unk_B4(0), unk_B8(0), unk_BC(0), unk_C0(-1), unk_C4(2), unk_C8(0x74), unk_CC(0x77),
      unk_D0(0x98), unk_D4(0), unk_EC(1) {
    unk_18 = 0;
    unk_7C = 1;
}

void Unk_020c846c::vf3(int arg) {
    if (arg != unk_C8 && arg != unk_CC && arg != 0x51 && arg != 0x55 && arg != 0x97) {
        unk_D0 = arg;
    }
    if (arg == 0x56 || arg == 0x55 || arg == 0x97) {
        Unk_020dd5c8* m = data_020e54c4;
        func_020c8120();
        m->vf78(1);
    }
    unk_B8 = 0;
    unk_BC = 0;
    Unk_020bb914::vf3(arg);
    unk_D4 = 0;
}

void Unk_020c846c::vf5(int arg) {
    unk_E4 = (Unk_0208e034*)0;
    unk_E8 = (Unk_0208e034*)0;
    unk_D8 = (Unk_0208fd8c*)0;
    unk_E0 = (Unk_0208fd8c*)0;
    unk_DC = (Unk_0208fd8c*)0;
    Unk_020bb914::vf5(arg);
    if (arg == 0x55 || arg == 0x56) {
        Unk_020dd5c8* m = data_020e54c4;
        func_020c8048();
        m->vf78(0);
    }
}

void Unk_020c846c::func_020c8120() {
    unk_F4 = data_020f35e0->func_0203dc64(0);
    unk_F4.ptr->unk_2C = 0;
    unk_F8 = data_020f35e0->func_0203dc64(1);
    unk_F8.ptr->unk_2C = 0;
    data_020f35e0->func_0203e490(0, 0, 0);
    s32 n = func_02057a08(unk_F4.ptr);
    for (s32 i = 0; i < n; i++) {
        Unk_020578d4* e = func_02057a0c(unk_F4.ptr)[i].ptr;
        if (e->unk_04 == 2 || e->unk_04 == 3) {
            delete e->unk_0C;
            e->unk_0C = 0;
        }
    }
}

// REVISIT: called only from vf5, which the ROM does not inline it into (as with the sprite setters in
// src/unk_0203df5c.cpp: more source than code, or another caller the link dropped).
#pragma auto_inline off
void Unk_020c846c::func_020c8048() {
    data_020f35e0->func_0203e970();
    data_020f35e0->func_0203e490(0, unk_F4.ptr, unk_F8.ptr);
    unk_F4.ptr->unk_2C = 1;
    unk_F4 = (Unk_02057d90*)0;
    unk_F8.ptr->unk_2C = 1;
    unk_F8 = (Unk_02057d90*)0;
}
#pragma auto_inline reset

BOOL Unk_020c846c::vf9(u32 i) {
    if (unk_B4 != 0 && i == 0) {
        unk_C0 = vf29();
    } else {
        unk_C0 = unk_64.unk_00[i].unk_10;
    }
    if (unk_B4 != 0 && i == 0) {
        unk_C4 = 2;
    } else if ((unk_64.unk_00[i].unk_14 & 3) == 1) {
        unk_C4 = 0;
    } else {
        unk_C4 = 1;
    }
    return 1;
}

void Unk_020c846c::vf26(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b) {
    Unk_020bb914::vf26(a, b);
    Unk_020ffc08* m = data_020ffc08;
    unk_E4 = func_02090d94(m, 0x9c, 0x1f4, 0, data_020ffd78);
    b.ptr->func_0209073c(unk_E4);
    b.ptr->func_0209073c(func_02090e0c(data_020ffc08, 0x9f, data_020ffd50));
    unk_E8 = func_02090d94(m, 0x95, 0x1f6, 0, data_020ffd68);
    b.ptr->func_0209073c(unk_E8);
    u32 k = (unk_BC >> 2) & 7;
    if (k == 0) {
        func_02090c38(&unk_E8->unk_88[0], func_02091090(data_020ffc08, 0x95));
    } else if (k == 6) {
        func_02090c38(&unk_E8->unk_88[0], func_02091090(data_020ffc08, 0x98));
    } else if (k == 5) {
        func_02090c38(&unk_E8->unk_88[0], func_02091090(data_020ffc08, 0x97));
    } else if (k == 3) {
        func_02090c38(&unk_E8->unk_88[0], func_02091090(data_020ffc08, 0x96));
    }
    unk_D8 = func_02090fa4(m, "", data_020ffd80.x, data_020ffd80.y, 0, 2, 0, 0xfc000);
    unk_DC = func_02090fa4(m, "", data_020ffd60.x, data_020ffd60.y, 0, 2, 0, 0xfc000);
    unk_E0 = func_02090fa4(m, "", data_020ffd58.x, data_020ffd58.y, 0, 2, 0, 0xfc000);
    a.ptr->func_0209073c(func_0208f868(unk_D8.ptr));
    a.ptr->func_0209073c(func_0208f868(unk_E0.ptr));
    a.ptr->func_0209073c(func_0208f868(unk_DC.ptr));
    vf28(unk_10);
}

void Unk_020c846c::vf14(s32 r) {
    switch (r) {
    case 0x1f4:
        unk_B8++;
        if (unk_B8 >= 3) {
            unk_B8 = 0;
        }
        if (unk_B8 == 0) {
            func_02090c38(&unk_E4->unk_88[0], func_02091090(data_020ffc08, 0x9c));
        } else if (unk_B8 == 1) {
            func_02090c38(&unk_E4->unk_88[0], func_02091090(data_020ffc08, 0x9d));
        } else if (unk_B8 == 2) {
            func_02090c38(&unk_E4->unk_88[0], func_02091090(data_020ffc08, 0x9e));
        }
        func_020b92c4(this);
        vf15(&unk_64, (Unk_020bb914_15*)unk_2C);
        vf16(func_020ba594(), func_020b9428());
        func_020b9bb8(this);
        vf18();
        vf28(unk_10);
        break;
    case 0x1f5:
        break;
    case 0x1f6:
        if (unk_EC != 0) {
            s32 k = (unk_BC >> 2) & 7;
            // REVISIT: <= 0 for the ROM's bgt; 0 is the lowest k can be.
            if (k <= 0) {
                k = 6;
            } else if (k == 6) {
                k = 5;
            } else if (k == 5) {
                k = 3;
            } else if (k == 3) {
                k = 0;
            }
            unk_BC = (unk_BC | 0x1c) & (k << 2);
            if (k == 0) {
                func_02090c38(&unk_E8->unk_88[0], func_02091090(data_020ffc08, 0x95));
            } else if (k == 6) {
                func_02090c38(&unk_E8->unk_88[0], func_02091090(data_020ffc08, 0x98));
            } else if (k == 5) {
                func_02090c38(&unk_E8->unk_88[0], func_02091090(data_020ffc08, 0x97));
            } else if (k == 3) {
                func_02090c38(&unk_E8->unk_88[0], func_02091090(data_020ffc08, 0x96));
            }
            func_020b92c4(this);
            vf15(&unk_64, (Unk_020bb914_15*)unk_2C);
            vf16(func_020ba594(), func_020b9428());
            func_020b9bb8(this);
            vf18();
            vf28(unk_10);
        }
        break;
    }
}

void Unk_020c846c::vf8(u32 i) {
    vf28(i);
}

void Unk_020c846c::vf18() {
    if (unk_24 != 0) {
        if (unk_64.unk_04 == 0) {
            unk_24->func_0208bd00();
            unk_24->unk_53 = 0;
        } else {
            unk_24->func_0208bc50();
            unk_24->unk_53 = 1;
        }
    }
}

void Unk_020c846c::vf28(u32 i) {
    if (unk_64.unk_04 == 0 || unk_70.unk_04 == 0 || i >= unk_64.unk_04 || (unk_B4 != 0 && i == 0)) {
        unk_D8->func_0208fbfc("");
        unk_E0->func_0208fbfc("");
        unk_DC->func_0208fbfc("");
        return;
    }
    Unk_020bb9d0* e = &unk_64.unk_00[i];
    Unk_020ffbe0* t = data_020ffbe0;
    u32 kind = (e->unk_14 >> 2) & 7;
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
                      func_0208a4a4(t, func_0208a4c8(t, "CustomDataLastUpdate")), day, month, r.unk_2C, r.unk_38,
                      r.unk_3C);
        platform = r.unk_01;
    }
    const char* envName;
    char envText[0x100];
    if (kind == 1) {
        envName = "StadiumEnvironment";
    } else if (kind == 2) {
        envName = "DesertEnvironment";
    } else {
        envName = "RallyEnvironment";
    }
    const char* modeName;
    if (platform == 0) {
        modeName = "RaceMode";
    } else {
        modeName = "PlatformMode";
    }
    const char* mode = func_0208a4a4(t, func_0208a4c8(t, modeName));
    func_0208a344(envText, 0x100, "%s >> %s", func_0208a4a4(t, func_0208a4c8(t, envName)), mode);
    const char* label = func_0208a4a4(t, func_0208a4c8(t, "CustomDataBlocks"));
    func_0208a344(blocks, 0x100, "%s (%u %s)", e->unk_00, data_020ffdc8->func_020d19e0(e->unk_10), label);
    unk_D8->func_0208fbfc(blocks);
    unk_E0->func_0208fbfc(date);
    unk_DC->func_0208fbfc(envText);
}

void Unk_020c846c::func_020c767c(Unk_020bb914_Items* items, int kind, int i) {
    Unk_02042720* d = data_020ffdc8;
    u32 flags = 0;
    if (kind == 0) {
        flags = ((1 << d->func_020d1a30(i)) << 2) | 1;
    } else if (kind == 1) {
        // REVISIT: the one-pass loop stands for whatever made the ROM load the environment before the 1 (see "Argument
        // before the object" in docs/2026-11-30_mwcc_compiler_behaviour.md).
        s32 env;
        for (int k = 0; k < 1; k++) {
            env = data_020ffc58->unk_20;
        }
        flags = ((1 << env) << 2) | 2;
    }
    if ((unk_BC & flags) == 0 && kind == 0) {
        Unk_02093828 r;
        d->func_020d199c(i, &r);
        memcpy(unk_FC[i].unk_00, r.unk_14, 12);
        Unk_020bb9d0 item(nameOf(i), unk_CC, 2, 0);
        item.unk_10 = i;
        item.unk_14 = flags;
        item.unk_34 = 0x14000;
        item.unk_38 = 0;
        func_020b9448(items, &item);
    }
}

void Unk_020c846c::vf15(Unk_020bb914_Items* items, Unk_020bb914_15* p) {
    p->unk_10 = 3;
    p->unk_18 = 0x2b000;
    p->unk_1C = 0x23000;
    p->unk_14 = 0;
    p->unk_04 = 0x56;
    p->unk_0C = 2;
    p->unk_08 = 1;
    if (unk_B4 != 0) {
        func_020b9448(items, &Unk_020bb9d0("CustomDataBlankSlot", unk_C8, 2, 0));
    }
    s32 n = data_020ffdc8->func_020d1ad8();
    for (s32 i = 0; i < n; i++) {
        func_020c767c(items, 0, i);
    }
    // REVISIT: the items as the std::vector they are (src/unk_020bb914.h declares them as a struct).
    Unk_020c846c_Vec& v = *(Unk_020c846c_Vec*)items;
    Unk_020c846c_Vec::iterator first = v.begin();
    Unk_020c846c_Vec::reverse_iterator last = v.rend();
    if (unk_B4 != 0) {
        first = v.begin() + 1;
        last = v.rend() - 1;
    }
    if (unk_B8 == 0) {
        std::sort(first, v.end(), func_020c7548);
    } else if (unk_B8 == 1) {
        std::sort(v.rbegin(), last, func_020c7548);
    } else if (unk_B8 == 2) {
        std::sort(first, v.end(), func_020c7480);
    }
}

bool func_020c7548(Unk_020bb9d0 a, Unk_020bb9d0 b) {
    if (func_0208a368(a.unk_00, b.unk_00) < 0) {
        return 1;
    }
    return 0;
}

bool func_020c7480(Unk_020bb9d0 a, Unk_020bb9d0 b) {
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
