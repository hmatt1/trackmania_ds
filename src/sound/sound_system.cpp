// 0x02060e30..0x02063748 (.text), 0x020d3880..0x020d3890 (.init), 0x020db5fc..0x020db600 (.ctor),
// 0x020ded30..0x020dee88 (.data), DTCM 0x027e0508..0x027e088c (.bss; 0x027e0508 since 2026-12-10,
// docs/2026-12-10_dtcm_notes.md): one translation unit, Thumb.
//
// The sound object behind soundSystem: NitroSystem's sound archive, heap and players, with the names of the
// archive's sequences, sequence archives, streams and wave archives (four vectors of name and number, and one of
// the sequence archives' sequences), and a pool of 32 play slots in DTCM (two lists: free and playing). Each play
// is a slot id (serial, slot, type) that the other functions take. The interface SoundSystemBase has all its slots
// pure; SoundSystemHolder under it keeps soundSystem pointing at the one object, as BackupHolder does for the
// backup object (src/io/game_card_backup.cpp). The object's functions come in the reverse of their order here, then the
// copies of the inline functions and templates they need.
// Names are placeholders except where an EVIDENCE comment gives the reason for one.
#include <nitro.h>
#include <vector>

#include "name_table.h"

#include "sound_types.h"


#include <nitro/dtcm_begin.h>
// EVIDENCE: the pool of 32 SoundPlaySlot the sound system plays in (allocSlot). Was data_027e050c.
SoundPlaySlotPool soundPlaySlots;
#include <nitro/dtcm_end.h>

#include "sound_system.h"

// The SoundSystem NitroMain makes (src/core/nitro_main.cpp, 0x020033a0); src/sound/world_sounds.cpp reads it.
// REVISIT: that this object defines it is read from the DTCM order, not shown: it stands right before this
// object's pool, so this object or any after padTouchInput's (src/core/pad_touch_input.cpp) could hold it; of its users
// NitroMain is before that range and src/sound/world_sounds.cpp after it, and each choice links to the same bytes.
// NitroMain's other DTCM pointers stand with their classes' files too (docs/2026-12-10_dtcm_notes.md); only the
// original's source or map would decide.
// EVIDENCE: NitroMain's pointer to the SoundSystem it creates (as the class; soundSystem is the same object as
//   SoundSystemBase); NitroMain calls its update every frame. Was data_027e0508.
#include <nitro/dtcm_begin.h>
SoundSystem* soundSystemObject;
#include <nitro/dtcm_end.h>

SoundSystem::SoundSystem() : paused(0), frame(0) {
    NNS_SndInit();
    noHandleId.type = 1;
    noHandleId.slot = 0xfe;
    noHandleId.serial = 0;
    nextSerial = 0;
    if (nextSerial == 0) {
        nextSerial++;
    }
    sfxVolume = 0x7f;
    musicVolume = 0x7f;
    heap = 0;
    heapMemory = 0;
    heapLevel = 0;
    archiveInMemory = 0;
    firstLoad = 1;
    soundMode = 0;
    captureBuffer = new u8[0x1020];
    seqArcs.reserve(0x40);
    seqs.reserve(8);
    streams.reserve(8);
    waveArcs.reserve(8);
    seqArcSeqs.reserve(0x20);
}

SoundSystem::~SoundSystem() {
    unloadArchive();
    NNS_SndCaptureStopOutputEffect();
    delete[] (u8*)captureBuffer;
}

