// Overlay 2, 0x02128c58..0x0212b618 (.text), 0x0212bd60..0x0212bd6c (.rodata),
// 0x0212e0fc..0x0212e240 (.data), 0x0212e778..0x0212e780 (.bss): one translation unit.
//
// TrackLoader (track loader / bitstream serializer / asset list builder, singleton trackLoader).
#include <nitro/types.h>
#include <nitro/fx/fx.h>
#include <nitro/fx/fx_const.h>

#include <stdio.h>
#include <string.h>
#include <algorithm>
#include <string>
#include <vector>

#include "name_table.h"
#include "application.h"
#include "save_tables.h"
#include "lua_ref.h"
#include "lua_script.h"
#include "script_loader.h"
#include "file_system.h"

struct TrackPieceInfo {
    u8 unk_00[0x30];
    u8 comboParts[4];  // See src/overlay2/ov002_puzzle_test_result_screen.cpp (TrackPieceInfo): up to 4 combo part piece IDs (0xff = none). Was unk_30, then subPieceIds.
    char* name1;
    char* name2;
};

struct TrackPieceCatalog {
    TrackPieceInfo* getPiece(s32 pieceId);
};

extern TrackPieceCatalog* trackPieceCatalog;

#include <nitro/code32.h>

// EVIDENCE: TrackLoader adds it by rec->environment to each loaded piece's y. Was data_ov002_0212bd60.
static const fx32 pieceYOffsetByEnvironment[3] = { 0xcd, 0, 0 };

struct TrackPiece {
    s32 id;  // See src/overlay2/ov002_track_editor_pieces.cpp. Was unk_00.
    u8 unk_04[0x98];
    u8 rotation;  // See src/overlay2/ov002_track_editor_pieces.cpp. Was unk_9C.
    u8 unk_9D[0xc0 - 0x9d];

    TrackPiece(u32 id_, VecFx32* pos, int rot);
};

// EVIDENCE: a view of TrackPiece (src/overlay2/ov002_track_editor_pieces.cpp): id at 0, the collision model's name at 0x20 and
//   dupIndex at 0x24 are TrackPiece's; trackLoaderListFiles reads the race's pieces through it. Was
//   Unk_ov002_0212a500_Piece.
// REVISIT: a second view beside TrackPiece above only because the ROM's code reads these members as declared here.
struct TrackPieceView {
    s32 id;  // See TrackPiece::id. Was unk_00.
    u8 unk_04[0x1c];
    NameId<GraphicsNames> dupCollisionName;  // See TrackPiece::dupCollisionName ("%s%d_dup", the collision model's name). Was unk_20.
    u8 dupIndex;  // See TrackPiece::dupIndex. Was unk_24.

    u8 getDupIndex() const { return dupIndex; }  // EVIDENCE: returns dupIndex. Was getUnk24.
};

// EVIDENCE: an element of the file list trackLoaderListFiles / trackLoaderAddPieceFiles fill: a track file's path
//   under "graphics/" ("Tracks/<env>/<piece>.nsbmd", "_low.nsbmd", "%s.hzc", "_dup.hzc"); NetworkFileTransfer::enter
//   prefixes "graphics/" and sends each. Was Unk_0212a500_Str.
struct TrackFileName {
    std::string s;
    TrackFileName() {}
    TrackFileName(const char* fileName) : s(fileName) {}
};

static inline bool operator==(const TrackFileName& a, const TrackFileName& b) {
    return a.s == b.s;
}

static inline bool operator==(const TrackFileName& a, const std::string& b) {
    return a.s == b;
}

// EVIDENCE: reads a track script's "Track" table into a TrackInfo and TrackPieces (trackLoaderLoadTrack), packs
//   and unpacks a track to/from a bit stream (trackLoaderPack/Unpack: the header, then 8-bit id, 2-bit rotation and
//   6-bit grid x/y/z per piece) and lists a track's model files (trackLoaderListFiles). Was Unk_ov002_0212e778.
struct TrackLoader {
    u8 unk_000[0x2b4];
    u32 bitCount;  // EVIDENCE: readBits/writeBits add the bits they move; trackLoaderPack returns it in bytes. Was unk_2B4.
    u32 bitPos;  // EVIDENCE: the bit position in the buffer readBits/writeBits use. Was unk_2B8.

    u32 readBits(const u8* buf, u32 nBits) {
        bitCount += nBits;
        u32 val = 0;
        for (u32 i = 0; i < nBits; i++) {
            u32 bit = (buf[bitPos >> 3] & (1u << (bitPos & 7))) >> (bitPos & 7);
            val |= bit << i;
            bitPos++;
        }
        return val;
    }

