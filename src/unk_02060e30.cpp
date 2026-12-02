// 0x02060e30..0x02063748 (.text), 0x020d3880..0x020d3890 (.init), 0x020db5fc..0x020db600 (.ctor),
// 0x020ded30..0x020dee88 (.data), DTCM 0x027e050c..0x027e088c (.bss): one translation unit, Thumb.
// REVISIT: the ROM has 8 zero bytes after this object's string pool (0x020dee88..0x020dee90) that it does not make;
// they are left to the next object's range. Padding, or this object's data?
//
// The sound object behind data_020f35d8: NitroSystem's sound archive, heap and players, with the names of the
// archive's sequences, sequence archives, streams and wave archives (four vectors of name and number, and one of
// the sequence archives' sequences), and a pool of 32 play slots in DTCM (two lists: free and playing). Each play
// is a slot id (serial, slot, type) that the other functions take. The interface Unk_020f35d8 has all its slots
// pure; Unk_020dee2c_T under it keeps data_020f35d8 pointing at the one object, as Unk_020de750_T does for the
// backup object (src/unk_0205cc9c.cpp). The object's functions come in the reverse of their order here, then the
// copies of the inline functions and templates they need.
// Names are placeholders: an address, a vtable slot or an offset, nothing about what a thing is for.
#include <nitro.h>
#include <vector>

#include "unk_020069b8.h"

#define Unk_MIN(a, b) ((a) < (b) ? (a) : (b))
#define Unk_MAX(a, b) ((a) > (b) ? (a) : (b))


// ---- NitroSystem sound (nnsys/snd), the parts used here ----

struct NNSSndHandle {
    void* player;
};
struct NNSSndStrmHandle {
    void* player;
};
static inline BOOL NNS_SndHandleIsValid(const NNSSndHandle* handle) { return handle->player != NULL; }
static inline BOOL NNS_SndStrmHandleIsValid(const NNSSndStrmHandle* handle) { return handle->player != NULL; }
typedef struct NNSSndWaveOut* NNSSndWaveOutHandle;
typedef struct NNSSndHeap* NNSSndHeapHandle;
struct NNSSndArc;

struct NNSSndArcSeqInfo {
    u32 fileId;
    u16 bankNo;
    u8 volume;
    u8 channelPrio;
    u8 playerPrio;
    u8 playerNo;
    u16 reserved;
};
struct NNSSndArcSeqArcInfo {
    u32 fileId;
};
struct NNSSndArcBankInfo {
    u32 fileId;
    u16 waveArcNo[4];
};
struct NNSSndArcWaveArcInfo {
    u32 fileId : 24;
    u32 flags : 8;
};
struct NNSSndArcPlayerInfo {
    u8 seqMax;
    u8 padding;
    u16 allocChBitFlag;
    u32 heapSize;
};
struct NNSSndArcStrmInfo {
    u32 fileId;
    u8 volume;
    u8 playerPrio;
    u8 playerNo;
    u8 reserved[5];
};
struct NNSSndArcStrmPlayerInfo {
    u8 numChannels;
    u8 reserved;
    u8 chNoList[2];
};
struct NNSSndSeqParam {
    u16 bankNo;
};
// A sequence archive's table entry (12 bytes): the sequence's offset, then its parameters.
struct Unk_02060e30_SeqArcSeq {
    u32 unk_00;
    u16 bankNo;
    u8 unk_06[6];
};
struct Unk_02060e30_SeqArc {
    u8 unk_00[0x1c];
    u32 count;
    Unk_02060e30_SeqArcSeq seqs[1];
};

extern "C" {
void NNS_SndInit(void);
void NNS_SndMain(void);
BOOL NNS_SndUpdateDriverInfo(void);
NNSSndHeapHandle NNS_SndHeapCreate(void* startAddress, u32 size);
void NNS_SndHeapDestroy(NNSSndHeapHandle heap);
void NNS_SndHeapClear(NNSSndHeapHandle heap);
int NNS_SndHeapSaveState(NNSSndHeapHandle heap);
void NNS_SndHeapLoadState(NNSSndHeapHandle heap, int level);
u32 NNS_SndHeapGetSize(NNSSndHeapHandle heap);
u32 NNS_SndHeapGetFreeSize(NNSSndHeapHandle heap);
BOOL NNS_SndCaptureStartOutputEffect(void* buffer_p, u32 bufSize, int type);
void NNS_SndCaptureStopOutputEffect(void);
void NNS_SndCaptureChangeOutputEffect(int type);
void NNS_SndPlayerStopSeq(NNSSndHandle* handle, int fadeFrame);
void NNS_SndPlayerPause(NNSSndHandle* handle, BOOL flag);
void NNS_SndPlayerSetTempoRatio(NNSSndHandle* handle, int ratio);
void NNS_SndPlayerMoveVolume(NNSSndHandle* handle, int targetVolume, int frames);
void NNS_SndPlayerSetPlayerPriority(NNSSndHandle* handle, int priority);
void NNS_SndPlayerSetTrackVolume(NNSSndHandle* handle, u16 trackBitMask, int volume);
void NNS_SndPlayerSetTrackPitch(NNSSndHandle* handle, u16 trackBitMask, int pitch);
void NNS_SndPlayerSetTrackPan(NNSSndHandle* handle, u16 trackBitMask, int pan);
BOOL NNS_SndPlayerReadDriverPlayerInfo(NNSSndHandle* handle, SNDPlayerInfo* info);
BOOL NNS_SndPlayerReadDriverTrackInfo(NNSSndHandle* handle, int trackNo, SNDTrackInfo* info);
void NNS_SndHandleInit(NNSSndHandle* handle);
void NNS_SndHandleReleaseSeq(NNSSndHandle* handle);
void NNS_SndArcInitOnMemory(NNSSndArc* arc, void* data);
BOOL NNS_SndArcInitWithResult(NNSSndArc* arc, const char* filePath, NNSSndHeapHandle heap, BOOL symbolLoadFlag);
const NNSSndSeqParam* NNS_SndArcGetSeqParam(int seqNo);
const NNSSndArcSeqInfo* NNS_SndArcGetSeqInfo(int seqNo);
const NNSSndArcSeqArcInfo* NNS_SndArcGetSeqArcInfo(int seqNo);
const NNSSndArcBankInfo* NNS_SndArcGetBankInfo(int bankNo);
const NNSSndArcWaveArcInfo* NNS_SndArcGetWaveArcInfo(int waveArcNo);
const NNSSndArcStrmInfo* NNS_SndArcGetStrmInfo(int strmNo);
const NNSSndArcPlayerInfo* NNS_SndArcGetPlayerInfo(int playerNo);
const NNSSndArcStrmPlayerInfo* NNS_SndArcGetStrmPlayerInfo(int playerNo);
u32 NNS_SndArcGetSeqCount(void);
u32 NNS_SndArcGetSeqArcCount(void);
u32 NNS_SndArcGetBankCount(void);
u32 NNS_SndArcGetWaveArcCount(void);
u32 NNS_SndArcGetStrmCount(void);
u32 NNS_SndArcGetSeqArcSeqCount(int seqArcNo);
u32 NNS_SndArcGetFileSize(u32 fileId);
void* NNS_SndArcGetFileAddress(u32 fileId);
const char* NNS_SndArcGetSeqSymbol(int seqNo);
const char* NNS_SndArcGetSeqArcSymbol(int seqArcNo);
const char* NNS_SndArcGetStrmSymbol(int strmNo);
const char* NNS_SndArcGetWaveArcSymbol(int waveArcNo);
const char* NNS_SndArcGetSeqArcIdxSymbol(int seqArcNo, int index);
BOOL NNS_SndArcLoadSeq(int seqNo, NNSSndHeapHandle heap);
BOOL NNS_SndArcLoadSeqArc(int seqArcNo, NNSSndHeapHandle heap);
BOOL NNS_SndArcLoadBank(int bankNo, NNSSndHeapHandle heap);
BOOL NNS_SndArcPlayerSetup(NNSSndHeapHandle heap);
BOOL NNS_SndArcPlayerStartSeq(NNSSndHandle* handle, int seqNo);
BOOL NNS_SndArcPlayerStartSeqArc(NNSSndHandle* handle, int seqArcNo, int index);
void NNS_SndArcStrmInit(u32 threadPrio, NNSSndHeapHandle heap);
BOOL NNS_SndArcStrmSetupPlayer(NNSSndHeapHandle heap);
BOOL NNS_SndArcStrmStart(NNSSndStrmHandle* handle, int strmNo, u32 offset);
void NNS_SndArcStrmStop(NNSSndStrmHandle* handle, int fadeFrame);
void NNS_SndArcStrmMoveVolume(NNSSndStrmHandle* handle, int volume, int frames);
void NNS_SndArcStrmSetChannelVolume(NNSSndStrmHandle* handle, int chNo, int volume);
void NNS_SndArcStrmSetChannelPan(NNSSndStrmHandle* handle, int chNo, int pan);
u32 NNS_SndArcStrmGetCurrentPlayingPos(NNSSndStrmHandle* handle);
void NNS_SndStrmHandleInit(NNSSndStrmHandle* handle);
NNSSndWaveOutHandle NNS_SndWaveOutAllocChannel(int chNo);
void NNS_SndWaveOutFreeChannel(NNSSndWaveOutHandle handle);
BOOL NNS_SndWaveOutStart(NNSSndWaveOutHandle handle, int format, const void* dataaddr, BOOL loopFlag,
                         int loopStartSample, int samples, int sampleRate, int volume, int speed, int pan);
void NNS_SndWaveOutStop(NNSSndWaveOutHandle handle);
void NNS_SndWaveOutSetVolume(NNSSndWaveOutHandle handle, int volume);
void NNS_SndWaveOutSetSpeed(NNSSndWaveOutHandle handle, int speed);
void NNS_SndWaveOutSetPan(NNSSndWaveOutHandle handle, int pan);
BOOL NNS_SndWaveOutIsPlaying(NNSSndWaveOutHandle handle);
}

