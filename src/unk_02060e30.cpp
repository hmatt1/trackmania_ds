// 0x02060e30..0x02063748 (.text), 0x020d3880..0x020d3890 (.init), 0x020db5fc..0x020db600 (.ctor),
// 0x020ded30..0x020dee88 (.data), DTCM 0x027e0508..0x027e088c (.bss; 0x027e0508 since 2026-12-10,
// docs/2026-12-10_dtcm_notes.md): one translation unit, Thumb.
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

#include "unk_027e050c.h"


#include <nitro/dtcm_begin.h>
Unk_027e050c data_027e050c;
#include <nitro/dtcm_end.h>

#include "unk_020ded30.h"

// The Unk_020ded30 NitroMain makes (src/unk_02003000.cpp, 0x020033a0); src/unk_02063748.cpp reads it.
// REVISIT: that this object defines it is read from the DTCM order, not shown: it stands right before this
// object's pool; NitroMain's other DTCM pointers stand with their classes' files too
// (docs/2026-12-10_dtcm_notes.md).
#include <nitro/dtcm_begin.h>
Unk_020ded30* data_027e0508;
#include <nitro/dtcm_end.h>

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
u32 Unk_020ded30::vf12(u32 h, int fade) {
    if (!vf21(h)) {
        return vf22();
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
            return vf22();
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
    return vf22();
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
