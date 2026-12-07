// data_020ffbe0: the game's texts (0x438 bytes; src/unk_0208a21c.cpp). Unk_020f35e0::vf0 creates it and
// func_0208a7c0 reads "strings/Main/tokens.dat" (the three parts' text counts and sizes, then the names of the
// texts, in 256 lists by a hash of the name) and sets the region (0 "eu", 1 "us"). func_0208a728 reads part 0's
// texts and another part's for the language ("strings/Main/<part>/<language>.str"), func_0208a4c8 gives the
// number of a text by its name and func_0208a4a4 the text of a number (src/unk_0203ff90.cpp reads "NetErrorLeft" so).
#ifndef UNK_020FFBE0_H
#define UNK_020FFBE0_H

#include <nitro/types.h>

struct Unk_020ffbe0 {
    s32 unk_00;  // the language (an index into "gb", "us", "fr", "it", "de", "es"; -1 none)
    s32 unk_04;  // the region
    s32 unk_08;  // the part read with part 0 (-1 none)
    s32 unk_0C;  // the language read (-1 none)
    char* unk_10;
    char* unk_14;
    u32 unk_18[3];  // each part's size
    u32 unk_24[3];  // each part's number of texts
    char* unk_30;   // the names
    u16 unk_34[0x100];
    char** unk_234;
    u16 unk_238[0x100];

    Unk_020ffbe0();
    void func_0208a7c0(int region);
};

extern "C" {
extern Unk_020ffbe0* data_020ffbe0;

BOOL func_0208a21c(Unk_020ffbe0* p);
int func_0208a2b0(Unk_020ffbe0* p);
const char* func_0208a4a4(Unk_020ffbe0* p, int id);
int func_0208a4c8(Unk_020ffbe0* p, const char* name);
void func_0208a5a4(Unk_020ffbe0* p, const char* path, int part);
const char* func_0208a684(Unk_020ffbe0* p);
void func_0208a6dc(Unk_020ffbe0* p, int a);
void func_0208a6e0(Unk_020ffbe0* p);
void func_0208a728(Unk_020ffbe0* p, int part);
}

// data_020ffbe0->unk_00 as a call's argument, evaluated before the call's object pointer.
// REVISIT: the loop is a stand-in. mwcc evaluates a call's arguments before its object pointer only when an argument
// has control flow in it (even control flow the optimiser removes later); a plain `p->vf6(data_020ffbe0->unk_00)`
// loads `p` first. The ROM's keyboard calls (0x020cb3ec+0xee, 0x020d33bc+0x104) load the language first. What the
// original wrote is not known (docs/2026-11-30_mwcc_compiler_behaviour.md, "Argument before the object").
static inline s32 Unk_020ffbe0_getUnk00() {
    for (int i = 0; i < 1; i++) {
        return data_020ffbe0->unk_00;
    }
    return 0;
}

#endif
