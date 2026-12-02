// 0x0207139c..0x0207185c (.text), 0x020e005c..0x020e0194 (.data): one translation unit, Thumb.
//
// Unk_0207179c (src/unk_0207179c.h), the objects of the table Unk_020f56d8 (tag Unk_020f3600): a screen loaded by
// name (the file's "SCRN" block, or its "ESCR" block when the screen has more than 0x400 tiles), and its loader
// Unk_020f56d8::create. The graphics manager makes an empty one (func_020714c8). Its base is src/unk_02054d08.cpp's
// Unk_020ddadc_T for this tag, whose copies src/unk_02070d3c.cpp has. The object's functions come in the reverse of
// their order here, then the thunks.
// Names are placeholders: an address, a vtable slot or an offset, nothing about what a thing is for.
// The header's func_02044db4 makes two -1 temporaries this object does not have (see src/unk_020069b8.h).
// REVISIT: as in src/unk_02070d3c.cpp, what kept them out of this object is not known.
#define UNK_020069B8_NO_FUNC_02044DB4
#include <nitro.h>
#include <string.h>

#include "unk_02046e5c.h"
#include "unk_020dd150.h"
#include "unk_020f5720.h"
#include "unk_020ffbe0.h"

extern "C" const char* func_0208a684(Unk_020ffbe0* p);

// A NitroSystem file's header and blocks, the parts used.
struct Unk_0207139c_File {
    u32 unk_00;
    u16 unk_04;
    u16 unk_06;
    u32 unk_08;
    u16 unk_0C;  // the header's size: where the blocks start
    u16 unk_0E;  // the number of blocks
};

struct Unk_0207139c_Blk {
    u32 unk_00;  // its kind (the bytes "SCRN", "ESCR")
    u32 unk_04;  // its size
    s32 unk_08;  // the screen's width in tiles
    s32 unk_0C;  // and height
    u32 unk_10[2];
    u8 unk_18[1];  // the entries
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

Unk_0207179c::Unk_0207179c() : unk_11(0), unk_14(0) {
    MI_CpuClear32(&unk_18, sizeof(unk_18));
}

Unk_0207179c::~Unk_0207179c() {
    vf10();
}

BOOL Unk_0207179c::vf7(const char* name) {
    char path[304];
    // REVISIT: through pointers only so that strcpy stays a call (with the literal it is expanded inline), as in
    // src/unk_02070d3c.cpp; the original may have had the directories elsewhere.
    const char* const dir = "graphics/2dmaps/";
    strcpy(path, dir);
    strcat(path, func_0208a684(data_020ffbe0));
    strcat(path, "/");
    strcat(path, name);
    strcat(path, ".nsc");
    if (!data_020f5720->vf1(path)) {
        const char* const common = "graphics/2dmaps/common/";
        strcpy(path, common);
        strcat(path, name);
        strcat(path, ".nsc");
    }
    Unk_020dd150* f = data_020f5720->vf0(path, 1);
    if (f->vf2()) {
        s32 size = f->vf6();
        unk_14 = new u8[size];
        f->vf3(unk_14, size);
        delete f;
        Unk_0207139c_File* file = (Unk_0207139c_File*)unk_14;
        Unk_0207139c_Blk* b;
        u16 i = 0;
        BOOL scrn = FALSE;
        BOOL escr = FALSE;
        b = (Unk_0207139c_Blk*)((u8*)file + file->unk_0C);
        for (; i < file->unk_0E; i++) {
            if (b->unk_00 == 0x4e524353) {
                scrn = TRUE;
                break;
            }
            b = (Unk_0207139c_Blk*)((u8*)b + b->unk_04);
        }
        if (scrn) {
            s32 w = b->unk_08;
            s32 h = b->unk_0C;
            unk_18.unk_00 = w * h * 2;
            unk_18.unk_04 = w << 3;
            unk_18.unk_08 = h << 3;
            unk_18.unk_0C = 0;
            unk_18.unk_10 = 0;
            unk_18.unk_14 = 0;
            unk_18.unk_18 = 0x3ff;
            unk_18.unk_1C = b->unk_18;
        }
        if ((u32)(unk_18.unk_04 * unk_18.unk_08) >> 6 > 0x400) {
            i = 0;
            b = (Unk_0207139c_Blk*)((u8*)file + file->unk_0C);
            for (; i < file->unk_0E; i++) {
                if (b->unk_00 == 0x52435345) {
                    escr = TRUE;
                    break;
                }
                b = (Unk_0207139c_Blk*)((u8*)b + b->unk_04);
            }
            if (escr) {
                s32 w = b->unk_08;
                s32 h = b->unk_0C;
                unk_18.unk_00 = w * h * 4;
                unk_18.unk_04 = w << 3;
                unk_18.unk_08 = h << 3;
                unk_18.unk_0C = 1;
                unk_18.unk_10 = 0;
                unk_18.unk_14 = 0;
                unk_18.unk_18 = 0x3ff;
                unk_18.unk_1C = b->unk_18;
            }
        }
        if (!scrn && !escr) {
            return FALSE;
        }
    } else {
        delete f;
        return FALSE;
    }
    unk_11 = 1;
    return TRUE;
}

BOOL Unk_0207179c::func_020714c8(int w, int h) {
    u32 size = w * h * 2;
    unk_14 = new u8[size];
    if (unk_14 != 0) {
        MI_CpuClearFast(unk_14, size);
        unk_18.unk_00 = size;
        unk_18.unk_04 = w << 3;
        unk_18.unk_08 = h << 3;
        unk_18.unk_0C = 0;
        unk_18.unk_10 = 0;
        unk_18.unk_14 = 0;
        unk_18.unk_18 = 0x3ff;
        unk_18.unk_1C = unk_14;
        unk_11 = 1;
        return TRUE;
    }
    return FALSE;
}

Unk_0203fb84_T<Unk_0204ce98_T<Unk_020f3600> > Unk_020f56d8::create(const Unk_020069b8_T<Unk_020f3600>& k, BOOL) {
    Unk_0203fb84_T<Unk_0207179c> p = new Unk_0207179c();
    BOOL ok = p->vf7(const_cast<Unk_020069b8_T<Unk_020f3600>&>(k).func_020444e4());
    p->unk_10 = 0;
    if (ok) {
        Unk_0207179c* o = p.ptr;
        o->unk_08 = 1;
        o->vf4();
    }
    return p.ptr;
}

void Unk_0207179c::vf10() {
    if (unk_14 != 0) {
        delete[] unk_14;
        unk_14 = 0;
        MI_CpuClear32(&unk_18, sizeof(unk_18));
    }
}

void Unk_0207179c::vf4() {}
void Unk_0207179c::vf3() {}
void Unk_0207179c::vf2() {}
