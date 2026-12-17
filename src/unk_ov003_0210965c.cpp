// Overlay 3, 0x0210965c..0x021097d4 (.text), 0x02123a94..0x02123b50 (.data): one translation unit, Thumb code but
// the copies of vf10 and vf11 (ARM).
//
// The single card play's "download complete" screen: DownloadCompleteScreen (index 0x3f), derived from
// FrontEndScreen (src/unk_ov003_0211fbb0.h). Title "ButtonSingleCardPlay", text "NetDownloadComplete"; vf7 only
// runs the two trees.
// The object starts with the implicit destructor's copies (D1, D0) and those of vf10 and vf11 (ARM), then its other
// functions in the reverse of their order here.
// See docs/2026-12-10_object_ov003_0210965c_notes.md. Names are placeholders except where the code shows what a thing
// is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "unk_0208a960.h"

#include <nitro/code32.h>
#include "unk_ov003_0211fbb0.h"
#include <nitro/codereset.h>

// ---- what the unit uses from elsewhere (dsd's names) ----

struct Unk_020ffcac;
extern "C" {
extern Unk_020ffcac* data_020ffcac;

Unk_0208e034* func_020acbd8(Unk_020ffcac* p, const char* s);
Unk_0208fd8c* func_02091010(Unk_020ffc08* m, const char* name, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);
}

// ---- the unit ----

// EVIDENCE: DownloadCompleteScreen: screen 0x3f: title "ButtonSingleCardPlay", text "NetDownloadComplete" (single
//   card play's download). Was Unk_ov003_021097bc.
struct DownloadCompleteScreen : FrontEndScreen {
    DownloadCompleteScreen();
    // (no destructor declared: the implicit one puts its copies D1, D0 ahead of vf10's and vf11's, as in the ROM)
    virtual void updateScreen(int arg);
    virtual void makeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b);
    virtual const char* topScreenBackground();
    virtual const char* bottomScreenBackground();
};

DownloadCompleteScreen::DownloadCompleteScreen() : FrontEndScreen(0x3f) {}

void DownloadCompleteScreen::makeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b) {
    a.ptr->func_0209073c(func_020acbd8(data_020ffcac, "ButtonSingleCardPlay"));
    b.ptr->func_0209073c(func_02091010(data_020ffc08, "NetDownloadComplete", FX32_CONST(128), FX32_CONST(76), 1, 1, 0,
                                       FX32_CONST(252)));
}

void DownloadCompleteScreen::updateScreen(int arg) {
    func_020d0714().ptr->func_020901f8();
    func_020d06f4().ptr->func_020901f8();
}

#include <nitro/code32.h>

inline const char* DownloadCompleteScreen::bottomScreenBackground() {
    return "Frontend/Screen/GenericBlankButtonBG";
}

inline const char* DownloadCompleteScreen::topScreenBackground() {
    return "Frontend/Screen/MultiPlayerTopBG";
}

#include <nitro/codereset.h>
