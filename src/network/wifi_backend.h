// wifiBackend: the object behind the network layer's second backend (see src/network/network_link.cpp), a thread
// (0x2c78 bytes, priority 16) that NitroMain makes. Its functions (src/network/wifi_backend_stub.cpp: 0x0208a048..0x0208a06c,
// each a few bytes) do nothing; the network layer also reads three of its fields.
// NOTE: its functions are empty in this build, so no SDK call names them; NitroMain reads linkUp when the lid
//   closes (screens off instead of sleep) and calls 0x0208a060 every frame. 0x0208a054 (send with a != 0) and
//   0x0208a05c (end with a != 0) stay placeholders: every caller of NetworkLink::send / end passes 0.
#ifndef UNK_020FFADC_H
#define UNK_020FFADC_H

#include <nitro/types.h>

#include "thread.h"

// EVIDENCE: the object of the global wifiBackend: NetworkLink sends, receives, ends and asks the player mask and the
//   link level through it while useWifi is set, instead of wirelessLayer (src/network/network_link.cpp). Medium: every one
//   of its functions is empty in this build. None of them ran in the R4 local-wireless sessions
//   (20261217-180351..182354: useWifi stayed 0, the lobby clears it), so the name rests on the code only. Was Unk_020ffadc.
struct WifiBackend : Thread {
    u8 unk_1CC8[0x2b53 - 0x1cc8];
    u8 linkUp;  // Was unk_2B53. Wi-Fi session active: gate of NetworkLink::isConnected (also needs linkError == 0); NitroMain checks it on lid close (screens off instead of sleep even if the link has an error).
    u8 unk_2B54;
    u8 linkError;  // Was unk_2B55. nonzero means link down (NetworkLink::isConnected); no writer found in src/, so "error" is speculative — could also be "disconnecting" or "busy".
    u8 unk_2B56[2];
    u32 linkStatus;  // Was unk_2B58. bitmask tested by isLinkLost: set bits mean a player is lost/disconnected (inverted in the low 16). isLinkLost returns TRUE when every bit of (expectedMask & wifiPlayerMask) is set in linkStatus's low 16 — so set = bad, clear = good.
    u8 unk_2B5C[0x2c78 - 0x2b5c];

    WifiBackend();
    virtual ~WifiBackend();
    virtual int run();
};

extern "C" {
extern WifiBackend* wifiBackend;

// NOTE: every function below is an empty stub in the ROM (returns 0 / does nothing,
//   src/network/wifi_backend_stub.cpp); the named ones are named from their callers (NetworkLink's wifi branch).

// EVIDENCE: NetworkLink::getLinkLevel returns it + 9 where wirelessLayer->getLinkLevel() is used. Was func_0208a048.
int wifiBackendGetLinkLevel(WifiBackend* self);
// EVIDENCE: NetworkLink::receive's message (size, sender aid) where wirelessLayer->receive is used. Was
//   func_0208a04c.
void* wifiBackendReceive(WifiBackend* self, u32* size, u8* aid);
// EVIDENCE: NetworkLink::send with a == 0 (every caller's) where wirelessLayer->send is used. Was func_0208a050.
void wifiBackendSend(WifiBackend* self, void* buf, u32 size, int usePort4);
void func_0208a054(WifiBackend* self, void* buf, u32 size, int usePort4);
// EVIDENCE: NetworkLink::getPlayerMask ands it with wifiPlayerMask where wirelessLayer->getPlayerMask() is used.
//   Was func_0208a058.
u32 wifiBackendGetPlayerMask(WifiBackend* self);
void func_0208a05c(WifiBackend* self);
void func_0208a060(WifiBackend* self);
// EVIDENCE: NetworkLink::end with a == 0 (every caller's) where wirelessLayer->end() is used. Was func_0208a064.
void wifiBackendEnd(WifiBackend* self);
void wifiBackendInit(WifiBackend* self);
}

#endif
