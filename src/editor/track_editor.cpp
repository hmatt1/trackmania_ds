// 0x020986dc..0x0209d39c (.text), 0x020db3fc..0x020db45c (.rodata), 0x020e1b90..0x020e1c24 (.data): one translation
// unit, Thumb with three ARM functions (inside code32.h blocks).
//
// TrackEditor (the track editor, also the puzzles'), one of the classes 0x02042b70 creates (src/core/state_machine_states.cpp, its
// index 0x56), derived from RaceState. It loads "puz/%s/%d", "tracks/prebuild%d" or a saved track and works on a
// 20 x 20 grid of pieces (overlay 2's objects); the strings "StadiumEnvironment", "DesertEnvironment" and
// "RallyEnvironment" name the environments.
// The functions come in the reverse of their order here.
// Names are placeholders except where the code shows what a thing is.
#define UNK_020069B8_NO_FUNC_02044DB4
#include <nitro/types.h>
#include <nitro/fx/fx.h>
#include <nitro/fx/fx_cp.h>
#include <nitro/fx/fx_trig.h>
#include <nitro/fx/fx_mtx43.h>
#include <nitro/fx/fx_mtx33.h>

#include <vector>
#include <stdio.h>

#include "race_state.h"
#include "application.h"
#include "visual.h"
#include "save_tables.h"
#include "state_machine.h"
#include "graphics_manager.h"
#include "menus/string_helpers.h"
#include "audio_manager.h"
#include "race_state_machine.h"
#include "debug_draw.h"
#include "input.h"
#include "menus/text_table.h"
#include "brightness_fade.h"
#include "game_state.h"
#include "visual_particle.h"
#include "race_setup.h"
#include "editor_grid_overlay.h"
#include "player_manager.h"
#include "fx_vec3.h"
#include "fx_vec3_impl.h"
#include "visual3d.h"
#include "camera_controller.h"
#include "heap_control.h"

// ---- what the unit uses from elsewhere (dsd's names) ----

// The unit's vectors are the game's vector, FxVec3 (src/collision/fx_vec3.h; this file had its own copy, TrackEditorVec):
// the class's members and the scale by an fx32 (FxVec3::operator*) build TrackEditor's code as they are.
// REVISIT: a + b and a - b here take FxVec3 (as in src/race/car_recording.cpp): the header's, on VecFx32, give other
// code in two of TrackEditor's functions (registers and stack slots, 2026-12-17), and the header cannot have both
// (src/resources/pvs_data.cpp and src/graphics/debug_draw_render.cpp then change). Which one the original had is not known.
static inline FxVec3 operator+(const FxVec3& a, const FxVec3& b) {
    return FxVec3(a.x + b.x, a.y + b.y, a.z + b.z);
}

static inline FxVec3 operator-(const FxVec3& a, const FxVec3& b) {
    return FxVec3(a.x - b.x, a.y - b.y, a.z - b.z);
}

// REVISIT: guessed: built by the constructor (arguments evaluated z, y, x). With fx64c, 0x0209a588's
// `hit = (far - near) * t; hit += near;` matches; with fx32 (FxVec3::operator*), 0x020994c8's lerp comes closest
// (normdiff 65 -> 43).
inline FxVec3 operator*(const FxVec3& a, fx64c t) {
    return FxVec3(FX_Mul32x64cInline(a.x, t), FX_Mul32x64cInline(a.y, t), FX_Mul32x64cInline(a.z, t));
}

// a - b for 0x020994c8's lerps.
// REVISIT: a stand-in. The ROM makes each lerp's z difference first, then x, each right after its load of cameraTarget,
// before the first product; only copies passed by value and changed in place, z first, give that order (operator-
// and `-=` give x first or leave the differences to the products).
inline FxVec3 vecDiffZYX(FxVec3 a, FxVec3 b) {
    a.z -= b.z;
    a.y -= b.y;
    a.x -= b.x;
    return a;
}

// HeapControl (src/core/heap_control.h) in place of a view; HeapControl was Unk_020e061c_I (a view) here.

struct CollisionWorldBase {
    virtual ~CollisionWorldBase();
    virtual void createSphere();
    virtual void createBox();
    virtual void createPlane();
    virtual void createTrimesh();
    virtual void createTrimeshWithGrid();
    virtual void collideShapes();
    virtual void castSegment();
    virtual void setQueryMasks();
    virtual void queueSegment();
    virtual void castQueuedSegments();
    virtual void collideShape();
    virtual void addShape();
    virtual void removeShape();
    virtual void removeAllShapes();
    virtual void releaseMeshes();
};
template <class T>
struct CollisionWorldHolder {
    static T* s_instance;
};

// The sound names' table (src/sound/sound_effect_names.cpp).
struct SoundEffectNames {
    u8 unk_00[0x1c];
    u8 unk_1C[8];
    u8 unk_24[8];
    u8 unk_2C[0xc];
    u8 unk_38[4];
    u8 unk_3C[4];
    u8 unk_40[0x68 - 0x40];
    SoundEffectNames();
};

// A piece on the grid (0xc0 bytes; overlay 2's 0x0210a098 makes it, 0x02109b38 is its destructor).
struct TrackPiece {
    s32 id;  // See src/overlay2/ov002_track_editor_pieces.cpp. Was unk_00.
    u32 shapeId;  // See src/overlay2/ov002_track_editor_pieces.cpp. Was unk_04.
    u8 unk_08[0x20];
    FxVec3 position;  // See src/overlay2/ov002_track_editor_pieces.cpp. Was unk_28.
    // See src/overlay2/ov002_track_editor_pieces.cpp (TrackPiece::gridPos), read as y. Was unk_34, then gridX (x). Was unk_38, then
    //   gridY (y).
    VecFx32 gridPos;
    FxVec3 centreOffset;  // See src/overlay2/ov002_track_editor_pieces.cpp. Was unk_40.
    VecFx32 centre;  // See src/overlay2/ov002_track_editor_pieces.cpp. Was unk_4C.

    // REVISIT: inline getters (the ROM takes the fields' addresses before it reads them).
    const FxVec3& getPosition() const { return position; }  // EVIDENCE: returns position. Was getUnk28.
    const FxVec3& getCentreOffset() const { return centreOffset; }
    const VecFx32& getCentre() const { return centre; }
    u8 unk_58[0x44];
    u8 rotation;  // See src/overlay2/ov002_track_editor_pieces.cpp. Was unk_9C.
    u8 collisionEnabled;  // See src/overlay2/ov002_track_editor_pieces.cpp. Was unk_9D.
    u8 raised;  // See src/overlay2/ov002_track_editor_pieces.cpp. Was unk_9E.
    u8 fixed;  // See src/overlay2/ov002_track_editor_pieces.cpp. Was unk_9F.
    u8 unk_A0[0xc0 - 0xa0];

    TrackPiece(u32 id_, VecFx32* pos, int rot);
    TrackPiece(const TrackPiece& other);
    ~TrackPiece();
};

// What overlay 2's 0x02126ee4 gives for an id.
// EVIDENCE: a view of TrackPieceInfo (overlay 2's 0x02126ee4; shapeId, name1, name2). Was Unk_02126ee4_Entry.
struct TrackPieceInfoView {
    u8 unk_00[4];
    u32 shapeId;  // See src/overlay2/ov002_puzzle_test_result_screen.cpp (TrackPieceInfo). Was unk_04.
    u8 unk_08[0x2c];
    s32 name1;  // the 1st model name (0: none). See src/overlay2/ov002_puzzle_test_result_screen.cpp (TrackPieceInfo). Was unk_34.
    s32 name2;  // the 2nd model name, for a raised piece. See src/overlay2/ov002_puzzle_test_result_screen.cpp (TrackPieceInfo). Was unk_38.
};

// What overlay 2's 0x02126f2c gives for an id.
// EVIDENCE: a view of TrackPieceShape (overlay 2's 0x02126f2c; sx, sy, sz). Was Unk_02126f2c_Info.
struct TrackPieceShapeView {
    u8 unk_00[8];
    u8 sx;  // See src/overlay2/ov002_puzzle_test_result_screen.cpp (TrackPieceShape). Was unk_08.
    u8 sy;  // See TrackPieceShape. Was unk_09.
    u8 sz;  // See TrackPieceShape. Was unk_0A.
};

struct RaceTrack {
    u8 unk_0000[4];
    TrackInfo trackInfo;  // See src/overlay2/ov002_track_editor.cpp. Was unk_0004.
    u8 unk_0004_end[0x248d - 0x04 - sizeof(TrackInfo)];
    u8 detailFollowsCamera;  // See src/overlay2/ov002_track_editor.cpp. Was unk_248D.
    u8 unk_248E[0x24a4 - 0x248e];
    s32 replayMode;  // See src/overlay2/ov002_track_editor.cpp. Was unk_24A4.
    u8 unk_24A8[8];
    s32 respawnCount;
};

// EVIDENCE: a view of MenuNode (visible at 0x4f). Was Unk_ov002_0212e240_8_8.
struct MenuNodeView {
    u8 unk_00[0x4f];
    u8 visible;  // See src/menus/ui_nodes.h (MenuNode). Was unk_4F.
};

// EVIDENCE: a view of Menu (root at 0x08). Was Unk_ov002_0212e240_8.
struct MenuView {
    u8 unk_00[8];
    MenuNodeView* root;  // See src/menus/ui_nodes.h (Menu). Was unk_08.
};

struct EditorUi {
    void* editor;  // See src/overlay2/ov002_editor_ui.cpp. Was unk_000.
    u8 unk_004[4];
    MenuView* touchMenu;  // See src/overlay2/ov002_editor_ui.cpp. Was unk_008.
    u8 unk_00C[0x74 - 0xc];
    s32 helpId;  // See src/overlay2/ov002_editor_ui.cpp. Was unk_074.
    u8 unk_078[0x12c - 0x78];
    s32 selectedPiece;  // See src/overlay2/ov002_editor_ui.cpp. Was unk_12C.
    u8 unk_130[0x148 - 0x130];
    u8 clearAllConfirmed;  // See src/overlay2/ov002_editor_ui.cpp. Was unk_148.
    u8 trackValid;  // See src/overlay2/ov002_editor_ui.cpp. Was unk_149.
    u8 unk_14A[2];
    s32 saveSlot;  // See src/overlay2/ov002_editor_ui.cpp. Was unk_14C.
    s32 loadSlot;  // See src/overlay2/ov002_editor_ui.cpp. Was unk_150.

    EditorUi();

    ~EditorUi();
};

// The grid of pieces (overlay 2's 0x02126548 is its destructor).
struct EditorGrid {
    u8 unk_0000[0x2170];
    s32 pieceCount;  // See src/overlay2/ov002_collision_world_base.cpp. Was unk_2170.
    u8 unk_2174[0x2180 - 0x2174];

    EditorGrid();
    ~EditorGrid();
};

// CameraController (src/race/camera_controller.h) in place of a view; CameraController was Unk_027e0bac_Item (a view) here.

struct CameraManager;
struct TrackScene;
struct CarAudio {
    u8 unk_00[0x318];
    CarAudio();
};

// roadPainter's object (overlay 2's RoadPainter, src/overlay2/ov002_challenge_finish_handler.cpp); only what this file uses.
struct RoadPainter {
    u8 noPreviousPos;  // See src/overlay2/ov002_challenge_finish_handler.cpp. Was unk_00.
    u8 changed;  // See src/overlay2/ov002_challenge_finish_handler.cpp. Was unk_01.
    u8 family;  // See src/overlay2/ov002_challenge_finish_handler.cpp. Was unk_02.
    u8 unk_03[0x21];
    u32 prevUndo;  // Was unk_24. the undo entry for prevPiece; roadPainterPaint rotates prevPiece and copies its rotation into prevUndo->rot, then clears both. REVISIT: no writer found for either field; nothing sets them non-null in src/.
    u32 prevPiece;  // Was unk_28. the piece waiting for a rotation fix; roadPainterPaint rotates it when the next step is along z, then clears it. REVISIT: no writer found; nothing sets it non-null in src/.

    RoadPainter();
    ~RoadPainter() {
        prevPiece = 0;
        prevUndo = 0;
    }
};

// Profile (src/io/save_tables.h) in place of a view; Profile was Unk_02098704_Rec (a view) here.

// REVISIT: the 12-byte name is copied as a struct (a byte loop in the ROM); what the original had is not known.
// EVIDENCE: the 12-byte name copied into a record's authorName from the profile's name. Was Unk_02098704_Name.
struct AuthorName {
    char unk_00[12];
};

// What testDrive points to (another of the classes 0x02042b70 creates); only what this file reads.
// Its fields start in RaceState's tail padding (0x46).
// EVIDENCE: a view of EditorTestDrive (src/overlay2/ov002_editor_test_drive.h: backToEditor, fullRun, startTestDrive). Was Unk_0209d25c_54.
struct EditorTestDriveView : RaceState {
    u8 backToEditor;  // See src/overlay2/ov002_editor_test_drive.h. Was unk_46, then restarted.
    u8 unk_47[0x12];
    u8 fullRun;    // See src/overlay2/ov002_editor_test_drive.h. Was unk_59.

    virtual void startTestDrive();
};

