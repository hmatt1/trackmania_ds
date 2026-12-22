// 0x0208a048..0x0208a1b4 (.text), 0x020d3fb4..0x020d3fd4 (.init), 0x020db648 (.ctor), 0x020e100c..0x020e1044
// (.data), 0x020ffadc..0x020ffbe0 (.bss): one translation unit, Thumb.
//
// The network layer's second backend, wifiBackend (src/network/wifi_backend.h), whose functions all do nothing; the file
// in memory MemoryFile (src/io/memory_file.h); and data_020ffae0, 64 entries nothing else refers to.
#include <nitro.h>
#include <string.h>

#include "wifi_backend.h"
#include "memory_file.h"

MemoryFile::MemoryFile(void* buf, u32 size, int own) : data((u8*)buf), dataSize(size), position(0), ownsData(own) {}

MemoryFile::~MemoryFile() {
    if (ownsData) {
        delete[] data;
        data = 0;
    }
}

void MemoryFile::close() { position = 0; }

s32 MemoryFile::read(void* buf, s32 size) {
    if (size + position > dataSize) {
        size = dataSize - position;
    }
    if (size > 0) {
        memcpy(buf, data + position, size);
    }
    position += size;
    return size;
}

s32 MemoryFile::write(const void* buf, u32 size) {
    if (position + size > dataSize) {
        size = dataSize - position;
    }
    if (size != 0) {
        memcpy(data + position, buf, size);
    }
    position += size;
    return size;
}

s32 MemoryFile::getSize() { return dataSize; }

BOOL MemoryFile::isOpen() { return TRUE; }

// NOTE: data_020ffae0's element (64 of them, unk_00 cleared by the constructor); nothing else refers to them, so
//   what they are is not shown. Kept as a placeholder.
// Was Unk_020ffae0.
struct WifiPlaceholderEntry {
    u16 unk_00;
    u16 unk_02;

    WifiPlaceholderEntry();
};

WifiPlaceholderEntry::WifiPlaceholderEntry() : unk_00(0) {}

WifiPlaceholderEntry data_020ffae0[64];

// EVIDENCE: NetworkLink sends, receives, ends and asks the player mask through it while useWifi is set (else
//   wirelessLayer). Medium: its functions are empty in this build. Was data_020ffadc.
WifiBackend* wifiBackend;

WifiBackend::WifiBackend() : Thread(16) { linkUp = 0; }

WifiBackend::~WifiBackend() {}

// NOTE: empty stub in the ROM; named from its caller (NitroMain calls it once at startup). Was func_0208a06c.
extern "C" void wifiBackendInit(WifiBackend* self) {}

int WifiBackend::run() { return 0; }

// NOTE: all empty stubs in the ROM (do nothing / return 0); the named ones are named from their callers
//   (NetworkLink's useWifi branch, see src/network/wifi_backend.h).
extern "C" {
void wifiBackendEnd(WifiBackend* self) {}
void func_0208a060(WifiBackend* self) {}
void func_0208a05c(WifiBackend* self) {}
u32 wifiBackendGetPlayerMask(WifiBackend* self) { return 0; }
void func_0208a054(WifiBackend* self, void* buf, u32 size, int usePort4) {}
void wifiBackendSend(WifiBackend* self, void* buf, u32 size, int usePort4) {}
void* wifiBackendReceive(WifiBackend* self, u32* size, u8* aid) { return 0; }
int wifiBackendGetLinkLevel(WifiBackend* self) { return 0; }
}
