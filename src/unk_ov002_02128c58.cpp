// Overlay 2, 0x02128c58..0x0212b618 (.text), 0x0212bd60..0x0212bd6c (.rodata),
// 0x0212e0fc..0x0212e240 (.data), 0x0212e778..0x0212e780 (.bss): one translation unit.
//
// Unk_ov002_0212e778 (track loader / bitstream serializer / asset list builder, singleton data_ov002_0212e778).
#include <nitro/types.h>
#include <nitro/fx/fx.h>
#include <nitro/fx/fx_const.h>

#include <stdio.h>
#include <string.h>
#include <algorithm>
#include <string>
#include <vector>

#include "unk_020069b8.h"
#include "unk_0203df5c.h"
#include "unk_02042600.h"
#include "unk_02053a78.h"
#include "unk_02060598.h"
#include "unk_02060a0c.h"
#include "unk_020f5720.h"

struct Unk_ov002_0212e678_Piece {
    u8 unk_00[0x30];
    u8 unk_30[4];
    char* name1;
    char* name2;
};

struct Unk_ov002_0212e678 {
    Unk_ov002_0212e678_Piece* func_ov002_02126ee4(s32 pieceId);
};

extern Unk_ov002_0212e678* data_ov002_0212e678;

#include <nitro/code32.h>

static const fx32 data_ov002_0212bd60[3] = { 0xcd, 0, 0 };

struct Unk_0210a098 {
    s32 unk_00;
    u8 unk_04[0x98];
    u8 unk_9C;
    u8 unk_9D[0xc0 - 0x9d];

    Unk_0210a098(u32 id, VecFx32* pos, int rot);
};

struct Unk_ov002_0212a500_Piece {
    s32 unk_00;
    u8 unk_04[0x1c];
    Unk_020069b8_T<Unk_020f35f0> unk_20;
    u8 unk_24;

    u8 getUnk24() const { return unk_24; }
};

struct Unk_0212a500_Str {
    std::string s;
    Unk_0212a500_Str() {}
    Unk_0212a500_Str(const char* p) : s(p) {}
};

static inline bool operator==(const Unk_0212a500_Str& a, const Unk_0212a500_Str& b) {
    return a.s == b.s;
}

static inline bool operator==(const Unk_0212a500_Str& a, const std::string& b) {
    return a.s == b;
}

struct Unk_ov002_0212e778 {
    u8 unk_000[0x2b4];
    u32 unk_2B4;
    u32 unk_2B8;

    u32 readBits(const u8* buf, u32 nBits) {
        unk_2B4 += nBits;
        u32 val = 0;
        for (u32 i = 0; i < nBits; i++) {
            u32 bit = (buf[unk_2B8 >> 3] & (1u << (unk_2B8 & 7))) >> (unk_2B8 & 7);
            val |= bit << i;
            unk_2B8++;
        }
        return val;
    }

    void writeBits(u8* buf, u8 val, u32 nBits) {
        unk_2B4 += nBits;
        for (u32 i = 0; i < nBits; i++) {
            u8 bit = (val & (1 << i)) >> i;
            buf[unk_2B8 >> 3] |= bit << (unk_2B8 & 7);
            unk_2B8++;
        }
    }
};

extern "C" {
Unk_ov002_0212e778* data_ov002_0212e778;

void func_ov002_02106cec(Unk_0210a098* piece, s32* x, s32* y, s32* z);

void func_ov002_02128f0c(Unk_ov002_0212e778* self, const std::string* dir, s32 pieceId, s32 y,
                         std::vector<Unk_0212a500_Str>* files);
void func_ov002_021291ec(Unk_ov002_0212e778* self, Unk_02093828* rec, const u8* buf);
void func_ov002_02128da8(Unk_ov002_0212e778* self, u8* buf, s32 val);
u32 func_ov002_02128c58(Unk_ov002_0212e778* self, const u8* buf);
}

