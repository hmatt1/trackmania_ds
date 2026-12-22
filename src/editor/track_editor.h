// TrackEditor: the track editor (state 0x56), derived from RaceState. Its functions are src/editor/track_editor.cpp's
// (which says what it is); EditorGridOverlay, the pause and result screens and RaceTrack read its fields.
#ifndef TRACK_EDITOR_H
#define TRACK_EDITOR_H

#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "ref_counted.h"
#include "fx_vec3.h"
#include "race_state.h"

struct EditorTestDrive;
struct RoadPainter;
struct TrackPiece;
struct EditorGridOverlay;
struct Visual;

// EVIDENCE: the track editor (state 0x56), for the free editor and the puzzles both. Batch 8 named it PuzzleMode
//   from "puz/%s/%d"; the code shows more: enter loads a puzzle ("puz/%s/%d", when raceSetup->mode is 7: isPuzzle,
//   pieces marked fixed), the empty template "tracks/prebuild%d" (trackNumber < 0) or a saved track (loadTrack,
//   SavedTracks::readTrack), creates EditorUi/EditorGrid and sets editorUi->editor = this; EditorUi's button ids drive
//   its methods (7 draw, 8 delete, 9 select, 10 grid, 11/12 undo/redo, 16 save, 17 load, 18/19 test, 27..34 the piece
//   buttons); it saves (saveTrack, SavedTracks::storeTrack) and goes to the save/load screens 0x71/0x70. The test
//   drive runs in testDrive (overlay 2's EditorTestDrive, or PuzzleTestDrive in a puzzle). Was Unk_0209d25c, then
//   PuzzleMode.
struct TrackEditor : RaceState {
    s32 unk_48;  // NOTE: 0 from the constructor; nothing in the ROM's editor code reads it
    fx32 unk_4C;  // NOTE: 0x1000 from the constructor; nothing reads it
    s32 unk_50;  // NOTE: 0 from the constructor; nothing reads it
    EditorTestDrive* testDrive;  // EVIDENCE: EditorTestDrive / PuzzleTestDrive made in enter; update runs it while testDriving. Was unk_54.
    RoadPainter* roadPainter;  // EVIDENCE: the RoadPainter the draw mode (0) paints with (roadPainterPaint). Was unk_58.
    fx32 zoom;  // EVIDENCE: the camera's distance (updateCamera); setZoom from the EditorUi zoom slider. Was unk_5C.
    fx32 cursorHeight;  // EVIDENCE: cursor.y + 0xc000 (0xc000 at the start), +-0x8000 per level with cursor.y in moveUp/moveDown/liftSelectedPiece; Workbench session 20261217-142304 f10723-f11027: L+up/down 0x14000, 0x1c000, 0x24000; read by nothing here. Was unk_60.
    s32 cameraYaw;  // EVIDENCE: updateCamera's MTX_RotY43 angle; dragging with key [10] held changes it. Was unk_64.
    s32 cameraPitch;  // EVIDENCE: updateCamera's MTX_RotX43 angle (kept in -0x7ff..0x800). Was unk_68.
    s32 testDriveCamera;  // EVIDENCE: the camera toggleTestDrive fades to (cameraManagerFadeTo), from the profile's choice for the environment. Was unk_6C.
    FxVec3 cameraTarget;  // EVIDENCE: the look-at target of updateCamera (mtxLookAt). Was unk_70.
    FxVec3 unk_7C;  // NOTE: cameraTarget's start copied in the constructor; nothing reads it
    s32 lastTouchX;  // EVIDENCE: the last touch point (0x7fffffff when released); touchToGrid's screen x. Was unk_88.
    s32 lastTouchY;  // EVIDENCE: see lastTouchX. Was unk_8C.
    FxVec3 forward;  // EVIDENCE: (0, 0, 1) turned by cameraYaw (updateCamera); the d-pad moves cameraTarget along it. Was unk_90.
    FxVec3 cursor;  // EVIDENCE: the grid place being edited (touchToGrid, the box of EditorGridOverlay, a new piece's place). Was unk_9C.
    s32 editMode;  // EVIDENCE: setEditMode: 0 draw (road painter), 1 place, 2 delete, 3 select; 4 before the first. Was unk_A8.
    u8 savedCamera[0xdc - 0xac];  // EVIDENCE: the camera matrix kept by toggleTestDrive and put back after the drive. Was unk_AC.
    u8 gridShown;  // EVIDENCE: toggleGrid / key [7] flip it into gridOverlay->showGrid. Was unk_DC.
    u8 unk_DD;  // NOTE: cleared by the constructor and enter; nothing reads it
    s32 shoulderKeyMode;  // EVIDENCE: handleInput: 3 (newPiece or selectedPiece) or 4 (none) while key [10] (L in control scheme 0, R in scheme 1, editorKeys) is held, else 0; then [0]/[1] call moveDown/moveUp, 3 also lets [2]/[3] rotatePiece, 0 moves the camera; Workbench session 20261217-142304 f10718-f10999: 4 on L+up/down, 3 on L+left/right with a piece. Was unk_E0, then lKeyMode.
    u8 isPuzzle;  // EVIDENCE: raceSetup->mode == 7 (enter); loads "puz/%s/%d", forbids covering fixed pieces. Was unk_E4.
    u8 testDriving;  // EVIDENCE: toggled by toggleTestDrive; update runs testDrive while set; PauseScreen reads it. Was unk_E5.
    u8 endTestDrive;  // EVIDENCE: set by PauseScreen's and PuzzleResultScreen's "back to the editor"; update ends the drive. Was unk_E6.
    u8 placingTestStart;  // EVIDENCE: pickTestStart (button 18) sets it; the piece then placed is the test drive's start (toggleTestDrive). Was unk_E7.
    u8 dragging;  // EVIDENCE: set while the selected piece follows the stylus in mode 3, cleared on release. Was unk_E8.
    FxVec3 grabOffset;  // EVIDENCE: the held piece's offset from cursor (trackPieceSetPosition(cursor - grabOffset)). Was unk_EC.
    u8 quitAfterSave;  // EVIDENCE: the quit query's "save" (state 0x6b answer 0): after the save screen 0x71, go to state 5. Was unk_F8.
    u8 loadAfterSave;  // EVIDENCE: the load query's "save" (state 0x6f answer 0): after the save screen, go to the load screen 0x70. Was unk_F9.
    u8 fading;  // EVIDENCE: fadeToState sets it; update waits for the fade, then switches to nextState. Was unk_FA.
    u8 hideTop;  // EVIDENCE: fadeToState's a: fade the top screen and editorUiHideTop. Was unk_FB.
    u8 hideBottom;  // EVIDENCE: fadeToState's b: fade the bottom screen and editorUiHideBottom. Was unk_FC.
    s32 nextState;  // EVIDENCE: the state fadeToState switches to once faded (stateMachine->setNextState). Was unk_100.
    TrackPiece* newPiece;  // EVIDENCE: the piece being placed (takePiece makes it, placeNewPiece adds it to the grid). Was unk_104.
    TrackPiece* selectedPiece;  // EVIDENCE: the piece chosen in select mode (moved, rotated, lifted; commitMove). Was unk_108.
    TrackPiece* hoverPiece;  // EVIDENCE: the piece under the stylus in select mode (pickPiece) until released. Was unk_10C.
    VecFx32 selectedFromPos;  // EVIDENCE: selectedPiece's place when chosen; trackPiecePlace puts it back if commitMove fails. Was unk_110.
    u8 selectedFromRot;  // EVIDENCE: selectedPiece's rotation when chosen (see selectedFromPos). Was unk_11C.
    u8 unk_11D;  // NOTE: cleared by the constructor and enter; nothing reads it
    u8 controlScheme;  // EVIDENCE: the profile's control setting, as EditorUi::controlScheme; picks the row of editorKeys. Was unk_11E.
    u8 wasTouching;  // EVIDENCE: inputDevice->isTouching() of the last frame (handleInput). Was unk_11F.
    s32 moveSoundTimer;  // EVIDENCE: frames since the move sound; the sound plays again at 5 or more. Was unk_120.
    u8 modified;  // EVIDENCE: set by every change to the grid, cleared by saveTrack/loadTrack; quit and load ask to save while set. Was unk_124.
    RefPtr<EditorGridOverlay> gridOverlay;  // EVIDENCE: the EditorGridOverlay made in enter (box, grid lines). Was unk_128.
    RefPtr<Visual> overlayParticle;  // EVIDENCE: the VisualParticle that draws gridOverlay (its system). Was unk_12C.

