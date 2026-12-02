// X (vtable 0x020dd5b8): only a virtual destructor. What the layer elements' unk_0C points to (src/unk_020578d4.h).
// REVISIT: src/unk_02046e5c.cpp includes this after its first classes, where it defined the class: included with the
// other headers, the vtable moves in that object's .data. Find which order of declarations the original had.
#ifndef UNK_020DD5B8_H
#define UNK_020DD5B8_H

struct Unk_020dd5b8 {
    virtual ~Unk_020dd5b8() {}
};

#endif