u32 SoundSystem::seqArcLoadSize(u32 seqArcNo, u8 bankFlag, u8 waveArcFlag) {
    if (seqArcNo >= NNS_SndArcGetSeqArcCount()) {
        return 0;
    }
    const NNSSndArcSeqArcInfo* info = NNS_SndArcGetSeqArcInfo(seqArcNo);
    if (info == 0) {
        return 0;
    }
    u32 size = NNS_SndArcGetFileSize(info->fileId);
    int level = NNS_SndHeapSaveState(heap);
    if (NNS_SndArcLoadSeqArc(seqArcNo, heap)) {
        SeqArcFile* arc =
            (SeqArcFile*)NNS_SndArcGetFileAddress(NNS_SndArcGetSeqArcInfo(seqArcNo)->fileId);
        int n = NNS_SndArcGetSeqArcSeqCount(seqArcNo);
        for (int i = 0; i < n; i++) {
            u32 bank = arc->seqs[i].bankNo;
            u8 loadFlag = loadFlags[bank];
            if ((loadFlag & 5) == 0) {
                loadFlags[bank] = loadFlag | bankFlag;
                const NNSSndArcBankInfo* bankInfo = NNS_SndArcGetBankInfo(bank);
                for (int j = 0; j < 4; j++) {
                    u32 w = bankInfo->waveArcNo[j];
                    if (w != 0xffff) {
                        loadFlags[w] |= waveArcFlag;
                    }
                }
            }
        }
        u32 sum = 0;
        for (int k = 0; k < loadFlagCount; k++) {
            if (bankFlag & loadFlags[k]) {
                sum += NNS_SndArcGetFileSize(NNS_SndArcGetBankInfo(k)->fileId);
            }
            if (waveArcFlag & loadFlags[k]) {
                sum += NNS_SndArcGetFileSize(NNS_SndArcGetWaveArcInfo(k)->fileId);
            }
        }
        size += sum;
    }
    NNS_SndHeapLoadState(heap, level);
    return size;
}

u32 SoundSystem::archiveHeapSize(const char* path) {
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
        loadFlags = 0;
        heap = NNS_SndHeapCreate(mem, 0x20000);
        u32 used;
        if (heap == 0) {
            used = 0;
        } else if (!NNS_SndArcInitWithResult((NNSSndArc*)archive, path, heap, FALSE)) {
            used = 0;
        } else if (!NNS_SndArcPlayerSetup(heap)) {
            used = 0;
        } else {
            loadFlagCount = NNS_SndArcGetBankCount() > NNS_SndArcGetWaveArcCount() ? NNS_SndArcGetBankCount()
                                                                             : NNS_SndArcGetWaveArcCount();
            if (loadFlagCount > 0) {
                loadFlags = new u8[loadFlagCount];
                MI_CpuFill8(loadFlags, 0, loadFlagCount);
            }
            used = NNS_SndHeapGetSize(heap) - NNS_SndHeapGetFreeSize(heap);
        }
        size += used;
        if (size != 0) {
            seqMax = 0;
            for (i = 0; i < NNS_SndArcGetSeqCount(); i++) {
                info = NNS_SndArcGetSeqInfo(i);
                u32 seqSize;
                if (info == 0) {
                    seqSize = 0;
                } else {
                    seq = NNS_SndArcGetFileSize(info->fileId);
                    const NNSSndArcBankInfo* bankInfo = NNS_SndArcGetBankInfo(info->bankNo);
                    u32 bank = NNS_SndArcGetFileSize(bankInfo->fileId);
                    for (int j = 0; j < 4; j++) {
                        if (bankInfo->waveArcNo[j] != 0xffff) {
                            bank += NNS_SndArcGetFileSize(NNS_SndArcGetWaveArcInfo(bankInfo->waveArcNo[j])->fileId);
                        }
                    }
                    seq += bank;
                    const NNSSndArcPlayerInfo* player = NNS_SndArcGetPlayerInfo(info->playerNo);
                    seqSize = seq + player->seqMax * player->heapSize;
                }
                if (seqMax <= seqSize) {
                    seqMax = seqSize;
                }
            }
            if (NNS_SndArcGetSeqArcCount() < 1) {
                arcs = 0;
            } else {
                arcs = seqArcLoadSize(0, 1, 2);
                if (NNS_SndArcGetSeqArcCount() >= 2) {
                    u32 max = 0;
                    for (u32 i = 1; i < NNS_SndArcGetSeqArcCount(); i++) {
                        u32 arcSize = seqArcLoadSize(i, 4, 8);
                        if (max <= arcSize) {
                            max = arcSize;
                        }
                        for (int k = 0; k < loadFlagCount; k++) {
                            loadFlags[k] &= ~0xc;
                        }
                    }
                    arcs += max;
                }
            }
            size += seqMax + arcs;
            if (heap != 0) {
                NNS_SndHeapDestroy(heap);
                heap = 0;
            }
            if (loadFlags != 0) {
                delete[] loadFlags;
                loadFlags = 0;
            }
        }
        delete[] (u8*)mem;
    } else {
        u32 max = 0;
        for (u32 i = 0; i < NNS_SndArcGetSeqCount(); i++) {
            const NNSSndArcSeqInfo* info = NNS_SndArcGetSeqInfo(i);
            if (info != 0) {
                const NNSSndArcPlayerInfo* player = NNS_SndArcGetPlayerInfo(info->playerNo);
                u32 playerHeap = player->seqMax * player->heapSize;
                if (playerHeap > max) {
                    max = playerHeap;
                }
            }
        }
        size += max;
    }
    return size + 0x2000;
}

