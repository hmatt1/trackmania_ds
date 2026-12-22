// 0x02058474..0x0205ae14 (.text), 0x020de268..0x020de4f0 (.data): one translation unit, Thumb with ARM parts.
//
// PvsData, the objects of the table PvsTable (tag GraphicsNames): "graphics/<name>.pvs" read as XML (the
// reader xmlReader, made for the file and deleted after it). <pvs> holds <sets count=n> of <Set name=model>
// (modelNames: the model names, prefixed with the file's directory), <viewVolume> (a matrix from Translate/Up/Dir/
// Lateral, six planes from it, and the models visible and streamed from inside: VisibleSet, Streaming) and
// <TextureBatch name=model> (textureBatch). updateVisibility (ARM, called from the ITCM model drawing) sets visible,
// the models visible from the camera. The object's functions come in the reverse of their order here, then the
// copies.
// Names still in placeholder form (an address, a vtable slot or an offset) say nothing about what a thing is for.
#include <nitro.h>
#include <stdlib.h>
#include <string>
#include <vector>

#include "graphics_manager.h"
#include "application.h"
#include "file_stream.h"
#include "xml.h"
#include "file_system.h"
#include "fx_vec3_impl.h"

extern "C" XmlReader* xmlReader;
extern "C" GraphicsManager* graphicsManagerObject;

// The tables' objects' destructor (declared in src/graphics/graphics_manager.h) and the base's slots, as in src/resources/animation.cpp
// (vf0 is src/resources/model_resource.cpp's explicit specialization for this tag).
template <class Tag>
inline Resource<Tag>::~Resource() {}


template <class Tag>
BOOL FileResource<Tag>::poll() { return TRUE; }

template <class Tag>
BOOL FileResource<Tag>::isLoading() { return loading; }

// Stand-in (nothing calls it; the link drops it): the object's string pool has "vector::at index out of range"
// between std::string's copies' strings and the bit vector's, which only a copy (a template function's instance) that
// uses vector::at gives.
// REVISIT: stand-in. What in the original used vector::at is not known (a function the link removed, or a header
// template of the tables' ids?).
// Was func_02058474_at: vector::at helper (stand-in for the original that used vector::at).
template <class T>
void onFirstUser_at(std::vector<T>& v) {
    v.at(0);
}
// Was func_02058474_standin: calls onFirstUser_at with a NameId<GraphicsNames> vector.
void onFirstUser_standin(std::vector<NameId<GraphicsNames> >& v) { onFirstUser_at(v); }

PvsData::PvsData() : unk_68(0), hasTextureBatch(0) {}

PvsData::~PvsData() {}

RefPtr<Resource<GraphicsNames> > PvsTable::create(const NameId<GraphicsNames>& name, BOOL) {
    RefPtr<PvsData> p = new PvsData();
    BOOL ok = p->load(const_cast<NameId<GraphicsNames>&>(name).c_str());
    p->loading = 0;
    if (ok) {
        PvsData* o = p.ptr;
        o->loaded = 1;
        o->onLoaded();
    }
    return p.ptr;
}

// The volume's six faces: each through three corners, Translate plus or minus Dir, Up and Lateral, one of them halved.
// The corners are the game's vector (FxVec3): its + and - on VecFx32 (src/collision/fx_vec3.h), built by the constructor
// (arguments evaluated z, y, x), give the order of operations here (this file had its own class, PvsVector).
// REVISIT: the rows read through a cast in a macro: an inline accessor (or references to the rows) gives other code
// (the rows' addresses kept in registers, other stack slots). What the original read the rows with is not known.
#define ROW(i) (*(const VecFx32*)matrix->m[i])
void PvsData::buildPlanes(const MtxFx43* matrix, PvsViewVolume* volume) {
    FxVec3 hu(ROW(1).x >> 1, ROW(1).y >> 1, ROW(1).z >> 1);
    FxVec3 hd(ROW(2).x >> 1, ROW(2).y >> 1, ROW(2).z >> 1);
    FxVec3 hl(ROW(0).x >> 1, ROW(0).y >> 1, ROW(0).z >> 1);
    FxVec3 a;
    FxVec3 b;
    FxVec3 c;

    a = ROW(3) + ROW(2) + hu + ROW(0);
    b = ROW(3) - ROW(2) + hu + ROW(0);
    c = ROW(3) - ROW(2) + hu - ROW(0);
    planeFromPoints(&volume->planes[0], &b, &a, &c);

    a = ROW(3) + ROW(2) - hu + ROW(0);
    b = ROW(3) - ROW(2) - hu + ROW(0);
    c = ROW(3) - ROW(2) - hu - ROW(0);
    planeFromPoints(&volume->planes[1], &b, &a, &c);

    a = ROW(3) - hd + ROW(1) + ROW(0);
    b = ROW(3) - hd - ROW(1) + ROW(0);
    c = ROW(3) - hd - ROW(1) - ROW(0);
    planeFromPoints(&volume->planes[2], &b, &a, &c);

    a = ROW(3) + hd + ROW(1) + ROW(0);
    b = ROW(3) + hd - ROW(1) + ROW(0);
    c = ROW(3) + hd - ROW(1) - ROW(0);
    planeFromPoints(&volume->planes[3], &b, &a, &c);

    a = ROW(3) + ROW(2) + ROW(1) + hl;
    b = ROW(3) + ROW(2) - ROW(1) + hl;
    c = ROW(3) - ROW(2) - ROW(1) + hl;
    planeFromPoints(&volume->planes[4], &b, &a, &c);

    a = ROW(3) + ROW(2) + ROW(1) - hl;
    b = ROW(3) + ROW(2) - ROW(1) - hl;
    c = ROW(3) - ROW(2) - ROW(1) - hl;
    planeFromPoints(&volume->planes[5], &b, &a, &c);
}
#undef ROW

