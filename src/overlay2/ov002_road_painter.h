// The road painter's C functions other units call (roadPainter*, src/overlay2/ov002_road_painter.cpp). Light: the class
// is only named here.
#ifndef OV002_ROAD_PAINTER_H
#define OV002_ROAD_PAINTER_H

#include <nitro/types.h>
#include <nitro/fx/fx.h>

struct RoadPainter;

extern "C" {
void roadPainterSetFamily(RoadPainter* self, u8 family);
void roadPainterPaint(RoadPainter* self, VecFx32* pos, VecFx32* old);
void roadPainterReset(RoadPainter* self);
}

#endif
