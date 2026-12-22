// Overlay 2, 0x0211e7ac..0x0211f2e4 (.text), 0x0212d92c..0x0212da6c (.data), 0x0212c550..0x0212c6f8 (.init, the
// __sinit), 0x0212e5dc..0x0212e668 (.bss), DTCM .bss 0x027e0bb0: one translation unit, all ARM code.
//
// TrackObjectSetup (trackObjectSetup, made and deleted in src/core/in_game_mode.cpp): a list of pointers (overlay 2's
// 0x021103fc, 0x021105a8 and 0x0211086c remove and add them) and the kinds of trigger the track's Lua tables can name.
// Its constructor registers seven handlers in the kept objects of src/race/track_object_handlers.cpp (trackObjectHandlers) and its
// destructor removes them: "FixedCamera" (the FOV handler, 0x021239c8), "CameraTrigger", "CarCamTrigger",
// "CameraFovTrigger" (main's CameraTriggerHandler), "SoundSource" (0x0211e76c), "ChallengeFinishLine" and
// "ChallengeFinishBox" (this file's two handlers). Those two make triggers of this file's two classes, as main's
// gaTrigger (src/collision/camera_trigger_handler.cpp): a plane with a part at 0xf4 (ChallengeFinishLineTrigger) and a box with a marker at 0xf0
// (ChallengeFinishBoxTrigger), each in a pool of its own, with an optional "CullIndex".
// This file's own functions come in the reverse of their order here, as the compiler places them; the two trigger
// classes' come after them (see the REVISIT at the classes). See
// docs/2026-12-10_object_ov002_0211e7ac_notes.md. Names are placeholders except where the code shows what a thing is.
#include <nitro.h>
#include <list>

#include "name_table.h"
#include "lua_ref.h"
#include "visual.h"
#include "trigger.h"
#include "trigger_plane.h"

#include <nitro/code32.h>

// ---- what the unit uses from elsewhere (dsd's names) ----

struct TriggerList;
struct gaTrigger;

// The track objects' handlers' base (src/race/track_object_handlers.cpp; vtable 0x020e03c8, slot 2 pure), as src/collision/camera_trigger_handler.cpp has it.
struct TrackObjectHandler {
    // REVISIT: a byte the derived classes' constructors set to 1 between the two vtable stores, as in
    // src/collision/camera_trigger_handler.cpp.
    u8 unk_04;
    TrackObjectHandler() : unk_04(1) {}
    virtual ~TrackObjectHandler() {}
    // NOTE: returns 0 (FALSE) on success and nonzero on failure: every override returns FALSE after making its
    //   object; CameraTriggerHandler::create returns TRUE only when it made no trigger (src/collision/camera_trigger_handler.cpp).
    virtual BOOL create(const char* name, const VecFx32* pos, const VecFx32* axisX, const VecFx32* axisY, const VecFx32* axisZ,
                     LuaRef* table) = 0;
};

// The handlers by name (src/race/track_object_handlers.cpp, 0x18 bytes); only what this file calls.
struct TrackObjectHandlers {
    u8 unk_04[0x14];

    TrackObjectHandlers();
    virtual ~TrackObjectHandlers();
    void remove(const char* name);
    void add(const char* name, TrackObjectHandler* handler);
};

// Main's camera trigger handler (src/collision/camera_trigger_handler.cpp, 0x28 bytes).
struct CameraTriggerHandler : TrackObjectHandler {
    u8 unk_08[0x20];

    CameraTriggerHandler(s32 kind);
    virtual ~CameraTriggerHandler();
    virtual BOOL create(const char* name, const VecFx32* pos, const VecFx32* axisX, const VecFx32* axisY, const VecFx32* axisZ,
                     LuaRef* table);
};

// Overlay 2's "SoundSource" handler (12 bytes; 0x0211e660..0x0211e7ac is its object).
struct SoundSourceHandler : TrackObjectHandler {
    u32 noSample;  // See src/overlay2/ov002_sound_source_handler.cpp. Was unk_08.

    SoundSourceHandler();
    virtual ~SoundSourceHandler();
    virtual BOOL create(const char* name, const VecFx32* pos, const VecFx32* axisX, const VecFx32* axisY, const VecFx32* axisZ,
                     LuaRef* table);
};

// Overlay 2's "FOV" handler (8 bytes; its object is 0x021239c8..0x02123a88, vtable 0x0212dcb8). Its constructor is
// inlined here.
struct FixedCameraHandler : TrackObjectHandler {
    FixedCameraHandler() {}
    virtual ~FixedCameraHandler();
    virtual BOOL create(const char* name, const VecFx32* pos, const VecFx32* axisX, const VecFx32* axisY, const VecFx32* axisZ,
                     LuaRef* table);
};