void SoundSystem::setSoundMode(int type) {
    if (heap != 0) {
        int effectType;
        switch (type) {
        case 2:
            effectType = 1;
            break;
        case 3:
            effectType = 2;
            break;
        default:
            effectType = 0;
            break;
        }
        if (type != 0) {
            if (soundMode == 0) {
                NNS_SndCaptureStartOutputEffect((void*)(((u32)captureBuffer + 0x1f) & ~0x1f), 0x1000, effectType);
            } else {
                NNS_SndCaptureChangeOutputEffect(effectType);
            }
        } else if (soundMode != 0) {
            NNS_SndCaptureStopOutputEffect();
        }
        soundMode = type;
    }
}

int SoundSystem::getSoundMode() { return soundMode; }

void SoundSystem::setSfxVolume(int volume) {
    sfxVolume = SOUND_MIN(SOUND_MAX(volume, 0), 0x7f);
    for (u32 i = soundPlaySlots.nextOf(1); i != 1; i = soundPlaySlots.nodes[i].next) {
        applyVolume(&soundPlaySlots.nodes[i]);
    }
}

int SoundSystem::getSfxVolume() { return sfxVolume; }

void SoundSystem::setMusicVolume(int volume) {
    musicVolume = SOUND_MIN(SOUND_MAX(volume, 0), 0x7f);
    for (u32 i = soundPlaySlots.nextOf(1); i != 1; i = soundPlaySlots.nodes[i].next) {
        applyVolume(&soundPlaySlots.nodes[i]);
    }
}

int SoundSystem::getMusicVolume() { return musicVolume; }

BOOL SoundSystem::loadArchive(const char* path, u32 heapSize) {
    if (heapMemory != 0) {
        return TRUE;
    }
    archiveInMemory = 0;
    if (heapSize == 0 && (heapSize = archiveHeapSize(path)) == 0) {
        return FALSE;
    }
    heapMemory = new u8[heapSize];
    heap = NNS_SndHeapCreate(heapMemory, heapSize);
    heapLevel = 0;
    heapLevel = 0;
    NNS_SndHeapClear(heap);
    if (!NNS_SndArcInitWithResult((NNSSndArc*)archive, path, heap, TRUE)) {
        return FALSE;
    }
    if (!NNS_SndArcPlayerSetup(heap)) {
        return FALSE;
    }
    if (firstLoad != 0) {
        NNS_SndArcStrmInit(10, heap);
        firstLoad = 0;
    } else {
        NNS_SndArcStrmSetupPlayer(heap);
    }
    readNames(this, &seqArcs, NNS_SndArcGetSeqArcCount, NNS_SndArcGetSeqArcSymbol);
    readNames(this, &seqs, NNS_SndArcGetSeqCount, NNS_SndArcGetSeqSymbol);
    readNames(this, &streams, NNS_SndArcGetStrmCount, NNS_SndArcGetStrmSymbol);
    readNames(this, &waveArcs, NNS_SndArcGetWaveArcCount, NNS_SndArcGetWaveArcSymbol);
    return TRUE;
}

BOOL SoundSystem::loadArchiveFromMemory(void* data, u32 size) {
    if (data == 0) {
        return FALSE;
    }
    if (heapMemory != 0) {
        return TRUE;
    }
    archiveInMemory = 1;
    NNS_SndArcInitOnMemory((NNSSndArc*)archive, data);
    if (size == 0) {
        size = archiveHeapSize(0);
    }
    heapMemory = new u8[size];
    heap = NNS_SndHeapCreate(heapMemory, size);
    heapLevel = 0;
    heapLevel = 0;
    NNS_SndHeapClear(heap);
    if (firstLoad != 0) {
        NNS_SndArcStrmInit(10, heap);
        firstLoad = 0;
    } else {
        NNS_SndArcStrmSetupPlayer(heap);
    }
    readNames(this, &seqArcs, NNS_SndArcGetSeqArcCount, NNS_SndArcGetSeqArcSymbol);
    readNames(this, &seqs, NNS_SndArcGetSeqCount, NNS_SndArcGetSeqSymbol);
    readNames(this, &streams, NNS_SndArcGetStrmCount, NNS_SndArcGetStrmSymbol);
    readNames(this, &waveArcs, NNS_SndArcGetWaveArcCount, NNS_SndArcGetWaveArcSymbol);
    return TRUE;
}

