// 0x02095904..0x02097604 (.text), 0x020e1648..0x020e1a90 (.data): one translation unit, Thumb.
//
// Unk_02097188, one of the classes 0x02042b70 creates (src/unk_02042a10.cpp, its index 0x3d): it sends the files a
// race needs from one player's card to the others over the network layer, a file at a time in pieces of 0x1f0 bytes.
// vf3 makes the list of files (unk_2C: the track's texture batch, its sky, its scene, the cars' models, the HUD's
// graphics, ...), vf4 runs the transfer and handles the messages (types 17..19), vf5 frees what is left. The
// receiving side keeps each file in memory (data_020f5720's vf10) and hands it to the loader its name's ending asks
// for (".hzc", ".dcsc", ".ncgr"). The functions come in the reverse of their order here, then the copies of the
// vector's templates.
// Names are placeholders except where the code shows what a thing is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>
#include <stdio.h>
#include <string.h>

#define UNK_020069B8_NO_FUNC_02044DB4
#include "unk_02046e5c.h"
UNK_0204C114_TABLE(Unk_020f57b8, Unk_020f35f0)
#include "unk_0205e334.h"
#include "unk_0203df5c.h"
#include "unk_02042750.h"
#include "unk_020416bc.h"
#include "unk_020dd150.h"
#include "unk_020f35d0.h"
#include "unk_020f35ec.h"
#include "unk_020f5720.h"
#include "unk_020ffc44.h"
#include "unk_020935ac.h"

#include "unk_0204c114_impl.h"

// ---- what the unit uses from elsewhere (dsd's names) ----

// data_020ffc58's list (src/unk_02093890.cpp); only what this file reads.
struct Unk_020ffc58_Entry {
    s32 unk_00;
    s32 unk_04;
    s32 unk_08;
    s32 unk_0C;
};

struct Unk_020ffc58 {
    u8 unk_00[4];
    std::vector<Unk_020ffc58_Entry> unk_04;
    u8 unk_10[0x10];
    s32 unk_20;
    u8 unk_24[8];
    s32 unk_2C;

    // REVISIT: an inline getter stand-in. Written as unk_04.at(i) in the call, at() comes after func_02094bdc; the
    // ROM calls at() first, as an inline function's call comes out.
    Unk_020ffc58_Entry& func_at(u32 i) { return unk_04.at(i); }
};

// The list of three objects (src/unk_02091d48.cpp).
struct Unk_02091eb0 {
    u8 unk_00[0x10];
    Unk_02091eb0();
    void func_02091d48(int i);
};

// Rumble (src/unk_02091efc.cpp).
struct Unk_020e061c_I {
    virtual void vf0(int a);
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
};

struct Unk_ov002_0212e598 {
    u8 unk_0000[0x5c];
    u32 unk_005C;
    u8 unk_0060[0x23b4 - 0x60];
    u8 unk_23B4[0x24c4 - 0x23b4];
    Unk_ov002_0212e598();
    ~Unk_ov002_0212e598();
};

struct Unk_ov002_0212e678 {
    u8 unk_00[0x18];
    Unk_ov002_0212e678();
    ~Unk_ov002_0212e678();
};

struct Unk_ov002_0212e778 {
    u8 unk_000[0x2b4];
    u32 unk_2B4;
    u32 unk_2B8;
    Unk_ov002_0212e778() : unk_2B4(0), unk_2B8(0) {}
};

struct Unk_027e0bac {
    u8 unk_00[0x58];
    Unk_027e0bac();
    ~Unk_027e0bac();
};

struct Unk_027e0bb8 {
    u8 unk_00[0x104];
    Unk_027e0bb8();
    ~Unk_027e0bb8();
};

// REVISIT: a stand-in. The list func_ov002_0212a500 fills is a vector of another type than unk_2C's: its
// destructor and erase_at_end are copies of their own (0x02097220, 0x020974d8). What its element or allocator is is
// not known; a class deriving from std::string gives the copies.
struct Unk_0212a500_Str : std::string {};

