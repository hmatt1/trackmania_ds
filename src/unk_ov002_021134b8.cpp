// Overlay 2, 0x021134b8..0x02116a2c (.text), 0x0212d420..0x0212d4bc (.data), 0x0212e598..0x0212e5bc (.bss), __sinit
// 0x0212c3d8 (.init, .ctor 0x0212c728): one translation unit, all ARM code.
//
// RaceTrack (raceTrack, 0x24c4 bytes): the race. It holds the track's pieces (unk_60, unk_5C of
// them, TrackPiece), a 20 x 20 x 20 grid of their indices (unk_25C, [y][x][z], 0xff for none), the start piece
// (startPiece), the pieces near the camera (nearPieces) and the nine closest pieces it shows in detail (detailPieces, their
// distances in detailDistances). raceTrackLoad loads the track, raceTrackFillGrid fills the grid, raceTrackMakeCheckpoints
// and raceTrackMakeFinishLines make its checkpoints ("cp%d") and finish lines ("finish") as triggers.
//
// The two trigger classes (FinishLineTrigger, the finish, and CheckpointTrigger, a checkpoint) are gaTrigger's
// (src/unk_020a6b5c.cpp) twins with another part at 0xf4; their slots are the template-like copies at the end of the
// object (0x0211655c..0x02116a2c). Their pools are shared with the trigger list (src/unk_ov002_0210f770.cpp).
// The functions come in the reverse of their order here. Names are placeholders except where the code shows what a
// thing is.
//
// Linked (2026-12-14). All 53 functions and the __sinit are C that matches (the last two since 2026-12-16).
#include <nitro.h>
#include <stdio.h>
#include <string.h>
#include <string>
#include <vector>

#include "unk_020065f0.h"
#include "unk_0203df5c.h"
#include "unk_02042600.h"
#include "unk_020578d4.h"
#include "unk_020a6154.h"
#include "unk_020a6a88.h"
#include "unk_020ffc58.h"

#include <nitro/code32.h>

// ---- what the unit uses from elsewhere (dsd's names) ----

// What a piece's model points to: its place (a matrix, the position in its last row).
// EVIDENCE: a view of Visual3d (matrix at 0x20); this file's Visual3dView is another subset. Was Unk_ov002_0212e598_Node.
struct Visual3dMatrixView {
    u8 unk_00[0x20];
    MtxFx43 matrix;  // See src/unk_020559dc.h (Visual3d). Was unk_20.
};

// What TrackPieceView::getModel gives (src/unk_020986dc.cpp's Visual3dView, a Visual3d); only what is used here.
// EVIDENCE: a partial view of Visual3d (src/unk_020559dc.h). Was Unk_ov002_0212e598_94.
struct Visual3dView : virtual RefCounted {
    u8 unk_04[4];
    u8 drawOrder;  // See src/unk_020578d4.h (Visual). Was unk_08.
    u8 unk_09[0x86 - 0x09];
    u8 useAnimFrame : 1;  // See src/unk_020559dc.h (Visual3d). Was unk_86_0.
    u8 shadowVolume : 1;  // See src/unk_020559dc.h. Was unk_86_1.
    u8 useAmbient : 1;  // See src/unk_020559dc.h. Was unk_86_2.
    u8 useDiffuse : 1;  // See src/unk_020559dc.h. Was unk_86_3.
    u8 useAlpha : 1;  // See src/unk_020559dc.h. Was unk_86_4.
    u8 cull : 1;  // See src/unk_020559dc.h. Was unk_86_5.
};

// A piece of the track (0xc0 bytes; overlay 2's 0x0210a098 makes it); only what is used here.
struct TrackPiece {
    s32 id;  // its kind (0x39, 0x2d, 0x81 tested) See src/unk_ov002_02106a20.cpp. Was unk_00.
    u32 shapeId;  // See src/unk_ov002_02106a20.cpp. Was unk_04.
    u8 unk_08[0x1c];
    u8 dupIndex;   // its index in raceTrackFindNeighboursOfKind's array. See src/unk_ov002_02106a20.cpp. Was unk_24.
    u8 checkpointNumber;   // its checkpoint number See src/unk_ov002_02106a20.cpp. Was unk_25.
    u8 unk_26[2];
    VecFx32 position;  // See src/unk_ov002_02106a20.cpp. Was unk_28.
    VecFx32 gridPos;  // its place on the grid (whole numbers) See src/unk_ov002_02106a20.cpp. Was unk_34.
    u8 unk_40[0xc];
    VecFx32 centre;  // See src/unk_ov002_02106a20.cpp. Was unk_4C.
    fx32 size;  // See src/unk_ov002_02106a20.cpp. Was unk_58.
    u8 cull;  // See src/unk_ov002_02106a20.cpp. Was unk_5C.
    u8 unk_5D[0x94 - 0x5d];
    Visual3dMatrixView* model;  // See src/unk_ov002_02106a20.cpp. Was unk_94.
    u8 unk_98[4];
    u8 rotation;   // its turn (0..3) See src/unk_ov002_02106a20.cpp. Was unk_9C.
    u8 collisionEnabled;  // See src/unk_ov002_02106a20.cpp. Was unk_9D.
    u8 unk_9E[0xb0 - 0x9e];
    s32 pillars;  // set: it stands on pillars See src/unk_ov002_02106a20.cpp. Was unk_B0.
    u8 unk_B4[0xc0 - 0xb4];

    ~TrackPiece();
};

// The main module's class with the counted getter of a piece's model (src/unk_020986dc.cpp).
// REVISIT: the pieces are read through a cast to it.
// (TrackPieceView, src/unk_020986dc.cpp; was Unk_0209d25c_e598Elem.)
struct TrackPieceView {
    RefPtr<Visual3dView> getModel();
};

static inline TrackPieceView* Unk_ov002_0212e598_elem(TrackPiece* piece) {
    return (TrackPieceView*)piece;
}

// What overlay 2's 0x02126ee4 gives for a kind.
// EVIDENCE: a view of TrackPieceInfo (id, cost, envCost, trigger offsets). Was Unk_ov002_0212e598_Entry.
struct TrackPieceInfoView {
    u8 id;  // See src/unk_ov002_021267d4.cpp (TrackPieceInfo). Was unk_00.
    u8 unk_01[7];
    u8 cost;  // See src/unk_ov002_021267d4.cpp (TrackPieceInfo). Was unk_08.
    u8 envCost;  // See src/unk_ov002_021267d4.cpp (TrackPieceInfo). Was unk_09.
    u8 unk_0A[0x3c - 0x0a];
    fx32 triggerOffsetZ;  // See src/unk_ov002_021267d4.cpp (TrackPieceInfo). Was unk_3C.
    fx32 triggerOffsetY;  // See src/unk_ov002_021267d4.cpp (TrackPieceInfo). Was unk_40.
    fx32 triggerScaleX;  // See src/unk_ov002_021267d4.cpp (TrackPieceInfo). Was unk_44.
    fx32 triggerScaleY;  // See src/unk_ov002_021267d4.cpp (TrackPieceInfo). Was unk_48.
};

// What overlay 2's 0x02126f2c gives for an id: the piece's size (sx x sy x sz cells).
// EVIDENCE: a view of TrackPieceShape (sx, sy, sz). Was Unk_ov002_0212e598_Info.
struct TrackPieceShapeView {
    u8 unk_00[8];
    u8 sx;  // See src/unk_ov002_021267d4.cpp (TrackPieceShape). Was unk_08.
    u8 sy;  // Was unk_09.
    u8 sz;  // Was unk_0A.
};

struct TrackPieceCatalog {
    TrackPieceInfoView* getPiece(s32 pieceId);
    TrackPieceShapeView* getShape(s32 shapeId);
};

// The object at state (src/unk_02006588.h's RaceState); only what is used here, with RaceState's slot names.
// EVIDENCE: a view of RaceState (raceTrack->state; restart..canRestart, checkpointsPassed). Was Unk_ov002_0212e598_58.
struct RaceStateView {
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void restart(BOOL toStart);
    virtual void onFinishLine(s32 unused);
    virtual void onCheckpoint(s32 pieceIndex, u8 checkpointNumber);
    virtual BOOL canRestart();
    u8 unk_04[0x40 - 0x04];
    u32 checkpointsPassed;  // See src/unk_02006588.h (RaceState). Was unk_40.
};

// One of cameraManager's items (overlay 2's 0x0211dc34 gives them).
// EVIDENCE: a view of CameraController (cameraManagerGetCamera's result; its slots reset 6, getMatrix 8 and
//   getWeight 9, the rest left as slot numbers). Was Unk_ov002_0212e598_Item.
struct CameraControllerView {
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void reset();
    virtual void vf7();
    virtual MtxFx43* getMatrix();
    virtual fx32 getWeight();
};

// EVIDENCE: a view of CameraManager (cameraManager; fovKick, fovKickRising). Was Unk_ov002_0212e598_Bac.
struct CameraManagerView {
    u8 unk_00[0x28];
    s32 fovKick;  // See src/unk_ov002_0211d9b0.cpp (CameraManager). Was unk_28.
    u8 fovKickRising;  // See src/unk_ov002_0211d9b0.cpp (CameraManager). Was unk_2C.
};

// EVIDENCE: a view of TrackScene (trackScene; startPosition at 0xe8). Was Unk_ov002_0212e598_Bb8.
struct TrackSceneView {
    u8 unk_00[0xe8];
    VecFx32 startPosition;  // startMatrix's position row. See src/unk_ov002_02120bf4.cpp. Was unk_E8.
};

// EVIDENCE: a view of Player (velocity at 0x94). Was Unk_ov002_0212e598_Player.
struct PlayerView {
    u8 unk_00[0x94];
    VecFx32 velocity;  // See src/unk_ov002_02110e00.h (Player). Was unk_94.
};

