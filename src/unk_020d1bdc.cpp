// 0x020d1bdc..0x020d1ff8 (.text), 0x020e5180..0x020e52cc (.data): one translation unit, Thumb.
//
// What the ROM has of this object is std::vector<Unk_020d1c4c>::push_back and the 12 copies it needs (13 functions;
// overlay 3 calls push_back from 67 places), the allocator's "Memory allocation failure" and the object's string
// pool. The pool's strings ("screens/%s/TrackPieceLayout" ... "FrontEnd/Screen/BlankTopBG_1Bit", then MSL's
// basic_string and tree messages) are used by no code in the ROM: the object's own functions were dropped by the
// link, and only their strings and these copies show that they existed. It is an object of its own: the object
// before it (src/unk_020d0da0.cpp) has no strings and no vector, and the next one's vtables come after this pool
// (an object's pool follows its vtables).
//
// REVISIT: everything but the element type and the vector is a stand-in. func_020d1bdc_standin is not the original
// code (nothing calls it and the link drops it): it names the pool's strings in the ROM's order and calls push_back
// twice (one call would be inlined). The original functions used std::string and a std::map or std::set
// ("basic_string: out_of_range", "tree::insert length error") and are not recoverable from the ROM.
#include <nitro/types.h>

#include <vector>

// The vector's element, 0x3c bytes. Probably the screens' item (Unk_ov003_0211fbb0_Item in
// src/unk_ov003_0211fbb0.h, also 0x3c bytes; not checked: overlay 3's callers were not read).
// REVISIT: the copy is member by member (three words, a byte, three words, a byte, ten bytes in a loop, five
// words), so the class has a copy constructor of its own or a member that has one; which is not known. The wrapper
// on the first word is a stand-in for it. The members' types are from the copy's widths only.
struct Unk_020d1c4c_W {
    u32 v;
    Unk_020d1c4c_W() {}
    Unk_020d1c4c_W(const Unk_020d1c4c_W& o) : v(o.v) {}
};

struct Unk_020d1c4c {
    Unk_020d1c4c_W unk_00;
    u32 unk_04;
    u32 unk_08;
    u8 unk_0C;
    u32 unk_10;
    u32 unk_14;
    u32 unk_18;
    u8 unk_1C;
    u8 unk_1D[10];
    u32 unk_28;
    u32 unk_2C;
    u32 unk_30;
    u32 unk_34;
    u32 unk_38;
};

// ---- the stand-in (REVISIT, see the top) ----

// Not defined anywhere: the stand-in is dropped by the link before the name is needed.
extern "C" void func_020d1bdc_use(const char* s);

// REVISIT: "basic_string::reserve length_error" is the pool's last string, after "vector length error", so the
// function that names it has to be compiled after std::__vector_common<true>::throw_length_error, late in the
// template phase. An out-of-class template member reached only from an element's destructor is: a second vector's
// helper destructor is the first to need it. Types of this file's own, so that no copy of theirs can be taken for
// another object's.

template <class T>
struct Unk_020d1bdc_S {
    static void reserve();
};

template <class T>
void Unk_020d1bdc_S<T>::reserve() {
    func_020d1bdc_use("basic_string::reserve length_error");
}

struct Unk_020d1bdc_O {
    u32 unk_00;
    ~Unk_020d1bdc_O() { Unk_020d1bdc_S<char>::reserve(); }
};

void func_020d1bdc_standin(std::vector<Unk_020d1c4c>* v, const Unk_020d1c4c* item, std::vector<Unk_020d1bdc_O>* w,
                           const Unk_020d1bdc_O* o) {
    func_020d1bdc_use("screens/%s/TrackPieceLayout");
    func_020d1bdc_use("TopFolder");
    func_020d1bdc_use("Tracks/%s/%s");
    func_020d1bdc_use("Tracks/%s/%s_Low");
    func_020d1bdc_use("FrontEnd/Screen/GenericSixButtonBottomBG_1Bit");
    func_020d1bdc_use("Tracks/%s/textureBatch");
    func_020d1bdc_use("FrontEnd/Screen/BlankTopBG_1Bit");
    func_020d1bdc_use("basic_string: out_of_range");
    func_020d1bdc_use("basic_string: length_error");
    func_020d1bdc_use("tree::insert length error");
    v->push_back(*item);
    v->push_back(*item);
    w->push_back(*o);
    w->push_back(*o);
}