extern "C" {
extern Unk_020ffc58* data_020ffc58;
extern Unk_02091eb0* data_020ffc54;
extern Unk_020e061c_I* data_020ffc48;
extern Unk_ov002_0212e598* data_ov002_0212e598;
extern Unk_ov002_0212e678* data_ov002_0212e678;
extern Unk_ov002_0212e778* data_ov002_0212e778;
extern Unk_027e0bac* data_027e0bac;
extern Unk_027e0bb8* data_027e0bb8;

void func_0203d350(Unk_020f35d0* self);
const char* func_02094c00(Unk_020ffc58* p);
const char* func_02094bdc(Unk_020ffc58* p, s32 n);
const char* func_02094bc8(Unk_020ffc58* p);
const char* func_02094bb4(Unk_020ffc58* p);
void func_ov002_02126a44(Unk_ov002_0212e678* p, const char* env);
void func_ov002_0212233c(Unk_027e0bb8* p);
void func_ov002_02116030(Unk_ov002_0212e598* p);
void func_ov002_0212a500(Unk_ov002_0212e778* p, s32 n, const char* env, const char* mode,
                         std::vector<Unk_0212a500_Str>* files, u8 a, void* b, void* c);
void func_ov002_02126f50(Unk_ov002_0212e678* p);
// Swaps two strings' 12 bytes (0x020958d0, in the small object at 0x020958a4..0x02095904, not linked yet).
void func_020958d0(std::string* a, std::string* b);
}

// ---- the unit ----

// REVISIT: a stand-in. The ROM builds the ".ncgr" name's key through the key's base-object constructor (C2, the only
// copy at 0x020439ac, which 0x020ba914 and 0x020d00fa call too), as for a base class; a class deriving from the key
// gives that call.
struct Unk_02097188_NcgrKey : Unk_020069b8_T<Unk_020f3600> {
    Unk_02097188_NcgrKey(const char* str) : Unk_020069b8_T<Unk_020f3600>(str) {}
};

// The messages (types 17, 18, 19): unk_04's top four bits are a kind, its low 24 bits a value.
struct Unk_02097188_Msg {
    s32 unk_00;
    u32 unk_04;
    s32 unk_08;
    char unk_0C[0x80];
};

struct Unk_02097188_Msg8 {
    s32 unk_00;
    u32 unk_04;
};

struct Unk_02097188_Msg19 {
    s32 unk_00;
    u32 unk_04;
    u8 unk_08[0x1f0];
};

struct Unk_02097188 : Unk_02042750 {
    s32 unk_10;  // the state: 1 send a file's start, 2 receiving, 3 send its pieces, 4 done
    s32 unk_14;  // the offset reached in the file
    s32 unk_18;  // which of three pieces ahead is sent next
    s32 unk_1C;  // the file's size
    std::string unk_20;  // the file's name
    std::vector<std::string> unk_2C;  // the files to send
    s32 unk_38;  // the file being sent
    u8* unk_3C;  // the file being sent, read in
    void* unk_40;  // the file being received
    s32 unk_44;  // frames left in state 4
    s32 unk_48;  // a bit per player
    s32 unk_4C;  // the number of other players
    s32 unk_50[3];  // per other player: its answer

    Unk_02097188();
    virtual ~Unk_02097188();
    virtual void vf3(int arg);
    virtual void vf4(int arg);
    virtual void vf5(int arg);
    void func_02095e64(Unk_02097188_Msg* msg, u32 from);
    void func_02095d14(Unk_02097188_Msg* msg, u32 from);
    void func_020959f4(Unk_02097188_Msg* msg, u32 from);
    void func_02095904();
};

Unk_02097188::Unk_02097188() : Unk_02042750(0x3d, -1), unk_3C(0), unk_40(0) {
}

Unk_02097188::~Unk_02097188() {
}

