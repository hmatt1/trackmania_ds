// A file (0x020dd150 is its vtable, with no functions of its own but the destructor): what fileSystem's open
// opens (src/io/file_system.h). Its constructor (inlined in the derived ones, src/io/packed_file.cpp and
// src/io/raw_file.cpp) clears unk_04 and unk_08.
// REVISIT: src/core/application.cpp includes this after its first classes, where it defined the class: included with
// the other headers, the class changes that object's code. Find which order of declarations the original had.
#ifndef UNK_020DD150_H
#define UNK_020DD150_H

#include <nitro/types.h>

// EVIDENCE: what FileSystem::open returns: an open file read by its slots (dsRawFile over FS_ReadFile, dsPackedFile
//   over unzReadCurrentFile, MemoryFile over a buffer); every loader tests isOpen, reads, closes and deletes it.
//   Was Unk_020dd150.
struct FileStream {
    u32 unk_04;
    u8 unk_08;

    FileStream() : unk_04(0), unk_08(0) {}
    virtual ~FileStream() {}
    virtual BOOL isOpen() = 0;  // EVIDENCE: dsRawFile: FS_OpenFile succeeded; dsPackedFile: the zip entry was opened; MemoryFile: TRUE. Was vf2.
    virtual s32 read(void* buf, s32 size) = 0;  // EVIDENCE: FS_ReadFile / unzReadCurrentFile / memcpy from the buffer; returns the bytes read. Was vf3.
    virtual s32 write(const void* buf, u32 size) = 0;  // EVIDENCE: MemoryFile: memcpy into the buffer at the position; dsRawFile -1, dsPackedFile 0 (read-only). Was vf4.
    virtual void close() = 0;  // EVIDENCE: FS_CloseFile / unzCloseCopy / position 0; the loaders call it after reading. Was vf5.
    virtual s32 getSize() = 0;  // EVIDENCE: FS_GetLength / the zip entry's uncompressed_size / the buffer's size. Was vf6.
};

#endif
