// Overlay 3's class ScrollingTextScreen (vtable 0x02124100, 26 slots): a screen of texts that scroll up (the credits,
// src/overlay3/credits.cpp, derive from it). Its own functions are src/overlay3/scrolling_text_base.cpp; its inline
// destructor's and vf25's ARM copies are there, vf16's, vf23's and vf24's in the credits' object, which needs them
// first. Include it inside a code32 block (the inline functions are ARM code), after "unk_0208a960.h",
// as src/overlay3/front_end_screen.h.
// Names are placeholders except where the code shows what a thing is.
#ifndef SCROLLING_TEXT_BASE_H
#define SCROLLING_TEXT_BASE_H

#include <nitro/types.h>
#include <vector>

#include "front_end_screen.h"

struct Visual2dMap;

// constructor 0x0210c048 (its argument is the index, as GameState's).
// The fields' types are what the class's functions (src/overlay3/scrolling_text_base.cpp) and its inline destructor's copy show.
// EVIDENCE: ScrollingTextScreen: a front-end screen whose texts (makeTexts) scroll up, faster with up/down, with
//   optional arrows (showsArrows; onArrowUp/onArrowDown on nodes 1008/1009), onScrolledToEnd after the last text, and
//   back to backScreen on node 1001; the credits derive from it ("CreditsTopBG", "CreditsBottomBG",
//   "TileMapOverlayBG"). Slots (was vf15..vf25): makeTexts vf15, showsArrows vf16, backScreen vf17,
//   overlayBackground/topBackground/bottomBackground vf18/vf19/vf20 (BG layers 2, 3, 7), spriteCells vf21,
//   onArrowUp vf23, onArrowDown vf24, onScrolledToEnd vf25; makeTextTree was func_ov003_0210b300.
//   Was Unk_ov003_0210c048.
// NOTE: vf22 (the credits return "CreditsTitle") is called by nothing.
struct ScrollingTextScreen : FrontEndScreen {
    // REVISIT: nothing here or in the credits sets it; while set, updateScreen makes the texts again once the fade is done.
    u8 unk_58;
    // EVIDENCE: how far the texts have scrolled: updateScreen moves it (faster with up/down), passes it to
    //   textTree->scrollTo and puts it back to 0 after the last text. Was unk_5C.
    fx32 scrollY;
    // EVIDENCE: the graphics manager's getDisplayMode before enter set mode 4; leave puts it back (-1: none). Was unk_60, then
    //   prevDisplayMode.
    s32 savedDisplayMode;
    Ptr<MenuNode> upArrow;  // EVIDENCE: makeMenus' button node 1008 (onArrowUp), if showsArrows. Was unk_64.
    Ptr<MenuNode> downArrow;  // EVIDENCE: the button node 1009 (onArrowDown). Was unk_68.
    RefPtr<Visual2dMap> overlayMap;  // EVIDENCE: the Visual2dMap of overlayBackground() on BG layer 2. Was unk_6C.
    RefPtr<Visual2dMap> topMap;  // EVIDENCE: the Visual2dMap of topBackground() on BG layer 3. Was unk_70.
    RefPtr<Visual2dMap> bottomMap;  // EVIDENCE: the Visual2dMap of bottomBackground() on BG layer 7. Was unk_74.
    // EVIDENCE: the texts makeTexts makes; updateScreen adds those scrolled into view to textTree. Was unk_78.
    std::vector<MenuNodeLink> textNodes;
    Ptr<Menu> textTree;  // EVIDENCE: the tree of the texts in view (makeTextTree; scrollTo). Was unk_84.

    ScrollingTextScreen(u32 index_);
    ~ScrollingTextScreen() {}
    virtual void enter(int prevState);
    virtual void leave(int nextState);
    virtual void updateScreen(int frames);
    virtual void makeMenus(Ptr<Menu> titleMenu_, Ptr<Menu> itemMenu_);
    virtual void freeMenus(Ptr<Menu> titleMenu_, Ptr<Menu> itemMenu_);
    virtual void makeTexts(std::vector<MenuNodeLink>* texts) = 0;  // makes the texts
    virtual BOOL showsArrows() { return FALSE; }                         // the arrows are shown
    virtual s32 backScreen() = 0;                                       // the state to go back to (node 1001, vf7)
    virtual const char* overlayBackground() = 0;                               // the backgrounds' names
    virtual const char* topBackground() = 0;
    virtual const char* bottomBackground() = 0;
    virtual const char* spriteCells() = 0;                               // the cells' name (enter's and vf7's sprites)
    virtual const char* vf22() = 0;
    virtual void onArrowUp() {}  // the up arrow (node 1008) was chosen
    virtual void onArrowDown() {}  // the down arrow (node 1009)
    virtual void onScrolledToEnd() {}  // scrolled past the last text

    void makeTextTree();  // makes the texts again and the tree of those in view
};

#endif
