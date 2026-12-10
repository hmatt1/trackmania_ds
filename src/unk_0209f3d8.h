// Unk_0209f3d8 (0xbc bytes, counted): a recording of a car's matrix, frame by frame, as packed differences. In mode
// 0 (unk_10) func_0209f10c writes the local player's matrix to the buffer, in mode 1 it reads the next frame back
// into unk_1C and makes unk_4C from it. Unk_020ffc60 (src/unk_0209d598.cpp) makes and keeps them;
// src/unk_0209e1e4.cpp has the functions.
#ifndef UNK_0209F3D8_H
#define UNK_0209F3D8_H

#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include <vector>

#include "unk_020065f0.h"

struct Unk_0209f3d8 : Unk_020065f0 {
    u32 unk_08;  // frames done
    u32 unk_0C;
    s32 unk_10;  // 0: write, 1: read
    u8 unk_14;   // running
    u8 unk_15;
    u8 unk_16;   // the read reached the end
    u8 unk_17;   // read from a file
    u32 unk_18;
    MtxFx43 unk_1C;  // the matrix as packed so far
    MtxFx43 unk_4C;  // unk_1C with its rows made orthonormal
    s32 unk_7C;
    s32 unk_80;
    fx32 unk_84;
    u32 unk_88;
    u8 unk_8C;   // the buffer is not this object's
    u8* unk_90;  // the buffer
    u32 unk_94;  // the position in it
    u32 unk_98;  // the size of what was written
    u32 unk_9C;
    u32 unk_A0;
    std::vector<u32> unk_A4;  // unk_9C * unk_A0 words
    u32 unk_B0;
    u32 unk_B4;  // the buffer's size
    u8 unk_B8;

    Unk_0209f3d8();
    virtual ~Unk_0209f3d8();
    void func_0209f2e4();
    void func_0209f2c8();
    void func_0209f2bc();
    void func_0209f148(s32 mode, u8* buf, u32 size);
    void func_0209f10c();
    void func_0209e9b8();
    void func_0209e470();
    void func_0209e46c();
    void func_0209e254(const char* path);
    u32 func_0209e220(u32 a, u32 b);
    void func_0209e1e4(u32 a, u32 b, u32 v);
};

#endif