// The two kinds of testDrive (0x5c bytes each): EditorTestDrive (constructor 0x0212426c) and PuzzleTestDrive
// (0x020b1410). EditorTestDrive's canRestart (0x020986fc) is this file's code in the ROM, the rest of it overlay
// 2's (src/overlay2/ov002_editor_test_drive.h; the destructor declared here keeps its vtable out of this object).
struct EditorTestDrive : EditorTestDriveView {
    EditorTestDrive();
    virtual ~EditorTestDrive();
    virtual BOOL canRestart();
};

struct PuzzleTestDrive : EditorTestDriveView {
    PuzzleTestDrive();
};

// What StateMachine::getState returns for states 0x6b and 0x6c; only what this file reads.
// NOTE: the class is answered: QuitSaveQueryScreen (src/menus/quit_save_query_screen.cpp) for 0x6b, QuitQueryScreen
// (src/menus/quit_query_screen.cpp) for 0x6c, both MenuScreens with answer at 0xb4.
// REVISIT: read through a cast because neither class is in a header (one shared header could replace this view).
// EVIDENCE: a view of QuitSaveQueryScreen / QuitQueryScreen (states 0x6b, 0x6c; answer at 0xb4). Was Unk_0209d25c_Dlg.
struct QuitQueryView : GameState {
    u8 unk_10[0xb4 - 0x10];
    s32 answer;  // EVIDENCE: QuitSaveQueryScreen / QuitQueryScreen's answer. Was unk_B4.
};

// gridOverlay's object is EditorGridOverlay (unk_020d1ff8.h).


// Visual3d (src/graphics/visual3d.h) in place of a view; Visual3d was Unk_0209d25c_94 (a view) here.

// An element of overlay 2's 0x0212e598 list (TrackPiece in src/race/race_state.cpp); only what this file
// uses. Its counted getter is this file's ARM code.
// EVIDENCE: a partial view of TrackPiece (raceTrackGetStart returns the start piece; model at 0x94), as
//   src/overlay2/ov002_replay_ghost.cpp's TrackPieceView. Was Unk_0209d25c_e598Elem.
struct TrackPieceView {
    u8 unk_00[0x28];
    FxVec3 position;  // See src/overlay2/ov002_track_editor_pieces.cpp (TrackPiece). Was unk_28.
    u8 unk_34[0x60];
    Visual3d* model;  // See src/overlay2/ov002_track_editor_pieces.cpp (TrackPiece). Was unk_94.

    // REVISIT: an inline getter as TrackPiece's.
    const FxVec3& getPosition() const { return position; }  // EVIDENCE: returns position. Was getUnk28.

    RefPtr<Visual3d> getModel();
};

struct RaceHud;

// Static functions of two menu classes (src/menus/load_confirm_screen.cpp, src/menus/save_track_screen.cpp); only what this file calls.
struct LoadConfirmScreen {
    static s32 getChoice();
};

struct SaveTrackScreen {
    static u8 wasCancelled();
};

extern "C" {
extern RaceHud* raceHud;
extern u8 showPieceMarkers;
void raceSetupSetRace(RaceSetup* self, s32 mode, s32 trackNumber, s32 difficulty, s32 environment, s32 timeOfDay);
const char* raceSetupGetDifficultyName(RaceSetup* self);
void cameraManagerSetSwitchEnabled(CameraManager* self, int allow);
void carAudioFadeOut(CarAudio* self, int frames);
void raceHudHideTop(RaceHud* race);
void raceHudHideBottom(RaceHud* self);
void raceHudSetGhostChoice(RaceHud* p);
void editorUiBuild(EditorUi* ui);
void trackLoaderLoadTrack(void* p, TrackInfo* rec, const char* name, std::vector<u32>* v);
TrackPieceView* raceTrackGetStart(RaceTrack* self);
void trackSceneSetStartModel(TrackScene* self, Visual3d* startModel);
extern SoundEffectNames* soundEffectNames;
extern RaceTrack* raceTrack;
extern CameraManager* cameraManager;
extern TrackScene* trackScene;
extern CarAudio* carAudio;
extern GraphicsManager* graphicsManagerObject;
extern EditorUi* editorUi;
extern void* triggerList;
extern EditorGrid* editorGrid;
extern void* trackPieceCatalog;
extern void* trackLoader;

int compareStrings(const char* a, const char* b);
char* toUpperLatin1(char* str);
void editorGridClear(void* p, int a);
void audioManagerFadeOutAll(AudioManager* p, fx32 seconds);
void saveScreenShowResult(s32 error, BOOL now, s32 next, s32 how);
void saveScreenStart(s32 next, s32 job, BOOL now, s32 how);

}
struct TrackPieceCatalog {
    TrackPieceInfoView* getPiece(s32 pieceId);
    TrackPieceShapeView* getShape(s32 shapeId);
    bool hasCombo(s32 pieceId);
    s32 getShapeId(s32 pieceId);
};
static inline TrackPieceInfoView* getPiece(void* table, u32 id) {
    return ((TrackPieceCatalog*)table)->getPiece((s32)id);
}
static inline TrackPieceShapeView* getShape(void* table, u32 id) {
    return ((TrackPieceCatalog*)table)->getShape((s32)id);
}
static inline BOOL hasCombo(void* table, u32 id) {
    return ((TrackPieceCatalog*)table)->hasCombo((s32)id);
}
static inline u32 getShapeId(void* table, s32 index) {
    return (u32)((TrackPieceCatalog*)table)->getShapeId(index);
}
extern "C" {
void editorUiShowPieceMoveButtons(EditorUi* self, int pieceMoveButtonsShown);
void editorUiShowMode(EditorUi* self, s32 mode);
void editorUiHide(EditorUi* self);
void editorUiHideBottom(EditorUi* self);
void editorUiShowHelp(EditorUi* self, int help, int force);
void roadPainterSetFamily(void* self, u8 family);
void roadPainterReset(void* self);
void triggerListClear(void* self);
void raceTrackSetPieces(RaceTrack* self, void* list, BOOL fill);
void raceTrackMakeFinishLines(RaceTrack* self);
void raceTrackMakeCheckpoints(RaceTrack* self);
void raceTrackUpdateDetail(RaceTrack* self, VecFx32* pos, BOOL reset);
void editorTestDriveSetPieces(EditorTestDriveView* self);
void trackLoaderUnpack(void* p, TrackInfo* rec, void* data, u16 size, std::vector<u32>* out);
void* trackLoaderPack(void* p, TrackInfo* rec, void* a, void* buf, u32 size);
void editorGridAddPieces(void* p, std::vector<u32>* v, int b);
}

static inline SoundEffectNames* soundEffectNamesGetInstance() {
    if (soundEffectNames == 0) {
        soundEffectNames = new SoundEffectNames();
    }
    return soundEffectNames;
}

// Was func_02098704_name: TrackEditor::makeDefaultName's name source — returns the current profile's name.
static inline const char* makeDefaultName_name() {
    return ((Profile*)saveTables->tables[saveTables->profile * 3].table)->name;
}

// fx32 to a whole number, rounding to the nearest.
// Was func_02098820_round: TrackEditor::fitsGrid's rounding helper — rounds an fx32 to the nearest whole number.
// REVISIT: the shape (a sign, then a switch on it) is only what gives the ROM's code; the original is not known.
static inline s32 fitsGrid_round(fx32 v) {
    fx32 sign = v < 0 ? -0xfff : (v > 0 ? 0x1000 : 0);
    switch (sign) {
    case 0:
        v = 0;
        break;
    case 0x1000:
        v = (v + 0x800) >> 12;
        break;
    case -0xfff:
        v = ((v - 0x7ff) >> 12) + 1;
        break;
    }
    return v;
}

// A whole number as fx32 through a double.
// REVISIT: the ROM converts the constants at run time (_dfix), which a double local gives; what the original wrote
// is not known.
static inline fx32 intToFx32(int a) {
    double d = a << 12;
    return (fx32)(d + 0.5);
}

// An angle in fx32 radians as an FX_SinIdx/FX_CosIdx index (0x6488: 2 pi), as in src/race/camera.cpp (with a bool
// the sine's and the cosine's copies each test the sign, as the ROM does).
static inline int radiansToSinIdx(fx32 rad) {
    bool neg = rad < 0;
    if (neg) {
        rad = -rad;
    }
    rad = FX_ModS32(rad, 0x6488);
    if (neg) {
        rad = 0x6488 - rad;
    }
    return rad * 0xffff / 0x6488;
}

// numer / denom, 0 when denom is 0.
static inline fx32 ratioFx32(fx32 numer, fx32 denom) {
    if (denom == 0) {
        return 0;
    }
    return FX_Div(numer, denom);
}

// Where between c and p the value k is (0 to 0x1000 inside).
static inline fx32 positionRatio(fx32 p, fx32 c, fx32 k) {
    fx32 d = p - c;
    fx32 n = k - c;
    if (d == 0) {
        return 0;
    }
    return FX_Div(n, d);
}

static inline fx32 lerpFx32(fx32 a, fx32 b, fx32 t) {
    return a + (fx32)(((fx64)(b - a) * t + 0x800) >> 12);
}

extern "C" {
BOOL editorGridFits(void* grid, TrackPiece* p);
BOOL editorGridOverlapsFixed(void* grid, TrackPiece* p);
s32 editorGridNewUndoGroup(void* grid);
TrackPiece* editorGridFindOverlap(void* grid, TrackPiece* p);
void editorUiOnPieceRemoved(EditorUi* ui, TrackPiece* piece);
BOOL editorGridRemovePiece(void* grid, TrackPiece* p, int a, s32 k);
void editorGridAddPiece(void* grid, TrackPiece* p, int a, s32 k);
void trackPiecePlace(TrackPiece* piece, u8 rot, VecFx32* pos);
TrackPiece* editorGridPieceAt(void* grid, VecFx32* pos);
BOOL editorGridIsFull(void* grid);
void trackPieceSetPosition(TrackPiece* piece, VecFx32* pos);
BOOL editorUiIsOnPanel(EditorUi* ui, s32 x, s32 y, BOOL a);
void editorUiShowToolbar(EditorUi* ui, int show);
void editorUiShowMoveButtons(EditorUi* ui, int moveButtonsShown);
BOOL editorGridIsOccupied(void* grid, VecFx32* pos);
void roadPainterPaint(RoadPainter* self, VecFx32* pos, VecFx32* old);
void editorGridRemovePieceAt(void* grid, VecFx32* pos, int a, int b);
void func_ov002_0212a4fc(void* p, void* grid, TrackInfo* rec);
void editorUiOnPiecePlaced(EditorUi* ui, TrackPiece* piece);
void trackPieceRotate(TrackPiece* piece, int dir);
void editorTestDriveSetStart(EditorTestDriveView* self, int hasStart, VecFx32* pos, u8 rot);
void editorGridUpdateMarkers(EditorGrid* grid, int a);
void editorUiHideTop(EditorUi* ui);
void cameraManagerSwitchTo(CameraManager* self, int index, BOOL reset);
void raceTrackReleaseNearPieces(RaceTrack* self);
void carAudioReset(CarAudio* self);
void editorUiShow(EditorUi* ui, int reload);
void editorGridUpdate(EditorGrid* grid);
void trackSceneUpdate(TrackScene* p);
BOOL editorUiUpdate(EditorUi* ui, int dt);
CameraController* cameraManagerGetCamera(CameraManager* self, int index);
void cameraManagerFadeTo(CameraManager* self, s32 kind, fx32 speed);
void carAudioFadeIn(CarAudio* self, int frames);
void MIi_CpuCopyFast(const void* src, void* dst, u32 size);
}

static inline EditorGrid* editorGridGetInstance() {
    if (editorGrid == 0) {
        editorGrid = new EditorGrid();
    }
    return editorGrid;
}

static inline EditorUi* editorUiGetInstance() {
    if (editorUi == 0) {
        editorUi = new EditorUi();
    }
    return editorUi;
}

static inline CarAudio* carAudioGetInstance() {
    if (carAudio == 0) {
        carAudio = new CarAudio();
    }
    return carAudio;
}

// REVISIT: an inline taking the piece gives the ROM's order (the piece read before the table); its name is a
// placeholder for overlay 2's 0x02126e44.
static inline BOOL trackPieceHasCombo(TrackPiece* self) {
    u32 id = 0;
    for (int i = 0; i < 1; i++) {
        id = self->id;
    }
    return hasCombo(trackPieceCatalog, id);
}

// How high a piece can go (fx32).
static inline fx32 trackPieceMaxHeight(TrackPiece* self) {
    void* table = trackPieceCatalog;
    TrackPieceShapeView* info = getShape(table, self->shapeId);
    TrackPieceInfoView* piece = getPiece(table, self->id);
    fx32 height = (fx32)(((fx64)intToFx32(20 - info->sy) * FX32_CONST(8) + 0x800) >> 12);
    if (hasCombo(table, self->id)) {
        height = (fx32)((double)((16 - info->sy) << 15) + 0.5);
    }
    if (piece->name2 == 0) {
        height = 0;
    }
    return height;
}

extern "C" void mtxLookAt(MtxFx43* dst, const VecFx32* pos, const VecFx32* target, const VecFx32* up);
extern "C" void editorUiSetSliderLimit(EditorUi* self, fx32 sliderLimit);

