// 0x02069814..0x0206daa8 (.text), 0x020df910..0x020dfbe0 (.data), 0x020fbde8 (.bss): one translation unit, Thumb.
//
// CollisionMesh, the objects of the 12th table (CollisionMeshTable, tag GraphicsNames): a collision mesh loaded from
// "graphics/<name>.hzc" (the name without a trailing "_dup"): vertices (a copy in originalVertices), triangles, a
// surface per triangle (triangleSurfaces) and the materials (a name and a table of typed values parsed from
// "type(name)=value, ..."), the triangles' normals (faceNormals, and as s16 in normals), and a uniform grid (cell
// counts, origin, sizes) whose cells list their triangles (cellLinks). The object's functions come in the reverse of
// their order here, then the copies.
// Names (batch 24) carry their evidence in src/unk_020df9c0.h; the rest are placeholders.
#include <nitro.h>
#include <stdlib.h>
#include <string.h>
#include <algorithm>
#include <string>
#include <vector>

#include "unk_02046e5c.h"
#include "unk_020dd150.h"
#include "unk_020f5720.h"
#include "unk_020f5728.h"

// The 12th table (its other functions are in the object at 0x0205e334).
// EVIDENCE: its loader (CollisionMeshTable::create) reads "graphics/<name>.hzc". Was Unk_020f57b8.
UNK_0204C114_TABLE(CollisionMeshTable, GraphicsNames)

#include "unk_020df9c0.h"

// EVIDENCE: the triangle being added to the cells (buildGrid sets it for addTriangleToCell). Was data_020fbde8.
static u32 gridInsertTriangle;

// The tables' objects' destructor (declared in src/unk_02046e5c.h) and the base's slots, as in src/unk_02055e14.cpp.
template <class Tag>
inline Resource<Tag>::~Resource() {}

template <class Tag>
BOOL FileResource<Tag>::poll() { return TRUE; }

template <class Tag>
BOOL FileResource<Tag>::isLoading() { return loading; }

RefPtr<Resource<GraphicsNames> > CollisionMeshTable::create(const NameId<GraphicsNames>& name, BOOL) {
    RefPtr<CollisionMesh> p = new CollisionMesh();
    BOOL ok = p->load(const_cast<NameId<GraphicsNames>&>(name).c_str());
    p->loading = 0;
    if (ok) {
        CollisionMesh* o = p.ptr;
        o->loaded = 1;
        o->onLoaded();
    }
    return p.ptr;
}

// EVIDENCE: walkGridSegment's callback: adds each triangle of the cell's list to queryResult once. Was func_02069b0c.
static BOOL collectCellTriangles(u32* cell, CollisionMesh* mesh);

void CollisionMesh::queryTrianglesAlongSegment(const CollisionMeshSegment* segment, std::vector<u32>* out) {
    if (cells != 0) {
        queryResult = out;
        CollisionVertex e;
        e.x = segment->dir.x;
        e.y = segment->dir.y;
        e.z = segment->dir.z;
        fx32 len = segment->length;
        e.x = FX_MulInline(e.x, len);
        e.y = FX_MulInline(e.y, len);
        e.z = FX_MulInline(e.z, len);
        e.x += segment->start.x;
        e.y += segment->start.y;
        e.z += segment->start.z;
        CollisionVertex s;
        s.x = segment->start.x;
        s.y = segment->start.y;
        s.z = segment->start.z;
        if (hasQueryTransform) {
            MTX_MultVec43(&s, &queryTransform, &s);
            MTX_MultVec43(&e, &queryTransform, &e);
        }
        CollisionVertex a = s;
        a.x -= grid.origin.x;
        a.y -= grid.origin.y;
        a.z -= grid.origin.z;
        a.x = (fx32)((grid.cellsPerUnit[0] * a.x + 0x80000000LL) >> 32);
        a.y = (fx32)((grid.cellsPerUnit[1] * a.y + 0x80000000LL) >> 32);
        a.z = (fx32)((grid.cellsPerUnit[2] * a.z + 0x80000000LL) >> 32);
        // REVISIT: e copied onto itself member by member through a reference, only because the ROM has that copy
        // (ldr/str x, y, z on e's own slot). `e = e` with a member-wise operator= gives the same; the original may
        // have had an inline helper (out, in) called with e twice.
        {
            const CollisionVertex& r = e;
            e.x = r.x;
            e.y = r.y;
            e.z = r.z;
        }
        e.x -= grid.origin.x;
        e.y -= grid.origin.y;
        e.z -= grid.origin.z;
        e.x = (fx32)((grid.cellsPerUnit[0] * e.x + 0x80000000LL) >> 32);
        e.y = (fx32)((grid.cellsPerUnit[1] * e.y + 0x80000000LL) >> 32);
        e.z = (fx32)((grid.cellsPerUnit[2] * e.z + 0x80000000LL) >> 32);
        walkGridSegment(&a, &e, collectCellTriangles, this);
        return;
    }
    // Without the grid: every triangle.
    // REVISIT: the new size assigned in two statements and the store through begin() only for the ROM's order.
    u32 base = out->size();
    u32 n = triangles.size();
    u32 m = base;
    m += n;
    out->resize(m);
    for (u32 i = 0; i < n; i++) {
        out->begin()[base + i] = i;
    }
}

