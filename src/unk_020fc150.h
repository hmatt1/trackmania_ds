// Unk_020fc150, the texture manager (the singleton data_020fc150, made on first use): it places the models' textures
// and palettes in texture and palette VRAM (NitroSystem's default VRAM functions), counts the bytes used (unk_00
// textures, unk_04 4x4 textures, unk_08 palettes) and queues their loads, which the ITCM function func_01ffc744 does
// during the vertical blank. src/unk_02078434.cpp has its functions.
#ifndef UNK_020FC150_H
#define UNK_020FC150_H

#include <nitro/types.h>
#include <vector>

#include "unk_020065f0.h"

struct Unk_02054d08;  // src/unk_02054d08.h
struct Unk_02078664;  // src/unk_02054d08.h
struct NNSG3dResName;

// A queued load (0x18 bytes): the texture and the model whose file has its data (0: unk_08/unk_0C point at it),
// the palette's VRAM address (in 8-byte units) and size, and whether it is still to load.
struct Unk_020fc150_Load {
    Unk_02078664* unk_00;
    Unk_02054d08* unk_04;
    void* unk_08;
    void* unk_0C;
    u16 unk_10;
    u16 unk_12;
    u8 unk_14;

    Unk_020fc150_Load() : unk_00(0), unk_04(0), unk_08(0), unk_0C(0), unk_14(0) {}
};

struct Unk_020fc150 {
    s32 unk_00;
    s32 unk_04;
    s32 unk_08;
    std::vector<Unk_020fc150_Load> unk_0C;  // the load queue
    std::vector<u32> unk_18;                // 0x60 slots: the textures made (Unk_02078664*)
    std::vector<u32> unk_24;                // the registered models (Unk_02054d08*)

    Unk_020fc150();
    void func_02078434();
    void func_02078450(u32 key);
    u32 func_02078464(u32 size);
    u32 func_0207847c(void* tex, const char* name, int fmt);
    void func_02078528(Unk_02054d08* o, std::vector<Unk_0203fb84_T<Unk_02078664> >* v);
    Unk_02078664* func_02078664(Unk_02054d08* o, const NNSG3dResName* name);
    void func_02078748(Unk_02054d08* o);
    void func_0207880c(Unk_02078664* t);
    Unk_02078664* func_020788a4(Unk_02054d08* o, void* tex, int i);
};

extern "C" Unk_020fc150* data_020fc150;

static inline Unk_020fc150* getUnk_020fc150() {
    if (data_020fc150 == 0) {
        data_020fc150 = new Unk_020fc150();
    }
    return data_020fc150;
}

extern "C" void func_01ffc744(Unk_020fc150* p);

#endif