void Unk_02097188::vf3(int arg) {
    char path[0x40];
    if (data_020f35e0->unk_3C & 1) {
        if (data_020ffc54 == 0) {
            data_020ffc54 = new Unk_02091eb0;
        }
        data_020ffc54->func_02091d48(0);
    }
    if (data_020f35e0->unk_3C & 2) {
        if (data_020ffc54 == 0) {
            data_020ffc54 = new Unk_02091eb0;
        }
        data_020ffc54->func_02091d48(1);
    }
    data_020f35e0->func_0203e0f4();
    data_020f35e0->func_0203e19c(TRUE, 5, 1);
    if (data_020ffc5c->func_02095580()) {
        Unk_020ffc58* p = data_020ffc58;
        unk_10 = 1;
        u32 i;
        sprintf(path, "graphics/tracks/%s/texturebatch.nsbmd", func_02094c00(p));
        unk_2C.push_back(std::string(path));
        sprintf(path, "graphics/sky/%s/sky_%s.nsbmd", func_02094c00(p), func_02094bc8(p));
        unk_2C.push_back(std::string(path));
        sprintf(path, "scenes/%s/%s/%d.dcsc", func_02094c00(p), func_02094bb4(p), p->unk_2C);
        unk_2C.push_back(std::string(path));
        if (data_ov002_0212e778 == 0) {
            data_ov002_0212e778 = new Unk_ov002_0212e778;
        }
        if (data_ov002_0212e678 == 0) {
            data_ov002_0212e678 = new Unk_ov002_0212e678;
        }
        // REVISIT: the ROM reads data_ov002_0212e678 before it calls func_02094c00.
        Unk_ov002_0212e678* e = data_ov002_0212e678;
        func_ov002_02126a44(e, func_02094c00(p));
        if (data_027e0bac == 0) {
            data_027e0bac = new Unk_027e0bac;
        }
        if (data_ov002_0212e598 == 0) {
            data_ov002_0212e598 = new Unk_ov002_0212e598;
        }
        if (data_027e0bb8 == 0) {
            data_027e0bb8 = new Unk_027e0bb8;
        }
        func_ov002_0212233c(data_027e0bb8);
        Unk_ov002_0212e598* q = data_ov002_0212e598;
        func_ov002_02116030(q);
        std::vector<Unk_0212a500_Str> files;
        s32 n = p->unk_2C;
        Unk_ov002_0212e778* t = data_ov002_0212e778;
        const char* env = func_02094c00(p);
        func_ov002_0212a500(t, n, env, func_02094bb4(p), &files, q->unk_005C, q->unk_0060, q->unk_23B4);
        for (int j = 0; j < files.size(); j++) {
            std::string s(files[j]);
            s.replace(0, 0, "graphics/");
            unk_2C.push_back(s);
        }
        delete data_027e0bb8;
        data_027e0bb8 = 0;
        delete data_ov002_0212e598;
        data_ov002_0212e598 = 0;
        delete data_027e0bac;
        data_027e0bac = 0;
        func_ov002_02126f50(data_ov002_0212e678);
        delete data_ov002_0212e678;
        data_ov002_0212e678 = 0;
        for (i = 0; i < p->unk_04.size(); i++) {
            char buf[0x100];
            sprintf(buf, "graphics/cars/%s/%d/lod1.nsbmd", func_02094bdc(p, p->unk_20), p->func_at(i).unk_08);
            unk_2C.push_back(std::string(buf));
            sprintf(buf, "graphics/cars/%s/%d/lod3.nsbmd", func_02094bdc(p, p->unk_20), p->func_at(i).unk_08);
            unk_2C.push_back(std::string(buf));
            sprintf(buf, "graphics/cars/%s/lwheel.nsbmd", func_02094bdc(p, p->unk_20));
            unk_2C.push_back(std::string(buf));
            sprintf(buf, "graphics/cars/%s/rwheel.nsbmd", func_02094bdc(p, p->unk_20));
            unk_2C.push_back(std::string(buf));
            sprintf(buf, "graphics/cars/%s/shadow.nsbmd", func_02094bdc(p, p->unk_20));
            unk_2C.push_back(std::string(buf));
            if (p->unk_20 == 0) {
                sprintf(buf, "graphics/cars/%s/%d/fl.nsbmd", func_02094bdc(p, p->unk_20), p->func_at(i).unk_08);
                unk_2C.push_back(std::string(buf));
                sprintf(buf, "graphics/cars/%s/%d/fr.nsbmd", func_02094bdc(p, p->unk_20), p->func_at(i).unk_08);
                unk_2C.push_back(std::string(buf));
                sprintf(buf, "graphics/cars/%s/%d/rl.nsbmd", func_02094bdc(p, p->unk_20), p->func_at(i).unk_08);
                unk_2C.push_back(std::string(buf));
                sprintf(buf, "graphics/cars/%s/%d/rr.nsbmd", func_02094bdc(p, p->unk_20), p->func_at(i).unk_08);
                unk_2C.push_back(std::string(buf));
            }
        }
        if (p->unk_20 == 0) {
            unk_2C.push_back(std::string("graphics/tracks/sta/stadiumside.nsbmd"));
            unk_2C.push_back(std::string("graphics/tracks/sta/stadiumscreen.nsbmd"));
            unk_2C.push_back(std::string("graphics/misc/stadiumgrass/stadiumgrass.nsbmd"));
        }
        sprintf(path, "graphics/2dmaps/common/hud/screen/MultiHUDBottomScreen.ncgr");
        unk_2C.push_back(std::string(path));
        sprintf(path, "graphics/2dmaps/common/hud/screen/BlankTextStrip.ncgr");
        unk_2C.push_back(std::string(path));
        sprintf(path, "graphics/2dmaps/common/hud/screen/pausebottomscreen.ncgr");
        unk_2C.push_back(std::string(path));
        unk_2C.push_back(std::string("graphics/misc/arrow/arrow.nsbmd"));
        unk_2C.push_back(std::string("graphics/network/font.nsbmd"));
        unk_2C.push_back(std::string("graphics/particles/ball.nsbmd"));
        unk_2C.push_back(std::string("graphics/particles/finesmoke.nsbmd"));
        unk_2C.push_back(std::string("graphics/particles/spray.nsbmd"));
        unk_2C.push_back(std::string("graphics/hud/backing.nsbmd"));
    } else {
        if (data_027e0bb8 == 0) {
            data_027e0bb8 = new Unk_027e0bb8;
        }
        func_ov002_0212233c(data_027e0bb8);
        delete data_027e0bb8;
        data_027e0bb8 = 0;
        unk_10 = 0;
    }
    unk_48 = data_020f35ec->vf34();
    unk_4C = data_020f35ec->vf39();
    unk_50[0] = unk_50[1] = unk_50[2] = 0;
    unk_38 = 0;
    unk_18 = 0;
    unk_3C = 0;
}