// ---- the unit ----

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
    EditorTestDriveView* testDrive;  // EVIDENCE: EditorTestDrive / PuzzleTestDrive made in enter; update runs it while testDriving. Was unk_54.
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
    void openLoadScreen(int unused);
    void fadeToState(s32 next_, BOOL hideTop_, BOOL hideBottom_);
    void saveTrack(s32 slot, BOOL showSaveScreen);
    void loadTrack(s32 slot);
    void setZoom(fx32 zoom_, int withZoomLimit);
    void setEditMode(int mode);
    void checkTrack();
    void takePiece(u32 id, BOOL keep);
    BOOL fitsGrid(s32 x, s32 y);
    void makeDefaultName();

    // REVISIT: fadeToState's body, which vf3 has inline (vf3 comes before it in the source); a placeholder name.
    void next(s32 nextState_, BOOL hideTop_, BOOL hideBottom_) {
        hideTop = hideTop_;
        hideBottom = hideBottom_;
        brightnessFadeToWhite(brightnessFade, hideBottom_ ? 0x3f : 0, hideTop_ ? 0x3f : 0, 246);
        fading = 1;
        nextState = nextState_;
    }
};

TrackEditor::TrackEditor()
    : RaceState(0x56), unk_48(0), unk_4C(0x1000), unk_50(0), testDrive(0), roadPainter(0), zoom(0x5f000), cursorHeight(0xc000),
      cameraYaw(0), cameraPitch(0), cameraTarget(0x140000, 0, 0x140000), unk_7C(cameraTarget), lastTouchX(0x7fffffff), lastTouchY(0x7fffffff),
      forward(0, 0, 0x1000), cursor(0x140000, 0x59a, 0x140000), editMode(4), gridShown(0), unk_DD(0), shoulderKeyMode(0), isPuzzle(0),
      testDriving(0), placingTestStart(0), loadAfterSave(0), hideTop(0), hideBottom(0), nextState(0x98), newPiece(0), selectedPiece(0), unk_11D(0),
      controlScheme(0) {
}

TrackEditor::~TrackEditor() {
}

#include <nitro/code32.h>
// EVIDENCE: returns the counted pointer at 0x94, TrackPiece::model (the visual of the piece's model). Was
//   func_0209d150.
RefPtr<Visual3d> TrackPieceView::getModel() {
    return model;
}
#include <nitro/codereset.h>

// .rodata 0x020db3fc: the key masks read by 0x0209a834, two layouts chosen by controlScheme (values from arm9.bin).
// REVISIT: the name is ours. NOTE: the slots, from handleInput (pad bits: A 1, B 2, SELECT 4, START 8, RIGHT 0x10,
//   LEFT 0x20, UP 0x40, DOWN 0x80, R 0x100, L 0x200, X 0x400, Y 0x800): [0] DOWN / B moveDown or camera forward,
//   [1] UP / X moveUp or camera back, [2] LEFT / Y rotatePiece(0) or camera sideways, [3] RIGHT / A rotatePiece(1) or the
//   other way, [4] START track check (not with [11] held), [7] SELECT grid on/off, [10] L / R the shoulder modifier
//   (shoulderKeyMode), [11] R / L; [5] toggleTestDrive and [6] lookAtPiece are 0 in both rows (never pressed); [8],
//   [9] unused. Scheme 1 is the mirrored (left-handed) layout.
// Not static: overlay 2 reads it too (0x02105af8, 0x02105fc4, 0x02106364 load 0x020db424, its [0][10]).
extern const u32 editorKeys[2][12];  // Was Unk_0209d25c_keys.
const u32 editorKeys[2][12] = {  // Was Unk_0209d25c_keys.
    {0x80, 0x40, 0x20, 0x10, 8, 0, 0, 4, 0, 0, 0x200, 0x100},
    {2, 0x400, 0x800, 1, 8, 0, 0, 4, 0, 0, 0x100, 0x200},
};

// Internal alias for readability
static const u32 (*const editorKeyMap)[12] = editorKeys;

// The current profile record's cameras[environment].
// REVISIT: an inline (the ROM loads environment before the record); the name is a placeholder.
static inline s32 getProfileCameraValue(s32 environment) {
    return *(environment + ((Profile*)saveTables->tables[saveTables->profile * 3].table)->cameras);
}

// Keeps the camera target inside the grid.
// REVISIT: an inline; the name is a placeholder.
static inline void clampCameraTarget(FxVec3* pos) {
    if (pos->x < 0) {
        pos->x = 0;
    } else if (pos->x > 0x27f000) {
        pos->x = 0x27f000;
    }
    if (pos->z < 0) {
        pos->z = 0;
    } else if (pos->z > 0x27f000) {
        pos->z = 0x27f000;
    }
}

// Places overlay 2's 0x021149b8 at the camera.
// REVISIT: an inline; the name is a placeholder.
static inline void updateTrackDetailAtCamera(int reset) {
    MtxFx43* cameraMatrix = &application->getLayer(0)->camera->matrix;
    raceTrackUpdateDetail(raceTrack, (VecFx32*)&cameraMatrix->_30, reset);
}

// The piece under the touch point (searched from 0xa0000 down in 0x8000 steps).
// REVISIT: an inline (its four copies in 0x0209a834 have their own stack slots); the name is a placeholder.
inline TrackPiece* TrackEditor::pickPiece() {
    fx32 height = 0xa0000;
    BOOL done = FALSE;
    TrackPiece* piece = 0;
    while (!done && piece == 0) {
        s32 gx;
        s32 gz;
        touchToGrid(height, &gx, &gz);
        VecFx32 point;
        point.x = intToFx32(gx);
        point.y = height;
        point.z = intToFx32(gz);
        piece = editorGridPieceAt(editorGrid, &point);
        height -= 0x8000;
        if (height < 0) {
            done = TRUE;
        }
    }
    return piece;
}

// Points cameraTarget at the held piece's grid cell, or at cursor.
// REVISIT: an inline; the name is a placeholder.
inline void TrackEditor::lookAtPiece() {
    TrackPiece* selectedPiece_ = selectedPiece;
    if (selectedPiece_ == 0) {
        selectedPiece_ = newPiece;
    }
    if (selectedPiece_ != 0) {
        const VecFx32& centre = selectedPiece_->getCentre();
        cameraTarget.x = (fx32)(((fx64)centre.x * FX32_CONST(32) + 0x800) >> 12);
        cameraTarget.y = (fx32)(((fx64)centre.y * FX32_CONST(8) + 0x800) >> 12);
        cameraTarget.z = (fx32)(((fx64)centre.z * FX32_CONST(32) + 0x800) >> 12);
    } else {
        cameraTarget.x = cursor.x;
        cameraTarget.y = cursor.y;
        cameraTarget.z = cursor.z;
    }
}


void TrackEditor::enter(int prevState) {
    fading = 0;
    RaceSetup* setup = raceSetup;
    if (prevState == 0x70) {
        EditorUi* ui = editorUi;
        editorUiShowHelp(ui, 0x15, 0);
        editorUiShow(ui, 1);
        if (ui->loadSlot >= 0) {
            raceSetupSetRace(setup, 6, ui->loadSlot, 6, 3, 3);
            audioManager->fullUnload = 1;
            switchMode(1, 0x56, 1);
            return;
        }
        brightnessFadeToNormal(brightnessFade, 0x3f, 0x3f, 0xf6);
        return;
    }
    brightnessFadeToNormal(brightnessFade, 0x3f, 0x3f, 0xf6);
    if (prevState == 0x6f) {
        if (LoadConfirmScreen::getChoice() == 0) {
            loadAfterSave = 1;
            next(0x71, 1, 1);
        } else if (LoadConfirmScreen::getChoice() == 1) {
            loadAfterSave = 0;
            next(0x70, 1, 1);
        } else if (LoadConfirmScreen::getChoice() == 2) {
            EditorUi* ui = editorUi;
            loadAfterSave = 0;
            editorUiShowHelp(ui, 0x15, 0);
            editorUiShow(ui, 1);
        }
        return;
    }
    if (prevState == 0x50 || prevState == 0x56) {
        if (!isPuzzle && endTestDrive) {
            testDrive->backToEditor = 1;
        }
        if (testDriving) {
            return;
        }
        editorUiShow(editorUi, 1);
        return;
    }
    showPieceMarkers = 1;
    if (prevState == 0x55) {
        EditorUi* ui = editorUi;
        if (!quitAfterSave) {
            updateCamera(1);
            editorUiShowHelp(ui, 0x15, 0);
            editorUiShow(ui, 1);
            if (!loadAfterSave) {
                return;
            }
            loadAfterSave = 0;
            next(0x70, 1, 1);
            return;
        }
        next(5, 1, 1);
        return;
    }
    if (prevState == 0x71) {
        EditorUi* ui = editorUi;
        if (!quitAfterSave) {
            if (ui->saveSlot >= 0) {
                saveTrack((u8)ui->saveSlot, 1);
                ui->saveSlot = -1;
                return;
            }
            updateCamera(1);
            editorUiShowHelp(ui, 0x15, 0);
            editorUiShow(ui, 1);
            if (!loadAfterSave) {
                return;
            }
            loadAfterSave = 0;
            if (SaveTrackScreen::wasCancelled()) {
                return;
            }
            next(0x70, 1, 1);
            return;
        }
        if (SaveTrackScreen::wasCancelled()) {
            next(0x6b, 1, 1);
            return;
        }
        if (ui->saveSlot >= 0) {
            saveTrack((u8)ui->saveSlot, 1);
            ui->saveSlot = -1;
            return;
        }
        next(5, 1, 1);
        return;
    }
    if (prevState == 0x6a) {
        EditorUi* ui = editorUi;
        if (ui->clearAllConfirmed) {
            restart(1);
            makeDefaultName();
        }
        editorUiShowHelp(ui, 0x15, 0);
        editorUiShow(ui, 1);
        return;
    }
    if (prevState == 0x6d) {
        editorUiShow(editorUi, 1);
        return;
    }
    if (prevState == 0x97) {
        editorUiShow(editorUi, 1);
        return;
    }
    if (prevState == 0x6e) {
        EditorUi* ui = editorUi;
        if (ui->trackValid) {
            toggleTestDrive();
            return;
        }
        editorUiShowHelp(ui, 0x15, 0);
        editorUiShow(ui, 1);
        return;
    }
    if (prevState == 0x2c) {
        PlayerView* it = playerManagerGetLocalPlayer(playerManager);
        if (raceTrack->replayMode == 2) {
            it->setActive(0);
            testDriving = 0;
            testDrive->backToEditor = 0;
            toggleTestDrive();
            return;
        }
        it->reset();
        for (s32 i = 0; i < (s32)playerManager->players.size(); i++) {
            playerManager->players[i]->setActive(0);
        }
        cameraManagerSetSwitchEnabled(cameraManager, 0);
        cameraManagerSwitchTo(cameraManager, 5, 1);
        carAudioFadeOut(carAudioGetInstance(), 0);
        RaceHud* hud = raceHud;
        raceHudHideTop(hud);
        raceHudHideBottom(hud);
        testDrive->backToEditor = 1;
        return;
    }
    if (prevState == 0x2d) {
        PlayerView* it = playerManagerGetLocalPlayer(playerManager);
        it->reset();
        it->setActive(0);
        cameraManagerSetSwitchEnabled(cameraManager, 0);
        cameraManagerSwitchTo(cameraManager, 5, 1);
        carAudioFadeOut(carAudioGetInstance(), 0);
        RaceHud* hud = raceHud;
        raceHudHideTop(hud);
        raceHudHideBottom(hud);
        testDrive->backToEditor = 1;
        return;
    }
    if (prevState == 0x6b) {
        EditorUi* ui = editorUi;
        switch (((QuitQueryView*)stateMachine->getState(0x6b))->answer) {
        case 0:
            quitAfterSave = 1;
            next(0x71, 1, 1);
            return;
        case 1:
            next(5, 1, 1);
            return;
        case 2:
            editorUiShowHelp(ui, 0x15, 0);
            editorUiShow(ui, 1);
            return;
        }
        return;
    }
    if (prevState == 0x6c) {
        EditorUi* ui = editorUi;
        switch (((QuitQueryView*)stateMachine->getState(0x6c))->answer) {
        case 1:
            next(5, 1, 1);
            return;
        case 0:
        case 2:
            editorUiShowHelp(ui, 0x15, 0);
            editorUiShow(ui, 1);
            return;
        }
        return;
    }
    graphicsManager->setMainOnBottom(1);
    controlScheme = ((Profile*)saveTables->tables[saveTables->profile * 3].table)->rightHanded == 0;
    isPuzzle = setup->mode == 7;
    editorGridGetInstance();
    testDrive = 0;
    editMode = 4;
    gridShown = 0;
    unk_DD = 0;
    shoulderKeyMode = 0;
    testDriving = 0;
    endTestDrive = 0;
    placingTestStart = 0;
    unk_11D = 0;
    quitAfterSave = 0;
    selectedPiece = 0;
    hoverPiece = 0;
    newPiece = 0;
    dragging = 0;
    cameraTarget.x = 0x140000;
    cameraTarget.y = 0;
    cameraTarget.z = 0x140000;
    cursor.x = 0x140000;
    cursor.y = 0x59a;
    cursor.z = 0x140000;
    zoom = 0x5f000;
    cursorHeight = 0xc000;
    cameraYaw = 0;
    cameraPitch = 0;
    CameraManager* items = cameraManager;
    // REVISIT: the loop is a stand-in for whatever control flow put the index's load first (compiler notes,
    // "Argument before the object").
    s32 idx = 0;
    for (int i = 0; i < 1; i++) {
        idx = setup->environment;
    }
    s32 savedCamera_ = getProfileCameraValue(idx);
    testDriveCamera = 2;
    if (savedCamera_ == 0) {
        testDriveCamera = 1;
    } else if (savedCamera_ == 1) {
        testDriveCamera = 3;
    }
    gridOverlay = new EditorGridOverlay(this);
    overlayParticle = new VisualParticle();
    // REVISIT: gridOverlay is the particle's system; read through casts.
    ParticleSystem* sys = (ParticleSystem*)gridOverlay.ptr;
    VisualParticle* part = (VisualParticle*)overlayParticle.ptr;
    part->system = sys;
    // REVISIT: the ROM sets scaleX..scaleZ as one vector (through its address).
    *(FxVec3*)&((VisualParticle*)overlayParticle.ptr)->scaleX = FxVec3(0x1000, 0x1000, 0x1000);
    overlayParticle->visible = 1;
    overlayParticle->drawOrder = 4;
    ((VisualParticle*)overlayParticle.ptr)->drawImmediately = 1;
    application->getLayer(0)->addVisual(overlayParticle.ptr);
    application->getLayer(0)->sortVisuals();
    TrackInfo* rec = &raceTrack->trackInfo;
    rec->setup(1, 0, setup->environment, setup->timeOfDay, 2);
    rec->isPlatform = 0;
    raceHudHideBottom(raceHud);
    if (!isPuzzle) {
        testDrive = new EditorTestDrive();
    } else {
        testDrive = new PuzzleTestDrive();
    }
    for (s32 i = 0; i < (s32)playerManager->players.size(); i++) {
        playerManager->players[i]->setActive(0);
    }
    editorUiGetInstance();
    editorUi->editor = this;
    editorUiBuild(editorUi);
    if (roadPainter != 0) {
        roadPainterReset(roadPainter);
    } else {
        roadPainter = new RoadPainter();
    }
    setEditMode(3);
    wasTouching = inputDevice->isTouching();
    cameraManagerSwitchTo(items, 5, 1);
    carAudioFadeOut(carAudioGetInstance(), 0);
    updateCamera(1);
    modified = 0;
    std::vector<u32> list;
    if (isPuzzle) {
        raceHudSetGhostChoice(raceHud);
        char name[200];
        snprintf(name, 200, "puz/%s/%d", raceSetupGetDifficultyName(setup), setup->trackNumber);
        trackLoaderLoadTrack(trackLoader, rec, name, &list);
        editorGridAddPieces(editorGrid, &list, 1);
        editorTestDriveSetPieces(testDrive);
        updateTrackDetailAtCamera(1);
        TrackPieceView* start = raceTrackGetStart(raceTrack);
        if (start != 0) {
            trackSceneSetStartModel(trackScene, start->getModel().ptr);
            cursor = start->getPosition();
            TrackPiece* piece = selectedPiece;
            if (piece == 0) {
                piece = newPiece;
            }
            if (piece != 0) {
                const VecFx32& centre = piece->getCentre();
                cameraTarget.x = (fx32)(((fx64)centre.x * FX32_CONST(32) + 0x800) >> 12);
                cameraTarget.y = (fx32)(((fx64)centre.y * FX32_CONST(8) + 0x800) >> 12);
                cameraTarget.z = (fx32)(((fx64)centre.z * FX32_CONST(32) + 0x800) >> 12);
            } else {
                cameraTarget.x = cursor.x;
                cameraTarget.y = cursor.y;
                cameraTarget.z = cursor.z;
            }
            updateCamera(1);
        }
    } else if (setup->trackNumber < 0) {
        char name[50];
        snprintf(name, 50, "tracks/prebuild%d", setup->environment);
        trackLoaderLoadTrack(trackLoader, rec, name, &list);
        editorGridAddPieces(editorGrid, &list, 0);
        editorTestDriveSetPieces(testDrive);
        updateTrackDetailAtCamera(1);
        makeDefaultName();
    } else {
        loadTrack(setup->trackNumber);
    }
    updateCamera(1);
    updateTrackDetailAtCamera(0);
}

