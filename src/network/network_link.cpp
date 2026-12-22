// 0x02095370..0x020957d0 (.text), 0x020ffc5c (.bss, networkLink): one translation unit. All of it is ARM code.
//
// NetworkLink (networkLink, created by Application::start in unk_0203df5c.cpp) is the layer the game sends and
// receives its messages through (see unk_0203ff90.cpp). It has two backends: while useWifi is 0 it forwards every
// call to the object behind wirelessLayer (through its vtable); while useWifi is set it calls functions on
// wifiBackend instead (0x0208a048.., each a few bytes) and keeps per-player bits and timers itself.
// Names are placeholders except where the code shows what a thing is.
#include <nitro/types.h>

#include "network_game.h"
#include "network_link.h"
#include "wireless_layer.h"
#include "wifi_backend.h"

#include <nitro/code32.h>

extern "C" {
// EVIDENCE: the one NetworkLink (see src/network/network_link.h). Was data_020ffc5c.
NetworkLink* networkLink;
}

NetworkLink::NetworkLink() {
    useWifi = 0;
    answeredMask = 0;
    expectedMask = 0;
    wifiPlayerMask = 0;
    zeroLinkLevelCalls = 0;
    for (int i = 0; i < 4; i++) {
        wifiPlayerTimers[i] = 0;
    }
}

// The size is written as a halfword (callers' variables are words; unk_0203ff90.cpp reads them whole).
void* NetworkLink::receive(u32* from, u32* size) {
    if (useWifi != 0) {
        u8 aid = 0;
        u32 len = 0;
        void* msg = wifiBackendReceive(wifiBackend, &len, &aid);
        if (msg != 0) {
            *from = aid;
            *(u16*)size = len;
            wifiPlayerTimers[aid & 3] = 0x438;
            return msg;
        }
        for (int i = 0; i < 4; i++) {
            u32 bit = 1 << i;
            if (!(bit & answeredMask) && (bit & expectedMask)) {
                if (wifiPlayerTimers[i] != 0) {
                    wifiPlayerTimers[i]--;
                }
                if (wifiPlayerTimers[i] == 0) {
                    wifiPlayerMask &= ~bit;
                }
            }
        }
        return msg;
    }
    u32 n = 0;
    void* msg = wirelessLayer->receive(&n);
    if (msg != 0) {
        *from = n;
    }
    *(u16*)size = 0;
    return msg;
}

void NetworkLink::release() {
    if (useWifi == 0) {
        wirelessLayer->releaseReceived();
    }
}

void NetworkLink::send(void* buf, u32 size, int usePort4) {
    if (useWifi != 0) {
        WifiBackend* wifiBackend_ = wifiBackend;
        if (usePort4 == 0) {
            wifiBackendSend(wifiBackend_, buf, size, usePort4);
        } else {
            func_0208a054(wifiBackend_, buf, size, usePort4);
        }
        return;
    }
    wirelessLayer->send(buf, size, usePort4);
}

BOOL NetworkLink::isHost() {
    if (useWifi != 0) {
        return networkGame->getLocalPlayer() == 0;
    }
    return wirelessLayer->isParent();
}

BOOL NetworkLink::isConnected() {
    if (useWifi != 0) {
        WifiBackend* wifiBackend_ = wifiBackend;
        BOOL connected = FALSE;
        if (wifiBackend_->linkUp == 0) {
            return connected;
        }
        if (wifiBackend_->linkError == 0) {
            connected = TRUE;
        }
        return connected;
    }
    if (getLinkLevel() == 0) {
        zeroLinkLevelCalls++;
    } else {
        zeroLinkLevelCalls = 0;
    }
    if (wirelessLayer->getState() != 2 && wirelessLayer->getState() != 3 && wirelessLayer->getOtherPlayerCount() != 0 && zeroLinkLevelCalls <= 0x2d) {
        return TRUE;
    }
    return FALSE;
}

u16 NetworkLink::getPlayerMask() {
    if (useWifi != 0) {
        return wifiPlayerMask & wifiBackendGetPlayerMask(wifiBackend);
    }
    return wirelessLayer->getPlayerMask();
}

void NetworkLink::end(int a) {
    if (useWifi != 0) {
        if (a != 0) {
            func_0208a05c(wifiBackend);
        } else {
            wifiBackendEnd(wifiBackend);
        }
        return;
    }
    wirelessLayer->end();
}

int NetworkLink::getLinkLevel() {
    if (useWifi != 0) {
        return wifiBackendGetLinkLevel(wifiBackend) + 9;
    }
    return wirelessLayer->getLinkLevel();
}
