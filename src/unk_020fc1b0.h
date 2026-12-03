// Unk_020fc1b0 (data_020fc1b0, made on first use): a list of up to 16 Unk_020ddbbc objects, a fixed number of
// entries in arrays linked by index, like the file system's lists (src/unk_020f5720.h). func_0207beb0 (NitroMain
// calls it each frame) calls each one's vf1 and drops those that return non-zero; func_0207bdbc drops one.
// src/unk_0207bdbc.cpp has the functions.
#ifndef UNK_020FC1B0_H
#define UNK_020FC1B0_H

#include <nitro/types.h>

#include "unk_020ddbbc.h"
#include "unk_020f5720.h"

struct Unk_020fc1b0_Arr {
    Unk_020ddbbc** unk_00;
    s16* unk_04;  // the previous entry
    s16* unk_08;  // the next entry
};

// Its iterator (vtable 0x020e0d5c), the file system's template.
typedef Unk_02075508_Iter<Unk_020ddbbc*, Unk_020fc1b0_Arr> Unk_020e0d5c;

struct Unk_020fc1b0 {
    u32 unk_00;
    u32 unk_04;
    s16 unk_08;
    s16 unk_0A;
    s16 unk_0C;
    Unk_020fc1b0_Arr unk_10;

    Unk_020fc1b0();
    void func_0207bdbc(Unk_020ddbbc* p);
    void func_0207beb0();

    Unk_020e0d5c erase(s16 i) {
        if (unk_0C == -1) {
            unk_0C = i;
            unk_10.unk_08[unk_0A] = unk_0C;
        }
        if (i == unk_0A && unk_04 > 1) {
            unk_0A = unk_10.unk_04[i];
        }
        s16 prev = unk_10.unk_04[i];
        s16 next = unk_10.unk_08[i];
        unk_10.unk_04[i] = -1;
        unk_10.unk_08[i] = -1;
        if (i == unk_08) {
            unk_08 = next;
            if (unk_08 == -1) {
                unk_08 = unk_0C;
            }
            if (unk_04 == 1) {
                unk_0A = unk_08;
            }
            unk_10.unk_04[unk_08] = -1;
        }
        if (prev != -1) {
            unk_10.unk_08[prev] = next;
        }
        if (next != -1) {
            unk_10.unk_04[next] = prev;
        }
        unk_04--;
        return Unk_020e0d5c(next, &unk_10);
    }
};

#endif
