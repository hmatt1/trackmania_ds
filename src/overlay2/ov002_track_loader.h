// The track loader's global and C functions other units call (trackLoader*, src/overlay2/ov002_track_loader.cpp, which
// has TrackLoader). Light: the classes are only named here.
// REVISIT: trackLoaderPack (returns u16) and trackLoaderListFiles (TrackFileName, the owner's TrackPieceView) are not here:
//   their callers (src/editor/track_editor.cpp, src/network/network_file_transfer.cpp) keep their own declarations.
#ifndef OV002_TRACK_LOADER_H
#define OV002_TRACK_LOADER_H

#include <nitro/types.h>
#include <vector>

struct TrackLoader;
struct TrackInfo;

extern "C" {
// the one TrackLoader (src/core/in_game_mode.cpp makes it)
extern TrackLoader* trackLoader;

void trackLoaderLoadTrack(TrackLoader* self, TrackInfo* rec, const char* name, std::vector<u32>* out);
void func_ov002_0212a4fc(TrackLoader* self, void* grid, TrackInfo* rec);
void trackLoaderUnpack(TrackLoader* self, TrackInfo* rec, const u8* buf, u16 size, std::vector<u32>* out);
}

#endif
