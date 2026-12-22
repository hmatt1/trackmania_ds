// 0x0209e1e4..0x0209f470 (.text), 0x020e1c74..0x020e1c84 (.data, the vtable): one translation unit, all ARM code.
//
// CarRecording (src/race/car_recording.h): a recording of the local player's car matrix. writeFrame writes a frame
// (a flag byte, then only what changed: rows 1 and 2 as 16-bit differences, the position as 16-bit differences or
// whole, two values of the car and a word made of four of its values), readFrame reads one back.
// The functions come in the reverse of their order here. Names are placeholders except where the code shows what
// a thing is.
#include <nitro.h>

#include <vector>

#include "car_recording.h"
#include "file_stream.h"
#include "file_system.h"
#include "player_manager.h"
#include "car_physics.h"

#include <nitro/code32.h>

// ---- what the unit uses from elsewhere ----

// REVISIT: src/race/recording_manager.cpp has the class; only what this file uses is declared.
struct CarRecording;
struct RecordingManager {
    u8* getSharedBuffer(CarRecording* recording);
};
extern RecordingManager* recordingManager;
extern u32 recordingBufferSize;

// REVISIT: src/race/race_state.cpp has more of the class; there is no header for it.
struct RaceTrack {
    u8 unk_0000[0x2498];
    u8 checkpointCount;  // See src/overlay2/ov002_track_editor.cpp. Was unk_2498.
    u8 unk_2499[0x24ac - 0x2499];
    u32 lapCount;  // See src/overlay2/ov002_track_editor.cpp. Was unk_24AC.
};
extern RaceTrack* raceTrack;

// REVISIT: a view of the player's car (overlay 2's PlayerCar, src/car/car_physics.h's PlayerCarView).
// EVIDENCE: a view of overlay 2's PlayerCar (wheelCompression, steering, bodyRoll). Was Unk_0209e1e4_Car.
struct PlayerCarWheelsView {
    u8 unk_000[0x244];
    s32 wheelCompression[4];  // See src/overlay2/ov002_player_car.cpp. Was unk_244.
    u8 unk_254[0x290 - 0x254];
    s32 steering;  // See src/overlay2/ov002_player_car.cpp. Was unk_290.
    u8 unk_294[0x2b8 - 0x294];
    s32 bodyRoll;  // See src/overlay2/ov002_player_car.cpp. Was unk_2B8.
};

extern "C" RowMtx43* getPlayerCarMatrix(PlayerView* self);

typedef FxVec3 V;

static inline V operator-(const V& a, const V& b) {
    return V(a.x - b.x, a.y - b.y, a.z - b.z);
}

// REVISIT: the two matrices are MtxFx43 in the header (src/car/car_physics.h, which has the rows' class, is too big to
// include there); the rows are read as the game's vector where its functions are used.
#define ROW(mtx, i) (*(V*)(mtx).m[i])

// ---- the unit ----

CarRecording::CarRecording()
    : frame(0), unk_0C(0), mode(0), running(0), unk_15(0), atEnd(0), fromFile(0), unk_18(0), steering(0), bodyRoll(0),
      wheelAngle(0), packedWheelCompressions(0), bufferNotOwned(0), buffer(0), position(0), dataSize(0), checkpointCount(0), lapCount(0), finishTime(0),
      bufferSize(recordingBufferSize), recordDetail(1) {}

CarRecording::~CarRecording() {
    if (!bufferNotOwned) {
        delete[] buffer;
    }
}

void CarRecording::rewind() {
    unk_0C = 0;
    frame = unk_0C;
    mode = 0;
    running = 0;
    atEnd = 0;
    if (!fromFile) {
        dataSize = position;
    }
    position = 0;
    MTX_Identity43(&packedMatrix);
    MTX_Identity43(&matrix);
    steering = 0;
    bodyRoll = 0;
    wheelAngle = 0;
    packedWheelCompressions = 0;
}

void CarRecording::resume() {
    running = 1;
    if (!fromFile) {
        finishTime = 0;
    }
}

void CarRecording::pause() {
    running = 0;
}

void CarRecording::begin(s32 mode_, u8* buf, u32 size) {
    this->mode = mode_;
    unk_0C = 0;
    frame = unk_0C;
    steering = 0;
    bodyRoll = 0;
    position = 0;
    MTX_Identity43(&packedMatrix);
    atEnd = 0;
    if (this->mode == 1) {
        running = 1;
        MTX_Identity43(&matrix);
        return;
    }
    if (buf == 0) {
        buffer = recordingManager->getSharedBuffer(this);
        bufferSize = recordingBufferSize;
    } else {
        buffer = buf;
        bufferSize = size;
    }
    bufferNotOwned = 1;
    lapCount = raceTrack->lapCount;
    checkpointCount = raceTrack->checkpointCount;
    checkpointTimes.clear();
    checkpointTimes.resize(checkpointCount * lapCount);
}

