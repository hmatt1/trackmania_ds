// 0x020ced8c..0x020cf094 (.text), 0x020e4dc0..0x020e4e98 (.data): one translation unit, all ARM code.
//
// Unk_020cf070, one of the classes 0x02042b70 creates (src/unk_02042a10.cpp, its index 0x6f), derived from
// Unk_020bb914 (src/unk_020bb914.h). Its vf15 adds two items ("YesButtonText", "NoButtonText"), its vf26 adds the
// text "CustomDataLoadConfirm" to the tree; func_020cede0 reads unk_B4 of the instance 0x02042aa4 holds (0x0209c4f0
// calls it). The functions come in the reverse of their order here, after the destructor's
// copies.
// Names are placeholders except where the code shows what a thing is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "unk_020bb914.h"
#include "unk_02042aa4.h"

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

struct Unk_020cf070 : Unk_020bb914 {
    s32 unk_B4;

    Unk_020cf070();
    // REVISIT: inline for the order of its copies (D1, D0 at the start of the object), as in src/unk_02091efc.cpp.
    virtual ~Unk_020cf070() {}
    virtual void vf3(int arg);
    virtual void vf4(int arg);
    virtual BOOL vf9(u32 i);
    virtual BOOL vf10();
    virtual void vf15(Unk_020bb914_Items* items, Unk_020bb914_15* p);
    virtual const char* vf23();
    virtual void vf26(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b);

    static s32 func_020cede0();
};

// REVISIT: the string comes from an inline function, as in src/unk_020c5718.cpp (named for this file, so that the
// string copies do not share a name).
inline const char* func_020cf070_name() {
    return "Editor/cell/EditorTop";
}

// REVISIT: a stand-in for the string pool: the ROM's pool ends with "vector length error", which in the original came
// most likely from a std::vector<Unk_020bb9d0>::push_back copy (vf15's calls) that the link dropped. Nothing calls
// this, so the link drops it too; defined first, it is compiled last and its string comes last in the pool.
const char* func_020ced8c_standin() {
    return "vector length error";
}

Unk_020cf070::Unk_020cf070() : Unk_020bb914(0x6f) {}

void Unk_020cf070::vf3(int arg) {
    unk_B4 = 2;
    Unk_020bb914::vf3(arg);
}

void Unk_020cf070::vf4(int arg) {
    func_ov002_02105bac(data_ov002_0212e240, arg);
    Unk_020bb914::vf4(arg);
}

void Unk_020cf070::vf26(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b) {
    Unk_020bb914::vf26(a, b);
    b.ptr->func_0209073c(func_02091010(data_020ffc08, "CustomDataLoadConfirm", 0xf7000, 0x32000, 1, 2, 1, 0xf2000));
}

void Unk_020cf070::vf15(Unk_020bb914_Items* items, Unk_020bb914_15* p) {
    p->unk_04 = unk_14;
    p->unk_0C = 2;
    p->unk_08 = 1;
    p->unk_10 = 2;
    p->unk_18 = FX32_CONST(100);
    p->unk_1C = FX32_CONST(30);
    func_020b9448(items, &Unk_020bb9d0("YesButtonText", unk_14, 2, 0));
    func_020b9448(items, &Unk_020bb9d0("NoButtonText", unk_14, 2, 0));
}

BOOL Unk_020cf070::vf9(u32 i) {
    unk_B4 = i;
    return TRUE;
}

BOOL Unk_020cf070::vf10() {
    unk_B4 = 2;
    return TRUE;
}

s32 Unk_020cf070::func_020cede0() {
    return ((Unk_020cf070*)data_020f3634->func_020429f4(0x6f))->unk_B4;
}

const char* Unk_020cf070::vf23() {
    return func_020cf070_name();
}