void CollisionMesh::queryTrianglesInSphere(const CollisionSphere* sphere, std::vector<u32>* out) {
    if (cells != 0) {
        CollisionVertex lo;
        lo.x = sphere->center.x;
        lo.y = sphere->center.y;
        lo.z = sphere->center.z;
        CollisionVertex hi;
        hi.x = sphere->center.x;
        hi.y = sphere->center.y;
        hi.z = sphere->center.z;
        if (hasQueryTransform) {
            MTX_MultVec43(&lo, &queryTransform, &lo);
            MTX_MultVec43(&hi, &queryTransform, &hi);
        }
        lo.x -= sphere->radius;
        lo.y -= sphere->radius;
        lo.z -= sphere->radius;
        hi.x += sphere->radius;
        hi.y += sphere->radius;
        hi.z += sphere->radius;
        collisionMeshQueryBox(this, &lo, &hi, out);
        return;
    }
    // Without the grid: every triangle.
    // REVISIT: the new size assigned in two statements and the store through begin() only for the ROM's order.
    u32 base = out->size();
    u32 n = triangles.size();
    u32 m = base;
    m += n;
    out->resize(m);
    for (u32 i = 0; i < n; i++) {
        out->begin()[base + i] = i;
    }
}

// Debug drawing: the grid's lines in the 7x7x7 cells around point, through debugDraw.
void CollisionMesh::debugDrawGrid(const VecFx32* point) {
    if (debugDraw == 0) {
        debugDraw = new DebugDraw();
    }
    DebugDraw* debugDraw_ = debugDraw;
    debugDraw_->color.r = 0;
    debugDraw_->color.g = FX32_ONE;
    debugDraw_->color.b = FX32_ONE;
    debugDraw_->color.a = FX32_ONE;
    // Declared in the ROM's slot order (y0 sp+16, x0 sp+20, gz sp+24, z0 sp+28, x1 sp+32, y1 sp+36).
    s32 y0;
    s32 x0;
    fx32 gx;
    fx32 gy;
    fx32 gz;
    s32 z0;
    s32 x1;
    s32 y1;
    s32 z1;
    VecFx32 lo;
    VecFx32 hi;
    VecFx32 a;
    VecFx32 b;
    gx = point->x;
    gy = point->y;
    gz = point->z;
    gx -= grid.origin.x;
    gy -= grid.origin.y;
    gz -= grid.origin.z;
    gx = (fx32)((grid.cellsPerUnit[0] * gx + 0x80000000LL) >> 32);
    gy = (fx32)((grid.cellsPerUnit[1] * gy + 0x80000000LL) >> 32);
    gz = (fx32)((grid.cellsPerUnit[2] * gz + 0x80000000LL) >> 32);
    x0 = gx >> FX32_SHIFT;
    y0 = gy >> FX32_SHIFT;
    z0 = gz >> FX32_SHIFT;
    x0 -= 3;
    y0 -= 3;
    z0 -= 3;
    if (x0 < 0) {
        x0 = 0;
    }
    if (y0 < 0) {
        y0 = 0;
    }
    if (z0 < 0) {
        z0 = 0;
    }
    x1 = x0 + 6;
    y1 = y0 + 6;
    z1 = z0 + 6;
    s32* n = (s32*)grid.cellCount;
    if (x1 > n[0]) {
        x1 = n[0];
    }
    if (y1 > n[1]) {
        y1 = n[1];
    }
    if (z1 > n[2]) {
        z1 = n[2];
    }
    lo.x = (fx32)((grid.unitsPerCell[0] * (x0 << FX32_SHIFT) + 0x80000000LL) >> 32);
    lo.y = (fx32)((grid.unitsPerCell[1] * (y0 << FX32_SHIFT) + 0x80000000LL) >> 32);
    lo.z = (fx32)((grid.unitsPerCell[2] * (z0 << FX32_SHIFT) + 0x80000000LL) >> 32);
    lo.x += grid.origin.x;
    lo.y += grid.origin.y;
    lo.z += grid.origin.z;
    hi.x = (fx32)((grid.unitsPerCell[0] * (x1 << FX32_SHIFT) + 0x80000000LL) >> 32);
    hi.y = (fx32)((grid.unitsPerCell[1] * (y1 << FX32_SHIFT) + 0x80000000LL) >> 32);
    hi.z = (fx32)((grid.unitsPerCell[2] * (z1 << FX32_SHIFT) + 0x80000000LL) >> 32);
    hi.x += grid.origin.x;
    hi.y += grid.origin.y;
    hi.z += grid.origin.z;
    s32* step = grid.cellSize;
    a = lo;
    b = hi;
    a.y = lo.y;
    b.y = lo.y;
    for (; y0 <= y1; y0++) {
        a.x = lo.x;
        b.x = lo.x;
        a.z = lo.z;
        b.z = hi.z;
        for (s32 i = x0; i <= x1; i++) {
            debugDraw_->addLine(&a, &b);
            a.x += step[0];
            b.x += step[0];
        }
        b.z = lo.z;
        a.x = lo.x;
        b.x = hi.x;
        for (s32 i = z0; i <= z1; i++) {
            debugDraw_->addLine(&a, &b);
            a.z += step[2];
            b.z += step[2];
        }
        a.y += step[1];
        b.y += step[1];
    }
    a.x = lo.x;
    b.x = lo.x;
    a.y = lo.y;
    b.y = hi.y;
    for (; x0 <= x1; x0++) {
        a.z = lo.z;
        b.z = lo.z;
        for (s32 i = z0; i <= z1; i++) {
            debugDraw_->addLine(&a, &b);
            a.z += step[2];
            b.z += step[2];
        }
        a.x += step[0];
        b.x += step[0];
    }
}

