// EditorUi (editorUi, 0x154 bytes): the track editor's two screens of menus, help texts and buttons.
// src/overlay2/ov002_editor_ui.cpp has its functions (editorUi*) and says what it is. src/editor/track_editor.cpp keeps
// a view of its own (it reads touchMenu's root, which needs the whole of src/menus/ui_nodes.h).
#ifndef OV002_EDITOR_UI_H
#define OV002_EDITOR_UI_H

#include <nitro/types.h>
#include <nitro/fx/fx.h>
#include <vector>

#include "ref_counted.h"
#include "menus/ui_ptr.h"

struct TrackEditor;
struct Layer;
struct Menu;
struct MenuNode;
struct TextNode;
struct Visual2dMap;
struct EditorFolder;

// EVIDENCE: the track editor's screens: builds "Editor/cell/EditorTop", "editor/screen/ContextSensitiveTopBG",
//   "editor/screen/EditorBottomBG", the pieces bar from "screens/%s/TrackPieceLayout" ("Editor/cell/StadiumBlocks",
//   ...), the help texts "HelpCameraTitle".."HelpPuzzle2" and the touch screen's buttons; TrackEditor (the editor,
//   src/editor/track_editor.cpp) creates it at data_ov002_0212e240 and calls editorUiUpdate every frame. Was
//   Unk_ov002_0212e240.
struct EditorUi {
    TrackEditor* editor;  // EVIDENCE: TrackEditor::enter sets it to `this`; the buttons call its methods. Was unk_000.
    RefPtr<Layer> layer;  // EVIDENCE: the Layer the menus and backgrounds go on. Was unk_004.
    Ptr<Menu> touchMenu;  // EVIDENCE: Menu(layer, 0) holding every button; update() gives the button id. Was unk_008.
    Ptr<Menu> topMenu;    // EVIDENCE: Menu(layer, 1) holding the help texts and icons. Was unk_00C.
    RefPtr<Visual2dMap> bottomBg;  // EVIDENCE: "editor/screen/EditorBottomBG". Was unk_010.
    s32 deleteButtonId;  // EVIDENCE: button id 8 (mode 2, "HelpDeleteTitle"), editorUiShowMode. Was unk_014.
    s32 drawButtonId;    // EVIDENCE: button id 7 (mode 0, "HelpFreedrawTitle"), editorUiShowMode. Was unk_018.
    s32 selectButtonId;  // EVIDENCE: button id 9 (mode 3, "HelpSelectTitle"), editorUiShowMode. Was unk_01C.
    s32 undoButtonId;    // EVIDENCE: button id 11 calls editorGridUndo; editorUiEnableUndo. Was unk_020.
    s32 redoButtonId;    // EVIDENCE: button id 12 calls editorGridRedo; editorUiEnableRedo. Was unk_024.
    s32 upButtonId;      // EVIDENCE: button id 6 opens the folder's parent; disabled in the top folder. Was unk_028.
    Ptr<MenuNode> zoomSlider;  // EVIDENCE: button id 14, dragged in y; sets TrackEditor::zoom (40..150), then the camera. Was unk_02C.
    u8 sliderHeld;       // EVIDENCE: set on id 14, cleared when the touch ends. Was unk_030.
    u8 unk_031[3];
    s32 sliderGrab;      // EVIDENCE: the slider's y minus the touch's y when grabbed. Was unk_034.
    fx32 sliderLimit;    // EVIDENCE: the slider's lowest y is 61 + sliderLimit * 41 (editorUiSetSliderLimit sets it). Was unk_038.
    u8 controlScheme;    // EVIDENCE: the row of editorKeys and of the help icons; from the profile's rightHanded. Was unk_03C.
    u8 pieceMoveButtonsShown;  // EVIDENCE: editorUiShowPieceMoveButtons. Was unk_03D, then cameraButtonsShown.
    u8 unk_03E[2];
    RefPtr<Visual2dMap> topBg;  // EVIDENCE: "editor/screen/ContextSensitiveTopBG". Was unk_040.
    Ptr<MenuNode> helpIcons[7];      // EVIDENCE: editorUiSetHelpIcon(idx >= 0). Was unk_044.
    TextNode* helpTitle;                 // EVIDENCE: editorUiShowHelp sets "Help...Title". Was unk_060.
    Ptr<MenuNode> helpTitleIcon;     // EVIDENCE: editorUiSetHelpIcon(-1). Was unk_064.
    TextNode* helpLines[3];              // EVIDENCE: "Help...1".."Help...3". Was unk_068.
    s32 helpId;          // EVIDENCE: the help shown (editorUiShowHelp's argument). Was unk_074.
    s32 helpTimer;       // EVIDENCE: 600 frames, then the camera help (21) again. Was unk_078.
    s32 toolbarTimer;    // EVIDENCE: 600 frames, then editorUiShowToolbar(0). Was unk_07C.
    Ptr<MenuNode> meter;  // EVIDENCE: its cell is meterLevel, blinking to 0 when editorGridIsFull. Was unk_080.
    s32 meterBlinkTimer;      // EVIDENCE: editorUiBlinkMeter (30 frames off, 30 on). Was unk_084.
    Ptr<MenuNode> lockIcons[5];  // EVIDENCE: shown over a piece button when isBlockLocked. Was unk_088.
    TextNode* pieceCountText;  // EVIDENCE: "%d" of EditorGrid::pieceCount (editorUiUpdateMeter). Was unk_09C.
    Ptr<MenuNode> pieceMoveButtons[4];  // EVIDENCE: ids 27/28 lift (TrackEditor::liftSelectedPiece), 29/30 turn
                                            //   (rotatePiece) the selected piece. Was unk_0A0, then cameraButtons.
    Ptr<MenuNode> pieceButtons[5];   // EVIDENCE: "Editor/cell/StadiumBlocks".. cells, ids 0..4. Was unk_0B0.
    Ptr<MenuNode> folderButtons[5];  // EVIDENCE: "Editor/cell/StadiumFolders".. cells. Was unk_0C4.
    Ptr<MenuNode> pieceCursor;       // EVIDENCE: moved to the chosen piece button's x. Was unk_0D8.
    Ptr<MenuNode> scrollRightButton; // EVIDENCE: id 32, scroll++. Was unk_0DC.
    Ptr<MenuNode> scrollLeftButton;  // EVIDENCE: id 31, scroll--. Was unk_0E0.
    s32 toolbarCount;                    // EVIDENCE: the number of toolbarButtons. Was unk_0E4.
    Ptr<MenuNode> toolbarButtons[6]; // EVIDENCE: slid in/out by editorUiShowToolbar (ids 20, 16, 17, 13, 5, 35). Was unk_0E8.
    Ptr<MenuNode> toolbarTab;        // EVIDENCE: id 35 toggles the toolbar. Was unk_100.
    u8 toolbarMoving;    // EVIDENCE: set by editorUiShowToolbar until the buttons stop moving. Was unk_104.
    u8 toolbarShown;     // EVIDENCE: editorUiShowToolbar's argument. Was unk_105.
    u8 unk_106[2];
    Ptr<MenuNode> moveUpButton;  // EVIDENCE: button id 33, which calls TrackEditor::moveUp (at piece move button 27's place). Was unk_108.
    Ptr<MenuNode> moveDownButton;  // EVIDENCE: button id 34, which calls TrackEditor::moveDown (at button 28's place). Was unk_10C.
    u8 moveButtonsShown;  // EVIDENCE: moveUpButton/moveDownButton shown (editorUiShowMoveButtons sets both and it; hidden with it cleared). Was unk_110.
    u8 unk_111[3];
    s32 meterLevel;      // EVIDENCE: max of the piece count (of 126) and the two costs, 0..10. Was unk_114.
    TextNode* stockTexts[5];  // EVIDENCE: puzzle mode: "%d" of EditorFolder::stock. Was unk_118.
    s32 selectedPiece;   // EVIDENCE: the piece id chosen on the pieces bar (0: none); TrackEditor places it. Was unk_12C.
    u8 buttonTouched;  // EVIDENCE: set when a touch pressed a button (editorUiUpdate); while that touch lasts editorUiUpdate keeps the input from TrackEditor, cleared on release. Was unk_130.
    u8 unk_131[3];
    std::vector<EditorFolder*> folders;  // EVIDENCE: every folder editorUiReadFolder made. Was unk_134.
    EditorFolder* currentFolder;  // EVIDENCE: the folder shown (editorUiOpenFolder). Was unk_140.
    u32 unk_144;
    u8 clearAllConfirmed;  // EVIDENCE: "QueryClearAll" screen (src/menus/clear_all_query_screen.cpp) sets it to its yes. Was unk_148.
    u8 trackValid;         // EVIDENCE: the track check screen (src/menus/track_check_screen.cpp) sets it when the track passes. Was unk_149.
    u8 unk_14A[2];
    s32 saveSlot;  // EVIDENCE: "CustomDataSaveTrackTitle" screen (src/menus/save_track_screen.cpp) sets the slot chosen. Was unk_14C.
    s32 loadSlot;  // EVIDENCE: "CustomDataLoadTrackTitle" screen (src/menus/load_track_screen.cpp) sets the slot chosen. Was unk_150.

    EditorUi();
    ~EditorUi();
};

#include "ov002_editor_ui_decls.h"

#endif