// An entry made by value (returned through the caller's buffer, so it returns nothing, where a constructor returns
// this). The entry's constructor is inlined here and the name's copy constructor stays a call, as in the ROM.
// REVISIT: what the original wrote is not known (a function like std::make_pair, whose MSL version takes both
// arguments by value?); 0x02061fc0 is the same for the 12-byte entry.
// EVIDENCE: a SoundNameEntry of name and number (readNames). Was Unk_02060e30_makeE8.
SoundNameEntry makeSoundNameEntry(const SoundNameId& name, SoundNumber no) {
    return SoundNameEntry(name, no);
}

void SoundSystem::readNames(SoundSystem* self, std::vector<SoundNameEntry>* v, u32 (*count)(),
                                 const char* (*symbol)(int)) {
    v->clear();
    int n = count();
    for (int i = 0; i < n; i++) {
        SoundNameId name(symbol(i));
        // REVISIT: the number is passed as a struct copied from the counter itself (the ROM keeps i in memory and
        // copies it with ldmia); what the original's type and expression were is not known.
        v->push_back(makeSoundNameEntry(name, *(SoundNumber*)&i));
    }
}

void SoundSystem::unloadArchive() {
    seqArcs.clear();
    seqs.clear();
    streams.clear();
    waveArcs.clear();
    seqArcSeqs.clear();
    if (heap != 0) {
        NNS_SndHeapDestroy(heap);
        heap = 0;
    }
    if (heapMemory != 0) {
        delete[] (u8*)heapMemory;
        heapMemory = 0;
    }
}

// EVIDENCE: a SeqArcSeqEntry of name and sequence (loadSeqArc). Was Unk_02060e30_makeE12.
SeqArcSeqEntry makeSeqArcSeqEntry(const SoundNameId& name, SeqArcSeqInfo seq) {
    return SeqArcSeqEntry(name, seq);
}

void SoundSystem::loadSeqArc(u32 seqArcNo) {
    if (archiveInMemory == 0) {
        heapLevel = NNS_SndHeapSaveState(heap);
        if (!NNS_SndArcLoadSeqArc(seqArcNo, heap)) {
            OS_Terminate();
        }
        SeqArcFile* arc =
            (SeqArcFile*)NNS_SndArcGetFileAddress(NNS_SndArcGetSeqArcInfo(seqArcNo)->fileId);
        int n = NNS_SndArcGetSeqArcSeqCount(seqArcNo);
        u32 last = 0xffffffff;
        for (int i = 0; i < n; i++) {
            SeqArcFileSeq* seqEntry = &arc->seqs[i];
            const char* sym = NNS_SndArcGetSeqArcIdxSymbol(seqArcNo, i);
            if (*sym != 0) {
                {
                    SeqArcSeqInfo seq;
                    seq.seqArcNo = seqArcNo;
                    seq.seqNo = i;
                    seq.heapLevel = heapLevel;
                    SoundNameId name(sym);
                    seqArcSeqs.push_back(makeSeqArcSeqEntry(name, seq));
                }
                if (seqEntry->offset != 0xffffffff) {
                    u32 bank = seqEntry->bankNo;
                    if (bank != last) {
                        if (NNS_SndArcGetFileAddress(NNS_SndArcGetBankInfo(bank)->fileId) == 0) {
                            NNS_SndArcLoadBank(bank, heap);
                        }
                        last = bank;
                    }
                }
            }
        }
    }
}

void SoundSystem::load(const SoundNameId& name) {
    u32 i = findSoundName(seqArcs, name);
    if (i != seqArcs.size()) {
        NNS_SndHeapGetFreeSize(heap);
        loadSeqArc(seqArcs[i].soundNo.unk_00);
        NNS_SndHeapGetFreeSize(heap);
        return;
    }
    i = findSoundName(seqs, name);
    if (i != seqs.size()) {
        NNS_SndHeapGetFreeSize(heap);
        u32 seqNo = seqs[i].soundNo.unk_00;
        if (archiveInMemory == 0) {
            heapLevel = NNS_SndHeapSaveState(heap);
            const NNSSndSeqParam* seqParam = NNS_SndArcGetSeqParam(seqNo);
            NNS_SndArcGetBankInfo(seqParam->bankNo);
            NNS_SndArcLoadBank(seqParam->bankNo, heap);
            NNS_SndArcLoadSeq(seqNo, heap);
        }
        NNS_SndHeapGetFreeSize(heap);
    }
}

