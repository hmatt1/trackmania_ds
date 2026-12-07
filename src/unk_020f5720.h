// data_020f5720: the file system (src/unk_02075508.cpp, 0x02075508..0x02076d24). It opens files by path (vf0, giving
// an Unk_020dd150: a dsRawFile with "raw:" or when no zip is used, else a dsPackedFile of the zip), tells whether one
// exists (vf1) and its size (vf2), and loads files in the background: vf6 queues a load and gives its id, vf7 tells
// its state (1 waiting, 2 loading, 3 done, 4 failed), vf8 cancels it. A thread of its own (Unk_0207a984) does the
// loads; func_0207583c (called each frame) wakes it, and code it runs waits through func_0207586c.
#ifndef UNK_020F5720_H
#define UNK_020F5720_H

#include <nitro/types.h>

#include "unk_0207a8fc.h"
#include "unk_0207a984.h"

struct Unk_020dd150;  // src/unk_020dd150.h

// The file system's interface (vtable 0x020e0548: all pure).
struct Unk_020e0548 {
    virtual Unk_020dd150* vf0(const char* path, int mode) = 0;
    virtual BOOL vf1(const char* path) = 0;
    virtual s32 vf2(const char* path) = 0;
    virtual void vf3(u8 zip) = 0;
    virtual u8 vf4() = 0;
    virtual void vf5(void* archive) = 0;
    virtual s32 vf6(const char* path, void* buf, s32 size) = 0;
    virtual s32 vf7(s32 id) = 0;
    virtual void vf8(s32 id) = 0;
    virtual u8 vf9() = 0;
    virtual void* vf10(const char* path, u32 size) = 0;
    virtual void vf11(void* buf) = 0;
    virtual void vf12(u32 a, void* v) = 0;  // v: a std::vector<u32> (src/unk_02075508.cpp)
    // REVISIT: declared (not virtual) because the ROM's destructor stores this class's vtable last, which the
    // implicit destructor does not do.
    ~Unk_020e0548() {}
};

// Holds a mutex locked while it lives.
// REVISIT: a guess. A guard object explains the unused stack word the ROM's vf6, vf7 and vf8 have (an aggregate
// gets a slot, then lives in registers) and the unlock before each return.
struct Unk_02075508_Lock {
    Unk_0207a8fc* unk_00;
    Unk_02075508_Lock(Unk_0207a8fc* m) : unk_00(m) { unk_00->func_0207a8d8(); }
    ~Unk_02075508_Lock() { unk_00->func_0207a8c4(); }
};

// An entry of the zip index's tree (8 bytes; the constructor is 0x02088b64).
struct Unk_02088b08_E {
    u16 unk_00;  // the name's offset in the names (unk_18), its low 16 bits; bit 16 is bit 15 of unk_06
    u16 unk_02;  // the next entry at the same level, 0xffff for none
    u16 unk_04;  // the first entry below this one, 0xffff for none
    u16 unk_06;  // bits 0..14: an index into unk_0C

    Unk_02088b08_E() : unk_00(0), unk_02(0xffff), unk_04(0xffff), unk_06(0xffff) {}
};

// An array the zip index holds: its entries, a count (0 when made) and the number it was made for.
template <class T>
struct Unk_02088b08_A {
    T* unk_00;
    u32 unk_04;
    u32 unk_08;

    Unk_02088b08_A(int n) : unk_00(0), unk_04(0), unk_08(n) { unk_00 = new T[n]; }
    ~Unk_02088b08_A() {
        delete[] unk_00;
        unk_00 = 0;
    }
};

// What the zip's index file holds (0x2c bytes; its functions 0x02088894..0x02088b78, src/unk_02088894.cpp): the
// tree's entries, a table of words, the names, and the root entry.
struct Unk_02088b08 {
    Unk_02088b08_A<Unk_02088b08_E> unk_00;
    Unk_02088b08_A<u32> unk_0C;
    Unk_02088b08_A<char> unk_18;
    Unk_02088b08_E unk_24;

    Unk_02088b08(int w, int h, int d);
    void func_02088894(int d);
    void func_02088898(int h);
    void func_0208889c(int w);
    s32 func_020888a0();
    s32 func_020888a4();
    void* func_020888a8();
    u32* func_020888ac();
    void* func_020888b0();
    void func_020888b4(u32 a, void* v);
    u32* func_02088a48(const char* name);
};

// ---- the two lists of loads: a fixed number of entries in arrays, linked by index ----

// A queued load (0x50 bytes).
struct Unk_02075508_E50 {
    char unk_00[0x40];  // the path
    void* unk_40;       // the buffer
    s32 unk_44;         // its size
    s32 unk_48;         // the id
    s32 unk_4C;         // the state

