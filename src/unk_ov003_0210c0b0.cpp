// Overlay 3, 0x0210c0b0..0x0210c258 (.text), 0x02124170..0x02124248 (.data): one translation unit, Thumb code but the
// copies of the inline functions (ARM).
//
// The share host menu ("NetShareHostTitle" as its title): Unk_ov003_0210c230 (index 0x48), derived from
// Unk_ov003_0211fbb0 (src/unk_ov003_0211fbb0.h), the list of tracks to send. Entered from screen 0x46 it remembers so
// (unk_3DC), and its vf27 then gives 0x46, else 0x49. Leaving for 0x49 or 0x46 it hands the current item's record
// number, its unk_14 and its text to screen 0x49 (the data share confirmation, src/unk_ov003_0210c258.cpp) and keeps
// the record number in data_ov003_02126e0c. Its vf3 always sets 0x38 (the share menu) as the screen to go back to.
// The object starts with the copies of the inline functions (vf10, vf11), then its Thumb functions in the reverse of
// their order here. (0x0210c084, before them, belongs to the object before: only 0x0210b60a calls it.)
// See docs/2026-12-10_object_ov003_0210c0b0_notes.md. Names are placeholders except where the code shows what a thing
// is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "unk_0208a960.h"
#include "unk_02042aa4.h"

#include "unk_ov003_0210c434.h"

#include <nitro/code32.h>
#include "unk_ov003_0211fbb0.h"

// ---- what the unit uses from elsewhere (dsd's names) ----

struct Unk_020ffcac;
extern "C" {
extern Unk_020ffcac* data_020ffcac;

Unk_0208e034* func_020acbd8(Unk_020ffcac* p, const char* s);

// the record number of the track being sent (the send track screen's object, 0x0210844c, reads it)
extern s32 data_ov003_02126e0c;
}

// ---- the unit ----

struct Unk_ov003_0210c230 : Unk_ov003_0211fbb0 {
    // REVISIT: Unk_ov003_0211fbb0's fields after unk_E8 (it clears 0x3c4..0x3d8), not in its header.
    u8 unk_E9[0x3dc - 0xe9];
    u8 unk_3DC;  // entered from screen 0x46

    Unk_ov003_0210c230();
    virtual ~Unk_ov003_0210c230();
    virtual void vf3(int arg);
    virtual void vf5(int arg);
    virtual void vf8(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b);
    virtual const char* vf10() { return "FrontEnd/Screen/NetworkTopBG"; }
    virtual const char* vf11() { return "FrontEnd/Screen/ShopFourButtonBottomBG"; }
    virtual int vf27();
};

#include <nitro/codereset.h>

Unk_ov003_0210c230::Unk_ov003_0210c230() : Unk_ov003_0211fbb0(0x48), unk_3DC(0) {
    unk_E8 = 0;
}

Unk_ov003_0210c230::~Unk_ov003_0210c230() {}

void Unk_ov003_0210c230::vf3(int arg) {
    unk_3DC = arg == 0x46;
    Unk_ov003_0211fbb0::vf3(arg);
    unk_10 = 0x38;
    unk_80 = unk_10;
}

void Unk_ov003_0210c230::vf5(int arg) {
    if (arg == 0x49 || arg == 0x46) {
        Unk_020d1c4c* it = &unk_64[unk_5C];
        // REVISIT: the item's text word read as the name.
        ((Unk_ov003_0210c434*)data_020f3634->func_020429f4(0x49))
            ->func_ov003_0210c270(it->unk_10, it->unk_14, (const char*)it->unk_00.v);
        data_ov003_02126e0c = it->unk_10;
    }
    Unk_ov003_0211fbb0::vf5(arg);
}

void Unk_ov003_0210c230::vf8(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b) {
    Unk_ov003_0211fbb0::vf8(a, b);
    a.ptr->func_0209073c(func_020acbd8(data_020ffcac, "NetShareHostTitle"));
}

int Unk_ov003_0210c230::vf27() {
    return unk_3DC ? 0x46 : 0x49;
}