void Unk_02097188::vf4(int arg) {
    u32 size;
    u32 from;
    Unk_02097188_Msg* msg;
    while ((msg = (Unk_02097188_Msg*)data_020ffc5c->func_02095678(&from, &size)) != 0) {
        s32 type = msg->unk_00;
        if (type == 17) {
            func_02095e64(msg, from);
        } else if (type == 18) {
            func_02095d14(msg, from);
        } else if (type == 19) {
            func_020959f4(msg, from);
        }
        data_020ffc5c->func_02095640();
    }
    if (unk_10 == 1) {
        func_02095904();
        unk_14 = 0;
        unk_18 = 0;
        Unk_02097188_Msg m;
        m.unk_00 = 17;
        m.unk_04 = unk_38 | 0x10000000;
        m.unk_08 = unk_1C;
        strcpy(m.unk_0C, unk_2C[unk_38].c_str());
        data_020f35ec->vf19(&m, sizeof(m), 0);
    } else if (unk_10 == 3) {
        Unk_02097188_Msg19 m;
        m.unk_00 = 19;
        s32 off = unk_14 + unk_18 * 0x1f0;
        m.unk_04 = off | 0x20000000;
        s32 n = 0x1f0;
        if (off + n > unk_1C) {
            n = unk_1C - off;
        }
        if (n > 0) {
            memcpy(m.unk_08, unk_3C + off, n);
        }
        unk_18++;
        if (unk_18 == 3) {
            unk_18 = 0;
        }
        data_020f35ec->vf19(&m, sizeof(m), 1);
    } else if (unk_10 == 2) {
        Unk_02097188_Msg8 m;
        m.unk_00 = 18;
        m.unk_04 = unk_14 | 0x30000000;
        data_020f35ec->vf19(&m, sizeof(m), 1);
    } else if (unk_10 == 4) {
        unk_44--;
        if (unk_44 == 0) {
            data_020f35e0->func_0203e19c(FALSE, 0, 1);
            func_020935ac(1, 0x27, 0);
            return;
        }
    }
    if (!data_020ffc5c->func_02095484() ||
        (data_020ffc5c->func_02095580() && data_020f35ec->vf34() != unk_48)) {
        data_020f35d0->unk_2C[1] = 1;
        func_0203d350(data_020f35d0);
        data_020f35e0->func_0203e19c(FALSE, 0, 1);
        data_020ffc5c->func_020953c0(0);
        func_020935ac(0, 0x3c, 0);
    }
    // REVISIT: the ROM reads data_020e54c4 before it calls vf30; written in one expression it reads it after.
    Unk_020dd5c8* g = data_020e54c4;
    g->vf51(1, data_020f35ec->vf30() + 10);
}

