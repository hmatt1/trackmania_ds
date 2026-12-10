// 0x020958a4..0x02095904 (.text): one translation unit, Thumb. No data in the ROM.
//
// Three template copies, the first of their names in link order, so the rest of the game (src/unk_02095904.cpp,
// overlays 2 and 3) calls these:
//   0x020958a4  Unk_Ptr<?>::~Unk_Ptr(): overlay 3's class at 0x02123fe0 (Thumb D1 0x0210aee0, 0x0210af3c) calls it
//               for its counted pointer at 0x84; the pointee is not known (no other unit's Unk_Ptr type, whose
//               destructors are earlier copies: Unk_0208e034 0x0208bfa4, Unk_0208afe0 0x0208f820, Unk_0208fd8c
//               0x0208f844; Unk_0208f1e8's is later, 0x020c45f8, so not this one either);
//   0x020958c8  Unk_Ptr<Unk_0208e034>::Unk_Ptr(): overlays 2 and 3 pass it to __construct_array with
//               Unk_Ptr<Unk_0208e034>'s destructor (0x0208bfa4) beside it in the literal pools (ov002 0x020ffe00+0x6be0,
//               ov003 0x0210843c, 0x02115558, 0x02117790);
//   0x020958d0  std::string::swap (MSL's basic_string::swap, out of line: `if (this != &str) r_.swap(str.r_)`, the
//               12-byte rep swapped as a struct); src/unk_02095904.cpp's vf5 calls it.
// What the object was is not known: its own functions are gone (nothing called them, so the link dropped them) and it
// has no data in the ROM. A unit of its own: src/unk_020957d0.cpp and src/unk_02095904.cpp match without these, and
// in src/unk_02095904.cpp a string swap's copy comes out after the class's constructor, not before its first
// function (and the link keeps the first copy of a name, so an earlier object had it).
// Names are placeholders.
#include <nitro.h>
#include <string>

#include "unk_0208a960.h"

// REVISIT: everything below only steers the compiler to emit the three copies in the ROM's order; the class, the
// function and the pointee are not known. The link drops all but the copies: Unk_020958a4_S's functions and
// func_020958a4_swap (nothing calls them), Unk_Ptr<Unk_0208e034>'s destructor and Unk_020065f0's D0/D1 (earlier
// copies of the same names).

// The pointee of the counted pointer whose destructor is 0x020958a4 (a class under Unk_020065f0: the destructor
// deletes through vtable slot 1 and counts at 4).
struct Unk_020958a4 : Unk_020065f0 {
};

// The string swap's user. Before the class in the file: functions come in the reverse of their order here, and the
// copy right before its user, after the class's copies.
void func_020958a4_swap(std::string& a, std::string& b) {
    a.swap(b);
}

// A class with both counted pointers: the copies of the members' destructor and constructor come right after its
// constructor (the destructor's for the cleanup), its array's after the destructor.
struct Unk_020958a4_S {
    Unk_Ptr<Unk_020958a4> unk_00;
    Unk_Ptr<Unk_0208e034> unk_04[2];
    Unk_020958a4_S();
    ~Unk_020958a4_S();
};

Unk_020958a4_S::Unk_020958a4_S() {
}

Unk_020958a4_S::~Unk_020958a4_S() {
}
