// MemoryFile: a file in memory (0x1c bytes); the data is deleted with it when ownsData is set. fileSystem's open
// makes one for its file in memory. src/network/wifi_backend_stub.cpp has its functions.
#ifndef UNK_0208A190_H
#define UNK_0208A190_H

#include <nitro/types.h>

#include "file_stream.h"

// EVIDENCE: a FileStream over a buffer (read/write memcpy at a position, bounded by the size); FileSystem::open makes
//   one for the file createMemoryFile keeps. Was Unk_0208a190.
struct MemoryFile : FileStream {
    u8* data;        // EVIDENCE: the buffer read and written; deleted with the object when ownsData. Was unk_0C.
    u32 dataSize;    // EVIDENCE: the buffer's size; getSize returns it, reads stop at it. Was unk_10.
    u32 position;    // EVIDENCE: where read/write go next; close sets it to 0. Was unk_14.
    u8 ownsData;     // EVIDENCE: the destructor deletes data when set (the constructor's third argument). Was unk_18.

    MemoryFile(void* buf, u32 size, int own);
    virtual ~MemoryFile();
    virtual BOOL isOpen();
    virtual s32 read(void* buf, s32 size);
    virtual s32 write(const void* buf, u32 size);
    virtual void close();
    virtual s32 getSize();
};

#endif
