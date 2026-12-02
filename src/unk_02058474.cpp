// 0x02058474..0x0205ae14 (.text), 0x020de268..0x020de4f0 (.data): one translation unit, Thumb with ARM parts.
//
// Unk_020598f8, the objects of the table Unk_020f56cc (tag Unk_020f35f0): "graphics/<name>.pvs" read as XML (the
// reader data_020f572c, made for the file and deleted after it). <pvs> holds <sets count=n> of <Set name=model>
// (unk_20: the model names, prefixed with the file's directory), <viewVolume> (a matrix from Translate/Up/Dir/
// Lateral, six planes from it, and the models visible and streamed from inside: VisibleSet, Streaming) and
// <TextureBatch name=model> (unk_5C, unk_6C). func_02058484 (ARM, called from the ITCM model drawing) sets unk_2C,
// the models visible from the camera. The object's functions come in the reverse of their order here, then the
// copies.
// Names are placeholders: an address, a vtable slot or an offset, nothing about what a thing is for.
#include <nitro.h>
#include <stdlib.h>
#include <string>
#include <vector>

#include "unk_02046e5c.h"
#include "unk_0203df5c.h"
#include "unk_020dd150.h"
#include "unk_020de370.h"
#include "unk_020f5720.h"

extern "C" Unk_0205ca80* data_020f572c;
extern "C" Unk_020dd464* data_027e04a0;

// The tables' objects' destructor (declared in src/unk_02046e5c.h) and the base's slots, as in src/unk_02055e14.cpp
// (vf0 is src/unk_02054d08.cpp's explicit specialization for this tag).
template <class Tag>
inline Unk_0204ce98_T<Tag>::~Unk_0204ce98_T() {}


template <class Tag>
BOOL Unk_020ddadc_T<Tag>::vf1() { return TRUE; }

template <class Tag>
BOOL Unk_020ddadc_T<Tag>::vf6() { return unk_10; }

// Stand-in (nothing calls it; the link drops it): the object's string pool has "vector::at index out of range"
// between std::string's copies' strings and the bit vector's, which only a copy (a template function's instance) that
// uses vector::at gives.
// REVISIT: stand-in. What in the original used vector::at is not known (a function the link removed, or a header
// template of the tables' ids?).
template <class T>
void func_02058474_at(std::vector<T>& v) {
    v.at(0);
}
void func_02058474_standin(std::vector<Unk_020069b8_T<Unk_020f35f0> >& v) { func_02058474_at(v); }

Unk_020598f8::Unk_020598f8() : unk_68(0), unk_6C(0) {}

Unk_020598f8::~Unk_020598f8() {}

Unk_0203fb84_T<Unk_0204ce98_T<Unk_020f35f0> > Unk_020f56cc::create(const Unk_020069b8_T<Unk_020f35f0>& k, BOOL) {
    Unk_0203fb84_T<Unk_020598f8> p = new Unk_020598f8();
    BOOL ok = p->vf7(const_cast<Unk_020069b8_T<Unk_020f35f0>&>(k).func_020444e4());
    p->unk_10 = 0;
    if (ok) {
        Unk_020598f8* o = p.ptr;
        o->unk_08 = 1;
        o->vf4();
    }
    return p.ptr;
}

// The volume's six faces: each through three corners, Translate plus or minus Dir, Up and Lateral, one of them halved.
// REVISIT: the rows read through a cast in a macro: an inline accessor (or references to the rows) gives other code
// (the rows' addresses kept in registers, other stack slots). What the original read the rows with is not known.
#define ROW(i) (*(const VecFx32*)m->m[i])
void Unk_020598f8::func_02059520(const MtxFx43* m, Unk_020598f8_Set* s) {
    Unk_020598f8_Vec hu(ROW(1).x >> 1, ROW(1).y >> 1, ROW(1).z >> 1);
    Unk_020598f8_Vec hd(ROW(2).x >> 1, ROW(2).y >> 1, ROW(2).z >> 1);
    Unk_020598f8_Vec hl(ROW(0).x >> 1, ROW(0).y >> 1, ROW(0).z >> 1);
    Unk_020598f8_Vec a;
    Unk_020598f8_Vec b;
    Unk_020598f8_Vec c;

    a = ROW(3) + ROW(2) + hu + ROW(0);
    b = ROW(3) - ROW(2) + hu + ROW(0);
    c = ROW(3) - ROW(2) + hu - ROW(0);
    func_0206fe2c(&s->unk_18[0], &b, &a, &c);

    a = ROW(3) + ROW(2) - hu + ROW(0);
    b = ROW(3) - ROW(2) - hu + ROW(0);
    c = ROW(3) - ROW(2) - hu - ROW(0);
    func_0206fe2c(&s->unk_18[1], &b, &a, &c);

    a = ROW(3) - hd + ROW(1) + ROW(0);
    b = ROW(3) - hd - ROW(1) + ROW(0);
    c = ROW(3) - hd - ROW(1) - ROW(0);
    func_0206fe2c(&s->unk_18[2], &b, &a, &c);

    a = ROW(3) + hd + ROW(1) + ROW(0);
    b = ROW(3) + hd - ROW(1) + ROW(0);
    c = ROW(3) + hd - ROW(1) - ROW(0);
    func_0206fe2c(&s->unk_18[3], &b, &a, &c);

    a = ROW(3) + ROW(2) + ROW(1) + hl;
    b = ROW(3) + ROW(2) - ROW(1) + hl;
    c = ROW(3) - ROW(2) - ROW(1) + hl;
    func_0206fe2c(&s->unk_18[4], &b, &a, &c);

    a = ROW(3) + ROW(2) + ROW(1) - hl;
    b = ROW(3) + ROW(2) - ROW(1) - hl;
    c = ROW(3) - ROW(2) - ROW(1) - hl;
    func_0206fe2c(&s->unk_18[5], &b, &a, &c);
}
#undef ROW

