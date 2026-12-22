// The profile name entry (NameEntryScreen, screen 8; src/overlay3/name_entry.cpp): the C functions the profile and hot
// seat screens hand it a name with and read the name and the cancel back with.
#ifndef NAME_ENTRY_H
#define NAME_ENTRY_H

#include <nitro/types.h>

extern "C" {
void nameEntryScreenSetName(const char* name);
char* nameEntryScreenGetName();
u8 nameEntryScreenWasCancelled();
}

#endif