void SoundSystem::unloadLast() {
    if (archiveInMemory == 0 && heapLevel != 0) {
        std::vector<SeqArcSeqEntry>::iterator p = seqArcSeqs.begin();
        while (p != seqArcSeqs.end()) {
            if (heapLevel == p->heapLevel.heapLevel) {
                p = seqArcSeqs.erase(p);
            } else {
                p++;
            }
        }
        NNS_SndHeapLoadState(heap, heapLevel);
        heapLevel--;
    }
}

void SoundSystem::unloadAll() {
    if (archiveInMemory == 0) {
        while (heapLevel > 0) {
            unloadLast();
        }
    }
}

u32 SoundSystem::playWave(const SoundNameId& name, u32 index) {
    u32 i = findSoundName(waveArcs, name);
    if (i == waveArcs.size()) {
        return noHandle();
    }
    SoundPlaySlot* slot = allocSlot(5);
    if (slot == 0) {
        return noHandle();
    }
    SNDWaveArc* arc = (SNDWaveArc*)NNS_SndArcGetFileAddress(NNS_SndArcGetWaveArcInfo(waveArcs[i].soundNo.unk_00)->fileId);
    if (arc == 0) {
        return noHandle();
    }
    if (index >= arc->waveCount) {
        return noHandle();
    }
    const SNDWaveData* w = SND_GetWaveDataAddress(arc, index);
    if (w == 0) {
        return noHandle();
    }
    slot->unk_04.wave = NNS_SndWaveOutAllocChannel(8);
    if (slot->unk_04.wave == 0) {
        return noHandle();
    }
    NNS_SndWaveOutStart(slot->unk_04.wave, w->param.format, w->samples, w->param.loopflag, w->param.loopstart,
                        w->param.looplen, w->param.rate, 0x7f, 0x8000, 0x40);
    slot->startFrame = frame;
    return *(u32*)&slot->unk_00;
}

u32 SoundSystem::play(const SoundNameId& name) {
    u32 i = findSoundName(seqArcSeqs, name);
    if (i == seqArcSeqs.size()) {
        return noHandle();
    }
    SoundPlaySlot* slot = allocSlot(1);
    if (slot == 0) {
        return noHandle();
    }
    SeqArcSeqEntry& seqArcSeq = seqArcSeqs[i];
    if (!NNS_SndArcPlayerStartSeqArc(&slot->unk_04.seq, seqArcSeq.heapLevel.seqArcNo, seqArcSeq.heapLevel.seqNo)) {
        freeIfLive(*(u32*)&slot->unk_00);
        return noHandle();
    }
        setVolume(*(u32*)&slot->unk_00, 0x7f);
        slot->startFrame = frame;
        return *(u32*)&slot->unk_00;
}

u32 SoundSystem::playStream(const SoundNameId& name, u8 streamIsMusic_, int fade) {
    u32 i = findSoundName(streams, name);
    if (i == streams.size()) {
        return noHandle();
    }
    SoundPlaySlot* slot = allocSlot(3);
    if (slot == 0) {
        return noHandle();
    }
    NNS_SndArcStrmStart(&slot->unk_04.strm, streams[i].soundNo.unk_00, 0);
    streamChannels = NNS_SndArcGetStrmPlayerInfo(NNS_SndArcGetStrmInfo(streams[i].soundNo.unk_00)->playerNo)->numChannels;
    streamNo = streams[i].soundNo.unk_00;
    streamIsMusic = streamIsMusic_;
    setVolume(*(u32*)&slot->unk_00, 0x7f);
    if (fade > 0) {
        NNS_SndArcStrmMoveVolume(&slot->unk_04.strm, 0x7f, secondsToFrames(fade));
    }
    slot->startFrame = frame;
    return *(u32*)&slot->unk_00;
}