// Seconds (fx32) to frames: * 60, rounded.
static inline int Unk_02060e30_frames(fx32 t) {
    return FX_Whole(FX_MulInline(t, FX32_CONST(60)));
}

// ---- the play slots ----

// A play's id: a serial number, its slot in the pool and the kind of play (1 sequence of an archive, 2 sequence,
// 3 stream, 5 wave).
struct Unk_02060e30_Id {
    s32 serial : 20;
    s32 slot : 8;
    s32 type : 4;

    bool operator==(const Unk_02060e30_Id& o) const { return *(u32*)this == *(u32*)&o; }
};

// A play slot (0x1c bytes): its links in the pool's lists, then the play.
struct Unk_027e050c_E {
    u32 next;
    u32 prev;
    Unk_02060e30_Id unk_00;
    union {
        NNSSndHandle seq;
        NNSSndStrmHandle strm;
        NNSSndWaveOutHandle wave;
    } unk_04;
    s8 unk_08;  // volume set
    s8 unk_09;  // volume wanted
    s8 unk_0A;  // pan set
    s8 unk_0B;  // pan wanted
    s32 unk_0C_0 : 1;  // paused
    s32 unk_0C_1 : 1;  // stopping
    u32 unk_10;  // the frame it started on
};

// ---- Unk_020dee2c_T (vtable 0x020dee2c): keeps data_020f35d8 pointing at the object while it lives ----
// REVISIT: defined before the pool's template (and the pool's func_02062f64/func_02062fb8 declared first in it) only
// because that gives the ROM's order of the template copies (the base's D1 after the pool's first members, those two
// after the vectors' copies); where the original had them is not known.

struct Unk_020f35d8;
extern Unk_020f35d8* data_020f35d8;

template <class T>
struct Unk_020dee2c_T {
    Unk_020dee2c_T() { data_020f35d8 = (T*)this; }
    virtual ~Unk_020dee2c_T() { data_020f35d8 = 0; }
};

// A pool of N slots in two lists, slot 0 heading the free ones and slot 1 the used ones.
template <class T, int N>
struct Unk_027e050c_T {
    T nodes[N];

    BOOL func_02062f64(u32 i);
    BOOL func_02062fb8(u32 list, u32 i);
    Unk_027e050c_T();
    BOOL func_02062b80();
    BOOL func_02062b9c(u32 list, u32 i);
    u32 func_02062bc0(u32 i);
    BOOL func_02062bc8(u32 i);
};

template <class T, int N>
Unk_027e050c_T<T, N>::Unk_027e050c_T() {
    T& used = nodes[1];
    used.prev = 1;
    used.next = used.prev;
    for (u32 i = 2; i < N; i++) {
        nodes[i].next = i + 1;
        nodes[i].prev = i - 1;
    }
    nodes[0].next = 2;
    nodes[0].prev = N - 1;
    nodes[2].prev = 0;
    nodes[N - 1].next = 0;
}

template <class T, int N>
BOOL Unk_027e050c_T<T, N>::func_02062b80() {
    if (func_02062bc8(0) == 0) {
        return TRUE;
    }
    return FALSE;
}

template <class T, int N>
BOOL Unk_027e050c_T<T, N>::func_02062b9c(u32 list, u32 i) {
    if (func_02062f64(i)) {
        return func_02062fb8(list, i);
    }
    return FALSE;
}

template <class T, int N>
u32 Unk_027e050c_T<T, N>::func_02062bc0(u32 i) {
    return nodes[i].next;
}

template <class T, int N>
BOOL Unk_027e050c_T<T, N>::func_02062bc8(u32 i) {
    if (i == nodes[i].next) {
        return TRUE;
    }
    return FALSE;
}

