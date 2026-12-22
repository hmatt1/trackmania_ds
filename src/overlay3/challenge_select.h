// The challenges' count and names (src/overlay3/challenge_select.cpp), for a mode and a difficulty; the multiplayer
// challenge select and the statistics pages use them too.
#ifndef CHALLENGE_SELECT_H
#define CHALLENGE_SELECT_H

#include <nitro/types.h>

extern "C" {
s32 getChallengeCount(s32 mode, s32 diff);
void getChallengeName(char* buf, int size, s32 mode, s32 diff, int challenge, s32 env);
}

#endif
