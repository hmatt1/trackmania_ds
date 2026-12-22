// 0x020958a4..0x02095904 (.text): one translation unit, Thumb. No data in the ROM.
//
// Three template copies, the first of their names in link order, so the rest of the game (src/network/network_file_transfer.cpp,
// overlays 2 and 3) calls these:
//   0x020958a4  Ptr<Menu>::~Ptr(): overlay 3's credits (src/overlay3/credits.cpp, Thumb D1
//               0x0210aee0, 0x0210af3c) call it for their base's texts' tree at 0x84 (ScrollingTextScreen::textTree,
//               which 0x0210b300 sets to a new Menu); nothing else calls it, and the other units' copies of
//               the name come later in link order;
//   0x020958c8  Ptr<MenuNode>::Ptr(): overlays 2 and 3 pass it to __construct_array with
//               Ptr<MenuNode>'s destructor (0x0208bfa4) beside it in the literal pools (ov002 0x020ffe00+0x6be0,
//               ov003 0x0210843c, 0x02115558, 0x02117790);
//   0x020958d0  std::string::swap (MSL's basic_string::swap, out of line: `if (this != &str) r_.swap(str.r_)`, the
//               12-byte rep swapped as a struct); src/network/network_file_transfer.cpp's vf5 calls it.
// What the object was is not known: its own functions are gone (nothing called them, so the link dropped them) and it
// has no data in the ROM. A unit of its own: src/menus/load_save_state.cpp and src/network/network_file_transfer.cpp match without these, and
// in src/network/network_file_transfer.cpp a string swap's copy comes out after the class's constructor, not before its first
// function (and the link keeps the first copy of a name, so an earlier object had it).
// Names still in placeholder form (an address, a vtable slot or an offset) say nothing about what a thing is for.
#include <nitro.h>
#include <string>

#include "menus/ui_nodes.h"

// REVISIT: everything below only steers the compiler to emit the three copies in the ROM's order; the class and the
// function are not known. The link drops all but the copies: PtrCopiesStandin's functions and
// Ptr_swap (nothing calls them), Ptr<MenuNode>'s destructor and RefCounted's D0/D1 (earlier
// copies of the same names).

// The string swap's user. Before the class in the file: functions come in the reverse of their order here, and the
// copy right before its user, after the class's copies.
// Was func_020958a4_swap: Ptr<Menu>::~Ptr() neighborhood stand-in — swaps two std::strings (a.swap(b)).
void Ptr_swap(std::string& a, std::string& b) {
    a.swap(b);
}

// A class with both counted pointers: the copies of the members' destructor and constructor come right after its
// constructor (the destructor's for the cleanup), its array's after the destructor.
struct PtrCopiesStandin {
    Ptr<Menu> unk_00;
    Ptr<MenuNode> unk_04[2];
    PtrCopiesStandin();
    ~PtrCopiesStandin();
};

PtrCopiesStandin::PtrCopiesStandin() {
}

PtrCopiesStandin::~PtrCopiesStandin() {
}