template <class T, int N>
BOOL Unk_027e050c_T<T, N>::func_02062f64(u32 i) {
    if (i < 2) {
        return FALSE;
    }
    if (i >= N) {
        return FALSE;
    }
    u32 prev = nodes[i].prev;
    u32 next = nodes[i].next;
    if (prev >= N || next >= N) {
        return FALSE;
    }
    nodes[prev].next = next;
    nodes[next].prev = prev;
    nodes[i].prev = N;
    nodes[i].next = nodes[i].prev;
    return TRUE;
}

template <class T, int N>
BOOL Unk_027e050c_T<T, N>::func_02062fb8(u32 list, u32 i) {
    if (nodes[i].next != N) {
        return FALSE;
    }
    if (nodes[i].prev != N) {
        return FALSE;
    }
    nodes[nodes[list].next].prev = i;
    nodes[i].next = nodes[list].next;
    nodes[i].prev = list;
    nodes[list].next = i;
    return TRUE;
}

typedef Unk_027e050c_T<Unk_027e050c_E, 32> Unk_027e050c;

#include <nitro/dtcm_begin.h>
Unk_027e050c data_027e050c;
#include <nitro/dtcm_end.h>

// ---- the names ----

typedef Unk_020069b8_T<Unk_020f360c> Unk_02060e30_Name;

// A number in the archive.
struct Unk_02060e30_No {
    u32 unk_00;
};

// A sequence of a sequence archive: the archive's and the sequence's numbers, and the heap level it was loaded at.
struct Unk_02060e30_Seq {
    s16 unk_00;
    s16 unk_02;
    s32 unk_04;
};

// A name and its number in the archive (8 bytes).
struct Unk_02060e30_E8 {
    Unk_02060e30_Name unk_00;
    Unk_02060e30_No unk_04;
    Unk_02060e30_E8(const Unk_02060e30_Name& name, Unk_02060e30_No no) : unk_00(name), unk_04(no) {}
};

// A sequence archive's sequence by name (12 bytes).
struct Unk_02060e30_E12 {
    Unk_02060e30_Name unk_00;
    Unk_02060e30_Seq unk_04;
    Unk_02060e30_E12(const Unk_02060e30_Name& name, Unk_02060e30_Seq seq) : unk_00(name), unk_04(seq) {}
};


// ---- Unk_020f35d8 (vtable 0x020dedb0), on Unk_020dee2c_T (above) ----

struct Unk_020f35d8 : Unk_020dee2c_T<Unk_020f35d8> {
    virtual BOOL vf2(const char* path, u32 size) = 0;
    virtual BOOL vf3(void* data, u32 size) = 0;
    virtual void vf4() = 0;
    virtual void vf5(const Unk_02060e30_Name& name) = 0;
    virtual void vf6() = 0;
    virtual void vf7() = 0;
    virtual u32 vf8(const Unk_02060e30_Name& name) = 0;
    virtual u32 vf9(const Unk_02060e30_Name& name, u8 b, int fade) = 0;
    virtual u32 vf10(const Unk_02060e30_Name& name, int fade) = 0;
    virtual u32 vf11(const Unk_02060e30_Name& name, u32 index) = 0;
    virtual void vf12(u32 h, int fade) = 0;
    virtual void vf13(int fade) = 0;
    virtual void vf14() = 0;
    virtual void vf15() = 0;
    virtual void vf16(u32 h, int pan) = 0;
    virtual void vf17(u32 h, int volume) = 0;
    virtual void vf18(u32 h, int pitch) = 0;
    virtual void vf19(u32 h, int tempo) = 0;
    virtual BOOL vf20(u32 h) = 0;
    virtual BOOL vf21(u32 h) = 0;
    virtual u32 vf22() = 0;
    virtual void vf23(int type) = 0;
    virtual int vf24() = 0;
    virtual void vf25(int v) = 0;
    virtual int vf26() = 0;
    virtual void vf27(int v) = 0;
    virtual int vf28() = 0;
};

// The index of the entry with the name, or the vector's size.
template <class T>
static inline u32 Unk_02060e30_find(std::vector<T>& v, const Unk_02060e30_Name& name) {
    for (u32 i = 0; i < v.size(); i++) {
        if (v[i].unk_00 == name) {
            return i;
        }
    }
    return v.size();
}

// ---- Unk_020ded30 (vtable 0x020ded30) ----

struct Unk_020ded30 : Unk_020f35d8 {
    void* unk_04;  // the heap's memory
    void* unk_08;  // the capture buffer
    u8 unk_0C[0x90];  // the sound archive (NNSSndArc)
    NNSSndHeapHandle unk_9C;
    int unk_A0;  // the output effect
    u32 unk_A4;
    int unk_A8;  // the heap level
    u32 unk_AC;  // the next serial number
    int unk_B0;
    int unk_B4;
    int unk_B8;  // the stream playing
    u32 unk_BC;  // where it stopped
    Unk_02060e30_Id unk_C0;  // no play
    u8 unk_C4;
    u8 unk_C5;
    u8 unk_C6;
    u8 unk_C7;
    u8* unk_C8;
    int unk_CC;
    std::vector<Unk_02060e30_E8> unk_D0;
    std::vector<Unk_02060e30_E8> unk_DC;
    std::vector<Unk_02060e30_E8> unk_E8;
    std::vector<Unk_02060e30_E8> unk_F4;
    std::vector<Unk_02060e30_E12> unk_100;
    u8 unk_10C;
    u32 unk_110;

    Unk_020ded30();
    virtual ~Unk_020ded30();
    virtual BOOL vf2(const char* path, u32 size);
    virtual BOOL vf3(void* data, u32 size);
    virtual void vf4();
    virtual void vf5(const Unk_02060e30_Name& name);
    virtual void vf6();
    virtual void vf7();
    virtual u32 vf8(const Unk_02060e30_Name& name);
    virtual u32 vf9(const Unk_02060e30_Name& name, u8 b, int fade);
    virtual u32 vf10(const Unk_02060e30_Name& name, int fade);
    virtual u32 vf11(const Unk_02060e30_Name& name, u32 index);
    virtual void vf12(u32 h, int fade);
    virtual void vf13(int fade);
    virtual void vf14();
    virtual void vf15();
    virtual void vf16(u32 h, int pan);
    virtual void vf17(u32 h, int volume);
    virtual void vf18(u32 h, int pitch);
    virtual void vf19(u32 h, int tempo);
    virtual BOOL vf20(u32 h);
    virtual BOOL vf21(u32 h);
    virtual u32 vf22();
    virtual void vf23(int type);
    virtual int vf24();
    virtual void vf25(int v);
    virtual int vf26();
    virtual void vf27(int v);
    virtual int vf28();
    virtual void vf29();

