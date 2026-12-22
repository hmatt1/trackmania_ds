// 0x020d1bdc..0x020d1ff8 (.text), 0x020e5180..0x020e52cc (.data): one translation unit, Thumb.
//
// What the ROM has of this object is std::vector<FrontEndMenuItem>::push_back and the 12 copies it needs (13 functions;
// overlay 3 calls push_back from 67 places), the allocator's "Memory allocation failure" and the object's string
// pool. The pool's strings ("screens/%s/TrackPieceLayout" ... "FrontEnd/Screen/BlankTopBG_1Bit", then MSL's
// basic_string and tree messages) are used by no code in the ROM: the object's own functions were dropped by the
// link, and only their strings and these copies show that they existed. It is an object of its own: the object
// before it (src/io/saved_tracks.cpp) has no strings and no vector, and the next one's vtables come after this pool
// (an object's pool follows its vtables).
//
// REVISIT: everything but the element type and the vector is a stand-in. FrontEndMenuItem_push_back_standin is not the original
// code (nothing calls it and the link drops it): it names the pool's strings in the ROM's order and calls push_back
// twice (one call would be inlined). The original functions used std::string and a std::map or std::set
// ("basic_string: out_of_range", "tree::insert length error") and are not recoverable from the ROM.
#include <nitro/types.h>

#include <vector>

#include "menus/front_end_menu_item.h"

// The vector's element: src/menus/front_end_menu_item.h.

// ---- the stand-in (REVISIT, see the top) ----

// Not defined anywhere: the stand-in is dropped by the link before the name is needed.
// Was func_020d1bdc_use: extern "C" declaration used to place std::__vec_deleter<FrontEndMenuItem>::push_back's string-pool strings.
extern "C" void push_back_use(const char* s);

// REVISIT: "basic_string::reserve length_error" is the pool's last string, after "vector length error", so the
// function that names it has to be compiled after std::__vector_common<true>::throw_length_error, late in the
// template phase. An out-of-class template member reached only from an element's destructor is: a second vector's
// helper destructor is the first to need it. Types of this file's own, so that no copy of theirs can be taken for
// another object's.

template <class T>
struct BasicStringReserve {
    static void reserve();
};

template <class T>
void BasicStringReserve<T>::reserve() {
    push_back_use("basic_string::reserve length_error");
}

struct StandinElement {
    u32 unk_00;
    ~StandinElement() { BasicStringReserve<char>::reserve(); }
};

// Was func_020d1bdc_standin: std::__vec_deleter<FrontEndMenuItem>::push_back stand-in — names the pool's
// strings in the ROM's order and calls push_back twice.
void FrontEndMenuItem_push_back_standin(std::vector<FrontEndMenuItem>* v, const FrontEndMenuItem* item, std::vector<StandinElement>* w,
                           const StandinElement* o) {
    push_back_use("screens/%s/TrackPieceLayout");
    push_back_use("TopFolder");
    push_back_use("Tracks/%s/%s");
    push_back_use("Tracks/%s/%s_Low");
    push_back_use("FrontEnd/Screen/GenericSixButtonBottomBG_1Bit");
    push_back_use("Tracks/%s/textureBatch");
    push_back_use("FrontEnd/Screen/BlankTopBG_1Bit");
    push_back_use("basic_string: out_of_range");
    push_back_use("basic_string: length_error");
    push_back_use("tree::insert length error");
    v->push_back(*item);
    v->push_back(*item);
    w->push_back(*o);
    w->push_back(*o);
}

