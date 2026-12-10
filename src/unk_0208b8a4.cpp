// 0x0208b8a4..0x0208e9e0 (.text), 0x020e1174..0x020e11c4 (.data), 0x020ffbe4..0x020ffbe8 (.bss; the rest of the
// object's .bss, 0x020ffbe8..0x020ffc08, and its initialiser __sinit_020d3fd4 are left to the ROM, see the REVISIT
// below): one translation unit, Thumb. The text tree node (Unk_0208e034), with the copies of its vectors
// and its string pool (0x020e11b0). The font and the layout before it are src/unk_0208a960.cpp.
#include "unk_0208a960.h"

// The four directions of the pad: data_020ffbe8 down, data_020ffbf0 right, data_020ffbf8 left, data_020ffc00 up (y
// grows down the screen).
// REVISIT: this object's, with its static initialiser (0x020d3fd4..0x020d400c, `.ctor` 0x020db64c), which sets
// them to (-0xfff, 0), (0x1000, 0), (0, -0xfff), (0, 0x1000) in the order bf8, bf0, c00, be8. Defined here in that
// order (static Unk_Vec2 data_020ffbf8(-0xfff, 0); ...) they initialise as the ROM's but come out in another .bss
// order (bf8, be8, bf0, c00, where the ROM has be8, bf0, bf8, c00). Unused statics before or after them rotate the
// order (none gives the ROM's), static or global makes no difference; as in src/unk_020aca90.cpp, they are left to
// the ROM's .bss and .init for now.
extern "C" {
extern Unk_Vec2 data_020ffbe8;
extern Unk_Vec2 data_020ffbf0;
extern Unk_Vec2 data_020ffbf8;
extern Unk_Vec2 data_020ffc00;
}

extern s32 data_020ffbe4;

// Makes the character's sprite (in the next object).
extern "C" void func_02090cd4(Unk_0208b3b8* g);

// A sprite's position.
static inline void Unk_setPos(Unk_02070894* p, s32 x, s32 y) {
    p->unk_2C = x;
    p->unk_30 = y;
}

// The sprites' cells for a state: unk_11 (0), unk_12 (1), unk_13 (3), unk_14; unk_15 says which of the sprite's two
// cell fields it goes to.
#define UNK_SET_CELLS(name, field)                                                                                   \
    void Unk_0208e034::name() {                                                                                      \
        for (std::vector<Unk_0208b3b8>::iterator g = unk_88.begin(); g != unk_88.end(); g++) {                       \
            Unk_02070894* s = g->unk_0C.ptr;                                                                         \
            if (s != 0) {                                                                                            \
                if (g->unk_15 != 0) {                                                                                \
                    u8 v = g->field;                                                                                 \
                    s->unk_4E_6 = 1;                                                                                 \
                    s->unk_42 = v;                                                                                   \
                } else {                                                                                             \
                    u8 v = g->field;                                                                                 \
                    s->unk_4E_6 = 0;                                                                                 \
                    s->unk_46 = v;                                                                                   \
                }                                                                                                    \
                g->unk_0C.ptr->unk_10 = unk_4F != 0 && g->field != 0xff;                                             \
            }                                                                                                        \
        }                                                                                                            \
        for (std::vector<Unk_0208e034_Link>::iterator it = unk_7C.begin(); it != unk_7C.end(); it++) {                   \
            (*it)->name();                                                                                           \
        }                                                                                                            \
    }

// One direction of 0x0208c898: the nearest sibling on that side (NEAR: it is on that side of this node, BEST: nearer
// than the best so far), else, if the node wraps (unk_52), the farthest one on the other side (WRAP).
#define UNK_NAV(f, init, NEAR, BEST, WRAP)                                                                             \
    {                                                                                                                  \
        fx32 v = init;                                                                                                 \
        std::vector<Unk_0208e034_Link>::iterator it;                                                                   \
        for (it = sib.begin(); it != sib.end(); it++) {                                                                \
            Unk_0208e034* c = it->ptr;                                                                                 \
            if (c != this && c->isSelectable() && c->f NEAR f && c->f BEST v) {                                        \
                best = c;                                                                                              \
                v = c->f;                                                                                              \
            }                                                                                                          \
        }                                                                                                              \
        if (best == this && unk_52 != 0) {                                                                             \
            v = f;                                                                                                     \
            for (it = sib.begin(); it != sib.end(); it++) {                                                            \
                Unk_0208e034* c = it->ptr;                                                                             \
                if (c != this && c->isSelectable() && c->f WRAP v) {                                                   \
                    best = c;                                                                                          \
                    v = c->f;                                                                                          \
                }                                                                                                      \
            }                                                                                                          \
        }                                                                                                              \
        if (f == best->f) {                                                                                            \
            best = this;                                                                                               \
        }                                                                                                              \
    }