void CarRecording::stepFrame() {
    if (!running) {
        return;
    }
    if (mode == 0) {
        writeFrame();
    } else {
        readFrame();
    }
    frame++;
}

// REVISIT: an inline function, not a macro: with a macro the second test of d2.x reuses the first one's register,
// and the ROM loads it again.
static inline s32 absS32(s32 x) {
    return x < 0 ? -x : x;
}

// REVISIT: no local for the pointer: with one, three registers of the block are permuted.
#define CAR ((PlayerCarWheelsView*)player->car)

void CarRecording::writeFrame() {
    PlayerView* player = playerManagerGetLocalPlayer(playerManager);
    if (buffer == 0) {
        return;
    }
    if (position + 0x30 >= bufferSize) {
        return;
    }
    RowMtx43* carMatrix = getPlayerCarMatrix(player);
    RowMtx43* packed = (RowMtx43*)&packedMatrix;
    u32 flags = 0;
    V upDelta = carMatrix->row1 - packed->row1;
    if (VEC_Mag(&upDelta) > 0xf) {
        flags |= 1;
    }
    V forwardDelta = carMatrix->row2 - packed->row2;
    if (VEC_Mag(&forwardDelta) > 0xf) {
        flags |= 2;
    }
    V moveDelta = carMatrix->row3 - packed->row3;
    BOOL moved = FALSE;
    if (VEC_Mag(&moveDelta) > 0xf) {
        moved = TRUE;
    }
    s32 curSteering = 0;
    s32 curBodyRoll = 0;
    if (recordDetail) {
        curSteering = CAR->steering >> 6;
        if (steering != curSteering) {
            flags |= 0x40;
        }
        curBodyRoll = CAR->bodyRoll >> 3;
        if (curBodyRoll < -0x7f) {
            curBodyRoll = -0x7f;
        }
        if (curBodyRoll > 0x7f) {
            curBodyRoll = 0x7f;
        }
        if (bodyRoll != curBodyRoll) {
            flags |= 4;
        }
        u32 w = 0;
        for (int i = 0; i < 4; i++) {
            s32 compression = CAR->wheelCompression[i] >> 1;
            if (compression > 0xff) {
                compression = 0xff;
            }
            w |= compression << (i * 8);
        }
        if (w != packedWheelCompressions) {
            packedWheelCompressions = w;
            flags |= 0x80;
        }
    }
    u8* head = &buffer[position];
    position++;
    if (flags & 1) {
        buffer[position] = upDelta.x;
        buffer[position + 1] = (upDelta.x & 0xffff) >> 8;
        buffer[position + 2] = upDelta.y;
        buffer[position + 3] = (upDelta.y & 0xffff) >> 8;
        buffer[position + 4] = upDelta.z;
        buffer[position + 5] = (upDelta.z & 0xffff) >> 8;
        position += 6;
        packedMatrix.m[1][0] += upDelta.x;
        packedMatrix.m[1][1] += upDelta.y;
        packedMatrix.m[1][2] += upDelta.z;
    }
    if (flags & 2) {
        buffer[position] = forwardDelta.x;
        buffer[position + 1] = (forwardDelta.x & 0xffff) >> 8;
        buffer[position + 2] = forwardDelta.y;
        buffer[position + 3] = (forwardDelta.y & 0xffff) >> 8;
        buffer[position + 4] = forwardDelta.z;
        buffer[position + 5] = (forwardDelta.z & 0xffff) >> 8;
        position += 6;
        packedMatrix.m[2][0] += forwardDelta.x;
        packedMatrix.m[2][1] += forwardDelta.y;
        packedMatrix.m[2][2] += forwardDelta.z;
    }
    if (moved) {
        if (absS32(moveDelta.x) < 0x7fff && absS32(moveDelta.y) == 0 && absS32(moveDelta.z) < 0x7fff) {
            flags |= 8;
            buffer[position] = moveDelta.x;
            buffer[position + 1] = moveDelta.x >> 8;
            buffer[position + 2] = moveDelta.z;
            buffer[position + 3] = moveDelta.z >> 8;
            position += 4;
            packedMatrix.m[3][0] += moveDelta.x;
            packedMatrix.m[3][2] += moveDelta.z;
        } else if (absS32(moveDelta.x) < 0x7fff && absS32(moveDelta.y) < 0x7fff && absS32(moveDelta.z) < 0x7fff) {
            flags |= 0x10;
            buffer[position] = moveDelta.x;
            buffer[position + 1] = moveDelta.x >> 8;
            buffer[position + 2] = moveDelta.y;
            buffer[position + 3] = moveDelta.y >> 8;
            buffer[position + 4] = moveDelta.z;
            buffer[position + 5] = moveDelta.z >> 8;
            position += 6;
            packedMatrix.m[3][0] += moveDelta.x;
            packedMatrix.m[3][1] += moveDelta.y;
            packedMatrix.m[3][2] += moveDelta.z;
        } else {
            flags |= 0x20;
            buffer[position] = carMatrix->row3.x;
            buffer[position + 1] = carMatrix->row3.x >> 8;
            buffer[position + 2] = carMatrix->row3.x >> 16;
            buffer[position + 3] = carMatrix->row3.x >> 24;
            buffer[position + 4] = carMatrix->row3.y;
            buffer[position + 5] = carMatrix->row3.y >> 8;
            buffer[position + 6] = carMatrix->row3.y >> 16;
            buffer[position + 7] = carMatrix->row3.y >> 24;
            buffer[position + 8] = carMatrix->row3.z;
            buffer[position + 9] = carMatrix->row3.z >> 8;
            buffer[position + 10] = carMatrix->row3.z >> 16;
            buffer[position + 11] = carMatrix->row3.z >> 24;
            position += 12;
            packedMatrix.m[3][0] = carMatrix->row3.x;
            packedMatrix.m[3][1] = carMatrix->row3.y;
            packedMatrix.m[3][2] = carMatrix->row3.z;
        }
    }
    if (flags & 0x40) {
        buffer[position] = curSteering;
        position++;
        steering = curSteering;
    }
    if (flags & 4) {
        buffer[position] = curBodyRoll;
        position++;
        bodyRoll = curBodyRoll;
    }
    if (flags & 0x80) {
        buffer[position] = packedWheelCompressions;
        buffer[position + 1] = packedWheelCompressions >> 8;
        buffer[position + 2] = packedWheelCompressions >> 16;
        buffer[position + 3] = packedWheelCompressions >> 24;
        position += 4;
    }
    *head = flags;
}

