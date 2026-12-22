// The sound object's types (src/sound/sound_system.cpp) up to its pool of play slots: the NitroSystem sound functions it
// calls, the play ids and slots, SoundSystemHolder, and the pool template SlotPool, which
// src/sound/world_sounds.cpp uses too. The text stands where it stood in src/sound/sound_system.cpp (the order of the
// templates decides the order of their copies there).
#ifndef UNK_027E050C_H
#define UNK_027E050C_H

#include <nitro.h>
#include <vector>

#include "name_table.h"

#define SOUND_MIN(a, b) ((a) < (b) ? (a) : (b))
#define SOUND_MAX(a, b) ((a) > (b) ? (a) : (b))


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
// EVIDENCE: the sequence's offset in the archive; checked against 0xffffffff (unused entry) at sound_system.cpp:387. Was Unk_02060e30_SeqArcSeq.
struct SeqArcFileSeq {
    u32 offset;  // Was unk_00. EVIDENCE: the sequence's offset in the archive; 0xffffffff marks an unused entry (sound_system.cpp:387).
    u16 bankNo;
    u8 unk_06[6];
};
// EVIDENCE: a sequence archive file (NNS_SndArcGetFileAddress of its fileId): count, then the sequences. Was
//   Unk_02060e30_SeqArc.
struct SeqArcFile {
    u8 unk_00[0x1c];
    u32 count;
    SeqArcFileSeq seqs[1];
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
// EVIDENCE: see the line above; the fades' frame counts. Was Unk_02060e30_frames.
static inline int secondsToFrames(fx32 seconds) {
    return FX_Whole(FX_MulInline(seconds, FX32_CONST(60)));
}

// ---- the play slots ----

// A play's id: a serial number, its slot in the pool and the kind of play (1 sequence of an archive, 2 sequence,
// 3 stream, 5 wave).
// EVIDENCE: the handle SoundSystemBase's play functions return and the others take. Was Unk_02060e30_Id.
struct SoundId {
    s32 serial : 20;
    s32 slot : 8;
    s32 type : 4;

    bool operator==(const SoundId& o) const { return *(u32*)this == *(u32*)&o; }
};

// A play slot (0x1c bytes): its links in the pool's lists, then the play.
// EVIDENCE: one play of the sound system: its id, NNS sequence/stream/wave handle, volume and pan. Was Unk_027e050c_E.
struct SoundPlaySlot {
    u32 next;
    u32 prev;
    SoundId id;  // EVIDENCE: the SoundId the play functions return (*(u32*)&slot->id); allocSlot sets it, isValid compares it. Was unk_00.
    // EVIDENCE: the NNS handle of the play, by id.type: seq (NNS_SndHandle*), strm (NNS_SndArcStrmStart), wave
    //   (NNS_SndWaveOut*). Was unk_04.
    union {
        NNSSndHandle seq;
        NNSSndStrmHandle strm;
        NNSSndWaveOutHandle wave;
    } handle;
    s8 appliedVolume;  // EVIDENCE: the volume last given to NNS (volume scaled by the sfx/music volume). Was unk_08.
    s8 volume;  // EVIDENCE: setVolume's volume (0..0x7f). Was unk_09.
    s8 appliedPan;  // EVIDENCE: the pan last given to NNS. Was unk_0A.
    s8 pan;  // EVIDENCE: setPan's pan (-0x80..0x7f). Was unk_0B.
    s32 paused : 1;  // EVIDENCE: set by pauseAll, cleared by resumeAll (NNS_SndPlayerPause / stream stop and restart). Was unk_0C_0.
    // EVIDENCE: stop came within 8 frames of the start; update stops it once 8 frames have passed. Was unk_0C_1.
    s32 stopPending : 1;
    u32 startFrame;  // EVIDENCE: the sound system's frame count when it started (the 8-frame stop test). Was unk_10.
};

// ---- SoundSystemHolder (vtable 0x020dee2c): keeps soundSystem pointing at the object while it lives ----
// REVISIT: defined before the pool's template (and the pool's unlinkSlot/linkSlot declared first in it) only
// because that gives the ROM's order of the template copies (the base's D1 after the pool's first members, those two
// after the vectors' copies); where the original had them is not known.

struct SoundSystemBase;
extern SoundSystemBase* soundSystem;

// EVIDENCE: its constructor points soundSystem at the object, its destructor clears it (SoundSystemBase's base).
//   Was Unk_020dee2c_T.
template <class T>
struct SoundSystemHolder {
    SoundSystemHolder() { soundSystem = (T*)this; }
    virtual ~SoundSystemHolder() { soundSystem = 0; }
};

// A pool of N slots in two lists, slot 0 heading the free ones and slot 1 the used ones.
// EVIDENCE: see the line above (the constructor links them so; the play slots and WorldSounds' slots use it).
//   Was Unk_027e050c_T. Members: unlinkSlot (was func_02062f64) takes slot i out of its list; linkSlot
//   (func_02062fb8) puts an unlinked slot after the head `list`; moveToList (func_02062b9c) both; nextOf
//   (func_02062bc0) / prevOf (func_02064664) the neighbours; isListEmpty (func_02062bc8) the head is its own next;
//   isFull (func_02062b80) returns TRUE when the free list is NOT empty (a free slot exists; allocSlot and
//   WorldSounds give up when it is FALSE), so the name is backwards (REVISIT: rename to hasFreeSlot, which
//   changes dsd-config symbols); sortList (func_02064440) the merge sort below.
template <class T, int N>
struct SlotPool {
    T nodes[N];

