// fileSystem: the file system (src/io/file_system.cpp, 0x02075508..0x02076d24). It opens files by path (open, giving
// a FileStream: a dsRawFile with "raw:" or when no zip is used, else a dsPackedFile of the zip), tells whether one
// exists and its size, and loads files in the background: queueLoad queues a load and gives its id, getLoadState
// tells its state (1 waiting, 2 loading, 3 done, 4 failed), cancelLoad cancels it. A thread of its own
// (Thread) does the loads; wakeLoader (called each frame) wakes it, and code it runs waits through waitForWork.
#ifndef UNK_020F5720_H
#define UNK_020F5720_H

#include <nitro/types.h>

#include "mutex.h"
#include "thread.h"

struct FileStream;  // src/io/file_stream.h

// The file system's interface (vtable 0x020e0548: all pure). Slot names: each one's body in FileSystem.
// EVIDENCE: the interface of the file system (its one implementation FileSystem, below); every file of the game is
//   opened through its slot 0. Was Unk_020e0548.
struct FileSystemBase {
    virtual FileStream* open(const char* path, int mode) = 0;  // EVIDENCE: strips "raw:", lower-cases the path and makes a MemoryFile / dsRawFile (FS_OpenFile) / dsPackedFile (the zip) for it; every loader calls it. Was vf0.
    virtual BOOL exists(const char* path) = 0;  // EVIDENCE: the same choice, then dsRawFile/dsPackedFile::fileExists; the loaders test it before open. Was vf1.
    virtual s32 getFileSize(const char* path) = 0;  // EVIDENCE: the same choice, then FS_GetLength or the zip entry's uncompressed_size (-1 when missing). Was vf2.
    virtual void setUseZip(u8 zip) = 0;  // EVIDENCE: keeps the flag; when set opens "vfs.zip" with its index "vfs.dat"/"vfs.bin" (NitroMain passes 1). Was vf3.
    virtual u8 getUseZip() = 0;  // EVIDENCE: returns that flag. Was vf4.
    virtual void mountArchive(void* archive) = 0;  // EVIDENCE: NNS_FndMountArchive(.., "HRZ", archive), then FS_ChangeDir("HRZ:/"); NitroMain passes Application::getArchive(). Was vf5.
    virtual s32 queueLoad(const char* path, void* buf, s32 size) = 0;  // EVIDENCE: queues a FileLoadRequest (state 1) for the loading thread and returns its id. Was vf6.
    virtual s32 getLoadState(s32 id) = 0;  // EVIDENCE: the request's state (1 waiting, 2 loading, 3 done, 4 failed; done/failed entries are dropped when read). Was vf7.
    virtual void cancelLoad(s32 id) = 0;  // EVIDENCE: waits while the thread loads it, then erases it from both lists; resources cancel their loads in their destructors. Was vf8.
    virtual u8 isLoading() = 0;  // EVIDENCE: returns the flag run() sets while it has requests. Was vf9.
    virtual void* createMemoryFile(const char* path, u32 size) = 0;  // EVIDENCE: allocates size bytes and keeps them under path: open gives a MemoryFile of them; the track receive screen puts a received file there. Was vf10.
    virtual void freeMemoryFile(void* buf) = 0;  // EVIDENCE: deletes that buffer and forgets the file. Was vf11.
    // EVIDENCE: clears v and fills it with the packed index's listDir(a, v) (none without the zip index); v: a
    //   std::vector<u32> (src/io/file_system.cpp). Was vf12.
    virtual void listDir(u32 dirName, void* out) = 0;
    // REVISIT: declared (not virtual) because the ROM's destructor stores this class's vtable last, which the
    // implicit destructor does not do.
    ~FileSystemBase() {}
};

// Holds a mutex locked while it lives.
// EVIDENCE: locks the file system's request mutex (queueMutex) for queueLoad/getLoadState/cancelLoad. Was
//   Unk_02075508_Lock.
// REVISIT: a guess. A guard object explains the unused stack word the ROM's queueLoad, getLoadState and cancelLoad have (an aggregate
// gets a slot, then lives in registers) and the unlock before each return.
struct FileSystemLock {
    Mutex* mutex;  // EVIDENCE: the mutex the constructor locks and the destructor unlocks. Was unk_00.
    FileSystemLock(Mutex* mutex_) : mutex(mutex_) { mutex->lock(); }
    ~FileSystemLock() { mutex->unlock(); }
};