    void writeBits(u8* buf, u8 val, u32 nBits) {
        bitCount += nBits;
        for (u32 i = 0; i < nBits; i++) {
            u8 bit = (val & (1 << i)) >> i;
            buf[bitPos >> 3] |= bit << (bitPos & 7);
            bitPos++;
        }
    }
};

extern "C" {
// EVIDENCE: the one TrackLoader (src/core/in_game_mode.cpp makes it). Was data_ov002_0212e778.
TrackLoader* trackLoader;

void trackPieceGetGridPos(TrackPiece* piece, s32* x, s32* y, s32* z);

void trackLoaderAddPieceFiles(TrackLoader* self, const std::string* dir, s32 pieceId, s32 y,
                         std::vector<TrackFileName>* files);
void trackLoaderUnpackInfo(TrackLoader* self, TrackInfo* rec, const u8* buf);
void trackLoaderWriteU32(TrackLoader* self, u8* buf, s32 val);
u32 trackLoaderReadU32(TrackLoader* self, const u8* buf);
}

// EVIDENCE: loads a track script's "Track" table: each "TrackPiece" (id, rotation, grid x/y/z) becomes a new
//   TrackPiece in out; "Environment", "TimeOfDay", "AuthorTime", "AuthorName", "LapCount" go to the TrackInfo.
//   Was func_ov002_0212a9d8.
extern "C" void trackLoaderLoadTrack(TrackLoader* self, TrackInfo* rec, const char* name,
                                    std::vector<u32>* out) {
    (void)self;
    LuaScriptPtr script = ScriptLoader::getInstance()->load(ScriptName(name));
    LuaRef track = script->getGlobal("Track");
    for (LuaRef key = track.first(); key.type != 0; key = track.next(key)) {
        LuaRef entry = track.get(key);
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
            pos.y = py + pieceYOffsetByEnvironment[rec->environment];
            pos.z = (fx32)((double)FX_Floor(FX_Mul(gz, 0x20000)) + 0.5);
            u32 piece = (u32)new TrackPiece(id, &pos, rot);
            out->push_back(piece);
        } else if (strncmp(typeStr, "Environment", 10) == 0) {
            rec->environment = (TrackEnvironment)(entry.getNumber(1) >> 12);
        } else if (strncmp(typeStr, "TimeOfDay", 8) == 0) {
            rec->timeOfDay = entry.getNumber(1) >> 12;
        } else if (strncmp(typeStr, "AuthorTime", 8) == 0) {
            rec->setAuthorTime(entry.getNumber(1));
        } else if (strncmp(typeStr, "AuthorName", 8) == 0) {
            snprintf(rec->authorName, 10, "%s", entry.getString(1));
            rec->authorName[11] = '\0';
        } else if (strncmp(typeStr, "LapCount", 8) == 0) {
            rec->lapCount = (u8)(entry.getNumber(1) >> 12);
        }
    }
    if (out != NULL) {
        application->getLayer(0)->sortVisuals();
    }
}

// EVIDENCE: lists the model files of the track "%s/%s/%d" (each TrackPiece's ".nsbmd"/"_low.nsbmd" under
//   "Tracks/<env>/") and of the given pieces (".hzc", "%s%s%d_dup.hzc"); NetworkFileTransfer sends them. Was
//   func_ov002_0212a500.
extern "C" void trackLoaderListFiles(TrackLoader* self, s32 trackNumber, const char* env, const char* mode,
                                    std::vector<TrackFileName>* files, u8 count, TrackPieceView** pieces,
                                    void* unused) {
    (void)unused;
    std::string dir("Tracks/");
    dir.append(env);
    dir.append("/");

    char buf[256];
    snprintf(buf, 256, "%s/%s/%d", env, mode, trackNumber);
    LuaScriptPtr script = ScriptLoader::getInstance()->load(ScriptName(buf));
    LuaRef track = script->getGlobal("Track");
    for (LuaRef key = track.first(); key.type != 0; key = track.next(key)) {
        LuaRef entry = track.get(key);
        if (strncmp(entry.getString(0), "TrackPiece", 10) == 0) {
            trackLoaderAddPieceFiles(self, &dir, entry.getNumber(1) >> 12, entry.getNumber(4) >> 12, files);
        }
    }

    for (int i = 0; i < count; i++) {
        snprintf(buf, 256, "%s.hzc", pieces[i]->dupCollisionName.c_str());
        TrackFileName hzc(buf);
        if (std::find(files->begin(), files->end(), hzc) == files->end()) {
            files->push_back(hzc);
        }
        // REVISIT: volatile read only to prevent copy-propagation so the scheduler emits
        // ldr r1, [r9, r7, lsl #2] before ldr r0, [pc, #488], matching the ROM.
        s32 pieceId = *(volatile s32*)&pieces[i]->id;
        TrackPieceInfo* piece = trackPieceCatalog->getPiece(pieceId);
        if (piece->comboParts[0] != 0xff) {
            for (int j = 0; j < 4; j++) {
                TrackPieceInfo* sub = trackPieceCatalog->getPiece(piece->comboParts[j]);
                snprintf(buf, 256, "%s%s%d_dup.hzc", dir.c_str(), sub->name1, pieces[i]->getDupIndex());
                TrackFileName dup(buf);
                if (std::find(files->begin(), files->end(), dup) == files->end()) {
                    files->push_back(dup);
                }
            }
        }
    }
}

