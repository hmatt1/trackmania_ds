// The trigger list's global and C functions (triggerList*, src/overlay2/ov002_trigger_list.cpp, which has TriggerList).
// Light: the classes are only named here.
#ifndef OV002_TRIGGER_LIST_H
#define OV002_TRIGGER_LIST_H

#include <nitro/types.h>
#include <nitro/fx/fx.h>

struct TriggerList;
struct Trigger;

extern "C" {
// the one TriggerList (made and deleted in src/core/in_game_mode.cpp)
extern TriggerList* triggerList;

void triggerListClear(TriggerList* self);
void triggerListReset(TriggerList* self);
void triggerListUpdate(TriggerList* self);
void triggerListResetPoint(TriggerList* self, s32 playerIndex, VecFx32* pos);
Trigger* triggerListFind(TriggerList* self, const char* name);
void triggerListAdd(TriggerList* self, Trigger* trigger);
}

#endif