// The box (src/collision/trigger_box.cpp).
struct TriggerBox {
    MtxFx43 matrix;
    MtxFx43 inverse;
    fx32 halfX;
    fx32 halfY;
    fx32 halfZ;

    TriggerBox(const MtxFx43* matrix_);
    virtual void drawDebug(const MtxFx43* unused);
    void setMatrix(const MtxFx43* matrix_);
    void scaleBy(fx32 scale);
    void moveBy(const VecFx32* delta);
    BOOL isInside(const VecFx32* point, int unused, u8* out);
    void func_020a64d4();
};

// The box trigger's marker (src/collision/challenge_finish_box_part.cpp; its base is overlay 2's TriggerMarker).
struct ChallengeFinishBoxPart {
    u8 unk_04[0xc];

    // REVISIT: main declares the last two parameters as int; the box trigger passes its name and matrix.
    ChallengeFinishBoxPart(Trigger* boxTrigger_, int unused, int placeMatrix);
    virtual ~ChallengeFinishBoxPart();
    void update();
    void reset(const MtxFx43* matrix);
    void onLeave(int playerIndex);
    void onStay(int playerIndex);
    void onEnter(int playerIndex);
};

// The plane trigger's part (4 bytes). REVISIT: main's functions for it (src/core/pad_input.cpp) are empty and have C
// names; what the part is, is not known.
struct PlaneTriggerPart {
    u32 unk_00;
};

extern "C" {
extern TriggerList* triggerList;
extern TrackObjectHandlers* trackObjectHandlers;

void poolRelease(ObjectPool* pool);
void func_020a7318(PlaneTriggerPart* p, const MtxFx43* m);
void func_020a731c(PlaneTriggerPart* p, const VecFx32* v);
void func_020a7320(PlaneTriggerPart* p, const MtxFx43* m);
void func_020a7324(PlaneTriggerPart* p);
void func_020a7328(PlaneTriggerPart* p, int i);
void func_020a732c(PlaneTriggerPart* p, int i);
void func_020a7330(PlaneTriggerPart* p, int i);
void func_020a7334(PlaneTriggerPart* p, Trigger* base, const char* name, const MtxFx43* m);
// REVISIT: members of the marker's base, TriggerMarker.
void triggerMarkerSetMatrix(ChallengeFinishBoxPart* self, const MtxFx43* matrix);
void triggerMarkerSetPosition(ChallengeFinishBoxPart* self, const VecFx32* pos);
void triggerListAdd(TriggerList* self, Trigger* trigger);
}

static inline TrackObjectHandlers* trackObjectHandlersGetInstance() {
    if (trackObjectHandlers == 0) {
        trackObjectHandlers = new TrackObjectHandlers();
    }
    return trackObjectHandlers;
}

// ---- the unit ----

// REVISIT: the two trigger classes are written as class templates (with a dummy parameter) because the ROM has
// their functions after all of this file's own, each deleting destructor (D0) last and in reverse order, with
// std::string's destructor inlined in it, which is how class templates' members come out here (instantiated at the end
// of the unit). Main's gaTrigger may be one instance of the same template; what the original was is not known.
// REVISIT: each class's pool (one block, named "gaTrigger") and the byte isDebugDrawn/setDebugDrawn read and write are its static
// members. That gives the ROM's .bss (0x0212e5dc..0x0212e668): main's pool's destructor-chain entry, then for the box
// and then the plane the chain entry, the pool and the byte, then the guards. Templates' static members come out per
// template in the reverse of the order the templates are defined in, which is why the plane is defined first and
// main's pool's template last; what the original had is not known.

// The plane trigger (0xf8 bytes, vtable 0x0212d954).
// EVIDENCE: what ChallengeFinishLineHandler (the "ChallengeFinishLine" handler) makes from the object's table. Was
//   Unk_ov002_0211f014 (the template Unk_ov002_0211f014_T).
template <int N>
struct ChallengeFinishLineTrigger_T : Trigger {
    TriggerPlane plane;  // EVIDENCE: the plane testPoint checks the players' points against (crossedInside), as CheckpointTrigger's. Was unk_80.
    PlaneTriggerPart part;  // EVIDENCE: the part testPoint reports enter/stay/leave to (main's empty func_020a7330/2c/28). Was unk_F4.