extern "C" void func_ov002_0212a9d8(Unk_ov002_0212e778* self, Unk_02093828* rec, const char* name,
                                    std::vector<u32>* out) {
    (void)self;
    Unk_02060598_Ptr script = Unk_02060a0c::getInstance()->func_02060598(Unk_02044310(name));
    Unk_02053a78 track = script->getGlobal("Track");
    for (Unk_02053a78 key = track.first(); key.type != 0; key = track.next(key)) {
        Unk_02053a78 entry = track.get(key);
        const char* typeStr = entry.getString(0);
        if (strncmp(typeStr, "TrackPiece", 10) == 0) {
            if (out == NULL) {
                continue;
            }
            u8 rot;
            u32 id = (u32)(entry.getNumber(1) >> 12);
            rot = (u8)(entry.getNumber(2) >> 12);
            fx32 gx = entry.getNumber(3);
            fx32 gy = entry.getNumber(4);
            fx32 gz = entry.getNumber(5);
            VecFx32 pos;
            pos.x = (fx32)((double)FX_Floor(FX_Mul(gx, 0x20000)) + 0.5);
            fx32 py = (fx32)((double)FX_Floor(FX_Mul(gy, 0x8000)) + 0.5) + 0x59a;
            pos.y = py + data_ov002_0212bd60[rec->unk_04];
            pos.z = (fx32)((double)FX_Floor(FX_Mul(gz, 0x20000)) + 0.5);
            u32 piece = (u32)new Unk_0210a098(id, &pos, rot);
            out->push_back(piece);
        } else if (strncmp(typeStr, "Environment", 10) == 0) {
            rec->unk_04 = (Unk_02093828_04)(entry.getNumber(1) >> 12);
        } else if (strncmp(typeStr, "TimeOfDay", 8) == 0) {
            rec->unk_08 = entry.getNumber(1) >> 12;
        } else if (strncmp(typeStr, "AuthorTime", 8) == 0) {
            rec->func_02093648(entry.getNumber(1));
        } else if (strncmp(typeStr, "AuthorName", 8) == 0) {
            snprintf(rec->unk_20, 10, "%s", entry.getString(1));
            rec->unk_20[11] = '\0';
        } else if (strncmp(typeStr, "LapCount", 8) == 0) {
            rec->unk_00 = (u8)(entry.getNumber(1) >> 12);
        }
    }
    if (out != NULL) {
        data_020f35e0->func_0203dc64(0)->func_020578f0();
    }
}

extern "C" void func_ov002_0212a500(Unk_ov002_0212e778* self, s32 n, const char* env, const char* mode,
                                    std::vector<Unk_0212a500_Str>* files, u8 count, Unk_ov002_0212a500_Piece** pieces,
                                    void* unused) {
    (void)unused;
    std::string dir("Tracks/");
    dir.append(env);
    dir.append("/");

    char buf[256];
    snprintf(buf, 256, "%s/%s/%d", env, mode, n);
    Unk_02060598_Ptr script = Unk_02060a0c::getInstance()->func_02060598(Unk_02044310(buf));
    Unk_02053a78 track = script->getGlobal("Track");
    for (Unk_02053a78 key = track.first(); key.type != 0; key = track.next(key)) {
        Unk_02053a78 entry = track.get(key);
        if (strncmp(entry.getString(0), "TrackPiece", 10) == 0) {
            func_ov002_02128f0c(self, &dir, entry.getNumber(1) >> 12, entry.getNumber(4) >> 12, files);
        }
    }

    for (int i = 0; i < count; i++) {
        snprintf(buf, 256, "%s.hzc", pieces[i]->unk_20.func_020444e4());
        Unk_0212a500_Str hzc(buf);
        if (std::find(files->begin(), files->end(), hzc) == files->end()) {
            files->push_back(hzc);
        }
        // REVISIT: volatile read only to prevent copy-propagation so the scheduler emits
        // ldr r1, [r9, r7, lsl #2] before ldr r0, [pc, #488], matching the ROM.
        s32 pieceId = *(volatile s32*)&pieces[i]->unk_00;
        Unk_ov002_0212e678_Piece* piece = data_ov002_0212e678->func_ov002_02126ee4(pieceId);
        if (piece->unk_30[0] != 0xff) {
            for (int j = 0; j < 4; j++) {
                Unk_ov002_0212e678_Piece* sub = data_ov002_0212e678->func_ov002_02126ee4(piece->unk_30[j]);
                snprintf(buf, 256, "%s%s%d_dup.hzc", dir.c_str(), sub->name1, pieces[i]->getUnk24());
                Unk_0212a500_Str dup(buf);
                if (std::find(files->begin(), files->end(), dup) == files->end()) {
                    files->push_back(dup);
                }
            }
        }
    }
}