    u32 func_02062778(u32 seqArcNo, u8 bankFlag, u8 waveArcFlag);
    u32 func_02062520(const char* path);
    static void func_020620c8(Unk_020ded30* self, std::vector<Unk_02060e30_E8>* v, u32 (*count)(),
                              const char* (*symbol)(int));
    void func_02061e08(u32 seqArcNo);
    void func_02061178(Unk_027e050c_E* e);
    Unk_027e050c_E* func_02060fa8(int type);

    // Frees slot i: its handle released, its id cleared, back on the free list.
    void freeSlot(u32 i) {
        if (i != 0xfe && i < 0x20) {
            Unk_027e050c_E& e = data_027e050c.nodes[i];
            NNS_SndHandleReleaseSeq(&e.unk_04.seq);
            e.unk_00.slot = 0xfe;
            e.unk_00.serial = 0;
            e.unk_0C_1 = 0;
            data_027e050c.func_02062b9c(0, i);
        }
    }
    // Frees the slot of an id that is still the slot's.
    void freeIfLive(u32 h) {
        Unk_02060e30_Id id;
        *(u32*)&id = h;
        u32 i = id.slot;
        if (i != 0xfe && (int)i < 0x20) {
            // REVISIT: the entry's address as a byte offset only so the offset is computed before the pool's
            // address, as in the ROM (nodes[i] loads the pool first); the original may have had a pool accessor.
            Unk_027e050c_E& n = *(Unk_027e050c_E*)((u8*)data_027e050c.nodes + i * sizeof(Unk_027e050c_E));
            if (n.unk_00.serial == id.serial) {
                freeSlot(i);
            }
        }
    }
};

Unk_020ded30::Unk_020ded30() : unk_10C(0), unk_110(0) {
    NNS_SndInit();
    unk_C0.type = 1;
    unk_C0.slot = 0xfe;
    unk_C0.serial = 0;
    unk_AC = 0;
    if (unk_AC == 0) {
        unk_AC++;
    }
    unk_B0 = 0x7f;
    unk_B4 = 0x7f;
    unk_9C = 0;
    unk_04 = 0;
    unk_A8 = 0;
    unk_C4 = 0;
    unk_C5 = 1;
    unk_A0 = 0;
    unk_08 = new u8[0x1020];
    unk_D0.reserve(0x40);
    unk_DC.reserve(8);
    unk_E8.reserve(8);
    unk_F4.reserve(8);
    unk_100.reserve(0x20);
}

Unk_020ded30::~Unk_020ded30() {
    vf4();
    NNS_SndCaptureStopOutputEffect();
    delete[] (u8*)unk_08;
}

u32 Unk_020ded30::func_02062778(u32 seqArcNo, u8 bankFlag, u8 waveArcFlag) {
    if (seqArcNo >= NNS_SndArcGetSeqArcCount()) {
        return 0;
    }
    const NNSSndArcSeqArcInfo* info = NNS_SndArcGetSeqArcInfo(seqArcNo);
    if (info == 0) {
        return 0;
    }
    u32 size = NNS_SndArcGetFileSize(info->fileId);
    int level = NNS_SndHeapSaveState(unk_9C);
    if (NNS_SndArcLoadSeqArc(seqArcNo, unk_9C)) {
        Unk_02060e30_SeqArc* arc =
            (Unk_02060e30_SeqArc*)NNS_SndArcGetFileAddress(NNS_SndArcGetSeqArcInfo(seqArcNo)->fileId);
        int n = NNS_SndArcGetSeqArcSeqCount(seqArcNo);
        for (int i = 0; i < n; i++) {
            u32 bank = arc->seqs[i].bankNo;
            u8 f = unk_C8[bank];
            if ((f & 5) == 0) {
                unk_C8[bank] = f | bankFlag;
                const NNSSndArcBankInfo* b = NNS_SndArcGetBankInfo(bank);
                for (int j = 0; j < 4; j++) {
                    u32 w = b->waveArcNo[j];
                    if (w != 0xffff) {
                        unk_C8[w] |= waveArcFlag;
                    }
                }
            }
        }
        u32 sum = 0;
        for (int k = 0; k < unk_CC; k++) {
            if (bankFlag & unk_C8[k]) {
                sum += NNS_SndArcGetFileSize(NNS_SndArcGetBankInfo(k)->fileId);
            }
            if (waveArcFlag & unk_C8[k]) {
                sum += NNS_SndArcGetFileSize(NNS_SndArcGetWaveArcInfo(k)->fileId);
            }
        }
        size += sum;
    }
    NNS_SndHeapLoadState(unk_9C, level);
    return size;
}

u32 Unk_020ded30::func_02062520(const char* path) {
    u32 seqMax;
    u32 size;
    void* mem;
    u32 i;
    u32 arcs;
    const NNSSndArcSeqInfo* info;
    u32 seq;
    size = 0;
    if (path != 0) {
        mem = new u8[0x20000];
        unk_C8 = 0;
        unk_9C = NNS_SndHeapCreate(mem, 0x20000);
        u32 used;
        if (unk_9C == 0) {
            used = 0;
        } else if (!NNS_SndArcInitWithResult((NNSSndArc*)unk_0C, path, unk_9C, FALSE)) {
            used = 0;
        } else if (!NNS_SndArcPlayerSetup(unk_9C)) {
            used = 0;
        } else {
            unk_CC = NNS_SndArcGetBankCount() > NNS_SndArcGetWaveArcCount() ? NNS_SndArcGetBankCount()
                                                                             : NNS_SndArcGetWaveArcCount();
            if (unk_CC > 0) {
                unk_C8 = new u8[unk_CC];
                MI_CpuFill8(unk_C8, 0, unk_CC);
            }
            used = NNS_SndHeapGetSize(unk_9C) - NNS_SndHeapGetFreeSize(unk_9C);
        }
        size += used;
        if (size != 0) {
            seqMax = 0;
            for (i = 0; i < NNS_SndArcGetSeqCount(); i++) {
                info = NNS_SndArcGetSeqInfo(i);
                u32 s;
                if (info == 0) {
                    s = 0;
                } else {
                    seq = NNS_SndArcGetFileSize(info->fileId);
                    const NNSSndArcBankInfo* b = NNS_SndArcGetBankInfo(info->bankNo);
                    u32 bank = NNS_SndArcGetFileSize(b->fileId);
                    for (int j = 0; j < 4; j++) {
                        if (b->waveArcNo[j] != 0xffff) {
                            bank += NNS_SndArcGetFileSize(NNS_SndArcGetWaveArcInfo(b->waveArcNo[j])->fileId);
                        }
                    }
                    seq += bank;
                    const NNSSndArcPlayerInfo* p = NNS_SndArcGetPlayerInfo(info->playerNo);
                    s = seq + p->seqMax * p->heapSize;
                }
                if (seqMax <= s) {
                    seqMax = s;
                }
            }
            if (NNS_SndArcGetSeqArcCount() < 1) {
                arcs = 0;
            } else {
                arcs = func_02062778(0, 1, 2);
                if (NNS_SndArcGetSeqArcCount() >= 2) {
                    u32 max = 0;
                    for (u32 i = 1; i < NNS_SndArcGetSeqArcCount(); i++) {
                        u32 s = func_02062778(i, 4, 8);
                        if (max <= s) {
                            max = s;
                        }
                        for (int k = 0; k < unk_CC; k++) {
                            unk_C8[k] &= ~0xc;
                        }
                    }
                    arcs += max;
                }
            }
            size += seqMax + arcs;
            if (unk_9C != 0) {
                NNS_SndHeapDestroy(unk_9C);
                unk_9C = 0;
            }
            if (unk_C8 != 0) {
                delete[] unk_C8;
                unk_C8 = 0;
            }
        }
        delete[] (u8*)mem;
    } else {
        u32 max = 0;
        for (u32 i = 0; i < NNS_SndArcGetSeqCount(); i++) {
            const NNSSndArcSeqInfo* info = NNS_SndArcGetSeqInfo(i);
            if (info != 0) {
                const NNSSndArcPlayerInfo* p = NNS_SndArcGetPlayerInfo(info->playerNo);
                u32 s = p->seqMax * p->heapSize;
                if (s > max) {
                    max = s;
                }
            }
        }
        size += max;
    }
    return size + 0x2000;
}

