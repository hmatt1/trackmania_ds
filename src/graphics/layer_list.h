// The list of layers (layerList, made on first use by the layers' constructor): src/graphics/layer_list.cpp has its
// functions, src/graphics/graphics_manager.cpp's frame code walks layers.
#ifndef UNK_020F5724_H
#define UNK_020F5724_H

#include <nitro/types.h>
#include <vector>

struct Layer;  // src/core/application.h

// EVIDENCE: every Layer adds itself in its constructor and removes itself in its destructor; the graphics manager's
//   frame code draws the layers in this order. Was Unk_020f5724 (the global layerList was data_020f5724).
struct LayerList {
    std::vector<Layer*> layers;  // EVIDENCE: what add pushes and the frame code walks. Was unk_00.
    LayerList();  // 0x02058424
    void remove(Layer* layer);  // EVIDENCE: erases every entry equal to p (Layer's destructor). Was func_02058368.
    void add(Layer* layer);     // EVIDENCE: push_back (Layer's constructor). Was func_020583c8.
};

// the one LayerList (made on first use by the layers' constructor)
extern "C" {
extern LayerList* layerList;
}

#endif