u32 SoundSystem::playSequence(const SoundNameId& name, int fade) {
    u32 i = findSoundName(seqs, name);
    if (i == seqs.size()) {
        return noHandle();
    }
    u32 seqNo = seqs[i].soundNo.unk_00;
    if (NNS_SndArcGetFileAddress(NNS_SndArcGetSeqInfo(seqNo)->fileId) == 0) {
        return noHandle();
    }
    SoundPlaySlot* slot = allocSlot(2);
    if (slot == 0) {
        return noHandle();
    }
    if (!NNS_SndArcPlayerStartSeq(&slot->unk_04.seq, seqNo)) {
        freeIfLive(*(u32*)&slot->unk_00);
        return noHandle();
    }
        setVolume(*(u32*)&slot->unk_00, 0x7f);
        if (fade > 0) {
            NNS_SndPlayerMoveVolume(&slot->unk_04.seq, 0x7f, secondsToFrames(fade));
        }
        NNS_SndPlayerSetPlayerPriority(&slot->unk_04.seq, 0x7f);
        slot->startFrame = frame;
        return *(u32*)&slot->unk_00;
}

// The locals declared at the top in this order and the frames written out (not secondsToFrames) give the ROM's
// stack slots: spilled locals take slots in declaration order, a helper's result after all of them (as in
// archiveHeapSize).
u32 SoundSystem::stop(u32 handle, int fade) {
    if (!isValid(handle)) {
        return noHandle();
    }
    NNSSndHandle* seqHandle;
    u16 tracks;
    int trackNo;
    int frames;
    SoundPlaySlot* slot;
    u32 i;
    SoundId id;
    *(u32*)&id = handle;
    frames = FX_Whole(FX_MulInline(fade, FX32_CONST(60)));
    i = id.slot;
    slot = &soundPlaySlots.nodes[id.slot];
    if (id.type == 3) {
        NNS_SndArcStrmStop(&slot->unk_04.strm, frames);
    } else if (id.type == 5) {
        NNS_SndWaveOutStop(slot->unk_04.wave);
        NNS_SndWaveOutFreeChannel(slot->unk_04.wave);
    } else {
        if (frame - slot->startFrame < 8) {
            slot->stopPending = 1;
            return noHandle();
        }
        slot->stopPending = 0;
        slot->startFrame = 0;
        seqHandle = &slot->unk_04.seq;
        SNDPlayerInfo info;
        NNS_SndPlayerReadDriverPlayerInfo(seqHandle, &info);
        if (info.activeFlag) {
            tracks = info.trackBitMask;
            for (trackNo = 0; tracks != 0; trackNo++, tracks >>= 1) {
                SNDTrackInfo track;
                if ((tracks & 1) && NNS_SndPlayerReadDriverTrackInfo(seqHandle, trackNo, &track)) {
                    for (int channel = 0; channel < track.chCount; channel++) {
                        SND_StopUnlockedChannel(1 << track.channel[channel], 0);
                    }
                }
            }
        }
        NNS_SndPlayerStopSeq(seqHandle, frames);
    }
    if (fade == 0) {
        freeSlot(i);
    }
    slot->unk_00.slot = 0xfe;
    return noHandle();
}

void SoundSystem::stopAll(int fade) {
    int frames = secondsToFrames(fade);
    for (u32 i = soundPlaySlots.nextOf(1); i != 1; i = soundPlaySlots.nextOf(1)) {
        u32 j = soundPlaySlots.nextOf(1);
        SoundPlaySlot& slot = soundPlaySlots.nodes[j];
        if (slot.unk_00.type == 3) {
            NNS_SndArcStrmStop(&slot.unk_04.strm, frames);
        } else if (slot.unk_00.type == 5) {
            NNS_SndWaveOutStop(slot.unk_04.wave);
            NNS_SndWaveOutFreeChannel(slot.unk_04.wave);
        } else {
            NNS_SndPlayerStopSeq(&slot.unk_04.seq, frames);
        }
        freeSlot(soundPlaySlots.nextOf(1));
    }
}

void SoundSystem::pauseAll() {
    for (u32 i = soundPlaySlots.nextOf(1); i != 1;) {
        SoundPlaySlot& slot = soundPlaySlots.nodes[i];
        if (!slot.paused) {
            slot.paused = 1;
            if (slot.unk_00.type == 3) {
                streamPos = NNS_SndArcStrmGetCurrentPlayingPos(&slot.unk_04.strm);
                NNS_SndArcStrmStop(&slot.unk_04.strm, 0);
            } else if (slot.unk_00.type != 5) {
                NNS_SndPlayerPause(&slot.unk_04.seq, TRUE);
            }
        }
        i = soundPlaySlots.nodes[i].next;
    }
    paused = 1;
}

