// 0x02075508..0x02076d24 (.text), 0x020e04bc..0x020e05b8 (.data), 0x020fbf94..0x020fc04c (.bss): one translation
// unit, Thumb.
//
// The file system data_020f5720 (src/unk_020f5720.h): files by path from the ROM's file system or from its zip
// (vfs.zip, with the index vfs.dat/vfs.bin), a file in memory, and loads queued for its own thread. The object's
// functions come in the reverse of their order here; the copies of inline functions follow the first function (in
// the object's order) that needs them.
#include <nitro.h>
#include <ctype.h>
#include <stdio.h>
#include <string.h>
#include <vector>

#include "unk_020f5720.h"
#include "unk_020dd150.h"
#include "unk_02076d24.h"
#include "unk_02076fec.h"

extern "C" {
typedef void* unzFile;
// REVISIT: the ROM passes a second argument (0) to unzOpen; the game's header must have declared one (minizip's
// unzOpen2 has a second parameter). src/game_unzip.h declares one parameter.
unzFile unzOpen(const char* path, void* filefunc);
int unzClose(unzFile file);
int strnicmp(const char* a, const char* b, size_t n);  // MSL extras (extras_string.h)
}

struct NNSFndArchive {
    FSArchive fsArchive;
    void* arcBinary;
    void* fatData;
    u32 fileImage;
};
extern "C" BOOL NNS_FndMountArchive(NNSFndArchive* archive, const char* arcName, void* arcBinary);

inline void* operator new(size_t size, Unk_020fbef4& pool) {
    return func_0207a784(&pool, size, size);
}

// A file in memory (0x1c bytes; its functions are another object's).
struct Unk_0208a190 : Unk_020dd150 {
    u8 unk_0C[0x10];
    Unk_0208a190(void* buf, u32 size, int a);
    virtual ~Unk_0208a190();
    virtual BOOL vf2();
    virtual s32 vf3(void* buf, s32 size);
    virtual s32 vf4();
    virtual void vf5();
    virtual s32 vf6();
};

static u8 data_020fbf94;  // set while unzOpen runs
static Unk_020f5720* data_020fbf98;
static OSMessageQueue data_020fbf9c;
static OSMessage data_020fbfbc[10];
static NNSFndArchive data_020fbfe4;

// ---- the lists ----

// Upper case to lower case and '/' to '\\'.
static inline void Unk_02075508_path(char* s) {
    if (s != 0) {
        u32 n = strlen(s);
        for (u32 i = 0; i < n; i++) {
            if (s[i] == '/') {
                s[i] = '\\';
            }
            if (isupper(s[i])) {
                s[i] = tolower(s[i]);
            }
        }
    }
}

Unk_020f5720::Unk_020f5720() : Unk_0207a984(0x10) {
    unk_1D3C = -1;
    unk_1D40 = 0;
    unk_1D44 = 0;
    unk_1D48 = 0;
    unk_1D49 = 0;
    unk_1D4C = 0;
    unk_1D50 = 0;
    unk_1D54 = 0;
    unk_1D58 = 0;
    unk_1DDC = 0;
    unk_1DE0 = 0;
    unk_1CCC.func_reset(8);
    unk_1CE8.func_reset(8);
}

Unk_020f5720::~Unk_020f5720() {
    if (unk_1D4C != 0) {
        unzClose(unk_1D4C);
    }
    delete unk_1D50;
}

void Unk_020f5720::func_02076560() {
    if (data_020fbf98 == 0) {
        data_020fbf98 = new Unk_020f5720();
    }
    data_020f5720 = data_020fbf98;
    func_0207a6e4(&data_020fc090, func_0207a784(&data_020fc090, 84, 84), 84, 84);
    func_0207a6e4(&data_020fc058, func_0207a784(&data_020fc058, 32, 32), 32, 32);
    data_020fbf98->func_0207a928();
    OS_InitMessageQueue(&data_020fbf9c, data_020fbfbc, 10);
    data_020fbf98->func_0207a918();
}

Unk_020dd150* Unk_020f5720::vf0(const char* path, int mode) {
    char buf[0x80];
    int n = 0x80;
    char* dst = buf;
    BOOL packed = TRUE;
    if (strnicmp(path, "raw:", 4) == 0) {
        path += 4;
        packed = FALSE;
    } else if (!unk_1D48) {
        packed = FALSE;
    }
    while (*path != 0 && n != 0) {
        *dst++ = *path++;
        n--;
    }
    *dst = 0;
    Unk_02075508_path(buf);
    Unk_020dd150* f = 0;
    if (unk_1D58 != 0 && strcmp(buf, unk_1D5C) == 0) {
        f = new Unk_0208a190(unk_1D58, unk_1DDC, 0);
    } else if (!packed) {
        f = new (data_020fc090) dsRawFile(buf);
    } else if (unk_1D49) {
        f = new (data_020fc058) dsPackedFile(buf, OS_GetCurrentThread() == (OSThread*)unk_1C08);
    }
    return f;
}

