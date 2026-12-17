// 0x02041998..0x02041c40 (.text), 0x020dd2c4..0x020dd2e0 (.data): NetworkBarriers, a table of 0x16 NetworkBarrier
// (NetworkGame::barriers). All of it is ARM code.
#include <nitro/types.h>

#include <vector>

#include "unk_020416bc.h"

#include <nitro/code32.h>

NetworkBarriers::NetworkBarriers() : unk_00(0x16) {
}

void NetworkBarriers::create(int i) {
    unk_00[i] = new NetworkBarrier(i);
}

void NetworkBarriers::reset(int i) {
    unk_00[i]->reset();
}

BOOL NetworkBarriers::exists(int i) {
    return unk_00[i] != 0;
}

BOOL NetworkBarriers::onMessage(int i, void* msg, u32 from) {
    return unk_00[i]->onMessage(msg, from);
}

void NetworkBarriers::start(int i) {
    unk_00[i]->start();
}

u8 NetworkBarriers::update(int i) {
    return unk_00[i]->update();
}
