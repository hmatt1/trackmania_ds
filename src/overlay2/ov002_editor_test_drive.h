// EditorTestDrive: one of overlay 2's classes on RaceState (index 0x98; constructors 0x0212426c C1 and
// 0x021242c0 C2, destructors 0x02124204 D2, 0x02124224 D0, 0x0212424c D1, vtable 0x0212dcd0; its code is
// src/overlay2/ov002_editor_test_drive.cpp). The track editor (TrackEditor, 0x020986dc) creates it or, in a puzzle, the derived
// PuzzleTestDrive (src/race/puzzle_test_drive.cpp) as its testDrive. Its fields start in
// RaceState's tail padding (0x46). enter and vf7 are empty inlines whose copies the ROM has at 0x020b1070 and
// 0x020b1074; canRestart (returns restartAllowed) is 0x020986fc. No instruction-mode pragmas: the including file chooses.
#ifndef UNK_OV002_0212426C_H
#define UNK_OV002_0212426C_H

#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "race_state.h"

// EVIDENCE: TrackEditor's (src/editor/track_editor.cpp) test drive of the track being built: it starts the car at the
//   placed piece or the track's start (editorTestDriveSetStart), START either opens the pause screen (0x50) or goes
//   back to the editor, and at the finish it goes to EditorTestResultScreen (0x2d). TrackEditor::enter makes this
//   class when !isPuzzle (the free editor) and the derived PuzzleTestDrive (src/race/puzzle_test_drive.cpp) in a puzzle.
//   Was Unk_ov002_0212426c, then PuzzleTestDrive.
struct EditorTestDrive : RaceState {
    EditorTestDrive();
    virtual ~EditorTestDrive();
    virtual void enter(int prevState) {}
    virtual void update(int frames);
    virtual void leave(int nextState);
    virtual void vf7() {}
    virtual void restart(BOOL toStart);
    virtual void onFinishLine(int unused);
    virtual void onCheckpoint(int pieceIndex, int checkpointNumber);
    virtual BOOL canRestart();
    virtual void startTestDrive();

    u8 backToEditor;  // set: the drive is over, back to the editor. EVIDENCE: written by update when START ends a
                      //   drive from a piece, and by TrackEditor (src/editor/track_editor.cpp) back from 0x50/0x56 with
                      //   endTestDrive, from PuzzleResultScreen 0x2c and from EditorTestResultScreen 0x2d (cleared
                      //   when 0x2c ends a replay); TrackEditor's update stops testDriving when it is set. Was unk_46,
                      //   then restarted (a wrong name: nothing restarts).
    u8 endHandled;  // set: the end of the race was handled. EVIDENCE: update stops the player once. Was unk_47.
    u8 hasStart;    // set: startPos holds a place to start from (editorTestDriveSetStart). EVIDENCE: restart drops
                    //   the car there. Was unk_48.
    VecFx32 startPos;  // EVIDENCE: the start place given by editorTestDriveSetStart, set onto the track. Was unk_4C.
    u8 startDir;    // the direction to start in. EVIDENCE: passed to setRespawnPoint with startPos. Was unk_58.
    u8 fullRun;     // EVIDENCE: set by TrackEditor for a run from the track's start (no start place): then the laps
                    //   come from the track, checkpoints and the finish count, START opens the pause screen and the
                    //   finish ends it. Clear: a drive from a placed piece. Was unk_59.
};

// REVISIT: main calls these two by address (src/editor/track_editor.cpp); C linkage kept.
extern "C" {
void editorTestDriveSetPieces(EditorTestDrive* self);
void editorTestDriveSetStart(EditorTestDrive* self, int hasStart, VecFx32* pos, u8 rot);
}

#endif
