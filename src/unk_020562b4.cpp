// 0x020562b4..0x020567e0 (.text), 0x020ddfdc..0x020de1e8 (.data): one translation unit, Thumb.
//
// Unk_020de088, the objects of the startup unit's table Unk_020f3614 (tag Unk_020f3608): a script loaded by name
// from "scripts/<name>.lua", "scripts/<name>.luac", "scenes/<name>.dcs" or "scenes/<name>.dcsc", the first that
// exists (unk_14 the file, NUL-terminated unless it is a compiled Lua chunk, unk_18 its size), and its loader
// Unk_020f3614::create. Its base is src/unk_02054d08.cpp's Unk_020ddadc_T for this tag. The object's functions come in the reverse of their
// order here, then the copies (the bases' functions) and the thunks.
// Names are placeholders: an address, a vtable slot or an offset, nothing about what a thing is for.
#include <nitro.h>
#include <string.h>

#include "unk_02046e5c.h"
#include "unk_020f5720.h"

#include <stdio.h>

#define LUA_SIGNATURE "Lua"  // lua.h

// The file system's files (src/unk_0203df5c.cpp).
struct Unk_020dd150 {
    virtual ~Unk_020dd150() {}
    virtual BOOL vf2() = 0;
    virtual s32 vf3(void* buf, s32 size) = 0;
    virtual void vf4() = 0;
    virtual void vf5() = 0;
    virtual s32 vf6() = 0;
};

struct Unk_020de088 : Unk_020ddadc_T<Unk_020f3608> {
    char* unk_14;
    s32 unk_18;

    Unk_020de088() : unk_14(0), unk_18(0) {}
    virtual ~Unk_020de088();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual BOOL vf7(const char* name);
    virtual void vf10();
};

// The tables' objects' destructor (declared in src/unk_02046e5c.h).
template <class Tag>
inline Unk_0204ce98_T<Tag>::~Unk_0204ce98_T() {}

template <class Tag>
void Unk_020ddadc_T<Tag>::vf0() {}

template <class Tag>
BOOL Unk_020ddadc_T<Tag>::vf1() { return TRUE; }

template <class Tag>
BOOL Unk_020ddadc_T<Tag>::vf6() { return unk_10; }

Unk_0203fb84_T<Unk_0204ce98_T<Unk_020f3608> > Unk_020f3614::create(const Unk_020069b8_T<Unk_020f3608>& k, BOOL) {
    Unk_0203fb84_T<Unk_020de088> p = new Unk_020de088();
    BOOL ok = p->vf7(const_cast<Unk_020069b8_T<Unk_020f3608>&>(k).func_020444e4());
    p->unk_10 = 0;
    if (ok) {
        Unk_020de088* o = p.ptr;
        o->unk_08 = 1;
        o->vf4();
    }
    return p.ptr;
}

BOOL Unk_020de088::vf7(const char* name) {
    char path[256];
    int n = snprintf(path, sizeof(path), "scripts/%s.lua", name);
    if (!data_020f5720->vf1(path)) {
        path[n] = 'c';
        path[n + 1] = 0;
        if (!data_020f5720->vf1(path)) {
            n = snprintf(path, sizeof(path), "scenes/%s.dcs", name);
            if (!data_020f5720->vf1(path)) {
                path[n] = 'c';
                path[n + 1] = 0;
                if (!data_020f5720->vf1(path)) {
                    return FALSE;
                }
            }
        }
    }
    Unk_020dd150* f = data_020f5720->vf0(path, 1);
    if (f != 0) {
        if (f->vf2()) {
            unk_18 = f->vf6();
            unk_14 = new char[unk_18 + 1];
            if (unk_14 != 0) {
                s32 size = unk_18;
                if (size == f->vf3(unk_14, size)) {
                    if (!(unk_14[0] == LUA_SIGNATURE[0] && unk_14[1] == LUA_SIGNATURE[1] &&
                          unk_14[2] == LUA_SIGNATURE[2] && unk_14[3] == LUA_SIGNATURE[3])) {
                        unk_14[size] = 0;
                        unk_18++;
                    }
                    delete f;
                    return TRUE;
                }
            }
        }
        delete f;
    }
    unk_18 = 0;
    return FALSE;
}

Unk_020de088::~Unk_020de088() { delete[] unk_14; }

void Unk_020de088::vf10() {}
void Unk_020de088::vf4() {}
void Unk_020de088::vf3() {}
void Unk_020de088::vf2() {}
