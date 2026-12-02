// 0x02053d2c..0x020559dc (.text), 0x020dd9d4..0x020ddd6c (.data): one translation unit, Thumb.
//
// Unk_02054d08, the objects of the table Unk_020f56d4: a model loaded by name from "graphics/<name>" (.nsbmd, and
// .nsbta/.nsbma when they exist), its textures bound from Unk_020fc150, its materials' colours set from the manager
// (data_027e04a0) and its bounding sphere (unk_58..unk_64). The object's functions come in the reverse of their
// order here, then the copies (std::string's, the vector's, the bases' inline functions) and the thunks.
// Names are placeholders: an address, a vtable slot or an offset, nothing about what a thing is for.
#include <nitro.h>
#include <string.h>

#include "unk_02046e5c.h"
#include "unk_020f5720.h"

extern "C" int stricmp(const char* a, const char* b);

// NitroSystem G3D's resources (nnsys/g3d/binres/res_struct.h), the parts used here, and its inline accessors.
struct NNSG3dResFileHeader {
    u32 signature;
    u16 byteOrder;
    u16 version;
    u32 fileSize;
    u16 headerSize;
    u16 dataBlocks;
};

struct NNSG3dResDataBlockHeader {
    u32 kind;
    u32 size;
};

struct NNSG3dResMdlInfo {
    u8 sbcType;
    u8 scalingRule;
    u8 texMtxMode;
    u8 numNode;
    u8 numMat;
    u8 numShp;
    u8 firstUnusedMtxStackID;
    u8 dummy_;
    fx32 posScale;
    fx32 invPosScale;
    u16 numVertex;
    u16 numPolygon;
    u16 numTriangle;
    u16 numQuad;
    fx16 boxX, boxY, boxZ;
    fx16 boxW, boxH, boxD;
    fx32 boxPosScale;
    fx32 boxInvPosScale;
};

struct NNSG3dResMdl {
    u32 size;
    u32 ofsSbc;
    u32 ofsMat;
    u32 ofsShp;
    u32 ofsEvpMtx;
    NNSG3dResMdlInfo info;
};

struct NNSG3dResDictEntryHeader {
    u16 sizeUnit;
    u16 ofsName;
    u8 data[4];
};

struct NNSG3dResDict {
    u8 revision;
    u8 numEntry;
    u16 sizeDictBlk;
    u16 dummy_;
    u16 ofsEntry;
};

struct NNSG3dResName {
    u32 val[4];
};

struct NNSG3dResMdlSet {
    NNSG3dResDataBlockHeader header;
    NNSG3dResDict dict;
};

struct NNSG3dResMat {
    u16 ofsDictTexToMatList;
    u16 ofsDictPlttToMatList;
    NNSG3dResDict dict;
};

struct NNSG3dResMatData {
    u16 itemTag;
    u16 size;
    u32 diffAmb;
    u32 specEmi;
    u32 polyAttr;
    u32 polyAttrMask;
    u32 texImageParam;
    u32 texImageParamMask;
    u16 texPlttBase;
    u16 flag;
    u16 origWidth, origHeight;
    fx32 magW;
    fx32 magH;
};

struct NNSG3dResDictTexToMatIdxData {
    u16 offset;
    u8 numIdx;
    u8 flag;
};

struct NNSG3dResDictPlttToMatIdxData {
    u16 offset;
    u8 numIdx;
    u8 flag;
};

static inline const NNSG3dResName* NNS_G3dGetResNameByIdx(const NNSG3dResDict* dict, u32 idx) {
    NNSG3dResDictEntryHeader* hdr = (NNSG3dResDictEntryHeader*)((u8*)dict + dict->ofsEntry);
    return (NNSG3dResName*)((u8*)hdr + hdr->ofsName + sizeof(NNSG3dResName) * idx);
}

static inline void* NNS_G3dGetResDataByIdx(const NNSG3dResDict* dict, u32 idx) {
    NNSG3dResDictEntryHeader* hdr = (NNSG3dResDictEntryHeader*)((u8*)dict + dict->ofsEntry);
    return (void*)(&hdr->data[0] + hdr->sizeUnit * idx);
}