void Unk_02097188::vf5(int arg) {
    delete[] unk_3C;
    unk_3C = 0;
    if (unk_40 != 0) {
        data_020f5720->vf11(unk_40);
    }
    unk_40 = 0;
    std::string s;
    func_020958d0(&unk_20, &s);
    std::vector<std::string> v;
    v.swap(unk_2C);
    func_02091904(data_020ffc44, 0x1000, 0x1000, 0x3f, 0x3f);
}

// A file's start (type 17): its name and size.
void Unk_02097188::func_02095e64(Unk_02097188_Msg* msg, u32 from) {
    u32 kind = msg->unk_04 >> 28;
    if (kind == 1) {
        unk_14 = 0;
        unk_10 = 2;
        unk_1C = msg->unk_08;
        if (unk_40 == 0) {
            std::string s(msg->unk_0C);
            u32 len = strlen(s.c_str());
            if (strcmp(s.c_str() + len - 8, "_dup.hzc") == 0) {
                s.erase(len - 9, len);
                s.append(".hzc");
            }
            unk_20 = msg->unk_0C;
            unk_40 = data_020f5720->vf10(s.c_str(), unk_1C);
        }
        Unk_02097188_Msg8 m;
        m.unk_00 = 18;
        m.unk_04 = (msg->unk_04 & 0xffffff) | 0x10000000;
        data_020f35ec->vf19(&m, sizeof(m), 0);
    } else if (kind == 3) {
        unk_10 = 4;
        unk_44 = 8;
    }
}

// An answer (type 18): a player has the start of a file (kind 1) or has the file up to an offset (kind 3).
void Unk_02097188::func_02095d14(Unk_02097188_Msg* msg, u32 from) {
    s32 n = from;
    if (unk_10 == 1) {
        u32 w = msg->unk_04;
        if ((w >> 28) == 1 && (w & 0xffffff) == unk_38) {
            s32 k = 0;
            for (s32 i = 1; i < n; i++) {
                if (((unk_48 >> i) & 1) == 1) {
                    k++;
                }
            }
            unk_50[k] = 1;
        }
        BOOL all = TRUE;
        for (s32 i = 0; i < unk_4C; i++) {
            if (unk_50[i] != 1) {
                all = FALSE;
            }
        }
        if (all) {
            unk_50[0] = unk_50[1] = unk_50[2] = 0;
            unk_10 = 3;
            unk_18 = 0;
        }
    } else if (unk_10 == 3) {
        u32 w = msg->unk_04;
        if ((w >> 28) == 3) {
            s32 k = 0;
            for (s32 i = 1; i < n; i++) {
                if (((unk_48 >> i) & 1) == 1) {
                    k++;
                }
            }
            unk_50[k] = w & 0xffffff;
            s32 min = 0xffffff;
            for (s32 i = 0; i < unk_4C; i++) {
                if (unk_50[i] < min) {
                    min = unk_50[i];
                }
            }
            if (min >= unk_14 + 0x1f0) {
                unk_14 += 0x1f0;
                unk_18--;
                if (unk_18 < 0) {
                    unk_18 = 0;
                }
            }
            if (min >= unk_1C) {
                delete[] unk_3C;
                unk_3C = 0;
                unk_38++;
                if (unk_38 == unk_2C.size()) {
                    Unk_02097188_Msg m;
                    m.unk_00 = 17;
                    m.unk_04 = 0x30ffffff;
                    m.unk_08 = 0xffffff;
                    data_020f35ec->vf19(&m, sizeof(m), 0);
                    unk_10 = 4;
                    unk_44 = 8;
                } else {
                    unk_10 = 1;
                }
                data_020ffc48->vf3();
            }
        }
    }
}