    BOOL unlinkSlot(u32 i);
    BOOL linkSlot(u32 list, u32 i);
    void sortList(u32 list, int (*cmp)(T* a, T* b));
    SlotPool();
    BOOL hasFreeSlot();
    BOOL moveToList(u32 list, u32 i);
    u32 nextOf(u32 i);
    u32 prevOf(u32 i);
    BOOL isListEmpty(u32 i);
};

template <class T, int N>
SlotPool<T, N>::SlotPool() {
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
BOOL SlotPool<T, N>::hasFreeSlot() {
    if (isListEmpty(0) == 0) {
        return TRUE;
    }
    return FALSE;
}

template <class T, int N>
BOOL SlotPool<T, N>::moveToList(u32 list, u32 nodeIndex) {
    if (unlinkSlot(nodeIndex)) {
        return linkSlot(list, nodeIndex);
    }
    return FALSE;
}

template <class T, int N>
u32 SlotPool<T, N>::nextOf(u32 nodeIndex) {
    return nodes[nodeIndex].next;
}

template <class T, int N>
BOOL SlotPool<T, N>::isListEmpty(u32 nodeIndex) {
    if (nodeIndex == nodes[nodeIndex].next) {
        return TRUE;
    }
    return FALSE;
}

template <class T, int N>
BOOL SlotPool<T, N>::unlinkSlot(u32 nodeIndex) {
    if (nodeIndex < 2) {
        return FALSE;
    }
    if (nodeIndex >= N) {
        return FALSE;
    }
    u32 prev = nodes[nodeIndex].prev;
    u32 next = nodes[nodeIndex].next;
    if (prev >= N || next >= N) {
        return FALSE;
    }
    nodes[prev].next = next;
    nodes[next].prev = prev;
    nodes[nodeIndex].prev = N;
    nodes[nodeIndex].next = nodes[nodeIndex].prev;
    return TRUE;
}

template <class T, int N>
BOOL SlotPool<T, N>::linkSlot(u32 list, u32 nodeIndex) {
    if (nodes[nodeIndex].next != N) {
        return FALSE;
    }
    if (nodes[nodeIndex].prev != N) {
        return FALSE;
    }
    nodes[nodes[list].next].prev = nodeIndex;
    nodes[nodeIndex].next = nodes[list].next;
    nodes[nodeIndex].prev = list;
    nodes[list].next = nodeIndex;
    return TRUE;
}

// The slot before nodeIndex in its list (src/sound/world_sounds.cpp's pool).
template <class T, int N>
u32 SlotPool<T, N>::prevOf(u32 nodeIndex) {
    return nodes[nodeIndex].prev;
}

// Sorts the list headed by slot `list` by cmp (a merge sort of the circular list, run lengths doubling until one
// pass merges once; src/sound/world_sounds.cpp's pool).
template <class T, int N>
void SlotPool<T, N>::sortList(u32 list, int (*cmp)(T* a, T* b)) {
    u32 insize;
    u32 first;
    u32 tail;
    u32 oldhead;
    u32 nmerges;
    u32 qsize;
    u32* hprev;
    T* head;
    u32 p;
    u32 q;
    u32 psize;
    u32 e;
    u32 k;
    u32 pv;
    if (isListEmpty(list)) {
        return;
    }
    // REVISIT: the compare's arguments below are byte offsets written out: the ROM keeps p * size in a stack slot
    // across the call and reuses it for nodes[p].next (&nodes[p] keeps the address instead), and an inline accessor
    // for them makes this function a later round of copies (after the pool's other members; the ROM has it first,
    // so its isListEmpty stays a call). The original may have had a macro.
    // REVISIT: hprev as a byte offset from nodes[0].prev, the list's prev read through it into pv before head is
    // worked out, and pv used again below: only this gives the ROM's first statements (it loads prev through
    // this + 4 and the offset, then head). The original may have had other locals or an accessor here.
    hprev = (u32*)((u8*)&nodes[0].prev + list * sizeof(T));
    pv = *hprev;
    head = &nodes[list];
    if (head->next == pv) {
        return;
    }
    nodes[nodes[list].next].prev = pv;
    nodes[head->prev].next = head->next;
    insize = 1;
    first = head->next;
    for (;;) {
        p = first;
        oldhead = p;
        first = N;
        tail = N;
        nmerges = 0;
        while (p != N) {
            nmerges++;
            q = p;
            psize = 0;
            for (k = 0; k < insize; k++) {
                psize++;
                q = nodes[q].next;
                if (q == oldhead) {
                    q = N;
                    break;
                }
            }
            qsize = insize;
            while (psize > 0 || (qsize > 0 && q != N)) {
                if (psize == 0) {
                    e = q;
                    q = nodes[q].next;
                    qsize--;
                    if (q == oldhead) {
                        q = N;
                    }
                } else if (qsize == 0 || q == N) {
                    e = p;
                    p = nodes[p].next;
                    psize--;
                    if (p == oldhead) {
                        p = N;
                    }
                } else if (cmp((T*)((u8*)nodes + p * sizeof(T)), (T*)((u8*)nodes + q * sizeof(T))) <= 0) {
                    e = p;
                    p = nodes[p].next;
                    psize--;
                    if (p == oldhead) {
                        p = N;
                    }
                } else {
                    e = q;
                    q = nodes[q].next;
                    qsize--;
                    if (q == oldhead) {
                        q = N;
                    }
                }
                if (tail != N) {
                    nodes[tail].next = e;
                } else {
                    first = e;
                }
                nodes[e].prev = tail;
                tail = e;
            }
            p = q;
        }
        nodes[tail].next = first;
        nodes[first].prev = tail;
        if (nmerges <= 1) {
            break;
        }
        insize *= 2;
    }
    head->next = first;
    *hprev = tail;
    nodes[first].prev = list;
    nodes[tail].next = list;
}

// EVIDENCE: the pool of the 32 SoundPlaySlots (soundPlaySlots). Was Unk_027e050c.
typedef SlotPool<SoundPlaySlot, 32> SoundPlaySlotPool;

#endif