void TrackEditor::leave(int nextState_) {
}

void TrackEditor::unload(u32 flags) {
    if (roadPainter != 0) {
        delete roadPainter;
    }
    roadPainter = 0;
    if (testDrive != 0) {
        delete testDrive;
    }
    testDrive = 0;
    if (newPiece != 0) {
        delete newPiece;
    }
    newPiece = 0;
    application->getLayer(0)->removeVisual(overlayParticle);
    overlayParticle = 0;
    gridOverlay = 0;
    delete editorGrid;
    editorGrid = 0;
    delete editorUi;
    editorUi = 0;
}

void TrackEditor::restart(BOOL toStart) {
    if (testDriving == 0) {
        selectedPiece = 0;
        hoverPiece = 0;
        grabOffset.x = 0;
        grabOffset.y = 0;
        grabOffset.z = 0;
        dragging = 0;
        editorGridClear(editorGrid, 0);
        roadPainterReset(roadPainter);
        modified = 1;
        raceTrack->trackInfo.setAuthorTime(0);
        raceTrack->trackInfo.setAuthorRetries(0xff);
        graphicsManager->releaseAllModels();
        CollisionWorldHolder<CollisionWorldBase>::s_instance->releaseMeshes();
        return;
    }
    testDrive->restart(toStart);
}

void TrackEditor::onCheckpoint(int pieceIndex, int checkpointNumber) {
    if (isPuzzle || testDrive->fullRun) {
        testDrive->onCheckpoint(pieceIndex, checkpointNumber);
    }
}

void TrackEditor::onFinishLine(int unused) {
    if (isPuzzle || testDrive->fullRun) {
        testDrive->onFinishLine(unused);
    }
}

