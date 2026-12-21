// 0x020416bc..0x02041998 (.text), 0x020dd29c..0x020dd2c4 (.data, the vtable): NetworkBarrier, which sends a
// message (BarrierMessage) and waits until every player has answered it. All of it is ARM code.
#include <nitro/types.h>

#include "network_link.h"

#include <nitro/code32.h>

// What it sends: one word, its type — the BarrierMessage default (0x17) is overwritten with NetworkBarrier::type before every send.
// EVIDENCE: the message a NetworkBarrier sends: one word, its type. Was Unk_020418d0_Msg.
struct BarrierMessage {
    s32 type;  // Was unk_00. the barrier message type (index into NetworkBarriers' table). 0x17 is the BarrierMessage default constructor value, always overwritten with NetworkBarrier::type before send; the value actually sent is the barrier's own type (e.g. 6).
    BarrierMessage() : type(0x17) {}
};

NetworkBarrier::NetworkBarrier(s32 type_) : type(type_), resendFrames(0) {
    reset();
}

void NetworkBarrier::reset() {
    passed = 0;
    allAnswered = 0;
    answeredMask = 0;
    resendFrames = 0;
}

void NetworkBarrier::start() {
    passed = 0;
    allAnswered = 0;
    if (!networkLink->isHost()) {
        BarrierMessage msg;
        msg.type = type;
        networkLink->send(&msg, sizeof(msg), 0);
    } else {
        answeredMask |= 1;
    }
    if (networkLink->useWifi != 0) {
        resendFrames = 0x78;
    } else {
        resendFrames = 0x3c;
    }
}

u8 NetworkBarrier::update() {
    if (allAnswered != 0) {
        allAnswered = 0;
        passed = 1;
        return 0;
    }
    if (passed == 0 && networkLink->isHost()) {
        u32 mask = networkLink->getPlayerMask();
        if (mask == (mask & answeredMask)) {
            allAnswered = 1;
            BarrierMessage msg;
            msg.type = type;
            networkLink->send(&msg, sizeof(msg), 0);
        }
    }
    if (passed == 0 && !networkLink->isHost() && --resendFrames == 0) {
        if (networkLink->useWifi != 0) {
            resendFrames = 0x78;
        } else {
            resendFrames = 0x3c;
        }
        BarrierMessage msg;
        msg.type = type;
        networkLink->send(&msg, sizeof(msg), 0);
    }
    return passed;
}

BOOL NetworkBarrier::onMessage(void* msg, u32 from) {
    if (networkLink->isHost()) {
        answeredMask |= 1 << from;
    } else {
        passed = 1;
    }
    return TRUE;
}