BOOL Unk_020f5720::vf1(const char* path) {
    char buf[0x80];
    int n = 0x80;
    char* dst = buf;
    BOOL packed = TRUE;
    if (strnicmp(path, "raw:", 4) == 0) {
        path += 4;
        packed = FALSE;
    } else if (!unk_1D48) {
        packed = FALSE;
    }
    while (*path != 0 && n != 0) {
        *dst++ = *path++;
        n--;
    }
    *dst = 0;
    // REVISIT: the flag is negated into a variable of its own only because the ROM keeps a second flag here
    // (vf1 and vf2; vf0 tests packed itself); the original's shape is not known.
    BOOL raw = !packed;
    Unk_02075508_path(buf);
    if (unk_1D58 != 0 && strcmp(buf, unk_1D5C) == 0) {
        return TRUE;
    }
    if (raw) {
        return dsRawFile::func_020770d4(buf);
    }
    if (unk_1D49) {
        return dsPackedFile::func_02076e90(buf);
    }
    return FALSE;
}

s32 Unk_020f5720::vf2(const char* path) {
    char buf[0x80];
    int n = 0x80;
    char* dst = buf;
    BOOL packed = TRUE;
    if (strnicmp(path, "raw:", 4) == 0) {
        path += 4;
        packed = FALSE;
    } else if (!unk_1D48) {
        packed = FALSE;
    }
    while (*path != 0 && n != 0) {
        *dst++ = *path++;
        n--;
    }
    *dst = 0;
    BOOL raw = !packed;
    Unk_02075508_path(buf);
    if (unk_1D58 != 0 && strcmp(buf, unk_1D5C) == 0) {
        return unk_1DDC;
    }
    if (raw) {
        return dsRawFile::func_02077040(buf);
    }
    if (unk_1D49) {
        return dsPackedFile::func_02076e08(buf);
    }
    return -1;
}

void* Unk_020f5720::vf10(const char* path, u32 size) {
    u8* buf = new u8[size];
    if (buf != 0) {
        unk_1D58 = buf;
        strcpy(unk_1D5C, path);
        Unk_02075508_path(unk_1D5C);
        unk_1DDC = size;
    }
    return buf;
}

void Unk_020f5720::vf11(void* buf) {
    delete[] (u8*)buf;
    unk_1D58 = 0;
    unk_1DDC = 0;
}

void Unk_020f5720::vf5(void* archive) {
    if (NNS_FndMountArchive(&data_020fbfe4, "HRZ", archive)) {
        FS_ChangeDir("HRZ:/");
    }
}

void Unk_020f5720::vf3(u8 zip) {
    unk_1D48 = zip;
    if (unk_1D48) {
        func_02075f38("vfs.zip", "vfs.dat", "vfs.bin");
    }
}

void Unk_020f5720::func_02075f38(const char* zip, const char* dat, const char* bin) {
    u8 ok;
    {
        dsRawFile z(zip);
        ok = z.unk_09;
    }
    int w = 0;
    int h = 0;
    int d = 0;
    if (ok) {
        dsRawFile f(dat);
        ok = f.unk_09;
        if (ok) {
            char buf[0x80];
            buf[0] = 0;
            f.vf3(buf, 0x80);
            sscanf(buf, "%d, %d, %d\n", &w, &h, &d);
            unk_1D50 = new Unk_02088b08(w, h, d + 2);
            f.vf5();
            dsRawFile g(bin);
            if (g.unk_09) {
                Unk_02088b08* x = unk_1D50;
                g.vf3(&x->unk_24, x->func_020888a4());
                g.vf3(unk_1D50->func_020888b0(), w * unk_1D50->func_020888a4());
                g.vf3(unk_1D50->func_020888ac(), h * unk_1D50->func_020888a0());
                g.vf3(unk_1D50->func_020888a8(), d);
                g.vf5();
                unk_1D50->func_0208889c(w);
                unk_1D50->func_02088898(h);
                unk_1D50->func_02088894(d);
            }
        }
    }
    if (ok) {
        data_020fbf94 = 1;
        // REVISIT: through a reference only so that the zip is read back after the store, as the ROM does.
        void*& z = unk_1D4C;
        z = unzOpen(zip, 0);
        if (z != 0) {
            unk_1D49 = 1;
        } else {
            unk_1D49 = 0;
        }
        data_020fbf94 = 0;
    }
}

u32* Unk_020f5720::func_02075f18(const char* name) {
    if (unk_1D50 != 0) {
        return unk_1D50->func_02088a48(name);
    }
    return 0;
}

u32* Unk_020f5720::func_02075ef8() {
    if (unk_1D50 != 0) {
        return unk_1D50->func_020888ac();
    }
    return 0;
}

