// func_020923ac: empties a tag table that holds no entries (src/unk_02091efc.cpp and the next object, 0x02092e38,
// call it, ARM; the copy the link keeps is unk_02091efc.o's, right after its first caller). No instruction-mode pragmas: the
// including file reads it after <nitro/code32.h>.
// REVISIT: probably an inline member of Unk_02006a40 (src/unk_020069b8.h); kept out of that header so the units that
// read it do not change.
#ifndef UNK_020923AC_H
#define UNK_020923AC_H

#include "unk_020069b8.h"

inline void func_020923ac(Unk_02006a40* t) {
    if (t->unk_30 != 0) {
        return;
    }
    t->unk_24.clear();
    t->unk_00.clear();
    t->unk_18.clear();
    t->unk_0C.clear();
    t->unk_32 = 0;
    t->unk_34 = 0;
}

// A tag table emptied through its singleton (inlined, its calls stay calls: see Unk_020069f8_T::reserve).
template <class T>
inline void func_clearTable() {
    func_020923ac(Unk_020069f8_T<T>::getInstance()->getUnk04());
}

#endif