static inline NNSG3dResMdl* NNS_G3dGetMdlByIdx(const NNSG3dResMdlSet* mdlSet, u32 idx) {
    u32* data = (u32*)NNS_G3dGetResDataByIdx(&mdlSet->dict, idx);
    return (NNSG3dResMdl*)((u8*)mdlSet + *data);
}

static inline NNSG3dResMat* NNS_G3dGetMat(const NNSG3dResMdl* mdl) {
    return (NNSG3dResMat*)((u8*)mdl + mdl->ofsMat);
}

static inline const NNSG3dResName* NNS_G3dGetMatNameByIdx(const NNSG3dResMat* mat, u32 idx) {
    return NNS_G3dGetResNameByIdx(&mat->dict, idx);
}

static inline NNSG3dResMatData* NNSi_G3dGetMatDataByIdx(const NNSG3dResMat* mat, u32 idx) {
    u32* data = (u32*)NNS_G3dGetResDataByIdx(&mat->dict, idx);
    return (NNSG3dResMatData*)((u8*)mat + *data);
}

static inline NNSG3dResDataBlockHeader* Unk_firstBlock(const NNSG3dResFileHeader* h) {
    return (NNSG3dResDataBlockHeader*)((u8*)h + *(u32*)((u8*)h + h->headerSize));
}

extern "C" {
u32 NNS_G3dMdlGetMdlLightEnableFlag(const NNSG3dResMdl* pMdl, u32 matID);
void NNS_G3dMdlSetMdlLightEnableFlag(NNSG3dResMdl* pMdl, u32 matID, int light);
void NNS_G3dMdlSetMdlPolygonID(NNSG3dResMdl* pMdl, u32 matID, int polygonID);
void NNS_G3dMdlSetMdlAlpha(NNSG3dResMdl* pMdl, u32 matID, int alpha);
void NNS_G3dMdlSetMdlAmb(NNSG3dResMdl* pMdl, u32 matID, GXRgb col);
void NNS_G3dMdlSetMdlSpec(NNSG3dResMdl* pMdl, u32 matID, GXRgb col);
void NNS_G3dMdlSetMdlDiff(NNSG3dResMdl* pMdl, u32 matID, GXRgb col);
}

// The file system's files (src/unk_0203df5c.cpp).
struct Unk_020dd150 {
    virtual ~Unk_020dd150() {}
    virtual BOOL vf2() = 0;
    virtual s32 vf3(void* buf, s32 size) = 0;
    virtual void vf4() = 0;
    virtual void vf5() = 0;
    virtual s32 vf6() = 0;
};

// Singletons made on first use (Unk_020fc150 as in src/unk_02046e5c.cpp).
struct Unk_020fc150 {
    s32 unk_00;
    s32 unk_04;
    s32 unk_08;
    u8 unk_0C[0x24];
    Unk_020fc150();  // 0x02078b88
    void func_02078434();
    u32 func_0207847c(void* tex, const char* name, int a);
    void func_02078528(Unk_02054d08* o, std::vector<Unk_0203fb84_T<Unk_02078664> >* v);
    Unk_02078664* func_02078664(Unk_02054d08* o, const NNSG3dResName* name);
    void func_02078748(Unk_02054d08* o);
    Unk_02078664* func_020788a4(Unk_02054d08* o, void* tex, int i);
};
struct Unk_020fc1b0 {
    u8 unk_00[0x1c];
    Unk_020fc1b0();  // 0x0207bfa0
    void func_0207bdbc(Unk_020ddbbc* p);
};
extern "C" Unk_020fc150* data_020fc150;
extern "C" Unk_020fc1b0* data_020fc1b0;
extern "C" Unk_020dd464* data_027e04a0;

static inline Unk_020fc150* getUnk_020fc150() {
    if (data_020fc150 == 0) {
        data_020fc150 = new Unk_020fc150();
    }
    return data_020fc150;
}
static inline Unk_020fc1b0* getUnk_020fc1b0() {
    if (data_020fc1b0 == 0) {
        data_020fc1b0 = new Unk_020fc1b0();
    }
    return data_020fc1b0;
}