void SoundSystem::resumeAll() {
    if (paused != 0) {
        for (u32 i = soundPlaySlots.nextOf(1); i != 1;) {
            SoundPlaySlot& slot = soundPlaySlots.nodes[i];
            if (slot.paused) {
                slot.paused = 0;
                if (slot.unk_00.type == 3) {
                    NNS_SndArcStrmStart(&slot.unk_04.strm, streamNo, streamPos);
                } else if (slot.unk_00.type != 5) {
                    NNS_SndPlayerPause(&slot.unk_04.seq, FALSE);
                }
            }
            i = soundPlaySlots.nodes[i].next;
        }
        paused = 0;
    }
}

void SoundSystem::setPan(u32 handle, int pan) {
    if (isValid(handle)) {
        SoundId id;
        *(u32*)&id = handle;
        SoundPlaySlot& slot = soundPlaySlots.nodes[id.slot];
        slot.pan = SOUND_MIN(SOUND_MAX(pan, -0x80), 0x7f);
        s8 oldPan = slot.pan;
        switch (id.type) {
        case 1:
        case 2:
            if (oldPan != slot.appliedPan) {
                NNS_SndPlayerSetTrackPan(&slot.unk_04.seq, 0xffff, oldPan);
                slot.appliedPan = oldPan;
            }
            break;
        case 3:
            if (oldPan != slot.appliedPan) {
                if (streamChannels == 1) {
                    NNS_SndArcStrmSetChannelPan(&slot.unk_04.strm, 0, (oldPan + 0x80) >> 1);
                } else {
                    NNS_SndArcStrmSetChannelPan(&slot.unk_04.strm, 0, oldPan < 0 ? 0 : oldPan);
                    NNS_SndArcStrmSetChannelPan(&slot.unk_04.strm, 1, oldPan < 0 ? oldPan + 0x7f : 0x7f);
                }
                slot.appliedPan = oldPan;
            }
            break;
        case 5:
            if (oldPan != slot.appliedPan) {
                NNS_SndWaveOutSetPan(slot.unk_04.wave, (oldPan + 0x80) >> 1);
                slot.appliedPan = oldPan;
            }
            break;
        }
    }
}

void SoundSystem::setVolume(u32 handle, int volume) {
    if (isValid(handle)) {
        SoundId id;
        *(u32*)&id = handle;
        SoundPlaySlot* slot = &soundPlaySlots.nodes[id.slot];
        slot->volume = SOUND_MIN(SOUND_MAX(volume, 0), 0x7f);
        applyVolume(slot);
    }
}

void SoundSystem::setPitch(u32 handle, int pitch) {
    if (isValid(handle)) {
        SoundId id;
        *(u32*)&id = handle;
        SoundPlaySlot& slot = soundPlaySlots.nodes[id.slot];
        if (slot.unk_00.type == 2) {
            NNS_SndPlayerSetTrackPitch(&slot.unk_04.seq, 0xffff, pitch << 6);
        } else if (slot.unk_00.type == 1) {
            NNS_SndPlayerSetTrackPitch(&slot.unk_04.seq, 0xffff, pitch);
        } else if (slot.unk_00.type == 5) {
            NNS_SndWaveOutSetSpeed(slot.unk_04.wave, pitch + 0x8000);
        }
    }
}

void SoundSystem::setTempo(u32 handle, int tempo) {
    if (isValid(handle)) {
        SoundId id;
        *(u32*)&id = handle;
        SoundPlaySlot& slot = soundPlaySlots.nodes[id.slot];
        if (slot.unk_00.type == 2) {
            if (tempo < 1) {
                tempo = 1;
            } else if (tempo > 500) {
                tempo = 500;
            }
            NNS_SndPlayerSetTempoRatio(&slot.unk_04.seq, (tempo * 0xa3d8) >> 14);
        }
    }
}