extern "C" void func_ov002_0212a4fc(Unk_ov002_0212e778* self, void* grid, Unk_02093828* rec) {
    (void)self;
    (void)grid;
    (void)rec;
}

extern "C" u16 func_ov002_02129c60(Unk_ov002_0212e778* self, Unk_02093828* rec, Unk_0210a098** grid, u8* buf,
                                   u16 size) {
    self->unk_2B4 = 0;
    self->unk_2B8 = 0;
    memset(buf, 0, size);

    for (int i = 0; i < 12; i++) {
        self->writeBits(buf, (u8)rec->unk_14[i], 8);
        self->writeBits(buf, (u8)rec->unk_20[i], 8);
    }

    self->writeBits(buf, rec->unk_00, 8);
    self->writeBits(buf, rec->unk_01, 1);
    self->writeBits(buf, rec->unk_02, 8);
    self->writeBits(buf, (u8)rec->unk_04, 2);
    self->writeBits(buf, (u8)rec->unk_08, 2);
    self->writeBits(buf, (u8)rec->unk_0C, 4);
    self->writeBits(buf, (u8)rec->unk_2C, 7);
    self->writeBits(buf, (u8)rec->unk_30, 4);
    self->writeBits(buf, (u8)rec->unk_34, 5);
    self->writeBits(buf, (u8)rec->unk_38, 5);
    self->writeBits(buf, (u8)rec->unk_3C, 6);
    self->writeBits(buf, (u8)rec->unk_38, 6);

    func_ov002_02128da8(self, buf, rec->unk_10);
    func_ov002_02128da8(self, buf, rec->unk_44);
    func_ov002_02128da8(self, buf, rec->unk_48);
    func_ov002_02128da8(self, buf, rec->unk_4C);

    self->writeBits(buf, rec->unk_50, 8);
    self->writeBits(buf, rec->unk_51, 8);
    self->writeBits(buf, rec->unk_52, 8);

    u8 count = 0;
    for (int i = 0; i < 127; i++) {
        if (grid[i] != NULL) {
            count++;
        }
    }
    rec->unk_03 = count;
    self->writeBits(buf, count, 7);

    for (int i = 0; i < 127; i++) {
        Unk_0210a098* p = grid[i];
        if (p != NULL) {
            s32 gx, gy, gz;
            func_ov002_02106cec(p, &gx, &gy, &gz);
            self->writeBits(buf, (u8)p->unk_00, 8);
            self->writeBits(buf, p->unk_9C, 2);
            self->writeBits(buf, (u8)gx, 6);
            self->writeBits(buf, (u8)gy, 6);
            self->writeBits(buf, (u8)gz, 6);
        }
    }

    return (self->unk_2B4 & 7) != 0 ? ((self->unk_2B4 >> 3) + 1) : (self->unk_2B4 >> 3);
}

extern "C" void func_ov002_021297f0(Unk_ov002_0212e778* self, Unk_02093828* rec, const u8* buf, u16 size,
                                    std::vector<u32>* out) {
    (void)size;
    func_ov002_021291ec(self, rec, buf);

    u8 id;
    u8 rot;
    for (int i = 0; i < rec->unk_03; i++) {
        id = (u8)self->readBits(buf, 8);
        rot = (u8)self->readBits(buf, 2);
        s32 gx = self->readBits(buf, 6);
        s32 gy = self->readBits(buf, 6);
        s32 gz = self->readBits(buf, 6);
        VecFx32 pos;
        pos.x = (fx32)((double)FX_Floor(FX_Mul((fx32)((double)(gx * FX32_ONE) + 0.5), 0x20000)) + 0.5);
        fx32 py = (fx32)((double)FX_Floor(FX_Mul((fx32)((double)(gy * FX32_ONE) + 0.5), 0x8000)) + 0.5) + 0x59a;
        pos.y = py + data_ov002_0212bd60[rec->unk_04];
        pos.z = (fx32)((double)FX_Floor(FX_Mul((fx32)((double)(gz * FX32_ONE) + 0.5), 0x20000)) + 0.5);
        Unk_0210a098* piece = new Unk_0210a098(id, &pos, rot);
        out->push_back((u32)piece);
    }

    data_020f35e0->func_0203dc64(0)->func_020578f0();
}