fx32 func_0208e1f4(Unk_Vec2 a, Unk_Vec2 b, const Unk_Vec2& dir);

// One direction of 0x0208ce90: the sibling on that side nearest by func_0208e1f4, else, if the node wraps, the one
// nearest to (WX, WY) by WDIR.
#define UNK_NAV2(f, NEAR, dir, WX, WY, wdir)                                                                           \
    {                                                                                                                  \
        fx32 bd = 0x7fffffff;                                                                                          \
        std::vector<Unk_0208e034_Link>::iterator it;                                                                   \
        for (it = sib.begin(); it != sib.end(); it++) {                                                                \
            Unk_0208e034* c = it->ptr;                                                                                 \
            if (c != this && c->isSelectable() && c->f NEAR f) {                                                       \
                fx32 d = func_0208e1f4(getPos(), c->getPos(), dir);                                                    \
                if (d < bd) {                                                                                          \
                    best = c;                                                                                          \
                    bd = d;                                                                                            \
                }                                                                                                      \
            }                                                                                                          \
        }                                                                                                              \
        if (best == this && unk_52 != 0) {                                                                             \
            bd = 0x7fffffff;                                                                                           \
            for (it = sib.begin(); it != sib.end(); it++) {                                                            \
                Unk_0208e034* c = it->ptr;                                                                             \
                if (c != this && c->isSelectable()) {                                                                  \
                    fx32 d = func_0208e1f4(Unk_Vec2(WX, WY), c->getPos(), wdir);                                       \
                    if (d < bd) {                                                                                      \
                        best = c;                                                                                      \
                        bd = d;                                                                                        \
                    }                                                                                                  \
                }                                                                                                      \
            }                                                                                                          \
        }                                                                                                              \
        if (f == best->f) {                                                                                            \
            best = this;                                                                                               \
        }                                                                                                              \
    }


extern s32 data_020ffbe4;





// How far b is from a in the direction dir: the distance, weighted by the angle; 0x7fffffff when b is behind.
// REVISIT: the asserts make no code; they keep the function from being inlined into 0x0208ce90's eight calls, as the
// ROM has it (see the README's "Inlining": a function called more than once is inlined only while compact). What made it
// a call in the original is not known.
fx32 func_0208e1f4(Unk_Vec2 a, Unk_Vec2 b, const Unk_Vec2& dir) {
    SDK_ASSERT(&a.x != 0);
    SDK_ASSERT(&b.x != 0);
    SDK_ASSERT(&dir != 0);
    fx32 dy = b.y - a.y;
    fx32 dx = b.x - a.x;
    CP_SetSqrt64((u64)dx * (u64)dx + (u64)dy * (u64)dy);
    fx32 len = (fx32)CP_GetSqrtResult32();
    fx64c inv = FX_InvFx64c(len);
    fx32 nx = FX_Mul32x64cInline(dx, inv);
    fx32 ny = FX_Mul32x64cInline(dy, inv);
    fx32 dot = (fx32)(((fx64)nx * dir.x + (fx64)ny * dir.y + 0x800) >> FX32_SHIFT);
    if (dot < 0) {
        return 0x7fffffff;
    }
    if (dot > FX32_ONE) {
        dot = FX32_ONE;
    }
    return (((FX32_ONE - dot) >> 9) + 1) * (len >> FX32_SHIFT);
}
s32 data_020ffbe4;

