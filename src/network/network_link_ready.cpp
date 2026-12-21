// 0x02095320..0x02095370 (.text, no data): one translation unit, ARM code.
//
// isLinkLost (called from 0x020a7c20): whether useWifi is set and none of the bits in both expectedMask
// and wifiPlayerMask is clear in the low 16 of wifiBackend's linkStatus.
// LinkReadyParams is a second view of NetworkLink: offset 0x00 = useWifi, 0x08 = expectedMask, 0x0C = wifiPlayerMask.
// Names are placeholders except where the code shows what a thing is.
#include <nitro/types.h>

#include "wifi_backend.h"

#include <nitro/code32.h>

// What 0x020a7c20 passes; only what this file reads.
struct LinkReadyParams {
    u8 useWifi;  // Was unk_00. whether the link object is set
    u8 unk_01[7];
    u32 expectedMask;  // Was unk_08.
    u32 wifiPlayerMask;  // Was unk_0C.
};

// Was func_02095320.
extern "C" BOOL isLinkLost(LinkReadyParams* p) {
    if (p->useWifi) {
        return ((wifiBackend->linkStatus ^ 0xffff) & (p->wifiPlayerMask & p->expectedMask)) == 0;
    }
    return FALSE;
}
