// The sound object's names, entries, interface SoundSystemBase and class SoundSystem (src/sound/sound_system.cpp has
// the functions). The text stands where it stood in src/sound/sound_system.cpp, after the pool's definition.
#ifndef UNK_020DED30_H
#define UNK_020DED30_H

#include "sound_types.h"

extern SoundPlaySlotPool soundPlaySlots;

// ---- the names ----

typedef NameId<SoundNames> SoundNameId;

// A number in the archive.
// EVIDENCE: the index readNames gives each symbol of NNS_SndArcGet*Symbol (the archive's number of the name).
//   Was Unk_02060e30_No.
struct SoundNumber {
    // EVIDENCE: readNames' index i (the archive's number of the name); passed as the seqArc/seq/strm/waveArc number to
    //   loadSeqArc, NNS_SndArcStrmStart, NNS_SndArcGetWaveArcInfo. Was unk_00.
    u32 no;
};

// A sequence of a sequence archive: the archive's and the sequence's numbers, and the heap level it was loaded at.
// EVIDENCE: what loadSeqArc stores per NNS_SndArcGetSeqArcIdxSymbol name and play passes to
//   NNS_SndArcPlayerStartSeqArc. Was Unk_02060e30_Seq.
struct SeqArcSeqInfo {
    s16 seqArcNo;  // Was unk_00.
    s16 seqNo;  // Was unk_02.
    s32 heapLevel;  // Was unk_04.
};

// A name and its number in the archive (8 bytes).
// EVIDENCE: the entries of seqArcs/seqs/streams/waveArcs (readNames). Was Unk_02060e30_E8.
struct SoundNameEntry {
    SoundNameId sndName;  // Was unk_00. EVIDENCE: the SoundNameId looked up by findSoundName (sound_system.h:88: names[i].sndName == name).
    SoundNumber soundNo;  // Was unk_04. EVIDENCE: the SoundNumber (archive number) paired with the name.
    SoundNameEntry(const SoundNameId& name, SoundNumber no) : sndName(name), soundNo(no) {}
};

// A sequence archive's sequence by name (12 bytes).
// EVIDENCE: the entries of seqArcSeqs (loadSeqArc). Was Unk_02060e30_E12.
struct SeqArcSeqEntry {
    SoundNameId sndName;  // Was unk_00. EVIDENCE: the SoundNameId looked up to find this seqArcSeq entry.
    // EVIDENCE: the whole SeqArcSeqInfo (seqArcNo, seqNo, heapLevel) loadSeqArc stores; play passes its seqArcNo/seqNo to
    //   NNS_SndArcPlayerStartSeqArc, unloadLast compares its heapLevel. Was heapLevel.
    SeqArcSeqInfo info;
    SeqArcSeqEntry(const SoundNameId& name, SeqArcSeqInfo seq) : sndName(name), info(seq) {}
};


// ---- SoundSystemBase (vtable 0x020dedb0), on SoundSystemHolder (above) ----
// EVIDENCE: the interface behind the global soundSystem: every slot wraps NitroSystem sound (NNS_SndArc*,
//   NNS_SndPlayer*, NNS_SndWaveOut*); its users load "SEQARC_*" sets, play "MENU_*" effects and the music through it.
//   Slot names: each one's NNS calls in SoundSystem (src/sound/sound_system.cpp), and the vf<offset> views'
//   calls in src/sound/audio_manager.cpp. Was Unk_020f35d8.