// EVIDENCE: a view of PlayerManager (players, localPlayerIndex). Was Unk_ov002_0212e598_Players.
struct PlayerManagerView {
    PlayerView** players;  // a std::vector's start; see src/unk_ov002_0211fa40.cpp. Was unk_00.
    u8 unk_04[0x34 - 0x04];
    s32 localPlayerIndex;  // the index of the player on this console; see src/unk_ov002_0211fa40.cpp. Was unk_34.
};

// EVIDENCE: a view of TrackEditor (testDriving at 0xe5). Was Unk_ov002_0212e598_3634_1C.
struct TrackEditorView {
    u8 unk_00[0xe5];
    u8 testDriving;  // TrackEditor's (the state in modes 6/7). See src/unk_020986dc.cpp. Was unk_E5.
};

// EVIDENCE: a view of StateMachine (stateMachine; current at 0x1c). Was Unk_ov002_0212e598_3634.
struct StateMachineView {
    u8 unk_00[0x1c];
    TrackEditorView* current;  // See src/unk_02042aa4.h (StateMachine). Was unk_1C.
};

// The received track (networkGame); only what is used here.
// EVIDENCE: a view of NetworkGame (networkGame; inNetworkGame, trackData, trackDataSize). Was Unk_ov002_0212e598_3618.
struct NetworkGameView {
    u8 unk_000[0xb7];
    u8 inNetworkGame;  // See src/unk_0203ff90.h (NetworkGame). Was unk_0B7.
    u8 unk_0B8[0xd8 - 0xb8];
    u8 trackData[0x8d8 - 0xd8];  // See src/unk_0203ff90.h (NetworkGame). Was unk_0D8.
    s32 trackDataSize;  // See src/unk_0203ff90.h (NetworkGame). Was unk_8D8.
};

// EVIDENCE: a view of GraphicsManager (graphicsManager; slot 13 getPolygonCount). Was Unk_ov002_0212e598_04a0.
struct GraphicsManagerView {
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual s32 getPolygonCount();  // GraphicsManager::getPolygonCount
};

struct RecordingManager {
    u8 unk_00[0x10];
    s32 currentRecording;
    void startRecording();
};

struct PlayerCarList {
    void updateLods();
};

struct RetriesPanel {
    u8 unk_00[0x30];
    void setRetries(s32 retries_);
};

// The HUD (src/unk_ov002_0212e5c0.h's RaceHud); retriesPanel is an RetriesPanel.
// EVIDENCE: a view of RaceHud (raceHud; retriesPanel at 0x264). Was Unk_ov002_0212e598_Hud.
struct RaceHudView {
    u8 unk_000[0x264];
    RetriesPanel retriesPanel;  // See src/unk_ov002_0211a91c.cpp. Was unk_264.
};

struct CarAudio {
    u8 unk_00[0x318];
    CarAudio();
};

struct TriggerList;

// The part of a checkpoint (src/unk_020aac48.cpp).
struct CheckpointTriggerPart {
    s32 pieceIndex;
    u8 armed;

    CheckpointTriggerPart(Trigger* base, const char* name, const MtxFx43* matrix);
    void setMatrix(const MtxFx43* matrix);
    void setPosition(const VecFx32* position);
    void reset(const MtxFx43* matrix);
    void update();
    void onLeave(int playerIndex);
    void onStay(int playerIndex);
    void onEnter(int playerIndex);
};

// The part of a finish line; its functions are overlay 2's 0x0212679c..0x021267d0 (src/unk_ov002_0212437c.cpp,
// C linkage there).
// EVIDENCE: FinishLineTrigger's part (at 0xf4), as CheckpointTriggerPart is CheckpointTrigger's: its slots call
//   finishLinePartSetMatrix/SetPosition/Reset/Update/OnEnter/OnStay/OnLeave, its constructor finishLinePartInit.
//   Was Unk_ov002_021267d0.
struct FinishLineTriggerPart {
    u32 unk_00;
};

struct RaceTrack;

extern "C" {
extern RaceTrack* raceTrack;
extern TrackPieceCatalog* trackPieceCatalog;
extern TriggerList* triggerList;
extern CarAudio* carAudio;
extern RaceHudView* raceHud;
extern void* trackLoader;
extern u8 showPieceMarkers;
extern CameraManagerView* cameraManager;
extern TrackSceneView* trackScene;
extern PlayerManagerView* playerManager;
extern PlayerCarList* playerCarList;
extern GraphicsManagerView* graphicsManagerObject;
extern RecordingManager* recordingManager;
extern StateMachineView* stateMachine;
extern NetworkGameView* networkGame;

const char* raceSetupGetDifficultyName(RaceSetup* self);
const char* raceSetupGetEnvironmentShortName(RaceSetup* self);

void finishLinePartInit(FinishLineTriggerPart* p, Trigger* base, const char* name, const MtxFx43* m);
void finishLinePartOnEnter(FinishLineTriggerPart* p, int i);
void finishLinePartOnStay(FinishLineTriggerPart* p, int i);
void finishLinePartOnLeave(FinishLineTriggerPart* p, int i);
void finishLinePartUpdate(FinishLineTriggerPart* p);
void finishLinePartReset(FinishLineTriggerPart* p, const MtxFx43* m);
void finishLinePartSetPosition(FinishLineTriggerPart* p, const VecFx32* v);
void finishLinePartSetMatrix(FinishLineTriggerPart* p, const MtxFx43* m);

void triggerListAdd(TriggerList* self, Trigger* trigger);
void triggerListReset(TriggerList* self);
BOOL trackPieceIsCheckpoint(TrackPiece* self);
BOOL trackPieceIsMultilap(TrackPiece* self);
BOOL trackPieceIsFinish(TrackPiece* self);
BOOL trackPieceIsStart(TrackPiece* self);
void trackPieceGetGridPos(TrackPiece* self, s32* x, s32* y, s32* z);
void trackPieceUpdatePillars(TrackPiece* self, VecFx32* oldPos, BOOL force);
void trackPieceSetLowModelTranslucent(TrackPiece* self, int useAlpha);
void trackPieceSetDetailLevel(TrackPiece* self, int detailLevel, u8 lowOrderOffset);
void trackPieceSetDupCollision(TrackPiece* self, int dupIndex);
void trackPieceSetCollision(TrackPiece* self, int collisionEnabled);
u8* rotateShapeGrid(u8 turn, TrackPieceShapeView* info);
void trackLoaderLoadTrack(void* p, TrackInfo* rec, const char* name, std::vector<u32>* v);
void trackLoaderUnpack(void* p, TrackInfo* rec, void* data, u16 size, std::vector<u32>* out);
void trackSceneSetStartModel(TrackSceneView* self, Visual3dView* startModel);
void trackSceneUpdate(TrackSceneView* p);
void playerManagerResetAll(PlayerManagerView* self);
CameraControllerView* cameraManagerGetCamera(CameraManagerView* self, s32 kind);
s32 cameraManagerGetChosenKind(CameraManagerView* self);
void cameraManagerSetChosenKind(CameraManagerView* self, s32 kind);
void cameraManagerSwitchTo(CameraManagerView* self, s32 kind, s32 reset);
void cameraManagerUpdate(CameraManagerView* self, void* target, VecFx32* vel, s32 flag);
MtxFx43* getPlayerCarMatrix(PlayerView* self);
void carAudioReset(CarAudio* self);
void raceHudReset(RaceHudView* self);
void raceHudOnCheckpoint(RaceHudView* self, u8 checkpointNumber);
void raceHudRestart(RaceHudView* self, BOOL withCountdown);
}

// ---- the triggers ----

// REVISIT: as in src/unk_ov002_0210f770.cpp (the same names, which the link needs): the two pools of triggers,
// class templates' static members. Defined in the reverse of that file's order: this object's __sinit makes the
// 10-block pool first.
// EVIDENCE: CheckpointTrigger's operator new/delete use the 15-block pool, FinishLineTrigger's the 10-block one.
//   Were Unk_ov002_0212e528_T, Unk_ov002_0212e560_T.
template <int N>
struct CheckpointTriggerPool {
    static ObjectPool s_pool;
};

template <int N>
ObjectPool CheckpointTriggerPool<N>::s_pool(15, "gaTrigger");

template <int N>
struct FinishLineTriggerPool {
    static ObjectPool s_pool;
};

template <int N>
ObjectPool FinishLineTriggerPool<N>::s_pool(10, "gaTrigger");

// REVISIT: the two trigger classes are written as class templates (with a dummy parameter), as the plane and box
// triggers of src/unk_ov002_0211e7ac.cpp: their functions come after all of this file's own with std::string's
// destructor inlined in each D0, which is how class templates' members come out. The byte isDebugDrawn/setDebugDrawn read and write is
// each one's static member.

// A checkpoint (vtable 0x0212d458, 0xfc bytes).
template <int N>
// EVIDENCE: raceTrackMakeCheckpoints makes one per checkpoint piece, named "cp%d"; its part
//   (CheckpointTriggerPart) reports it to raceTrackOnCheckpoint. Was Unk_ov002_0212d458 (the template
//   Unk_ov002_0212d458_T).
struct CheckpointTrigger_T : Trigger {
    TriggerPlane plane;  // EVIDENCE: the plane testPoint checks the players' points against (crossedInside), reset from the trigger's matrix. Was unk_80.
    CheckpointTriggerPart part;  // EVIDENCE: the CheckpointTriggerPart testPoint reports enter/stay/leave to (raceTrackMakeCheckpoints sets its pieceIndex). Was unk_F4.

