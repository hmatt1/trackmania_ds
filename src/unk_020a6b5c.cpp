// 0x020a6b5c..0x020a7228 (.text), 0x020e1f98..0x020e2040 (.data), 0x020ffc64..0x020ffca4 (.bss), __sinit at
// 0x020d4054: one translation unit, ARM.
//
// gaTrigger (vtable 0x020e1fac; the name is its pool's, "gaTrigger"): an Trigger (src/unk_020a6154.h) with an
// TriggerPlane (the plane, at 0x80) and an CameraTriggerPart (at 0xf4), made in its pool (data_020ffc70, 0x38 blocks).
// insideMask (the base's) holds a bit per point index that was inside the plane's square when it crossed it (testPoint).
//
// CameraTriggerHandler (vtable 0x020e1f98), derived from the kept objects of src/unk_02074d0c.cpp, made by overlay 2: the
// ids of seven names (followName..frontName) and a kind (triggerKind). Its create makes a gaTrigger from a name, a position, three
// rows and a Lua table: kind 0 reads "CameraName" (an id), kind 1 "CamMode" (which of the seven names, 4 when none or
// "left"), kind 2 "NewFOV" and "LERPDuration" (numbers); it hands the trigger to overlay 2's triggerList and
// returns 0, or 1 when the table lacks what the kind needs.
// The functions come in the reverse of their order here. Names are placeholders except gaTrigger and those with an
// EVIDENCE comment.
#include <nitro.h>

#include "unk_020069b8.h"
#include "unk_02053a78.h"
#include "unk_020578d4.h"
#include "unk_020a6154.h"
#include "unk_020a6a88.h"
#include "unk_020a6b1c.h"

#include <nitro/code32.h>

struct TriggerList;
extern "C" TriggerList* triggerList;

// The kept objects' base (src/unk_02074d0c.cpp; vtable 0x020e03c8, slot 2 pure).
struct TrackObjectHandler {
    // REVISIT: a byte the derived class's constructor sets to 1 between the two vtable stores, so set here; src/unk_02074d0c.cpp's
    // declaration has no fields.
    u8 unk_04;
    TrackObjectHandler() : unk_04(1) {}
    virtual ~TrackObjectHandler() {}
    virtual BOOL create(const char* name, const VecFx32* pos, const VecFx32* r0, const VecFx32* r1, const VecFx32* r2,
                     LuaRef* t) = 0;
};

extern "C" void triggerListAdd(TriggerList* self, Trigger* t);

// REVISIT: a class template's static member stands for the guarded pool (its __sinit tests data_020ffca0); what
// the original's template was is not known. Its name is written in the initializer: the ROM's pool has "gaTrigger"
// last, where the __sinit's strings go (an inline function's string would be a data item of its own).
// REVISIT: the byte isDebugDrawn/setDebugDrawn read and write (data_020ffc9c) comes after the pool in .bss, which a plain static member
// (sorted with the file's other data, smallest first) does not give; as a class template's static it does.
template <class T>
struct Unk_020a6b5c_Flag {
    static u8 s_unk;
};

template <class T>
u8 Unk_020a6b5c_Flag<T>::s_unk;

template <class T>
struct Unk_020a6b5c_Pool {
    static ObjectPool s_pool;
};

template <class T>
ObjectPool Unk_020a6b5c_Pool<T>::s_pool(0x38, "gaTrigger");

struct gaTrigger : Trigger {
    TriggerPlane plane;  // EVIDENCE: the plane testPoint checks the players' points against (crossedInside), reset from the trigger's matrix, as CheckpointTrigger's. Was unk_80.
    CameraTriggerPart part;  // EVIDENCE: the CameraTriggerPart testPoint reports enter/stay/leave to (getPart; CameraTriggerHandler::create sets its mode, camera name and FOV lerp). Was unk_F4.

    // REVISIT: CameraTriggerHandler::create reads its part through this; written as &g->part the part and the kind swap
    // callee-saved registers (a value from an inline function counts as given later).
    CameraTriggerPart* getPart() { return &part; }