extern "C" void func_ov002_0212a4fc(TrackLoader* self, void* grid, TrackInfo* rec) {
    (void)self;
    (void)grid;
    (void)rec;
}

// EVIDENCE: writes the TrackInfo and the grid's pieces (8-bit id, 2-bit rotation, 6-bit x/y/z) into buf; returns
//   its size in bytes (src/editor/track_editor.cpp gives it a 0x250-byte buffer). Was func_ov002_02129c60.
extern "C" u16 trackLoaderPack(TrackLoader* self, TrackInfo* rec, TrackPiece** grid, u8* buf,
                                   u16 size) {
    self->bitCount = 0;
    self->bitPos = 0;
    memset(buf, 0, size);

    for (int i = 0; i < 12; i++) {
        self->writeBits(buf, (u8)rec->trackName[i], 8);
        self->writeBits(buf, (u8)rec->authorName[i], 8);
    }

    self->writeBits(buf, rec->lapCount, 8);
    self->writeBits(buf, rec->isPlatform, 1);
    self->writeBits(buf, rec->authorRetries, 8);
    self->writeBits(buf, (u8)rec->environment, 2);
    self->writeBits(buf, (u8)rec->timeOfDay, 2);
    self->writeBits(buf, (u8)rec->difficulty, 4);
    self->writeBits(buf, (u8)rec->year, 7);
    self->writeBits(buf, (u8)rec->month, 4);
    self->writeBits(buf, (u8)rec->day, 5);
    self->writeBits(buf, (u8)rec->hour, 5);
    self->writeBits(buf, (u8)rec->minute, 6);
    self->writeBits(buf, (u8)rec->hour, 6);

    trackLoaderWriteU32(self, buf, rec->authorTime);
    trackLoaderWriteU32(self, buf, rec->goldTime);
    trackLoaderWriteU32(self, buf, rec->silverTime);
    trackLoaderWriteU32(self, buf, rec->bronzeTime);

    self->writeBits(buf, rec->goldRetries, 8);
    self->writeBits(buf, rec->silverRetries, 8);
    self->writeBits(buf, rec->bronzeRetries, 8);

    u8 count = 0;
    for (int i = 0; i < 127; i++) {
        if (grid[i] != NULL) {
            count++;
        }
    }
    rec->pieceCount = count;
    self->writeBits(buf, count, 7);

    for (int i = 0; i < 127; i++) {
        TrackPiece* piece = grid[i];
        if (piece != NULL) {
            s32 gx, gy, gz;
            trackPieceGetGridPos(piece, &gx, &gy, &gz);
            self->writeBits(buf, (u8)piece->id, 8);
            self->writeBits(buf, piece->rotation, 2);
            self->writeBits(buf, (u8)gx, 6);
            self->writeBits(buf, (u8)gy, 6);
            self->writeBits(buf, (u8)gz, 6);
        }
    }

    return (self->bitCount & 7) != 0 ? ((self->bitCount >> 3) + 1) : (self->bitCount >> 3);
}