// The tables' objects' destructor (declared in src/unk_02046e5c.h).
template <class Tag>
inline Unk_0204ce98_T<Tag>::~Unk_0204ce98_T() {}

template <class Tag>
BOOL Unk_020ddadc_T<Tag>::vf1() { return TRUE; }

template <class Tag>
BOOL Unk_020ddadc_T<Tag>::vf6() { return unk_10; }

Unk_02054d08::Unk_02054d08(u8 flag)
    : unk_20(0), unk_24(0), unk_28(0), unk_2C(0), unk_30(0), unk_34(0), unk_3C(0), unk_40(0), unk_44(0), unk_45(0),
      unk_46(0), unk_48(-1), unk_4C(-1), unk_50(-1), unk_54(0), unk_55(flag), unk_58(0), unk_5C(0), unk_60(0),
      unk_64(0), unk_68(0), unk_69(0) {}

Unk_02054d08::~Unk_02054d08() {
    Unk_020f5720* fs = data_020f5720;
    if (unk_48 != -1) {
        fs->vf8(unk_48);
    }
    if (unk_4C != -1) {
        fs->vf8(unk_4C);
    }
    if (unk_50 != -1) {
        fs->vf8(unk_50);
    }
    getUnk_020fc1b0()->func_0207bdbc(this);
    unk_14.clear();
    getUnk_020fc150()->func_02078748(this);
    delete[] (u8*)unk_30;
    delete[] (u8*)unk_34;
    delete[] (u8*)unk_3C;
    delete[] (u8*)unk_40;
}

Unk_0203fb84_T<Unk_0204ce98_T<Unk_020f35f0> > Unk_020f56d4::create(const Unk_020069b8_T<Unk_020f35f0>& k, BOOL) {
    u8 flag = 0;
    if (strstr(const_cast<Unk_020069b8_T<Unk_020f35f0>&>(k).func_020444e4(), "texturebatch") != 0 ||
        strstr(const_cast<Unk_020069b8_T<Unk_020f35f0>&>(k).func_020444e4(), "textureBatch") != 0) {
        flag = 1;
    }
    Unk_0203fb84_T<Unk_02054d08> p = new Unk_02054d08(flag);
    BOOL ok = p->vf7(const_cast<Unk_020069b8_T<Unk_020f35f0>&>(k).func_020444e4());
    p->unk_10 = 0;
    if (ok) {
        p->func_02054d08_a();
    }
    return p.ptr;
}

void Unk_02054d08::vf0() {}

BOOL Unk_02054d08::vf1() { return FALSE; }

BOOL Unk_02054d08::vf7(const char* name) {
    std::string path(name);
    path.insert(0, "graphics/");
    if (strstr(name, "cars") != 0) {
        unk_68 = 1;
    }
    if (strstr(name, "tracks") != 0 || strstr(name, "misc") != 0) {
        unk_69 = 1;
    }
    if (func_02054908(path, ".nsbmd")) {
        unk_44 = 0;
        unk_45 = func_02054aec(path, ".nsbta", &unk_3C);
        unk_46 = func_02054aec(path, ".nsbma", &unk_40);
        func_02053e4c();
        if (unk_55) {
            getUnk_020fc150()->func_02078528(this, &unk_14);
            if (data_027e04a0->func_020485b0()) {
                getUnk_020fc150()->func_02078434();
                delete[] (u8*)unk_30;
                delete[] (u8*)unk_34;
                delete[] (u8*)unk_3C;
                delete[] (u8*)unk_40;
                unk_30 = 0;
                unk_34 = 0;
                unk_3C = 0;
                unk_40 = 0;
                unk_24 = 0;
                unk_20 = 0;
            }
        }
        return TRUE;
    }
    return FALSE;
}

BOOL Unk_02054d08::func_02054aec(std::string path, const char* ext, void** out) {
    path += ext;
    Unk_020dd150* f = data_020f5720->vf0(path.c_str(), 1);
    if (f->vf2()) {
        s32 size = f->vf6();
        if (size != 0) {
            delete[] (u8*)*out;
            *out = new u8[size];
            if (*out != 0 && f->vf3(*out, size)) {
                f->vf5();
                delete f;
                return TRUE;
            }
        }
    }
    delete f;
    return FALSE;
}

