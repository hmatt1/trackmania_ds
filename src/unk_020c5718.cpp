// 0x020c5718..0x020c59f8 (.text), 0x020e4018..0x020e40e4 (.data): one translation unit, all ARM code.
//
// Unk_020c59d4, one of the classes 0x02042b70 creates (src/unk_02042a10.cpp, its index 0x6b), derived from
// Unk_020bb914 (src/unk_020bb914.h). Its vf15 adds two items ("YesButtonText", "NoButtonText"), its vf26 adds the
// text "ExitConfirm" to the tree. The functions come in the reverse of their order here, after the destructor's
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

struct Unk_020c59d4 : Unk_020bb914 {
    s32 unk_B4;

    Unk_020c59d4();
    // REVISIT: inline for the order of its copies (D1, D0 at the start of the object), as in src/unk_02091efc.cpp.
    virtual ~Unk_020c59d4() {}
    virtual void vf3(int arg);
    virtual void vf4(int arg);
    virtual BOOL vf9(u32 i);
    virtual BOOL vf10();
    virtual void vf15(Unk_020bb914_Items* items, Unk_020bb914_15* p);
    virtual const char* vf23();
    virtual void vf26(Unk_Ptr<Unk_020bb914_26> a, Unk_Ptr<Unk_02090a08> b);
};

// REVISIT: the string comes from an inline function: the ROM has it in a pool of its own (aligned, after the vtable),
// as an inline function's strings are, not in the file's pool. Unk_020c4f0c's object (before 0x020c4f64) has the
// same string the same way, so it may be a shared header's.
inline const char* func_editorTop() {
    return "Editor/cell/EditorTop";
}

// REVISIT: a stand-in for the string pool: the ROM's pool ends with "vector length error", which in the original came
// most likely from a std::vector<Unk_020bb9d0>::push_back copy (vf15's calls) that the link dropped. Nothing calls
// this, so the link drops it too; defined first, it is compiled last and its string comes last in the pool.
const char* func_020c5718_standin() {
    return "vector length error";
}

Unk_020c59d4::Unk_020c59d4() : Unk_020bb914(0x6b) {}

void Unk_020c59d4::vf3(int arg) {
    unk_B4 = 2;
    Unk_020bb914::vf3(arg);
}

void Unk_020c59d4::vf4(int arg) {
    func_ov002_02105bac(data_ov002_0212e240, arg);
    Unk_020bb914::vf4(arg);
}

void Unk_020c59d4::vf26(Unk_Ptr<Unk_020bb914_26> a, Unk_Ptr<Unk_02090a08> b) {
    Unk_020bb914::vf26(a, b);
    b.ptr->func_0209073c(func_02091010(data_020ffc08, "ExitConfirm", 0xf7000, 0x32000, 1, 2, 1, 0xf2000));
}

void Unk_020c59d4::vf15(Unk_020bb914_Items* items, Unk_020bb914_15* p) {
    p->unk_04 = unk_14;
    p->unk_0C = 2;
    p->unk_08 = 1;
    p->unk_10 = 2;
    p->unk_18 = FX32_CONST(100);
    p->unk_1C = FX32_CONST(30);
    func_020b9448(items, &Unk_020bb9d0("YesButtonText", unk_14, 2, 0));
    func_020b9448(items, &Unk_020bb9d0("NoButtonText", unk_14, 2, 0));
}

BOOL Unk_020c59d4::vf9(u32 i) {
    unk_B4 = i;
    return TRUE;
}

BOOL Unk_020c59d4::vf10() {
    unk_B4 = 2;
    return TRUE;
}

const char* Unk_020c59d4::vf23() {
    return func_editorTop();
}