    CheckpointTrigger_T(const char* name_, const MtxFx43* matrix_) : Trigger(name_, matrix_), plane(matrix_), part(this, name_, matrix_) {}
    virtual ~CheckpointTrigger_T() {}
    virtual void setPosition(const VecFx32* position) {
        Trigger::setPosition(position);
        plane.setCenter(position);
        part.setPosition(position);
    }
    virtual void setMatrix(const MtxFx43* matrix_) {
        Trigger::setMatrix(matrix_);
        part.setMatrix(matrix_);
    }
    virtual void vf4(fx32 scale) { plane.func_020a68d0(); }
    virtual void resetPoint(int playerIndex, const VecFx32* point) {
        plane.recordSide(playerIndex, point);
        insideMask &= ~(1 << playerIndex);
    }
    virtual void testPoint(int playerIndex, const VecFx32* point) {
        if (enabled) {
            s32 bit = 1 << playerIndex;
            u8 b = 0;
            if (plane.crossedInside(point, playerIndex, &b)) {
                if (!(insideMask & bit)) {
                    part.onEnter(playerIndex);
                    insideMask |= bit;
                } else {
                    part.onStay(playerIndex);
                }
            } else if (insideMask & bit) {
                insideMask &= ~bit;
                part.onLeave(playerIndex);
            }
        } else {
            insideMask = 0;
        }
    }
    virtual void reset() {
        Trigger::reset();
        plane.setFromMatrix(&savedMatrix);
        part.reset(&savedMatrix);
        insideMask = 0;
    }
    virtual void update() { part.update(); }
    virtual void drawDebug(const MtxFx43* matrix_) { plane.drawDebug(matrix_); }
    virtual u8 isDebugDrawn() { return s_unk; }
    virtual void setDebugDrawn(u8 drawn);

    static void* operator new(size_t size) {
        return poolAlloc(&CheckpointTriggerPool<0>::s_pool, size, size);
    }
    static void operator delete(void* p, size_t size) {
        poolFree(&CheckpointTriggerPool<0>::s_pool, p, size, size);
    }

    static u8 s_unk;
};

template <int N>
u8 CheckpointTrigger_T<N>::s_unk;

typedef CheckpointTrigger_T<0> CheckpointTrigger;

// A finish line (vtable 0x0212d420, 0xf8 bytes).
template <int N>
// EVIDENCE: raceTrackMakeFinishLine makes it, named "finish"; its part's onEnter (finishLinePartOnEnter) calls
//   raceTrackOnFinishLine. Was Unk_ov002_0212d420 (the template Unk_ov002_0212d420_T).
struct FinishLineTrigger_T : Trigger {
    TriggerPlane plane;  // EVIDENCE: as CheckpointTrigger's. Was unk_80.
    FinishLineTriggerPart part;  // EVIDENCE: the finish line's part (finishLinePartInit/OnEnter/...). Was unk_F4.

    FinishLineTrigger_T(const char* name_, const MtxFx43* plane_) : Trigger(name_, plane_), plane(plane_) {
        finishLinePartInit(&part, this, name_, plane_);
    }
    virtual ~FinishLineTrigger_T() {}
    virtual void setPosition(const VecFx32* position) {
        Trigger::setPosition(position);
        plane.setCenter(position);
        finishLinePartSetPosition(&part, position);
    }
    virtual void setMatrix(const MtxFx43* matrix_) {
        Trigger::setMatrix(matrix_);
        finishLinePartSetMatrix(&part, matrix_);
    }
    virtual void vf4(fx32 scale) { plane.func_020a68d0(); }
    virtual void resetPoint(int playerIndex, const VecFx32* point) {
        plane.recordSide(playerIndex, point);
        insideMask &= ~(1 << playerIndex);
    }
    virtual void testPoint(int playerIndex, const VecFx32* point) {
        if (enabled) {
            s32 bit = 1 << playerIndex;
            u8 b = 0;
            if (plane.crossedInside(point, playerIndex, &b)) {
                if (!(insideMask & bit)) {
                    finishLinePartOnEnter(&part, playerIndex);
                    insideMask |= bit;
                } else {
                    finishLinePartOnStay(&part, playerIndex);
                }
            } else if (insideMask & bit) {
                insideMask &= ~bit;
                finishLinePartOnLeave(&part, playerIndex);
            }
        } else {
            insideMask = 0;
        }
    }
    virtual void reset() {
        Trigger::reset();
        plane.setFromMatrix(&savedMatrix);
        finishLinePartReset(&part, &savedMatrix);
        insideMask = 0;
    }
    virtual void update() { finishLinePartUpdate(&part); }
    virtual void drawDebug(const MtxFx43* matrix_) { plane.drawDebug(matrix_); }
    virtual u8 isDebugDrawn() { return s_unk; }
    virtual void setDebugDrawn(u8 drawn) { s_unk = drawn; }

    static void* operator new(size_t size) {
        return poolAlloc(&FinishLineTriggerPool<0>::s_pool, size, size);
    }
    static void operator delete(void* p, size_t size) {
        poolFree(&FinishLineTriggerPool<0>::s_pool, p, size, size);
    }

    static u8 s_unk;
};

template <int N>
u8 FinishLineTrigger_T<N>::s_unk;

typedef FinishLineTrigger_T<0> FinishLineTrigger;

// ---- the race ----