BOOL Unk_02054d08::func_02054908(std::string path, const char* ext) {
    path += ext;
    Unk_020dd150* f = data_020f5720->vf0(path.c_str(), 1);
    if (f->vf2()) {
        if (f->vf6()) {
            NNSG3dResFileHeader hdr;
            if (!f->vf3(&hdr, sizeof(hdr))) {
                delete f;
                return FALSE;
            }
            for (int i = 0; i < hdr.dataBlocks; i++) {
                u32 ofs;
                if (!f->vf3(&ofs, sizeof(ofs))) {
                    delete f;
                    return FALSE;
                }
            }
            NNSG3dResDataBlockHeader blk;
            if (!f->vf3(&blk, sizeof(blk))) {
                delete f;
                return FALSE;
            }
            u32 size = blk.size;
            unk_30 = (NNSG3dResMdlSet*)new u8[size];
            if (unk_30 == 0) {
                delete f;
                return FALSE;
            }
            if (!f->vf3((u8*)unk_30 + sizeof(blk), size - sizeof(blk))) {
                delete[] (u8*)unk_30;
                delete f;
                return FALSE;
            }
            memcpy(unk_30, &blk, sizeof(blk));
            DC_FlushRange(unk_30, size);
            if (hdr.dataBlocks > 1) {
                NNSG3dResDataBlockHeader tex;
                if (!f->vf3(&tex, sizeof(tex))) {
                    delete[] (u8*)unk_30;
                    delete f;
                    return FALSE;
                }
                u32 texSize = tex.size;
                unk_34 = new u8[texSize];
                if (unk_34 == 0) {
                    delete[] (u8*)unk_30;
                    delete f;
                    return FALSE;
                }
                unk_38 = texSize;
                if (!f->vf3((u8*)unk_34 + sizeof(tex), texSize - sizeof(tex))) {
                    delete[] (u8*)unk_34;
                    delete[] (u8*)unk_30;
                    delete f;
                    return FALSE;
                }
                memcpy(unk_34, &tex, sizeof(tex));
            }
        }
        delete f;
        return TRUE;
    }
    return FALSE;
}

extern "C" void func_020548cc(Unk_0204ce98_T<Unk_020f35f0>* p) {
    Unk_02054d08* o = static_cast<Unk_02054d08*>(p);
    if (o->unk_28 != 0 && --o->unk_28 == 0) {
        o->unk_14.clear();
    }
}

extern "C" void func_020548b4(Unk_0204ce98_T<Unk_020f35f0>* p) {
    Unk_02054d08* o = static_cast<Unk_02054d08*>(p);
    if (++o->unk_28 == 1) {
        o->func_02053f14();
    }
}

static inline GXRgb Unk_toRgb(const Unk_020dd464_7B8& c) {
    return GX_RGB(c.unk_00 / 132, c.unk_04 / 132, c.unk_08 / 132);
}