// NitroSDK's VEC_CrossProduct as an inline function (the SDK's is a call; the game's vector class's cross loads in
// another order).
static inline void crossProduct(const VecFx32* a, const VecFx32* b, VecFx32* axb) {
    fx32 x, y, z;
    x = (fx32)(((fx64)a->y * b->z - (fx64)a->z * b->y + (1 << (FX64_SHIFT - 1))) >> FX32_SHIFT);
    y = (fx32)(((fx64)a->z * b->x - (fx64)a->x * b->z + (1 << (FX64_SHIFT - 1))) >> FX32_SHIFT);
    z = (fx32)(((fx64)a->x * b->y - (fx64)a->y * b->x + (1 << (FX64_SHIFT - 1))) >> FX32_SHIFT);
    axb->x = x;
    axb->y = y;
    axb->z = z;
}

void CarRecording::readFrame() {
    if (position >= dataSize) {
        atEnd = 1;
        return;
    }
    u32 flags = buffer[position];
    position++;
    if (flags & 1) {
        const u8* data = buffer + position;
        s32 x = data[0] | (data[1] << 8);
        s32 y = data[2] | (data[3] << 8);
        s32 z = data[4] | (data[5] << 8);
        if (x & 0x8000) {
            x |= 0xffff0000;
        }
        if (y & 0x8000) {
            y |= 0xffff0000;
        }
        if (z & 0x8000) {
            z |= 0xffff0000;
        }
        position += 6;
        packedMatrix.m[1][0] += x;
        packedMatrix.m[1][1] += y;
        packedMatrix.m[1][2] += z;
    }
    if (flags & 2) {
        const u8* data = buffer + position;
        s32 x = data[0] | (data[1] << 8);
        s32 y = data[2] | (data[3] << 8);
        s32 z = data[4] | (data[5] << 8);
        if (x & 0x8000) {
            x |= 0xffff0000;
        }
        if (y & 0x8000) {
            y |= 0xffff0000;
        }
        if (z & 0x8000) {
            z |= 0xffff0000;
        }
        position += 6;
        packedMatrix.m[2][0] += x;
        packedMatrix.m[2][1] += y;
        packedMatrix.m[2][2] += z;
    }
    if (flags & 8) {
        const u8* data = buffer + position;
        s32 x = data[0] | (data[1] << 8);
        s32 z = data[2] | (data[3] << 8);
        if (x & 0x8000) {
            x |= 0xffff0000;
        }
        if (z & 0x8000) {
            z |= 0xffff0000;
        }
        position += 4;
        packedMatrix.m[3][0] += x;
        packedMatrix.m[3][2] += z;
    } else if (flags & 0x10) {
        const u8* data = buffer + position;
        s32 x = data[0] | (data[1] << 8);
        s32 y = data[2] | (data[3] << 8);
        s32 z = data[4] | (data[5] << 8);
        if (x & 0x8000) {
            x |= 0xffff0000;
        }
        if (y & 0x8000) {
            y |= 0xffff0000;
        }
        if (z & 0x8000) {
            z |= 0xffff0000;
        }
        position += 6;
        packedMatrix.m[3][0] += x;
        packedMatrix.m[3][1] += y;
        packedMatrix.m[3][2] += z;
    } else if (flags & 0x20) {
        const u8* data = buffer + position;
        s32 x = data[0] | (data[1] << 8) | (data[2] << 16) | (data[3] << 24);
        s32 y = data[4] | (data[5] << 8) | (data[6] << 16) | (data[7] << 24);
        s32 z = data[8] | (data[9] << 8) | (data[10] << 16) | (data[11] << 24);
        position += 12;
        packedMatrix.m[3][0] = x;
        packedMatrix.m[3][1] = y;
        packedMatrix.m[3][2] = z;
    }
    if (flags & 0x38) {
        wheelAngle -= 0x800;
        if (wheelAngle < 0) {
            wheelAngle += 0x6488;
        }
    }
    if (flags & 0x40) {
        u8 steeringByte = buffer[position];
        position++;
        steering = steeringByte << 6;
        if (steeringByte & 0x80) {
            steering |= 0xffffc000;
        }
    }
    if (flags & 4) {
        u8 rollByte = buffer[position];
        position++;
        bodyRoll = rollByte << 3;
        if (rollByte & 0x80) {
            bodyRoll |= 0xfffff800;
        }
    }
    if (flags & 0x80) {
        const u8* data = buffer + position;
        packedWheelCompressions = data[0] | (data[1] << 8) | (data[2] << 16) | (data[3] << 24);
        position += 4;
    }
    MI_CpuCopyFast(&packedMatrix, &matrix, sizeof(MtxFx43));
    ROW(matrix, 1).normalize();
    ROW(matrix, 2).normalize();
    crossProduct((VecFx32*)matrix.m[1], (VecFx32*)matrix.m[2], (VecFx32*)matrix.m[0]);
    ROW(matrix, 0).normalize();
}

