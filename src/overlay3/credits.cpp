// Overlay 3, 0x0210abf0..0x0210afb4 (.text), 0x02123fd8..0x02124100 (.data): one translation unit, Thumb code but the
// copies of the inline functions (ARM).
//
// The credits: CreditsScreen (index 0x53), derived from ScrollingTextScreen (src/overlay3/scrolling_text_base.h), a screen
// of texts that scroll up. vf15 makes the texts from the script "config/credits" (its table "credits": per line a
// text, whether it is a text number, and the font); an empty line is a gap. vf25 (the end) fades the screens out
// and vf4 then goes back to vf17's state (5).
// The object starts with the copies of the class's inline functions and of the base's vf16, vf23 and vf24 (ARM),
// then its Thumb functions in the reverse of their order here.
// See docs/2026-12-10_object_ov003_0210abf0_notes.md. Names are placeholders except where the code shows what a thing
// is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "menus/ui_nodes.h"
#include "name_table.h"
#include "lua_ref.h"
#include "lua_script.h"
#include "script_loader.h"
#include "menus/text_table.h"
#include "brightness_fade.h"
#include "state_machine.h"
#include "visual2d_map.h"

#include <nitro/code32.h>
#include "scrolling_text_base.h"

// ---- the unit ----

// REVISIT: fadingOut is set by onScrolledToEnd and cleared when update leaves.
// EVIDENCE: CreditsScreen: screen 0x53, the options' "OptionsCreditsButton": top "FrontEnd/Screen/CreditsTopBG",
//   bottom "FrontEnd/Screen/CreditsBottomBG", its texts from the script "config/credits" (table "credits"), on
//   ScrollingTextScreen. Was Unk_ov003_0210af94.
struct CreditsScreen : ScrollingTextScreen {
    u8 fadingOut;  // EVIDENCE: set by onScrolledToEnd (brightnessFadeToWhite); update waits for the fade, then goes to backScreen and clears it. Was unk_88.

    CreditsScreen();
    virtual ~CreditsScreen();
    virtual int vf26() { return 0; }
    virtual s32 backScreen() { return prevScreen; }
    virtual const char* topBackground() { return "FrontEnd/Screen/CreditsTopBG"; }
    virtual const char* overlayBackground() { return "FrontEnd/Screen/TileMapOverlayBG"; }
    virtual const char* bottomBackground() { return "FrontEnd/Screen/CreditsBottomBG"; }
    virtual const char* spriteCells() { return "FE/Cell/FrontEnd"; }
    virtual const char* vf22() { return "CreditsTitle"; }
    virtual void update(int frames);
    virtual void makeTexts(std::vector<MenuNodeLink>* texts);
    virtual void onScrolledToEnd();
};

#include <nitro/codereset.h>

// REVISIT: a counted pointer to a text node, as Ptr<MenuNode> but released as MenuNodeSelectedPtr is (the count
// decremented through the slot read again, tested through the value read before), as makeTexts's ROM has it; makeTexts passes
// it to push_back as the Ptr it is laid out as. With Ptr the release uses one register. What the original had
// is not known.
// EVIDENCE: a counted pointer to a text node (MenuNode*, addRef / release). Was Unk_ov003_0210abf0_Text.
struct TextNodeRef {
    MenuNode* ptr;
    TextNodeRef(MenuNode* ptr_) : ptr(ptr_) {
        if (ptr != 0) {
            PtrAddRef(ptr);
        }
    }
    ~TextNodeRef() {
        if (ptr != 0) {
            PtrRelease(ptr, (RefCounted**)&ptr);
        }
    }
    MenuNode* operator->() const { return ptr; }
};

extern "C" TextNode* makeText(UiFactory* self, const char* text, fx32 x, fx32 y, int font, s32 halign,
                                       s32 valign, fx32 width);

CreditsScreen::CreditsScreen() : ScrollingTextScreen(0x53), fadingOut(0) {}

CreditsScreen::~CreditsScreen() {}

void CreditsScreen::update(int frames) {
    if (fadingOut != 0) {
        if (brightnessFade->fading == 0) {
            StateMachine* stateMachine_ = stateMachine;
            stateMachine_->setNextState(backScreen());
            fadingOut = 0;
        }
    } else {
        FrontEndScreen::update(frames);
    }
}

void CreditsScreen::makeTexts(std::vector<MenuNodeLink>* texts) {
    UiFactory* uiFactory_ = uiFactory;
    TextTable* textTable_ = textTable;
    texts->reserve(320);
    fx32 y = FX32_CONST(352);
    LuaScriptPtr script = ScriptLoader::getInstance()->load(ScriptName("config/credits"));
    LuaRef credits = script->getGlobal("credits");
    for (LuaRef key = credits.first(); key.type != 0; key = credits.next(key)) {
        LuaRef line = credits.get(key);
        const char* str = line.getString(0);
        if (str == NULL || *str == '\0') {
            y += FX32_CONST(32);
            continue;
        }
        s32 isId = line.getNumber(1);
        s32 font = line.getNumber(2) >> FX32_SHIFT;
        if ((isId >> FX32_SHIFT) != 0) {
            str = textTableGetText(textTable_, textTableFindId(textTable_, str));
        }
        // REVISIT: the ROM reads the byte unsigned here (ldrb), signed in the test above.
        if (*(const u8*)str != 0) {
            TextNodeRef text = makeText(uiFactory_, str, FX32_CONST(128), y, font, 1, 0, FX32_CONST(252));
            texts->push_back(*(const MenuNodeLink*)&text);
            y += text->size.y + FX32_ONE;
        }
    }
}

void CreditsScreen::onScrolledToEnd() {
    brightnessFadeToWhite(brightnessFade, 0x3f, 0x3f, 0xf6);
    fadingOut = 1;
}