extern "C" void func_ov002_021291ec(Unk_ov002_0212e778* self, Unk_02093828* rec, const u8* buf) {
    self->unk_2B4 = 0;
    self->unk_2B8 = 0;

    for (int i = 0; i < 12; i++) {
        rec->unk_14[i] = (char)self->readBits(buf, 8);
        rec->unk_20[i] = (char)self->readBits(buf, 8);
    }

    rec->unk_00 = (u8)self->readBits(buf, 8);
    rec->unk_01 = (u8)self->readBits(buf, 1);
    rec->unk_02 = (u8)self->readBits(buf, 8);
    rec->unk_04 = (Unk_02093828_04)self->readBits(buf, 2);
    rec->unk_08 = (s32)self->readBits(buf, 2);
    rec->unk_0C = (s32)self->readBits(buf, 4);
    rec->unk_2C = self->readBits(buf, 7);
    rec->unk_30 = self->readBits(buf, 4);
    rec->unk_34 = self->readBits(buf, 5);
    rec->unk_38 = self->readBits(buf, 5);
    rec->unk_3C = self->readBits(buf, 6);
    rec->unk_40 = self->readBits(buf, 6);

    rec->unk_10 = (s32)func_ov002_02128c58(self, buf);
    rec->unk_44 = (s32)func_ov002_02128c58(self, buf);
    rec->unk_48 = (s32)func_ov002_02128c58(self, buf);
    rec->unk_4C = (s32)func_ov002_02128c58(self, buf);

    rec->unk_50 = (u8)self->readBits(buf, 8);
    rec->unk_51 = (u8)self->readBits(buf, 8);
    rec->unk_52 = (u8)self->readBits(buf, 8);
    rec->unk_03 = (u8)self->readBits(buf, 7);
}

extern "C" void func_ov002_02128f0c(Unk_ov002_0212e778* self, const std::string* dir, s32 pieceId, s32 y,
                                    std::vector<Unk_0212a500_Str>* files) {
    std::string base(*dir);
    Unk_ov002_0212e678_Piece* piece = data_ov002_0212e678->func_ov002_02126ee4(pieceId);
    if (y < 1 || piece->name2 == NULL) {
        if (piece->name1 != NULL) {
            base += std::string(piece->name1);
        } else {
            base += std::string(piece->name2);
        }
    } else {
        base += std::string(piece->name2);
    }

    std::string nsbmd = base + ".nsbmd";
    if (std::find(files->begin(), files->end(), nsbmd) == files->end()) {
        files->push_back(*reinterpret_cast<const Unk_0212a500_Str*>(&nsbmd));
        std::string low = base + "_low.nsbmd";
        std::string lowPath = "Graphics/" + low;
        if (data_020f5720->vf1(lowPath.c_str())) {
            files->push_back(*reinterpret_cast<const Unk_0212a500_Str*>(&low));
        }
    }

    if (piece->unk_30[0] != 0xff) {
        for (int i = 0; i < 4; i++) {
            func_ov002_02128f0c(self, dir, piece->unk_30[i], 0, files);
        }
    }
}

extern "C" void func_ov002_02128da8(Unk_ov002_0212e778* self, u8* buf, s32 val) {
    self->writeBits(buf, (u8)((val >> 24) & 0xff), 8);
    self->writeBits(buf, (u8)((val >> 16) & 0xff), 8);
    self->writeBits(buf, (u8)((val >> 8) & 0xff), 8);
    self->writeBits(buf, (u8)(val & 0xff), 8);
}

extern "C" u32 func_ov002_02128c58(Unk_ov002_0212e778* self, const u8* buf) {
    u32 val = self->readBits(buf, 8) << 24;
    val |= self->readBits(buf, 8) << 16;
    val |= self->readBits(buf, 8) << 8;
    val |= self->readBits(buf, 8);
    return val;
}
