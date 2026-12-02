// 0x0205be40..0x0205c348 (.text), 0x020de574..0x020de600 (.data): one translation unit, Thumb.
//
// Unk_020de370::func_0205be40 (the value of the pair with a given name, src/unk_020de370.h), then the copies of the
// pairs' vector code: push_back and what it needs, the pair's copy constructor, the vector's late members
// (append_realloc .. erase_at_end) and three of std::string's accessors (0x0205c248..0x0205c250, which other
// objects' copies call). The copies that the first user (0x02058474's object: the vtable and destructors of
// Unk_020de370, std::string::assign, erase_at_end) or a library object already has are dropped by the link.
// Names are placeholders: an address, a vtable slot or an offset, nothing about what a thing is for.
#include <nitro.h>
#include <string>
#include <vector>

#include "unk_020de370.h"

// Stand-in (nothing calls it; the link drops it). The object's code is one function and copies; the copies come in
// the order the ROM has them when a function before func_0205be40 adds a pair and then assigns a vector of pairs.
// REVISIT: stand-in. What the original had here is not known (functions the link removed: setting pairs, copying
// a node?). Without the push_back the copies are missing; without the assignment the pair's copy constructor and
// std::string's three accessors come in another order.
void func_0205be40_standin(Unk_020de370* e, const Unk_020de370* o, const Unk_020de370_Attr& a) {
    e->unk_18.push_back(a);
    e->unk_18 = o->unk_18;
}

const char* Unk_020de370::func_0205be40(const Unk_020069b8_T<Unk_020f35f4>& key) const {
    u32 n = unk_18.size();
    for (u32 i = 0; i < n; i++) {
        if (unk_18[i].unk_00 == key) {
            return unk_18[i].unk_04.c_str();
        }
    }
    return 0;
}
