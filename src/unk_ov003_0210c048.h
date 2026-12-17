// Overlay 3's class ScrollingTextScreen (vtable 0x02124100, 26 slots): a screen of texts that scroll up (the credits,
// src/unk_ov003_0210abf0.cpp, derive from it). Its own functions are src/unk_ov003_0210afb4.cpp; its inline
// destructor's and vf25's ARM copies are there, vf16's, vf23's and vf24's in the credits' object, which needs them
// first. Include it inside a code32 block (the inline functions are ARM code), after "unk_0208a960.h",
// as src/unk_ov003_0211fbb0.h.
// Names are placeholders except where the code shows what a thing is.
#ifndef UNK_OV003_0210C048_H
#define UNK_OV003_0210C048_H

#include <nitro/types.h>
#include <vector>

#include "unk_ov003_0211fbb0.h"

struct Unk_02047bfc;

// constructor 0x0210c048 (its argument is the index, as GameState's).
// The fields' types are what the class's functions (src/unk_ov003_0210afb4.cpp) and its inline destructor's copy show.
// EVIDENCE: ScrollingTextScreen: a front-end screen whose texts (makeTexts) scroll up, faster with up/down, with
//   optional arrows (showsArrows; onArrowUp/onArrowDown on nodes 1008/1009), onScrolledToEnd after the last text, and
//   back to backScreen on node 1001; the credits derive from it ("CreditsTopBG", "CreditsBottomBG",
//   "TileMapOverlayBG"). Slots (was vf15..vf25): makeTexts vf15, showsArrows vf16, backScreen vf17,
//   overlayBackground/topBackground/bottomBackground vf18/vf19/vf20 (BG layers 2, 3, 7), spriteCells vf21,
//   onArrowUp vf23, onArrowDown vf24, onScrolledToEnd vf25; makeTextTree was func_ov003_0210b300.
//   Was Unk_ov003_0210c048.
// NOTE: vf22 (the credits return "CreditsTitle") is called by nothing.
struct ScrollingTextScreen : FrontEndScreen {
    // REVISIT: nothing here or in the credits sets it; while set, vf7 makes the texts again once the fade is done.
    u8 unk_58;
    fx32 unk_5C;                                // how far the texts have scrolled
    s32 unk_60;                                 // the graphics manager's mode before (vf3; -1 none)
    Unk_Ptr<Unk_0208e034> unk_64;               // the up and down arrows, nodes 1008 and 1009 (vf8, if vf16)
    Unk_Ptr<Unk_0208e034> unk_68;
    Unk_0203fb84_T<Unk_02047bfc> unk_6C;        // the backgrounds named by vf18, vf19 and vf20 (BG layers 2, 3, 7)
    Unk_0203fb84_T<Unk_02047bfc> unk_70;
    Unk_0203fb84_T<Unk_02047bfc> unk_74;
    std::vector<Unk_0208e034_Link> unk_78;      // the texts vf15 makes
    Unk_Ptr<Unk_02090a08> unk_84;               // the texts' tree (0x0210b300)

    ScrollingTextScreen(u32 index);
    ~ScrollingTextScreen() {}
    virtual void enter(int arg);
    virtual void leave(int arg);
    virtual void updateScreen(int arg);
    virtual void makeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b);
    virtual void freeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b);
    virtual void makeTexts(std::vector<Unk_0208e034_Link>* texts) = 0;  // makes the texts
    virtual BOOL showsArrows() { return FALSE; }                         // the arrows are shown
    virtual s32 backScreen() = 0;                                       // the state to go back to (node 1001, vf7)
    virtual const char* overlayBackground() = 0;                               // the backgrounds' names
    virtual const char* topBackground() = 0;
    virtual const char* bottomBackground() = 0;
    virtual const char* spriteCells() = 0;                               // the cells' name (vf3's and vf7's sprites)
    virtual const char* vf22() = 0;
    virtual void onArrowUp() {}  // the up arrow (node 1008) was chosen
    virtual void onArrowDown() {}  // the down arrow (node 1009)
    virtual void onScrolledToEnd() {}  // scrolled past the last text

    void makeTextTree();  // makes the texts again and the tree of those in view
};

#endif