    ChallengeFinishLineTrigger_T(const char* name_, const MtxFx43* plane_) : Trigger(name_, plane_), plane(plane_) {
        func_020a7334(&part, this, name_, plane_);
    }
    virtual ~ChallengeFinishLineTrigger_T() {}
    virtual void setPosition(const VecFx32* position) {
        Trigger::setPosition(position);
        plane.setCenter(position);
        func_020a731c(&part, position);
    }
    virtual void setMatrix(const MtxFx43* matrix_) {
        Trigger::setMatrix(matrix_);
        func_020a7318(&part, matrix_);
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
                    func_020a7330(&part, playerIndex);
                    insideMask |= bit;
                } else {
                    func_020a732c(&part, playerIndex);
                }
            } else if (insideMask & bit) {
                insideMask &= ~bit;
                func_020a7328(&part, playerIndex);
            }
        } else {
            insideMask = 0;
        }
    }
    virtual void reset() {
        Trigger::reset();
        plane.setFromMatrix(&savedMatrix);
        func_020a7320(&part, &savedMatrix);
        insideMask = 0;
    }
    virtual void update() { func_020a7324(&part); }
    virtual void drawDebug(const MtxFx43* matrix_) { plane.drawDebug(matrix_); }
    virtual u8 isDebugDrawn() { return s_unk; }
    virtual void setDebugDrawn(u8 drawn) { s_unk = drawn; }

    static void* operator new(size_t size) {
        return poolAlloc(&s_pool, size, size);
    }
    static void operator delete(void* p, size_t size) {
        poolFree(&s_pool, p, size, size);
    }

    static ObjectPool s_pool;
    static u8 s_unk;
};

template <int N>
ObjectPool ChallengeFinishLineTrigger_T<N>::s_pool(1, "gaTrigger");

template <int N>
u8 ChallengeFinishLineTrigger_T<N>::s_unk;

typedef ChallengeFinishLineTrigger_T<0> ChallengeFinishLineTrigger;

// The box trigger (0x100 bytes, vtable 0x0212d98c).
// EVIDENCE: what ChallengeFinishBoxHandler (the "ChallengeFinishBox" handler) makes from the object's table. Was
//   Unk_ov002_0211edf4 (the template Unk_ov002_0211edf4_T).
template <int N>
struct ChallengeFinishBoxTrigger_T : Trigger {
    TriggerBox box;  // EVIDENCE: the box testPoint checks the players' points against (isInside), moved and scaled with the trigger. Was unk_80.
    ChallengeFinishBoxPart part;  // EVIDENCE: the ChallengeFinishBoxPart (a trigger marker) testPoint reports enter/stay/leave to. Was unk_F0.