    Unk_02075508_E50() : unk_40(0), unk_44(0), unk_48(-1) {}
    ~Unk_02075508_E50() {}
};
// A load's state (8 bytes).
struct Unk_02075508_E8 {
    s32 unk_00;  // the id
    s32 unk_04;  // the state

    Unk_02075508_E8() : unk_00(-1) {}
    ~Unk_02075508_E8() {}
};

struct Unk_02075508_Arr50 {
    Unk_02075508_E50* unk_00;
    s16* unk_04;  // the previous entry
    s16* unk_08;  // the next entry
};
struct Unk_02075508_Arr8 {
    Unk_02075508_E8* unk_00;
    s16* unk_04;
    s16* unk_08;
};

// The lists' iterators (vtables 0x020e053c and 0x020e0528): a class template, which gives the ROM's order of their
// copies (vf2 and vf1 of both, then vf0, which calls the template's own constructor, in a later round).
template <class E, class A>
struct Unk_02075508_Iter {
    s16 unk_04;
    A* unk_08;
    Unk_02075508_Iter(s16 i, A* a) : unk_04(i), unk_08(a) {}
    virtual Unk_02075508_Iter vf0(int) {
        unk_04 = unk_08->unk_08[unk_04];
        return Unk_02075508_Iter(unk_08->unk_08[unk_04], unk_08);
    }
    virtual Unk_02075508_Iter vf1(int n) {
        for (n++; n != 0; n--) {
            unk_04 = unk_08->unk_08[unk_04];
        }
        return Unk_02075508_Iter(unk_08->unk_08[unk_04], unk_08);
    }
    virtual E* vf2() { return &unk_08->unk_00[unk_04]; }
};
typedef Unk_02075508_Iter<Unk_02075508_E50, Unk_02075508_Arr50> Unk_020e053c;
typedef Unk_02075508_Iter<Unk_02075508_E8, Unk_02075508_Arr8> Unk_020e0528;

// A list of up to unk_00 entries: unk_04 of them, head unk_08, tail unk_0A, a free entry unk_0C.
struct Unk_02075508_List50 {
    u32 unk_00;
    u32 unk_04;
    s16 unk_08;
    s16 unk_0A;
    s16 unk_0C;
    Unk_02075508_Arr50 unk_10;