void Unk_02054d08::func_020543ac() {
    Unk_020dd464_7B8 amb(0x11f, 0x11f, 0x11f, 0x1000);
    Unk_020dd464_7B8 diff(0x9ec, 0x9ec, 0x9ec, 0x1000);
    Unk_020dd464_7B8 spec;
    u8 light = data_027e04a0->func_02049bd8(0, &amb, &diff, &spec);
    for (int i = 0; i < unk_20->info.numMat; i++) {
        const char* name = (const char*)NNS_G3dGetMatNameByIdx(NNS_G3dGetMat(unk_20), i);
        if (NNS_G3dMdlGetMdlLightEnableFlag(unk_20, i)) {
            NNS_G3dMdlSetMdlLightEnableFlag(unk_20, i, light);
        }
        if (strncmp(name, "sky0", 4) != 0 && strncmp(name, "Sky0", 4) != 0 && strncmp(name, "SKY0", 4) != 0) {
            NNSG3dResMatData* m = NNSi_G3dGetMatDataByIdx(NNS_G3dGetMat(unk_20), i);
            m->polyAttr |= 0x8000;
            m->polyAttr |= 0x1000;
        }
        if (unk_68) {
            NNS_G3dMdlSetMdlPolygonID(unk_20, i, 2);
        }
        if (unk_68) {
            NNS_G3dMdlSetMdlAmb(unk_20, i, Unk_toRgb(amb));
            NNS_G3dMdlSetMdlSpec(unk_20, i, Unk_toRgb(spec));
            NNS_G3dMdlSetMdlDiff(unk_20, i, Unk_toRgb(diff));
            NNSi_G3dGetMatDataByIdx(NNS_G3dGetMat(unk_20), i)->specEmi |= 0x8000;
            if (stricmp(name, "lights") == 0 || stricmp(name, "light") == 0) {
                NNS_G3dMdlSetMdlAlpha(unk_20, i, 4);
            } else if (stricmp(name, "underside") == 0) {
                NNS_G3dMdlSetMdlAmb(unk_20, i, 0x842);
                NNS_G3dMdlSetMdlSpec(unk_20, i, 0);
                NNS_G3dMdlSetMdlDiff(unk_20, i, 0x842);
            }
        } else {
            if (unk_69) {
                Unk_020dd464_7B8 amb2(0x4a4, 0x4a4, 0x4a4, 0x1000);
                Unk_020dd464_7B8 diff2(0x51f, 0x51f, 0x51f, 0x1000);
                Unk_020dd464_7B8 spec2(0x5ec, 0x5ec, 0x68f, 0x1000);
                data_027e04a0->func_02049bd8(1, &amb2, &diff2, &spec2);
                if (stricmp(name, "Cliff") == 0 || stricmp(name, "DirtRoad_LOD") == 0 || stricmp(name, "DirtRoad") == 0 ||
                    stricmp(name, "RallyGrass") == 0 || stricmp(name, "RallyTroncs") == 0 ||
                    stricmp(name, "Trunk2") == 0 || stricmp(name, "Trunk") == 0 || stricmp(name, "WoodToDirt") == 0 ||
                    stricmp(name, "Foliage") == 0 || stricmp(name, "GrassBorder1") == 0 ||
                    stricmp(name, "GrassBorder1") == 0 || stricmp(name, "GrassBorder2") == 0) {
                    spec2 = Unk_020dd464_7B8(0, 0, 0, 0x1000);
                } else if (stricmp(name, "dunes") == 0) {
                    spec2 = Unk_020dd464_7B8(spec2.unk_00 >> 1, spec2.unk_04 >> 1, spec2.unk_08 >> 1, 0x1000);
                }
                NNS_G3dMdlSetMdlAmb(unk_20, i, Unk_toRgb(amb2));
                NNS_G3dMdlSetMdlSpec(unk_20, i, Unk_toRgb(spec2));
                NNS_G3dMdlSetMdlDiff(unk_20, i, Unk_toRgb(diff2));
                NNS_G3dMdlSetMdlLightEnableFlag(unk_20, i, 0xc);
            }
        }
        if (stricmp(name, "tracklight") == 0) {
            NNSi_G3dGetMatDataByIdx(NNS_G3dGetMat(unk_20), i)->diffAmb = 0x7fff7fff;
        } else if (stricmp(name, "shadowback") == 0) {
            NNSG3dResMatData* m = NNSi_G3dGetMatDataByIdx(NNS_G3dGetMat(unk_20), i);
            m->polyAttr = (m->polyAttr & 0xc0e0ff00) | 0x000c0070;
            m->polyAttr = (m->polyAttr & 0xc0ffff30) | 0x030000c0;
        } else if (stricmp(name, "shadowfront") == 0) {
            NNSG3dResMatData* m = NNSi_G3dGetMatDataByIdx(NNS_G3dGetMat(unk_20), i);
            m->polyAttr = (m->polyAttr & 0xc0e0ff00) | 0x000c0070;
        }
    }
}

// REVISIT: a counted pointer like Unk_0203fb84_T whose release reads ptr again after the count's decrement, as the
// temporary in func_02053f14's first loop does (Unk_0203fb84_T keeps it, as the vector's copies here need). Which
// type the original pushed (or what made it read ptr again) is not known.
struct Unk_02053f14_Ref {
    Unk_02078664* ptr;
    Unk_02053f14_Ref(Unk_02078664* p) : ptr(p) {
        if (ptr != 0) {
            ptr->refCount++;
        }
    }
    ~Unk_02053f14_Ref() {
        if (ptr != 0) {
            ptr->refCount--;
            if (ptr->refCount == 0) {
                delete static_cast<Unk_020065f0*>(ptr);
            }
        }
    }
};