    ChallengeFinishBoxTrigger_T(const char* name_, const MtxFx43* matrix_)
        : Trigger(name_, matrix_), box(matrix_), part(this, (int)name_, (int)matrix_) {}
    virtual ~ChallengeFinishBoxTrigger_T() {}
    virtual void setPosition(const VecFx32* position) {
        Trigger::setPosition(position);
        box.moveBy(position);
        triggerMarkerSetPosition(&part, position);
    }
    virtual void setMatrix(const MtxFx43* matrix_) {
        Trigger::setMatrix(matrix_);
        triggerMarkerSetMatrix(&part, matrix_);
    }
    virtual void vf4(fx32 scale) { box.scaleBy(scale); }
    virtual void resetPoint(int playerIndex, const VecFx32* point) {
        box.func_020a64d4();
        insideMask &= ~(1 << playerIndex);
    }
    virtual void testPoint(int playerIndex, const VecFx32* point) {
        if (enabled) {
            s32 bit = 1 << playerIndex;
            u8 b = 0;
            if (box.isInside(point, playerIndex, &b)) {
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
        box.setMatrix(&savedMatrix);
        part.reset(&savedMatrix);
        insideMask = 0;
    }
    virtual void update() { part.update(); }
    virtual void drawDebug(const MtxFx43* matrix_) { box.drawDebug(matrix_); }
    virtual u8 isDebugDrawn() { return s_unk; }
    virtual void setDebugDrawn(u8 drawn) { s_unk = drawn; }

    static void* operator new(size_t size) {
        return poolAlloc(&s_pool, size, size);
    }
    static void operator delete(void* p, size_t size) {
        poolFree(&s_pool, p, size, size);
    }

    static ObjectPool s_pool;
    static u8 s_unk;
};

template <int N>
ObjectPool ChallengeFinishBoxTrigger_T<N>::s_pool(1, "gaTrigger");

template <int N>
u8 ChallengeFinishBoxTrigger_T<N>::s_unk;

typedef ChallengeFinishBoxTrigger_T<0> ChallengeFinishBoxTrigger;

// Main's gaTrigger pool (data_020ffc70, src/collision/camera_trigger_handler.cpp). The destructor clears it, so this unit's __sinit
// makes it too (under main's guard, data_020ffca0); the link keeps main's copy of it.
// Was Unk_020a6b5c_Pool: symbols.txt kept the mangled names _ZN17Unk_020a6b5c_PoolI9gaTriggerE6s_poolE and its
// guard variable at fixed addresses; MWCC won't define a static member through a typedef alias, so the template
// carries the name and GaTriggerPool<gaTrigger> is used at call sites.
template <class T>
struct GaTriggerPool {
    static ObjectPool s_pool;
};

template <class T>
ObjectPool GaTriggerPool<T>::s_pool(0x38, "gaTrigger");

// No typedef: GaTriggerPool is the template name; GaTriggerPool<gaTrigger> is used at call sites.

// The trigger's "CullIndex", when its table has one.
// REVISIT: a function template stands for the four separate "CullIndex" strings (the strings of an inline function
// with external linkage are data items of their own, one pair per instance); what the original had is not known.
template <class T>
inline void setCullTrigger(T* trigger, LuaRef* table) { // Was Unk_ov002_0211e7ac_setCull.
    if (table->has("CullIndex")) {
        int i = table->getNumber("CullIndex");
        if (i >= 0) {
            trigger->setCullIndex(i >> FX32_SHIFT);
        }
    }
}

// The "ChallengeFinishLine" handler (vtable 0x0212d940): a plane trigger.
// EVIDENCE: registered under "ChallengeFinishLine" by the constructor below; create makes a
//   ChallengeFinishLineTrigger. Was Unk_ov002_0211eb14.
struct ChallengeFinishLineHandler : TrackObjectHandler {
    virtual ~ChallengeFinishLineHandler();
    virtual BOOL create(const char* name, const VecFx32* pos, const VecFx32* axisX, const VecFx32* axisY, const VecFx32* axisZ,
                     LuaRef* table);
};

// The "ChallengeFinishBox" handler (vtable 0x0212d92c): a box trigger.
// EVIDENCE: registered under "ChallengeFinishBox" by the constructor below; create makes a ChallengeFinishBoxTrigger.
//   Was Unk_ov002_0211eb5c.
struct ChallengeFinishBoxHandler : TrackObjectHandler {
    virtual ~ChallengeFinishBoxHandler();
    virtual BOOL create(const char* name, const VecFx32* pos, const VecFx32* axisX, const VecFx32* axisY, const VecFx32* axisZ,
                     LuaRef* table);
};

// What the list holds (MovableObjectList, src/overlay2/ov002_trigger_list.cpp; was Unk_027e0bb0_Elem). The callers of
// addElement/removeElement (0x021103fc, 0x021105a8, 0x0211086c) are TriggerList's destructors and constructor.
struct MovableObjectList;

// EVIDENCE: made by InGameMode::enter, deleted by its leave (src/core/in_game_mode.cpp); its constructor registers overlay
//   2's track object handlers ("FixedCamera", "CameraTrigger", "CarCamTrigger", "CameraFovTrigger", "SoundSource",
//   "ChallengeFinishLine", "ChallengeFinishBox") with trackObjectHandlers, its destructor removes them and deletes
//   the registry; TriggerList adds itself to its list (addElement) and takes itself off (removeElement).
//   Was Unk_027e0bb0.
struct TrackObjectSetup {
    std::list<MovableObjectList*> unk_00;

    TrackObjectSetup();
    ~TrackObjectSetup();
    void removeElement(MovableObjectList* list);
    void addElement(MovableObjectList* list);
};

// The one TrackObjectSetup (src/core/in_game_mode.cpp makes and deletes it), in DTCM.
// REVISIT: that this object defines it is read from the DTCM order and the constructor's place (docs/
// 2026-12-10_dtcm_notes.md), not shown: each pointer of 0x027e0ba4..0x027e0c04 standing with its class's file gives
// their order; one object holding several of 0x027e0ba4..0x027e0bb8 (their creator src/core/in_game_mode.cpp, or overlay
// 2's RaceTrack object, linked after unk_020a0350.o by its ITCM part src/race/update_race.cpp, which uses all of them
// but this one) would give it only by the size sort's chance order. Each choice links to the same bytes; only the
// original's source or map would decide.
#include <nitro/dtcm_begin.h>
// EVIDENCE: the one TrackObjectSetup (InGameMode::enter news it, leave deletes it). Was data_027e0bb0.
TrackObjectSetup* trackObjectSetup;
#include <nitro/dtcm_end.h>

// REVISIT: main calls it by address (src/core/in_game_mode.cpp); it does nothing.
extern "C" void func_ov002_0211e7ac(TrackObjectSetup* self);

BOOL ChallengeFinishBoxHandler::create(const char* name, const VecFx32* pos, const VecFx32* axisX, const VecFx32* axisY, const VecFx32* axisZ,
                                LuaRef* table) {
    MtxFx43 matrix;
    matrix.m[3][0] = pos->x;
    matrix.m[3][1] = pos->y;
    matrix.m[3][2] = pos->z;
    matrix.m[0][0] = axisX->x;
    matrix.m[0][1] = axisX->y;
    matrix.m[0][2] = axisX->z;
    matrix.m[2][0] = axisZ->x;
    matrix.m[2][1] = axisZ->y;
    matrix.m[2][2] = axisZ->z;
    matrix.m[1][0] = axisY->x;
    matrix.m[1][1] = axisY->y;
    matrix.m[1][2] = axisY->z;
    ChallengeFinishBoxTrigger* trigger = new ChallengeFinishBoxTrigger(name, &matrix);
    setCullTrigger(trigger, table);
    triggerListAdd(triggerList, trigger);
    return FALSE;
}

BOOL ChallengeFinishLineHandler::create(const char* name, const VecFx32* pos, const VecFx32* axisX, const VecFx32* axisY, const VecFx32* axisZ,
                                LuaRef* table) {
    MtxFx43 matrix;
    matrix.m[3][0] = pos->x;
    matrix.m[3][1] = pos->y;
    matrix.m[3][2] = pos->z;
    matrix.m[0][0] = axisX->x;
    matrix.m[0][1] = axisX->y;
    matrix.m[0][2] = axisX->z;
    matrix.m[2][0] = axisZ->x;
    matrix.m[2][1] = axisZ->y;
    matrix.m[2][2] = axisZ->z;
    matrix.m[1][0] = axisY->x;
    matrix.m[1][1] = axisY->y;
    matrix.m[1][2] = axisY->z;
    ChallengeFinishLineTrigger* trigger = new ChallengeFinishLineTrigger(name, &matrix);
    setCullTrigger(trigger, table);
    triggerListAdd(triggerList, trigger);
    return FALSE;
}

ChallengeFinishBoxHandler::~ChallengeFinishBoxHandler() {}

ChallengeFinishLineHandler::~ChallengeFinishLineHandler() {}

TrackObjectSetup::TrackObjectSetup() {
    TrackObjectHandlers* handlers = trackObjectHandlersGetInstance();
    handlers->add("FixedCamera", new FixedCameraHandler());
    handlers->add("CameraTrigger", new CameraTriggerHandler(0));
    handlers->add("CarCamTrigger", new CameraTriggerHandler(1));
    handlers->add("CameraFovTrigger", new CameraTriggerHandler(2));
    handlers->add("SoundSource", new SoundSourceHandler());
    handlers->add("ChallengeFinishLine", new ChallengeFinishLineHandler());
    handlers->add("ChallengeFinishBox", new ChallengeFinishBoxHandler());
}

TrackObjectSetup::~TrackObjectSetup() {
    TrackObjectHandlers* handlers = trackObjectHandlersGetInstance();
    handlers->remove("ChallengeFinishBox");
    handlers->remove("ChallengeFinishLine");
    handlers->remove("SoundSource");
    handlers->remove("CameraFovTrigger");
    handlers->remove("CarCamTrigger");
    handlers->remove("CameraTrigger");
    handlers->remove("FixedCamera");
    delete trackObjectHandlers;
    trackObjectHandlers = 0;
    poolRelease(&GaTriggerPool<gaTrigger>::s_pool);
}

// EVIDENCE: push_back to the list; TriggerList's constructor passes itself. Was func_ov002_0211e80c.
void TrackObjectSetup::addElement(MovableObjectList* list) {
    unk_00.push_back(list);
}

// EVIDENCE: erases e from the list; TriggerList's destructor passes itself. Was func_ov002_0211e7b0.
void TrackObjectSetup::removeElement(MovableObjectList* list) {
    for (std::list<MovableObjectList*>::iterator it = unk_00.begin(); it != unk_00.end(); ++it) {
        if (*it == list) {
            unk_00.erase(it);
            return;
        }
    }
}

void func_ov002_0211e7ac(TrackObjectSetup* self) {}
