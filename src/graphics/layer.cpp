// 0x020578f0..0x02058368 (.text), 0x020de210..0x020de268 (.data), 0x01ff9950..0x01ff99c0 (.itcm): one translation unit,
// Thumb.
//
// The layers' functions (Layer, src/core/application.h): the constructor (the layer enters layerList's list
// and reserves room for b elements), the destructor, adding and removing an element, the elements' array and
// count, and sorting them by their unk_08 (all at once, or one half-array bubble pass a call in ITCM). The object's functions come in the reverse of their order here, then the
// copies of the element vector's code and the virtual base thunks.
// Names still in placeholder form (an address, a vtable slot or an offset) say nothing about what a thing is for.
#include <nitro.h>

#include "application.h"
#include "visual.h"
#include "visual_context.h"
#include "layer_list.h"

extern "C" LayerList* layerList;

static inline LayerList* getLayerList() {
    if (layerList == 0) {
        layerList = new LayerList();
    }
    return layerList;
}

Layer::Layer(const NameId<LayerNames>&, int a, u32 capacity)
    : layerNo(a), viewportX1(0), viewportY1(0), viewportX2(255), viewportY2(191), sortToggle(0), visible(1) {
    getLayerList()->add(this);
    elements.reserve(capacity);
}

Layer::~Layer() {
    elements.clear();
    getLayerList()->remove(this);
}

// EVIDENCE: appends visual to elements unless it is there already; TrackScene adds its sky, ground particles and backdrop
//   with it (removed again by removeVisual). Was func_02057ba4.
void Layer::addVisual(Visual* visual) {
    for (u32 i = 0; i < elements.size(); i++) {
        if (elements[i].ptr == visual) {
            return;
        }
    }
    elements.push_back(visual);
}

// EVIDENCE: takes e out of elements (deleting its unk_0C) and closes the gap. Was func_02057a10.
void Layer::removeVisual(Visual* visual) {
    u32 n = elements.size();
    for (u32 i = 0; i < n; i++) {
        if (visual == elements[i].ptr) {
            delete visual->context;
            visual->context = 0;
            elements[i] = 0;
            for (u32 j = i; j < n - 1; j++) {
                elements[j] = elements[j + 1];
                elements[j + 1] = 0;
            }
            elements.pop_back();
            n--;
        }
    }
}

// EVIDENCE: the elements' array (the frame code walks it). Was func_02057a0c.
extern "C" RefPtr<Visual>* layerGetVisuals(Layer* self) { return &*self->elements.begin(); }

// EVIDENCE: elements.size(). Was func_02057a08.
extern "C" u32 layerGetVisualCount(Layer* self) { return self->elements.size(); }

// EVIDENCE: a bubble sort of elements by their drawOrder. Was func_020578f0.
void Layer::sortVisuals() {
    if (elements.size() == 0) {
        return;
    }
    BOOL swapped;
    do {
        swapped = FALSE;
        for (u32 i = 0; i < elements.size() - 1; i++) {
            if (elements[i]->drawOrder > elements[i + 1]->drawOrder) {
                RefPtr<Visual> visual = elements[i];
                elements[i] = elements[i + 1];
                elements[i + 1] = visual;
                swapped = TRUE;
            }
        }
    } while (swapped);
}

// ======== ITCM (0x01ff9950 .. 0x01ff99c0) ========
// One bubble pass over half of the elements by drawOrder (overlay 2 calls it, 0x02114ecc): every adjacent pair of
// the first half (0 .. n/2, one past the middle when n/2 > 1) when bit 0 of sortToggle is clear, of the second half
// (from n/2 - 1 to the end) when it is set; the halves overlap by a pair, and the bit flips each call.
#include <nitro/itcm_begin.h>

// EVIDENCE: one half-array bubble pass of sortVisuals's sort (see above). Was func_01ff9950.
void Layer::sortVisualsStep() {
    u32 n = elements.size();
    if (n == 0) {
        return;
    }
    u32 i = 0;
    int end = n - 1;
    if (sortToggle & 1) {
        i = n >> 1;
        if (i != 0) {
            i--;
        }
    } else {
        end = n >> 1;
        if (end > 1) {
            end++;
        }
    }
    for (; i < end; i++) {
        // REVISIT: the element's key read into a local before j is computed gives the ROM's order of the loop's
        // first two instructions (j first: they swap); what the source had is not known.
        u8 key = elements[i]->drawOrder;
        u32 j = i + 1;
        if (key > elements[j]->drawOrder) {
            Visual* visual = elements[i].ptr;
            elements[i].ptr = elements[j].ptr;
            elements[j].ptr = visual;
        }
    }
    sortToggle ^= 1;
}

#include <nitro/itcm_end.h>