void Unk_020ded30::vf23(int type) {
    if (unk_9C != 0) {
        int t;
        switch (type) {
        case 2:
            t = 1;
            break;
        case 3:
            t = 2;
            break;
        default:
            t = 0;
            break;
        }
        if (type != 0) {
            if (unk_A0 == 0) {
                NNS_SndCaptureStartOutputEffect((void*)(((u32)unk_08 + 0x1f) & ~0x1f), 0x1000, t);
            } else {
                NNS_SndCaptureChangeOutputEffect(t);
            }
        } else if (unk_A0 != 0) {
            NNS_SndCaptureStopOutputEffect();
        }
        unk_A0 = type;
    }
}

int Unk_020ded30::vf24() { return unk_A0; }

void Unk_020ded30::vf25(int v) {
    unk_B0 = Unk_MIN(Unk_MAX(v, 0), 0x7f);
    for (u32 i = data_027e050c.func_02062bc0(1); i != 1; i = data_027e050c.nodes[i].next) {
        func_02061178(&data_027e050c.nodes[i]);
    }
}

int Unk_020ded30::vf26() { return unk_B0; }

void Unk_020ded30::vf27(int v) {
    unk_B4 = Unk_MIN(Unk_MAX(v, 0), 0x7f);
    for (u32 i = data_027e050c.func_02062bc0(1); i != 1; i = data_027e050c.nodes[i].next) {
        func_02061178(&data_027e050c.nodes[i]);
    }
}

int Unk_020ded30::vf28() { return unk_B4; }

BOOL Unk_020ded30::vf2(const char* path, u32 size) {
    if (unk_04 != 0) {
        return TRUE;
    }
    unk_C4 = 0;
    if (size == 0 && (size = func_02062520(path)) == 0) {
        return FALSE;
    }
    unk_04 = new u8[size];
    unk_9C = NNS_SndHeapCreate(unk_04, size);
    unk_A8 = 0;
    unk_A8 = 0;
    NNS_SndHeapClear(unk_9C);
    if (!NNS_SndArcInitWithResult((NNSSndArc*)unk_0C, path, unk_9C, TRUE)) {
        return FALSE;
    }
    if (!NNS_SndArcPlayerSetup(unk_9C)) {
        return FALSE;
    }
    if (unk_C5 != 0) {
        NNS_SndArcStrmInit(10, unk_9C);
        unk_C5 = 0;
    } else {
        NNS_SndArcStrmSetupPlayer(unk_9C);
    }
    func_020620c8(this, &unk_D0, NNS_SndArcGetSeqArcCount, NNS_SndArcGetSeqArcSymbol);
    func_020620c8(this, &unk_DC, NNS_SndArcGetSeqCount, NNS_SndArcGetSeqSymbol);
    func_020620c8(this, &unk_E8, NNS_SndArcGetStrmCount, NNS_SndArcGetStrmSymbol);
    func_020620c8(this, &unk_F4, NNS_SndArcGetWaveArcCount, NNS_SndArcGetWaveArcSymbol);
    return TRUE;
}

BOOL Unk_020ded30::vf3(void* data, u32 size) {
    if (data == 0) {
        return FALSE;
    }
    if (unk_04 != 0) {
        return TRUE;
    }
    unk_C4 = 1;
    NNS_SndArcInitOnMemory((NNSSndArc*)unk_0C, data);
    if (size == 0) {
        size = func_02062520(0);
    }
    unk_04 = new u8[size];
    unk_9C = NNS_SndHeapCreate(unk_04, size);
    unk_A8 = 0;
    unk_A8 = 0;
    NNS_SndHeapClear(unk_9C);
    if (unk_C5 != 0) {
        NNS_SndArcStrmInit(10, unk_9C);
        unk_C5 = 0;
    } else {
        NNS_SndArcStrmSetupPlayer(unk_9C);
    }
    func_020620c8(this, &unk_D0, NNS_SndArcGetSeqArcCount, NNS_SndArcGetSeqArcSymbol);
    func_020620c8(this, &unk_DC, NNS_SndArcGetSeqCount, NNS_SndArcGetSeqSymbol);
    func_020620c8(this, &unk_E8, NNS_SndArcGetStrmCount, NNS_SndArcGetStrmSymbol);
    func_020620c8(this, &unk_F4, NNS_SndArcGetWaveArcCount, NNS_SndArcGetWaveArcSymbol);
    return TRUE;
}

// An entry made by value (returned through the caller's buffer, so it returns nothing, where a constructor returns
// this). The entry's constructor is inlined here and the name's copy constructor stays a call, as in the ROM.
// REVISIT: what the original wrote is not known (a function like std::make_pair, whose MSL version takes both
// arguments by value?); 0x02061fc0 is the same for the 12-byte entry.
Unk_02060e30_E8 Unk_02060e30_makeE8(const Unk_02060e30_Name& name, Unk_02060e30_No no) {
    return Unk_02060e30_E8(name, no);
}

void Unk_020ded30::func_020620c8(Unk_020ded30* self, std::vector<Unk_02060e30_E8>* v, u32 (*count)(),
                                 const char* (*symbol)(int)) {
    v->clear();
    int n = count();
    for (int i = 0; i < n; i++) {
        Unk_02060e30_Name name(symbol(i));
        // REVISIT: the number is passed as a struct copied from the counter itself (the ROM keeps i in memory and
        // copies it with ldmia); what the original's type and expression were is not known.
        v->push_back(Unk_02060e30_makeE8(name, *(Unk_02060e30_No*)&i));
    }
}