    // REVISIT: through a local pointer, as the wireless layer's list (src/unk_0206472c.cpp): the ROM fills it
    // through a pointer to it.
    Unk_02075508_List50() {
        Unk_02075508_List50* l = this;
        l->unk_00 = 0;
        l->unk_04 = 0;
        l->unk_08 = 0;
        l->unk_0A = 0;
        l->unk_0C = 0;
        l->unk_10.unk_00 = 0;
        l->unk_10.unk_04 = 0;
        l->unk_10.unk_08 = 0;
    }
    // Room for n entries, all free.
    void func_reset(const u32& n) {
        u32 m = n;
        delete[] (u8*)unk_10.unk_00;
        delete[] unk_10.unk_04;
        delete[] unk_10.unk_08;
        unk_10.unk_00 = (Unk_02075508_E50*)new u8[m * sizeof(Unk_02075508_E50)];
        unk_10.unk_04 = new s16[m];
        unk_10.unk_08 = new s16[m];
        for (u32 i = 0; i < m; i++) {
            unk_10.unk_08[i] = -1;
            unk_10.unk_04[i] = unk_10.unk_08[i];
        }
        unk_00 = m;
        unk_04 = 0;
        unk_08 = 0;
        unk_0C = unk_08;
        unk_0A = unk_0C;
    }
    Unk_020e053c begin() { return Unk_020e053c(unk_08, &unk_10); }
    Unk_020e053c end() { return Unk_020e053c(unk_0C, &unk_10); }
    s16 func_findFree(int skip) {
        for (u32 i = 0; i < unk_00; i++) {
            if (unk_10.unk_08[i] == -1 && unk_10.unk_04[i] == -1 && i != skip) {
                return i;
            }
        }
        return -1;
    }
    Unk_02075508_E50 front() { return unk_10.unk_00[unk_08]; }
    bool push_back(const Unk_02075508_E50& e) {
        if (unk_04 == unk_00) {
            return false;
        }
        Unk_02075508_E50* n = new (&unk_10.unk_00[unk_0C]) Unk_02075508_E50(e);
        *n = e;
        if (unk_04 != 0) {
            unk_10.unk_04[unk_0C] = unk_0A;
        } else {
            unk_10.unk_04[unk_0C] = -1;
        }
        unk_10.unk_08[unk_0A] = unk_0C;
        unk_0A = unk_0C;
        unk_0C = func_findFree(unk_0C);
        unk_10.unk_08[unk_0A] = unk_0C;
        unk_04++;
        return true;
    }
    Unk_020e053c erase(s16 i) {
        unk_10.unk_00[i].~Unk_02075508_E50();
        if (unk_0C == -1) {
            unk_0C = i;
            unk_10.unk_08[unk_0A] = unk_0C;
        }
        if (i == unk_0A && unk_04 > 1) {
            unk_0A = unk_10.unk_04[i];
        }
        s16 prev = unk_10.unk_04[i];
        s16 next = unk_10.unk_08[i];
        unk_10.unk_04[i] = -1;
        unk_10.unk_08[i] = -1;
        if (i == unk_08) {
            unk_08 = next;
            if (unk_08 == -1) {
                unk_08 = unk_0C;
            }
            if (unk_04 == 1) {
                unk_0A = unk_08;
            }
            unk_10.unk_04[unk_08] = -1;
        }
        if (prev != -1) {
            unk_10.unk_08[prev] = next;
        }
        if (next != -1) {
            unk_10.unk_04[next] = prev;
        }
        unk_04--;
        return Unk_020e053c(next, &unk_10);
    }
    void pop_front() {
        if (unk_04 != 0) {
            unk_10.unk_00[unk_08].~Unk_02075508_E50();
            if (unk_0C == -1) {
                unk_0C = unk_08;
            }
            s16 n = unk_10.unk_08[unk_08];
            if (n == -1) {
                n = unk_0C;
            }
            if (unk_04 == 1) {
                unk_0A = n;
            }
            unk_10.unk_08[unk_08] = -1;
            unk_10.unk_04[unk_08] = -1;
            unk_10.unk_04[n] = -1;
            if (unk_04 != 1) {
                unk_10.unk_08[unk_0A] = unk_0C;
            }
            unk_08 = n;
            unk_04--;
        }
    }
    void clear() {
        while (unk_04 != 0) {
            pop_front();
        }
    }
    ~Unk_02075508_List50() {
        clear();
        delete[] (u8*)unk_10.unk_00;
        delete[] unk_10.unk_04;
        delete[] unk_10.unk_08;
    }
};
struct Unk_02075508_List8 {
    u32 unk_00;
    u32 unk_04;
    s16 unk_08;
    s16 unk_0A;
    s16 unk_0C;
    Unk_02075508_Arr8 unk_10;

