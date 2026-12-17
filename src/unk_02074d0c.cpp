// 0x02074d0c..0x02075508 (.text), 0x020e03b8..0x020e04bc (.data), 0x020fbf90 (.bss, data_020fbf90): one
// translation unit, Thumb.
//
// Unk_020e03b8: objects kept by name (a std::map from names to objects it owns, deleted when replaced, removed or
// when it goes); only overlay 2 uses it. The object's functions come in the reverse of their order here, then the
// map's code.
// Names are placeholders: an address, a vtable slot or an offset, nothing about what a thing is for.
#include <nitro.h>
#include <string>
#include <map>
#include <vector>

// What it keeps (vtable 0x020e03c8): objects deleted through their virtual destructor, whose copies are this
// object's. The vtable has a third slot holding 0, which is how this compiler fills a pure virtual function's slot
// (as in 0x020debe8's); overlay 2's classes derived from it fill it.
struct Unk_020e03b8_V {
    virtual ~Unk_020e03b8_V() {}
    virtual void vf2() = 0;
};

struct Unk_020e03b8 {
    std::map<std::string, Unk_020e03b8_V*> unk_04;
    // REVISIT: guessed from the constructor alone (0 and the map's end()); nothing in this object reads them.
    u32 unk_10;
    std::map<std::string, Unk_020e03b8_V*>::iterator unk_14;

    Unk_020e03b8();
    virtual ~Unk_020e03b8();
    void func_02074d0c(const char* name);
    void func_02074d58(const char* name, Unk_020e03b8_V* v);
};

// Stand-in (nothing calls it; the link drops it and the vector code it asks for): the object's string pool starts
// with "vector::at index out of range" and has "vector length error" after the tree's strings, so the original
// used a vector here.
// REVISIT: stand-in. What in the original used the vector (a function the link removed?) is not known. Its element
// is a type of its own so that its copies (vector::at and the rest) are no other object's: a vector<u32>'s at
// would be linked here in place of src/unk_02091d48.cpp's.
struct Unk_02074d0c_Standin {
    u32 unk_00;
};

void func_02074d0c_standin() {
    std::vector<Unk_02074d0c_Standin> v;
    v.at(0);
    v.reserve(1);
}

// The one Unk_020e03b8, made on first use and deleted by overlay 2 (src/unk_ov002_0211e7ac.cpp).
Unk_020e03b8* data_020fbf90;

Unk_020e03b8::Unk_020e03b8() : unk_10(0), unk_14(unk_04.end()) {}

Unk_020e03b8::~Unk_020e03b8() {
    for (std::map<std::string, Unk_020e03b8_V*>::iterator it = unk_04.begin(); it != unk_04.end(); ++it) {
        delete it->second;
        it->second = 0;
    }
}

void Unk_020e03b8::func_02074d58(const char* name, Unk_020e03b8_V* v) {
    func_02074d0c(name);
    unk_04[name] = v;
}

void Unk_020e03b8::func_02074d0c(const char* name) {
    std::map<std::string, Unk_020e03b8_V*>::iterator it = unk_04.find(name);
    if (it != unk_04.end()) {
        delete it->second;
        it->second = 0;
    }
}