Unk_0208e034::Unk_0208e034(fx32 x, fx32 y, u32 c, u32 d, u32 e)
    : unk_08(e), unk_0C(0), unk_10(0), unk_14(0), unk_18(3), unk_1C(0), unk_20(x, y), unk_28(0), unk_2C(0),
      unk_30(c, d), unk_38(0), unk_3C(0), unk_40(0), unk_48(0), unk_4C(-1), unk_4D(0), unk_4E(0), unk_4F(1),
      unk_50(1), unk_51(1), unk_52(1), unk_53(1), unk_54(1), unk_55(0), unk_56(1), unk_58(0), unk_5C(0), unk_60(0),
      unk_64(0), unk_68(0), unk_6C(0), unk_78(1) {
    unk_88.reserve(8);
    data_020ffbe4++;
}

Unk_0208e034::~Unk_0208e034() {
    for (std::vector<Unk_0208e034_Link>::iterator it = unk_7C.begin(); it != unk_7C.end(); it++) {
        (*it)->unk_1C = 0;
    }
    data_020ffbe4--;
}

void Unk_0208e034::func_0208dda4(Unk_Ptr<Unk_0208e034> child) {
    unk_7C.push_back(child);
    child->unk_1C = this;
    child->unk_28 = unk_28 + child->unk_20.x;
    child->unk_2C = unk_2C + child->unk_20.y;
    child->func_0208b974();
    if (unk_44 != 0) {
        child->func_0208d99c(unk_44, unk_48, unk_4E);
    }
}

void Unk_0208e034::func_0208dd30(Unk_Ptr<Unk_0208e034> child) {
    std::vector<Unk_0208e034_Link>::iterator it = std::find(unk_7C.begin(), unk_7C.end(), child);
    if (it != unk_7C.end()) {
        unk_7C.erase(it);
    }
    child->unk_1C = 0;
    child->func_0208b974();
}

// Lets go of all the children.
void Unk_0208e034::func_0208dc98() {
    for (std::vector<Unk_0208e034_Link>::iterator it = unk_7C.begin(); it != unk_7C.end(); it++) {
        if (unk_44 != 0) {
            (*it)->func_0208d81c(unk_44);
        }
        (*it)->unk_1C = 0;
    }
    unk_7C.clear();
}

void Unk_0208e034::func_0208db68(const Unk_0208b3b8& g) {
    unk_88.push_back(g);
}

// Puts the sprites of this node and the nodes below on the layer.
void Unk_0208e034::func_0208d99c(Unk_0203fb84_T<Unk_02057d90> layer, s32 a, u8 b) {
    s32 depth = unk_4C;
    for (Unk_0208e034* p = unk_1C; p != 0; p = p->unk_1C) {
        depth += p->unk_4C;
    }
    fx32 x = unk_28;
    fx32 y = unk_2C;
    for (std::vector<Unk_0208b3b8>::iterator g = unk_88.begin(); g != unk_88.end(); g++) {
        if (g->unk_0C == 0) {
            func_02090cd4(&*g);
            g->unk_0C->unk_4D = unk_4D;
        }
        Unk_0203fb84_T<Unk_02070894> s = g->unk_0C;
        s->unk_4A = depth - g->unk_10;
        Unk_setPos(s, x + g->unk_00.x, y + g->unk_00.y);
        s->unk_4C = a;
        layer->func_02057ba4(s);
        if (s->unk_46 != 0xff) {
            s->unk_10 = unk_4F;
        }
    }
    for (std::vector<Unk_0208e034_Link>::iterator it = unk_7C.begin(); it != unk_7C.end(); it++) {
        (*it)->func_0208d99c(layer, a, b);
    }
    switch (unk_0C) {
    case 0:
        break;
    case 1:
        func_0208bba0();
        break;
    case 3:
        unk_0C = 0;
        func_0208bc50();
        break;
    }
    unk_4E = b;
    unk_44 = layer;
    unk_48 = a;
    unk_10 = 0;
}