struct SoundSystemBase : SoundSystemHolder<SoundSystemBase> {
    virtual BOOL loadArchive(const char* path, u32 heapSize) = 0;  // EVIDENCE: NNS_SndArcInitWithResult on the path (AudioManager passes "audio/sound_data.sdat") into a new heap. Was vf2.
    virtual BOOL loadArchiveFromMemory(void* data, u32 size) = 0;  // EVIDENCE: NNS_SndArcInitOnMemory on the data. Was vf3.
    virtual void unloadArchive() = 0;  // EVIDENCE: clears the name tables, NNS_SndHeapDestroy. Was vf4.
    virtual void load(const SoundNameId& name) = 0;  // EVIDENCE: loads the sequence archive (NNS_SndArcLoadSeqArc) or sequence (NNS_SndArcLoadSeq) of that name; AudioManager loads the "SEQARC_*" sets with it. Was vf5.
    virtual void unloadLast() = 0;  // EVIDENCE: NNS_SndHeapLoadState back one level, dropping that level's names. Was vf6.
    virtual void unloadAll() = 0;  // EVIDENCE: unloadLast until the heap level is 0. Was vf7.
    virtual u32 play(const SoundNameId& name) = 0;  // EVIDENCE: NNS_SndArcPlayerStartSeqArc of the named sequence-archive sequence; the menus play "MENU_SELECT" etc. with it. Was vf8.
    virtual u32 playStream(const SoundNameId& name, u8 streamIsMusic_, int fade) = 0;  // EVIDENCE: NNS_SndArcStrmStart of the named stream. Was vf9.
    virtual u32 playSequence(const SoundNameId& name, int fade) = 0;  // EVIDENCE: NNS_SndArcPlayerStartSeq of the named sequence; AudioManager plays "SEQARC_*Music" with it. Was vf10.
    virtual u32 playWave(const SoundNameId& name, u32 index) = 0;  // EVIDENCE: NNS_SndWaveOutStart of a wave of the named wave archive. Was vf11.
    virtual u32 stop(u32 handle, int fade) = 0;  // EVIDENCE: NNS_SndPlayerStopSeq/NNS_SndArcStrmStop/NNS_SndWaveOutStop of a handle; returns noHandle. Was vf12.
    virtual void stopAll(int fade) = 0;  // EVIDENCE: stops every play. Was vf13.
    virtual void pauseAll() = 0;  // EVIDENCE: NNS_SndPlayerPause(TRUE) of every play, the stream stopped at its position. Was vf14.
    virtual void resumeAll() = 0;  // EVIDENCE: NNS_SndPlayerPause(FALSE), the stream restarted where pauseAll stopped it. Was vf15.
    virtual void setPan(u32 handle, int pan) = 0;  // EVIDENCE: NNS_SndPlayerSetTrackPan/NNS_SndArcStrmSetChannelPan/NNS_SndWaveOutSetPan. Was vf16.
    virtual void setVolume(u32 handle, int volume) = 0;  // EVIDENCE: a play's volume, applied through NNS_SndPlayerSetTrackVolume etc.. Was vf17.
    virtual void setPitch(u32 handle, int pitch) = 0;  // EVIDENCE: NNS_SndPlayerSetTrackPitch/NNS_SndWaveOutSetSpeed. Was vf18.
    virtual void setTempo(u32 handle, int tempo) = 0;  // EVIDENCE: NNS_SndPlayerSetTempoRatio, clamped to 1..500. Was vf19.
    virtual BOOL isPlaying(u32 handle) = 0;  // EVIDENCE: NNS_SndHandleIsValid/NNS_SndStrmHandleIsValid/NNS_SndWaveOutIsPlaying of a handle. Was vf20.
    virtual BOOL isValid(u32 handle) = 0;  // EVIDENCE: whether a handle's id is still its slot's. Was vf21.
    virtual u32 noHandle() = 0;  // EVIDENCE: the id of no play, which the play functions return on failure. Was vf22.
    virtual void setSoundMode(int type) = 0;  // EVIDENCE: NNS_SndCaptureStartOutputEffect; ov003's "SoundModeStereo"/"Surround"/"Headphones" choice calls it. Was vf23.
    virtual int getSoundMode() = 0;  // EVIDENCE: returns what setSoundMode stored. Was vf24.
    virtual void setSfxVolume(int volume) = 0;  // EVIDENCE: the master volume of sequence-archive and wave plays; AudioManager fades sfx through it. Was vf25.
    virtual int getSfxVolume() = 0;  // EVIDENCE: returns it. Was vf26.
    virtual void setMusicVolume(int volume) = 0;  // EVIDENCE: the master volume of sequence plays; AudioManager fades the music through it. Was vf27.
    virtual int getMusicVolume() = 0;  // EVIDENCE: returns it. Was vf28.
};