void CollisionMesh::createGrid(u32 x, u32 y, u32 z) {
    if (cells == 0) {
        u32 n = x * y * z;
        cells = new u16[n];
        memset(cells, -1, n * 2);
        u32 dims[3];
        dims[0] = x;
        dims[1] = y;
        dims[2] = z;
        buildGrid(dims);
    }
}

CollisionMesh::CollisionMesh() : cells(0), hasQueryTransform(0) {
    MTX_Identity43(&queryTransform);
}

CollisionMesh::~CollisionMesh() {
    if (cells != 0) {
        delete[] cells;
        cells = 0;
    }
}

#pragma auto_inline off
// REVISIT: the ROM calls these empty functions (from rebuildGrid and transform); the pragma stands for
// whatever kept them out of line.
// NOTE: TrimeshPrimitive's vf4 calls it; empty in the ROM.
BOOL CollisionMesh::func_0206b10c(u32, u32) { return FALSE; }

void CollisionMesh::func_0206b108() {}
#pragma auto_inline reset

void CollisionMesh::rebuildGrid(u32 x, u32 y, u32 z) {
    func_0206b108();
    recomputeNormals();
    if (cells != 0) {
        delete[] cells;
        cells = 0;
    }
    cellLinks.clear();
    createGrid(x, y, z);
}

// REVISIT: the name's copy is a C99 variable-length array (the ROM's sp adjustment with an 8-byte header is mwcc's
// VLA); whether the original turned c99 on for this function or for the whole file is not known.
#pragma c99 on
BOOL CollisionMesh::load(const char* name_) {
    u32 len = strlen(name_);
    char buf[len + 1];
    memset(buf, 0, len + 1);
    if (strcmp(name_ + len - 4, "_dup") == 0) {
        len -= 5;
    }
    strncpy(buf, name_, len);
    std::string path("graphics/");
    path.append(buf);
    path.append(".hzc");
    FileStream* stream = fileSystem->open(path.c_str(), 1);
    BOOL ret = FALSE;
    u16 hdr[4];
    if (stream->isOpen() && stream->read(hdr, 8) && hdr[0] == 0x10c) {
        vertices.resize(hdr[1]);
        originalVertices.reserve(hdr[1]);
        if (stream->read(&vertices[0], hdr[1] * sizeof(VecFx32))) {
            triangles.resize(hdr[2]);
            if (stream->read(&triangles[0], hdr[2] * sizeof(CollisionTriangle))) {
                computeNormals();
                s32 ncells = 0;
                stream->read(&ncells, 4);
                if (ncells != 0) {
                    cells = new u16[ncells];
                    stream->read(cells, ncells * 2);
                    u32 dims[3];
                    VecFx32 min;
                    VecFx32 size;
                    stream->read(dims, 0xc);
                    stream->read(&min, 0xc);
                    stream->read(&size, 0xc);
                    initCollisionGrid(&grid, dims, &min, &size);
                    u32 nlinks = 0;
                    stream->read(&nlinks, 4);
                    cellLinks.resize(nlinks);
                    stream->read(&cellLinks[0], nlinks * 4);
                }
                loadMaterials(hdr, stream);
                ret = TRUE;
            }
        }
    }
    delete stream;
    return ret;
}
#pragma c99 reset

