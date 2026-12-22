// TrackObjectHandler: the base of the track objects' handlers (vtable 0x020e03c8, slot 2 pure; its copies of the inline
// functions are in src/race/track_object_handlers.cpp's object, which declares the class on its own: no field, create
// without arguments, so that its derived classes' constructors store nothing here). The handlers make the objects a
// track's script names (camera triggers, fixed cameras, sound sources, ...). No instruction-mode pragmas: the
// including file chooses (the handlers include it in ARM).
#ifndef TRACK_OBJECT_HANDLER_H
#define TRACK_OBJECT_HANDLER_H

#include <nitro/types.h>
#include <nitro/fx/fx.h>

struct LuaRef;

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

#endif