// An entry of the zip index's tree (8 bytes; the constructor is 0x02088b64).
// EVIDENCE: an entry of PackedFileIndex's tree (name offset, next sibling, first child, word index); constructor 0x02088b64. Was Unk_02088b08_E.
struct PackedFileEntry {
    u16 nameOffset;  // EVIDENCE: the name's offset in names (the low 16 bits; bit 16 is wordIndex's bit 15); find compares the name there. Was unk_00.
    u16 nextSibling;  // EVIDENCE: the next entry at the same level, 0xffff for none (find and listDir walk it). Was unk_02.
    u16 firstChild;  // EVIDENCE: the first entry below this one, 0xffff for none (find starts there). Was unk_04.
    u16 wordIndex;  // EVIDENCE: bits 0..14: find returns &entryWords.data[wordIndex & 0x7fff]. Was unk_06.

    PackedFileEntry() : nameOffset(0), nextSibling(0xffff), firstChild(0xffff), wordIndex(0xffff) {}
};

// An array the zip index holds: its entries, a count (0 when made) and the number it was made for.
template <class T>
// EVIDENCE: PackedFileIndex's tables (entries, entryWords): data and size. Was Unk_02088b08_A.
struct PackedFileArray {
    T* data;  // EVIDENCE: new T[n] (the constructor); getEntries/getEntryWords/getNames return it and openZip reads the tables into it. Was unk_00.
    u32 unk_04;  // NOTE: 0 from the constructor; nothing else touches it.
    u32 size;  // EVIDENCE: the constructor's n; openZip sets it again to the count read (func_0208889c/98/94). Was unk_08.

    PackedFileArray(int count) : data(0), unk_04(0), size(count) { data = new T[count]; }
    ~PackedFileArray() {
        delete[] data;
        data = 0;
    }
};

// What the zip's index file holds (0x2c bytes; its functions 0x02088894..0x02088b78, src/io/packed_file_index.cpp): the
// tree's entries, a table of words, the names, and the root entry.
// EVIDENCE: the index of the packed files (vfs.zip), read by FileSystem::openZip from vfs.dat (its three counts) and
//   vfs.bin (the tables); find(name) gives a file's central directory offset. Was Unk_02088b08.
struct PackedFileIndex {
    PackedFileArray<PackedFileEntry> entries;  // EVIDENCE: the tree's entries (getEntries; vfs.bin's first table, w of them). Was unk_00.
    PackedFileArray<u32> entryWords;  // EVIDENCE: the table of words find returns from (getEntryWords; the central directory offsets). Was unk_0C.
    PackedFileArray<char> names;  // EVIDENCE: the entries' names (getNames; find compares them). Was unk_18.
    PackedFileEntry root;  // EVIDENCE: the root entry (read first from vfs.bin); find and listDir start from it. Was unk_24.

    PackedFileIndex(int entryCount, int wordCount, int namesSize);
    void setNameCount(int size);
    void setEntryWordCount(int size);
    void setEntryCount(int size);
    s32 wordByteSize();
    s32 entryByteSize();
    void* getNames();
    u32* getEntryWords();
    void* getEntries();
    void listDir(u32 dirName, void* out);
    u32* find(const char* name);  // EVIDENCE: walks the tree by the path's parts and returns the entry's word (FileSystem::findPackedEntry). Was func_02088a48.
};

// ---- the two lists of loads: a fixed number of entries in arrays, linked by index ----

// A queued load (0x50 bytes).
// EVIDENCE: what FileSystem::queueLoad queues (path, buffer, size, id, state) and run takes. Was Unk_02075508_E50.
struct FileLoadRequest {
    char path[0x40];  // EVIDENCE: strcpy'd from queueLoad's path, opened by run. Was unk_00.
    void* buffer;     // EVIDENCE: run reads the file into it. Was unk_40.
    s32 size;         // EVIDENCE: the bytes run reads (read must give that many). Was unk_44.
    s32 id;           // EVIDENCE: what queueLoad returns; getLoadState/cancelLoad find it. Was unk_48.
    s32 state;        // EVIDENCE: 1 waiting (set by queueLoad), returned by getLoadState. Was unk_4C.

    FileLoadRequest() : buffer(0), size(0), id(-1) {}
    ~FileLoadRequest() {}
};
// A load's state (8 bytes).
// EVIDENCE: run's record of a taken load (id, state 2/3/4) that getLoadState reads. Was Unk_02075508_E8.
struct FileLoadStatus {
    s32 id;     // EVIDENCE: the request's id. Was unk_00.
    s32 state;  // EVIDENCE: 2 loading, then 3 done or 4 failed (run); getLoadState returns it. Was unk_04.