void CarRecording::func_0209e46c() {}

void CarRecording::loadFile(const char* path) {
    FileStream* file = fileSystem->open(path, 1);
    if (file != 0 && file->isOpen()) {
        file->unk_08 = 0;
        s32 version = 0;
        u32 size = 0;
        file->read(&version, 4);
        if (version == 4) {
            file->read(&finishTime, 4);
            file->read(&size, 4);
            file->read(&lapCount, 4);
            file->read(&checkpointCount, 4);
            if (lapCount != 0 && checkpointCount != 0) {
                checkpointTimes.clear();
                checkpointTimes.resize(lapCount * checkpointCount);
                file->read(&checkpointTimes[0], checkpointTimes.size() * 4);
            }
            delete[] buffer;
            buffer = new u8[size];
            file->read(buffer, size);
            position = 0;
            dataSize = size;
            fromFile = 1;
        }
        file->close();
    }
    delete file;
}

u32 CarRecording::getCheckpointTime(u32 checkpoint, u32 lap) {
    if (checkpoint == checkpointCount - 1 && lap != 0) {
        lap--;
    }
    u32 i = lap * checkpointCount + checkpoint;
    if (i < checkpointTimes.size()) {
        return checkpointTimes[i];
    }
    return 0;
}

void CarRecording::setCheckpointTime(u32 checkpoint, u32 lap, u32 time) {
    if (checkpoint == checkpointCount - 1 && lap != 0) {
        lap--;
    }
    u32 i = lap * checkpointCount + checkpoint;
    if (i < checkpointTimes.size()) {
        checkpointTimes[i] = time;
    }
}
