// 0x0205ae14..0x0205be40 (.text), 0x020de4f0..0x020de574 (.data), 0x020f5728 (.bss, debugDraw): one
// translation unit, Thumb.
//
// DebugDraw (debugDraw, src/graphics/debug_draw.h): its constructor, emptying it, and adding entries to its four
// lists. The object's functions come in the reverse of their order here; the copies of the inline functions come
// after the function that first needs them (addEllipse and the ellipses' and triangles' push_back, which are not
// inlined), then the vectors' code.
// Names (batch 24) carry their evidence in src/graphics/debug_draw.h; the rest are placeholders.
#include <nitro.h>
#include <vector>

#include "debug_draw.h"

// Made on first use by Application and the graphics manager.
DebugDraw* debugDraw;

DebugDraw::DebugDraw() { clear(); }

void DebugDraw::clear() {
    color = DebugColor();
    lines.clear();
    ellipses.clear();
    boxes.clear();
    triangles.clear();
}

void DebugDraw::addLine(const VecFx32* from, const VecFx32* to) {
    if (color.a != 0) {
        DebugLine line;
        line.color = color;
        line.from = *from;
        line.to = *to;
        lines.push_back(line);
    }
}

// REVISIT: addSphere calls this three times and the ROM keeps the calls; the pragma stands for what kept it from
// being inlined in the original (as in src/core/application.cpp).
#pragma auto_inline off
void DebugDraw::addEllipse(const VecFx32* center, const VecFx32* axisA, const VecFx32* axisB) {
    DebugEllipse ellipse;
    ellipse.color = color;
    // REVISIT: axisA, axisB, then center only for the ROM's order of the copies.
    ellipse.axisA = *axisA;
    ellipse.axisB = *axisB;
    ellipse.center = *center;
    ellipses.push_back(ellipse);
}
#pragma auto_inline reset

void DebugDraw::addSphere(const VecFx32* center, fx32 radius) {
    VecFx32 x;
    VecFx32 y;
    y.x = radius;
    y.y = 0;
    y.z = 0;
    x.x = 0;
    x.y = radius;
    x.z = 0;
    addEllipse(center, &x, &y);
    VecFx32 x2;
    VecFx32 y2;
    y2.x = 0;
    y2.y = 0;
    y2.z = radius;
    x2.x = 0;
    x2.y = radius;
    x2.z = 0;
    addEllipse(center, &x2, &y2);
    VecFx32 x3;
    VecFx32 y3;
    y3.x = 0;
    y3.y = 0;
    y3.z = radius;
    x3.x = radius;
    x3.y = 0;
    x3.z = 0;
    addEllipse(center, &x3, &y3);
}

void DebugDraw::addBox(const MtxFx43* matrix) {
    DebugBox box;
    box.color = color;
    box.matrix = *matrix;
    boxes.push_back(box);
}

void DebugDraw::addTriangle(const VecFx32* a, const VecFx32* b, const VecFx32* c) {
    DebugTriangle triangle;
    triangle.color = color;
    triangle.a = *a;
    triangle.b = *b;
    triangle.c = *c;
    triangles.push_back(triangle);
}