// REVISIT: the vector's type is a guess (its clear() is all the code shows); the header takes it as void* so as not
// to include <vector> in the files that use the file system.
void Unk_020f5720::vf12(u32 a, void* p) {
    std::vector<u32>* v = (std::vector<u32>*)p;
    v->clear();
    if (unk_1D50 != 0) {
        unk_1D50->func_020888b4(a, v);
    }
}

s32 Unk_020f5720::vf6(const char* path, void* buf, s32 size) {
    Unk_02075508_Lock lock(&unk_1D04);
    Unk_02075508_E50 r;
    strcpy(r.unk_00, path);
    r.unk_40 = buf;
    r.unk_44 = size;
    r.unk_48 = unk_1D44++;
    r.unk_4C = 1;
    if (unk_1D44 > 0x800) {
        unk_1D44 = 0;
    }
    if (!unk_1CCC.push_back(r)) {
        return -1;
    }
    return r.unk_48;
}

s32 Unk_020f5720::vf7(s32 id) {
    Unk_02075508_Lock lock(&unk_1D04);
    // REVISIT: begin()/end() here and the iterators' constructors in vf8 give each function's registers; one way of
    // walking the lists in both would be more likely in the original.
    for (Unk_020e053c it = unk_1CCC.begin(); it.unk_04 != unk_1CCC.end().unk_04; it.vf1(0)) {
        Unk_02075508_E50* e = it.vf2();
        if (e->unk_48 == id) {
            s32 s = e->unk_4C;
            return s;
        }
    }
    for (Unk_020e0528 it = unk_1CE8.begin(); it.unk_04 != unk_1CE8.end().unk_04; it.vf1(0)) {
        Unk_02075508_E8* e = it.vf2();
        if (e->unk_00 == id) {
            s32 s = e->unk_04;
            switch (s) {
            case 3:
            case 4:
                unk_1CE8.erase(it.unk_04);
                break;
            }
            return s;
        }
    }
    return 0;
}

void Unk_020f5720::vf8(s32 id) {
    if (id != -1) {
        while (unk_1D3C == id) {
            OS_SendMessage(&data_020fbf9c, (OSMessage)1, OS_MESSAGE_BLOCK);
        }
        Unk_02075508_Lock lock(&unk_1D04);
        for (Unk_020e053c it(unk_1CCC.unk_08, &unk_1CCC.unk_10); it.unk_04 != unk_1CCC.unk_0C;) {
            Unk_02075508_E50* e = it.vf2();
            if (e->unk_48 == id) {
                it = unk_1CCC.erase(it.unk_04);
            } else {
                it.vf1(0);
            }
        }
        for (Unk_020e0528 it(unk_1CE8.unk_08, &unk_1CE8.unk_10); it.unk_04 != unk_1CE8.unk_0C;) {
            Unk_02075508_E8* e = it.vf2();
            if (e->unk_00 == id) {
                it = unk_1CE8.erase(it.unk_04);
            } else {
                it.vf1(0);
            }
        }
    }
}

u8 Unk_020f5720::vf9() { return unk_1D40; }

void Unk_020f5720::func_0207586c() {
    if (OS_GetCurrentThread() == (OSThread*)unk_1C08) {
        OSMessage msg;
        OS_ReceiveMessage(&data_020fbf9c, &msg, OS_MESSAGE_BLOCK);
    }
}

void Unk_020f5720::func_0207583c() {
    if (unk_1CCC.unk_04 != 0 || unk_1D40) {
        OS_SendMessage(&data_020fbf9c, (OSMessage)1, OS_MESSAGE_BLOCK);
    }
}

void Unk_020f5720::run() {
    for (;;) {
        func_0207586c();
        while (unk_1CCC.unk_04 != 0) {
            unk_1D40 = 1;
            if (unk_1CE8.unk_04 < unk_1CE8.unk_00) {
                Unk_02075508_E50 r = unk_1CCC.front();
                Unk_02075508_E8 d;
                Unk_020dd150* f;
                BOOL failed;
                d.unk_00 = r.unk_48;
                d.unk_04 = 2;
                unk_1CE8.push_back(d);
                unk_1CCC.pop_front();
                unk_1D3C = d.unk_00;
                failed = TRUE;
                f = vf0(r.unk_00, 1);
                if (f != 0) {
                    // REVISIT: the count in a local gives the ROM's compare (result first); in the if it is swapped.
                    s32 n = f->vf3(r.unk_40, r.unk_44);
                    if (n == r.unk_44) {
                        failed = FALSE;
                    }
                    delete f;
                }
                for (Unk_020e0528 it = unk_1CE8.begin(); it.unk_04 != unk_1CE8.end().unk_04; it.vf1(0)) {
                    Unk_02075508_E8* e = it.vf2();
                    e->unk_04 = failed ? 4 : 3;
                }
                unk_1D3C = -1;
            } else {
                func_0207586c();
            }
            func_0207586c();
        }
        unk_1D40 = 0;
        func_0207586c();
    }
}

u8 Unk_020f5720::vf4() { return unk_1D48; }