void TrackEditor::update(int frames) {
    moveSoundTimer++;
    if (fading) {
        if (brightnessFade->fading) {
            return;
        }
        if (hideTop) {
            editorUiHideTop(editorUi);
        }
        if (hideBottom) {
            editorUiHideBottom(editorUi);
        }
        if (nextState == 5) {
            audioManager->fullUnload = 1;
            switchMode(0, 5, 1);
            return;
        }
        stateMachine->setNextState(nextState);
        return;
    }
    if (testDriving) {
        testDriving = testDrive->backToEditor == 0;
        if (!testDriving || endTestDrive) {
        testDriving = 0;
        endTestDrive = 0;
        if (testDrive->fullRun) {
            TrackInfo* rec = &raceTrack->trackInfo;
            s32 authorTime = raceSetup->authorTime;
            if (rec->authorTime == 0 || authorTime < rec->authorTime) {
                rec->setAuthorTime(authorTime);
            }
        }
        playerManagerGetLocalPlayer(playerManager)->setActive(0);
        editorGridUpdateMarkers(editorGrid, 1);
        MIi_CpuCopyFast(savedCamera, cameraManagerGetCamera(cameraManager, 5)->getMatrix(), 0x30);
        cameraManagerSwitchTo(cameraManager, 5, 1);
        raceTrackReleaseNearPieces(raceTrack);
        carAudioReset(carAudioGetInstance());
        editorUiShow(editorUi, 1);
        updateCamera(1);
        // REVISIT: the second camera pointer as a named local of an inner block: it then takes sp+0 and the first
        // call's temporary sp+4, as in the ROM; as two temporaries they are slotted in creation order.
        MtxFx43* cameraMatrix = &application->getLayer(0)->camera->matrix;
        raceTrackUpdateDetail(raceTrack, (VecFx32*)&cameraMatrix->_30, 0);
        GraphicsManager* gm = graphicsManagerObject;
        if (gm->currentCamera != 0) {
            gm->setupCamera((Camera*)gm->currentCamera, 0);
        }
        {
        RefPtr<Layer> layer = application->getLayer(0);
        cameraMatrix = &layer->camera->matrix;
        }
        raceTrackUpdateDetail(raceTrack, (VecFx32*)&cameraMatrix->_30, 1);
        setEditMode(3);
        } else {
            testDrive->update(frames);
        }
        return;
    }
    editorGridUpdate(editorGrid);
    trackSceneUpdate(trackScene);
    if (!editorUiUpdate(editorUi, frames)) {
        handleInput(frames);
    }
    MtxFx43 groundBox;
    MTX_Identity43(&groundBox);
    groundBox._31 = -0x4fff;
    if (debugDraw == 0) {
        debugDraw = new DebugDraw();
    }
    debugDraw->addBox(&groundBox);
    EditorUi* ui = editorUi;
    if (ui->touchMenu != 0 && ui->touchMenu->root->visible) {
        gridOverlay->showBox = 1;
        EditorGridOverlay* gridOverlay_ = gridOverlay;
        gridOverlay_->boxPos.x = cursor.x;
        gridOverlay_->boxPos.y = cursor.y;
        gridOverlay_->boxPos.z = cursor.z;
    }
}
// EVIDENCE: the editor's touch and key handling (update calls it when editorUiUpdate leaves the input): drags the camera
//   with key [10] held, picks/places/deletes/paints at the touch per editMode, keys [0]..[7] for height, rotation,
//   test drive and grid. Was func_0209a834.
void TrackEditor::handleInput(u32 frames) {
    BOOL moved;
    BOOL place;
    BOOL ok;
    AudioManager* snd;
    EditorUi* ui;
    fx32 dt;
    fx32 speed;
    // REVISIT: the grid as a struct's field: it is then slotted after the scalars of the inner blocks (sp+36), as in
    // the ROM; as a plain pointer it takes the first slot.
    struct { void* p; } grid;
    Input* in;
    s32 x;
    s32 y;
    s32 gx;
    s32 gz;
    in = inputDevice;
    grid.p = editorGrid;
    snd = audioManager;
    ui = editorUi;
    moved = TRUE;
    place = FALSE;
    double d = frames << 12;
    dt = (fx32)(((fx64)(fx32)(d + 0.5) * 0x44 + 0x800) >> 12);
    if (!in->isTouching()) {
        goto released;
    }
    {
        y = 0;
        in->getTouchPoint(0, &x, &y);
        if (in->isHeld(editorKeys[controlScheme][10])) {
            s32 mode = editMode;
            if (mode == 2 || mode == 4 || (mode == 1 && newPiece == 0 && !placingTestStart) || (mode == 3 && !dragging) ||
                mode == 0) {
                if (editorUiIsOnPanel(ui, x, y, 1)) {
                    wasTouching = in->isTouching();
                    editorUiShowToolbar(ui, 0);
                    return;
                }
                if (lastTouchX != 0x7fffffff) {
                    fx32 k = (fx32)(((fx64)dt * FX32_ONE + 0x800) >> 12);
                    cameraYaw = cameraYaw + (fx32)(((fx64)k * intToFx32(lastTouchX - x) + 0x800) >> 12);
                    cameraPitch = cameraPitch - (fx32)(((fx64)k * intToFx32(y - lastTouchY) + 0x800) >> 12);
                    if (cameraPitch > 0x800) {
                        cameraPitch = 0x800;
                    }
                    if (cameraPitch < -0x7ff) {
                        cameraPitch = -0x7ff;
                    }
                }
                updateCamera(1);
                lastTouchX = x;
                lastTouchY = y;
                wasTouching = in->isTouching();
                editorUiShowToolbar(ui, 0);
                return;
            }
        }
        lastTouchX = x;
        lastTouchY = y;
    }
    ok = TRUE;
    if (editorUiIsOnPanel(ui, lastTouchX, lastTouchY, ok)) {
        ok = FALSE;
        if (editMode == 1) {
            TrackPiece* piece = newPiece;
            if (piece != 0) {
                delete piece;
                newPiece = 0;
            }
        }
    }
    if (editMode == 3) {
        if (!ok) {
            wasTouching = in->isTouching();
            return;
        }
        if (selectedPiece == 0 && hoverPiece == 0) {
            hoverPiece = pickPiece();
            if (hoverPiece != 0 && hoverPiece->fixed) {
                hoverPiece = 0;
            }
        } else if (hoverPiece != 0) {
            TrackPiece* piece = pickPiece();
            if (piece != 0 && piece->fixed) {
                piece = 0;
            }
            hoverPiece = piece;
        } else if (selectedPiece != 0) {
            if (wasTouching == 0) {
                TrackPiece* piece = pickPiece();
                if (piece != 0 && !piece->fixed) {
                    if (piece != selectedPiece) {
                        selectedPiece = 0;
                        hoverPiece = piece;
                        dragging = 1;
                        editorUiShowPieceMoveButtons(ui, 0);
                        wasTouching = in->isTouching();
                        return;
                    }
                    const FxVec3& pp = selectedPiece->getPosition();
                    fx32 px = pp.x;
                    fx32 pz = pp.z;
                    touchToGrid(pp.y, &gx, &gz);
                    grabOffset.x = px - intToFx32(gx);
                    grabOffset.y = 0;
                    grabOffset.z = pz - intToFx32(gz);
                } else {
                    cursor = selectedPiece->getPosition();
                    grabOffset.x = 0;
                    grabOffset.y = 0;
                    grabOffset.z = 0;
                    selectedPiece = 0;
                    hoverPiece = 0;
                    editorUiShowPieceMoveButtons(ui, 0);
                    wasTouching = in->isTouching();
                    return;
                }
            } else {
                dragging = 1;
                const FxVec3& pp = selectedPiece->getPosition();
                fx32 px = pp.x;
                fx32 py = pp.y;
                fx32 pz = pp.z;
                touchToGrid(py, &gx, &gz);
                s32 nx = (grabOffset.x + intToFx32(gx)) >> 12;
                gx = nx;
                s32 nz = (grabOffset.z + intToFx32(gz)) >> 12;
                gz = nz;
                if (px != intToFx32(nx) || pz != intToFx32(nz)) {
                    editorUiShowPieceMoveButtons(ui, 0);
                    if (ui->helpId != 26) {
                        editorUiShowHelp(ui, 26, 0);
                    }
                    trackPieceSetPosition(selectedPiece, &cursor);
                    if (moveSoundTimer >= 5) {
                        snd->playSound(soundEffectNamesGetInstance()->unk_24);
                        moveSoundTimer = 0;
                    }
                } else if (py != cursor.y) {
                    trackPieceSetPosition(selectedPiece, &cursor);
                }
            }
        }
    } else {
        touchToGrid(cursor.y, &gx, &gz);
    }
    if (ok) {
        ok = fitsGrid(gx / 32, gz / 32);
    }
    if (!ok) {
        goto done;
    }
    if (placingTestStart && newPiece == 0) {
        editorUiShowHelp(editorUi, 23, 0);
        newPiece = new TrackPiece(-1, &cursor, 0);
        grabOffset.x = 0;
        grabOffset.y = 0;
        grabOffset.z = 0;
    }
    if (cursor.x == intToFx32(gx) && cursor.z == intToFx32(gz) &&
        (editMode != 0 || editorGridIsOccupied(grid.p, &cursor)) && (editMode != 2 || wasTouching)) {
        goto done;
    }
    {
        VecFx32 old;
        old.x = cursor.x;
        old.y = cursor.y;
        old.z = cursor.z;
        cursor.x = intToFx32(gx);
        cursor.z = intToFx32(gz);
        if (editMode == 0) {
            if (editorGridIsFull(grid.p)) {
                goto done;
            }
            if (raceSetup->environment == 2) {
                u8 family = roadPainter->family;
                if (family == 0) {
                    cursor.y = 0;
                    cursorHeight = 0xc000;
                    cameraTarget.y = 0;
                } else if (family == 45 && cursor.y > 0x78000) {
                    cursor.y = 0x7859a;
                    cursorHeight = cursor.y + 0xc000;
                    cameraTarget.y = cursor.y;
                }
            }
            roadPainterPaint(roadPainter, &cursor, &old);
            snd->playSound(soundEffectNamesGetInstance()->unk_24);
            goto done;
        }
    }
    if (editMode == 1) {
        if (newPiece == 0) {
            EditorUi* editorUi_ = editorUi;
            s32 id = editorUi_->selectedPiece;
            if (id != 0) {
                editorUiShowHelp(editorUi_, 22, 0);
                takePiece(id, 0);
                editorUi->selectedPiece = 0;
                grabOffset = newPiece->getCentreOffset();
            }
        }
        if (newPiece != 0) {
            s32 nx;
            s32 nz;
            const FxVec3& pp = newPiece->getPosition();
            fx32 px = pp.x;
            fx32 pz = pp.z;
            nx = (grabOffset.x + intToFx32(gx)) >> 12;
            gx = nx;
            nz = (grabOffset.z + intToFx32(gz)) >> 12;
            gz = nz;
            if (px != intToFx32(nx) || pz != intToFx32(nz)) {
                FxVec3 grabPos = cursor - grabOffset;
                trackPieceSetPosition(newPiece, &grabPos);
            }
        }
        if (moveSoundTimer >= 5) {
            snd->playSound(soundEffectNamesGetInstance()->unk_24);
            moveSoundTimer = 0;
        }
        goto done;
    }
    if (editMode != 2) {
        goto done;
    }
    if (!editorGridIsOccupied(grid.p, &cursor)) {
        goto done;
    }
    {
        TrackPiece* pieceAtCursor = editorGridPieceAt(grid.p, &cursor);
        if (pieceAtCursor->fixed) {
            goto done;
        }
        editorUiOnPieceRemoved(editorUi, pieceAtCursor);
    }
    editorGridRemovePieceAt(grid.p, &cursor, 1, 0);
    modified = 1;
    raceTrack->trackInfo.setAuthorTime(0);
    raceTrack->trackInfo.setAuthorRetries(0xff);
    snd->playSound(soundEffectNamesGetInstance()->unk_3C);
    snd->playSound(soundEffectNamesGetInstance()->unk_24);
    goto done;

released:
    lastTouchX = 0x7fffffff;
    lastTouchY = 0x7fffffff;
    if (placingTestStart) {
        toggleTestDrive();
        wasTouching = in->isTouching();
        return;
    }
    if (editMode == 1) {
        if (newPiece == 0) {
            goto done;
        }
        editorUiShowHelp(editorUi, 0, 0);
        if (!placeNewPiece(newPiece)) {
            delete newPiece;
        } else {
            selectedPiece = newPiece;
            selectedFromPos = selectedPiece->getPosition();
            selectedFromRot = selectedPiece->rotation;
            cursor = newPiece->getPosition();
        }
        newPiece = 0;
        lookAtPiece();
        updateCamera(1);
        wasTouching = in->isTouching();
        return;
    }
    if (editMode == 0) {
        if (wasTouching && roadPainter->changed) {
            lookAtPiece();
            updateCamera(1);
            modified = 1;
            raceTrack->trackInfo.setAuthorTime(0);
            raceTrack->trackInfo.setAuthorRetries(0xff);
        }
        roadPainterReset(roadPainter);
        goto done;
    }
    if (editMode != 3) {
        goto done;
    }
    if (hoverPiece != 0) {
        selectedPiece = hoverPiece;
        selectedFromPos = selectedPiece->getPosition();
        selectedFromRot = selectedPiece->rotation;
        hoverPiece = 0;
        dragging = 0;
        editorUiShowPieceMoveButtons(ui, 1);
        editorUiShowToolbar(ui, 0);
        editorUiShowHelp(ui, 25, 0);
        cursor = selectedPiece->getPosition();
        lookAtPiece();
        updateCamera(1);
        wasTouching = in->isTouching();
        return;
    }
    if (!wasTouching || selectedPiece == 0) {
        goto done;
    }
    if (selectedFromPos.x != cursor.x || selectedFromPos.y != cursor.y || selectedFromPos.z != cursor.z || selectedFromRot != selectedPiece->rotation) {
        if (!commitMove()) {
            trackPiecePlace(selectedPiece, selectedFromRot, &selectedFromPos);
            cursor = selectedPiece->getPosition();
            AudioManager* audioManager_ = audioManager;
            audioManager_->playSound(soundEffectNamesGetInstance()->unk_2C);
        }
        lookAtPiece();
        updateCamera(1);
    }
    editorUiShowPieceMoveButtons(ui, 1);
    editorUiShowHelp(ui, 25, 0);
    dragging = 0;
    wasTouching = in->isTouching();
    return;

done:
    wasTouching = in->isTouching();
    speed = (fx32)(((fx64)FX_Div(zoom - 0x28000, 0x6e000) * 0xd2000 + 0x800) >> 12) + 0x41000;
    speed = (fx32)(((fx64)speed * dt + 0x800) >> 12);
    shoulderKeyMode = 0;
    if (in->isHeld(editorKeys[controlScheme][10])) {
        if (newPiece != 0 || selectedPiece != 0) {
            shoulderKeyMode = 3;
        } else {
            shoulderKeyMode = 4;
        }
        if (newPiece == 0 && !placingTestStart) {
            editorUiShowMoveButtons(ui, 1);
        }
    } else {
        editorUiShowMoveButtons(ui, 0);
    }
    if (in->isPressed(editorKeys[controlScheme][0])) {
        switch (shoulderKeyMode) {
        case 3:
        case 4:
            place = moveDown();
            moved = FALSE;
            break;
        }
    } else if (in->isHeld(editorKeys[controlScheme][0])) {
        if (shoulderKeyMode == 0) {
            cameraTarget += FxVec3((fx32)(((fx64)forward.x * speed + 0x800) >> 12),
                                       (fx32)(((fx64)forward.y * speed + 0x800) >> 12),
                                       (fx32)(((fx64)forward.z * speed + 0x800) >> 12));
            clampCameraTarget(&cameraTarget);
        }
    } else if (in->isPressed(editorKeys[controlScheme][1])) {
        switch (shoulderKeyMode) {
        case 3:
        case 4:
            place = moveUp();
            moved = FALSE;
            break;
        }
    } else if (in->isHeld(editorKeys[controlScheme][1])) {
        if (shoulderKeyMode == 0) {
            cameraTarget -= FxVec3((fx32)(((fx64)forward.x * speed + 0x800) >> 12),
                                       (fx32)(((fx64)forward.y * speed + 0x800) >> 12),
                                       (fx32)(((fx64)forward.z * speed + 0x800) >> 12));
            clampCameraTarget(&cameraTarget);
        }
    } else if (in->isPressed(editorKeys[controlScheme][2])) {
        if (shoulderKeyMode == 3 && (newPiece != 0 || selectedPiece != 0)) {
            rotatePiece(0);
        }
    } else if (in->isHeld(editorKeys[controlScheme][2])) {
        if (shoulderKeyMode == 0) {
            FxVec3 side((fx32)((0x800 - (fx64)forward.z * FX32_ONE) >> 12), 0,
                                  (fx32)(((fx64)forward.x * FX32_ONE + 0x800) >> 12));
            cameraTarget += FxVec3((fx32)(((fx64)side.x * speed + 0x800) >> 12),
                                       (fx32)(((fx64)side.y * speed + 0x800) >> 12),
                                       (fx32)(((fx64)side.z * speed + 0x800) >> 12));
            clampCameraTarget(&cameraTarget);
        }
    } else if (in->isPressed(editorKeys[controlScheme][3])) {
        if (shoulderKeyMode == 3 && (newPiece != 0 || selectedPiece != 0)) {
            rotatePiece(1);
        }
    } else if (in->isHeld(editorKeys[controlScheme][3])) {
        if (shoulderKeyMode == 0) {
            FxVec3 side((fx32)((0x800 - (fx64)forward.z * FX32_ONE) >> 12), 0,
                                  (fx32)(((fx64)forward.x * FX32_ONE + 0x800) >> 12));
            cameraTarget -= FxVec3((fx32)(((fx64)side.x * speed + 0x800) >> 12),
                                       (fx32)(((fx64)side.y * speed + 0x800) >> 12),
                                       (fx32)(((fx64)side.z * speed + 0x800) >> 12));
            clampCameraTarget(&cameraTarget);
        }
    } else if (in->isPressed(editorKeys[controlScheme][5])) {
        if (!in->isHeld(editorKeys[controlScheme][11])) {
            toggleTestDrive();
            return;
        }
    } else if (in->isPressed(editorKeys[controlScheme][4])) {
        if (in->isHeld(editorKeys[controlScheme][11])) {
            return;
        }
        if (!isPuzzle) {
            selectedPiece = 0;
            hoverPiece = 0;
            heapControl->trimHeap();
            triggerListClear(triggerList);
            RaceTrack* track = raceTrack;
            raceTrackSetPieces(track, editorGrid, 0);
            raceTrackMakeFinishLines(track);
            raceTrackMakeCheckpoints(track);
            stateMachine->setNextState(110);
            editorUiHideBottom(editorUi);
            return;
        }
        editorUiHide(editorUi);
        stateMachine->setNextState(80);
        return;
    } else if (in->isPressed(editorKeys[controlScheme][6])) {
        lookAtPiece();
        updateCamera(1);
    } else if (in->isPressed(editorKeys[controlScheme][7])) {
        gridShown = !gridShown;
        gridOverlay->showGrid = gridShown;
    } else {
        moved = FALSE;
    }
    if (moved) {
        updateCamera(1);
    }
    if (place && newPiece != 0) {
        // REVISIT: the new piece's move written out here (not an inline helper): its vector is then a block local of
        // this function, slotted before the pieces' search vectors that the inline pickPiece adds (sp+132), as in the
        // ROM. The second test is the ROM's.
        if (newPiece != 0) {
            FxVec3 grabPos = cursor - grabOffset;
            trackPieceSetPosition(newPiece, &grabPos);
        }
    }
    if (in->isPressed(0x2000)) {
        func_ov002_0212a4fc(trackLoader, grid.p, &raceTrack->trackInfo);
    }
    MtxFx43* cameraMatrix = &application->getLayer(0)->camera->matrix;
    raceTrackUpdateDetail(raceTrack, (VecFx32*)&cameraMatrix->_30, 0);
}

