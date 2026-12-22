// The profile's C functions (profile*, src/io/profile.cpp; Profile is src/io/save_tables.h's). Light: the class is only
// named here.
#ifndef PROFILE_H
#define PROFILE_H

#include <nitro/types.h>

struct Profile;

extern "C" {
void profileSetCarSkin(Profile* self, u32 environment, s32 skin);
u32 profileGetCarSkins(Profile* self);
s32 profileGetCarSkin(Profile* self, u32 environment);
void profileSetUnk90(Profile* self, u8 v);
void profileSetHotSeatName(Profile* self, u32 playerIndex, const char* name);
void profileSetName(Profile* self, const char* name);
void profileSetInUse(Profile* self, u8 inUse);
void profileSetSoundMode(Profile* self, s32 soundMode);
void profileSetShowOpponentNames(Profile* self, u8 showOpponentNames);
void profileSetCamera(Profile* self, u32 environment, s32 cameraChoice);
void profileSetRumble(Profile* self, u8 rumble);
void profileSetRightHanded(Profile* self, u8 rightHanded);
void profileSetLanguage(Profile* self, s32 language);
}

#endif
