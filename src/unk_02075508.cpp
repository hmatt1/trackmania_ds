// 0x02075508..0x02076d24 (.text), 0x020e04bc..0x020e05b8 (.data), 0x020fbf94..0x020fc04c (.bss): one translation
// unit, Thumb.
//
// The file system fileSystem (src/unk_020f5720.h): files by path from the ROM's file system or from its zip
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

#include "unk_0208a190.h"

static u8 openingZip;  // EVIDENCE: set to 1 around unzOpen("vfs.zip") in openZip. Was data_020fbf94.
// EVIDENCE: the one FileSystem, made by create (which points fileSystem at it). Was data_020fbf98.
static FileSystem* fileSystemObject;
// EVIDENCE: the loading thread's message queue (wakeLoader sends, waitForWork receives) and its 10 messages.
//   Was data_020fbf9c, data_020fbfbc.
static OSMessageQueue loaderQueue;
static OSMessage loaderMessages[10];
static NNSFndArchive hrzArchive;  // EVIDENCE: mountArchive's NNS_FndMountArchive(.., "HRZ", ..). Was data_020fbfe4.

// ---- the lists ----

// Upper case to lower case and '/' to '\\'.
// EVIDENCE: what open/exists/getFileSize/createMemoryFile do to a path before using it. Was Unk_02075508_path.
static inline void normalizePath(char* s) {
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

FileSystem::FileSystem() : Unk_0207a984(0x10) {
    currentLoad = -1;
    loading = 0;
    nextLoadId = 0;
    useZip = 0;
    zipOpen = 0;
    zipFile = 0;
    zipIndex = 0;
    unk_1D54 = 0;
    memoryFile = 0;
    memoryFileSize = 0;
    unk_1DE0 = 0;
    queuedLoads.func_reset(8);
    loadStates.func_reset(8);
}

FileSystem::~FileSystem() {
    if (zipFile != 0) {
        unzClose(zipFile);
    }
    delete zipIndex;
}

void FileSystem::create() {
    if (fileSystemObject == 0) {
        fileSystemObject = new FileSystem();
    }
    fileSystem = fileSystemObject;
    func_0207a6e4(&data_020fc090, func_0207a784(&data_020fc090, 84, 84), 84, 84);
    func_0207a6e4(&data_020fc058, func_0207a784(&data_020fc058, 32, 32), 32, 32);
    fileSystemObject->func_0207a928();
    OS_InitMessageQueue(&loaderQueue, loaderMessages, 10);
    fileSystemObject->func_0207a918();
}

FileStream* FileSystem::open(const char* path, int mode) {
    char buf[0x80];
    int n = 0x80;
    char* dst = buf;
    BOOL packed = TRUE;
    if (strnicmp(path, "raw:", 4) == 0) {
        path += 4;
        packed = FALSE;
    } else if (!useZip) {
        packed = FALSE;
    }
    while (*path != 0 && n != 0) {
        *dst++ = *path++;
        n--;
    }
    *dst = 0;
    normalizePath(buf);
    FileStream* f = 0;
    if (memoryFile != 0 && strcmp(buf, memoryFileName) == 0) {
        f = new MemoryFile(memoryFile, memoryFileSize, 0);
    } else if (!packed) {
        f = new (data_020fc090) dsRawFile(buf);
    } else if (zipOpen) {
        f = new (data_020fc058) dsPackedFile(buf, OS_GetCurrentThread() == (OSThread*)unk_1C08);
    }
    return f;
}

BOOL FileSystem::exists(const char* path) {
    char buf[0x80];
    int n = 0x80;
    char* dst = buf;
    BOOL packed = TRUE;
    if (strnicmp(path, "raw:", 4) == 0) {
        path += 4;
        packed = FALSE;
    } else if (!useZip) {
        packed = FALSE;
    }
    while (*path != 0 && n != 0) {
        *dst++ = *path++;
        n--;
    }
    *dst = 0;
    // REVISIT: the flag is negated into a variable of its own only because the ROM keeps a second flag here
    // (exists and getFileSize; open tests packed itself); the original's shape is not known.
    BOOL raw = !packed;
    normalizePath(buf);
    if (memoryFile != 0 && strcmp(buf, memoryFileName) == 0) {
        return TRUE;
    }
    if (raw) {
        return dsRawFile::fileExists(buf);
    }
    if (zipOpen) {
        return dsPackedFile::fileExists(buf);
    }
    return FALSE;
}

s32 FileSystem::getFileSize(const char* path) {
    char buf[0x80];
    int n = 0x80;
    char* dst = buf;
    BOOL packed = TRUE;
    if (strnicmp(path, "raw:", 4) == 0) {
        path += 4;
        packed = FALSE;
    } else if (!useZip) {
        packed = FALSE;
    }
    while (*path != 0 && n != 0) {
        *dst++ = *path++;
        n--;
    }
    *dst = 0;
    BOOL raw = !packed;
    normalizePath(buf);
    if (memoryFile != 0 && strcmp(buf, memoryFileName) == 0) {
        return memoryFileSize;
    }
    if (raw) {
        return dsRawFile::getFileSize(buf);
    }
    if (zipOpen) {
        return dsPackedFile::getFileSize(buf);
    }
    return -1;
}

void* FileSystem::createMemoryFile(const char* path, u32 size) {
    u8* buf = new u8[size];
    if (buf != 0) {
        memoryFile = buf;
        strcpy(memoryFileName, path);
        normalizePath(memoryFileName);
        memoryFileSize = size;
    }
    return buf;
}

void FileSystem::freeMemoryFile(void* buf) {
    delete[] (u8*)buf;
    memoryFile = 0;
    memoryFileSize = 0;
}

void FileSystem::mountArchive(void* archive) {
    if (NNS_FndMountArchive(&hrzArchive, "HRZ", archive)) {
        FS_ChangeDir("HRZ:/");
    }
}

void FileSystem::setUseZip(u8 zip) {
    useZip = zip;
    if (useZip) {
        openZip("vfs.zip", "vfs.dat", "vfs.bin");
    }
}

void FileSystem::openZip(const char* zip, const char* dat, const char* bin) {
    u8 ok;
    {
        dsRawFile z(zip);
        ok = z.opened;
    }
    int w = 0;
    int h = 0;
    int d = 0;
    if (ok) {
        dsRawFile f(dat);
        ok = f.opened;
        if (ok) {
            char buf[0x80];
            buf[0] = 0;
            f.read(buf, 0x80);
            sscanf(buf, "%d, %d, %d\n", &w, &h, &d);
            zipIndex = new PackedFileIndex(w, h, d + 2);
            f.close();
            dsRawFile g(bin);
            if (g.opened) {
                PackedFileIndex* x = zipIndex;
                g.read(&x->unk_24, x->func_020888a4());
                g.read(zipIndex->func_020888b0(), w * zipIndex->func_020888a4());
                g.read(zipIndex->func_020888ac(), h * zipIndex->func_020888a0());
                g.read(zipIndex->func_020888a8(), d);
                g.close();
                zipIndex->func_0208889c(w);
                zipIndex->func_02088898(h);
                zipIndex->func_02088894(d);
            }
        }
    }
    if (ok) {
        openingZip = 1;
        // REVISIT: through a reference only so that the zip is read back after the store, as the ROM does.
        void*& z = zipFile;
        z = unzOpen(zip, 0);
        if (z != 0) {
            zipOpen = 1;
        } else {
            zipOpen = 0;
        }
        openingZip = 0;
    }
}

u32* FileSystem::findPackedEntry(const char* name) {
    if (zipIndex != 0) {
        return zipIndex->find(name);
    }
    return 0;
}

u32* FileSystem::func_02075ef8() {
    if (zipIndex != 0) {
        return zipIndex->func_020888ac();
    }
    return 0;
}

// REVISIT: the vector's type is a guess (its clear() is all the code shows); the header takes it as void* so as not
// to include <vector> in the files that use the file system.
void FileSystem::vf12(u32 a, void* p) {
    std::vector<u32>* v = (std::vector<u32>*)p;
    v->clear();
    if (zipIndex != 0) {
        zipIndex->func_020888b4(a, v);
    }
}

s32 FileSystem::queueLoad(const char* path, void* buf, s32 size) {
    FileSystemLock lock(&queueMutex);
    FileLoadRequest r;
    strcpy(r.path, path);
    r.buffer = buf;
    r.size = size;
    r.id = nextLoadId++;
    r.state = 1;
    if (nextLoadId > 0x800) {
        nextLoadId = 0;
    }
    if (!queuedLoads.push_back(r)) {
        return -1;
    }
    return r.id;
}

s32 FileSystem::getLoadState(s32 id) {
    FileSystemLock lock(&queueMutex);
    // REVISIT: begin()/end() here and the iterators' constructors in cancelLoad give each function's registers; one way of
    // walking the lists in both would be more likely in the original.
    for (Unk_020e053c it = queuedLoads.begin(); it.unk_04 != queuedLoads.end().unk_04; it.vf1(0)) {
        FileLoadRequest* e = it.vf2();
        if (e->id == id) {
            s32 s = e->state;
            return s;
        }
    }
    for (Unk_020e0528 it = loadStates.begin(); it.unk_04 != loadStates.end().unk_04; it.vf1(0)) {
        FileLoadStatus* e = it.vf2();
        if (e->id == id) {
            s32 s = e->state;
            switch (s) {
            case 3:
            case 4:
                loadStates.erase(it.unk_04);
                break;
            }
            return s;
        }
    }
    return 0;
}

void FileSystem::cancelLoad(s32 id) {
    if (id != -1) {
        while (currentLoad == id) {
            OS_SendMessage(&loaderQueue, (OSMessage)1, OS_MESSAGE_BLOCK);
        }
        FileSystemLock lock(&queueMutex);
        for (Unk_020e053c it(queuedLoads.unk_08, &queuedLoads.unk_10); it.unk_04 != queuedLoads.unk_0C;) {
            FileLoadRequest* e = it.vf2();
            if (e->id == id) {
                it = queuedLoads.erase(it.unk_04);
            } else {
                it.vf1(0);
            }
        }
        for (Unk_020e0528 it(loadStates.unk_08, &loadStates.unk_10); it.unk_04 != loadStates.unk_0C;) {
            FileLoadStatus* e = it.vf2();
            if (e->id == id) {
                it = loadStates.erase(it.unk_04);
            } else {
                it.vf1(0);
            }
        }
    }
}

u8 FileSystem::isLoading() { return loading; }

void FileSystem::waitForWork() {
    if (OS_GetCurrentThread() == (OSThread*)unk_1C08) {
        OSMessage msg;
        OS_ReceiveMessage(&loaderQueue, &msg, OS_MESSAGE_BLOCK);
    }
}

void FileSystem::wakeLoader() {
    if (queuedLoads.unk_04 != 0 || loading) {
        OS_SendMessage(&loaderQueue, (OSMessage)1, OS_MESSAGE_BLOCK);
    }
}

int FileSystem::run() {
    for (;;) {
        waitForWork();
        while (queuedLoads.unk_04 != 0) {
            loading = 1;
            if (loadStates.unk_04 < loadStates.unk_00) {
                FileLoadRequest r = queuedLoads.front();
                FileLoadStatus d;
                FileStream* f;
                BOOL failed;
                d.id = r.id;
                d.state = 2;
                loadStates.push_back(d);
                queuedLoads.pop_front();
                currentLoad = d.id;
                failed = TRUE;
                f = open(r.path, 1);
                if (f != 0) {
                    // REVISIT: the count in a local gives the ROM's compare (result first); in the if it is swapped.
                    s32 n = f->read(r.buffer, r.size);
                    if (n == r.size) {
                        failed = FALSE;
                    }
                    delete f;
                }
                for (Unk_020e0528 it = loadStates.begin(); it.unk_04 != loadStates.end().unk_04; it.vf1(0)) {
                    FileLoadStatus* e = it.vf2();
                    e->state = failed ? 4 : 3;
                }
                currentLoad = -1;
            } else {
                waitForWork();
            }
            waitForWork();
        }
        loading = 0;
        waitForWork();
    }
}

u8 FileSystem::getUseZip() { return useZip; }