    FileLoadStatus() : id(-1) {}
    ~FileLoadStatus() {}
};

// EVIDENCE: FileLoadRequestList's arrays: the entries and each one's previous and next index (-1 free). Was
//   Unk_02075508_Arr50.
struct FileLoadRequestSlots {
    FileLoadRequest* entries;  // EVIDENCE: the entries (reset makes capacity of them; get returns &entries[index]). Was unk_00.
    s16* prev;  // EVIDENCE: each entry's previous entry, -1 free (erase relinks through it). Was unk_04.
    s16* next;  // EVIDENCE: each entry's next entry, -1 free (the iterators step through it). Was unk_08.
};
// EVIDENCE: as FileLoadRequestSlots for FileLoadStatusList. Was Unk_02075508_Arr8.
struct FileLoadStatusSlots {
    FileLoadStatus* entries;  // EVIDENCE: as FileLoadRequestSlots. Was unk_00.
    s16* prev;  // EVIDENCE: as FileLoadRequestSlots. Was unk_04.
    s16* next;  // EVIDENCE: as FileLoadRequestSlots. Was unk_08.
};

// The lists' iterators (vtables 0x020e053c and 0x020e0528): a class template, which gives the ROM's order of their
// copies (get and advance of both, then next, which calls the template's own constructor, in a later round).
// EVIDENCE: an index into a slot list's arrays (FileLoadRequestSlots, PolledTaskSlots): get gives the entry, next and
//   advance follow the next-index array (the loops step with advance(0)). Was Unk_02075508_Iter; the typedefs
//   FileLoadRequestIter and FileLoadStatusIter were Unk_020e053c and Unk_020e0528 (their vtables).
// EVIDENCE (slots): next (0) steps once; advance (1) steps n + 1 times (the loops pass 0); get (2) returns the
//   entry. NOTE: next and advance return a new iterator one entry past the place they stepped to, not at it (no
//   caller uses it: the loops call next(0) / advance(0) for the step). Were vf0, vf1, vf2.
template <class E, class A>
struct SlotListIter {
    s16 index;  // EVIDENCE: the entry it is at (get returns slots->entries[index]; next/advance follow slots->next). Was unk_04.
    A* slots;  // EVIDENCE: the list's arrays (the lists pass &slots). Was unk_08.
    SlotListIter(s16 index_, A* slots_) : index(index_), slots(slots_) {}
    virtual SlotListIter next(int) {
        index = slots->next[index];
        return SlotListIter(slots->next[index], slots);
    }
    virtual SlotListIter advance(int n) {
        for (n++; n != 0; n--) {
            index = slots->next[index];
        }
        return SlotListIter(slots->next[index], slots);
    }
    virtual E* get() { return &slots->entries[index]; }
};
typedef SlotListIter<FileLoadRequest, FileLoadRequestSlots> FileLoadRequestIter;
typedef SlotListIter<FileLoadStatus, FileLoadStatusSlots> FileLoadStatusIter;

// A list of up to capacity entries: count of them, from head to tail, and a free entry freeSlot.
// EVIDENCE: FileSystem::queuedLoads' type: a list of FileLoadRequest in fixed arrays linked by index (push_back,
//   erase, pop_front). Was Unk_02075508_List50.
struct FileLoadRequestList {
    u32 capacity;  // EVIDENCE: the entries the arrays have room for (reset's capacity_); push_back fails at count == capacity. Was unk_00.
    u32 count;  // EVIDENCE: counted up by push_back, down by erase / pop_front; clear pops until 0. Was unk_04.
    s16 head;  // EVIDENCE: the first entry (begin, front, pop_front). Was unk_08.
    s16 tail;  // EVIDENCE: the last entry (push_back links after it). Was unk_0A.
    s16 freeSlot;  // EVIDENCE: the entry push_back fills next (findFree), also end(). Was unk_0C.
    FileLoadRequestSlots slots;  // EVIDENCE: the entries and their links (reset makes them). Was unk_10.