// Takes the sprites of this node and the nodes below off the layer.
void Unk_0208e034::func_0208d81c(Unk_0203fb84_T<Unk_02057d90> layer) {
    for (std::vector<Unk_0208b3b8>::iterator g = unk_88.begin(); g != unk_88.end(); g++) {
        Unk_0203fb84_T<Unk_02070894> s = g->unk_0C;
        if (s != 0) {
            layer->func_02057a10(s);
            g->unk_0C = 0;
        }
    }
    for (std::vector<Unk_0208e034_Link>::iterator it = unk_7C.begin(); it != unk_7C.end(); it++) {
        (*it)->func_0208d81c(layer);
    }
    unk_0C = 0;
    unk_4E = 0;
    unk_44 = 0;
    unk_10 = 0;
    vf5();
}

s32 Unk_0208e034::vf2() {
    if (unk_6C > 0) {
        unk_6C--;
    }
    if (unk_6C <= 0) {
        bool moved = false;
        if (unk_58 != 0) {
            unk_20.x += unk_58;
            if ((unk_58 > 0 && unk_20.x >= unk_60) || (unk_58 < 0 && unk_20.x <= unk_60)) {
                unk_20.x = unk_60;
                unk_58 = 0;
            }
            moved = true;
        }
        if (unk_5C != 0) {
            unk_20.y += unk_5C;
            if ((unk_5C > 0 && unk_20.y >= unk_64) || (unk_5C < 0 && unk_20.y <= unk_64)) {
                unk_20.y = unk_64;
                unk_5C = 0;
            }
            moved = true;
        }
        if (moved) {
            func_0208b974();
        }
    }
    s32 result = -1;
    for (std::vector<Unk_0208e034_Link>::iterator it = unk_7C.begin(); it != unk_7C.end(); it++) {
        s32 r = (*it)->vf2();
        if (r != -1) {
            result = r;
        }
    }
    if (unk_4F == 0) {
        return result;
    }
    if (unk_53 == 0) {
        return result;
    }
    bool release = false;
    if (result == -1 && unk_08 != -1) {
        Unk_020e54c0* in = data_020e54c0;
        switch (unk_10) {
        case 0: {
            if (unk_54 != 0 && in->vf12()) {
                s32 x;
                s32 y;
                in->vf10(0, &x, &y);
                x <<= 12;
                y <<= 12;
                if (x >= unk_28 && x <= unk_28 + unk_30.x && y >= unk_2C && y <= unk_2C + unk_30.y) {
                    vf4();
                    result = unk_08;
                    unk_10 = 2;
                }
            }
            u32 keys = unk_38;
            for (u32 bit = 1; keys != 0; bit <<= 1) {
                if ((keys & bit) != 0) {
                    if (in->vf4(bit)) {
                        vf4();
                        result = unk_08;
                        unk_10 = 1;
                        unk_3C = bit;
                        break;
                    }
                    keys &= ~bit;
                }
            }
            break;
        }
        case 1:
            if (!in->vf2(unk_3C)) {
                func_0208b8f0(unk_51 != 0 ? 1 : 0);
                unk_10 = 0;
            } else if (unk_55 != 0) {
                result = unk_08;
            }
            break;
        case 2: {
            if (!in->vf9()) {
                release = true;
            } else {
                s32 x;
                s32 y;
                in->vf10(0, &x, &y);
                x <<= 12;
                y <<= 12;
                if (x < unk_28 || x > unk_28 + unk_30.x || y < unk_2C || y > unk_2C + unk_30.y) {
                    release = true;
                } else {
                    result = unk_08;
                    func_0208b8f0(3);
                }
            }
            if (release) {
                func_0208b8f0(unk_51 != 0 ? 1 : 0);
                unk_10 = 0;
            }
            break;
        }
        }
    } else if (unk_0C != 0 && result != -1) {
        func_0208b8f0(0);
    }
    return result;
}


void Unk_0208e034::vf3(u32 key) {
    switch (unk_14) {
    case 0:
        func_0208ce90(key);
        break;
    case 1:
        func_0208c898(key);
        break;
    default:
        func_0208ce90(key);
        break;
    }
}

// REVISIT: 0x0208e4bc and 0x0208e8a4 are the children vector's reallocate_copy and its allocate, which nothing in
// the ROM calls: what reserve() leaves out of line. This unused function stands in for whatever called reserve() in
// the original; the link drops it (as func_020b9448_standin's in src/unk_020b8b00.cpp). Its place in the file is
// not checked yet: match.py compare does not check the order of functions.
void func_0208e4bc_standin(std::vector<Unk_0208e034_Link>* v, u32 n) {
    v->reserve(n);
}