// EVIDENCE: puts newPiece into the grid on release (place mode): refused when the grid is full, it does not fit or (puzzle)
//   covers a fixed piece; removes the non-fixed pieces it overlaps in one undo group, then editorUiOnPiecePlaced.
//   Was func_0209a6ec.
BOOL TrackEditor::placeNewPiece(TrackPiece* piece) {
    s32 k;
    BOOL ok;
    AudioManager* snd = audioManager;
    void* grid = editorGrid;
    EditorUi* ui = editorUi;
    if (editorGridIsFull(grid)) {
        return FALSE;
    }
    if (!editorGridFits(grid, piece)) {
        return FALSE;
    }
    if (isPuzzle && editorGridOverlapsFixed(grid, piece)) {
        return FALSE;
    }
    k = editorGridNewUndoGroup(grid);
    ok = TRUE;
    if (editorGridFindOverlap(grid, piece)) {
        for (TrackPiece* overlap = editorGridFindOverlap(grid, piece); overlap != 0; overlap = editorGridFindOverlap(grid, piece)) {
            if (overlap->fixed) {
                ok = FALSE;
                break;
            }
            editorUiOnPieceRemoved(ui, overlap);
            if (!editorGridRemovePiece(grid, overlap, 1, k)) {
                break;
            }
        }
    }
    if (ok) {
        editorGridAddPiece(grid, piece, 1, k);
        snd->playSound(soundEffectNamesGetInstance()->unk_38);
        editorUiOnPiecePlaced(ui, piece);
        editorUiShowPieceMoveButtons(ui, 1);
        setEditMode(3);
    } else {
        return FALSE;
    }
    modified = 1;
    raceTrack->trackInfo.setAuthorTime(0);
    raceTrack->trackInfo.setAuthorRetries(0xff);
    return TRUE;
}

// EVIDENCE: the grid place under the touch point (lastTouchX/Y) at height height: graphicsManager vf7's near and far points,
//   cut at height, rounded to the 32-unit cells. Was func_0209a588.
void TrackEditor::touchToGrid(fx32 height, s32* outX, s32* outZ) {
    Camera* cam = application->getLayer(0)->camera;
    FxVec3 nearPos;
    FxVec3 farPos;
    graphicsManager->screenToWorldLine((u32)cam, lastTouchX, lastTouchY, &nearPos, &farPos);
    fx64c t = FX_DivFx64c(nearPos.y - height, nearPos.y - farPos.y);
    FxVec3 hit = (farPos - nearPos) * t;
    hit += nearPos;
    s32 x = fitsGrid_round(hit.x);
    s32 z = fitsGrid_round(hit.z);
    x += x >= 0 ? 16 : -16;
    z += z >= 0 ? 16 : -16;
    *outX = x / 32 * 32;
    *outZ = z / 32 * 32;
}

// EVIDENCE: turns the held piece (selectedPiece or newPiece) with trackPieceRotate (EditorUi buttons 29/30, keys [2]/[3]),
//   keeping long pieces in their cells; turns it back when it no longer fits. Was func_0209a0a8.
void TrackEditor::rotatePiece(int dir) {
    TrackPiece* piece = selectedPiece;
    if (piece == 0) {
        piece = newPiece;
    }
    if (piece == 0) {
        return;
    }
    FxVec3 pos;
    pos = piece->getPosition();
    FxVec3 off(grabOffset);
    void* grid = editorGrid;
    void* table = trackPieceCatalog;
    BOOL square = TRUE;
    BOOL wide = FALSE;
    if (piece->id != -1) {
        TrackPieceShapeView* info = getShape(table, getPiece(table, piece->id)->shapeId);
        square = info->sx == info->sz;
        wide = info->sz > info->sx;
    }
    if (!square) {
        u8 rot = piece->rotation;
        if (wide) {
            if (rot == 0 || rot == 3) {
                FxVec3 newPos = piece->getPosition() + piece->getCentreOffset();
                trackPieceSetPosition(piece, &newPos);
            } else {
                FxVec3 newPos = piece->getPosition() - piece->getCentreOffset();
                trackPieceSetPosition(piece, &newPos);
            }
        } else if (rot <= 1) {
            FxVec3 newPos = piece->getPosition() + piece->getCentreOffset();
            trackPieceSetPosition(piece, &newPos);
        } else {
            FxVec3 newPos = piece->getPosition() - piece->getCentreOffset();
            trackPieceSetPosition(piece, &newPos);
        }
    }
    trackPieceRotate(piece, dir);
    if (!square) {
        u8 rot = piece->rotation;
        if (wide) {
            if (rot == 3 || rot == 0) {
                FxVec3 newPos = piece->getPosition() - piece->getCentreOffset();
                trackPieceSetPosition(piece, &newPos);
            } else {
                FxVec3 newPos = piece->getPosition() + piece->getCentreOffset();
                trackPieceSetPosition(piece, &newPos);
            }
        } else if (rot == 2 || rot == 3) {
            FxVec3 newPos = piece->getPosition() + piece->getCentreOffset();
            trackPieceSetPosition(piece, &newPos);
        } else {
            FxVec3 newPos = piece->getPosition() - piece->getCentreOffset();
            trackPieceSetPosition(piece, &newPos);
        }
        if (grabOffset.lenSq() != 0) {
            if (selectedPiece != 0) {
                const FxVec3& pp = piece->getPosition();
                fx32 px = pp.x;
                fx32 pz = pp.z;
                s32 gx;
                s32 gz;
                touchToGrid(pp.y, &gx, &gz);
                grabOffset.x = px - (fx32)((double)(gx << 12) + 0.5);
                grabOffset.y = 0;
                grabOffset.z = pz - (fx32)((double)(gz << 12) + 0.5);
            } else if (rot == 0 || rot == 3) {
                grabOffset = piece->getCentreOffset();
            } else {
                grabOffset = -piece->getCentreOffset();
            }
        }
    }
    if (!editorGridFits(grid, piece)) {
        AudioManager* snd = audioManager;
        snd->playSound(soundEffectNamesGetInstance()->unk_1C);
        trackPieceRotate(piece, dir == 0);
        if (square) {
            return;
        }
        trackPieceSetPosition(piece, &pos);
        grabOffset = off;
        return;
    }
    if (!square) {
        cursor = piece->getPosition();
    }
    if (wasTouching == 0 && selectedPiece != 0) {
        if (!commitMove()) {
            trackPiecePlace(selectedPiece, selectedFromRot, &selectedFromPos);
            cursor = selectedPiece->position;
            grabOffset = off;
            AudioManager* snd = audioManager;
            snd->playSound(soundEffectNamesGetInstance()->unk_2C);
            return;
        }
        modified = 1;
        raceTrack->trackInfo.setAuthorTime(0);
        raceTrack->trackInfo.setAuthorRetries(0xff);
    }
    AudioManager* snd = audioManager;
    snd->playSound(soundEffectNamesGetInstance()->unk_40);
}

// trackPieceHasCombo with the table the caller already holds (0x02099d98).
// REVISIT: the same stand-in: the one-trip loop makes the piece's id before the table is loaded.
static inline BOOL trackPieceHasComboIn(void* table, TrackPiece* piece) {
    u32 id = 0;
    for (int i = 0; i < 1; i++) {
        id = piece->id;
    }
    return hasCombo(table, id);
}

// EVIDENCE: raises (up) or lowers selectedPiece one level (0x8000) within its limits and commits it (commitMove);
//   EditorUi buttons 27/28. Was func_02099d98.
BOOL TrackEditor::liftSelectedPiece(int up) {
    BOOL moved = FALSE;
    TrackPiece* piece = selectedPiece;
    if (piece != 0) {
        FxVec3 pos(cursor);
        FxVec3 target(cameraTarget);
        fx32 dist = cursorHeight;
        // REVISIT: stand-ins. The table pointer as a field of a local struct takes its stack slot after the two
        // vectors (sp+40), as in the ROM; as a plain local it sits right after `dist`. The one-trip loop makes
        // the id before the table is loaded, which keeps `piece` in r0 through the copies above.
        struct {
            void* p;
        } table;
        table.p = trackPieceCatalog;
        u32 id;
        for (int i = 0; i < 1; i++) {
            id = piece->id;
        }
        TrackPieceInfoView* pieceInfo = getPiece(table.p, id);
        if (up) {
            fx32 lim = trackPieceMaxHeight(selectedPiece);
            if (editorGridIsFull(editorGrid) && trackPieceHasComboIn(table.p, selectedPiece)) {
                lim = 0;
            }
            if (cursor.y < lim) {
                cursorHeight += 0x8000;
                cameraTarget.y += 0x8000;
                cursor.y += 0x8000;
                moved = TRUE;
            }
        } else {
            fx32 lim = 0x2000;
            if (pieceInfo->name1 == 0) {
                lim = 0x859a;
            }
            if (selectedPiece->id == 45 && raceSetup->environment == 2) {
                VecFx32 probe;
                const VecFx32* src = &selectedPiece->position;
                probe.x = src->x;
                probe.y = src->y;
                probe.z = src->z;
                for (s32 i = selectedPiece->gridPos.y; i >= 0; i--) {
                    double y = i << 15;
                    probe.y = (fx32)(y + 0.5);
                    TrackPiece* pieceBelow = editorGridPieceAt(editorGrid, &probe);
                    if (pieceBelow != 0 && pieceBelow->id == 57) {
                        if (i <= 1) {
                            lim = pieceBelow->position.y + 0x8000;
                        } else {
                            lim = pieceBelow->position.y + 0x10000;
                        }
                        break;
                    }
                }
            }
            if (cursor.y > lim) {
                cursorHeight -= 0x8000;
                cameraTarget.y -= 0x8000;
                cursor.y -= 0x8000;
                moved = TRUE;
            }
        }
        if (moved) {
            trackPieceSetPosition(selectedPiece, &cursor);
            if (!commitMove()) {
                cursor = pos;
                cursorHeight = dist;
                cameraTarget = target;
                moved = FALSE;
                trackPieceSetPosition(selectedPiece, &cursor);
                AudioManager* snd = audioManager;
                snd->playSound(soundEffectNamesGetInstance()->unk_2C);
            } else {
                updateCamera(1);
                AudioManager* snd = audioManager;
                snd->playSound(soundEffectNamesGetInstance()->unk_24);
                modified = 1;
                raceTrack->trackInfo.setAuthorTime(0);
                raceTrack->trackInfo.setAuthorRetries(0xff);
            }
        } else {
            AudioManager* snd = audioManager;
            snd->playSound(soundEffectNamesGetInstance()->unk_2C);
        }
    }
    return moved;
}

// EVIDENCE: one level up for the held piece or the cursor (EditorUi button 33, key [1]); liftSelectedPiece(1) for a selected
//   piece. Was func_02099b7c.
BOOL TrackEditor::moveUp() {
    if (wasTouching == 0 && selectedPiece != 0) {
        return liftSelectedPiece(1);
    }
    fx32 lim = 0x98000;
    TrackPiece* newPiece_ = newPiece;
    if (newPiece_ != 0 && newPiece_->id != -1) {
        lim = trackPieceMaxHeight(newPiece_);
    }
    newPiece_ = selectedPiece;
    if (newPiece_ != 0) {
        lim = trackPieceMaxHeight(newPiece_);
        if (editorGridIsFull(editorGrid) && trackPieceHasCombo(selectedPiece)) {
            lim = 0;
        }
    }
    BOOL moved = FALSE;
    if (cursor.y < lim) {
        moved = TRUE;
        cursor.y += 0x8000;
        cursorHeight += 0x8000;
        cameraTarget.y += 0x8000;
        AudioManager* snd = audioManager;
        snd->playSound(soundEffectNamesGetInstance()->unk_24);
    } else {
        AudioManager* snd = audioManager;
        snd->playSound(soundEffectNamesGetInstance()->unk_2C);
    }
    if (moved) {
        updateCamera(1);
    }
    return moved;
}

// EVIDENCE: one level down (EditorUi button 34, key [0]); liftSelectedPiece(0) for a selected piece. Was func_020999e0.
BOOL TrackEditor::moveDown() {
    fx32 lim = 0x2000;
    if (wasTouching == 0 && selectedPiece != 0) {
        return liftSelectedPiece(0);
    }
    TrackPiece* newPiece_ = newPiece;
    if ((newPiece_ != 0 && newPiece_->id != -1) || selectedPiece != 0) {
        TrackPiece* selectedPiece_ = selectedPiece;
        if (selectedPiece_ == 0) {
            selectedPiece_ = newPiece_;
        }
        if (getPiece(trackPieceCatalog, selectedPiece_->id)->name1 == 0) {
            lim = 0x859a;
        }
        if (selectedPiece_->id == 45 && raceSetup->environment == 2) {
            VecFx32 probe;
            const VecFx32* src = &selectedPiece_->position;
            probe.x = src->x;
            probe.y = src->y;
            probe.z = src->z;
            for (s32 i = selectedPiece_->gridPos.y; i >= 0; i--) {
                double y = i << 15;
                probe.y = (fx32)(y + 0.5);
                TrackPiece* pieceBelow = editorGridPieceAt(editorGrid, &probe);
                if (pieceBelow != 0 && pieceBelow->id == 57) {
                    if (i <= 1) {
                        lim = pieceBelow->position.y + 0x8000;
                    } else {
                        lim = pieceBelow->position.y + 0x10000;
                    }
                    break;
                }
            }
        }
    }
    BOOL moved = FALSE;
    if (cursor.y > lim) {
        moved = TRUE;
        cursorHeight -= 0x8000;
        cameraTarget.y -= 0x8000;
        cursor.y -= 0x8000;
        AudioManager* snd = audioManager;
        snd->playSound(soundEffectNamesGetInstance()->unk_24);
    } else {
        AudioManager* snd = audioManager;
        snd->playSound(soundEffectNamesGetInstance()->unk_2C);
    }
    if (moved) {
        updateCamera(1);
    }
    return moved;
}