void CollisionMesh::transform(const MtxFx43* matrix, const MtxFx43* keep) {
    u32 n = vertices.size();
    for (u32 i = 0; i < n; i++) {
        MTX_MultVec43(&vertices[i], matrix, &vertices[i]);
    }
    func_0206b108();
    recomputeNormals();
    MI_CpuCopyFast(keep, &queryTransform, sizeof(MtxFx43));
    hasQueryTransform = 1;
}

void CollisionMesh::transformFromOriginal(const MtxFx43* matrix, const MtxFx43* keep) {
    u32 n = vertices.size();
    if (originalVertices.size() != 0) {
        vertices.clear();
        originalVertices.reserve(vertices.size());  // after the clear: reserves 0 (as the ROM)
        for (int i = 0; i < n; i++) {
            vertices.push_back(originalVertices[i]);
        }
    } else {
        for (int i = 0; i < n; i++) {
            originalVertices.push_back(vertices[i]);
        }
    }
    transform(matrix, keep);
}

void CollisionMesh::recomputeNormals() {
    faceNormals.clear();
    normals.clear();
    u32 n = triangles.size();
    normals.reserve(n * 3);
    for (u32 i = 0; i < n; i++) {
        CollisionTriangle& triangle = triangles[i];
        CollisionVertex a = vertices[triangle.v0];
        CollisionVertex b = vertices[triangle.v1];
        CollisionVertex c = vertices[triangle.v2];
        CollisionVertex ab = b - a;
        CollisionVertex ac = c - a;
        CollisionVertex nrm;
        VEC_CrossProduct(&ab, &ac, &nrm);
        if (nrm.x == 0 && nrm.y == 0 && nrm.z == 0) {
            nrm.x = 0;
            nrm.y = 0;
            nrm.z = FX32_ONE;
        } else {
            VEC_Normalize(&nrm, &nrm);
        }
        normals.push_back((s16)nrm.x);
        normals.push_back((s16)nrm.y);
        normals.push_back((s16)nrm.z);
    }
}

BOOL CollisionMesh::loadMaterials(const u16* hdr, FileStream* file) {
    if (hdr[3] != 0) {
        triangleSurfaces.resize(hdr[2]);
        if (file->read(&triangleSurfaces[0], hdr[2] * 2)) {
            std::string name_;
            std::string values;
            materials.resize(hdr[3]);
            for (u32 i = 0; i < hdr[3]; i++) {
                CollisionMeshMaterial& material = materials[i];
                material.properties = new MaterialProperties();
                MaterialProperties* properties = material.properties.ptr;
                u16 nlen;
                file->read(&nlen, 2);
                name_.resize(nlen);
                if (nlen != 0) {
                    file->read(&name_.at(0), nlen);
                }
                u16 vlen;
                file->read(&vlen, 2);
                values.resize(vlen);
                if (vlen != 0) {
                    file->read(&values.at(0), vlen);
                }
                material.name.assign(name_.c_str());
                parseMaterialValues(properties, values.c_str());
            }
            return TRUE;
        }
    }
    return FALSE;
}

#pragma auto_inline off
// REVISIT: the pragma stands for whatever kept these small functions out of line in the original.
int MaterialProperties::findFloat(const Unk_02069814_Id& name, const MaterialFloats& properties) {
    u32 n = properties.size();
    for (u32 i = 0; i < n; i++) {
        if (properties[i].name == name) {
            return i;
        }
    }
    return -1;
}

// EVIDENCE: parseMaterialValues' helpers on a property vector, by their bodies: propertyCount its size,
//   resizeProperties resize, propertyAt &properties[i], assignString s = p (copyChars, inline: n characters of s). Each
//   one's old name is on its first definition.
static u32 propertyCount(const MaterialFloats& properties) { return properties.size(); }  // Was Unk_size.
static void resizeProperties(MaterialFloats& properties, u32 count) { properties.resize(count); }  // Was Unk_resize.
static MaterialProperty<fx32>* propertyAt(MaterialFloats& properties, u32 i) { return &properties[i]; }  // Was Unk_at.

