// RaceTrack (raceTrack, 0x24c4 bytes): overlay 2's race object. src/overlay2/ov002_race_track.cpp has its functions
// (raceTrack*, C linkage) and says what it is.
#ifndef OV002_RACE_TRACK_H
#define OV002_RACE_TRACK_H

#include <nitro/types.h>

#include "save_tables.h"

struct RaceState;
struct TrackPiece;

// EVIDENCE: the track being raced and its race: raceTrackLoad loads the track's pieces ("%s/%s/%d", "pla/%s/%d" or a
//   saved one), raceTrackFillGrid puts them in a 20x20x20 grid, raceTrackMakeCheckpoints/MakeFinishLines make the
//   "cp%d" and "finish" triggers, whose parts call raceTrackOnCheckpoint/OnFinishLine, which pass them on to the race
//   state (RaceState::onCheckpoint/onFinishLine); updateRace calls raceTrackUpdate every frame and raceTrackRestart on
//   the restart keys. Was Unk_ov002_0212e598.
struct RaceTrack {
    fx32 detailRangeSq;  // EVIDENCE: raceTrackUpdateDetail: a piece within this squared distance gets detail level 0 (full model), outside it level 1 and a place in farCullPieces; 0x2000 at a reset; over the polygon budget it shrinks by 0x1000 (min 0x1000) once farCullCount is at its maximum, under it it grows by 0x1000 (max 0x9000, then farCullCount drops). Was unk_0000 / unk_00.
    TrackInfo trackInfo;  // EVIDENCE: the track's header: trackLoaderLoadTrack/Unpack or SavedTracks::getInfo fill it in raceTrackLoad; lapCount comes from it. Was unk_0004.
    RaceState* state;  // EVIDENCE: the game's RaceState: raceTrackOnFinishLine/OnCheckpoint call its onFinishLine/onCheckpoint, raceTrackRestart its canRestart and restart. Was unk_0058 / unk_58.
    u32 pieceCount;  // EVIDENCE: the number of pieces raceTrackLoad takes from the track's list. Was unk_005C.
    TrackPiece* pieces[127];  // EVIDENCE: the track's pieces (raceTrackLoad, raceTrackSetPieces; deleted by the destructor). Was unk_0060.
    u8 grid[20][20][20];  // EVIDENCE: raceTrackFillGrid: each cell the index of the piece in it, [y][x][z], 0xff for none. Was unk_025C.
    TrackPiece* startPiece;  // EVIDENCE: the first piece that is a start (0x02106c90/0x02106bc0), found by raceTrackGetStart; raceTrackResetToStart puts the players there. Was unk_219C.
    TrackPiece* currentPiece;  // EVIDENCE: raceTrackUpdate: the piece under the car (raceTrackSetCurrentPiece's result). Was unk_21A0.
    u8 unk_21A4[0x23a0 - 0x21a4];
    TrackPiece* nearPieces[5];  // EVIDENCE: raceTrackSetCurrentPiece: the current piece and those within a cell of it (switched on with 0x02108b6c). Was unk_23A0.
    u8 maxDupIndex[127];  // EVIDENCE: per piece, the highest "%s%d_dup" collision variant raceTrackFillGrid gave it; trackLoaderListFiles lists the "_dup" files by it (src/network/network_file_transfer.cpp). Was unk_23B4.
    s32 farCullCount;  // EVIDENCE: raceTrackSetDetailLevels hides (detail level 3: neither model visible) the farthest farCullCount + 1 of farCullPieces (none when 0); raceTrackUpdateDetail raises it over the polygon budget (up to 4 or 7 by the track, maxFarCullCount) and lowers it under budget once detailRangeSq is at 0x9000. Was unk_2434, then maxDetailPieces.
    VecFx32 detailOrigin;  // EVIDENCE: where raceTrackUpdateDetail last measured from; it measures again past 0x8000 from it. Was unk_2438.
    TrackPiece* farCullPieces[9];  // EVIDENCE: raceTrackUpdateDetail adds only pieces outside detailRangeSq; raceTrackAddFarPiece (0x021147f8) keeps the nine FARTHEST (a new piece replaces a nearer one); raceTrackSetDetailLevels gives them level 2 (low model), hides the farthest farCullCount + 1 (level 3) and makes the next three low models translucent (0x02108330). Was unk_2444, then detailPieces.
    u32 farCullDistSq[9];  // EVIDENCE: farCullPieces' squared distances ((distSq + 0x800) >> 12 from raceTrackUpdateDetail), 0 for an empty slot. Was unk_2468, then detailDistances.
    u8 unk_248C;
    // EVIDENCE: while set raceTrackUpdate (modes 6/7) updates the detailed pieces around the camera, not the car,
    //   until the chosen camera's getWeight reaches 0xf33, then from the car once and clears it; the track's start and
    //   restart skip their detail update while it is set. TrackEditor::toggleTestDrive sets it when a test drive
    //   starts. Was unk_248D.
    u8 detailFollowsCamera;
    s32 loadError;  // EVIDENCE: raceTrackLoad stores the save's error and returns FALSE; updateRace shows it and leaves (state 0x55). Was unk_2490.
    u32 nextDetailPiece;  // EVIDENCE: the next piece raceTrackUpdateDetail looks at (8 a call, back to 0 at pieceCount). Was unk_2494.
    u8 checkpointCount;  // EVIDENCE: raceTrackMakeCheckpoints counts the "cp%d" triggers it makes (and the start when it is one). Was unk_2498.
    s32 lastCheckpointPiece;  // EVIDENCE: raceTrackOnCheckpoint stores the passed checkpoint's piece index; updateRace tests that piece's kind before a restart. Was unk_249C.
    u8 pauseAllowed;  // EVIDENCE: RaceState::update opens PauseScreen (state 0x50) on START only while it is set; NetworkRace::retire clears it, HotSeatRace sets it to !waitingForKey; 1 by default. Was unk_24A0.
    // EVIDENCE: 0 racing; 1 the replay behind the result screen (RaceResultScreen::startReplay, looped by QuickRace etc.),
    //   2 the replay chosen with "ViewReplayButton" (the result screens' leave); the result screens set 0 again. While 1
    //   raceTrackOnCheckpoint/OnFinishLine ignore the triggers, while not 0 no pause, countdown or rumble. Was unk_24A4.
    s32 replayMode;
    u8 unk_24A8;  // NOTE: raceTrackResetWithHud sets it; nothing reads or clears it (sessions 20261217-142025 f10800: 1 as the race loads; -143328: the constructor's 0)
    u8 multilap;  // EVIDENCE: lapCount != 1 (raceTrackLoad; TrackSettingsScreen and EditorTestDrive set it with lapCount). Was unk_24A9.
    s32 lapCount;  // EVIDENCE: raceTrackLoad sets it from the track record's first byte (1 by default); RaceState::restart sets lapsLeft from it. Was unk_24AC.
    s32 respawnCount;  // EVIDENCE: updateRace counts the respawns (respawnKey) with it, 0 on restartKey; the HUD shows it in RetriesPanel ("Retries", 0x020b7f84). Was unk_24B0.
    s32 followedPlayer;  // EVIDENCE: raceTrackSetFollowedPlayer/GetFollowedPlayer; < 0 means playerManager's local player; updateRace's camera follows it. Was unk_24B4.
    // EVIDENCE: updateRace: this key (0x400, PAD_BUTTON_X) calls raceTrackRestart(FALSE), back to the last checkpoint
    //   (RaceState::restart makes it a full restart while no checkpoint is passed). Was unk_24B8.
    //   Workbench session 20261217-122327: X pressed at f7552 -> updateRace's call at 0x01fffcb0 (this key's branch)
    //   -> raceTrackRestart at f7552/7553; no checkpoint passed yet, so the car went back to the start.
    s32 respawnKey;
    // EVIDENCE: updateRace: this key (0x800, PAD_BUTTON_Y) calls raceTrackRestart(TRUE), back to the start. Was unk_24BC.
    //   Workbench session 20261217-122327: Y pressed at f7563 -> updateRace's call at 0x01fffd3c (this key's branch).
    s32 restartKey;
    // EVIDENCE: updateRace: this key (0x100, PAD_BUTTON_R) plays the horn (carAudioPlayHorn). Was unk_24C0.
    //   Workbench session 20261217-122327: R pressed at f7528 -> carAudioPlayHorn from updateRace (0x01fffde4).
    s32 hornKey;