void PvsData::readVector(VecFx32* out, const std::vector<XmlAttribute>& attrs) {
    for (u32 i = 0; i < attrs.size(); i++) {
        if (attrs[i].name == NameId<XmlNames>("x")) {
            // REVISIT: the pair through a pointer only so that the string's fields are read off it (+5, +12) as
            // in the ROM; with attrs[i].unk_04.c_str() the string's address is kept in a register.
            const XmlAttribute* attr = &attrs[i];
            out->x = (fx32)((f32)atof(attr->value.c_str()) * 4096.0f);
        }
        if (attrs[i].name == NameId<XmlNames>("y")) {
            const XmlAttribute* attr = &attrs[i];
            out->y = (fx32)((f32)atof(attr->value.c_str()) * 4096.0f);
        }
        if (attrs[i].name == NameId<XmlNames>("z")) {
            const XmlAttribute* attr = &attrs[i];
            out->z = (fx32)((f32)atof(attr->value.c_str()) * 4096.0f);
        }
    }
}

BOOL PvsData::load(const char* name_) {
    std::string path(name_);
    std::string dir;
    dir = path;
    path.insert(0, "graphics/");
    path.append(".pvs");
    std::string::size_type pos = dir.rfind('\\');
    if (pos != std::string::npos) {
        dir.erase(pos + 1);
    }
    FileStream* file = fileSystem->open(path.c_str(), 1);
    if (file->isOpen()) {
        s32 size = file->getSize();
        if (size != 0) {
            char* buf = new char[size + 1];
            if (buf != 0 && file->read(buf, size)) {
                file->close();
                delete file;
                buf[size] = 0;
                if (xmlReader == 0) {
                    xmlReader = new XmlReader;
                }
                XmlElement* root = xmlReader->parse(buf, size);
                delete[] buf;
                if (root == 0) {
                    return FALSE;
                }
                if (root->name != NameId<XmlNames>("pvs")) {
                    delete root;
                    return FALSE;
                }
                std::vector<NameId<GraphicsNames> > names;
                std::string str;
                for (XmlElement* element = (XmlElement*)root->firstChild; element != 0; element = (XmlElement*)element->next) {
                    if (element->name == NameId<XmlNames>("sets")) {
                        const char* count = element->getAttribute(NameId<XmlNames>("count"));
                        if (count != 0) {
                            names.reserve(atoi(count));
                        }
                        for (XmlElement* child = (XmlElement*)element->firstChild; child != 0; child = (XmlElement*)child->next) {
                            if (child->name == NameId<XmlNames>("Set")) {
                                std::string s(child->getAttribute(NameId<XmlNames>("name")));
                                names.push_back(NameId<GraphicsNames>(s.c_str()));
                                s.insert(0, dir);
                                modelNames.push_back(NameId<GraphicsNames>(s.c_str()));
                            }
                        }
                    } else if (element->name == NameId<XmlNames>("viewVolume")) {
                        PvsViewVolume set;
                        VecFx32 scale;
                        // REVISIT: through a pointer only so that the compiler takes the matrix's address again at
                        // each use, as the ROM does; with the identity in the matrix's constructor it reuses the
                        // planes' end pointer.
                        MtxFx43* mtx = &set.matrix.mtx;
                        MTX_Identity43(mtx);
                        set.streamed.reserve(modelNames.size());
                        set.visible.reserve(modelNames.size());
                        for (u32 i = 0; i < modelNames.size(); i++) {
                            set.streamed.push_back(false);
                            set.visible.push_back(false);
                        }
                        for (XmlElement* child = (XmlElement*)element->firstChild; child != 0; child = (XmlElement*)child->next) {
                            if (child->name == NameId<XmlNames>("Translate")) {
                                readVector((VecFx32*)mtx->m[3], child->attributes);
                            } else if (child->name == NameId<XmlNames>("Scale")) {
                                readVector(&scale, child->attributes);
                            } else if (child->name == NameId<XmlNames>("Up")) {
                                readVector((VecFx32*)mtx->m[1], child->attributes);
                            } else if (child->name == NameId<XmlNames>("Dir")) {
                                readVector((VecFx32*)mtx->m[2], child->attributes);
                            } else if (child->name == NameId<XmlNames>("Lateral")) {
                                readVector((VecFx32*)mtx->m[0], child->attributes);
                            } else if (child->name == NameId<XmlNames>("VisibleSet")) {
                                NameId<GraphicsNames> n(child->getAttribute(NameId<XmlNames>("name")));
                                bool found = false;
                                u32 cnt = names.size();
                                for (u32 i = 0; i < cnt && !found; i++) {
                                    if (n == names[i]) {
                                        found = true;
                                        set.visible[i] = true;
                                    }
                                }
                            } else if (child->name == NameId<XmlNames>("Streaming")) {
                                NameId<GraphicsNames> n(child->getAttribute(NameId<XmlNames>("name")));
                                bool found = false;
                                u32 cnt = names.size();
                                for (u32 i = 0; i < cnt && !found; i++) {
                                    if (n == names[i]) {
                                        found = true;
                                        set.streamed[i] = true;
                                    }
                                }
                            }
                        }
                        buildPlanes(mtx, &set);
                        viewVolumes.push_back(set);
                    } else if (element->name == NameId<XmlNames>("TextureBatch")) {
                        textureBatch = element->getAttribute(NameId<XmlNames>("name"));
                        textureBatch.insert(0, dir);
                        hasTextureBatch = 1;
                    }
                }
                delete root;
                delete xmlReader;
                xmlReader = 0;
                lastVisible.resize(modelNames.size());
                visible.resize(modelNames.size(), false);
                unk_44.resize(modelNames.size(), false);
                unk_50.resize(modelNames.size(), false);
                for (u32 i = 0; i < modelNames.size(); i++) {
                    unk_50[i] = lastVisible[i] = visible[i] = unk_44[i] = false;
                }
                return TRUE;
            }
        }
    }
    delete file;
    return FALSE;
}