int MaterialProperties::findBool(const Unk_02069814_Id& name, const MaterialBools& properties) {
    u32 n = properties.size();
    for (u32 i = 0; i < n; i++) {
        if (properties[i].name == name) {
            return i;
        }
    }
    return -1;
}

static u32 propertyCount(const MaterialBools& properties) { return properties.size(); }
static void resizeProperties(MaterialBools& properties, u32 count) { properties.resize(count); }
static MaterialProperty<u8>* propertyAt(MaterialBools& properties, u32 i) { return &properties[i]; }

int MaterialProperties::findString(const Unk_02069814_Id& name, const MaterialStrings& properties) {
    u32 n = properties.size();
    for (u32 i = 0; i < n; i++) {
        if (properties[i].name == name) {
            return i;
        }
    }
    return -1;
}

static u32 propertyCount(const MaterialStrings& properties) { return properties.size(); }
static void resizeProperties(MaterialStrings& properties, u32 count) { properties.resize(count); }
static MaterialProperty<std::string>* propertyAt(MaterialStrings& properties, u32 i) { return &properties[i]; }
static void assignString(std::string& s, const char* p) { s = p; }  // Was Unk_assign.
#pragma auto_inline reset

static inline void copyChars(std::string& dst, const char* src, u32 count) {  // Was Unk_copy.
    dst.replace(0, count, src, count);
    dst.resize(count);
}

void CollisionMesh::parseMaterialValues(MaterialProperties* properties, const char* str) {
    const char* cursor = str;
    std::string type;
    std::string name_;
    std::string value;
    while (*cursor != 0) {
        const char* open = strchr(cursor, '(');
        copyChars(type, cursor, open - cursor);
        cursor = open + 1;
        const char* close = strchr(cursor, ')');
        copyChars(name_, cursor, close - cursor);
        const char* valueStart = close + 2;
        cursor = strchr(valueStart, ',');
        if (cursor == 0) {
            cursor = valueStart + strlen(valueStart);
        }
        copyChars(value, valueStart, cursor - valueStart);
        if (*cursor != 0) {
            cursor++;
        }
        if (type.compare("float") == 0) {
            Unk_02069814_Id k(name_.c_str());
            fx32 number = (fx32)(atof(value.c_str()) * 4096.0 + 0.5);
            int i = properties->findFloat(k, properties->floats);
            if (i < 0) {
                i = propertyCount(properties->floats);
                resizeProperties(properties->floats, i + 1);
                propertyAt(properties->floats, i)->name = k;
            }
            propertyAt(properties->floats, i)->value = number;
        } else if (type.compare("bool") == 0) {
            Unk_02069814_Id k(name_.c_str());
            bool flag = value.compare("true") == 0;
            int i = properties->findBool(k, properties->bools);
            if (i < 0) {
                i = propertyCount(properties->bools);
                resizeProperties(properties->bools, i + 1);
                propertyAt(properties->bools, i)->name = k;
            }
            propertyAt(properties->bools, i)->value = flag;
        } else if (type.compare("string") == 0) {
            Unk_02069814_Id k(name_.c_str());
            const char* text = value.c_str();
            int i = properties->findString(k, properties->strings);
            if (i < 0) {
                i = propertyCount(properties->strings);
                resizeProperties(properties->strings, i + 1);
                propertyAt(properties->strings, i)->name = k;
            }
            assignString(propertyAt(properties->strings, i)->value, text);
        }
    }
}

// EVIDENCE: links gridInsertTriangle at the head of the cell's list (a new GridCellLink). Was func_02069be4.
static BOOL addTriangleToCell(u32* cell, CollisionMesh* mesh);

