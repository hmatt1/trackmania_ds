// 0x020a6b5c..0x020a7228 (.text), 0x020e1f98..0x020e2040 (.data), 0x020ffc64..0x020ffca4 (.bss), __sinit at
// 0x020d4054: one translation unit, ARM.
//
// gaTrigger (vtable 0x020e1fac; the name is its pool's, "gaTrigger"): an Trigger (src/collision/trigger.h) with an
// TriggerPlane (the plane, at 0x80) and an CameraTriggerPart (at 0xf4), made in its pool (data_020ffc70, 0x38 blocks).
// insideMask (the base's) holds a bit per point index that was inside the plane's square when it crossed it (testPoint).
//
// CameraTriggerHandler (vtable 0x020e1f98), derived from the kept objects of src/race/track_object_handlers.cpp, made by overlay 2: the
// ids of seven names (followName..frontName) and a kind (triggerKind). Its create makes a gaTrigger from a name, a position, three
// rows and a Lua table: kind 0 reads "CameraName" (an id), kind 1 "CamMode" (which of the seven names, 4 when none or
// "left"), kind 2 "NewFOV" and "LERPDuration" (numbers); it hands the trigger to overlay 2's triggerList and
// returns 0, or 1 when the table lacks what the kind needs.
// The functions come in the reverse of their order here. Names are placeholders except gaTrigger and those with an
// EVIDENCE comment.
#include <nitro.h>

#include "name_table.h"
#include "lua_ref.h"
#include "visual.h"
#include "trigger.h"
#include "trigger_plane.h"
#include "camera_trigger_part.h"

#include <nitro/code32.h>

struct TriggerList;
extern "C" TriggerList* triggerList;

// The kept objects' base (src/race/track_object_handlers.cpp; vtable 0x020e03c8, slot 2 pure).
struct TrackObjectHandler {
    // REVISIT: a byte the derived class's constructor sets to 1 between the two vtable stores, so set here; src/race/track_object_handlers.cpp's
    // declaration has no fields.
    u8 unk_04;
    TrackObjectHandler() : unk_04(1) {}
    virtual ~TrackObjectHandler() {}
    // NOTE: returns 0 (FALSE) on success and nonzero on failure: every override returns FALSE after making its
    //   object; CameraTriggerHandler::create returns TRUE only when it made no trigger (src/collision/camera_trigger_handler.cpp).
    virtual BOOL create(const char* name, const VecFx32* pos, const VecFx32* axisX, const VecFx32* axisY, const VecFx32* axisZ,
                     LuaRef* table) = 0;
};

extern "C" void triggerListAdd(TriggerList* self, Trigger* trigger);

// REVISIT: a class template's static member stands for the guarded pool (its __sinit tests data_020ffca0); what
// the original's template was is not known. Its name is written in the initializer: the ROM's pool has "gaTrigger"
// last, where the __sinit's strings go (an inline function's string would be a data item of its own).
// REVISIT: the byte isDebugDrawn/setDebugDrawn read and write (data_020ffc9c) comes after the pool in .bss, which a plain static member
// (sorted with the file's other data, smallest first) does not give; as a class template's static it does.
// Was Unk_020a6b5c_Flag: symbols.txt kept the mangled name _ZN17Unk_020a6b5c_FlagI9gaTriggerE5s_unkE at fixed
// address 0x020ffc9c; MWCC won't define a static member through a typedef alias, so the template carries the name
// and DebugDrawnFlag<gaTrigger> is used at call sites.
template <class T>
struct DebugDrawnFlag {
    static u8 s_unk;
};

template <class T>
u8 DebugDrawnFlag<T>::s_unk;

template <class T>
struct GaTriggerPool {
    static ObjectPool s_pool;
};

template <class T>
ObjectPool GaTriggerPool<T>::s_pool(0x38, "gaTrigger");

struct gaTrigger;
// No typedef: GaTriggerPool is the template name; GaTriggerPool<gaTrigger> is used at call sites.

struct gaTrigger : Trigger {
    TriggerPlane plane;  // EVIDENCE: the plane testPoint checks the players' points against (crossedInside), reset from the trigger's matrix, as CheckpointTrigger's. Was unk_80.
    CameraTriggerPart part;  // EVIDENCE: the CameraTriggerPart testPoint reports enter/stay/leave to (getPart; CameraTriggerHandler::create sets its mode, camera name and FOV lerp). Was unk_F4.

    // REVISIT: CameraTriggerHandler::create reads its part through this; written as &g->part the part and the kind swap
    // callee-saved registers (a value from an inline function counts as given later).
    CameraTriggerPart* getPart() { return &part; }

    gaTrigger(const char* name_, const MtxFx43* matrix_) : Trigger(name_, matrix_), plane(matrix_), part(this, name_, matrix_) {}
    virtual ~gaTrigger() {}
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
    virtual u8 isDebugDrawn() { return DebugDrawnFlag<gaTrigger>::s_unk; }
    virtual void setDebugDrawn(u8 drawn) { DebugDrawnFlag<gaTrigger>::s_unk = drawn; }