// REVISIT: the pad navigation's nearest node (`best` in 0x0208c898 and 0x0208ce90). A counted pointer as
// Unk_0203fb84_T, but its assignment from a plain pointer decrements the old node's count through the slot read again
// as a base pointer and tests it (and deletes) through the value read before: at the eight `best = this` of the two
// functions the ROM holds the pointer in r0 for the compares and loads it again into r2 for the decrement, and
// Unk_0203fb84_T's own assignment gives the two registers the other way round. In Unk_0203fb84_T's assignment the
// same release breaks 0x0208d81c, so it is a type of its own; what the original had is not known (see
// Unk_020ba574_Ptr, src/unk_0208a960.h, for the same release in a destructor).
template <class T>
struct Unk_0208c898_T {
    T* ptr;
    Unk_0208c898_T(T* p) : ptr(p) {
        if (ptr != 0) {
            ptr->refCount++;
        }
    }
    ~Unk_0208c898_T() {
        if (ptr != 0) {
            Unk_020065f0& p = *ptr;
            p.refCount--;
            if (p.refCount == 0) {
                delete &p;
            }
        }
    }
    Unk_0208c898_T& operator=(T* p) {
        if (ptr != p) {
            if (ptr != 0) {
                Unk_release(ptr, (Unk_020065f0**)&ptr);
            }
            ptr = p;
            if (ptr != 0) {
                ptr->refCount++;
            }
        }
        return *this;
    }
    T* operator->() const { return ptr; }
    operator T*() const { return ptr; }
};

// REVISIT: the wrapping searches look from the far edge in the direction away from the nodes (and up's from
// (unk_24, 192)), so they find nothing; written as the ROM has them.
void Unk_0208e034::func_0208ce90(u32 key) {
    if (unk_1C == 0) {
        return;
    }
    std::vector<Unk_0208e034_Link>& sib = unk_1C->unk_7C;
    Unk_0208c898_T<Unk_0208e034> best(this);
    if (key == 0x40) {
        UNK_NAV2(unk_20.y, <, data_020ffc00, unk_20.y, 0xc0000, data_020ffbe8)
    } else if (key == 0x80) {
        UNK_NAV2(unk_20.y, >, data_020ffbe8, unk_20.x, -0xfff, data_020ffc00)
    } else if (key == 0x20) {
        UNK_NAV2(unk_20.x, <, data_020ffbf8, 0x100000, unk_20.y, data_020ffbf0)
    } else if (key == 0x10) {
        UNK_NAV2(unk_20.x, >, data_020ffbf0, -0xfff, unk_20.y, data_020ffbf8)
    }
    if (best != this) {
        Unk_0208e034* b = best;
        if (b->unk_74.id >= 0 && data_020ffc08->unk_20 != 0) {
            data_020f35d8->vf8(b->unk_74);
        }
        b->func_0208b8f0(1);
    }
}

void Unk_0208e034::func_0208c898(u32 key) {
    if (unk_1C == 0) {
        return;
    }
    std::vector<Unk_0208e034_Link>& sib = unk_1C->unk_7C;
    Unk_0208c898_T<Unk_0208e034> best(this);
    if ((unk_18 & 2) != 0 && key == 0x40) {
        UNK_NAV(unk_20.y, 0, <, >, >)
    } else if ((unk_18 & 2) != 0 && key == 0x80) {
        UNK_NAV(unk_20.y, 0x7fffffff, >, <, <)
    } else if ((unk_18 & 1) != 0 && key == 0x20) {
        UNK_NAV(unk_20.x, 0, <, >, >)
    } else if ((unk_18 & 1) != 0 && key == 0x10) {
        UNK_NAV(unk_20.x, 0x7fffffff, >, <, <)
    }
    if (best != this) {
        Unk_0208e034* b = best;
        if (b->unk_74.id >= 0 && data_020ffc08->unk_20 != 0) {
            data_020f35d8->vf8(b->unk_74);
        }
        b->func_0208b8f0(1);
    }
}