void Unk_020ded30::vf4() {
    unk_D0.clear();
    unk_DC.clear();
    unk_E8.clear();
    unk_F4.clear();
    unk_100.clear();
    if (unk_9C != 0) {
        NNS_SndHeapDestroy(unk_9C);
        unk_9C = 0;
    }
    if (unk_04 != 0) {
        delete[] (u8*)unk_04;
        unk_04 = 0;
    }
}

Unk_02060e30_E12 Unk_02060e30_makeE12(const Unk_02060e30_Name& name, Unk_02060e30_Seq seq) {
    return Unk_02060e30_E12(name, seq);
}

void Unk_020ded30::func_02061e08(u32 seqArcNo) {
    if (unk_C4 == 0) {
        unk_A8 = NNS_SndHeapSaveState(unk_9C);
        if (!NNS_SndArcLoadSeqArc(seqArcNo, unk_9C)) {
            OS_Terminate();
        }
        Unk_02060e30_SeqArc* arc =
            (Unk_02060e30_SeqArc*)NNS_SndArcGetFileAddress(NNS_SndArcGetSeqArcInfo(seqArcNo)->fileId);
        int n = NNS_SndArcGetSeqArcSeqCount(seqArcNo);
        u32 last = 0xffffffff;
        for (int i = 0; i < n; i++) {
            Unk_02060e30_SeqArcSeq* s = &arc->seqs[i];
            const char* sym = NNS_SndArcGetSeqArcIdxSymbol(seqArcNo, i);
            if (*sym != 0) {
                {
                    Unk_02060e30_Seq seq;
                    seq.unk_00 = seqArcNo;
                    seq.unk_02 = i;
                    seq.unk_04 = unk_A8;
                    Unk_02060e30_Name name(sym);
                    unk_100.push_back(Unk_02060e30_makeE12(name, seq));
                }
                if (s->unk_00 != 0xffffffff) {
                    u32 bank = s->bankNo;
                    if (bank != last) {
                        if (NNS_SndArcGetFileAddress(NNS_SndArcGetBankInfo(bank)->fileId) == 0) {
                            NNS_SndArcLoadBank(bank, unk_9C);
                        }
                        last = bank;
                    }
                }
            }
        }
    }
}

void Unk_020ded30::vf5(const Unk_02060e30_Name& name) {
    u32 i = Unk_02060e30_find(unk_D0, name);
    if (i != unk_D0.size()) {
        NNS_SndHeapGetFreeSize(unk_9C);
        func_02061e08(unk_D0[i].unk_04.unk_00);
        NNS_SndHeapGetFreeSize(unk_9C);
        return;
    }
    i = Unk_02060e30_find(unk_DC, name);
    if (i != unk_DC.size()) {
        NNS_SndHeapGetFreeSize(unk_9C);
        u32 seqNo = unk_DC[i].unk_04.unk_00;
        if (unk_C4 == 0) {
            unk_A8 = NNS_SndHeapSaveState(unk_9C);
            const NNSSndSeqParam* p = NNS_SndArcGetSeqParam(seqNo);
            NNS_SndArcGetBankInfo(p->bankNo);
            NNS_SndArcLoadBank(p->bankNo, unk_9C);
            NNS_SndArcLoadSeq(seqNo, unk_9C);
        }
        NNS_SndHeapGetFreeSize(unk_9C);
    }
}

void Unk_020ded30::vf6() {
    if (unk_C4 == 0 && unk_A8 != 0) {
        std::vector<Unk_02060e30_E12>::iterator p = unk_100.begin();
        while (p != unk_100.end()) {
            if (unk_A8 == p->unk_04.unk_04) {
                p = unk_100.erase(p);
            } else {
                p++;
            }
        }
        NNS_SndHeapLoadState(unk_9C, unk_A8);
        unk_A8--;
    }
}

void Unk_020ded30::vf7() {
    if (unk_C4 == 0) {
        while (unk_A8 > 0) {
            vf6();
        }
    }
}

u32 Unk_020ded30::vf11(const Unk_02060e30_Name& name, u32 index) {
    u32 i = Unk_02060e30_find(unk_F4, name);
    if (i == unk_F4.size()) {
        return vf22();
    }
    Unk_027e050c_E* e = func_02060fa8(5);
    if (e == 0) {
        return vf22();
    }
    SNDWaveArc* arc = (SNDWaveArc*)NNS_SndArcGetFileAddress(NNS_SndArcGetWaveArcInfo(unk_F4[i].unk_04.unk_00)->fileId);
    if (arc == 0) {
        return vf22();
    }
    if (index >= arc->waveCount) {
        return vf22();
    }
    const SNDWaveData* w = SND_GetWaveDataAddress(arc, index);
    if (w == 0) {
        return vf22();
    }
    e->unk_04.wave = NNS_SndWaveOutAllocChannel(8);
    if (e->unk_04.wave == 0) {
        return vf22();
    }
    NNS_SndWaveOutStart(e->unk_04.wave, w->param.format, w->samples, w->param.loopflag, w->param.loopstart,
                        w->param.looplen, w->param.rate, 0x7f, 0x8000, 0x40);
    e->unk_10 = unk_110;
    return *(u32*)&e->unk_00;
}

u32 Unk_020ded30::vf8(const Unk_02060e30_Name& name) {
    u32 i = Unk_02060e30_find(unk_100, name);
    if (i == unk_100.size()) {
        return vf22();
    }
    Unk_027e050c_E* e = func_02060fa8(1);
    if (e == 0) {
        return vf22();
    }
    Unk_02060e30_E12& s = unk_100[i];
    if (!NNS_SndArcPlayerStartSeqArc(&e->unk_04.seq, s.unk_04.unk_00, s.unk_04.unk_02)) {
        freeIfLive(*(u32*)&e->unk_00);
        return vf22();
    }
        vf17(*(u32*)&e->unk_00, 0x7f);
        e->unk_10 = unk_110;
        return *(u32*)&e->unk_00;
}

u32 Unk_020ded30::vf9(const Unk_02060e30_Name& name, u8 b, int fade) {
    u32 i = Unk_02060e30_find(unk_E8, name);
    if (i == unk_E8.size()) {
        return vf22();
    }
    Unk_027e050c_E* e = func_02060fa8(3);
    if (e == 0) {
        return vf22();
    }
    NNS_SndArcStrmStart(&e->unk_04.strm, unk_E8[i].unk_04.unk_00, 0);
    unk_C7 = NNS_SndArcGetStrmPlayerInfo(NNS_SndArcGetStrmInfo(unk_E8[i].unk_04.unk_00)->playerNo)->numChannels;
    unk_B8 = unk_E8[i].unk_04.unk_00;
    unk_C6 = b;
    vf17(*(u32*)&e->unk_00, 0x7f);
    if (fade > 0) {
        NNS_SndArcStrmMoveVolume(&e->unk_04.strm, 0x7f, Unk_02060e30_frames(fade));
    }
    e->unk_10 = unk_110;
    return *(u32*)&e->unk_00;
}