    RaceTrack();
    ~RaceTrack();
};

extern "C" {
// EVIDENCE: the one RaceTrack (src/core/in_game_mode.cpp makes it and loads the track with raceTrackLoad). Was
//   data_ov002_0212e598.
extern RaceTrack* raceTrack;

s32 raceTrackFindNeighboursOfKind(RaceTrack* self, TrackPiece* piece, u8* out);
void raceTrackMakeFinishLine(RaceTrack* self, TrackPiece* piece);
void raceTrackMakeCheckpoints(RaceTrack* self);
void raceTrackMakeFinishLines(RaceTrack* self);
s32 raceTrackCountFinishes(RaceTrack* self);
// u32: its caller (src/menus/track_check_screen.cpp) compares it unsigned (> 1).
u32 raceTrackCountStarts(RaceTrack* self);
TrackPiece* raceTrackGetStart(RaceTrack* self);
void raceTrackFillGrid(RaceTrack* self);
void raceTrackSetPieces(RaceTrack* self, TrackPiece** list, BOOL fill);
void raceTrackRestart(RaceTrack* self, BOOL toStart);
void raceTrackSetDetailLevels(RaceTrack* self);
void raceTrackAddFarPiece(RaceTrack* self, TrackPiece* piece, u32 distance);
void raceTrackUpdateDetail(RaceTrack* self, VecFx32* pos, BOOL reset);
TrackPiece* raceTrackGetPieceAt(RaceTrack* self, VecFx32* pos);
s32 raceTrackIndexOf(RaceTrack* self, TrackPiece* piece);
void raceTrackUpdate(RaceTrack* self, VecFx32* pos, VecFx32* dir);
TrackPiece* raceTrackSetCurrentPiece(RaceTrack* self, s32 pieceIndex, s32* unused, s32* cell);
BOOL raceTrackSetCurrentPieceAt(RaceTrack* self, VecFx32* pos);
BOOL raceTrackIsPieceNear(RaceTrack* self, s32* cell, TrackPiece* piece);
void raceTrackOnFinishLine(RaceTrack* self, s32 unused);
void raceTrackOnCheckpoint(RaceTrack* self, s32 pieceIndex);
void raceTrackResetWithHud(RaceTrack* self);
void raceTrackSetFollowedPlayer(RaceTrack* self, s32 followedPlayer);
s32 raceTrackGetFollowedPlayer(RaceTrack* self);
void raceTrackReleaseNearPieces(RaceTrack* self);
void raceTrackResetToStart(RaceTrack* self);
BOOL raceTrackLoad(RaceTrack* self);
}

#endif
