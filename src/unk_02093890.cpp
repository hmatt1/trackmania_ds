// 0x02093890..0x02095320 (.text), 0x020e1490..0x020e1624 (.data), 0x020ffc58 (.bss): one translation unit, all ARM.
//
// Unk_020ffc58 (data_020ffc58, created by Unk_020f35e0::vf0): a list of 16-byte entries built for a race, the
// tables of names its getters index (the strings name what they hold: "sta"/"stadium"/"stadiumGrass", the times
// of day, the difficulties, the medals), a shuffled order of the 90 tracks, and the reader of a track's "Track"
// table. The functions come in the reverse of their order here, then the copies of std::vector's templates.
// Names are placeholders except where the code shows what a thing is.
#include <nitro/types.h>
#include <stdio.h>
#include <string.h>

#include <vector>

#include "unk_020069b8.h"
#include "unk_02053a78.h"
#include "unk_02060598.h"
#include "unk_02060a0c.h"
#include "unk_0205d1ac.h"
#include "unk_02042600.h"
#include "unk_0203df5c.h"

#include <nitro/code32.h>

// ---- what the unit uses from elsewhere (dsd's names) ----

// The record of the current profile (Unk_02042600::unk_04[unk_02 * 3].unk_00); only what this file reads.
// REVISIT: which of the Unk_02042710 classes this is is not known (0x020b00a4's is 0xa8 bytes); read through a cast.
struct Unk_020942c0_Rec {
    u8 unk_00[0xa4];
    u32 unk_A4;
};

extern "C" {
int func_020bd234(Unk_020ffd2c* p, int a, s32 b, u8 c, s32 d);
s32 func_020af8a8(Unk_020942c0_Rec* p, s32 a);
void func_020d199c(Unk_02042720* p, s32 a, Unk_02093828* out);
}

// ---- Unk_020ffc58 ----

// 16-byte entries: a type (0 or 1), the environment, a value, and -1 or a number.
struct Unk_020ffc58_Entry {
    s32 unk_00;
    s32 unk_04;
    s32 unk_08;
    s32 unk_0C;
};

struct Unk_020ffc58 {
    u8 unk_00[4];
    std::vector<Unk_020ffc58_Entry> unk_04;
    s32 unk_10;
    s32 unk_14;
    s32 unk_18;
    u8 unk_1C;
    u8 unk_1D;
    s32 unk_20;  // an index into the "sta"/"stadium"/"stadiumGrass" tables ("Environment")
    s32 unk_24;  // an index into the "rise"/"day"/"set" table ("TimeOfDay")
    s32 unk_28;  // an index into the "practice".."custom" table
    s32 unk_2C;
    s32 unk_30;
    s32 unk_34;
    s32 unk_38;
    u8 unk_3C[90];  // 0..89 in a random order, 0xff where taken

    Unk_020ffc58();
};

extern "C" Unk_020ffc58* data_020ffc58;
Unk_020ffc58* data_020ffc58;

// REVISIT: a stand-in nothing uses (the link leaves it out): it puts the tables' strings in the string pool in the
// ROM's order, while the tables keep a definition order that gives the ROM's .data order (one of the 30 of 720 that
// the sort by size puts as 1490, 149c, 14a8, 14b4, 14c0, 14d4; found by compiling all of them).
static const char* s_strings_standin[24] = {
    "sta", "des", "ral", "stadium", "desert", "rally", "stadiumGrass", "desertSand", "rallyGrass", "rise", "day", "set",
    "practice", "easy", "medium", "hard", "extreme", "bonus", "custom", "none", "bronze", "silver", "gold", "author",
};

static const char* s_tbl_020e1490[3] = {"rise", "day", "set"};
static const char* s_tbl_020e149c[3] = {"stadiumGrass", "desertSand", "rallyGrass"};
static const char* s_tbl_020e14b4[3] = {"stadium", "desert", "rally"};
static const char* s_tbl_020e14a8[3] = {"sta", "des", "ral"};
static const char* s_tbl_020e14c0[5] = {"none", "bronze", "silver", "gold", "author"};
static const char* s_tbl_020e14d4[7] = {"practice", "easy", "medium", "hard", "extreme", "bonus", "custom"};

extern "C" {
void func_02093c44(Unk_020ffc58* p);
void func_02094c14(Unk_020ffc58* p);
void func_02094c78(Unk_020ffc58* p, s32 a, s32 b, s32 c, s32 d);
}

static inline Unk_020942c0_Rec* rec() {
    Unk_02042600* t = data_020f361c;
    return (Unk_020942c0_Rec*)t->unk_04[t->unk_02 * 3].unk_00;
}