u32 Unk_020ded30::vf10(const Unk_02060e30_Name& name, int fade) {
    u32 i = Unk_02060e30_find(unk_DC, name);
    if (i == unk_DC.size()) {
        return vf22();
    }
    u32 seqNo = unk_DC[i].unk_04.unk_00;
    if (NNS_SndArcGetFileAddress(NNS_SndArcGetSeqInfo(seqNo)->fileId) == 0) {
        return vf22();
    }
    Unk_027e050c_E* e = func_02060fa8(2);
    if (e == 0) {
        return vf22();
    }
    if (!NNS_SndArcPlayerStartSeq(&e->unk_04.seq, seqNo)) {
        freeIfLive(*(u32*)&e->unk_00);
        return vf22();
    }
        vf17(*(u32*)&e->unk_00, 0x7f);
        if (fade > 0) {
            NNS_SndPlayerMoveVolume(&e->unk_04.seq, 0x7f, Unk_02060e30_frames(fade));
        }
        NNS_SndPlayerSetPlayerPriority(&e->unk_04.seq, 0x7f);
        e->unk_10 = unk_110;
        return *(u32*)&e->unk_00;
}

// The locals declared at the top in this order and the frames written out (not Unk_02060e30_frames) give the ROM's
// stack slots: spilled locals take slots in declaration order, a helper's result after all of them (as in
// func_02062520).
void Unk_020ded30::vf12(u32 h, int fade) {
    if (!vf21(h)) {
        vf22();
        return;
    }
    NNSSndHandle* h2;
    u16 tracks;
    int t;
    int frames;
    Unk_027e050c_E* e;
    u32 i;
    Unk_02060e30_Id id;
    *(u32*)&id = h;
    frames = FX_Whole(FX_MulInline(fade, FX32_CONST(60)));
    i = id.slot;
    e = &data_027e050c.nodes[id.slot];
    if (id.type == 3) {
        NNS_SndArcStrmStop(&e->unk_04.strm, frames);
    } else if (id.type == 5) {
        NNS_SndWaveOutStop(e->unk_04.wave);
        NNS_SndWaveOutFreeChannel(e->unk_04.wave);
    } else {
        if (unk_110 - e->unk_10 < 8) {
            e->unk_0C_1 = 1;
            vf22();
            return;
        }
        e->unk_0C_1 = 0;
        e->unk_10 = 0;
        h2 = &e->unk_04.seq;
        SNDPlayerInfo info;
        NNS_SndPlayerReadDriverPlayerInfo(h2, &info);
        if (info.activeFlag) {
            tracks = info.trackBitMask;
            for (t = 0; tracks != 0; t++, tracks >>= 1) {
                SNDTrackInfo track;
                if ((tracks & 1) && NNS_SndPlayerReadDriverTrackInfo(h2, t, &track)) {
                    for (int c = 0; c < track.chCount; c++) {
                        SND_StopUnlockedChannel(1 << track.channel[c], 0);
                    }
                }
            }
        }
        NNS_SndPlayerStopSeq(h2, frames);
    }
    if (fade == 0) {
        freeSlot(i);
    }
    e->unk_00.slot = 0xfe;
    vf22();
}

void Unk_020ded30::vf13(int fade) {
    int frames = Unk_02060e30_frames(fade);
    for (u32 i = data_027e050c.func_02062bc0(1); i != 1; i = data_027e050c.func_02062bc0(1)) {
        u32 j = data_027e050c.func_02062bc0(1);
        Unk_027e050c_E& e = data_027e050c.nodes[j];
        if (e.unk_00.type == 3) {
            NNS_SndArcStrmStop(&e.unk_04.strm, frames);
        } else if (e.unk_00.type == 5) {
            NNS_SndWaveOutStop(e.unk_04.wave);
            NNS_SndWaveOutFreeChannel(e.unk_04.wave);
        } else {
            NNS_SndPlayerStopSeq(&e.unk_04.seq, frames);
        }
        freeSlot(data_027e050c.func_02062bc0(1));
    }
}

void Unk_020ded30::vf14() {
    for (u32 i = data_027e050c.func_02062bc0(1); i != 1;) {
        Unk_027e050c_E& e = data_027e050c.nodes[i];
        if (!e.unk_0C_0) {
            e.unk_0C_0 = 1;
            if (e.unk_00.type == 3) {
                unk_BC = NNS_SndArcStrmGetCurrentPlayingPos(&e.unk_04.strm);
                NNS_SndArcStrmStop(&e.unk_04.strm, 0);
            } else if (e.unk_00.type != 5) {
                NNS_SndPlayerPause(&e.unk_04.seq, TRUE);
            }
        }
        i = data_027e050c.nodes[i].next;
    }
    unk_10C = 1;
}

void Unk_020ded30::vf15() {
    if (unk_10C != 0) {
        for (u32 i = data_027e050c.func_02062bc0(1); i != 1;) {
            Unk_027e050c_E& e = data_027e050c.nodes[i];
            if (e.unk_0C_0) {
                e.unk_0C_0 = 0;
                if (e.unk_00.type == 3) {
                    NNS_SndArcStrmStart(&e.unk_04.strm, unk_B8, unk_BC);
                } else if (e.unk_00.type != 5) {
                    NNS_SndPlayerPause(&e.unk_04.seq, FALSE);
                }
            }
            i = data_027e050c.nodes[i].next;
        }
        unk_10C = 0;
    }
}

void Unk_020ded30::vf16(u32 h, int pan) {
    if (vf21(h)) {
        Unk_02060e30_Id id;
        *(u32*)&id = h;
        Unk_027e050c_E& e = data_027e050c.nodes[id.slot];
        e.unk_0B = Unk_MIN(Unk_MAX(pan, -0x80), 0x7f);
        s8 p = e.unk_0B;
        switch (id.type) {
        case 1:
        case 2:
            if (p != e.unk_0A) {
                NNS_SndPlayerSetTrackPan(&e.unk_04.seq, 0xffff, p);
                e.unk_0A = p;
            }
            break;
        case 3:
            if (p != e.unk_0A) {
                if (unk_C7 == 1) {
                    NNS_SndArcStrmSetChannelPan(&e.unk_04.strm, 0, (p + 0x80) >> 1);
                } else {
                    NNS_SndArcStrmSetChannelPan(&e.unk_04.strm, 0, p < 0 ? 0 : p);
                    NNS_SndArcStrmSetChannelPan(&e.unk_04.strm, 1, p < 0 ? p + 0x7f : 0x7f);
                }
                e.unk_0A = p;
            }
            break;
        case 5:
            if (p != e.unk_0A) {
                NNS_SndWaveOutSetPan(e.unk_04.wave, (p + 0x80) >> 1);
                e.unk_0A = p;
            }
            break;
        }
    }
}

