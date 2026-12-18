// 0x02058368..0x02058474 (.text), 0x020f5724 (.bss, layerList): one translation unit, Thumb.
//
// The list of layers (LayerList, layerList, made on first use by the layers' constructor): its constructor
// (room for four), adding a layer and removing one. The object's functions come in the reverse of their order
// here, then the vector's erase.
#include <nitro.h>
#include <vector>

#include "layer_list.h"

// Made on first use by the layers' constructor (src/graphics/layer.cpp).
extern "C" {
LayerList* layerList;
}

LayerList::LayerList() { layers.reserve(4); }

void LayerList::add(Layer* layer) {
    layers.push_back(layer);
}

void LayerList::remove(Layer* layer) {
    for (std::vector<Layer*>::iterator it = layers.begin(); it != layers.end();) {
        if (*it == layer) {
            it = layers.erase(it);
        } else {
            ++it;
        }
    }
}
