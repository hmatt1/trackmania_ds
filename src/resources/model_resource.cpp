// 0x02053d2c..0x020559dc (.text), 0x020dd9d4..0x020ddd6c (.data): one translation unit, Thumb.
//
// Model, the objects of the table ModelTable: a model loaded by name from "graphics/<name>" (.nsbmd, and
// .nsbta/.nsbma when they exist), its textures bound from TextureManager, its materials' colours set from the manager
// (graphicsManagerObject) and its bounding sphere (boundingRadius..boundingZ). The object's functions come in the reverse of their
// order here, then the copies (std::string's, the vector's, the bases' inline functions) and the thunks.
// The functions' names (batch 28) and the fields' (F3) carry their evidence in src/resources/model_resource.h (the extern "C"
// functions' here).
#include <nitro.h>
#include <string.h>

#include "graphics_manager.h"
#include "file_stream.h"
#include "file_system.h"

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

static inline NNSG3dResDataBlockHeader* firstBlock(const NNSG3dResFileHeader* h) {  // Was Unk_firstBlock.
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

// Singletons made on first use.
#include "texture_manager.h"
#include "polled_task_list.h"
extern "C" PolledTaskList* polledTaskList;
extern "C" GraphicsManager* graphicsManagerObject;

static inline PolledTaskList* getPolledTaskList() {
    if (polledTaskList == 0) {
        polledTaskList = new PolledTaskList();
    }
    return polledTaskList;
}

// The tables' objects' destructor (declared in src/graphics/graphics_manager.h).
template <class Tag>
inline Resource<Tag>::~Resource() {}

template <class Tag>
BOOL FileResource<Tag>::poll() { return TRUE; }

template <class Tag>
BOOL FileResource<Tag>::isLoading() { return loading; }

Model::Model(u8 flag)
    : model(0), unk_24(0), textureUsers(0), unk_2C(0), modelSet(0), textureData(0), texAnimData(0), matAnimData(0), unk_44(0), hasTexAnim(0),
      hasMatAnim(0), unk_48(-1), unk_4C(-1), unk_50(-1), unk_54(0), isTextureBatch(flag), boundingRadius(0), boundingX(0), boundingY(0),
      boundingZ(0), isCar(0), isTrackOrMisc(0) {}

Model::~Model() {
    FileSystem* fs = fileSystem;
    if (unk_48 != -1) {
        fs->cancelLoad(unk_48);
    }
    if (unk_4C != -1) {
        fs->cancelLoad(unk_4C);
    }
    if (unk_50 != -1) {
        fs->cancelLoad(unk_50);
    }
    getPolledTaskList()->remove(this);
    textures.clear();
    getTextureManager()->unregisterModel(this);
    delete[] (u8*)modelSet;
    delete[] (u8*)textureData;
    delete[] (u8*)texAnimData;
    delete[] (u8*)matAnimData;
}

RefPtr<Resource<GraphicsNames> > ModelTable::create(const NameId<GraphicsNames>& name, BOOL) {
    u8 flag = 0;
    if (strstr(const_cast<NameId<GraphicsNames>&>(name).c_str(), "texturebatch") != 0 ||
        strstr(const_cast<NameId<GraphicsNames>&>(name).c_str(), "textureBatch") != 0) {
        flag = 1;
    }
    RefPtr<Model> model = new Model(flag);
    BOOL ok = model->load(const_cast<NameId<GraphicsNames>&>(name).c_str());
    model->loading = 0;
    if (ok) {
        model->markLoaded();
    }
    return model.ptr;
}

void Model::vf0() {}

BOOL Model::poll() { return FALSE; }

BOOL Model::load(const char* name_) {
    std::string path(name_);
    path.insert(0, "graphics/");
    if (strstr(name_, "cars") != 0) {
        isCar = 1;
    }
    if (strstr(name_, "tracks") != 0 || strstr(name_, "misc") != 0) {
        isTrackOrMisc = 1;
    }
    if (loadModelFile(path, ".nsbmd")) {
        unk_44 = 0;
        hasTexAnim = readWholeFile(path, ".nsbta", &texAnimData);
        hasMatAnim = readWholeFile(path, ".nsbma", &matAnimData);
        setupModel();
        if (isTextureBatch) {
            getTextureManager()->registerModel(this, &textures);
            if (graphicsManagerObject->isNotCanvasMode()) {
                getTextureManager()->waitForLoads();
                delete[] (u8*)modelSet;
                delete[] (u8*)textureData;
                delete[] (u8*)texAnimData;
                delete[] (u8*)matAnimData;
                modelSet = 0;
                textureData = 0;
                texAnimData = 0;
                matAnimData = 0;
                unk_24 = 0;
                model = 0;
            }
        }
        return TRUE;
    }
    return FALSE;
}

BOOL Model::readWholeFile(std::string path, const char* ext, void** out) {
    path += ext;
    FileStream* file = fileSystem->open(path.c_str(), 1);
    if (file->isOpen()) {
        s32 size = file->getSize();
        if (size != 0) {
            delete[] (u8*)*out;
            *out = new u8[size];
            if (*out != 0 && file->read(*out, size)) {
                file->close();
                delete file;
                return TRUE;
            }
        }
    }
    delete file;
    return FALSE;
}

BOOL Model::loadModelFile(std::string path, const char* ext) {
    path += ext;
    FileStream* file = fileSystem->open(path.c_str(), 1);
    if (file->isOpen()) {
        if (file->getSize()) {
            NNSG3dResFileHeader hdr;
            if (!file->read(&hdr, sizeof(hdr))) {
                delete file;
                return FALSE;
            }
            for (int i = 0; i < hdr.dataBlocks; i++) {
                u32 ofs;
                if (!file->read(&ofs, sizeof(ofs))) {
                    delete file;
                    return FALSE;
                }
            }
            NNSG3dResDataBlockHeader blk;
            if (!file->read(&blk, sizeof(blk))) {
                delete file;
                return FALSE;
            }
            u32 size = blk.size;
            modelSet = (NNSG3dResMdlSet*)new u8[size];
            if (modelSet == 0) {
                delete file;
                return FALSE;
            }
            if (!file->read((u8*)modelSet + sizeof(blk), size - sizeof(blk))) {
                delete[] (u8*)modelSet;
                delete file;
                return FALSE;
            }
            memcpy(modelSet, &blk, sizeof(blk));
            DC_FlushRange(modelSet, size);
            if (hdr.dataBlocks > 1) {
                NNSG3dResDataBlockHeader tex;
                if (!file->read(&tex, sizeof(tex))) {
                    delete[] (u8*)modelSet;
                    delete file;
                    return FALSE;
                }
                u32 texSize = tex.size;
                textureData = new u8[texSize];
                if (textureData == 0) {
                    delete[] (u8*)modelSet;
                    delete file;
                    return FALSE;
                }
                textureDataSize = texSize;
                if (!file->read((u8*)textureData + sizeof(tex), texSize - sizeof(tex))) {
                    delete[] (u8*)textureData;
                    delete[] (u8*)modelSet;
                    delete file;
                    return FALSE;
                }
                memcpy(textureData, &tex, sizeof(tex));
            }
        }
        delete file;
        return TRUE;
    }
    return FALSE;
}

// EVIDENCE: the last user (textureUsers to 0) drops the bound textures; the graphics manager's releaseKeptModels, the 3D
//   element and the model holder (src/graphics/particle_context.cpp) call it when they let a model go. Was func_020548cc.
extern "C" void modelReleaseTextures(Resource<GraphicsNames>* self) {
    Model* model = static_cast<Model*>(self);
    if (model->textureUsers != 0 && --model->textureUsers == 0) {
        model->textures.clear();
    }
}

// EVIDENCE: the first user (textureUsers to 1) binds the textures (bindTextures); the same callers as
//   modelReleaseTextures when they take a model. Was func_020548b4.
extern "C" void modelAcquireTextures(Resource<GraphicsNames>* self) {
    Model* model = static_cast<Model*>(self);
    if (++model->textureUsers == 1) {
        model->bindTextures();
    }
}

static inline GXRgb toRgb(const FxColor& c) {  // Was Unk_toRgb.
    return GX_RGB(c.r / 132, c.g / 132, c.b / 132);
}

void Model::setupMaterials() {
    FxColor amb(0x11f, 0x11f, 0x11f, 0x1000);
    FxColor diff(0x9ec, 0x9ec, 0x9ec, 0x1000);
    FxColor spec;
    u8 light = graphicsManagerObject->getMaterialColors(0, &amb, &diff, &spec);
    for (int i = 0; i < model->info.numMat; i++) {
        const char* name_ = (const char*)NNS_G3dGetMatNameByIdx(NNS_G3dGetMat(model), i);
        if (NNS_G3dMdlGetMdlLightEnableFlag(model, i)) {
            NNS_G3dMdlSetMdlLightEnableFlag(model, i, light);
        }
        if (strncmp(name_, "sky0", 4) != 0 && strncmp(name_, "Sky0", 4) != 0 && strncmp(name_, "SKY0", 4) != 0) {
            NNSG3dResMatData* material = NNSi_G3dGetMatDataByIdx(NNS_G3dGetMat(model), i);
            material->polyAttr |= 0x8000;
            material->polyAttr |= 0x1000;
        }
        if (isCar) {
            NNS_G3dMdlSetMdlPolygonID(model, i, 2);
        }
        if (isCar) {
            NNS_G3dMdlSetMdlAmb(model, i, toRgb(amb));
            NNS_G3dMdlSetMdlSpec(model, i, toRgb(spec));
            NNS_G3dMdlSetMdlDiff(model, i, toRgb(diff));
            NNSi_G3dGetMatDataByIdx(NNS_G3dGetMat(model), i)->specEmi |= 0x8000;
            if (stricmp(name_, "lights") == 0 || stricmp(name_, "light") == 0) {
                NNS_G3dMdlSetMdlAlpha(model, i, 4);
            } else if (stricmp(name_, "underside") == 0) {
                NNS_G3dMdlSetMdlAmb(model, i, 0x842);
                NNS_G3dMdlSetMdlSpec(model, i, 0);
                NNS_G3dMdlSetMdlDiff(model, i, 0x842);
            }
        } else {
            if (isTrackOrMisc) {
                FxColor amb2(0x4a4, 0x4a4, 0x4a4, 0x1000);
                FxColor diff2(0x51f, 0x51f, 0x51f, 0x1000);
                FxColor spec2(0x5ec, 0x5ec, 0x68f, 0x1000);
                graphicsManagerObject->getMaterialColors(1, &amb2, &diff2, &spec2);
                if (stricmp(name_, "Cliff") == 0 || stricmp(name_, "DirtRoad_LOD") == 0 || stricmp(name_, "DirtRoad") == 0 ||
                    stricmp(name_, "RallyGrass") == 0 || stricmp(name_, "RallyTroncs") == 0 ||
                    stricmp(name_, "Trunk2") == 0 || stricmp(name_, "Trunk") == 0 || stricmp(name_, "WoodToDirt") == 0 ||
                    stricmp(name_, "Foliage") == 0 || stricmp(name_, "GrassBorder1") == 0 ||
                    stricmp(name_, "GrassBorder1") == 0 || stricmp(name_, "GrassBorder2") == 0) {
                    spec2 = FxColor(0, 0, 0, 0x1000);
                } else if (stricmp(name_, "dunes") == 0) {
                    spec2 = FxColor(spec2.r >> 1, spec2.g >> 1, spec2.b >> 1, 0x1000);
                }
                NNS_G3dMdlSetMdlAmb(model, i, toRgb(amb2));
                NNS_G3dMdlSetMdlSpec(model, i, toRgb(spec2));
                NNS_G3dMdlSetMdlDiff(model, i, toRgb(diff2));
                NNS_G3dMdlSetMdlLightEnableFlag(model, i, 0xc);
            }
        }
        if (stricmp(name_, "tracklight") == 0) {
            NNSi_G3dGetMatDataByIdx(NNS_G3dGetMat(model), i)->diffAmb = 0x7fff7fff;
        } else if (stricmp(name_, "shadowback") == 0) {
            NNSG3dResMatData* material = NNSi_G3dGetMatDataByIdx(NNS_G3dGetMat(model), i);
            material->polyAttr = (material->polyAttr & 0xc0e0ff00) | 0x000c0070;
            material->polyAttr = (material->polyAttr & 0xc0ffff30) | 0x030000c0;
        } else if (stricmp(name_, "shadowfront") == 0) {
            NNSG3dResMatData* material = NNSi_G3dGetMatDataByIdx(NNS_G3dGetMat(model), i);
            material->polyAttr = (material->polyAttr & 0xc0e0ff00) | 0x000c0070;
        }
    }
}

BOOL Model::bindTextures() {
    if (isTextureBatch != 0) {
        return FALSE;
    }
    {
        NNSG3dResMdlSet* mdlSet = modelSet;
        NNSG3dResMdl* mdl = NNS_G3dGetMdlByIdx(mdlSet, 0);
        NNSG3dResMat* mat = NNS_G3dGetMat(mdl);
        NNSG3dResDict* texDict = (NNSG3dResDict*)((u8*)mat + mat->ofsDictTexToMatList);
        TextureManager* tb = getTextureManager();
        int i;
        for (i = 0; i < texDict->numEntry; i++) {
            Texture* texture;
            if (textureData != 0) {
                texture = tb->createTexture(this, textureData, i);
            } else {
                texture = tb->findTexture(this, NNS_G3dGetResNameByIdx(texDict, i));
            }
            if (texture != 0) {
                TextureRef ref(texture);
                textures.push_back(reinterpret_cast<const RefPtr<Texture>&>(ref));
            }
        }
        for (u32 j = 0; j < texDict->numEntry; j++) {
            const NNSG3dResName* name_ = NNS_G3dGetResNameByIdx(texDict, j);
            NNSG3dResDictTexToMatIdxData* data = (NNSG3dResDictTexToMatIdxData*)NNS_G3dGetResDataByIdx(texDict, j);
            u32 count = textures.size();
            for (u32 k = 0; k < count; k++) {
                Texture* texture = textures[k];
                if (texture->name[0] == name_->val[0] && texture->name[1] == name_->val[1] && texture->name[2] == name_->val[2] &&
                    texture->name[3] == name_->val[3]) {
                    u8* idx = (u8*)mat + data->offset;
                    u32 param = texture->texVramKey & 0xffff;
                    for (u32 n = 0; n < data->numIdx; n++) {
                        NNSG3dResMatData* matData = NNSi_G3dGetMatDataByIdx(mat, idx[n]);
                        matData->texImageParam = (matData->texImageParam & 0xffff0000) | ((texture->texImageParam & 0xffff0000) + param);
                        u32 w = texture->extraParam & 0x7ff;
                        u32 h = (texture->extraParam >> 11) & 0x7ff;
                        matData->magW = (w != matData->origWidth) ? FX_Div(w << FX32_SHIFT, matData->origWidth << FX32_SHIFT) : FX32_ONE;
                        matData->magH = (h != matData->origHeight) ? FX_Div(h << FX32_SHIFT, matData->origHeight << FX32_SHIFT) : FX32_ONE;
                    }
                }
            }
        }
        NNSG3dResDict* plttDict = (NNSG3dResDict*)((u8*)mat + mat->ofsDictPlttToMatList);
        for (u32 j = 0; j < plttDict->numEntry; j++) {
            const NNSG3dResName* name_ = NNS_G3dGetResNameByIdx(plttDict, j);
            NNSG3dResDictPlttToMatIdxData* data = (NNSG3dResDictPlttToMatIdxData*)NNS_G3dGetResDataByIdx(plttDict, j);
            u32 count = textures.size();
            for (u32 k = 0; k < count; k++) {
                Texture* texture = textures[k];
                if (texture->paletteName[0] == name_->val[0] && texture->paletteName[1] == name_->val[1] && texture->paletteName[2] == name_->val[2] &&
                    texture->paletteName[3] == name_->val[3]) {
                    // As NitroSystem's bindMdlPltt_Internal_ (kernel.c), with the palette at offset 0.
                    u8* base = (u8*)mat + data->offset;
                    u16 plttBase = 0;
                    u16 vramOffset = (u16)(texture->plttVramKey & 0xffff);
                    if (!(texture->plttFlag & 1)) {
                        plttBase >>= 1;
                        vramOffset >>= 1;
                    }
                    for (u32 n = 0; n < data->numIdx; n++) {
                        NNSG3dResMatData* matData = NNSi_G3dGetMatDataByIdx(mat, *(base + n));
                        matData->texPlttBase = (u16)(plttBase + vramOffset);
                    }
                }
            }
        }
        if (boundingRadius == 0) {
            NNSG3dResMdl* firstMdl = NNS_G3dGetMdlByIdx(mdlSet, 0);
            if (firstMdl != 0) {
                fx32 posScale = firstMdl->info.boxPosScale;
                // REVISIT: height and depth first, in locals, only for the ROM's order (an initializer or VEC_Set with
                // the three products computes them in another order); FX_MulInline as the ROM inlines the product.
                fx32 h = FX_MulInline(posScale, firstMdl->info.boxH);
                fx32 d = FX_MulInline(posScale, firstMdl->info.boxD);
                VecFx32 boxSize;
                VEC_Set(&boxSize, FX_MulInline(posScale, firstMdl->info.boxW), h, d);
                boundingRadius = VEC_Mag(&boxSize);
                boundingRadius = FX_MulInline(boundingRadius, 0x10cd);
                boundingX = FX_MulInline(posScale, firstMdl->info.boxX);
                boundingY = FX_MulInline(posScale, firstMdl->info.boxY);
                boundingZ = FX_MulInline(posScale, firstMdl->info.boxZ);
            }
        }
    }
    return TRUE;
}

u8 Model::getAnimationCount(const NNSG3dResFileHeader* file) {
    if (file == 0) {
        return 0;
    }
    return ((NNSG3dResMdlSet*)firstBlock(file))->dict.numEntry;
}

void* Model::getTextureData() { return textureData; }

u32 Model::getCustomPaletteSize() {
    if (textureData != 0) {
        char name_[16];
        MI_CpuClearFast(name_, sizeof(name_));
        // REVISIT: through a pointer only so that strcpy stays a call (with the literal it is expanded inline), as in
        // src/graphics/graphics_manager.cpp's modelExists; what the original wrote is not known (a name defined elsewhere?).
        const char* const prefix = "custom_pl";
        strcpy(name_, prefix);
        return getTextureManager()->getPaletteSize(textureData, name_, 0);
    }
    return 0;
}

// NOTE: empty stub in the ROM (returns FALSE); named from its callers (visual3d_context.cpp uploads paletteBuffer when
//   it returns TRUE).
BOOL Model::fillPaletteVariant(u8 a, u32 b, u16* c, u16 n) { return FALSE; }

// REVISIT: load is its only caller and the compiler would inline it there; the ROM calls it. The pragma stands for
// whatever kept it out of line in the original (as in src/core/application.cpp).
#pragma auto_inline off
void Model::setupModel() {
    NNSG3dResMdlSet* set = modelSet;
    if (set != 0) {
        model = NNS_G3dGetMdlByIdx(set, 0);
        NNSG3dResMdl* mdl = NNS_G3dGetMdlByIdx(set, 0);
        if (mdl != 0) {
            NNSG3dResMat* mat = NNS_G3dGetMat(mdl);
            if (mat != 0) {
                NNSG3dResDict* texDict = (NNSG3dResDict*)((u8*)mat + mat->ofsDictTexToMatList);
                if (texDict != 0) {
                    textures.reserve(texDict->numEntry);
                }
            }
        }
    }
    delete[] (u8*)unk_2C;
    unk_2C = 0;
    setupMaterials();
}
#pragma auto_inline reset

// EVIDENCE: flushes the texture data (textureData), waits for the texture manager's queued loads (waitForLoads), then
//   frees it; the graphics manager's keepModel does it for kept models. Was func_02053e08.
extern "C" void modelFreeTextureData(Resource<GraphicsNames>* self) {
    Model* model = static_cast<Model*>(self);
    if (model->textureData != 0) {
        DC_FlushRange(model->textureData, model->textureDataSize);
    }
    getTextureManager()->waitForLoads();
    delete[] (u8*)model->textureData;
    model->textureData = 0;
}

void Model::freeFileData() {}
void Model::onLoaded() {}
void Model::onLastUser() {}
void Model::onFirstUser() {}

// REVISIT: defined for this tag only, last in the file, so that its code comes with the base's destructors as in the
// ROM; a member template definition puts it with vf1 and vf6. How the original defined it is not known.
template <>
void FileResource<GraphicsNames>::vf0() {}
