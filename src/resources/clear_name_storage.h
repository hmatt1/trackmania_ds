// clearNameStorageIfEmpty: empties a tag table that holds no entries (src/core/in_game_mode.cpp and the next object, 0x02092e38,
// call it, ARM; the copy the link keeps is unk_02091efc.o's, right after its first caller). No instruction-mode pragmas: the
// including file reads it after <nitro/code32.h>.
// REVISIT: probably an inline member of NameTableStorage (src/resources/name_table.h); kept out of that header so the units that
// read it do not change.
#ifndef UNK_020923AC_H
#define UNK_020923AC_H

#include "name_table.h"

// EVIDENCE: when count is 0, clears the four vectors and maxCount/nextId. Was func_020923ac.
inline void clearNameStorageIfEmpty(NameTableStorage* self) {
    if (self->count != 0) {
        return;
    }
    self->entries.clear();
    self->slotOfId.clear();
    self->freeIds.clear();
    self->idOfSlot.clear();
    self->maxCount = 0;
    self->nextId = 0;
}

// A tag table emptied through its singleton (inlined, its calls stay calls: see NameTable::reserve).
template <class T>
inline void func_clearTable() {
    clearNameStorageIfEmpty(NameTable<T>::getInstance()->getStorage());
}

#endif