// EVIDENCE: the reverse of trackLoaderPack: reads the TrackInfo, then pieceCount pieces into new TrackPieces.
//   Was func_ov002_021297f0.
extern "C" void trackLoaderUnpack(TrackLoader* self, TrackInfo* rec, const u8* buf, u16 size,
                                    std::vector<u32>* out) {
    (void)size;
    trackLoaderUnpackInfo(self, rec, buf);

    u8 id;
    u8 rot;
    for (int i = 0; i < rec->pieceCount; i++) {
        id = (u8)self->readBits(buf, 8);
        rot = (u8)self->readBits(buf, 2);
        s32 gx = self->readBits(buf, 6);
        s32 gy = self->readBits(buf, 6);
        s32 gz = self->readBits(buf, 6);
        VecFx32 pos;
        pos.x = (fx32)((double)FX_Floor(FX_Mul((fx32)((double)(gx * FX32_ONE) + 0.5), 0x20000)) + 0.5);
        fx32 py = (fx32)((double)FX_Floor(FX_Mul((fx32)((double)(gy * FX32_ONE) + 0.5), 0x8000)) + 0.5) + 0x59a;
        pos.y = py + pieceYOffsetByEnvironment[rec->environment];
        pos.z = (fx32)((double)FX_Floor(FX_Mul((fx32)((double)(gz * FX32_ONE) + 0.5), 0x20000)) + 0.5);
        TrackPiece* piece = new TrackPiece(id, &pos, rot);
        out->push_back((u32)piece);
    }

    application->getLayer(0)->sortVisuals();
}

// EVIDENCE: reads the TrackInfo part of a packed track (the fields trackLoaderPack writes, in order). Was
//   func_ov002_021291ec.
extern "C" void trackLoaderUnpackInfo(TrackLoader* self, TrackInfo* rec, const u8* buf) {
    self->bitCount = 0;
    self->bitPos = 0;

    for (int i = 0; i < 12; i++) {
        rec->trackName[i] = (char)self->readBits(buf, 8);
        rec->authorName[i] = (char)self->readBits(buf, 8);
    }

    rec->lapCount = (u8)self->readBits(buf, 8);
    rec->isPlatform = (u8)self->readBits(buf, 1);
    rec->authorRetries = (u8)self->readBits(buf, 8);
    rec->environment = (TrackEnvironment)self->readBits(buf, 2);
    rec->timeOfDay = (s32)self->readBits(buf, 2);
    rec->difficulty = (s32)self->readBits(buf, 4);
    rec->year = self->readBits(buf, 7);
    rec->month = self->readBits(buf, 4);
    rec->day = self->readBits(buf, 5);
    rec->hour = self->readBits(buf, 5);
    rec->minute = self->readBits(buf, 6);
    rec->second = self->readBits(buf, 6);

    rec->authorTime = (s32)trackLoaderReadU32(self, buf);
    rec->goldTime = (s32)trackLoaderReadU32(self, buf);
    rec->silverTime = (s32)trackLoaderReadU32(self, buf);
    rec->bronzeTime = (s32)trackLoaderReadU32(self, buf);

    rec->goldRetries = (u8)self->readBits(buf, 8);
    rec->silverRetries = (u8)self->readBits(buf, 8);
    rec->bronzeRetries = (u8)self->readBits(buf, 8);
    rec->pieceCount = (u8)self->readBits(buf, 7);
}

// EVIDENCE: adds a piece's "<dir><name>.nsbmd" (and "_low.nsbmd" if the file exists) to files, then its combo
//   parts'. Was func_ov002_02128f0c.
extern "C" void trackLoaderAddPieceFiles(TrackLoader* self, const std::string* dir, s32 pieceId, s32 y,
                                    std::vector<TrackFileName>* files) {
    std::string base(*dir);
    TrackPieceInfo* piece = trackPieceCatalog->getPiece(pieceId);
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
        files->push_back(*reinterpret_cast<const TrackFileName*>(&nsbmd));
        std::string low = base + "_low.nsbmd";
        std::string lowPath = "Graphics/" + low;
        if (fileSystem->exists(lowPath.c_str())) {
            files->push_back(*reinterpret_cast<const TrackFileName*>(&low));
        }
    }

    if (piece->comboParts[0] != 0xff) {
        for (int i = 0; i < 4; i++) {
            trackLoaderAddPieceFiles(self, dir, piece->comboParts[i], 0, files);
        }
    }
}

// EVIDENCE: writes val as four bytes, high first. Was func_ov002_02128da8.
extern "C" void trackLoaderWriteU32(TrackLoader* self, u8* buf, s32 val) {
    self->writeBits(buf, (u8)((val >> 24) & 0xff), 8);
    self->writeBits(buf, (u8)((val >> 16) & 0xff), 8);
    self->writeBits(buf, (u8)((val >> 8) & 0xff), 8);
    self->writeBits(buf, (u8)(val & 0xff), 8);
}

// EVIDENCE: reads four bytes, high first. Was func_ov002_02128c58.
extern "C" u32 trackLoaderReadU32(TrackLoader* self, const u8* buf) {
    u32 val = self->readBits(buf, 8) << 24;
    val |= self->readBits(buf, 8) << 16;
    val |= self->readBits(buf, 8) << 8;
    val |= self->readBits(buf, 8);
    return val;
}