BOOL Unk_02054d08::func_02053f14() {
    if (unk_55 != 0) {
        return FALSE;
    }
    {
        NNSG3dResMdlSet* mdlSet = unk_30;
        NNSG3dResMdl* mdl = NNS_G3dGetMdlByIdx(mdlSet, 0);
        NNSG3dResMat* mat = NNS_G3dGetMat(mdl);
        NNSG3dResDict* texDict = (NNSG3dResDict*)((u8*)mat + mat->ofsDictTexToMatList);
        Unk_020fc150* tb = getUnk_020fc150();
        int i;
        for (i = 0; i < texDict->numEntry; i++) {
            Unk_02078664* t;
            if (unk_34 != 0) {
                t = tb->func_020788a4(this, unk_34, i);
            } else {
                t = tb->func_02078664(this, NNS_G3dGetResNameByIdx(texDict, i));
            }
            if (t != 0) {
                Unk_02053f14_Ref p(t);
                unk_14.push_back(reinterpret_cast<const Unk_0203fb84_T<Unk_02078664>&>(p));
            }
        }
        for (u32 j = 0; j < texDict->numEntry; j++) {
            const NNSG3dResName* name = NNS_G3dGetResNameByIdx(texDict, j);
            NNSG3dResDictTexToMatIdxData* data = (NNSG3dResDictTexToMatIdxData*)NNS_G3dGetResDataByIdx(texDict, j);
            u32 count = unk_14.size();
            for (u32 k = 0; k < count; k++) {
                Unk_02078664* t = unk_14[k];
                if (t->unk_08[0] == name->val[0] && t->unk_08[1] == name->val[1] && t->unk_08[2] == name->val[2] &&
                    t->unk_08[3] == name->val[3]) {
                    u8* idx = (u8*)mat + data->offset;
                    u32 param = t->unk_30 & 0xffff;
                    for (u32 n = 0; n < data->numIdx; n++) {
                        NNSG3dResMatData* m = NNSi_G3dGetMatDataByIdx(mat, idx[n]);
                        m->texImageParam = (m->texImageParam & 0xffff0000) | ((t->unk_28 & 0xffff0000) + param);
                        u32 w = t->unk_2C & 0x7ff;
                        u32 h = (t->unk_2C >> 11) & 0x7ff;
                        m->magW = (w != m->origWidth) ? FX_Div(w << FX32_SHIFT, m->origWidth << FX32_SHIFT) : FX32_ONE;
                        m->magH = (h != m->origHeight) ? FX_Div(h << FX32_SHIFT, m->origHeight << FX32_SHIFT) : FX32_ONE;
                    }
                }
            }
        }
        NNSG3dResDict* plttDict = (NNSG3dResDict*)((u8*)mat + mat->ofsDictPlttToMatList);
        for (u32 j = 0; j < plttDict->numEntry; j++) {
            const NNSG3dResName* name = NNS_G3dGetResNameByIdx(plttDict, j);
            NNSG3dResDictPlttToMatIdxData* data = (NNSG3dResDictPlttToMatIdxData*)NNS_G3dGetResDataByIdx(plttDict, j);
            u32 count = unk_14.size();
            for (u32 k = 0; k < count; k++) {
                Unk_02078664* t = unk_14[k];
                if (t->unk_18[0] == name->val[0] && t->unk_18[1] == name->val[1] && t->unk_18[2] == name->val[2] &&
                    t->unk_18[3] == name->val[3]) {
                    // As NitroSystem's bindMdlPltt_Internal_ (kernel.c), with the palette at offset 0.
                    u8* base = (u8*)mat + data->offset;
                    u16 plttBase = 0;
                    u16 vramOffset = (u16)(t->unk_34 & 0xffff);
                    if (!(t->unk_40 & 1)) {
                        plttBase >>= 1;
                        vramOffset >>= 1;
                    }
                    for (u32 n = 0; n < data->numIdx; n++) {
                        NNSG3dResMatData* m = NNSi_G3dGetMatDataByIdx(mat, *(base + n));
                        m->texPlttBase = (u16)(plttBase + vramOffset);
                    }
                }
            }
        }
        if (unk_58 == 0) {
            NNSG3dResMdl* m = NNS_G3dGetMdlByIdx(mdlSet, 0);
            if (m != 0) {
                fx32 s = m->info.boxPosScale;
                // REVISIT: height and depth first, in locals, only for the ROM's order (an initializer or VEC_Set with
                // the three products computes them in another order); FX_MulInline as the ROM inlines the product.
                fx32 h = FX_MulInline(s, m->info.boxH);
                fx32 d = FX_MulInline(s, m->info.boxD);
                VecFx32 v;
                VEC_Set(&v, FX_MulInline(s, m->info.boxW), h, d);
                unk_58 = VEC_Mag(&v);
                unk_58 = FX_MulInline(unk_58, 0x10cd);
                unk_5C = FX_MulInline(s, m->info.boxX);
                unk_60 = FX_MulInline(s, m->info.boxY);
                unk_64 = FX_MulInline(s, m->info.boxZ);
            }
        }
    }
    return TRUE;
}