    static void* operator new(size_t size) {
        return poolAlloc(&GaTriggerPool<gaTrigger>::s_pool, size, size);
    }
    static void operator delete(void* p, size_t size) {
        poolFree(&GaTriggerPool<gaTrigger>::s_pool, p, size, size);
    }
};

// EVIDENCE: overlay 2 registers three of them as the handlers of the track's "CameraTrigger" (kind 0),
//   "CarCamTrigger" (1) and "CameraFovTrigger" (2) objects (src/overlay2/ov002_track_object_handlers_data.cpp:409-411); create makes a gaTrigger
//   and fills its CameraTriggerPart from "CameraName", "CamMode" or "NewFOV"/"LERPDuration". Was Unk_020a6f64.
// NOTE: the "CamMode" numbers (follow 1, bonnet 2, bumper 3, left 4, right 5, back 6, front 7) are not
//   CameraManager's kinds (CarMountedCamera's kinds 6..10 are the side/back/front places); what reads mode is not
//   known yet.
struct CameraTriggerHandler : TrackObjectHandler {
    s32 triggerKind;  // EVIDENCE: the constructor's argument: 0 "CameraTrigger", 1 "CarCamTrigger", 2 "CameraFovTrigger". Was unk_08.
    NameId<CameraNames> followName;  // EVIDENCE: "follow" (CamMode 1). Was unk_0C.
    NameId<CameraNames> bonnetName;  // EVIDENCE: "bonnet" (CamMode 2). Was unk_10.
    NameId<CameraNames> bumperName;  // EVIDENCE: "bumper" (CamMode 3). Was unk_14.
    NameId<CameraNames> leftName;  // EVIDENCE: "left" (CamMode 4, also the default). Was unk_18.
    NameId<CameraNames> rightName;  // EVIDENCE: "right" (CamMode 5). Was unk_1C.
    NameId<CameraNames> backName;  // EVIDENCE: "back" (CamMode 6). Was unk_20.
    NameId<CameraNames> frontName;  // EVIDENCE: "front" (CamMode 7). Was unk_24.

    CameraTriggerHandler(s32 kind);
    virtual ~CameraTriggerHandler() {}
    virtual BOOL create(const char* name, const VecFx32* pos, const VecFx32* axisX, const VecFx32* axisY, const VecFx32* axisZ,
                     LuaRef* table);
};

CameraTriggerHandler::CameraTriggerHandler(s32 kind)
    : triggerKind(kind), followName("follow"), bonnetName("bonnet"), bumperName("bumper"), leftName("left"),
      rightName("right"), backName("back"), frontName("front") {}

BOOL CameraTriggerHandler::create(const char* name, const VecFx32* pos, const VecFx32* axisX, const VecFx32* axisY,
                       const VecFx32* axisZ, LuaRef* table) {
    MtxFx43 matrix;
    matrix.m[0][0] = axisX->x;
    matrix.m[0][1] = axisX->y;
    matrix.m[0][2] = axisX->z;
    matrix.m[1][0] = axisY->x;
    matrix.m[1][1] = axisY->y;
    matrix.m[1][2] = axisY->z;
    matrix.m[2][0] = axisZ->x;
    matrix.m[2][1] = axisZ->y;
    matrix.m[2][2] = axisZ->z;
    matrix.m[3][0] = pos->x;
    matrix.m[3][1] = pos->y;
    matrix.m[3][2] = pos->z;
    gaTrigger* trigger = new gaTrigger(name, &matrix);
    CameraTriggerPart* part = trigger->getPart();
    switch (triggerKind) {
    case 0:
        if (table->has("CameraName")) {
            NameId<CameraNames> id(table->getString("CameraName"));
            part->setMode(0);
            part->setCameraName(id);
        } else {
            delete trigger;
            trigger = 0;
        }
        break;
    case 1: {
        s32 kind = 4;
        if (table->has("CamMode")) {
            NameId<CameraNames> id(table->getString("CamMode"));
            if (id == followName) {
                kind = 1;
            } else if (id == bonnetName) {
                kind = 2;
            } else if (id == bumperName) {
                kind = 3;
            } else if (id == leftName) {
                kind = 4;
            } else if (id == rightName) {
                kind = 5;
            } else if (id == backName) {
                kind = 6;
            } else if (id == frontName) {
                kind = 7;
            }
        }
        part->setMode(kind);
        break;
    }
    case 2:
        if (table->has("NewFOV") || !table->has("LERPDuration")) {
            trigger->part.setFovLerp(table->getNumber("NewFOV"), table->getNumber("LERPDuration"));
        } else {
            delete trigger;
            trigger = 0;
        }
        break;
    default:
        delete trigger;
        trigger = 0;
        break;
    }
    if (trigger == 0) {
        return TRUE;
    }
    triggerListAdd(triggerList, trigger);
    return FALSE;
}