#include <nitro/code32.h>

void PvsData::updateVisibility() {
    u32 n = modelNames.size();
    for (u32 i = 0; i < n; i++) {
        lastVisible[i] = visible[i];
        visible[i] = unk_44[i] = false;
    }
    bool none = true;
    u32 cnt = viewVolumes.size();
    const VecFx32& cameraPos = *(const VecFx32*)((Camera*)graphicsManagerObject->currentCamera)->matrix.m[3];
    fx32 x = cameraPos.x;
    fx32 y = cameraPos.y;
    fx32 z = cameraPos.z;
    for (u32 i = 0; i < cnt; i++) {
        // REVISIT: the sign tested with & 0x80000000 only because the ROM does (ands); < 0 gives a bpl.
        if ((viewVolumes[i].planes[2].distanceTo(x, y, z) & 0x80000000) && !(viewVolumes[i].planes[3].distanceTo(x, y, z) & 0x80000000) &&
            (viewVolumes[i].planes[4].distanceTo(x, y, z) & 0x80000000) && !(viewVolumes[i].planes[5].distanceTo(x, y, z) & 0x80000000)) {
            none = false;
            u32 count = viewVolumes[i].visible.size();
            for (u32 j = 0; j < count; j++) {
                if (viewVolumes[i].visible[j]) {
                    visible[j] = true;
                }
            }
        }
    }
    if (none) {
        for (u32 i = 0; i < n; i++) {
            visible[i] = lastVisible[i];
        }
    }
}

#include <nitro/codereset.h>

void PvsData::freeFileData() {}
void PvsData::onLoaded() {}
void PvsData::onLastUser() {}
void PvsData::onFirstUser() {}