void CollisionMesh::buildGrid(const u32* dims) {
    u32 n = vertices.size();
    CollisionVertex min = vertices[0];
    CollisionVertex max = vertices[0];
    for (u32 i = 1; i < n; i++) {
        VecFx32& vertex = vertices[i];
        if (vertex.x < min.x) {
            min.x = vertex.x;
        } else if (vertex.x > max.x) {
            max.x = vertex.x;
        }
        if (vertex.y < min.y) {
            min.y = vertex.y;
        } else if (vertex.y > max.y) {
            max.y = vertex.y;
        }
        if (vertex.z < min.z) {
            min.z = vertex.z;
        } else if (vertex.z > max.z) {
            max.z = vertex.z;
        }
    }
    CollisionVertex size = max - min;
    fx64c inv = FX_InvFx64c(0x64000);
    fx32 mx = (fx32)(((fx64)inv * size.x + 0x80000000LL) >> 32);
    fx32 my = (fx32)(((fx64)inv * size.y + 0x80000000LL) >> 32);
    fx32 mz = (fx32)(((fx64)inv * size.z + 0x80000000LL) >> 32);
    min.x -= mx;
    min.y -= my;
    min.z -= mz;
    size.x += mx * 2;
    size.y += my * 2;
    size.z += mz * 2;
    initCollisionGrid(&grid, dims, &min, &size);
    // The vertices in grid space (a cell is FX32_ONE).
    std::vector<CollisionVertex> gridVerts;
    gridVerts.resize(n);
    for (u32 i = 0; i < n; i++) {
        const CollisionVertex& meshVertex = vertices[i];
        CollisionVertex& gridVert = gridVerts[i];
        gridVert = meshVertex;
        gridVert.x -= grid.origin.x;
        gridVert.y -= grid.origin.y;
        gridVert.z -= grid.origin.z;
        gridVert.x = (fx32)((grid.cellsPerUnit[0] * gridVert.x + 0x80000000LL) >> 32);
        gridVert.y = (fx32)((grid.cellsPerUnit[1] * gridVert.y + 0x80000000LL) >> 32);
        gridVert.z = (fx32)((grid.cellsPerUnit[2] * gridVert.z + 0x80000000LL) >> 32);
    }
    // Each triangle into the cells of its bounding box that it touches.
    u32 nt = triangles.size();
    // REVISIT: the counter set before a guard that repeats the loop's test, only because the ROM tests `t < nt`
    // twice with t already stored; the original's loop shape is not known.
    u32 t = 0;
    if (t < nt)
    for (; t < nt; t++) {
        CollisionTriangle& tr = triangles[t];
        gridInsertTriangle = t;
        CollisionVertex tri[3];
        tri[0] = gridVerts[tr.v0];
        tri[1] = gridVerts[tr.v1];
        tri[2] = gridVerts[tr.v2];
        VecFx32 corner;
        s32 c[3][3];
        c[0][0] = tri[0].x >> FX32_SHIFT;
        c[0][1] = tri[0].y >> FX32_SHIFT;
        c[0][2] = tri[0].z >> FX32_SHIFT;
        c[1][0] = tri[1].x >> FX32_SHIFT;
        c[1][1] = tri[1].y >> FX32_SHIFT;
        c[1][2] = tri[1].z >> FX32_SHIFT;
        c[2][0] = tri[2].x >> FX32_SHIFT;
        c[2][1] = tri[2].y >> FX32_SHIFT;
        c[2][2] = tri[2].z >> FX32_SHIFT;
        u32 x0 = std::min(c[0][0], std::min(c[1][0], c[2][0]));
        u32 y0 = std::min(c[0][1], std::min(c[1][1], c[2][1]));
        u32 z0 = std::min(c[0][2], std::min(c[1][2], c[2][2]));
        u32 x1 = std::max(c[0][0], std::max(c[1][0], c[2][0]));
        u32 y1 = std::max(c[0][1], std::max(c[1][1], c[2][1]));
        u32 z1 = std::max(c[0][2], std::max(c[1][2], c[2][2]));
        for (u32 x = x0; x <= x1; x++) {
            corner.x = (x << FX32_SHIFT) + FX32_HALF;
            for (u32 y = y0; y <= y1; y++) {
                corner.y = (y << FX32_SHIFT) + FX32_HALF;
                for (u32 z = z0; z <= z1; z++) {
                    corner.z = (z << FX32_SHIFT) + FX32_HALF;
                    if (triangleOverlapsUnitCube(&corner, tri)) {
                        u32 cell[3];
                        cell[0] = x;
                        cell[1] = y;
                        cell[2] = z;
                        addTriangleToCell(cell, this);
                    }
                }
            }
        }
    }
}

// REVISIT: the ROM calls this from buildGrid (and passes no pointer to it), so something kept it out of line;
// the pragma stands for it.
#pragma auto_inline off
static BOOL addTriangleToCell(u32* cell, CollisionMesh* mesh) {
    u16 k = (u16)mesh->cellLinks.size();
    mesh->cellLinks.resize(k + 1);
    // REVISIT: the index in separate statements, only so that the compiler does not factor nx out (as the ROM).
    u32 nx = mesh->grid.cellCount[0];
    u32 c = cell[0];
    u32 i = cell[1] * nx;
    i += cell[2] * (nx * mesh->grid.cellCount[1]);
    c += i;
    GridCellLink& cellLink = mesh->cellLinks[k];
    cellLink.triangle = gridInsertTriangle;
    cellLink.next = mesh->cells[c];
    mesh->cells[c] = k;
    return TRUE;
}
#pragma auto_inline reset