// A piece of the file (type 19).
void Unk_02097188::func_020959f4(Unk_02097188_Msg* msg, u32 from) {
    if ((((Unk_02097188_Msg19*)msg)->unk_04 & 0xffffff) != unk_14) {
        return;
    }
    u8* buf = (u8*)unk_40;
    if (buf == 0) {
        return;
    }
    s32 n = 0x1f0;
    if (unk_14 + n > unk_1C) {
        n = unk_1C - unk_14;
    }
    memcpy(buf + unk_14, ((Unk_02097188_Msg19*)msg)->unk_08, n);
    unk_14 += 0x1f0;
    if (unk_14 < unk_1C) {
        return;
    }
    unk_14 = unk_1C;
    if (strncmp(unk_20.c_str(), "graphics", 5) == 0) {
        unk_20.erase(0, 9);
    }
    if (strncmp(unk_20.c_str(), "scenes", 5) == 0) {
        unk_20.erase(0, 7);
    }
    if (strncmp(unk_20.c_str(), "2dmaps", 5) == 0) {
        unk_20.erase(0, 14);
    }
    BOOL hzc = FALSE;
    BOOL dcsc = FALSE;
    BOOL ncgr = FALSE;
    u32 dot = unk_20.rfind('.');
    if (dot != std::string::npos) {
        if (strcmp(unk_20.c_str() + dot, ".hzc") == 0) {
            hzc = TRUE;
        } else if (strcmp(unk_20.c_str() + dot, ".dcsc") == 0) {
            dcsc = TRUE;
        } else if (strcmp(unk_20.c_str() + dot, ".ncgr") == 0) {
            ncgr = TRUE;
        }
        unk_20.erase(dot, strlen(unk_20.c_str()));
    }
    if (hzc) {
        Unk_0203fb84_T<Unk_020de838> s(
            Unk_020dec44_T<Unk_020debe8>::s_instance->vf5(Unk_020069b8_T<Unk_020f35f0>(unk_20.c_str()), 1));
    } else if (dcsc) {
        Unk_0204c114_T<Unk_020f3614>::Single::getInstance()->func_0204c114(
            Unk_020069b8_T<Unk_020f3608>(unk_20.c_str()), 0);
    } else if (ncgr) {
        data_020e54c4->vf36(Unk_02097188_NcgrKey(unk_20.c_str()), 0);
    } else {
        data_020e54c4->vf33(Unk_020069b8_T<Unk_020f35f0>(unk_20.c_str()), 0);
    }
    data_020f5720->vf11(unk_40);
    unk_40 = 0;
}

// Reads the file to send.
void Unk_02097188::func_02095904() {
    if (unk_3C != 0) {
        return;
    }
    unk_50[0] = unk_50[1] = unk_50[2] = 0;
    std::string s(unk_2C[unk_38]);
    u32 len = strlen(s.c_str());
    if (strcmp(s.c_str() + len - 8, "_dup.hzc") == 0) {
        s.erase(len - 9, len);
        s.append(".hzc");
    }
    Unk_020dd150* f = data_020f5720->vf0(s.c_str(), 1);
    if (f != 0) {
        unk_1C = f->vf6();
        unk_3C = new u8[unk_1C];
        f->vf3(unk_3C, unk_1C);
        f->vf5();
        delete f;
    }
}