    TrackEditor();
    virtual ~TrackEditor();
    virtual void enter(int prevState);
    virtual void update(int frames);
    virtual void leave(int nextState_);
    virtual void unload(u32 flags);
    virtual void restart(BOOL toStart);
    virtual void onFinishLine(int unused);
    virtual void onCheckpoint(int pieceIndex, int checkpointNumber);
    virtual BOOL canRestart();

    void handleInput(u32 frames);
    TrackPiece* pickPiece();
    void lookAtPiece();
    BOOL placeNewPiece(TrackPiece* piece);
    void touchToGrid(fx32 height, s32* outX, s32* outZ);
    void rotatePiece(int dir);
    BOOL liftSelectedPiece(int up);
    BOOL moveUp();
    BOOL moveDown();
    BOOL commitMove();
    void updateCamera(int withZoomLimit);
    void updateZoomLimit(MtxFx43* cameraMatrix);
    void onUndo();
    void onRedo();
    void toggleGrid();
    void centerCamera();
    void pickTestStart();
    void toggleTestDrive();
    void syncRaceTrack();
    void quit();
    // NOTE: no parameter: its one caller (src/overlay2/ov002_editor_ui.cpp) sets up no argument (r1 is whatever it
    //   holds) and the body reads none; it was declared with an int unused until 2026-12-21.
    void openLoadScreen();
    void fadeToState(s32 next_, BOOL hideTop_, BOOL hideBottom_);
    void saveTrack(s32 slot, BOOL showSaveScreen);
    void loadTrack(s32 slot);
    void setZoom(fx32 zoom_, int withZoomLimit);
    void setEditMode(int mode);
    void checkTrack();
    void takePiece(u32 id, BOOL keep);
    BOOL fitsGrid(s32 x, s32 y);
    void makeDefaultName();

    // REVISIT: fadeToState's body, which enter has inline (enter comes before it in the source); a placeholder name.
    //   Defined (inline) in src/editor/track_editor.cpp.
    inline void next(s32 nextState_, BOOL hideTop_, BOOL hideBottom_);
};

#endif
