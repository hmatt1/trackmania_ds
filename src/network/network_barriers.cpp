// 0x02041998..0x02041c40 (.text), 0x020dd2c4..0x020dd2e0 (.data): NetworkBarriers, a table of 0x16 NetworkBarrier
// (NetworkGame::barriers). All of it is ARM code.
#include <nitro/types.h>

#include <vector>

#include "network_link.h"

#include <nitro/code32.h>

NetworkBarriers::NetworkBarriers() : unk_00(0x16) {
}

void NetworkBarriers::create(int barrier) {
    unk_00[barrier] = new NetworkBarrier(barrier);
}

void NetworkBarriers::reset(int barrier) {
    unk_00[barrier]->reset();
}

BOOL NetworkBarriers::exists(int barrier) {
    return unk_00[barrier] != 0;
}

BOOL NetworkBarriers::onMessage(int barrier, void* msg, u32 from) {
    return unk_00[barrier]->onMessage(msg, from);
}

void NetworkBarriers::start(int barrier) {
    unk_00[barrier]->start();
}

u8 NetworkBarriers::update(int barrier) {
    return unk_00[barrier]->update();
}
