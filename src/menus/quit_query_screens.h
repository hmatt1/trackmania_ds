// QuitSaveQueryScreen (src/menus/quit_save_query_screen.cpp, state 0x6b) and QuitQueryScreen
// (src/menus/quit_query_screen.cpp, state 0x6c): the track editor's two quit queries, whose answer TrackEditor reads
// (src/editor/track_editor.cpp). Their destructors are inline (ARM in the ROM): the two .cpp files include this after
// nitro/code32.h.
#ifndef QUIT_QUERY_SCREENS_H
#define QUIT_QUERY_SCREENS_H

#include "menus/menu_screen.h"

// EVIDENCE: the track editor's quit query (state 0x6b, "ExitConfirm" with "YesButtonText" / "NoButtonText"):
//   TrackEditor::quit comes here when the track is modified; answer 0 saves then quits (0x71, then state 5),
//   1 quits (state 5), 2 (B) goes back to the editor (src/editor/track_editor.cpp).
//   Was Unk_020c59d4.
struct QuitSaveQueryScreen : MenuScreen {
    s32 answer;  // EVIDENCE: the item chosen (onItemChosen), 2 for B (onBack); TrackEditor reads it. Was unk_B4.

    QuitSaveQueryScreen();
    // NOTE: inline for the order of its copies (D1, D0 at the start of the object):
    // docs/2026-11-30_mwcc_compiler_behaviour.md, "Copies of a vtable's inline functions".
    virtual ~QuitSaveQueryScreen() {}
    virtual void enter(int prevState);
    virtual void update(int frames);
    virtual BOOL onItemChosen(u32 itemIndex);
    virtual BOOL onBack();
    virtual void makeItems(MenuItems* items, MenuItemLayout* layout_);
    virtual const char* topScreenCells();
    virtual void makeMenus(Ptr<Menu> titleMenu_, Ptr<Menu> itemMenu_);
};

// EVIDENCE: the track editor's quit query (state 0x6c, "QueryClearAll" with "NoButtonText" / "YesButtonText"):
//   TrackEditor::quit comes here when there is nothing to save; answer 1 (yes) quits (state 5), 0 and 2 (B) go back
//   to the editor (src/editor/track_editor.cpp).
//   Was Unk_020d0d7c.
struct QuitQueryScreen : MenuScreen {
    s32 answer;  // EVIDENCE: the item chosen (onItemChosen), 2 for B (onBack); TrackEditor reads it. Was unk_B4.

    QuitQueryScreen();
    // NOTE: inline for the order of its copies (D1, D0 at the start of the object):
    // docs/2026-11-30_mwcc_compiler_behaviour.md, "Copies of a vtable's inline functions".
    virtual ~QuitQueryScreen() {}
    virtual void enter(int prevState);
    virtual void update(int frames);
    virtual BOOL onItemChosen(u32 itemIndex);
    virtual BOOL onBack();
    virtual void makeItems(MenuItems* items, MenuItemLayout* layout_);
    virtual const char* topScreenCells();
    virtual void makeMenus(Ptr<Menu> titleMenu_, Ptr<Menu> itemMenu_);
};

#endif