// EVIDENCE: moves selectedPiece in the grid to where it now is (a copy added, the old one removed, one undo group);
//   FALSE when it does not fit or (puzzle) covers a fixed piece. Was func_02099864.
BOOL TrackEditor::commitMove() {
    void* grid = editorGrid;
    EditorUi* ui = editorUi;
    if (!editorGridFits(grid, selectedPiece)) {
        return FALSE;
    }
    if (isPuzzle && editorGridOverlapsFixed(grid, selectedPiece)) {
        return FALSE;
    }
    s32 k = editorGridNewUndoGroup(grid);
    BOOL ok = TRUE;
    if (editorGridFindOverlap(grid, selectedPiece)) {
        for (TrackPiece* overlap = editorGridFindOverlap(grid, selectedPiece); overlap != 0; overlap = editorGridFindOverlap(grid, selectedPiece)) {
            if (overlap->fixed) {
                ok = FALSE;
                break;
            }
            editorUiOnPieceRemoved(ui, overlap);
            if (!editorGridRemovePiece(grid, overlap, 1, k)) {
                break;
            }
        }
    }
    if (ok) {
        TrackPiece* n = new TrackPiece(*selectedPiece);
        trackPiecePlace(selectedPiece, selectedFromRot, &selectedFromPos);
        editorGridRemovePiece(grid, selectedPiece, 1, k);
        editorGridAddPiece(grid, n, 1, k);
        selectedPiece = n;
        selectedFromPos = selectedPiece->position;
        selectedFromRot = selectedPiece->rotation;
        modified = 1;
        raceTrack->trackInfo.setAuthorTime(0);
        raceTrack->trackInfo.setAuthorRetries(0xff);
    } else {
        cursor = selectedPiece->position;
    }
    return ok;
}

// EVIDENCE: sets the camera: eye at zoom from cameraTarget turned by cameraPitch and cameraYaw (mtxLookAt look-at),
//   forward from cameraYaw; with withZoomLimit, updateZoomLimit. Was func_020996a8.
void TrackEditor::updateCamera(int withZoomLimit) {
    MtxFx43* cameraMatrix = &application->getLayer(0)->camera->matrix;
    VecFx32 offset;
    fx32 dist = zoom;
    offset.x = 0;
    offset.y = dist;
    offset.z = dist;
    MtxFx43 ry;
    fx32 yaw = cameraYaw;
    MTX_RotY43(&ry, FX_SinIdx(radiansToSinIdx(yaw)), FX_CosIdx(radiansToSinIdx(yaw)));
    MtxFx43 rx;
    fx32 pitch = cameraPitch;
    MTX_RotX43(&rx, FX_SinIdx(radiansToSinIdx(pitch)), FX_CosIdx(radiansToSinIdx(pitch)));
    MTX_MultVec33(&offset, (MtxFx33*)&rx, &offset);
    MTX_MultVec33(&offset, (MtxFx33*)&ry, &offset);
    VecFx32 eye;
    VecFx32 up;
    up.x = 0;
    up.y = 0x1000;
    up.z = 0;
    // REVISIT: the sums are made z first (as an inline's arguments would be); the original's form is not known.
    fx32 ez = offset.z + cameraTarget.z;
    fx32 ey = offset.y + cameraTarget.y;
    fx32 ex = offset.x + cameraTarget.x;
    eye.x = ex;
    eye.y = ey;
    eye.z = ez;
    mtxLookAt(cameraMatrix, &eye, &cameraTarget, &up);
    if (withZoomLimit) {
        updateZoomLimit(cameraMatrix);
    }
    forward = FxVec3(0, 0, 0x1000);
    MTX_MultVec33(&forward, (MtxFx33*)&ry, &forward);
}

// EVIDENCE: where the camera's eye leaves the grid's box (y 168, x and z -128..704), as editorUiSetSliderLimit's limit for
//   the zoom slider. Was func_020994c8.
void TrackEditor::updateZoomLimit(MtxFx43* cameraMatrix) {
    FxVec3 p;
    p.x = cameraMatrix->_30;
    p.y = cameraMatrix->_31;
    p.z = cameraMatrix->_32;
    fx32 t = 0;
    fx32 r;

    // REVISIT: a stand-in. p.y is not read again after this test (the lerps' y work is dead), so subtracting in
    // place changes nothing the function does; it is what makes mwcc load p.y with p.x and p.z at the top, keep
    // the denominator in r6 and spill cameraTarget.y, as the ROM does. `p.y - cameraTarget.y` as the argument: 16 more rows.
    p.y -= cameraTarget.y;
    r = ratioFx32(intToFx32(168) - cameraTarget.y, p.y);
    if (r > 0 && r < 0x1000) {
        t = r;
        // The difference is bound to a reference in all four lerps: with its address taken, the stores into it
        // survive the first round of dead-code removal, so the third lerp still has the x and y products the
        // fourth one's difference reads when the sign word of t is made a shared value (the ROM's `asrs r3, r2`
        // before `asrs r1, r0` there). The fourth lerp's own x and y products are dead at once. As a plain local
        // both lerps have the fourth's order.
        const FxVec3& d = vecDiffZYX(p, cameraTarget);
        p = cameraTarget + d * t;
    }

    r = ratioFx32(intToFx32(-128) - cameraTarget.x, p.x - cameraTarget.x);
    if (r > 0 && r < 0x1000) {
        t = r;
        const FxVec3& d = vecDiffZYX(p, cameraTarget);
        p = cameraTarget + d * t;
    }

    r = ratioFx32(intToFx32(704) - cameraTarget.x, p.x - cameraTarget.x);
    if (r > 0 && r < 0x1000) {
        t = r;
        const FxVec3& d = vecDiffZYX(p, cameraTarget);
        p = cameraTarget + d * t;
    }

    r = ratioFx32(intToFx32(-128) - cameraTarget.z, p.z - cameraTarget.z);
    if (r > 0 && r < 0x1000) {
        t = r;
        const FxVec3& d = vecDiffZYX(p, cameraTarget);
        p = cameraTarget + d * t;
    }

    r = ratioFx32(intToFx32(704) - cameraTarget.z, p.z - cameraTarget.z);
    if (r > 0 && r < 0x1000) {
        t = r;
    }
    editorUiSetSliderLimit(editorUi, t);
}

// EVIDENCE: what follows editorGridUndo (EditorUi button 11): drops the selection in select mode, marks the track modified,
//   plays the sound. Was func_02099444.
//   Session 20261217-135014: the undo button after dropping a speed boost block: editorUiUpdate calls editorGridUndo
//   then this (f11096; the boost block gone), clearing the author time/retries.
void TrackEditor::onUndo() {
    if (editMode == 3) {
        selectedPiece = 0;
        hoverPiece = 0;
        editorUiShowPieceMoveButtons(editorUi, 0);
    }
    modified = 1;
    raceTrack->trackInfo.setAuthorTime(0);
    raceTrack->trackInfo.setAuthorRetries(0xff);
    AudioManager* snd = audioManager;
    snd->playSound(soundEffectNamesGetInstance()->unk_38);
}

// EVIDENCE: what follows editorGridRedo (EditorUi button 12), the same as onUndo. Was func_020993c0.
//   Session 20261217-135014: the redo button: editorUiUpdate calls editorGridRedo (which makes the TrackPiece again)
//   then this (f11129; the boost block back).
void TrackEditor::onRedo() {
    if (editMode == 3) {
        selectedPiece = 0;
        hoverPiece = 0;
        editorUiShowPieceMoveButtons(editorUi, 0);
    }
    modified = 1;
    raceTrack->trackInfo.setAuthorTime(0);
    raceTrack->trackInfo.setAuthorRetries(0xff);
    AudioManager* snd = audioManager;
    snd->playSound(soundEffectNamesGetInstance()->unk_38);
}

// EVIDENCE: EditorUi button 10: flips gridShown into gridOverlay->showGrid. Was func_02099398.
void TrackEditor::toggleGrid() {
    gridShown = !gridShown;
    gridOverlay->showGrid = gridShown;
}

// EVIDENCE: EditorUi button 15: cameraTarget to the held piece's cell (or the cursor), then updateCamera. Was func_02099304.
void TrackEditor::centerCamera() {
    TrackPiece* selectedPiece_ = selectedPiece;
    if (selectedPiece_ == 0) {
        selectedPiece_ = newPiece;
    }
    if (selectedPiece_ != 0) {
        VecFx32* centre = &selectedPiece_->centre;
        cameraTarget.x = (fx32)(((fx64)centre->x * FX32_CONST(32) + 0x800) >> 12);
        cameraTarget.y = (fx32)(((fx64)centre->y * FX32_CONST(8) + 0x800) >> 12);
        cameraTarget.z = (fx32)(((fx64)centre->z * FX32_CONST(32) + 0x800) >> 12);
    } else {
        cameraTarget.x = cursor.x;
        cameraTarget.y = cursor.y;
        cameraTarget.z = cursor.z;
    }
    updateCamera(1);
}

// EVIDENCE: EditorUi button 18 outside puzzles: placingTestStart, place mode; the piece placed next is the test drive's
//   start. Was func_020992bc.
void TrackEditor::pickTestStart() {
    if (newPiece != 0) {
        delete newPiece;
        newPiece = 0;
    }
    placingTestStart = 1;
    setEditMode(1);
    heapControl->trimHeap();
}

// EVIDENCE: starts the test drive (EditorUi buttons 18/19 in puzzles, key [5], the start placed): editorTestDriveSetStart,
//   hides the editor, keeps the camera (savedCamera) and fades to testDriveCamera; flips testDriving. Was
//   func_02099054.
//   R2's sessions: partial run (placingTestStart): 20261217-135014 f10807, button 18 (pickTestStart f10761) then the
//   stylus released on the grid (handleInput's release path) puts the test car on the placed piece (a speed trap).
//   Full run (fullRun = 1, from the track's start): the flag button 19 (checkTrack) -> TrackCheckScreen 0x6e finds
//   nothing missing and goes straight back -> enter(0x6e) with editorUi->trackValid calls this (20261217-135014
//   f11164/11165, 20261217-135433 f4196/4197); the run's finish (EditorTestDrive::onFinishLine -> raceHudOnFinish,
//   f12152 / f5184) leads to EditorTestResultScreen (0x2d; made f12253 / f5285, A f12485 / f5517).
void TrackEditor::toggleTestDrive() {
    RaceTrack* raceTrack_ = raceTrack;
    if (placingTestStart) {
        placingTestStart = 0;
        testDrive->fullRun = 0;
        if (newPiece != 0) {
            FxVec3 pos(cursor);
            ((fx32*)&pos)[1] += 0x2000;  // REVISIT: indexed so the ROM's reload of pos.y comes out
            editorTestDriveSetStart(testDrive, 1, &pos, newPiece->rotation);
            delete newPiece;
            newPiece = 0;
        } else {
            setEditMode(3);
            return;
        }
    } else {
        testDrive->fullRun = 1;
        raceSetup->authorTime = raceTrack_->trackInfo.authorTime;
        editorTestDriveSetStart(testDrive, 0, &cursor, 0);
        if (editorGrid->pieceCount == 0) {
            return;
        }
        raceTrack_->respawnCount = 0;
    }
    selectedPiece = 0;
    hoverPiece = 0;
    editorGridUpdateMarkers(editorGrid, 0);
    editorUiHide(editorUi);
    graphicsManagerObject->drawFrame();
    graphicsManager->releaseAllModels();
    CollisionWorldHolder<CollisionWorldBase>::s_instance->releaseMeshes();
    if (raceTrack_->replayMode == 0) {
        playerManagerGetLocalPlayer(playerManager)->setActive(1);
    }
    raceTrack_->detailFollowsCamera = 1;
    MIi_CpuCopyFast(&application->getLayer(0)->camera->matrix, savedCamera, 0x30);
    testDrive->startTestDrive();
    CameraManager* items = cameraManager;
    // REVISIT: the loop is a stand-in for whatever control flow put the index's load first (compiler notes,
    // "Argument before the object").
    s32 idx = 0;
    for (int i = 0; i < 1; i++) {
        idx = raceSetup->environment;
    }
    s32 cameraChoice = getProfileCameraValue(idx);
    testDriveCamera = 2;
    if (cameraChoice == 0) {
        testDriveCamera = 1;
    } else if (cameraChoice == 1) {
        testDriveCamera = 3;
    }
    MIi_CpuCopyFast(savedCamera, cameraManagerGetCamera(items, 5)->getMatrix(), 0x30);
    cameraManagerGetCamera(items, 1)->reset();
    cameraManagerGetCamera(items, 2)->reset();
    cameraManagerGetCamera(items, 3)->reset();
    cameraManagerFadeTo(items, testDriveCamera, 0x666);
    carAudioFadeIn(carAudioGetInstance(), 0);
    testDriving = !testDriving;
}

// EVIDENCE: raceTrackSetPieces(editorGrid) through testDrive (editorTestDriveSetPieces) and the track's detail at the camera;
//   EditorUi calls it after counting the pieces. Was func_02098ff8.
void TrackEditor::syncRaceTrack() {
    editorTestDriveSetPieces(testDrive);
    MtxFx43* cameraMatrix = &application->getLayer(0)->camera->matrix;
    raceTrackUpdateDetail(raceTrack, (VecFx32*)&cameraMatrix->_30, 1);
}