void Unk_0208e034::func_0208c7ec(fx32 x, fx32 y, int time) {
    if (time == 0) {
        func_0208c7bc(x, y);
        return;
    }
    unk_60 = x;
    unk_64 = y;
    fx32 dx = x - unk_20.x;
    double t = 0.5 + (double)(time << 12);
    unk_58 = (fx32)t == 0 ? 0 : FX_Div(dx, (fx32)t);
    fx32 dy = y - unk_20.y;
    unk_5C = (fx32)t == 0 ? 0 : FX_Div(dy, (fx32)t);
    unk_6C = unk_68;
}

// Inlined at the top of 0x0208c6d4 and in 0x0208c7ec; a call in 0x0208c6d4's inlined copy of itself and from the
// tree and a visitor, which are in another file (src/unk_0208fbfc.cpp).
void Unk_0208e034::func_0208c7bc(fx32 x, fx32 y) {
    Unk_0208e034* p = unk_1C;
    fx32 px = p != 0 ? p->unk_20.x : 0;
    fx32 py = p != 0 ? p->unk_20.y : 0;
    unk_20.x = x - px;
    unk_20.y = y - py;
    unk_58 = 0;
    unk_5C = 0;
    unk_6C = 0;
    func_0208b974();
}

void Unk_0208e034::func_0208c6d4() {
    if (isMoving() || unk_6C != 0) {
        func_0208c7bc(unk_60, unk_64);
    }
    for (std::vector<Unk_0208e034_Link>::const_iterator it = unk_7C.begin(); it != unk_7C.end(); ++it) {
        (*it)->func_0208c6d4();
    }
}

bool Unk_0208e034::func_0208c558() const {
    if (isMoving()) {
        return true;
    }
    for (std::vector<Unk_0208e034_Link>::const_iterator it = unk_7C.begin(); it != unk_7C.end(); ++it) {
        if ((*it)->func_0208c558()) {
            return true;
        }
    }
    return false;
}

void Unk_0208e034::func_0208c4d8(u8 v) {
    if (unk_4F == v) {
        return;
    }
    unk_4F = v;
    for (std::vector<Unk_0208b3b8>::iterator g = unk_88.begin(); g != unk_88.end(); g++) {
        Unk_02070894* s = g->unk_0C.ptr;
        if (s != 0 && s->unk_46 != 0xff) {
            s->unk_10 = v;
        }
    }
    for (std::vector<Unk_0208e034_Link>::iterator it = unk_7C.begin(); it != unk_7C.end(); it++) {
        (*it)->func_0208c4d8(v);
    }
}

void Unk_0208e034::func_0208c494(u8 v) {
    unk_4D = v;
    for (std::vector<Unk_0208b3b8>::iterator g = unk_88.begin(); g != unk_88.end(); g++) {
        if (g->unk_0C.ptr != 0) {
            g->unk_0C.ptr->unk_4D = v;
        }
    }
}

bool Unk_0208e034::func_0208c328(u32 id) {
    if (unk_08 == id) {
        func_0208b8f0(1);
        return true;
    }
    for (std::vector<Unk_0208e034_Link>::iterator it = unk_7C.begin(); it != unk_7C.end(); ++it) {
        if ((*it)->func_0208c328(id)) {
            return true;
        }
    }
    return false;
}

bool Unk_0208e034::func_0208c2a8(Unk_Ptr<Unk_0208e034> target) {
    if (this == target.ptr) {
        func_0208b8f0(1);
        return true;
    }
    for (std::vector<Unk_0208e034_Link>::iterator it = unk_7C.begin(); it != unk_7C.end(); it++) {
        if ((*it)->func_0208c2a8(target)) {
            return true;
        }
    }
    return false;
}

Unk_Ptr<Unk_0208e034> Unk_0208e034::func_0208c1d4() {
    if (unk_0C == 1) {
        return this;
    }
    Unk_Ptr<Unk_0208e034> found;
    for (std::vector<Unk_0208e034_Link>::iterator it = unk_7C.begin(); it != unk_7C.end(); it++) {
        found = (*it)->func_0208c1d4();
        if (found.ptr != 0) {
            break;
        }
    }
    return found;
}