u8 Unk_02054d08::func_02053f00(const NNSG3dResFileHeader* file) {
    if (file == 0) {
        return 0;
    }
    return ((NNSG3dResMdlSet*)Unk_firstBlock(file))->dict.numEntry;
}

void* Unk_02054d08::func_02053efc() { return unk_34; }

u32 Unk_02054d08::func_02053ea4() {
    if (unk_34 != 0) {
        char name[16];
        MI_CpuClearFast(name, sizeof(name));
        // REVISIT: through a pointer only so that strcpy stays a call (with the literal it is expanded inline), as in
        // unk_02046e5c.cpp's vf31; what the original wrote is not known (a name defined elsewhere?).
        const char* const s = "custom_pl";
        strcpy(name, s);
        return getUnk_020fc150()->func_0207847c(unk_34, name, 0);
    }
    return 0;
}

BOOL Unk_02054d08::func_02053ea0() { return FALSE; }

// REVISIT: vf7 is its only caller and the compiler would inline it there; the ROM calls it. The pragma stands for
// whatever kept it out of line in the original (as in unk_0203df5c.cpp).
#pragma auto_inline off
void Unk_02054d08::func_02053e4c() {
    NNSG3dResMdlSet* set = unk_30;
    if (set != 0) {
        unk_20 = NNS_G3dGetMdlByIdx(set, 0);
        NNSG3dResMdl* mdl = NNS_G3dGetMdlByIdx(set, 0);
        if (mdl != 0) {
            NNSG3dResMat* mat = NNS_G3dGetMat(mdl);
            if (mat != 0) {
                NNSG3dResDict* texDict = (NNSG3dResDict*)((u8*)mat + mat->ofsDictTexToMatList);
                if (texDict != 0) {
                    unk_14.reserve(texDict->numEntry);
                }
            }
        }
    }
    delete[] (u8*)unk_2C;
    unk_2C = 0;
    func_020543ac();
}
#pragma auto_inline reset

extern "C" void func_02053e08(Unk_0204ce98_T<Unk_020f35f0>* p) {
    Unk_02054d08* o = static_cast<Unk_02054d08*>(p);
    if (o->unk_34 != 0) {
        DC_FlushRange(o->unk_34, o->unk_38);
    }
    getUnk_020fc150()->func_02078434();
    delete[] (u8*)o->unk_34;
    o->unk_34 = 0;
}

void Unk_02054d08::vf10() {}
void Unk_02054d08::vf4() {}
void Unk_02054d08::vf3() {}
void Unk_02054d08::vf2() {}

// REVISIT: defined for this tag only, last in the file, so that its code comes with the base's destructors as in the
// ROM; a member template definition puts it with vf1 and vf6. How the original defined it is not known.
template <>
void Unk_020ddadc_T<Unk_020f35f0>::vf0() {}