    // REVISIT: through a local pointer, as the wireless layer's list (src/network/wireless_layer.cpp): the ROM fills it
    // through a pointer to it.
    FileLoadRequestList() {
        FileLoadRequestList* list = this;
        list->capacity = 0;
        list->count = 0;
        list->head = 0;
        list->tail = 0;
        list->freeSlot = 0;
        list->slots.entries = 0;
        list->slots.prev = 0;
        list->slots.next = 0;
    }
    // Room for capacity_ entries, all free.
    // EVIDENCE: frees and makes the arrays for capacity_ entries, all free (FileSystem's constructor: 8). Was func_reset.
    void reset(const u32& capacity_) {
        u32 newCapacity = capacity_;
        delete[] (u8*)slots.entries;
        delete[] slots.prev;
        delete[] slots.next;
        slots.entries = (FileLoadRequest*)new u8[newCapacity * sizeof(FileLoadRequest)];
        slots.prev = new s16[newCapacity];
        slots.next = new s16[newCapacity];
        for (u32 i = 0; i < newCapacity; i++) {
            slots.next[i] = -1;
            slots.prev[i] = slots.next[i];
        }
        capacity = newCapacity;
        count = 0;
        head = 0;
        freeSlot = head;
        tail = freeSlot;
    }
    FileLoadRequestIter begin() { return FileLoadRequestIter(head, &slots); }
    FileLoadRequestIter end() { return FileLoadRequestIter(freeSlot, &slots); }
    // EVIDENCE: the first entry whose previous and next are -1, other than skip; push_back's new free entry.
    //   Was func_findFree.
    s16 findFree(int skip) {
        for (u32 i = 0; i < capacity; i++) {
            if (slots.next[i] == -1 && slots.prev[i] == -1 && i != skip) {
                return i;
            }
        }
        return -1;
    }
    FileLoadRequest front() { return slots.entries[head]; }
    bool push_back(const FileLoadRequest& entry) {
        if (count == capacity) {
            return false;
        }
        FileLoadRequest* n = new (&slots.entries[freeSlot]) FileLoadRequest(entry);
        *n = entry;
        if (count != 0) {
            slots.prev[freeSlot] = tail;
        } else {
            slots.prev[freeSlot] = -1;
        }
        slots.next[tail] = freeSlot;
        tail = freeSlot;
        freeSlot = findFree(freeSlot);
        slots.next[tail] = freeSlot;
        count++;
        return true;
    }
    FileLoadRequestIter erase(s16 slot) {
        slots.entries[slot].~FileLoadRequest();
        if (freeSlot == -1) {
            freeSlot = slot;
            slots.next[tail] = freeSlot;
        }
        if (slot == tail && count > 1) {
            tail = slots.prev[slot];
        }
        s16 prev = slots.prev[slot];
        s16 next = slots.next[slot];
        slots.prev[slot] = -1;
        slots.next[slot] = -1;
        if (slot == head) {
            head = next;
            if (head == -1) {
                head = freeSlot;
            }
            if (count == 1) {
                tail = head;
            }
            slots.prev[head] = -1;
        }
        if (prev != -1) {
            slots.next[prev] = next;
        }
        if (next != -1) {
            slots.prev[next] = prev;
        }
        count--;
        return FileLoadRequestIter(next, &slots);
    }
    void pop_front() {
        if (count != 0) {
            slots.entries[head].~FileLoadRequest();
            if (freeSlot == -1) {
                freeSlot = head;
            }
            s16 n = slots.next[head];
            if (n == -1) {
                n = freeSlot;
            }
            if (count == 1) {
                tail = n;
            }
            slots.next[head] = -1;
            slots.prev[head] = -1;
            slots.prev[n] = -1;
            if (count != 1) {
                slots.next[tail] = freeSlot;
            }
            head = n;
            count--;
        }
    }
    void clear() {
        while (count != 0) {
            pop_front();
        }
    }
    ~FileLoadRequestList() {
        clear();
        delete[] (u8*)slots.entries;
        delete[] slots.prev;
        delete[] slots.next;
    }
};
// EVIDENCE: FileSystem::loadStates' type: as FileLoadRequestList for FileLoadStatus. Was Unk_02075508_List8.
struct FileLoadStatusList {
    u32 capacity;  // EVIDENCE: the entries the arrays have room for (reset's capacity_); push_back fails at count == capacity. Was unk_00.
    u32 count;  // EVIDENCE: counted up by push_back, down by erase / pop_front; clear pops until 0. Was unk_04.
    s16 head;  // EVIDENCE: the first entry (begin, front, pop_front). Was unk_08.
    s16 tail;  // EVIDENCE: the last entry (push_back links after it). Was unk_0A.
    s16 freeSlot;  // EVIDENCE: the entry push_back fills next (findFree), also end(). Was unk_0C.
    FileLoadStatusSlots slots;  // EVIDENCE: the entries and their links (reset makes them). Was unk_10.