Unk_020ffc58::Unk_020ffc58() {
    unk_10 = 0;
    unk_14 = 1;
    unk_18 = 0x1fe000;
    unk_1C = 0;
    unk_1D = 1;
    unk_20 = 0;
    unk_24 = 2;
    unk_28 = 0;
    unk_2C = 0;
    unk_30 = 0;
    unk_34 = 0;
    unk_38 = 0;
    unk_04.reserve(8);
    func_02093c44(this);
}

extern "C" void func_02094c78(Unk_020ffc58* p, s32 a, s32 b, s32 c, s32 d) {
    Unk_020ffc58_Entry e = {a, b, c, d};
    p->unk_04.push_back(e);
}

extern "C" void func_02094c5c(Unk_020ffc58* p, u32 i, s32 a, s32 b) {
    p->unk_04[i].unk_04 = a;
    p->unk_04[i].unk_08 = b;
}

extern "C" void func_02094c14(Unk_020ffc58* p) {
    p->unk_04.clear();
    p->unk_14 = 1;
    p->unk_24 = 2;
    p->unk_2C = 0;
    p->unk_18 = 0x1fe000;
}

extern "C" const char* func_02094c00(Unk_020ffc58* p) {
    return s_tbl_020e14a8[p->unk_20];
}

extern "C" const char* func_02094bec(Unk_020ffc58* p) {
    return s_tbl_020e149c[p->unk_20];
}

extern "C" const char* func_02094bdc(Unk_020ffc58* p, s32 n) {
    return s_tbl_020e14b4[n];
}

extern "C" const char* func_02094bc8(Unk_020ffc58* p) {
    return s_tbl_020e1490[p->unk_24];
}

extern "C" const char* func_02094bb4(Unk_020ffc58* p) {
    return s_tbl_020e14d4[p->unk_28];
}

extern "C" const char* func_02094ba4(Unk_020ffc58* p, s32 n) {
    return s_tbl_020e14d4[n];
}

extern "C" const char* func_02094b90(Unk_020ffc58* p, s32 n) {
    // REVISIT: written as tbl[n + 1] the compiler folds the + 1 into the table's address; the ROM adds it to n.
    n++;
    return s_tbl_020e14c0[n];
}

extern "C" const char* func_02094b80(s32 n) {
    return s_tbl_020e14a8[n];
}

extern "C" void func_02093890(Unk_020ffc58* p, const char* path, s32* env, s32* tod, s32* lap, s32* time);

extern "C" void func_020942c0(Unk_020ffc58* p, s32 mode, s32 a, s32 b, s32 c, s32 d) {
    s32 x;
    s32 n;
    s32 j;
    BOOL ok;
    u32 r;
    s32 lap;
    s32 time;
    s32 picked[3];
    char buf[200];
    Unk_02042600* t;
    Unk_020942c0_Rec* rp;

    func_02094c14(p);
    p->unk_10 = mode;
    p->unk_28 = b;
    p->unk_2C = a;
    if (d == 3) {
        if (b != 6) {
            p->unk_20 = c;
            if (mode == 1) {
                snprintf(buf, 200, "%s/%s/%d", s_tbl_020e14a8[p->unk_20], s_tbl_020e14d4[p->unk_28], p->unk_2C);
            } else if (mode == 7) {
                snprintf(buf, 200, "puz/%s/%d", s_tbl_020e14d4[p->unk_28], p->unk_2C);
            } else if (mode == 8) {
                snprintf(buf, 200, "pla/%s/%d", s_tbl_020e14d4[p->unk_28], p->unk_2C);
            }
            d = 1;
            time = 0;
            func_02093890(p, buf, &c, &d, &lap, &time);
            t = data_020f361c;
            d = ((Unk_020942c0_Rec*)t->unk_04[t->unk_02 * 3].unk_00)->unk_A4;
            rp = (Unk_020942c0_Rec*)t->unk_04[t->unk_02 * 3].unk_00;
            rp->unk_A4++;
            if (rp->unk_A4 > 2) {
                rp->unk_A4 = 0;
            }
        } else if (a != -1) {
            Unk_02093828 r;
            func_020d199c(data_020ffdc8, a, &r);
            d = r.unk_08;
            c = r.unk_04;
        }
    }
    p->unk_20 = c;
    p->unk_24 = d;
    x = func_020af8a8(rec(), c);
    memset(picked, 0, sizeof(picked));
    for (n = 0; n < 3; n++) {
        ok = FALSE;
        do {
            r = (u32)data_020f35e0->unk_20.func_0205d2ac() % 13;
            if (r != x) {
                ok = TRUE;
                for (j = 0; j < n; j++) {
                    if (r == picked[j]) {
                        ok = FALSE;
                    }
                }
            }
        } while (!ok);
        picked[n] = r;
    }
    func_02094c78(p, 0, c, x, -1);
    if (mode == 1) {
        func_02094c78(p, 1, c, picked[0], 0);
        func_02094c78(p, 1, c, picked[1], 1);
        func_02094c78(p, 1, c, picked[2], 2);
    } else if (mode == 4 || mode == 5) {
        func_02094c78(p, 1, c, picked[0], 4);
        func_02094c78(p, 1, c, picked[1], 4);
        func_02094c78(p, 1, c, picked[2], 4);
    }
    if (mode != 6 && mode != 4 && mode != 5) {
        func_02094c78(p, 1, c, x, -1);
    }
}

