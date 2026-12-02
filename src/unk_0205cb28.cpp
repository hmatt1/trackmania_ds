// 0x0205cb28..0x0205cc9c (.text), 0x020de6b8..0x020de6c8 (.data): one translation unit, Thumb.
//
// Unk_0205cc88, a node of a tree (src/unk_020de370.h): its constructor, its destructor (taking itself out of its
// parent and deleting its children), inserting a child after another (or last) and taking a child out. The
// object's functions come in the reverse of their order here.
// Names are placeholders: an address, a vtable slot or an offset, nothing about what a thing is for.
#include <nitro.h>

#include "unk_020de370.h"

Unk_0205cc88::Unk_0205cc88() : unk_04(0), unk_08(0), unk_0C(0), unk_10(0) {}

Unk_0205cc88::~Unk_0205cc88() {
    if (unk_0C != 0) {
        unk_0C->func_0205cb28(this);
    }
    Unk_0205cc88* c = unk_04;
    while (c != 0) {
        Unk_0205cc88* next = c->unk_08;
        delete c;
        c = next;
    }
}

BOOL Unk_0205cc88::func_0205cb78(Unk_0205cc88* child, Unk_0205cc88* after) {
    if (child == 0) {
        return FALSE;
    }
    if (child->unk_0C != 0) {
        child->unk_0C->func_0205cb28(child);
    }
    child->unk_0C = this;
    Unk_0205cc88* p = unk_04;
    if (p == 0) {
        unk_04 = child;
        unk_10 = child;
        return TRUE;
    }
    if (after == 0) {
        unk_10->unk_08 = child;
        unk_10 = child;
    } else {
        for (; p != 0; p = p->unk_08) {
            if (p == after) {
                child->unk_08 = p->unk_08;
                p->unk_08 = child;
                if (p == unk_10) {
                    unk_10 = child;
                }
                return TRUE;
            }
        }
        unk_10->unk_08 = child;
        unk_10 = child;
    }
    return TRUE;
}

BOOL Unk_0205cc88::func_0205cb28(Unk_0205cc88* child) {
    if (child == 0) {
        return FALSE;
    }
    Unk_0205cc88* prev = 0;
    BOOL found = FALSE;
    for (Unk_0205cc88* p = unk_04; p != 0; p = p->unk_08) {
        if (p == child) {
            if (prev != 0) {
                prev->unk_08 = child->unk_08;
            } else {
                unk_04 = child->unk_08;
            }
            if (child == unk_10) {
                unk_10 = prev;
            }
            child->unk_08 = 0;
            child->unk_0C = 0;
            found = TRUE;
            break;
        }
        prev = p;
    }
    return found;
}