    // REVISIT: through a local pointer, as the wireless layer's list (src/network/wireless_layer.cpp): the ROM fills it
    // through a pointer to it.
    FileLoadStatusList() {
        FileLoadStatusList* list = this;
        list->capacity = 0;
        list->count = 0;
        list->head = 0;
        list->tail = 0;
        list->freeSlot = 0;
        list->slots.entries = 0;
        list->slots.prev = 0;
        list->slots.next = 0;
    }
    // Room for capacity_ entries, all free.
    // EVIDENCE: frees and makes the arrays for capacity_ entries, all free (FileSystem's constructor: 8). Was func_reset.
    void reset(const u32& capacity_) {
        u32 newCapacity = capacity_;
        delete[] (u8*)slots.entries;
        delete[] slots.prev;
        delete[] slots.next;
        slots.entries = (FileLoadStatus*)new u8[newCapacity * sizeof(FileLoadStatus)];
        slots.prev = new s16[newCapacity];
        slots.next = new s16[newCapacity];
        for (u32 i = 0; i < newCapacity; i++) {
            slots.next[i] = -1;
            slots.prev[i] = slots.next[i];
        }
        capacity = newCapacity;
        count = 0;
        head = 0;
        freeSlot = head;
        tail = freeSlot;
    }
    FileLoadStatusIter begin() { return FileLoadStatusIter(head, &slots); }
    FileLoadStatusIter end() { return FileLoadStatusIter(freeSlot, &slots); }
    // EVIDENCE: the first entry whose previous and next are -1, other than skip; push_back's new free entry.
    //   Was func_findFree.
    s16 findFree(int skip) {
        for (u32 i = 0; i < capacity; i++) {
            if (slots.next[i] == -1 && slots.prev[i] == -1 && i != skip) {
                return i;
            }
        }
        return -1;
    }
    FileLoadStatus front() { return slots.entries[head]; }
    bool push_back(const FileLoadStatus& entry) {
        if (count == capacity) {
            return false;
        }
        FileLoadStatus* n = new (&slots.entries[freeSlot]) FileLoadStatus(entry);
        *n = entry;
        if (count != 0) {
            slots.prev[freeSlot] = tail;
        } else {
            slots.prev[freeSlot] = -1;
        }
        slots.next[tail] = freeSlot;
        tail = freeSlot;
        freeSlot = findFree(freeSlot);
        slots.next[tail] = freeSlot;
        count++;
        return true;
    }
    FileLoadStatusIter erase(s16 slot) {
        slots.entries[slot].~FileLoadStatus();
        if (freeSlot == -1) {
            freeSlot = slot;
            slots.next[tail] = freeSlot;
        }
        if (slot == tail && count > 1) {
            tail = slots.prev[slot];
        }
        s16 prev = slots.prev[slot];
        s16 next = slots.next[slot];
        slots.prev[slot] = -1;
        slots.next[slot] = -1;
        if (slot == head) {
            head = next;
            if (head == -1) {
                head = freeSlot;
            }
            if (count == 1) {
                tail = head;
            }
            slots.prev[head] = -1;
        }
        if (prev != -1) {
            slots.next[prev] = next;
        }
        if (next != -1) {
            slots.prev[next] = prev;
        }
        count--;
        return FileLoadStatusIter(next, &slots);
    }
    void pop_front() {
        if (count != 0) {
            slots.entries[head].~FileLoadStatus();
            if (freeSlot == -1) {
                freeSlot = head;
            }
            s16 n = slots.next[head];
            if (n == -1) {
                n = freeSlot;
            }
            if (count == 1) {
                tail = n;
            }
            slots.next[head] = -1;
            slots.prev[head] = -1;
            slots.prev[n] = -1;
            if (count != 1) {
                slots.next[tail] = freeSlot;
            }
            head = n;
            count--;
        }
    }
    void clear() {
        while (count != 0) {
            pop_front();
        }
    }
    ~FileLoadStatusList() {
        clear();
        delete[] (u8*)slots.entries;
        delete[] slots.prev;
        delete[] slots.next;
    }
};

// ---- the file system ----

struct NNSFndArchive;