    // REVISIT: through a local pointer, as the wireless layer's list (src/unk_0206472c.cpp): the ROM fills it
    // through a pointer to it.
    Unk_02075508_List8() {
        Unk_02075508_List8* l = this;
        l->unk_00 = 0;
        l->unk_04 = 0;
        l->unk_08 = 0;
        l->unk_0A = 0;
        l->unk_0C = 0;
        l->unk_10.unk_00 = 0;
        l->unk_10.unk_04 = 0;
        l->unk_10.unk_08 = 0;
    }
    // Room for n entries, all free.
    void func_reset(const u32& n) {
        u32 m = n;
        delete[] (u8*)unk_10.unk_00;
        delete[] unk_10.unk_04;
        delete[] unk_10.unk_08;
        unk_10.unk_00 = (Unk_02075508_E8*)new u8[m * sizeof(Unk_02075508_E8)];
        unk_10.unk_04 = new s16[m];
        unk_10.unk_08 = new s16[m];
        for (u32 i = 0; i < m; i++) {
            unk_10.unk_08[i] = -1;
            unk_10.unk_04[i] = unk_10.unk_08[i];
        }
        unk_00 = m;
        unk_04 = 0;
        unk_08 = 0;
        unk_0C = unk_08;
        unk_0A = unk_0C;
    }
    Unk_020e0528 begin() { return Unk_020e0528(unk_08, &unk_10); }
    Unk_020e0528 end() { return Unk_020e0528(unk_0C, &unk_10); }
    s16 func_findFree(int skip) {
        for (u32 i = 0; i < unk_00; i++) {
            if (unk_10.unk_08[i] == -1 && unk_10.unk_04[i] == -1 && i != skip) {
                return i;
            }
        }
        return -1;
    }
    Unk_02075508_E8 front() { return unk_10.unk_00[unk_08]; }
    bool push_back(const Unk_02075508_E8& e) {
        if (unk_04 == unk_00) {
            return false;
        }
        Unk_02075508_E8* n = new (&unk_10.unk_00[unk_0C]) Unk_02075508_E8(e);
        *n = e;
        if (unk_04 != 0) {
            unk_10.unk_04[unk_0C] = unk_0A;
        } else {
            unk_10.unk_04[unk_0C] = -1;
        }
        unk_10.unk_08[unk_0A] = unk_0C;
        unk_0A = unk_0C;
        unk_0C = func_findFree(unk_0C);
        unk_10.unk_08[unk_0A] = unk_0C;
        unk_04++;
        return true;
    }
    Unk_020e0528 erase(s16 i) {
        unk_10.unk_00[i].~Unk_02075508_E8();
        if (unk_0C == -1) {
            unk_0C = i;
            unk_10.unk_08[unk_0A] = unk_0C;
        }
        if (i == unk_0A && unk_04 > 1) {
            unk_0A = unk_10.unk_04[i];
        }
        s16 prev = unk_10.unk_04[i];
        s16 next = unk_10.unk_08[i];
        unk_10.unk_04[i] = -1;
        unk_10.unk_08[i] = -1;
        if (i == unk_08) {
            unk_08 = next;
            if (unk_08 == -1) {
                unk_08 = unk_0C;
            }
            if (unk_04 == 1) {
                unk_0A = unk_08;
            }
            unk_10.unk_04[unk_08] = -1;
        }
        if (prev != -1) {
            unk_10.unk_08[prev] = next;
        }
        if (next != -1) {
            unk_10.unk_04[next] = prev;
        }
        unk_04--;
        return Unk_020e0528(next, &unk_10);
    }
    void pop_front() {
        if (unk_04 != 0) {
            unk_10.unk_00[unk_08].~Unk_02075508_E8();
            if (unk_0C == -1) {
                unk_0C = unk_08;
            }
            s16 n = unk_10.unk_08[unk_08];
            if (n == -1) {
                n = unk_0C;
            }
            if (unk_04 == 1) {
                unk_0A = n;
            }
            unk_10.unk_08[unk_08] = -1;
            unk_10.unk_04[unk_08] = -1;
            unk_10.unk_04[n] = -1;
            if (unk_04 != 1) {
                unk_10.unk_08[unk_0A] = unk_0C;
            }
            unk_08 = n;
            unk_04--;
        }
    }
    void clear() {
        while (unk_04 != 0) {
            pop_front();
        }
    }
    ~Unk_02075508_List8() {
        clear();
        delete[] (u8*)unk_10.unk_00;
        delete[] unk_10.unk_04;
        delete[] unk_10.unk_08;
    }
};

// ---- the file system ----

struct NNSFndArchive;

struct Unk_020f5720 : Unk_020e0548, Unk_0207a984 {
    Unk_02075508_List50 unk_1CCC;  // the queued loads
    Unk_02075508_List8 unk_1CE8;   // the loads' states
    Unk_0207a8fc unk_1D04;
    Unk_0207a8fc unk_1D20;
    s32 unk_1D3C;    // the load being done
    u8 unk_1D40;     // loading
    s32 unk_1D44;    // the next id
    u8 unk_1D48;     // use the zip
    u8 unk_1D49;     // the zip is open
    void* unk_1D4C;  // the packed files' zip (an unzFile)
    Unk_02088b08* unk_1D50;
    u32 unk_1D54;
    u8* unk_1D58;    // a file in memory (vf10): its data, name and size
    char unk_1D5C[0x80];
    u32 unk_1DDC;
    u8 unk_1DE0;

    Unk_020f5720();
    // REVISIT: run() is declared before the destructor for the vtable's order (run, then D1, D0, after the
    // interface's slots); where the original declared them is not known.
    virtual void run();
    virtual ~Unk_020f5720();
    static void func_02076560();  // creates the file system and starts its thread
    virtual Unk_020dd150* vf0(const char* path, int mode);
    virtual BOOL vf1(const char* path);
    virtual s32 vf2(const char* path);
    virtual void* vf10(const char* path, u32 size);
    virtual void vf11(void* buf);
    virtual void vf5(void* archive);
    virtual void vf3(u8 zip);
    void func_02075f38(const char* zip, const char* dat, const char* bin);
    u32* func_02075f18(const char* name);  // a packed file's entry: its central directory offset
    u32* func_02075ef8();                  // the first entry
    virtual void vf12(u32 a, void* v);
    virtual s32 vf6(const char* path, void* buf, s32 size);
    virtual s32 vf7(s32 id);
    virtual void vf8(s32 id);
    virtual u8 vf9();
    void func_0207586c();  // on the loading thread: waits to be woken
    void func_0207583c();  // wakes the loading thread when there is work
    virtual u8 vf4();
};

extern "C" Unk_020f5720* data_020f5720;

#endif