void SoundSystem::applyVolume(SoundPlaySlot* slot) {
    switch (slot->unk_00.type) {
    case 1: {
        s8 volume = (slot->volume * sfxVolume + 0x40) >> 7;
        if (volume != slot->appliedVolume) {
            NNS_SndPlayerSetTrackVolume(&slot->unk_04.seq, 0xffff, volume);
            slot->appliedVolume = volume;
        }
        break;
    }
    case 2: {
        s8 volume = (slot->volume * musicVolume + 0x40) >> 7;
        if (volume != slot->appliedVolume) {
            NNS_SndPlayerSetTrackVolume(&slot->unk_04.seq, 0xffff, volume);
            slot->appliedVolume = volume;
        }
        break;
    }
    case 3: {
        s8 volume = (slot->volume * (streamIsMusic ? musicVolume : sfxVolume) + 0x40) >> 7;
        if (volume != slot->appliedVolume) {
            NNS_SndArcStrmSetChannelVolume(&slot->unk_04.strm, 0, volume);
            NNS_SndArcStrmSetChannelVolume(&slot->unk_04.strm, 1, volume);
            slot->appliedVolume = volume;
        }
        break;
    }
    case 5: {
        s8 volume = (slot->volume * sfxVolume + 0x40) >> 7;
        if (volume != slot->appliedVolume) {
            NNS_SndWaveOutSetVolume(slot->unk_04.wave, volume);
            slot->appliedVolume = volume;
        }
        break;
    }
    }
}

BOOL SoundSystem::isPlaying(u32 handle) {
    if (!isValid(handle)) {
        return FALSE;
    }
    SoundId id;
    *(u32*)&id = handle;
    SoundPlaySlot& slot = soundPlaySlots.nodes[id.slot];
    if (slot.unk_00.type == 3) {
        if (NNS_SndStrmHandleIsValid(&slot.unk_04.strm)) {
            return TRUE;
        }
        return FALSE;
    }
    if (slot.unk_00.type == 5) {
        if (NNS_SndWaveOutIsPlaying(slot.unk_04.wave)) {
            return TRUE;
        }
        return FALSE;
    }
    if (NNS_SndHandleIsValid(&slot.unk_04.seq)) {
        return TRUE;
    }
    return FALSE;
}

BOOL SoundSystem::isValid(u32 handle) {
    SoundId id;
    *(u32*)&id = handle;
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
    if (soundPlaySlots.nodes[i].unk_00 == id) {
        return TRUE;
    }
    return FALSE;
}

u32 SoundSystem::noHandle() { return *(u32*)&noHandleId; }

SoundPlaySlot* SoundSystem::allocSlot(int type) {
    if (!soundPlaySlots.isFull()) {
        return 0;
    }
    u32 i = soundPlaySlots.nextOf(0);
    soundPlaySlots.moveToList(1, i);
    SoundPlaySlot* slot = &soundPlaySlots.nodes[i];
    slot->unk_00.type = type;
    slot->unk_00.slot = i;
    slot->unk_00.serial = nextSerial;
    if (type == 3) {
        NNS_SndStrmHandleInit(&slot->unk_04.strm);
    } else if (type == 1 || type == 2) {
        NNS_SndHandleInit(&slot->unk_04.seq);
    }
    slot->volume = 0x7f;
    slot->pan = 0;
    slot->appliedVolume = -0x80;
    slot->appliedPan = -0x80;
    slot->stopPending = 0;
    slot->paused = 0;
    nextSerial = (nextSerial + 1) & 0xfffff;
    if (nextSerial == 0) {
        nextSerial = (nextSerial + 1) & 0xfffff;
    }
    return slot;
}

void SoundSystem::update() {
    NNS_SndMain();
    NNS_SndUpdateDriverInfo();
    if (heap != 0) {
        frame++;
        u32 next;
        for (u32 i = soundPlaySlots.nextOf(1); i != 1; i = next) {
            SoundPlaySlot& slot = soundPlaySlots.nodes[i];
            next = soundPlaySlots.nodes[i].next;
            if (slot.stopPending && frame - slot.startFrame >= 8) {
                stop(*(u32*)&slot.unk_00, 0);
            } else if (!slot.paused) {
                if (slot.unk_00.type == 3) {
                    if (!NNS_SndStrmHandleIsValid(&slot.unk_04.strm)) {
                        freeSlot(i);
                    }
                } else if (slot.unk_00.type == 5) {
                    if (!NNS_SndWaveOutIsPlaying(slot.unk_04.wave)) {
                        NNS_SndWaveOutFreeChannel(slot.unk_04.wave);
                        freeSlot(i);
                    }
                } else if (!NNS_SndHandleIsValid(&slot.unk_04.seq)) {
                    freeSlot(i);
                }
            }
        }
    }
}