// The index of the entry with the name, or the vector's size.
// EVIDENCE: see the line above; load, play, playStream, ... look names up with it. Was Unk_02060e30_find.
template <class T>
static inline u32 findSoundName(std::vector<T>& names, const SoundNameId& name) {
    for (u32 i = 0; i < names.size(); i++) {
        if (names[i].sndName == name) {
            return i;
        }
    }
    return names.size();
}

// ---- SoundSystem (vtable 0x020ded30) ----
// EVIDENCE: the one SoundSystemBase NitroMain makes: NNS_SndInit in its constructor, NNS_SndMain each frame (update),
//   the sound archive, heap and play slots. Was Unk_020ded30.

struct SoundSystem : SoundSystemBase {
    void* heapMemory;  // EVIDENCE: new u8[size], the memory NNS_SndHeapCreate gets (loadArchive). Was unk_04.
    void* captureBuffer;  // EVIDENCE: the buffer NNS_SndCaptureStartOutputEffect gets (setSoundMode). Was unk_08.
    u8 archive[0x90];  // EVIDENCE: the NNSSndArc NNS_SndArcInitWithResult/NNS_SndArcInitOnMemory set up. Was unk_0C.
    NNSSndHeapHandle heap;  // EVIDENCE: NNS_SndHeapCreate's result. Was unk_9C.
    int soundMode;  // EVIDENCE: setSoundMode/getSoundMode; ov003's "SoundModeStereo"/"Surround"/"Headphones" choice. Was unk_A0.
    u32 unk_A4;
    int heapLevel;  // EVIDENCE: NNS_SndHeapSaveState's level; unloadLast goes back one. Was unk_A8.
    u32 nextSerial;  // EVIDENCE: the serial of the next play's id (allocSlot). Was unk_AC.
    int sfxVolume;  // EVIDENCE: setSfxVolume; scales sequence-archive and wave plays (applyVolume). Was unk_B0.
    int musicVolume;  // EVIDENCE: setMusicVolume; scales sequence plays, the music (applyVolume). Was unk_B4.
    int streamNo;  // EVIDENCE: the stream number playStream starts; resumeAll restarts it. Was unk_B8.
    u32 streamPos;  // EVIDENCE: NNS_SndArcStrmGetCurrentPlayingPos when pauseAll stops the stream. Was unk_BC.
    SoundId noHandleId;  // EVIDENCE: what noHandle returns (slot 0xfe). Was unk_C0.
    u8 archiveInMemory;  // EVIDENCE: set by loadArchiveFromMemory; nothing is loaded into the heap while set. Was unk_C4.
    u8 firstLoad;  // EVIDENCE: NNS_SndArcStrmInit on the first load, NNS_SndArcStrmSetupPlayer after. Was unk_C5.
    u8 streamIsMusic;  // EVIDENCE: playStream's flag; the stream's volume is musicVolume when set, else sfxVolume. Was unk_C6.
    u8 streamChannels;  // EVIDENCE: the stream player's numChannels (playStream); 1 pans one channel (setPan). Was unk_C7.
    u8* loadFlags;  // EVIDENCE: per bank and wave archive, the flags seqArcLoadSize marks them loaded with. Was unk_C8.
    int loadFlagCount;  // EVIDENCE: the larger of NNS_SndArcGetBankCount and NNS_SndArcGetWaveArcCount (loadFlags' size). Was unk_CC.
    std::vector<SoundNameEntry> seqArcs;  // EVIDENCE: names and numbers from NNS_SndArcGetSeqArcSymbol. Was unk_D0.
    std::vector<SoundNameEntry> seqs;  // EVIDENCE: names and numbers from NNS_SndArcGetSeqSymbol. Was unk_DC.
    std::vector<SoundNameEntry> streams;  // EVIDENCE: names and numbers from NNS_SndArcGetStrmSymbol. Was unk_E8.
    std::vector<SoundNameEntry> waveArcs;  // EVIDENCE: names and numbers from NNS_SndArcGetWaveArcSymbol. Was unk_F4.
    std::vector<SeqArcSeqEntry> seqArcSeqs;  // EVIDENCE: NNS_SndArcGetSeqArcIdxSymbol's names of a loaded sequence archive (loadSeqArc); play looks them up. Was unk_100.
    u8 paused;  // EVIDENCE: set by pauseAll, cleared by resumeAll. Was unk_10C.
    u32 frame;  // EVIDENCE: counts up in update; a play's start frame. Was unk_110.