    gaTrigger(const char* name, const MtxFx43* matrix) : Trigger(name, matrix), plane(matrix), part(this, name, matrix) {}
    virtual ~gaTrigger() {}
    virtual void setPosition(const VecFx32* v) {
        Trigger::setPosition(v);
        plane.setCenter(v);
        part.setPosition(v);
    }
    virtual void setMatrix(const MtxFx43* m) {
        Trigger::setMatrix(m);
        part.setMatrix(m);
    }
    virtual void vf4(fx32 s) { plane.func_020a68d0(); }
    virtual void resetPoint(int sideIndex, const VecFx32* v) {
        plane.recordSide(sideIndex, v);
        insideMask &= ~(1 << sideIndex);
    }
    virtual void testPoint(int sideIndex, const VecFx32* v) {
        if (enabled) {
            s32 bit = 1 << sideIndex;
            u8 b = 0;
            if (plane.crossedInside(v, sideIndex, &b)) {
                if (!(insideMask & bit)) {
                    part.onEnter(sideIndex);
                    insideMask |= bit;
                } else {
                    part.onStay(sideIndex);
                }
            } else if (insideMask & bit) {
                insideMask &= ~bit;
                part.onLeave(sideIndex);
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
    virtual void drawDebug(const MtxFx43* m) { plane.drawDebug(m); }
    virtual u8 isDebugDrawn() { return Unk_020a6b5c_Flag<gaTrigger>::s_unk; }
    virtual void setDebugDrawn(u8 v) { Unk_020a6b5c_Flag<gaTrigger>::s_unk = v; }

    static void* operator new(size_t size) {
        return poolAlloc(&Unk_020a6b5c_Pool<gaTrigger>::s_pool, size, size);
    }
    static void operator delete(void* p, size_t size) {
        poolFree(&Unk_020a6b5c_Pool<gaTrigger>::s_pool, p, size, size);
    }
};

// EVIDENCE: overlay 2 registers three of them as the handlers of the track's "CameraTrigger" (kind 0),
//   "CarCamTrigger" (1) and "CameraFovTrigger" (2) objects (src/unk_ov002_0211e7ac.cpp:409-411); create makes a gaTrigger
//   and fills its CameraTriggerPart from "CameraName", "CamMode" or "NewFOV"/"LERPDuration". Was Unk_020a6f64.
// NOTE: the "CamMode" numbers (follow 1, bonnet 2, bumper 3, left 4, right 5, back 6, front 7) are not
//   CameraManager's kinds (CarMountedCamera's kinds 6..10 are the side/back/front places); what reads mode is not
//   known yet.
struct CameraTriggerHandler : TrackObjectHandler {
    s32 triggerKind;  // EVIDENCE: the constructor's argument: 0 "CameraTrigger", 1 "CarCamTrigger", 2 "CameraFovTrigger". Was unk_08.
    NameId<Unk_020f35fc> followName;  // EVIDENCE: "follow" (CamMode 1). Was unk_0C.
    NameId<Unk_020f35fc> bonnetName;  // EVIDENCE: "bonnet" (CamMode 2). Was unk_10.
    NameId<Unk_020f35fc> bumperName;  // EVIDENCE: "bumper" (CamMode 3). Was unk_14.
    NameId<Unk_020f35fc> leftName;  // EVIDENCE: "left" (CamMode 4, also the default). Was unk_18.
    NameId<Unk_020f35fc> rightName;  // EVIDENCE: "right" (CamMode 5). Was unk_1C.
    NameId<Unk_020f35fc> backName;  // EVIDENCE: "back" (CamMode 6). Was unk_20.
    NameId<Unk_020f35fc> frontName;  // EVIDENCE: "front" (CamMode 7). Was unk_24.

    CameraTriggerHandler(s32 kind);
    virtual ~CameraTriggerHandler() {}
    virtual BOOL create(const char* name, const VecFx32* pos, const VecFx32* r0, const VecFx32* r1, const VecFx32* r2,
                     LuaRef* t);
};

CameraTriggerHandler::CameraTriggerHandler(s32 kind)
    : triggerKind(kind), followName("follow"), bonnetName("bonnet"), bumperName("bumper"), leftName("left"),
      rightName("right"), backName("back"), frontName("front") {}

BOOL CameraTriggerHandler::create(const char* name, const VecFx32* pos, const VecFx32* r0, const VecFx32* r1,
                       const VecFx32* r2, LuaRef* t) {
    MtxFx43 m;
    m.m[0][0] = r0->x;
    m.m[0][1] = r0->y;
    m.m[0][2] = r0->z;
    m.m[1][0] = r1->x;
    m.m[1][1] = r1->y;
    m.m[1][2] = r1->z;
    m.m[2][0] = r2->x;
    m.m[2][1] = r2->y;
    m.m[2][2] = r2->z;
    m.m[3][0] = pos->x;
    m.m[3][1] = pos->y;
    m.m[3][2] = pos->z;
    gaTrigger* g = new gaTrigger(name, &m);
    CameraTriggerPart* part = g->getPart();
    switch (triggerKind) {
    case 0:
        if (t->has("CameraName")) {
            NameId<Unk_020f35fc> id(t->getString("CameraName"));
            part->setMode(0);
            part->setCameraName(id);
        } else {
            delete g;
            g = 0;
        }
        break;
    case 1: {
        s32 kind = 4;
        if (t->has("CamMode")) {
            NameId<Unk_020f35fc> id(t->getString("CamMode"));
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
        if (t->has("NewFOV") || !t->has("LERPDuration")) {
            g->part.setFovLerp(t->getNumber("NewFOV"), t->getNumber("LERPDuration"));
        } else {
            delete g;
            g = 0;
        }
        break;
    default:
        delete g;
        g = 0;
        break;
    }
    if (g == 0) {
        return TRUE;
    }
    triggerListAdd(triggerList, g);
    return FALSE;
}