void Unk_020598f8::func_020593fc(VecFx32* v, const std::vector<Unk_020de370_Attr>& attrs) {
    for (u32 i = 0; i < attrs.size(); i++) {
        if (attrs[i].unk_00 == Unk_020069b8_T<Unk_020f35f4>("x")) {
            // REVISIT: the pair through a pointer only so that the string's fields are read off it (+5, +12) as
            // in the ROM; with attrs[i].unk_04.c_str() the string's address is kept in a register.
            const Unk_020de370_Attr* a = &attrs[i];
            v->x = (fx32)((f32)atof(a->unk_04.c_str()) * 4096.0f);
        }
        if (attrs[i].unk_00 == Unk_020069b8_T<Unk_020f35f4>("y")) {
            const Unk_020de370_Attr* a = &attrs[i];
            v->y = (fx32)((f32)atof(a->unk_04.c_str()) * 4096.0f);
        }
        if (attrs[i].unk_00 == Unk_020069b8_T<Unk_020f35f4>("z")) {
            const Unk_020de370_Attr* a = &attrs[i];
            v->z = (fx32)((f32)atof(a->unk_04.c_str()) * 4096.0f);
        }
    }
}

BOOL Unk_020598f8::vf7(const char* name) {
    std::string path(name);
    std::string dir;
    dir = path;
    path.insert(0, "graphics/");
    path.append(".pvs");
    std::string::size_type pos = dir.rfind('\\');
    if (pos != std::string::npos) {
        dir.erase(pos + 1);
    }
    Unk_020dd150* f = data_020f5720->vf0(path.c_str(), 1);
    if (f->vf2()) {
        s32 size = f->vf6();
        if (size != 0) {
            char* buf = new char[size + 1];
            if (buf != 0 && f->vf3(buf, size)) {
                f->vf5();
                delete f;
                buf[size] = 0;
                if (data_020f572c == 0) {
                    data_020f572c = new Unk_0205ca80;
                }
                Unk_020de370* root = data_020f572c->func_0205ca20(buf, size);
                delete[] buf;
                if (root == 0) {
                    return FALSE;
                }
                if (root->unk_14 != Unk_020069b8_T<Unk_020f35f4>("pvs")) {
                    delete root;
                    return FALSE;
                }
                std::vector<Unk_020069b8_T<Unk_020f35f0> > names;
                std::string str;
                for (Unk_020de370* e = (Unk_020de370*)root->unk_04; e != 0; e = (Unk_020de370*)e->unk_08) {
                    if (e->unk_14 == Unk_020069b8_T<Unk_020f35f4>("sets")) {
                        const char* count = e->func_0205be40(Unk_020069b8_T<Unk_020f35f4>("count"));
                        if (count != 0) {
                            names.reserve(atoi(count));
                        }
                        for (Unk_020de370* c = (Unk_020de370*)e->unk_04; c != 0; c = (Unk_020de370*)c->unk_08) {
                            if (c->unk_14 == Unk_020069b8_T<Unk_020f35f4>("Set")) {
                                std::string s(c->func_0205be40(Unk_020069b8_T<Unk_020f35f4>("name")));
                                names.push_back(Unk_020069b8_T<Unk_020f35f0>(s.c_str()));
                                s.insert(0, dir);
                                unk_20.push_back(Unk_020069b8_T<Unk_020f35f0>(s.c_str()));
                            }
                        }
                    } else if (e->unk_14 == Unk_020069b8_T<Unk_020f35f4>("viewVolume")) {
                        Unk_020598f8_Set set;
                        VecFx32 scale;
                        // REVISIT: through a pointer only so that the compiler takes the matrix's address again at
                        // each use, as the ROM does; with the identity in the matrix's constructor it reuses the
                        // planes' end pointer.
                        MtxFx43* mtx = &set.unk_78.unk_00;
                        MTX_Identity43(mtx);
                        set.unk_0C.reserve(unk_20.size());
                        set.unk_00.reserve(unk_20.size());
                        for (u32 i = 0; i < unk_20.size(); i++) {
                            set.unk_0C.push_back(false);
                            set.unk_00.push_back(false);
                        }
                        for (Unk_020de370* c = (Unk_020de370*)e->unk_04; c != 0; c = (Unk_020de370*)c->unk_08) {
                            if (c->unk_14 == Unk_020069b8_T<Unk_020f35f4>("Translate")) {
                                func_020593fc((VecFx32*)mtx->m[3], c->unk_18);
                            } else if (c->unk_14 == Unk_020069b8_T<Unk_020f35f4>("Scale")) {
                                func_020593fc(&scale, c->unk_18);
                            } else if (c->unk_14 == Unk_020069b8_T<Unk_020f35f4>("Up")) {
                                func_020593fc((VecFx32*)mtx->m[1], c->unk_18);
                            } else if (c->unk_14 == Unk_020069b8_T<Unk_020f35f4>("Dir")) {
                                func_020593fc((VecFx32*)mtx->m[2], c->unk_18);
                            } else if (c->unk_14 == Unk_020069b8_T<Unk_020f35f4>("Lateral")) {
                                func_020593fc((VecFx32*)mtx->m[0], c->unk_18);
                            } else if (c->unk_14 == Unk_020069b8_T<Unk_020f35f4>("VisibleSet")) {
                                Unk_020069b8_T<Unk_020f35f0> n(c->func_0205be40(Unk_020069b8_T<Unk_020f35f4>("name")));
                                bool found = false;
                                u32 cnt = names.size();
                                for (u32 i = 0; i < cnt && !found; i++) {
                                    if (n == names[i]) {
                                        found = true;
                                        set.unk_00[i] = true;
                                    }
                                }
                            } else if (c->unk_14 == Unk_020069b8_T<Unk_020f35f4>("Streaming")) {
                                Unk_020069b8_T<Unk_020f35f0> n(c->func_0205be40(Unk_020069b8_T<Unk_020f35f4>("name")));
                                bool found = false;
                                u32 cnt = names.size();
                                for (u32 i = 0; i < cnt && !found; i++) {
                                    if (n == names[i]) {
                                        found = true;
                                        set.unk_0C[i] = true;
                                    }
                                }
                            }
                        }
                        func_02059520(mtx, &set);
                        unk_14.push_back(set);
                    } else if (e->unk_14 == Unk_020069b8_T<Unk_020f35f4>("TextureBatch")) {
                        unk_5C = e->func_0205be40(Unk_020069b8_T<Unk_020f35f4>("name"));
                        unk_5C.insert(0, dir);
                        unk_6C = 1;
                    }
                }
                delete root;
                delete data_020f572c;
                data_020f572c = 0;
                unk_38.resize(unk_20.size());
                unk_2C.resize(unk_20.size(), false);
                unk_44.resize(unk_20.size(), false);
                unk_50.resize(unk_20.size(), false);
                for (u32 i = 0; i < unk_20.size(); i++) {
                    unk_50[i] = unk_38[i] = unk_2C[i] = unk_44[i] = false;
                }
                return TRUE;
            }
        }
    }
    delete f;
    return FALSE;
}