static BOOL collectCellTriangles(u32* cell, CollisionMesh* mesh) {
    u32* cellCount = mesh->grid.cellCount;
    if (cell[0] < cellCount[0] && cell[1] < cellCount[1] && cell[2] < cellCount[2]) {
        // REVISIT: the cells' pointer moved by the index and the index in separate statements, only for the ROM's
        // order (the pointer read first, nx not factored out).
        u16* cells = mesh->cells;
        u32 c = cell[0];
        u32 i = cell[1] * mesh->grid.cellCount[0];
        i += cell[2] * (mesh->grid.cellCount[0] * mesh->grid.cellCount[1]);
        c += i;
        cells += c;
        u32 e = *cells;
        u32 n = mesh->queryResult->size();
        while (e != 0xffff) {
            GridCellLink* cellLink = &mesh->cellLinks[e];
            u32 i;
            for (i = 0; i < n; i++) {
                if (cellLink->triangle == (*mesh->queryResult)[i]) {
                    break;
                }
            }
            if (i >= n) {
                mesh->queryResult->push_back(cellLink->triangle);
                n++;
            }
            e = cellLink->next;
        }
    }
    return TRUE;
}

void CollisionMesh::computeNormals() {
    u32 n = triangles.size();
    faceNormals.reserve(n);
    normals.reserve(n * 3);
    for (u32 i = 0; i < n; i++) {
        CollisionTriangle& triangle = triangles[i];
        CollisionVertex a = vertices[triangle.v0];
        CollisionVertex b = vertices[triangle.v1];
        CollisionVertex c = vertices[triangle.v2];
        CollisionVertex ab = b - a;
        CollisionVertex ac = c - a;
        CollisionVertex nrm;
        VEC_CrossProduct(&ab, &ac, &nrm);
        faceNormals.push_back(nrm);
        if (nrm.x == 0 && nrm.y == 0 && nrm.z == 0) {
            nrm.x = 0;
            nrm.y = 0;
            nrm.z = FX32_ONE;
        } else {
            VEC_Normalize(&nrm, &nrm);
        }
        normals.push_back((s16)nrm.x);
        normals.push_back((s16)nrm.y);
        normals.push_back((s16)nrm.z);
    }
}

void CollisionMesh::freeFileData() {}

void CollisionMesh::onLoaded() {}

void CollisionMesh::onLastUser() {}

void CollisionMesh::onFirstUser() {}

// ======== ITCM (0x01ff99c0 .. 0x01ff9d5c) ========
// The box query: the triangles of the grid's cells that the box lo..hi (taken through queryTransform when
// hasQueryTransform is set) touches, each added to out once. Without the grid, every triangle (as
// queryTrianglesInSphere).
#include <nitro/itcm_begin.h>

// REVISIT: inline wrapper puts resize's inner int2type temporary after push_back's (0x73 vs 0x72), as in the ROM.
static inline void func_01ff99c0_resize(std::vector<u32>* v, u32 m) { v->resize(m); }

