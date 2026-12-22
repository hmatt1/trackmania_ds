// 0x02074d0c..0x02075508 (.text), 0x020e03b8..0x020e04bc (.data), 0x020fbf90 (.bss, trackObjectHandlers): one
// translation unit, Thumb.
//
// TrackObjectHandlers: objects kept by name (a std::map from names to objects it owns, deleted when replaced, removed or
// when it goes); only overlay 2 uses it. The object's functions come in the reverse of their order here, then the
// map's code.
// Names are placeholders except those with an EVIDENCE comment.
#include <nitro.h>
#include <string>
#include <map>
#include <vector>

// What it keeps (vtable 0x020e03c8): objects deleted through their virtual destructor, whose copies are this
// object's. The vtable has a third slot holding 0, which is how this compiler fills a pure virtual function's slot
// (as in 0x020debe8's); overlay 2's classes derived from it fill it.
// EVIDENCE: the base of the handlers overlay 2 registers under the names of the track's objects (src/
//   unk_ov002_0211e7ac.cpp's constructor): "FixedCamera" (FixedCameraHandler), "CameraTrigger", "CarCamTrigger",
//   "CameraFovTrigger" (CameraTriggerHandler), "SoundSource" (SoundSourceHandler), "ChallengeFinishLine" and
//   "ChallengeFinishBox". Was Unk_020e03b8_V.
struct TrackObjectHandler {
    virtual ~TrackObjectHandler() {}
    // EVIDENCE: slot 2: every override takes an object's name, position, three axes and Lua table and makes what
    //   the table describes (a trigger handed to triggerList, a fixed camera, a world sound). The declaration
    //   here has no parameters (the overlay's copies of this class declare them). Was vf2.
    // NOTE: the overlay's copies return BOOL: 0 (FALSE) on success, nonzero on failure (CameraTriggerHandler::create
    //   returns TRUE only when it made no trigger); the return type here is kept.
    virtual void create() = 0;
};

// EVIDENCE: a map from the names of the track's objects to their handlers (add/remove); overlay 2 registers the seven
//   handlers in it and removes them again (src/overlay2/ov002_track_object_handlers_data.cpp). Was Unk_020e03b8.
// NOTE: the lookup by name (who calls create) is not in a decompiled file yet.
struct TrackObjectHandlers {
    std::map<std::string, TrackObjectHandler*> handlers;  // EVIDENCE: add stores the handler under its name, remove and the destructor delete them. Was unk_04.
    // REVISIT: guessed from the constructor alone (0 and the map's end()); nothing in this object reads them.
    u32 unk_10;
    std::map<std::string, TrackObjectHandler*>::iterator unk_14;

    TrackObjectHandlers();
    virtual ~TrackObjectHandlers();
    // EVIDENCE: deletes the handler kept under name (its entry stays, set to 0). Was func_02074d0c.
    void remove(const char* name);
    // EVIDENCE: keeps v under name, deleting the handler it replaces; overlay 2 adds each handler with it. Was
    //   func_02074d58.
    void add(const char* name, TrackObjectHandler* handler);
};

// Stand-in (nothing calls it; the link drops it and the vector code it asks for): the object's string pool starts
// with "vector::at index out of range" and has "vector length error" after the tree's strings, so the original
// used a vector here.
// REVISIT: stand-in. What in the original used the vector (a function the link removed?) is not known. Its element
// is a type of its own so that its copies (vector::at and the rest) are no other object's: a vector<u32>'s at
// would be linked here in place of src/core/game_modes.cpp's.
struct StandinElement {
    u32 unk_00;
};

// Was func_02074d0c_standin: vector::at + reserve stand-in for TrackObjectHandlers::remove's vector code.
void remove_standin() {
    std::vector<StandinElement> v;
    v.at(0);
    v.reserve(1);
}

// EVIDENCE: the one TrackObjectHandlers, made on first use and deleted by overlay 2 (src/overlay2/ov002_track_object_handlers_data.cpp).
//   Was data_020fbf90.
TrackObjectHandlers* trackObjectHandlers;

TrackObjectHandlers::TrackObjectHandlers() : unk_10(0), unk_14(handlers.end()) {}

TrackObjectHandlers::~TrackObjectHandlers() {
    for (std::map<std::string, TrackObjectHandler*>::iterator it = handlers.begin(); it != handlers.end(); ++it) {
        delete it->second;
        it->second = 0;
    }
}

void TrackObjectHandlers::add(const char* name, TrackObjectHandler* handler) {
    remove(name);
    handlers[name] = handler;
}

void TrackObjectHandlers::remove(const char* name) {
    std::map<std::string, TrackObjectHandler*>::iterator it = handlers.find(name);
    if (it != handlers.end()) {
        delete it->second;
        it->second = 0;
    }
}