    SoundSystem();
    virtual ~SoundSystem();
    virtual BOOL loadArchive(const char* path, u32 heapSize);
    virtual BOOL loadArchiveFromMemory(void* data, u32 size);
    virtual void unloadArchive();
    virtual void load(const SoundNameId& name);
    virtual void unloadLast();
    virtual void unloadAll();
    virtual u32 play(const SoundNameId& name);
    virtual u32 playStream(const SoundNameId& name, u8 streamIsMusic_, int fade);
    virtual u32 playSequence(const SoundNameId& name, int fade);
    virtual u32 playWave(const SoundNameId& name, u32 index);
    virtual u32 stop(u32 handle, int fade);
    virtual void stopAll(int fade);
    virtual void pauseAll();
    virtual void resumeAll();
    virtual void setPan(u32 handle, int pan);
    virtual void setVolume(u32 handle, int volume);
    virtual void setPitch(u32 handle, int pitch);
    virtual void setTempo(u32 handle, int tempo);
    virtual BOOL isPlaying(u32 handle);
    virtual BOOL isValid(u32 handle);
    virtual u32 noHandle();
    virtual void setSoundMode(int type);
    virtual int getSoundMode();
    virtual void setSfxVolume(int volume);
    virtual int getSfxVolume();
    virtual void setMusicVolume(int volume);
    virtual int getMusicVolume();
    virtual void update();  // EVIDENCE: NNS_SndMain and NNS_SndUpdateDriverInfo; NitroMain calls it each frame. Was vf29.

    // EVIDENCE: the file sizes of a sequence archive with the banks and wave archives it needs (NNS_SndArcGetFileSize). Was func_02062778.
    u32 seqArcLoadSize(u32 seqArcNo, u8 bankFlag, u8 waveArcFlag);
    // EVIDENCE: the heap size loadArchive needs when given none: the largest sequence and archive loads + 0x2000. Was func_02062520.
    u32 archiveHeapSize(const char* path);
    // EVIDENCE: fills a name table from NNS_SndArcGet*Count and NNS_SndArcGet*Symbol (loadArchive). Was func_020620c8.
    static void readNames(SoundSystem* self, std::vector<SoundNameEntry>* v, u32 (*count)(),
                              const char* (*symbol)(int));
    // EVIDENCE: NNS_SndArcLoadSeqArc and its banks, its sequences' names added to seqArcSeqs (load). Was func_02061e08.
    void loadSeqArc(u32 seqArcNo);
    // EVIDENCE: a slot's volume times sfxVolume/musicVolume through NNS_SndPlayerSetTrackVolume etc. Was func_02061178.
    void applyVolume(SoundPlaySlot* slot);
    // EVIDENCE: takes a free play slot of soundPlaySlots, gives it a new id and inits its NNS handle. Was func_02060fa8.
    SoundPlaySlot* allocSlot(int type);

    // Frees slot nodeIndex: its handle released, its id cleared, back on the free list.
    void freeSlot(u32 nodeIndex) {
        if (nodeIndex != 0xfe && nodeIndex < 0x20) {
            SoundPlaySlot& slot = soundPlaySlots.nodes[nodeIndex];
            NNS_SndHandleReleaseSeq(&slot.handle.seq);
            slot.id.slot = 0xfe;
            slot.id.serial = 0;
            slot.stopPending = 0;
            soundPlaySlots.moveToList(0, nodeIndex);
        }
    }
    // Frees the slot of an id that is still the slot's.
    void freeIfLive(u32 handle) {
        SoundId id;
        *(u32*)&id = handle;
        u32 i = id.slot;
        if (i != 0xfe && (int)i < 0x20) {
            // REVISIT: the entry's address as a byte offset only so the offset is computed before the pool's
            // address, as in the ROM (nodes[nodeIndex] loads the pool first); the original may have had a pool accessor.
            SoundPlaySlot& n = *(SoundPlaySlot*)((u8*)soundPlaySlots.nodes + i * sizeof(SoundPlaySlot));
            if (n.id.serial == id.serial) {
                freeSlot(i);
            }
        }
    }
};

#endif