// EVIDENCE: the game's file system: open/exists/getFileSize by path over the ROM's FS ("raw:" paths) or the zip
//   vfs.zip (unzOpen; index vfs.dat/vfs.bin), the "HRZ" archive mount, a thread that loads queued files; every
//   resource loader opens its file through fileSystem->open. Was Unk_020f5720.
struct FileSystem : FileSystemBase, Thread {
    FileLoadRequestList queuedLoads;  // EVIDENCE: queueLoad pushes, run pops. Was unk_1CCC.
    FileLoadStatusList loadStates;    // EVIDENCE: run's states of the loads taken; getLoadState reads. Was unk_1CE8.
    Mutex queueMutex;          // EVIDENCE: locked by queueLoad/getLoadState/cancelLoad. Was unk_1D04.
    Mutex unk_1D20;  // NOTE: constructed and destroyed with the object; no code here locks it.
    s32 currentLoad;     // EVIDENCE: the id run is loading (-1 none); cancelLoad waits on it. Was unk_1D3C.
    u8 loading;          // EVIDENCE: set by run while requests are queued; isLoading returns it. Was unk_1D40.
    s32 nextLoadId;      // EVIDENCE: queueLoad's next id (wraps after 0x800). Was unk_1D44.
    u8 useZip;           // EVIDENCE: setUseZip's flag; without it open uses the ROM FS. Was unk_1D48.
    u8 zipOpen;          // EVIDENCE: unzOpen("vfs.zip") succeeded. Was unk_1D49.
    void* zipFile;       // EVIDENCE: the unzFile of vfs.zip (dsPackedFile reads its central directory). Was unk_1D4C.
    PackedFileIndex* zipIndex;  // EVIDENCE: made from vfs.dat's counts, filled from vfs.bin. Was unk_1D50.
    u32 unk_1D54;  // NOTE: only the constructor writes it (0).
    u8* memoryFile;              // EVIDENCE: createMemoryFile's buffer (open makes a MemoryFile of it). Was unk_1D58.
    char memoryFileName[0x80];   // EVIDENCE: its path, normalized. Was unk_1D5C.
    u32 memoryFileSize;          // EVIDENCE: its size. Was unk_1DDC.
    u8 unk_1DE0;  // NOTE: only the constructor writes it (0).

    FileSystem();
    // REVISIT: run() is declared before the destructor for the vtable's order (run, then D1, D0, after the
    // interface's slots); where the original declared them is not known.
    virtual int run();
    virtual ~FileSystem();
    // EVIDENCE: makes the one FileSystem (fileSystemObject), points fileSystem at it, sets up the dsRawFile and
    //   dsPackedFile pools, creates and starts its thread; NitroMain calls it at start. Was func_02076560.
    static void create();
    virtual FileStream* open(const char* path, int mode);
    virtual BOOL exists(const char* path);
    virtual s32 getFileSize(const char* path);
    virtual void* createMemoryFile(const char* path, u32 size);
    virtual void freeMemoryFile(void* buf);
    virtual void mountArchive(void* archive);
    virtual void setUseZip(u8 zip);
    void openZip(const char* zip, const char* dat, const char* bin);  // EVIDENCE: reads the index ("%d, %d, %d" from dat, the tables from bin) into a PackedFileIndex, then unzOpen(zip). Was func_02075f38.
    u32* findPackedEntry(const char* name);  // EVIDENCE: the zip index's entry for the name: its central directory offset (dsPackedFile locates the file with it). Was func_02075f18.
    // EVIDENCE: zipIndex->getEntryWords() (0 without the zip); the zip reader takes an entry's index as its offset
    //   from it (src/io/packed_file.cpp). Was func_02075ef8.
    u32* getPackedEntryWords();
    // NOTE: zipIndex->listDir(a, v) into a cleared vector; no caller known (slot 12 unread in the workbench sessions).
    virtual void listDir(u32 dirName, void* out);
    virtual s32 queueLoad(const char* path, void* buf, s32 size);
    virtual s32 getLoadState(s32 id);
    virtual void cancelLoad(s32 id);
    virtual u8 isLoading();
    void waitForWork();  // EVIDENCE: on the loading thread only: OS_ReceiveMessage (blocking) on its queue; run and dsPackedFile::read call it. Was func_0207586c.
    void wakeLoader();   // EVIDENCE: OS_SendMessage to the loading thread when requests are queued or it is loading; NitroMain calls it each frame. Was func_0207583c.
    virtual u8 getUseZip();
};

extern "C" FileSystem* fileSystem;

#endif