// EVIDENCE: EditorUi button 5: to state 0x6c, or to the save query 0x6b when the track is modified (not in puzzles or with
//   cheats). Was func_02098f6c.
void TrackEditor::quit() {
    quitAfterSave = 0;
    if (isPuzzle || !modified || progression->cheats) {
        fadeToState(0x6c, 0, 1);
    } else {
        fadeToState(0x6b, 0, 1);
    }
}

// EVIDENCE: EditorUi button 17: to the load screen 0x70, or to the query 0x6f first when the track is modified. Was
//   func_02098ee8.
void TrackEditor::openLoadScreen(int unused) {
    quitAfterSave = 0;
    if (modified == 0) {
        fadeToState(0x70, 1, 1);
        return;
    }
    editorUiShowHelp(editorUi, 17, 0);
    fadeToState(0x6f, 0, 1);
}

// EVIDENCE: fades the screens (hideTop_ top, hideBottom_ bottom) and switches to next once faded (fading, nextState; update). Was
//   func_02098e98.
void TrackEditor::fadeToState(s32 next_, BOOL hideTop_, BOOL hideBottom_) {
    hideTop = hideTop_;
    hideBottom = hideBottom_;
    brightnessFadeToWhite(brightnessFade, hideBottom_ ? 0x3f : 0, hideTop_ ? 0x3f : 0, 246);
    fading = 1;
    nextState = next_;
}

// EVIDENCE: saves the grid into slot: TrackInfo dated, author from the profile, trackLoaderPack, SavedTracks::storeTrack;
//   clears modified; with showSaveScreen starts the write (saveScreenStart). Was func_02098dd0.
//   Session 20261217-135433 (no cheats): save button -> SaveTrackScreen (0x71, f5692) -> NEW SLOT (f5796,
//   blankSlotEntry) -> FileNameEntryScreen (0x74, f5815; name accepted f5889) -> SaveTrackScreen again (f5908) ->
//   enter(0x71) with editorUi->saveSlot calls this (f5909): stampDate, trackLoaderPack, setTrackSaved,
//   SavedTracks::storeTrack, saveScreenStart; SaveScreen (0x55) then runs SaveTables::save (f5944).
void TrackEditor::saveTrack(s32 slot, BOOL showSaveScreen) {
    u8 buf[0x250];
    SavedTracks* save = savedTracks;
    save->savedCount();
    RaceSetup* list = raceSetup;
    TrackInfo* rec = &raceTrack->trackInfo;
    rec->stampDate();
    rec->environment = (TrackEnvironment)list->environment;
    rec->timeOfDay = list->timeOfDay;
    // REVISIT: the ROM reads the profile table, then makes the destination, then indexes the table; the loop is the
    // stand-in that orders it (docs/2026-11-30_mwcc_compiler_behaviour.md, "Argument before the object").
    SaveTables* saveTables_ = saveTables;
    AuthorName* dst;
    for (int i = 0; i < 1; i++) {
        dst = (AuthorName*)rec->authorName;
    }
    *dst = *(AuthorName*)((Profile*)saveTables_->tables[saveTables_->profile * 3].table)->name;
    void* packedSize = trackLoaderPack(trackLoader, rec, editorGrid, buf, 0x250);
    ((ProfileProgress*)saveTables->tables[saveTables->profile * 3 + 2].table)->setTrackSaved();
    modified = 0;
    save->storeTrack(slot, (u32)packedSize, buf);
    if (showSaveScreen) {
        saveScreenStart(0x56, 2, 1, 3);
    }
}

// EVIDENCE: loads saved track slot: SavedTracks::readTrack (on error saveScreenShowResult and back to 0x55), trackLoaderUnpack,
//   editorGridAddPieces; clears modified. Was func_02098cf0.
//   Session 20261217-135433: load button (openLoadScreen f6252) -> LoadTrackScreen (0x70, f6271; slot chosen f6375)
//   -> enter(0x70) with editorUi->loadSlot: raceSetupSetRace and switchMode(1, 0x56) (f6396) -> the editor's enter
//   after the reload calls this (f6527): restart, SavedTracks::readTrack, trackLoaderUnpack, SavedTracks::getInfo.
void TrackEditor::loadTrack(s32 slot) {
    restart(TRUE);
    SavedTracks* save = savedTracks;
    u16 size;
    s32 error;
    void* data = save->readTrack(slot, &size, &error);
    if (error) {
        editorUiHide(editorUi);
        audioManagerFadeOutAll(audioManager, 0);
        saveScreenShowResult(error, 0, 5, 0);
        fadeToState(0x55, 1, 1);
        return;
    }
    std::vector<u32> pieces;
    TrackInfo* rec = &raceTrack->trackInfo;
    trackLoaderUnpack(trackLoader, rec, data, size, &pieces);
    save->getInfo(slot, rec);
    editorGridAddPieces(editorGrid, &pieces, 0);
    modified = 0;
}

// EVIDENCE: zoom from the EditorUi zoom slider, then updateCamera. Was func_02098c94.
void TrackEditor::setZoom(fx32 zoom_, int withZoomLimit) {
    zoom = zoom_;
    updateCamera(withZoomLimit);
    MtxFx43* cameraMatrix = &application->getLayer(0)->camera->matrix;
    raceTrackUpdateDetail(raceTrack, (VecFx32*)&cameraMatrix->_30, 0);
}

// EVIDENCE: the editing mode: 0 draw (road painter; EditorUi button 7), 1 place (a piece chosen), 2 delete (button 8), 3 select
//   (button 9); shown with editorUiShowMode. Was func_02098b48.
void TrackEditor::setEditMode(int mode) {
    EditorUi* ui = editorUi;
    switch (mode) {
    case 1:
        {
            // REVISIT: the loop is a stand-in for whatever control flow put the argument's load first (compiler
            // notes, "Argument before the object").
            int family = 0;
            for (int i = 0; i < 1; i++) {
                family = ui->selectedPiece;
            }
            roadPainterSetFamily(roadPainter, (u8)family);
        }
        editorUiShowPieceMoveButtons(ui, 0);
        if (editMode != 1) {
            selectedPiece = 0;
            hoverPiece = 0;
            grabOffset.x = 0;
            grabOffset.y = 0;
            grabOffset.z = 0;
            editMode = 1;
            editorUiShowMode(ui, editMode);
        }
        break;
    case 0:
        editorUiShowPieceMoveButtons(ui, 0);
        if (editMode != 0) {
            editMode = 0;
            roadPainterReset(roadPainter);
            selectedPiece = 0;
            hoverPiece = 0;
            if (newPiece != 0) {
                delete newPiece;
                newPiece = 0;
            }
            editorUiShowMode(ui, editMode);
        }
        break;
    case 2:
        editorUiShowPieceMoveButtons(ui, 0);
        if (editMode != 2) {
            selectedPiece = 0;
            hoverPiece = 0;
            editMode = 2;
            editorUiShowMode(ui, editMode);
        }
        break;
    case 3:
        grabOffset.x = 0;
        grabOffset.y = 0;
        grabOffset.z = 0;
        if (editMode == 3) {
            selectedPiece = 0;
            hoverPiece = 0;
            editorUiShowPieceMoveButtons(ui, 0);
        } else {
            editMode = 3;
            editorUiShowMode(ui, editMode);
        }
        break;
    }
}

// EVIDENCE: EditorUi button 19 outside puzzles: the grid's pieces into raceTrack with finish lines and checkpoints, then the
//   track check screen (state 110). Was func_02098ad8.
//   R2's sessions: the flag button (editorUiUpdate): 20261217-135433 f4194 and 20261217-135014 f11162 (a valid track:
//   TrackCheckScreen::enter goes back at once, f4196 / f11164, and a full test run follows), 20261217-135014 f12920
//   after Clear All (TrackCheckScreen stays and shows "Validate1StartPiece", f12922).
void TrackEditor::checkTrack() {
    selectedPiece = 0;
    hoverPiece = 0;
    heapControl->trimHeap();
    triggerListClear(triggerList);
    RaceTrack* raceTrack_ = raceTrack;
    raceTrackSetPieces(raceTrack_, editorGrid, 0);
    raceTrackMakeFinishLines(raceTrack_);
    raceTrackMakeCheckpoints(raceTrack_);
    stateMachine->setNextState(110);
    editorUiHideBottom(editorUi);
}

// EVIDENCE: makes newPiece of piece id at the cursor (height kept inside the piece's limits) and enters place mode; id 0
//   drops it. Was func_02098994.
void TrackEditor::takePiece(u32 id, BOOL keep) {
    if (id == 0) {
        grabOffset.x = 0;
        grabOffset.y = 0;
        grabOffset.z = 0;
        if (newPiece != 0) {
            delete newPiece;
            newPiece = 0;
        }
        return;
    }
    setEditMode(1);
    if (keep || newPiece != 0) {
        return;
    }
    void* table = trackPieceCatalog;
    TrackPieceInfoView* piece = getPiece(table, id);
    TrackPieceShapeView* info = getShape(table, piece->shapeId);
    fx32 height = (fx32)(((fx64)intToFx32(20 - info->sy) * FX32_CONST(8) + 0x800) >> 12);
    if (hasCombo(table, id)) {
        height = (fx32)((double)((16 - info->sy) << 15) + 0.5);
    }
    if (piece->name2 == 0) {
        height = 0;
        cursorHeight = 0xc000;
        cameraTarget.y = height;
    }
    fx32 lo = 0x59a;
    if (piece->name1 == 0) {
        lo = 0x859a;
    }
    if (cursor.y > height + 0x59a) {
        cursor.y = height + 0x59a;
    }
    if (cursor.y < lo) {
        cursor.y = lo;
    }
    newPiece = new TrackPiece(id, &cursor, 0);
}

// EVIDENCE: whether the piece (newPiece, the chosen one or selectedPiece) placed at cell (x, y) stays inside the 20 x 20
//   grid. Was func_02098820.
BOOL TrackEditor::fitsGrid(s32 x, s32 y) {
    if (newPiece != 0) {
        x -= fitsGrid_round(FX_Div(grabOffset.x, FX32_CONST(32)));
        y -= fitsGrid_round(FX_Div(grabOffset.z, FX32_CONST(32)));
    }
    if (x < 0 || x >= 20 || y < 0 || y >= 20) {
        return FALSE;
    }
    s32 mode = editMode;
    if (mode == 2 || mode == 4 || mode == 0) {
        return TRUE;
    }
    u32 id = 0;
    s32 rot = 0;
    if (mode == 1) {
        if (newPiece != 0) {
            id = newPiece->shapeId;
            rot = newPiece->rotation;
        } else {
            s32 sel = editorUi->selectedPiece;
            if (sel != 0) {
                id = getShapeId(trackPieceCatalog, sel);
            }
        }
    } else if (selectedPiece != 0) {
        id = selectedPiece->shapeId;
        rot = selectedPiece->rotation;
    }
    TrackPieceShapeView* info = getShape(trackPieceCatalog, id);
    rot &= 1;
    s32 w = rot ? info->sz : info->sx;
    s32 h = rot ? info->sx : info->sz;
    if (x - (w - 1) >= 0 && y < 20 - (h - 1)) {
        return TRUE;
    }
    return FALSE;
}

// EVIDENCE: a new track's names: the profile's name as author, "<environment text><n>" with the first n no saved track
//   has. Was func_02098704.
void TrackEditor::makeDefaultName() {
    RaceSetup* list = raceSetup;
    RaceTrack* raceTrack_ = raceTrack;
    if ((u8)raceTrack_->trackInfo.authorName[0] == 0) {
        copyString(raceTrack_->trackInfo.authorName, makeDefaultName_name());
    }
    const char* env;
    if (list->environment == 0) {
        env = "StadiumEnvironment";
    } else if (list->environment == 1) {
        env = "DesertEnvironment";
    } else if (list->environment == 2) {
        env = "RallyEnvironment";
    }
    s32 i = 1;
    BOOL done = FALSE;
    char buf[0x100];
    do {
        TextTable* texts = textTable;
        formatString(buf, 0x100, "%s%d", textTableGetText(texts, textTableFindId(texts, env)), i);
        toUpperLatin1(buf);
        SavedTracks* save = savedTracks;
        TrackInfo rec;
        BOOL used;
        s32 j = 0;
        if (save->savedCount() > 0) {
            do {
                save->getInfo(j, &rec);
                if (compareStrings(rec.trackName, buf) == 0) {
                    used = TRUE;
                    goto found;
                }
                j++;
            } while (j < save->savedCount());
        }
        used = FALSE;
    found:
        if (!used) {
            done = TRUE;
        }
        i++;
    } while (!done);
    copyString(raceTrack_->trackInfo.trackName, buf);
}

#include <nitro/code32.h>
// Overlay 2's vtable (0x0212dcd8) and PuzzleTestDrive's (0x020e2ec8, src/race/puzzle_test_drive.cpp) have this in their canRestart (vf11) slots.
BOOL EditorTestDrive::canRestart() {
    return restartAllowed;
}

BOOL TrackEditor::canRestart() {
    return testDrive->canRestart();
}
#include <nitro/codereset.h>