// EVIDENCE: the track being raced and its race: raceTrackLoad loads the track's pieces ("%s/%s/%d", "pla/%s/%d" or a
//   saved one), raceTrackFillGrid puts them in a 20x20x20 grid, raceTrackMakeCheckpoints/MakeFinishLines make the
//   "cp%d" and "finish" triggers, whose parts call raceTrackOnCheckpoint/OnFinishLine, which pass them on to the race
//   state (RaceState::onCheckpoint/onFinishLine); updateRace calls raceTrackUpdate every frame and raceTrackRestart on
//   the restart keys. Was Unk_ov002_0212e598.
struct RaceTrack {
    fx32 detailRangeSq;  // EVIDENCE: raceTrackUpdateDetail: a piece shows in detail within this squared distance; 0x2000 at a reset, stepped by 0x1000 in 0x1000..0x9000 with maxDetailPieces. Was unk_0000.
    TrackInfo trackInfo;  // EVIDENCE: the track's header: trackLoaderLoadTrack/Unpack or SavedTracks::getInfo fill it in raceTrackLoad; lapCount comes from it. Was unk_0004.
    RaceStateView* state;  // EVIDENCE: the game's RaceState: raceTrackOnFinishLine/OnCheckpoint call its onFinishLine/onCheckpoint, raceTrackRestart its canRestart and restart. Was unk_0058.
    u32 pieceCount;  // EVIDENCE: the number of pieces raceTrackLoad takes from the track's list. Was unk_005C.
    TrackPiece* pieces[127];  // EVIDENCE: the track's pieces (raceTrackLoad, raceTrackSetPieces; deleted by the destructor). Was unk_0060.
    u8 grid[20][20][20];  // EVIDENCE: raceTrackFillGrid: each cell the index of the piece in it, [y][x][z], 0xff for none. Was unk_025C.
    TrackPiece* startPiece;  // EVIDENCE: the first piece that is a start (0x02106c90/0x02106bc0), found by raceTrackGetStart; raceTrackResetToStart puts the players there. Was unk_219C.
    TrackPiece* currentPiece;  // EVIDENCE: raceTrackUpdate: the piece under the car (raceTrackSetCurrentPiece's result). Was unk_21A0.
    u8 unk_21A4[0x23a0 - 0x21a4];
    TrackPiece* nearPieces[5];  // EVIDENCE: raceTrackSetCurrentPiece: the current piece and those within a cell of it (switched on with 0x02108b6c). Was unk_23A0.
    u8 maxDupIndex[127];  // EVIDENCE: per piece, the highest "%s%d_dup" collision variant raceTrackFillGrid gave it; trackLoaderListFiles lists the "_dup" files by it (src/unk_02095904.cpp). Was unk_23B4.
    s32 maxDetailPieces;  // EVIDENCE: how many pieces show in detail at most (4 or 7 by the track, then moved with detailRangeSq; raceTrackSetDetailLevels). Was unk_2434.
    VecFx32 detailOrigin;  // EVIDENCE: where raceTrackUpdateDetail last measured from; it measures again past 0x8000 from it. Was unk_2438.
    TrackPiece* detailPieces[9];  // EVIDENCE: raceTrackUpdateDetail/0x021147f8: the nearest pieces, shown at the finer levels (0x02108330/0x02108380). Was unk_2444.
    u32 detailDistances[9];  // EVIDENCE: detailPieces' distances; 0x021147f8 replaces the farthest. Was unk_2468.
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

// EVIDENCE: the one RaceTrack (src/unk_02091efc.cpp makes it and loads the track with raceTrackLoad). Was
//   data_ov002_0212e598.
RaceTrack* raceTrack;

// REVISIT: unused (the link drops it); it only steers the size sort's heapsort to the ROM's .bss order: the destructor
// chain entry of the pool the __sinit makes first (0x0212e59c) before the other's (0x0212e5a8)
// (docs/2026-11-30_mwcc_compiler_behaviour.md, "The .bss order is the size sort's heapsort").
static u32 Unk_ov002_0212e598_unused[4];

extern "C" {
s32 raceTrackFindNeighboursOfKind(RaceTrack* self, TrackPiece* piece, u8* out);
void raceTrackMakeFinishLine(RaceTrack* self, TrackPiece* piece);
void raceTrackMakeCheckpoints(RaceTrack* self);
void raceTrackMakeFinishLines(RaceTrack* self);
s32 raceTrackCountFinishes(RaceTrack* self);
s32 raceTrackCountStarts(RaceTrack* self);
TrackPiece* raceTrackGetStart(RaceTrack* self);
void raceTrackFillGrid(RaceTrack* self);
void raceTrackSetPieces(RaceTrack* self, TrackPiece** list, BOOL fill);
void raceTrackRestart(RaceTrack* self, BOOL toStart);
void raceTrackSetDetailLevels(RaceTrack* self);
void raceTrackAddDetailPiece(RaceTrack* self, TrackPiece* piece, u32 distance);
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

// ---- inline helpers ----

static inline CarAudio* carAudioGetInstance() {
    if (carAudio == 0) {
        carAudio = new CarAudio();
    }
    return carAudio;
}

// How many pieces show in detail at most: 4 in one mode, else 7.
static inline s32 Unk_ov002_0212e598_maxDetail() {
    RaceSetup* raceSetup_ = raceSetup;
    s32 n = 7;
    if (raceSetup_->environment == 1 && raceSetup_->difficulty == 0 && raceSetup_->trackNumber == 3) {
        n = 4;
    }
    return n;
}

// fx32 to a whole number, rounding to the nearest (as src/unk_020986dc.cpp's func_02098820_round).
static inline s32 Unk_ov002_0212e598_round(fx32 v) {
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

static inline int Unk_ov002_0212e598_radToIdx(fx32 rad) {
    s32 r = FX_ModS32(rad, 0x6488);
    return r * 0xffff / 0x6488;
}

static inline fx32 Unk_ov002_0212e598_mul(fx32 a, fx32 b) {
    return (fx32)(((fx64)a * b + 0x800) >> 12);
}

static inline TrackPiece* Unk_ov002_0212e598_start(RaceTrack* self) {
    if (self->startPiece == 0) {
        for (u32 i = 0; i < self->pieceCount; i++) {
            if (trackPieceIsStart(self->pieces[i]) || trackPieceIsMultilap(self->pieces[i])) {
                self->startPiece = self->pieces[i];
                return self->startPiece;
            }
        }
        return 0;
    }
    return self->startPiece;
}

// REVISIT: the goto gives the ROM's shape (the index kept in its register, 0 when not found).
static inline s32 Unk_ov002_0212e598_indexOf(RaceTrack* self, TrackPiece* piece) {
    u32 i;
    for (i = 0; i < self->pieceCount; i++) {
        if (self->pieces[i] == piece) {
            goto found;
        }
    }
    i = 0;
found:
    return i;
}

static inline s32 Unk_ov002_0212e598_player(RaceTrack* self) {
    s32 i = self->followedPlayer;
    if (i < 0) {
        i = playerManager->localPlayerIndex;
    }
    return i;
}

static inline void Unk_ov002_0212e598_clearNear(RaceTrack* self) {
    for (u8 i = 0; i < 5; i++) {
        if (self->nearPieces[i] != 0) {
            trackPieceSetCollision(self->nearPieces[i], 0);
            self->nearPieces[i] = 0;
        }
    }
}

// The current profile record's cameras[environment] (Profile) (as src/unk_020986dc.cpp's Unk_0209d25c_recValue).
static inline s32 Unk_ov002_0212e598_recValue(s32 environment) {
    return *(environment + (s32*)((u8*)saveTables->tables[saveTables->profile * 3].table + 0x14));
}

// REVISIT: a vector with a copying constructor (as src/unk_020986dc.cpp's TrackEditorVec).
// EVIDENCE: the vector type of RaceTrack's functions (copied from a VecFx32). Was Unk_ov002_0212e598_Vec.
struct RaceTrackVec : VecFx32 {
    RaceTrackVec(const VecFx32& other) {
        x = other.x;
        y = other.y;
        z = other.z;
    }
};

// REVISIT: only for the ROM's code in raceTrackFillGrid, the grid cell [y][x][z] written as byte arithmetic: through
// the inline the compiler neither hoists the grid's z part out of the x loop nor reassociates the pillars' y (direct
// indexing does both); with p->grid[y][x][z] in it the grid's +0x25c goes into the row pointer, the ROM adds it at
// each access (as here, with the 0x25c next to z).
static inline u8& Unk_ov002_0212e598_cell(RaceTrack* self, s32 x, s32 y, s32 z) {
    return ((u8*)self + y * 400 + x * 20)[z + 0x25c];
}

// ---- the unit ----

// The functions come out in the reverse of their order here.

RaceTrack::RaceTrack()
    : state(0), pieceCount(0), startPiece(0), unk_248C(0), detailFollowsCamera(0), nextDetailPiece(0), checkpointCount(0), pauseAllowed(1),
      replayMode(0), unk_24A8(0), multilap(0), lapCount(1), respawnCount(0), followedPlayer(-1) {
    RaceSetup* raceSetup_ = raceSetup;
    memset(pieces, 0, sizeof(pieces));
    detailRangeSq = 0x2000;
    loadError = 0;
    s32 n = 7;
    if (raceSetup_->environment == 1 && raceSetup_->difficulty == 0 && raceSetup_->trackNumber == 3) {
        n = 4;
    }
    maxDetailPieces = n;
    memset(detailPieces, 0, sizeof(detailPieces));
    memset(detailDistances, 0, sizeof(detailDistances));
    for (s32 i = 0; i < 5; i++) {
        nearPieces[i] = 0;
    }
    CameraManagerView* bac = cameraManager;
    // REVISIT: the loop is a stand-in for whatever control flow put the index's load after the record's (as
    // src/unk_020986dc.cpp's constructor; compiler notes, "Argument before the object"): without it raceSetup_->environment is
    // loaded first, into r3 instead of raceSetup_'s r4.
    s32 idx = 0;
    for (int k = 0; k < 1; k++) {
        idx = raceSetup_->environment;
    }
    s32 savedCamera = Unk_ov002_0212e598_recValue(idx);
    if (savedCamera == 0) {
        cameraManagerSetChosenKind(bac, 1);
    } else if (savedCamera == 1) {
        cameraManagerSetChosenKind(bac, 3);
    } else {
        cameraManagerSetChosenKind(bac, 2);
    }
    respawnKey = 0x400;
    restartKey = 0x800;
    hornKey = 0x100;
    memset(grid, 0xff, sizeof(grid));
    memset(maxDupIndex, 0, sizeof(maxDupIndex));
}

// Loads the track: from a file (the mode's "%s/%s/%d" or "pla/%s/%d"), or a saved or received one in the editor's
// mode 6. The pieces of kind 0x39 come first in mode 2. FALSE when the save could not be read (loadError the error).
// EVIDENCE: loads the track's pieces from its file ("%s/%s/%d", "pla/%s/%d") or a saved/received track, sets lapCount
//   and fills the grid; src/unk_02091efc.cpp calls it when the race is made. Was func_ov002_02116030.
BOOL raceTrackLoad(RaceTrack* self) {
    RaceSetup* raceSetup_ = raceSetup;
    if (raceSetup_->mode != 6 && raceSetup_->mode != 7) {
    showPieceMarkers = 0;
    std::vector<u32> list;
    if (raceSetup_->difficulty != 6) {
        char name[64];
        if (raceSetup_->mode != 8) {
            snprintf(name, 64, "%s/%s/%d", raceSetupGetEnvironmentShortName(raceSetup_), raceSetupGetDifficultyName(raceSetup_), raceSetup_->trackNumber);
        } else {
            snprintf(name, 64, "pla/%s/%d", raceSetupGetDifficultyName(raceSetup_), raceSetup_->trackNumber);
        }
        trackLoaderLoadTrack(trackLoader, &self->trackInfo, name, &list);
    } else {
        u16 size = 0;
        void* data;
        NetworkGameView* networkGame_ = networkGame;
        if (networkGame_->inNetworkGame != 0) {
            size = networkGame_->trackDataSize;
            data = networkGame_->trackData;
        } else {
            SavedTracks* save = savedTracks;
            s32 error;
            data = save->readTrack(raceSetup_->trackNumber, &size, &error);
            if (error != 0) {
                self->loadError = error;
                return FALSE;
            }
            save->getInfo(raceSetup_->trackNumber, &self->trackInfo);
        }
        trackLoaderUnpack(trackLoader, &self->trackInfo, data, size, &list);
    }
    // REVISIT: the record's first byte read once (the ROM compares the loaded byte, not lapCount).
    u8 kind = self->trackInfo.lapCount;
    self->lapCount = kind;
    self->multilap = kind != 1;
    self->pieceCount = list.size();
    u32 n = 0;
    BOOL mode2 = raceSetup->environment == 2;
    if (mode2) {
        for (u32 i = 0; i < self->pieceCount; i++) {
            TrackPiece* listPiece = (TrackPiece*)list[i];
            if (listPiece->id == 0x39) {
                self->pieces[n++] = listPiece;
            }
        }
    }
    for (u32 i = 0; i < self->pieceCount; i++) {
        if (!mode2 || ((TrackPiece*)list[i])->id != 0x39) {
            self->pieces[n++] = (TrackPiece*)list[i];
        }
    }
    raceTrackFillGrid(self);
    if (Unk_ov002_0212e598_start(self) != 0 && trackScene != 0) {
        trackSceneSetStartModel(trackScene, Unk_ov002_0212e598_elem(self->startPiece)->getModel().ptr);
    }
    }
    return TRUE;
}

RaceTrack::~RaceTrack() {
    RaceSetup* raceSetup_ = raceSetup;
    if (raceSetup_->mode != 7 && raceSetup_->mode != 6 && pieceCount != 0) {
        for (u32 i = 0; i < pieceCount; i++) {
            delete pieces[i];
            pieces[i] = 0;
        }
    }
    pieceCount = 0;
    memset(pieces, 0, sizeof(pieces));
}

// REVISIT: match only (raceTrackResetToStart): cameraManager read through an inline and the player held in a
// one-field struct. Written as plain locals, `bac` gets r6 and the player r7 (the ROM has them the other way) in every
// declaration and statement order, with any use counts, helpers or loop stand-ins (2026-12-14/16, ~600 variants);
// the getter alone or the struct alone leaves them so (7 rows), and the struct with the player assigned before `bac`
// too (12 rows).
static inline CameraManagerView* Unk_ov002_0212e598_bac() {
    return cameraManager;
}

struct Unk_ov002_0212e598_PlayerBox {
    PlayerView* p;
};

// Restarts the race at the start.
// EVIDENCE: resets the players (playerManagerResetAll), the HUD, the camera and the car audio and makes the start
//   piece the current one; src/unk_02091efc.cpp calls it when the race starts. Was func_ov002_02115c74.
void raceTrackResetToStart(RaceTrack* self) {
    Application* se = application;
    se->seedRandom();
    se->updateCount = 0;
    PlayerManagerView* players = playerManager;
    playerManagerResetAll(players);
    raceHudReset(raceHud);
    self->respawnCount = 0;
    raceHud->retriesPanel.setRetries(self->respawnCount);
    CameraManagerView* bac = Unk_ov002_0212e598_bac();
    Unk_ov002_0212e598_PlayerBox pl;
    pl.p = players->players[Unk_ov002_0212e598_player(self)];
    cameraManagerSwitchTo(bac, cameraManagerGetChosenKind(bac), 1);
    cameraManagerUpdate(bac, getPlayerCarMatrix(pl.p), &pl.p->velocity, 0);
    playerCarList->updateLods();
    trackSceneUpdate(trackScene);
    playerManagerResetAll(players);
    playerCarList->updateLods();
    triggerListReset(triggerList);
    carAudioReset(carAudioGetInstance());
    for (s32 i = 0; i < 5; i++) {
        self->nearPieces[i] = 0;
    }
    if (self->startPiece != 0) {
        self->startPiece = 0;
    }
    self->currentPiece = 0;
    if (Unk_ov002_0212e598_start(self) == 0) {
        return;
    }
    trackSceneSetStartModel(trackScene, Unk_ov002_0212e598_elem(self->startPiece)->getModel().ptr);
    raceTrackSetCurrentPiece(self, Unk_ov002_0212e598_indexOf(self, self->startPiece), 0, 0);
    self->maxDetailPieces = Unk_ov002_0212e598_maxDetail();
    self->detailRangeSq = 0x2000;
    if (self->detailFollowsCamera == 0) {
        raceTrackUpdateDetail(self, &self->startPiece->position, TRUE);
    }
}


// EVIDENCE: every nearPieces entry switched off (trackPieceSetCollision 0) and cleared; the editor and result
//   screens call it. Was func_ov002_02115c18.
void raceTrackReleaseNearPieces(RaceTrack* self) {
    Unk_ov002_0212e598_clearNear(self);
}

// EVIDENCE: followedPlayer, or the local player's index when < 0; the HUD's speed (src/unk_020b1454.cpp) reads that
//   player. Was func_ov002_02115bf8.
s32 raceTrackGetFollowedPlayer(RaceTrack* self) {
    return Unk_ov002_0212e598_player(self);
}

// EVIDENCE: sets followedPlayer; src/unk_02091efc.cpp passes the local player's index, the result screens
//   (src/unk_020bdbf0.cpp) 0 or another index. Was func_ov002_02115bec.
void raceTrackSetFollowedPlayer(RaceTrack* self, s32 followedPlayer) {
    self->followedPlayer = followedPlayer;
}

// NOTE: what unk_24A8 is, and so why this differs from raceTrackRestart, is not known.
// EVIDENCE: what it does: unk_24A8 set, raceTrackResetToStart, raceHudRestart; the result, pause and replay code
//   calls it. Was func_ov002_02115bac.
//   Workbench session 20261123-000950: called by GhostSelectScreen::leave (f2815, before the race) and
//   RaceResultScreen::startReplay (f6128); each time it ran raceTrackResetToStart and raceHudRestart.
//   Sessions 20261217-122327 (GhostSelectScreen::leave, f7166) and -124749 (RaceResultScreen::startReplay, f8794,
//   after the finish at f8676): the same two callers, the same two calls. The pause menu's "Restart" and the X/Y keys
//   use raceTrackRestart instead (session 20261217-122327).
void raceTrackResetWithHud(RaceTrack* self) {
    self->unk_24A8 = 1;
    raceTrackResetToStart(self);
    raceHudRestart(raceHud, self->replayMode == 0);
}

// A checkpoint was passed (src/unk_020aac48.cpp).
// EVIDENCE: CheckpointTriggerPart::onEnter (src/unk_020aac48.cpp) calls it with its piece; it keeps
//   lastCheckpointPiece and calls the race state's onCheckpoint(piece, checkpoint number). Was func_ov002_02115b54.
void raceTrackOnCheckpoint(RaceTrack* self, s32 pieceIndex) {
    if (self->replayMode == 1) {
        return;
    }
    self->lastCheckpointPiece = pieceIndex;
    u8 checkpointNumber = self->pieces[pieceIndex]->checkpointNumber;
    if (self->state != 0) {
        self->state->onCheckpoint(pieceIndex, checkpointNumber);
    }
    raceHudOnCheckpoint(raceHud, checkpointNumber);
}

// The finish line was crossed (src/unk_ov002_0212437c.cpp).
// EVIDENCE: the finish line's part (finishLinePartOnEnter) calls it; it calls the race state's onFinishLine. Was
//   func_ov002_02115b14. Its argument (always 1) is passed on; no onFinishLine reads it.
void raceTrackOnFinishLine(RaceTrack* self, s32 unused) {
    if (self->replayMode == 1) {
        return;
    }
    if (self->state == 0) {
        return;
    }
    self->state->onFinishLine(unused);
}

// Whether a piece with piece's index is within one cell of cell.
// EVIDENCE: see the line above (the grid cells around cell hold piece's index); raceTrackSetCurrentPiece lets the near
//   pieces for which it is FALSE go. Was func_ov002_021159f8.
BOOL raceTrackIsPieceNear(RaceTrack* self, s32* cell, TrackPiece* piece) {
    u8 idx = Unk_ov002_0212e598_indexOf(self, piece);
    u8 x = cell[0];
    u8 y = cell[1];
    u8 z = cell[2];
    if (x != 0) {
        x--;
    }
    if (y != 0) {
        y--;
    }
    if (z != 0) {
        z--;
    }
    u8 x1 = x + 2;
    u8 y1 = y + 2;
    u8 z1 = z + 2;
    if (x1 >= 20) {
        x1 = 19;
    }
    if (y1 >= 20) {
        y1 = 19;
    }
    if (z1 >= 20) {
        z1 = 19;
    }
    for (u8 j = y; j <= y1; j++) {
        for (u8 k = x; k <= x1; k++) {
            for (u8 l = z; l <= z1; l++) {
                if (idx == self->grid[j][k][l]) {
                    return TRUE;
                }
            }
        }
    }
    return FALSE;
}

// The piece under pos (searched downwards) becomes the current one.
// EVIDENCE: see the line above (raceTrackSetCurrentPiece of the grid cell under pos). Was func_ov002_0211584c.
BOOL raceTrackSetCurrentPieceAt(RaceTrack* self, VecFx32* pos) {
    s32 x = Unk_ov002_0212e598_round(FX_Div(pos->x, 0x20000));
    s32 y = Unk_ov002_0212e598_round(FX_Div(pos->y, 0x8000));
    s32 z = Unk_ov002_0212e598_round(FX_Div(pos->z, 0x20000));
    u8 idx = self->grid[y][x][z];
    // REVISIT: y-- in the index: the ROM multiplies y each time instead of stepping the row pointer.
    while (idx == 0xff && y >= 0) {
        idx = self->grid[y--][x][z];
    }
    if (idx == 0xff) {
        return FALSE;
    }
    raceTrackSetCurrentPiece(self, idx, 0, 0);
    return TRUE;
}

// Piece pieceIndex becomes the current one: the near pieces not within a cell of cell (the piece's place when 0) let go.
// EVIDENCE: piece pieceIndex becomes one of nearPieces (switched on), those not near it are let go; raceTrackUpdate stores the
//   result in currentPiece. Was func_ov002_02115730.
TrackPiece* raceTrackSetCurrentPiece(RaceTrack* self, s32 pieceIndex, s32* unused, s32* cell) {
    TrackPiece* piece = self->pieces[pieceIndex];
    for (u8 j = 0; j < 5; j++) {
        if (piece == self->nearPieces[j]) {
            return piece;
        }
    }
    if (cell == 0) {
        cell = (s32*)&piece->gridPos;
    }
    for (u8 j = 0; j < 5; j++) {
        if (self->nearPieces[j] != 0 && !raceTrackIsPieceNear(self, cell, self->nearPieces[j])) {
            trackPieceSetCollision(self->nearPieces[j], 0);
            self->nearPieces[j] = 0;
        }
    }
    u8 slot = 0xff;
    for (u8 j = 0; j < 5; j++) {
        if (self->nearPieces[j] == 0) {
            slot = j;
            break;
        }
    }
    trackPieceSetCollision(piece, 1);
    if (piece != 0) {
        trackPieceSetDetailLevel(piece, 0, 0);
    }
    self->nearPieces[slot] = piece;
    return piece;
}

// A frame: the camera's place (or pos) decides the detailed pieces; the piece under pos + dir * 1.5 (or a cell above
// or below it) becomes the current one.
// EVIDENCE: updateRace calls it every frame with the followed player's car position and velocity; it updates the
//   detailed pieces and currentPiece. Was func_ov002_021150e4.
void raceTrackUpdate(RaceTrack* self, VecFx32* pos, VecFx32* dir) {
    RaceSetup* setup = raceSetup;
    if (setup->mode == 6 || setup->mode == 7) {
        CameraManagerView* bac = cameraManager;
        CameraControllerView* it = cameraManagerGetCamera(bac, cameraManagerGetChosenKind(bac));
        if (self->detailFollowsCamera != 0) {
            if (it->getWeight() < 0xf33) {
                MtxFx43* cameraMatrix = &application->getLayer(0)->camera->matrix;
                raceTrackUpdateDetail(self, (VecFx32*)&cameraMatrix->_30, FALSE);
            } else {
                raceTrackUpdateDetail(self, pos, TRUE);
                self->detailFollowsCamera = 0;
            }
        } else {
            self->detailFollowsCamera = 0;
            if (stateMachine->current->testDriving != 0) {
                raceTrackUpdateDetail(self, pos, FALSE);
            } else {
                raceTrackUpdateDetail(self, (VecFx32*)&it->getMatrix()->_30, FALSE);
            }
        }
    } else {
        self->detailFollowsCamera = 0;
        raceTrackUpdateDetail(self, pos, FALSE);
    }
    fx32 qx = pos->x;
    fx32 qy = pos->y;
    fx32 qz = pos->z;
    // REVISIT: the direction copied through a constructor after pos's components (gives the ROM's interleaving).
    RaceTrackVec heading(*dir);
    if (heading.x == 0 && heading.y == 0 && heading.z == 0) {
        heading.x = 0;
        heading.y = 0;
        heading.z = 0x1000;
    } else {
        VEC_Normalize(&heading, &heading);
    }
    qx += (fx32)(((fx64)heading.x * 0x6000LL + 0x800) >> 12);
    qy += (fx32)(((fx64)heading.y * 0x6000LL + 0x800) >> 12);
    qz += (fx32)(((fx64)heading.z * 0x6000LL + 0x800) >> 12);
    s32 aheadCell[3];
    s32 cell[3];
    s32 x = Unk_ov002_0212e598_round(FX_Div(qx, 0x20000));
    s32 y = Unk_ov002_0212e598_round(FX_Div(qy, 0x8000));
    s32 z = Unk_ov002_0212e598_round(FX_Div(qz, 0x20000));
    aheadCell[0] = x;
    aheadCell[1] = y;
    aheadCell[2] = z;
    cell[0] = Unk_ov002_0212e598_round(FX_Div(pos->x, 0x20000));
    cell[1] = Unk_ov002_0212e598_round(FX_Div(pos->y, 0x8000));
    cell[2] = Unk_ov002_0212e598_round(FX_Div(pos->z, 0x20000));
    if (x >= 0 && x < 20 && y >= 0 && y < 20 && z >= 0 && z < 20) {
        u8 idx = self->grid[y][x][z];
        if (idx != 0xff) {
            if (self->pieces[idx] == self->currentPiece) {
                return;
            }
            self->currentPiece = raceTrackSetCurrentPiece(self, idx, cell, aheadCell);
            return;
        }
    }
    // REVISIT: the cell above/below is assigned in the condition: the ROM computes y + 1 after the x checks and indexes
    // with it.
    s32 yy;
    if (x >= 0 && x < 20 && (yy = y + 1) >= 0 && yy < 20 && z >= 0 && z < 20) {
        u8 idx = self->grid[yy][x][z];
        if (idx != 0xff) {
            self->currentPiece = raceTrackSetCurrentPiece(self, idx, cell, aheadCell);
            return;
        }
    }
    if (x >= 0 && x < 20 && (yy = y - 1) >= 0 && yy < 20 && z >= 0 && z < 20) {
        u8 idx = self->grid[yy][x][z];
        if (idx != 0xff) {
            self->currentPiece = raceTrackSetCurrentPiece(self, idx, cell, aheadCell);
            return;
        }
    }
    self->currentPiece = 0;
}

// REVISIT: written out (as the inline is, without the goto): through the inline the returns are not predicated.
// EVIDENCE: piece's index in pieces (0 if not there); the checkpoint code passes it to raceTrackOnCheckpoint and
//   raceTrackSetCurrentPiece. Was func_ov002_021150ac.
s32 raceTrackIndexOf(RaceTrack* self, TrackPiece* piece) {
    for (u32 i = 0; i < self->pieceCount; i++) {
        if (self->pieces[i] == piece) {
            return i;
        }
    }
    return 0;
}

// The piece at pos, or 0.
// EVIDENCE: the grid cell under pos: its piece or 0. Was func_ov002_02114f44.
TrackPiece* raceTrackGetPieceAt(RaceTrack* self, VecFx32* pos) {
    s32 x = Unk_ov002_0212e598_round(FX_Div(pos->x, 0x20000));
    s32 y = Unk_ov002_0212e598_round(FX_Div(pos->y, 0x8000));
    s32 z = Unk_ov002_0212e598_round(FX_Div(pos->z, 0x20000));
    u8 idx = self->grid[y][x][z];
    return idx != 0xff ? self->pieces[idx] : 0;
}

// Looks at the next eight pieces (all with reset) from pos: those near enough show in detail.
// EVIDENCE: picks the pieces shown in detail around pos (detailPieces) and adapts the distance to the frame time.
//   Was func_ov002_021149b8.
void raceTrackUpdateDetail(RaceTrack* self, VecFx32* pos, BOOL reset) {
    u32 last = self->nextDetailPiece + 7;
    if (last >= self->pieceCount) {
        last = self->pieceCount - 1;
    }
    if (reset) {
        self->nextDetailPiece = 0;
        last = self->pieceCount - 1;
        for (s32 i = 0; i < 9; i++) {
            if (self->detailPieces[i] != 0) {
                trackPieceSetLowModelTranslucent(self->detailPieces[i], 0);
            }
        }
        memset(self->detailPieces, 0, sizeof(self->detailPieces));
        memset(self->detailDistances, 0, sizeof(self->detailDistances));
    }
    RaceSetup* setup = raceSetup;
    fx32 cx = FX_Div(pos->x, 0x20000);
    fx32 cy = FX_Div(pos->y, 0x8000);
    fx32 cz = FX_Div(pos->z, 0x20000);
    BOOL editor = TRUE;
    if (setup->mode != 6 && setup->mode != 7) {
        editor = FALSE;
    }
    for (s32 i = self->nextDetailPiece; i <= (s32)last; i++) {
        TrackPiece* piece = self->pieces[i];
        if (piece->collisionEnabled != 0) {
            trackPieceSetDetailLevel(piece, 0, 0);
            continue;
        }
        // REVISIT: a reference: the ROM takes the field's address before reading z and y through it.
        const VecFx32& centre = piece->centre;
        fx32 dx = cx - centre.x;
        fx32 dz = cz - centre.z;
        fx32 distSq = Unk_ov002_0212e598_mul(dx, dx) + Unk_ov002_0212e598_mul(dz, dz) - piece->size;
        if (distSq < 0) {
            distSq = 0x1000;
        }
        fx32 lim = 0x4000;
        if (editor) {
            lim = 0x7000;
        } else if (self->maxDetailPieces == 7) {
            lim = 0x3000;
        }
        BOOL far = TRUE;
        if (self->detailFollowsCamera == 0 && distSq <= self->detailRangeSq) {
            fx32 dy = cy - centre.y;
            if (dy < 0) {
                dy = -dy;
            }
            if (dy < lim || piece->cull == 0) {
                far = FALSE;
            }
        }
        if (far == TRUE) {
            fx32 dist = FX_Sqrt(distSq);
            if (dist < 0) {
                dist = 0;
            } else if (dist >= 0xf000) {
                dist = 0xf000;
            }
            trackPieceSetDetailLevel(piece, far, dist >> 12);
        } else {
            trackPieceSetDetailLevel(piece, far, 0);
        }
        if (far) {
            raceTrackAddDetailPiece(self, piece, (distSq + 0x800) >> 12);
        }
    }
    BOOL moved;
    if (VEC_Distance(pos, &self->detailOrigin) > 0x8000 || reset) {
        moved = TRUE;
    } else {
        moved = FALSE;
    }
    if (moved) {
        self->detailOrigin.x = pos->x;
        self->detailOrigin.y = pos->y;
        self->detailOrigin.z = pos->z;
    }
    s32 polygons = graphicsManagerObject->getPolygonCount();
    if (polygons > 2000) {
        s32 n = 7;
        if (setup->environment == 1 && setup->difficulty == 0 && setup->trackNumber == 3) {
            n = 4;
        }
        self->maxDetailPieces++;
        if (self->maxDetailPieces >= n) {
            self->maxDetailPieces = n;
            self->detailRangeSq -= 0x1000;
            if (self->detailRangeSq < 0x1000) {
                self->detailRangeSq = 0x1000;
            }
        }
    } else if (moved && polygons < 0x744) {
        self->detailRangeSq += 0x1000;
        if (self->detailRangeSq > 0x9000) {
            self->detailRangeSq = 0x9000;
            self->maxDetailPieces--;
            if (self->maxDetailPieces < 0) {
                self->maxDetailPieces = 0;
            }
        }
    }
    if (self->pieceCount > 14) {
        raceTrackSetDetailLevels(self);
    }
    self->nextDetailPiece = last + 1;
    if (self->nextDetailPiece >= self->pieceCount) {
        self->nextDetailPiece = 0;
    }
    if (reset) {
        application->getLayer(1)->sortVisuals();
        application->getLayer(0)->sortVisuals();
    } else {
        application->getLayer(1)->sortVisualsStep();
    }
}

// piece (at distance distance) shows in detail, in place of the farthest one if all nine are taken.
// EVIDENCE: see the line above (detailPieces/detailDistances). Was func_ov002_021147f8.
void raceTrackAddDetailPiece(RaceTrack* self, TrackPiece* piece, u32 distance) {
    BOOL flag = Unk_ov002_0212e598_elem(piece)->getModel()->cull;
    if (!flag) {
        Unk_ov002_0212e598_elem(piece)->getModel()->drawOrder = 0x22;
        return;
    }
    for (s32 i = 0; i < 9; i++) {
        if (self->detailPieces[i] == piece) {
            trackPieceSetLowModelTranslucent(piece, 0);
            self->detailPieces[i] = 0;
            self->detailDistances[i] = 0;
            break;
        }
    }
    BOOL found = FALSE;
    s32 j = -1;
    for (s32 i = 0; i < 9; i++) {
        if (self->detailDistances[i] == 0) {
            self->detailPieces[i] = piece;
            self->detailDistances[i] = distance;
            found = TRUE;
            break;
        }
        if (self->detailDistances[i] < distance) {
            j = i;
        }
    }
    if (!found && j == -1) {
        return;
    }
    if (found) {
        return;
    }
    trackPieceSetLowModelTranslucent(self->detailPieces[j], 0);
    self->detailPieces[j] = piece;
    self->detailDistances[j] = distance;
}

// The detailed pieces, nearest first: the first maxDetailPieces + 1 at the finest level, two more at the next.
// REVISIT: one count n for both loops, declared at the top (C style): with a count of its own declared in the
// second loop that loop's count, constants and the array's address come out in other registers (15 rows).
// EVIDENCE: see the line above (trackPieceSetDetailLevel with levels 2, 3, ... on detailPieces). Was
//   func_ov002_02114624.
void raceTrackSetDetailLevels(RaceTrack* self) {
    s32 n;
    for (s32 i = 0; i < 9; i++) {
        if (self->detailPieces[i] != 0) {
            trackPieceSetDetailLevel(self->detailPieces[i], 2, 0);
        }
    }
    u8 used[9] = {0, 0, 0, 0, 0, 0, 0, 0, 0};
    if (self->maxDetailPieces != 0) {
        n = 0;
        BOOL more;
        do {
            more = FALSE;
            u32 bestVal = 0;
            s32 best = -1;
            for (s32 i = 0; i < 9; i++) {
                if (self->detailPieces[i] != 0 && !used[i] && self->detailDistances[i] > bestVal) {
                    bestVal = self->detailDistances[i];
                    best = i;
                }
            }
            if (best != -1) {
                used[best] = 1;
                trackPieceSetDetailLevel(self->detailPieces[best], 3, 0);
                if (++n <= self->maxDetailPieces) {
                    more = TRUE;
                }
            }
        } while (more);
    }
    n = 0;
    BOOL more;
    do {
        more = FALSE;
        u32 bestVal = 0;
        s32 best = -1;
        for (s32 i = 0; i < 9; i++) {
            if (self->detailPieces[i] != 0 && !used[i] && self->detailDistances[i] > bestVal) {
                bestVal = self->detailDistances[i];
                best = i;
            }
        }
        if (best != -1) {
            used[best] = 1;
            trackPieceSetLowModelTranslucent(self->detailPieces[best], 1);
            if (++n <= 2) {
                more = TRUE;
            }
        }
    } while (more);
}

// EVIDENCE: updateRace calls it on respawnKey (toStart FALSE: the last checkpoint) and restartKey (toStart TRUE: the start)
//   when the race state's canRestart allows it; it resets the cameras and car audio and calls the state's
//   restart(toStart). Was func_ov002_021144d8.
//   Workbench session 20261217-122327 (StadiumA1): three calls: PauseScreen::restartRace (pause menu "Restart", f7070),
//   updateRace's respawnKey branch (X, 0x01fffcb0, f7552) and its restartKey branch (Y, 0x01fffd3c, f7563); each
//   reset Chase1Camera/Chase2Camera and car audio and called RaceState::restart.
void raceTrackRestart(RaceTrack* self, BOOL toStart) {
    if (self->state == 0) {
        return;
    }
    if (!self->state->canRestart()) {
        return;
    }
    RaceSetup* raceSetup_ = raceSetup;
    RecordingManager* recordingManager_ = recordingManager;
    if (raceSetup_->mode != 6 && (toStart != 0 || self->state->checkpointsPassed == 0) && recordingManager_->currentRecording != 0) {
        recordingManager_->startRecording();
    }
    CameraManagerView* bac = cameraManager;
    cameraManagerGetCamera(bac, 1)->reset();
    cameraManagerGetCamera(bac, 2)->reset();
    bac->fovKickRising = 0;
    bac->fovKick = 0;
    carAudioReset(carAudioGetInstance());
    self->state->restart(toStart);
    if (self->detailFollowsCamera == 0) {
        raceTrackUpdateDetail(self, &trackScene->startPosition, TRUE);
    }
    trackSceneUpdate(trackScene);
}

// Takes the track's pieces from list (127 entries, 0 for none); the kind 0x39 first in mode 2.
// EVIDENCE: takes the pieces from list (the editor's, src/unk_020986dc.cpp) instead of a file. Was
//   func_ov002_02114368.
void raceTrackSetPieces(RaceTrack* self, TrackPiece** list, BOOL fill) {
    memset(self->pieces, 0, sizeof(self->pieces));
    memset(self->grid, 0, sizeof(self->grid));
    self->pieceCount = 0;
    self->startPiece = 0;
    self->currentPiece = 0;
    s32 i;
    for (i = 0; i < 5; i++) {
        self->nearPieces[i] = 0;
    }
    for (i = 0; i < 9; i++) {
        self->detailPieces[i] = 0;
        self->detailDistances[i] = 0;
    }
    BOOL mode2 = FALSE;
    if (raceSetup->environment == 2) {
        mode2 = TRUE;
    }
    if (mode2) {
        for (s32 j = 0; j < 127; j++) {
            if (list[j] != 0 && list[j]->id == 0x39) {
                self->pieces[self->pieceCount++] = list[j];
                trackPieceSetLowModelTranslucent(list[j], 0);
            }
        }
    }
    for (s32 j = 0; j < 127; j++) {
        if (list[j] != 0 && (!mode2 || list[j]->id != 0x39)) {
            self->pieces[self->pieceCount++] = list[j];
            trackPieceSetLowModelTranslucent(list[j], 0);
        }
    }
    if (fill) {
        raceTrackFillGrid(self);
    }
}


// Fills the grid with the pieces (and their pillars) and gives the pieces of a kind their variants.
// EVIDENCE: writes each piece's index into the grid cells it covers. Was func_ov002_02113ed8.
void raceTrackFillGrid(RaceTrack* self) {
    memset(self->grid, 0xff, sizeof(self->grid));
    memset(self->maxDupIndex, 0, sizeof(self->maxDupIndex));
    for (u8 i = 0; i < self->pieceCount; i++) {
        TrackPiece* piece = self->pieces[i];
        s32 gx, gy, gz;
        trackPieceGetGridPos(piece, &gx, &gy, &gz);
        TrackPieceShapeView* info = trackPieceCatalog->getShape(piece->shapeId);
        u8* shape = rotateShapeGrid(piece->rotation, info);
        u8 turn = piece->rotation;
        s32 w = info->sx;
        s32 depth = info->sz;
        // REVISIT: the swap reads the width again (the ROM keeps the loaded width in a register for it).
        if (turn == 1 || turn == 3) {
            w = depth;
            depth = info->sx;
        }
        if (piece->pillars != 0) {
            BOOL mode2 = raceSetup->environment == 2 ? TRUE : FALSE;
            s32 kind = piece->id;
            for (s32 y = 0; y < gy; y++) {
                s32 k = 0;
                for (s32 z = 0; z < depth; z++) {
                    for (s32 x = 1 - w; x <= 0; x++) {
                        u8 idx;
                        if (mode2 && kind == 0x2d && (idx = Unk_ov002_0212e598_cell(self, gx + x, y, gz + z)) != 0xff &&
                            self->pieces[idx]->id == 0x39) {
                            k++;
                            trackPieceUpdatePillars(piece, &piece->position, TRUE);
                        } else if (shape[k++] != 0) {
                            Unk_ov002_0212e598_cell(self, gx + x, y, gz + z) = i;
                        }
                    }
                }
            }
        }
        s32 k = 0;
        for (s32 h = 0; h < info->sy; h++) {
            for (s32 z = 0; z < depth; z++) {
                for (s32 x = 1 - w; x <= 0; x++) {
                    if (shape[k++] != 0) {
                        Unk_ov002_0212e598_cell(self, gx + x, gy + h, gz + z) = i;
                    }
                }
            }
        }
    }
    u8 seen[9] = {0, 0, 0, 0, 0, 0, 0, 0, 0};
    TrackPieceCatalog* cat = trackPieceCatalog;
    // REVISIT: match only: the per-piece clear below goes through a reference to the array, declared here (after cat,
    // before b and a; b before a only for their registers). Written as seen[k] = 0 (or through a pointer copy, *s++,
    // an inline clear function, a struct with a clear() member, memset, a loop over k) the compiler stores at sp +
    // offset; through the reference it keeps the initializer's address in a register (r7), as the ROM does, and cat
    // takes r8. The array declared in the loop gets a stack slot of its own (the ROM has one array).
    u8 (&clear)[9] = seen;
    s32 b = 0;
    s32 a = 0;
    for (u32 i = 0; i < self->pieceCount; i++) {
        clear[0] = 0;
        clear[1] = 0;
        clear[2] = 0;
        clear[3] = 0;
        clear[4] = 0;
        clear[5] = 0;
        clear[6] = 0;
        clear[7] = 0;
        clear[8] = 0;
        TrackPieceInfoView* ent = cat->getPiece(self->pieces[i]->id);
        a += ent->cost;
        s32 n = 0;
        for (u32 j = 0; j < self->pieceCount; j++) {
            if (ent->id == self->pieces[j]->id) {
                n++;
            }
        }
        if (n == 1) {
            b += ent->envCost;
            trackPieceSetDupCollision(self->pieces[i], 0);
        } else if (raceTrackFindNeighboursOfKind(self, self->pieces[i], seen)) {
            b += ent->envCost;
            for (u8 j = 0; j < 9; j++) {
                if (seen[j] == 0) {
                    trackPieceSetDupCollision(self->pieces[i], j);
                    if (self->maxDupIndex[i] < j) {
                        self->maxDupIndex[i] = j;
                    }
                    break;
                }
            }
        } else {
            b += 1;
            trackPieceSetDupCollision(self->pieces[i], 0);
        }
    }
}


// EVIDENCE: startPiece, found on first use. Was func_ov002_02113e48.
TrackPiece* raceTrackGetStart(RaceTrack* self) {
    return Unk_ov002_0212e598_start(self);
}

// EVIDENCE: the number of pieces that are a start or multilap piece (trackPieceIsStart, trackPieceIsMultilap).
//   Was func_ov002_02113de8.
s32 raceTrackCountStarts(RaceTrack* self) {
    s32 n = 0;
    for (u32 i = 0; i < self->pieceCount; i++) {
        if (trackPieceIsStart(self->pieces[i]) || trackPieceIsMultilap(self->pieces[i])) {
            n++;
        }
    }
    return n;
}

// EVIDENCE: the number of pieces that are a finish or multilap piece (trackPieceIsFinish, trackPieceIsMultilap).
//   Was func_ov002_02113d88.
s32 raceTrackCountFinishes(RaceTrack* self) {
    s32 n = 0;
    for (u32 i = 0; i < self->pieceCount; i++) {
        if (trackPieceIsFinish(self->pieces[i]) || trackPieceIsMultilap(self->pieces[i])) {
            n++;
        }
    }
    return n;
}

// Makes the finish lines.
// EVIDENCE: makes a "finish" trigger (raceTrackMakeFinishLine) on each finish piece (0x02106c34/0x02106bc0). Was
//   func_ov002_02113d18.
void raceTrackMakeFinishLines(RaceTrack* self) {
    for (u32 i = 0; i < self->pieceCount; i++) {
        if (trackPieceIsFinish(self->pieces[i]) || trackPieceIsMultilap(self->pieces[i])) {
            raceTrackMakeFinishLine(self, self->pieces[i]);
        }
    }
}

// REVISIT: the checkpoint's setDebugDrawn is here in the ROM, among the file's own functions: an explicit specialization.
template <>
void CheckpointTrigger_T<0>::setDebugDrawn(u8 drawn) {
    s_unk = drawn;
}

// Makes the checkpoints ("cp<n>"), numbering them in their order; the start gets the next number.
// EVIDENCE: makes the "cp%d" CheckpointTriggers, numbering the pieces (checkpointNumber) and counting checkpointCount. Was
//   func_ov002_02113844.
void raceTrackMakeCheckpoints(RaceTrack* self) {
    // REVISIT: setup read after the store (the ROM's order).
    self->checkpointCount = 0;
    RaceSetup* setup = raceSetup;
    for (u32 i = 0; i < self->pieceCount; i++) {
        if (trackPieceIsCheckpoint(self->pieces[i])) {
            // REVISIT: the one-pass loop is the loop stand-in (docs/2026-11-30_mwcc_compiler_behaviour.md, "a call's
            // second argument loaded before its first"): it makes the piece's kind come before the table's pointer, as
            // in the ROM. The original probably had an inline getter with a test in it.
            s32 id;
            for (int k = 0; k < 1; k++) {
                id = self->pieces[i]->id;
            }
            TrackPieceInfoView* ent = trackPieceCatalog->getPiece(id);
            TrackPiece* piece = self->pieces[i];
            u8 kind = piece->id;
            piece->checkpointNumber = self->checkpointCount;
            self->checkpointCount++;
            MtxFx43 triggerMatrix;
            VecFx32 v;
            char name[20];
            MI_CpuCopyFast(&self->pieces[i]->model->matrix, &triggerMatrix, sizeof(MtxFx43));
            const VecFx32& piecePos = *(VecFx32*)self->pieces[i]->model->matrix.m[3];
            triggerMatrix.m[3][0] = piecePos.x;
            triggerMatrix.m[3][1] = piecePos.y;
            triggerMatrix.m[3][2] = piecePos.z;
            if (setup->environment == 0 && kind == 0x81) {
                MTX_Identity43(&triggerMatrix);
                VecFx32 axis;
                axis.x = -0xfff;
                axis.y = 0;
                axis.z = 0;
                fx16 sn = FX_SinIdx(Unk_ov002_0212e598_radToIdx(0x1922));
                fx16 cs = FX_CosIdx(Unk_ov002_0212e598_radToIdx(0x1922));
                MTX_RotAxis43(&triggerMatrix, &axis, sn, cs);
                const VecFx32& piecePos = *(VecFx32*)self->pieces[i]->model->matrix.m[3];
                triggerMatrix.m[3][0] = piecePos.x;
                triggerMatrix.m[3][1] = piecePos.y;
                triggerMatrix.m[3][2] = piecePos.z;
            }
            fx32 scaleX = ent->triggerScaleX;
            triggerMatrix.m[0][0] = Unk_ov002_0212e598_mul(triggerMatrix.m[0][0], scaleX);
            triggerMatrix.m[0][1] = Unk_ov002_0212e598_mul(triggerMatrix.m[0][1], scaleX);
            triggerMatrix.m[0][2] = Unk_ov002_0212e598_mul(triggerMatrix.m[0][2], scaleX);
            scaleX = ent->triggerScaleY;
            triggerMatrix.m[1][0] = Unk_ov002_0212e598_mul(triggerMatrix.m[1][0], scaleX);
            triggerMatrix.m[1][1] = Unk_ov002_0212e598_mul(triggerMatrix.m[1][1], scaleX);
            triggerMatrix.m[1][2] = Unk_ov002_0212e598_mul(triggerMatrix.m[1][2], scaleX);
            v.z = ent->triggerOffsetZ;
            v.x = 0;
            v.y = 0;
            MTX_MultVec33(&v, (MtxFx33*)&triggerMatrix, &v);
            triggerMatrix.m[3][0] += v.x;
            triggerMatrix.m[3][1] += ent->triggerOffsetY;
            triggerMatrix.m[3][2] += ent->triggerOffsetZ;
            snprintf(name, 20, "cp%d", self->checkpointCount - 1);
            CheckpointTrigger* cp = new CheckpointTrigger(name, &triggerMatrix);
            cp->setDebugDrawn(1);
            triggerListAdd(triggerList, cp);
            cp->part.pieceIndex = i;
        }
    }
    if (trackPieceIsMultilap(Unk_ov002_0212e598_start(self))) {
        u8 n = self->checkpointCount;
        Unk_ov002_0212e598_start(self)->checkpointNumber = n;
        self->checkpointCount++;
    }
}

// Makes the finish line of piece.
// EVIDENCE: makes the FinishLineTrigger "finish" at piece. Was func_ov002_02113654.
void raceTrackMakeFinishLine(RaceTrack* self, TrackPiece* piece) {
    if (piece == 0) {
        return;
    }
    TrackPieceInfoView* ent = trackPieceCatalog->getPiece(piece->id);
    MtxFx43 matrix;
    MI_CpuCopyFast(&piece->model->matrix, &matrix, sizeof(MtxFx43));
    const VecFx32& position = *(VecFx32*)piece->model->matrix.m[3];
    matrix.m[3][0] = position.x;
    matrix.m[3][1] = position.y;
    matrix.m[3][2] = position.z;
    fx32 triggerScaleX = ent->triggerScaleX;
    matrix.m[0][0] = Unk_ov002_0212e598_mul(matrix.m[0][0], triggerScaleX);
    matrix.m[0][1] = Unk_ov002_0212e598_mul(matrix.m[0][1], triggerScaleX);
    matrix.m[0][2] = Unk_ov002_0212e598_mul(matrix.m[0][2], triggerScaleX);
    triggerScaleX = ent->triggerScaleY;
    matrix.m[1][0] = Unk_ov002_0212e598_mul(matrix.m[1][0], triggerScaleX);
    matrix.m[1][1] = Unk_ov002_0212e598_mul(matrix.m[1][1], triggerScaleX);
    matrix.m[1][2] = Unk_ov002_0212e598_mul(matrix.m[1][2], triggerScaleX);
    VecFx32 offset;
    offset.z = ent->triggerOffsetZ;
    offset.x = 0;
    offset.y = 0;
    MTX_MultVec33(&offset, (MtxFx33*)&matrix, &offset);
    matrix.m[3][0] += offset.x;
    matrix.m[3][1] += ent->triggerOffsetY;
    matrix.m[3][2] += offset.z;
    // REVISIT: held as the base class: through the finish line's own type its setDebugDrawn copy comes right after this
    // function instead of with the class's other copies at the end.
    Trigger* trigger = new FinishLineTrigger("finish", &matrix);
    trigger->setDebugDrawn(1);
    triggerListAdd(triggerList, trigger);
}

// Whether another piece of piece's kind is within a cell of piece (on piece's row); out[that piece's dupIndex] = 1 for each.
// EVIDENCE: see the line above; raceTrackFillGrid gives each piece the first index its same-kind neighbours do not
//   have (trackPieceSetDupCollision). Was func_ov002_021134b8.
s32 raceTrackFindNeighboursOfKind(RaceTrack* self, TrackPiece* piece, u8* out) {
    s32 found = 0;
    s32 y;
    s32 x;
    const VecFx32& gridPos = piece->gridPos;
    u8 kind = piece->id;
    // REVISIT: found, y and x declared before the reference only for the ROM's stack slots.
    for (y = gridPos.y; y < gridPos.y + 1; y++) {
        for (x = 0; x < 20; x++) {
            for (s32 z = 0; z < 20; z++) {
                u8 idx = self->grid[y][x][z];
                if (idx != 0 && self->pieces[idx] == piece) {
                    s32 x0 = x > 0 ? x - 1 : x;
                    s32 z0 = z > 0 ? z - 1 : z;
                    s32 x1 = x0 + 2;
                    if (x1 >= 20) {
                        x1 = 19;
                    }
                    s32 z1 = z0 + 2;
                    if (z1 >= 20) {
                        z1 = 19;
                    }
                    for (s32 i = x0; i <= x1; i++) {
                        for (s32 j = z0; j <= z1; j++) {
                            u8 k = self->grid[y][i][j];
                            if (k != 0xff) {
                                TrackPiece* other = self->pieces[k];
                                if (other != piece && kind == other->id) {
                                    found = 1;
                                    out[other->dupIndex] = 1;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return found;
}