void Unk_020ded30::vf17(u32 h, int volume) {
    if (vf21(h)) {
        Unk_02060e30_Id id;
        *(u32*)&id = h;
        Unk_027e050c_E* e = &data_027e050c.nodes[id.slot];
        e->unk_09 = Unk_MIN(Unk_MAX(volume, 0), 0x7f);
        func_02061178(e);
    }
}

void Unk_020ded30::vf18(u32 h, int pitch) {
    if (vf21(h)) {
        Unk_02060e30_Id id;
        *(u32*)&id = h;
        Unk_027e050c_E& e = data_027e050c.nodes[id.slot];
        if (e.unk_00.type == 2) {
            NNS_SndPlayerSetTrackPitch(&e.unk_04.seq, 0xffff, pitch << 6);
        } else if (e.unk_00.type == 1) {
            NNS_SndPlayerSetTrackPitch(&e.unk_04.seq, 0xffff, pitch);
        } else if (e.unk_00.type == 5) {
            NNS_SndWaveOutSetSpeed(e.unk_04.wave, pitch + 0x8000);
        }
    }
}

void Unk_020ded30::vf19(u32 h, int tempo) {
    if (vf21(h)) {
        Unk_02060e30_Id id;
        *(u32*)&id = h;
        Unk_027e050c_E& e = data_027e050c.nodes[id.slot];
        if (e.unk_00.type == 2) {
            if (tempo < 1) {
                tempo = 1;
            } else if (tempo > 500) {
                tempo = 500;
            }
            NNS_SndPlayerSetTempoRatio(&e.unk_04.seq, (tempo * 0xa3d8) >> 14);
        }
    }
}

void Unk_020ded30::func_02061178(Unk_027e050c_E* e) {
    switch (e->unk_00.type) {
    case 1: {
        s8 v = (e->unk_09 * unk_B0 + 0x40) >> 7;
        if (v != e->unk_08) {
            NNS_SndPlayerSetTrackVolume(&e->unk_04.seq, 0xffff, v);
            e->unk_08 = v;
        }
        break;
    }
    case 2: {
        s8 v = (e->unk_09 * unk_B4 + 0x40) >> 7;
        if (v != e->unk_08) {
            NNS_SndPlayerSetTrackVolume(&e->unk_04.seq, 0xffff, v);
            e->unk_08 = v;
        }
        break;
    }
    case 3: {
        s8 v = (e->unk_09 * (unk_C6 ? unk_B4 : unk_B0) + 0x40) >> 7;
        if (v != e->unk_08) {
            NNS_SndArcStrmSetChannelVolume(&e->unk_04.strm, 0, v);
            NNS_SndArcStrmSetChannelVolume(&e->unk_04.strm, 1, v);
            e->unk_08 = v;
        }
        break;
    }
    case 5: {
        s8 v = (e->unk_09 * unk_B0 + 0x40) >> 7;
        if (v != e->unk_08) {
            NNS_SndWaveOutSetVolume(e->unk_04.wave, v);
            e->unk_08 = v;
        }
        break;
    }
    }
}

BOOL Unk_020ded30::vf20(u32 h) {
    if (!vf21(h)) {
        return FALSE;
    }
    Unk_02060e30_Id id;
    *(u32*)&id = h;
    Unk_027e050c_E& e = data_027e050c.nodes[id.slot];
    if (e.unk_00.type == 3) {
        if (NNS_SndStrmHandleIsValid(&e.unk_04.strm)) {
            return TRUE;
        }
        return FALSE;
    }
    if (e.unk_00.type == 5) {
        if (NNS_SndWaveOutIsPlaying(e.unk_04.wave)) {
            return TRUE;
        }
        return FALSE;
    }
    if (NNS_SndHandleIsValid(&e.unk_04.seq)) {
        return TRUE;
    }
    return FALSE;
}

BOOL Unk_020ded30::vf21(u32 h) {
    Unk_02060e30_Id id;
    *(u32*)&id = h;
    switch (id.type) {
    case 1:
    case 2:
    case 3:
    case 5:
        break;
    default:
        return FALSE;
    }
    int i = id.slot;
    if (i == 0xfe) {
        return FALSE;
    }
    if (i >= 0x20) {
        return FALSE;
    }
    if (data_027e050c.nodes[i].unk_00 == id) {
        return TRUE;
    }
    return FALSE;
}

u32 Unk_020ded30::vf22() { return *(u32*)&unk_C0; }

Unk_027e050c_E* Unk_020ded30::func_02060fa8(int type) {
    if (!data_027e050c.func_02062b80()) {
        return 0;
    }
    u32 i = data_027e050c.func_02062bc0(0);
    data_027e050c.func_02062b9c(1, i);
    Unk_027e050c_E* e = &data_027e050c.nodes[i];
    e->unk_00.type = type;
    e->unk_00.slot = i;
    e->unk_00.serial = unk_AC;
    if (type == 3) {
        NNS_SndStrmHandleInit(&e->unk_04.strm);
    } else if (type == 1 || type == 2) {
        NNS_SndHandleInit(&e->unk_04.seq);
    }
    e->unk_09 = 0x7f;
    e->unk_0B = 0;
    e->unk_08 = -0x80;
    e->unk_0A = -0x80;
    e->unk_0C_1 = 0;
    e->unk_0C_0 = 0;
    unk_AC = (unk_AC + 1) & 0xfffff;
    if (unk_AC == 0) {
        unk_AC = (unk_AC + 1) & 0xfffff;
    }
    return e;
}

void Unk_020ded30::vf29() {
    NNS_SndMain();
    NNS_SndUpdateDriverInfo();
    if (unk_9C != 0) {
        unk_110++;
        u32 next;
        for (u32 i = data_027e050c.func_02062bc0(1); i != 1; i = next) {
            Unk_027e050c_E& e = data_027e050c.nodes[i];
            next = data_027e050c.nodes[i].next;
            if (e.unk_0C_1 && unk_110 - e.unk_10 >= 8) {
                vf12(*(u32*)&e.unk_00, 0);
            } else if (!e.unk_0C_0) {
                if (e.unk_00.type == 3) {
                    if (!NNS_SndStrmHandleIsValid(&e.unk_04.strm)) {
                        freeSlot(i);
                    }
                } else if (e.unk_00.type == 5) {
                    if (!NNS_SndWaveOutIsPlaying(e.unk_04.wave)) {
                        NNS_SndWaveOutFreeChannel(e.unk_04.wave);
                        freeSlot(i);
                    }
                } else if (!NNS_SndHandleIsValid(&e.unk_04.seq)) {
                    freeSlot(i);
                }
            }
        }
    }
}