extern "C" void func_02093d14(Unk_020ffc58* p) {
    s32 diff;
    s32 env;
    u8 num;
    s32 i;
    Unk_020ffd2c* s;
    s32 x;
    s32 n;
    s32 j;
    BOOL ok;
    u32 r;
    s32 e;
    s32 tod;
    s32 lap;
    s32 time;
    s32 picked[3];
    char buf[200];

    s = data_020ffd2c;
    for (i = 0; i < 90; i++) {
        u8 v = p->unk_3C[i];
        if (v != 0xff) {
            diff = v / 15;
            env = (v - diff * 15) / 5;
            num = v - (diff * 15 + env * 5);
            if (func_020bd234(s, 1, diff, num, env) == 0) {
                p->unk_3C[i] = 0xff;
                break;
            }
        }
    }
    p->unk_28 = diff;
    p->unk_20 = env;
    p->unk_2C = num;
    snprintf(buf, 200, "%s/%s/%d", s_tbl_020e14a8[p->unk_20], s_tbl_020e14d4[p->unk_28], p->unk_2C);
    e = env;
    tod = 1;
    time = 0;
    func_02093890(p, buf, &e, &tod, &lap, &time);
    p->unk_24 = tod;
    x = func_020af8a8(rec(), env);
    memset(picked, 0, sizeof(picked));
    for (n = 0; n < 3; n++) {
        ok = FALSE;
        do {
            r = (u32)data_020f35e0->unk_20.func_0205d2ac() % 13;
            if (r != x) {
                ok = TRUE;
                for (j = 0; j < n; j++) {
                    if (r == picked[j]) {
                        ok = FALSE;
                    }
                }
            }
        } while (!ok);
        picked[n] = r;
    }
    func_02094c78(p, 0, env, x, -1);
    func_02094c78(p, 1, env, picked[0], 0);
    func_02094c78(p, 1, env, picked[1], 1);
    func_02094c78(p, 1, env, picked[2], 2);
    func_02094c78(p, 1, env, x, -1);
}

extern "C" void func_02093c44(Unk_020ffc58* p) {
    u8 tmp[90];
    u8 i;
    u8 k;
    u8 r;
    u8 j;
    u8 n;

    for (n = 0; n < 90; n++) {
        tmp[n] = n;
    }
    Unk_0205d3d4 rng(data_020f35e0->unk_28);
    for (i = 0; i < 90; i++) {
        r = rng.func_0205d33c(0, 89 - i);
        j = 0;
        for (k = 0; k < 90; k++) {
            if (tmp[k] != 0xff) {
                if (j == r) {
                    break;
                }
                j++;
            }
        }
        p->unk_3C[i] = tmp[k];
        tmp[k] = 0xff;
    }
}

extern "C" BOOL func_02093b8c(Unk_020ffc58* p) {
    s32 i;
    Unk_020ffd2c* s = data_020ffd2c;
    for (i = 0; i < 90; i++) {
        u8 v = p->unk_3C[i];
        if (v != 0xff) {
            s32 diff = v / 15;
            s32 env = (v - diff * 15) / 5;
            if (func_020bd234(s, 1, diff, v - (diff * 15 + env * 5), env) == 0) {
                return TRUE;
            }
        }
    }
    return FALSE;
}

extern "C" void func_02093890(Unk_020ffc58* p, const char* path, s32* env, s32* tod, s32* lap, s32* time) {
    Unk_02060598_Ptr obj = Unk_02060a0c::getInstance()->func_02060598(Unk_02044310(path));
    Unk_02053a78 table = obj.ptr->getGlobal("Track");
    for (Unk_02053a78 key = table.first(); key.type != 0; key = table.next(key)) {
        Unk_02053a78 v = table.get(key);
        const char* name = v.getString(0);
        if (strncmp(name, "TrackPiece", 10) == 0) {
        } else if (strncmp(name, "Environment", 10) == 0) {
            *env = v.getNumber(1) >> 12;
        } else if (strncmp(name, "TimeOfDay", 8) == 0) {
            *tod = v.getNumber(1) >> 12;
        } else if (strncmp(name, "LapCount", 8) == 0) {
            *lap = (u8)(v.getNumber(1) >> 12);
        } else if (strncmp(name, "AuthorTime", 8) == 0) {
            *time = v.getNumber(1);
        } else if (strncmp(name, "AuthorName", 8) == 0) {
        } else if (strncmp(name, "TrackPiece", 10) == 0) {
            return;
        }
    }
}
