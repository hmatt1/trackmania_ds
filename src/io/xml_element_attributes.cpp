// 0x0205be40..0x0205c348 (.text), 0x020de574..0x020de600 (.data): one translation unit, Thumb.
//
// XmlElement::getAttribute (the value of the pair with a given name, src/unk_020de370.h), then the copies of the
// pairs' vector code: push_back and what it needs, the pair's copy constructor, the vector's late members
// (append_realloc .. erase_at_end) and three of std::string's accessors (0x0205c248..0x0205c250, which other
// objects' copies call). The copies that the first user (0x02058474's object: the vtable and destructors of
// XmlElement, std::string::assign, erase_at_end) or a library object already has are dropped by the link.
#include <nitro.h>
#include <string>
#include <vector>

#include "xml.h"

// Stand-in (nothing calls it; the link drops it). The object's code is one function and copies; the copies come in
// the order the ROM has them when a function before XmlElement::getAttribute adds a pair and then assigns a vector of pairs.
// REVISIT: stand-in. What the original had here is not known (functions the link removed: setting pairs, copying
// a node?). Without the push_back the copies are missing; without the assignment the pair's copy constructor and
// std::string's three accessors come in another order.
// Was func_0205be40_standin: push_back + assign stand-in for XmlElement::getAttribute's pair/vector copies.
void getAttribute_standin(XmlElement* e, const XmlElement* o, const XmlAttribute& a) {
    e->attributes.push_back(a);
    e->attributes = o->attributes;
}

const char* XmlElement::getAttribute(const NameId<XmlNames>& key) const {
    u32 n = attributes.size();
    for (u32 i = 0; i < n; i++) {
        if (attributes[i].name == key) {
            return attributes[i].value.c_str();
        }
    }
    return 0;
}
