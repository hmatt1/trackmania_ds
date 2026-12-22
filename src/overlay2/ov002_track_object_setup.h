// The track object setup's global and C function (src/overlay2/ov002_track_object_setup.cpp). Light: the class is only
// named here.
#ifndef OV002_TRACK_OBJECT_SETUP_H
#define OV002_TRACK_OBJECT_SETUP_H

struct TrackObjectSetup;

extern "C" {
extern TrackObjectSetup* trackObjectSetup;

// REVISIT: main calls it by address (src/core/in_game_mode.cpp); it does nothing.
void func_ov002_0211e7ac(TrackObjectSetup* self);
}

#endif