Unk_Ptr<Unk_0208e034> Unk_0208e034::func_0208c0fc(u32 id) {
    if (unk_08 == id) {
        return this;
    }
    Unk_Ptr<Unk_0208e034> found;
    for (std::vector<Unk_0208e034_Link>::iterator it = unk_7C.begin(); it != unk_7C.end(); it++) {
        found = (*it)->func_0208c0fc(id);
        if (found.ptr != 0) {
            break;
        }
    }
    return found;
}

void Unk_0208e034::func_0208c008(u8 v) {
    unk_53 = v;
    for (std::vector<Unk_0208e034_Link>::const_iterator it = unk_7C.begin(); it != unk_7C.end(); ++it) {
        (*it)->func_0208c008(v);
    }
}

bool Unk_0208e034::func_0208bdb0(u32 mask, Unk_0208bdb0_V* v) {
    if ((unk_40 & mask) != 0 && !v->vf2(this)) {
        return false;
    }
    for (std::vector<Unk_0208e034_Link>::const_iterator it = unk_7C.begin(); it != unk_7C.end(); ++it) {
        if (!(*it)->func_0208bdb0(mask, v)) {
            return false;
        }
    }
    return true;
}
UNK_SET_CELLS(func_0208bd00, unk_14)
UNK_SET_CELLS(func_0208bc50, unk_11)
UNK_SET_CELLS(func_0208bba0, unk_12)

UNK_SET_CELLS(func_0208baf0, unk_13)

void Unk_0208e034::func_0208b974() {
    Unk_0208e034* p = unk_1C;
    fx32 px = p != 0 ? p->unk_28 : 0;
    fx32 py = p != 0 ? p->unk_2C : 0;
    unk_28 = px + unk_20.x;
    unk_2C = py + unk_20.y;
    for (std::vector<Unk_0208b3b8>::iterator g = unk_88.begin(); g != unk_88.end(); g++) {
        Unk_0203fb84_T<Unk_02070894> s = g->unk_0C;
        if (s == 0) {
            continue;
        }
        s32 x;
        s32 y;
        y = unk_2C + g->unk_00.y;
        x = unk_28 + g->unk_00.x;
        if (unk_4E != 0) {
            if (y >= 0xc0000 && s->unk_4C == 0) {
                s->unk_4C = 1;
                Unk_setPos(s, x, y - 0xc0000);
                delete s->unk_0C;
                s->unk_0C = 0;
            } else if (y < 0xc0000 && s->unk_4C == 1) {
                s->unk_4C = 0;
                Unk_setPos(s, x, y);
                delete s->unk_0C;
                s->unk_0C = 0;
            } else if (y >= 0xc0000) {
                Unk_setPos(s, x, y - 0xc0000);
            } else {
                Unk_setPos(s, x, y);
            }
        } else {
            Unk_setPos(s, x, y);
        }
    }
    for (std::vector<Unk_0208e034_Link>::iterator it = unk_7C.begin(); it != unk_7C.end(); it++) {
        (*it)->func_0208b974();
    }
}

void Unk_0208e034::func_0208b8f0(int s) {
    if (s == unk_0C) {
        return;
    }
    unk_0C = s;
    switch (unk_0C) {
    case 0:
        func_0208bc50();
        break;
    case 1:
        func_0208bba0();
        break;
    case 3:
        func_0208baf0();
        break;
    }
    Unk_0208e034* p = unk_1C;
    if (p == 0) {
        return;
    }
    if (s == 1 || (s == 3 && unk_51 != 0)) {
        for (std::vector<Unk_0208e034_Link>::iterator it = p->unk_7C.begin(); it != p->unk_7C.end(); it++) {
            Unk_0208e034* c = it->ptr;
            if (c != this && c->unk_0C == 1) {
                c->func_0208b8f0(0);
            }
        }
    }
}

void Unk_0208e034::vf4() {
    if (unk_70.id >= 0 && data_020ffc08->unk_20 != 0) {
        for (int i = 0; i < unk_78; i++) {
            data_020f35d8->vf8(unk_70);
        }
    }
    func_0208b8f0(3);
}


