// The editor UI's global and C functions (editorUi*, src/overlay2/ov002_editor_ui.cpp). Light: the classes are only
// named here (src/overlay2/ov002_editor_ui.h has EditorUi, and includes this file).
#ifndef OV002_EDITOR_UI_DECLS_H
#define OV002_EDITOR_UI_DECLS_H

#include <nitro/types.h>
#include <nitro/fx/fx.h>

struct EditorUi;
struct EditorFolder;
struct TrackPiece;
struct LuaScript;
struct FxVec2;
struct GeneralNames;
template <class T>
struct NameId;

extern "C" {
extern EditorUi* editorUi;

BOOL editorUiUpdate(EditorUi* ui, s32 dt);
void editorUiBlinkMeter(EditorUi* self, s32 frames);
void editorUiSetSliderLimit(EditorUi* self, fx32 sliderLimit);
BOOL editorUiIsOnPanel(EditorUi* self, s32 x, s32 y, BOOL a);
void editorUiBuild(EditorUi* ui);
void editorUiHide(EditorUi* self);
void editorUiHideTop(EditorUi* self);
void editorUiHideBottom(EditorUi* self);
void editorUiShow(EditorUi* ui, BOOL reload);
void editorUiDestroy(EditorUi* self);
void editorUiShowPieceMoveButtons(EditorUi* self, u8 pieceMoveButtonsShown);
void editorUiShowMode(EditorUi* self, s32 mode);
void editorUiEnableUndo(EditorUi* self, u8 inputEnabled);
void editorUiEnableRedo(EditorUi* self, u8 inputEnabled);
void editorUiUpdateMeter(EditorUi* self);
void editorUiOnPiecePlaced(EditorUi* self, TrackPiece* piece);
void editorUiOnPieceRemoved(EditorUi* self, TrackPiece* piece);
void editorUiLoadLayout(EditorUi* self);
EditorFolder* editorUiReadFolder(EditorUi* self, LuaScript* doc, const char* name);
void editorUiShowFolder(EditorUi* self, EditorFolder* folder, u8 show);
void editorUiOpenFolder(EditorUi* self, const NameId<GeneralNames>& name);
void editorUiSetTrackName(EditorUi* self, char* name);
void editorUiShowHelp(EditorUi* self, int help, int force);
void editorUiSetHelpIcon(EditorUi* self, s32 idx, u16 cell, const FxVec2* pos);
void editorUiShowToolbar(EditorUi* self, u8 show);
void editorUiShowMoveButtons(EditorUi* self, u8 moveButtonsShown);
}

#endif