#include <nitro/code32.h>

void Unk_020598f8::func_02058484() {
    u32 n = unk_20.size();
    for (u32 i = 0; i < n; i++) {
        unk_38[i] = unk_2C[i];
        unk_2C[i] = unk_44[i] = false;
    }
    bool none = true;
    u32 cnt = unk_14.size();
    const VecFx32& c = *(const VecFx32*)((Unk_020538ec*)data_027e04a0->unk_008)->unk_28.m[3];
    fx32 x = c.x;
    fx32 y = c.y;
    fx32 z = c.z;
    for (u32 i = 0; i < cnt; i++) {
        // REVISIT: the sign tested with & 0x80000000 only because the ROM does (ands); < 0 gives a bpl.
        if ((unk_14[i].unk_18[2].func_02058484_a(x, y, z) & 0x80000000) && !(unk_14[i].unk_18[3].func_02058484_a(x, y, z) & 0x80000000) &&
            (unk_14[i].unk_18[4].func_02058484_a(x, y, z) & 0x80000000) && !(unk_14[i].unk_18[5].func_02058484_a(x, y, z) & 0x80000000)) {
            none = false;
            u32 m = unk_14[i].unk_00.size();
            for (u32 j = 0; j < m; j++) {
                if (unk_14[i].unk_00[j]) {
                    unk_2C[j] = true;
                }
            }
        }
    }
    if (none) {
        for (u32 i = 0; i < n; i++) {
            unk_2C[i] = unk_38[i];
        }
    }
}

#include <nitro/codereset.h>

void Unk_020598f8::vf10() {}
void Unk_020598f8::vf4() {}
void Unk_020598f8::vf3() {}
void Unk_020598f8::vf2() {}