extern "C" void collisionMeshQueryBox(CollisionMesh* self, const VecFx32* lo_, const VecFx32* hi_, std::vector<u32>* out) {
    if (self->cells != 0) {
        CollisionVertex lo;
        lo.x = lo_->x;
        lo.y = lo_->y;
        lo.z = lo_->z;
        CollisionVertex hi;
        hi.x = hi_->x;
        hi.y = hi_->y;
        hi.z = hi_->z;
        if (self->hasQueryTransform) {
            MTX_MultVec43(&lo, &self->queryTransform, &lo);
            MTX_MultVec43(&hi, &self->queryTransform, &hi);
            if (lo.x > hi.x) {
                fx32 t = lo.x;
                lo.x = hi.x;
                hi.x = t;
            }
            if (lo.y > hi.y) {
                fx32 t = lo.y;
                lo.y = hi.y;
                hi.y = t;
            }
            if (lo.z > hi.z) {
                fx32 t = lo.z;
                lo.z = hi.z;
                hi.z = t;
            }
        }
        CollisionVertex gridLo = lo;
        gridLo.x -= self->grid.origin.x;
        gridLo.y -= self->grid.origin.y;
        gridLo.z -= self->grid.origin.z;
        gridLo.x = (fx32)((self->grid.cellsPerUnit[0] * gridLo.x + 0x80000000LL) >> 32);
        gridLo.y = (fx32)((self->grid.cellsPerUnit[1] * gridLo.y + 0x80000000LL) >> 32);
        gridLo.z = (fx32)((self->grid.cellsPerUnit[2] * gridLo.z + 0x80000000LL) >> 32);
        CollisionVertex gridHi = hi;
        gridHi.x -= self->grid.origin.x;
        gridHi.y -= self->grid.origin.y;
        gridHi.z -= self->grid.origin.z;
        gridHi.x = (fx32)((self->grid.cellsPerUnit[0] * gridHi.x + 0x80000000LL) >> 32);
        gridHi.y = (fx32)((self->grid.cellsPerUnit[1] * gridHi.y + 0x80000000LL) >> 32);
        gridHi.z = (fx32)((self->grid.cellsPerUnit[2] * gridHi.z + 0x80000000LL) >> 32);
        // The box's cells: cellLo the low corner's, cellHi the high corner's.
        s32 cellLo[3];
        s32 cellHi[3];
        // REVISIT: only c[2] is used (z, the innermost loop's cell); as an array member it gets the ROM's stack slot
        // (after cellLo and cellHi; a scalar comes before gridLo's and gridHi's members). What the original had is not
        // known.
        s32 c[3];
        cellLo[0] = gridLo.x >> FX32_SHIFT;
        cellLo[1] = gridLo.y >> FX32_SHIFT;
        cellLo[2] = gridLo.z >> FX32_SHIFT;
        cellHi[0] = gridHi.x >> FX32_SHIFT;
        cellHi[1] = gridHi.y >> FX32_SHIFT;
        cellHi[2] = gridHi.z >> FX32_SHIFT;
        u32 n = out->size();
        s32* cellCount = (s32*)self->grid.cellCount;
        if (cellLo[0] < 0) {
            cellLo[0] = 0;
        }
        if (cellLo[0] >= cellCount[0]) {
            cellLo[0] = cellCount[0] - 1;
        }
        if (cellLo[1] < 0) {
            cellLo[1] = 0;
        }
        if (cellLo[1] >= cellCount[1]) {
            cellLo[1] = cellCount[1] - 1;
        }
        if (cellLo[2] < 0) {
            cellLo[2] = 0;
        }
        if (cellLo[2] >= cellCount[2]) {
            cellLo[2] = cellCount[2] - 1;
        }
        if (cellHi[0] < 0) {
            cellHi[0] = 0;
        }
        if (cellHi[0] >= cellCount[0]) {
            cellHi[0] = cellCount[0] - 1;
        }
        if (cellHi[1] < 0) {
            cellHi[1] = 0;
        }
        if (cellHi[1] >= cellCount[1]) {
            cellHi[1] = cellCount[1] - 1;
        }
        if (cellHi[2] < 0) {
            cellHi[2] = 0;
        }
        if (cellHi[2] >= cellCount[2]) {
            cellHi[2] = cellCount[2] - 1;
        }
        for (; cellLo[1] <= cellHi[1]; cellLo[1]++) {
            for (s32 x = cellLo[0]; x <= cellHi[0]; x++) {
                c[2] = cellLo[2];
                if (c[2] <= cellHi[2]) {
                    for (; c[2] <= cellHi[2]; c[2]++) {
                        u32 nx = self->grid.cellCount[0];
                        u16* cells = self->cells;
                        u32 i = cellLo[1] * nx;
                        i += c[2] * (nx * self->grid.cellCount[1]);
                        u32 k = x;
                        k += i;
                        cells += k;
                        u32 linkIndex = *cells;
                        while (linkIndex != 0xffff) {
                            GridCellLink* link = &self->cellLinks[linkIndex];
                            u32 j;
                            for (j = 0; j < n; j++) {
                                if (link->triangle == (*out)[j]) {
                                    break;
                                }
                            }
                            if (j >= n) {
                                out->push_back(link->triangle);
                                n++;
                            }
                            linkIndex = link->next;
                        }
                    }
                }
            }
        }
        return;
    }
    // Without the grid: every triangle.
    // REVISIT: the new size assigned in two statements and the store through begin() only for the ROM's order (as in
    // queryTrianglesInSphere).
    u32 base = out->size();
    u32 n = self->triangles.size();
    u32 m = base;
    m += n;
    func_01ff99c0_resize(out, m);
    for (u32 i = 0; i < n; i++) {
        out->begin()[base + i] = i;
    }
}

#include <nitro/itcm_end.h>
