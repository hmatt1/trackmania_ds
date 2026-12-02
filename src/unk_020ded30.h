// The sound object's names, entries, interface Unk_020f35d8 and class Unk_020ded30 (src/unk_02060e30.cpp has
// the functions). The text stands where it stood in src/unk_02060e30.cpp, after the pool's definition.
#ifndef UNK_020DED30_H
#define UNK_020DED30_H

#include "unk_027e050c.h"

extern Unk_027e050c data_027e050c;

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
    virtual u32 vf12(u32 h, int fade) = 0;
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
    virtual u32 vf12(u32 h, int fade);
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

#endif
