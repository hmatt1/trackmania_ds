// 0x02071d9c..0x02074d0c (.text), 0x01ffa7c0..0x01ffb7c0 (.itcm), 0x01ffff58..0x01ffffd8 (.itcm.bss), 0x027e0890..
// 0x027e089c (DTCM .bss), 0x020d3b30 (.init), 0x020db610 (.ctor), 0x020e02d0..0x020e03b8 (.data), 0x020fbf58..
// 0x020fbf90 (.bss): one translation unit, ARM (the six NitroSystem accessors at 0x02071d9c.. and a few copies Thumb).
//
// Visual3dContext, the 3D context of a Visual3d (0x78 bytes from the pool visual3dContextPool, named
// "dsVisual3dContext"): its model, animations, lights and the ITCM drawing the frame code calls (drawVisual3dContext).
// The functions come in the reverse of their order here; the ITCM block is split around addAnimations so that the
// copies each part needs land in the ROM's section (docs/2026-11-30_mwcc_compiler_behaviour.md).
// REVISIT: the file ends in ARM (no codereset.h after code32.h): with it, the vector copies come out Thumb and do
// not match. The Thumb functions (0x02071d9c.., 0x02072608, 0x02072fb4, 0x02073338, 0x02073d20) still come out Thumb.
// REVISIT: unk_02046e5c.h has a view of Visual3dContext (what the frame code uses); this file renames it with a
// #define while including the header. The class needs the G3D structs defined here, so it is not in a shared
// header yet.
#include <nitro.h>
#include <string.h>
#include <vector>
#include <new>

#define Visual3dContext Visual3dContext_View
#include "unk_02046e5c.h"
#undef Visual3dContext
#include "unk_0204c114_impl.h"
#include "unk_020598f8.h"
#include "unk_020dd5b8.h"
#include "nns_g3d_glb.h"
#include "unk_0203df5c.h"
#include "unk_020fc150.h"

extern "C" int stricmp(const char* a, const char* b);

// ---- NitroSystem G3D, the parts used here (nnsys/g3d/kernel.h, sbc.h) ----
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

struct NNSG3dAnmObj {
    fx32 frame;
    fx32 ratio;
    void* resAnm;
    void* funcAnm;
    NNSG3dAnmObj* next;
    const void* resTex;
    u8 priority;
    u8 numMapData;
    u16 mapData[1];
};
struct NNSG3dRS_;
typedef void (*NNSG3dSbcCallBackFunc)(NNSG3dRS_*);
struct NNSG3dRenderObj {
    u32 flag;
    NNSG3dResMdl* resMdl;
    NNSG3dAnmObj* anmMat;
    void* funcBlendMat;
    NNSG3dAnmObj* anmJnt;
    void* funcBlendJnt;
    NNSG3dAnmObj* anmVis;
    void* funcBlendVis;
    NNSG3dSbcCallBackFunc cbFunc;
    u8 cbCmd;
    u8 cbTiming;
    u16 dummy_;
    NNSG3dSbcCallBackFunc cbInitFunc;
    void* ptrUser;
    u8* ptrUserSbc;
    void* recJntAnm;
    void* recMatAnm;
    u32 hintMatAnmExist[2];
    u32 hintJntAnmExist[2];
    u32 hintVisAnmExist[2];
};
struct NNSG3dJntAnmResult {
    u32 flag;
    VecFx32 scale;
    VecFx32 scaleEx0;
    VecFx32 scaleEx1;
    MtxFx33 rot;
    VecFx32 trans;
};
struct NNSG3dRS_ {
    u8* c;
    NNSG3dRenderObj* pRenderObj;
    u32 flag;
    NNSG3dSbcCallBackFunc cbVecFunc[32];
    u8 cbVecTiming[32];
    u8 currentNode;
    u8 currentMat;
    u8 currentNodeDesc;
    u8 dummy_;
    void* pMatAnmResult;
    NNSG3dJntAnmResult* pJntAnmResult;
    void* pVisAnmResult;
    u32 isMatCached[2];
    u32 isScaleCacheOne[2];
    u32 isEvpCached[2];
    const void* pResNodeInfo;
    const struct NNSG3dResMat* pResMat;
    const struct NNSG3dResShp* pResShp;
};
typedef NNSG3dRS_ NNSG3dRS;
extern "C" {
void NNS_G3dRenderObjInit(NNSG3dRenderObj* pRenderObj, NNSG3dResMdl* pResMdl);
void NNS_G3dRenderObjAddAnmObj(NNSG3dRenderObj* pRenderObj, NNSG3dAnmObj* pAnmObj);
void NNS_G3dRenderObjRemoveAnmObj(NNSG3dRenderObj* pRenderObj, NNSG3dAnmObj* pAnmObj);
void NNS_G3dRenderObjSetCallBack(NNSG3dRenderObj* pRenderObj, NNSG3dSbcCallBackFunc func, u8* cmd, u8 cbCmd,
                                 int cbTiming);
void NNS_G3dRenderObjResetCallBack(NNSG3dRenderObj* pRenderObj);
u32 NNS_G3dAnmObjCalcSizeRequired(const void* pAnm, const NNSG3dResMdl* pMdl);
void NNS_G3dAnmObjInit(NNSG3dAnmObj* pAnmObj, void* pResAnm, const NNSG3dResMdl* pResMdl, const void* pResTex);
void* NNS_G3dGetAnmByIdx(const void* pRes, u32 idx);
void NNS_G3dGeBufferOP_N(u32 op, const u32* args, u32 num);
void modelAcquireTextures(Model* self);
void modelReleaseTextures(Model* self);
}

static inline const NNSG3dResName* Unk_nodeName(const NNSG3dResMdl* mdl, int idx) {
    const NNSG3dResDict* dict = (const NNSG3dResDict*)((u8*)mdl + 0x40);
    NNSG3dResDictEntryHeader* hdr = (NNSG3dResDictEntryHeader*)((u8*)dict + dict->ofsEntry);
    return (const NNSG3dResName*)((u8*)hdr + hdr->ofsName + idx * sizeof(NNSG3dResName));
}

static inline const NNSG3dResName* Unk_matName(const NNSG3dResMdl* mdl, u32 idx) {
    const NNSG3dResMat* mat = (const NNSG3dResMat*)((u8*)mdl + mdl->ofsMat);
    NNSG3dResDictEntryHeader* hdr = (NNSG3dResDictEntryHeader*)((u8*)&mat->dict + mat->dict.ofsEntry);
    return (const NNSG3dResName*)((u8*)hdr + hdr->ofsName + idx * sizeof(NNSG3dResName));
}

// What Visual3d::shader points to when the model has lights or a "matt" material: a view of overlay 2's VisualShader
// (src/unk_ov002_02120bf4.cpp; the DTCM pointer drawingShader is the one being drawn).
// EVIDENCE: see src/unk_ov002_02120bf4.cpp (VisualShader); this is its partial view. Was Unk_020738a0_Src.
struct VisualShader {
    u8 unk_00[0x1c];
    NameId<GraphicsNames> paintModelName;  // See src/unk_ov002_02120bf4.cpp (VisualShader). Was unk_1C.
    u8 paletteVariant;  // See src/unk_ov002_02120bf4.cpp. Was unk_20.
    u32 paletteVram;  // See src/unk_ov002_02120bf4.cpp. Was unk_24.
};

extern "C" int materialCallback(NNSG3dRS_* rs);

// ---- the lights' objects (vtable 0x020e02e8: only a virtual destructor) ----
// EVIDENCE: the object loadModelSlot makes per material by its name ("blight", "rlight", "hlight", "StartRed",
//   "StartAmber", "StartGreen": LampMaterial; "matt": PaletteMaterial); materialCallback calls applyMaterial for
//   the material and has shapeCallback call drawShape for its shapes. Was Unk_020e02e8.
// NOTE: the pool "elVisualShader" sits in LampMaterial's file (src/unk_02088b78.cpp) but nothing takes blocks from it.
struct MaterialHandler {
    virtual ~MaterialHandler() {}
    // EVIDENCE: called with the render state when the material is set (materialCallback). Was vf2.
    virtual void applyMaterial(NNSG3dRS_* rs) = 0;
    // EVIDENCE: called for each of the material's shapes with the shape's data (shapeCallback); sends its display
    //   list (NNS_G3dGeSendDL). Was vf3.
    virtual void drawShape(u32 idx, const void* shp, NNSG3dRS_* rs) = 0;
};
// EVIDENCE: made for the lamp materials ("blight"/"rlight"/"hlight", "StartRed"/"StartAmber"/"StartGreen") with a
//   kind 0..2 and a colour; applyMaterial sets the colour and an alpha from the lamp byte of the kind, drawShape draws
//   only while that byte is set (src/unk_02088b78.cpp). Was Unk_02088ba8.
struct LampMaterial : MaterialHandler {
    u8 unk_04[8];
    LampMaterial(int kind, u16 color);
    virtual void applyMaterial(NNSG3dRS_* rs);
    virtual void drawShape(u32 idx, const void* shp, NNSG3dRS_* rs);
};
// EVIDENCE: made for the "matt" material with a VRAM palette address; applyMaterial sets the material's texture
//   palette (prmTexPltt) to it (src/unk_0208a1b4.cpp). Was Unk_0208a1fc.
struct PaletteMaterial : MaterialHandler {
    u32 paletteVram;  // See src/unk_0208a1b4.cpp. Was unk_04.
    PaletteMaterial(u32 paletteVram_);
    virtual void applyMaterial(NNSG3dRS_* rs);
    virtual void drawShape(u32 idx, const void* shp, NNSG3dRS_* rs);
};

// What the DTCM global 0x027e0894 points to while a context draws.
// EVIDENCE: the animation set's object nodeCallback asks for each node (name, index, the joint's rotation matrix to
//   change); TRUE ends the callback for the model. Was Unk_027e0894.
// NOTE: vf0's meaning beyond that is not shown; no class in src derives from it.
struct JointHandler {
    virtual BOOL vf0(const NNSG3dResName* name, int node, MtxFx33* rot) = 0;
};


// An animation set (animSet): its animations by key.
// EVIDENCE: one animation of a Visual3d's animation set: the AnimTable name addAnimations makes its NNSG3dAnmObj
//   from, and the frame, blend ratio, node mask and loop flag drawVisual3dContext applies each frame. Was
//   Unk_020738a0_Anm.
struct Visual3dAnim {
    u32 unk_00;  // NOTE: nothing in this file reads or writes it.
    NameId<AnimNames> name;  // EVIDENCE: the AnimTable entry (addAnimations' get). Was unk_04.
    fx32 ratio;  // EVIDENCE: the NNSG3dAnmObj's ratio (0 unless enabled). Was unk_08.
    fx32 frame;  // EVIDENCE: the NNSG3dAnmObj's frame (modulo its length). Was unk_0C.
    fx32 numFrames;  // EVIDENCE: written back: the animation's numFrame << 12. Was unk_10.
    u32 nodeMask;  // EVIDENCE: bit j set: NNS_G3dAnmObjDisableID(j), else EnableID. Was unk_14.
    u8 enabled;  // EVIDENCE: ratio 0 when clear. Was unk_18.
    u8 loop;  // EVIDENCE: sets / clears bit 0 of the animation resource's flag (its loop bit). Was unk_19.
};
// EVIDENCE: what a Visual3d's animSet holds (visual3dGetAnimSet): its animations, which drawVisual3dContext binds to the
//   context (addAnimations) and steps. Was Unk_020738a0_AnmSet.
struct Visual3dAnimSet : virtual RefCounted {
    JointHandler* jointHandler;  // EVIDENCE: the context's activeJointHandler; nodeCallback is set while it is not 0. Was unk_04.
    std::vector<Visual3dAnim*> anims;  // EVIDENCE: the animations addAnimations makes objects for. Was unk_08.
    u8 changed;  // EVIDENCE: drawVisual3dContext removes the context's animations when set; addAnimations clears it. Was unk_14.
};

// REVISIT: the animation list's at() (0x0207421c) is this class's at, not vector::at: the ROM has it among the copies
// made late (after Entry's move_construct_to_end, like the tables' getInstance), where vector<T*>::at's copy comes
// first of all. The inline ref() with the cast to the vector's reference keeps the callers' load of the element
// after the next call, as vector<T*>::at's own cast does. What the original wrote here is not known (a container
// class template of its own with a static at?).
template <class V>
struct Unk_AtT {
    static u32& at(V& v, u32 i);
    static typename V::reference ref(V& v, u32 i) { return typename V::reference(at(v, i)); }
};
template <class V>
u32& Unk_AtT<V>::at(V& v, u32 i) {
    if (i >= v.size())
        std::__msl_error("vector::at index out of range");
    return (u32&)v[i];
}

// EVIDENCE: the pool of Visual3dContext, named "dsVisual3dContext". Was data_020fbf64.
ObjectPool visual3dContextPool(0x145, "dsVisual3dContext");

typedef ResourceHandle<ModelTable> Unk_020738a0_MdlH;
typedef ResourceHandle<PvsTable> Unk_020738a0_PvsH;
typedef ResourceHandle<AnimTable> Unk_020738a0_AnmH;

// A vector with a copy constructor of its own (its copy is 0x02056f54, Thumb, in an earlier object).
// NOTE: ModelSlot's copy (0x02073238, allocator<ModelSlot>::construct) calls 0x02056f54 for center; a plain VecFx32
// is copied inline. 0x02056f54 is FxVec3's copy constructor (FxVec3::FxVec3(const FxVec3&), symbols.txt), from
// the math unit src/unk_020567e0.cpp, so this is that class.
// REVISIT: only the part of FxVec3 this file uses, defined again here; the class has no header of its own yet.
struct FxVec3 : VecFx32 {
    FxVec3() {}
    FxVec3(const FxVec3& other) {
        x = other.x;
        y = other.y;
        z = other.z;
    }
};

// One model of the context (0x80 bytes).
// EVIDENCE: one model of a Visual3dContext (its own, or each model its PvsData lists): name, render object, the
//   model's handle and its .nsbta/.nsbma animation objects; loadModelSlot / unloadModelSlot fill and empty it.
//   Was Unk_020738a0_Entry.
struct ModelSlot {
    NameId<GraphicsNames> name;  // EVIDENCE: the ModelTable name (addModelSlot). Was unk_00.
    NNSG3dRenderObj renderObj;  // EVIDENCE: NNS_G3dRenderObjInit'ed with the model (loadModelSlot). Was unk_04.
    NNSG3dResMdl* resMdl;  // EVIDENCE: the model's NNSG3dResMdl (Model::model). Was unk_58.
    Unk_020738a0_MdlH model;  // EVIDENCE: the ModelTable handle. Was unk_5C.
    std::vector<NNSG3dAnmObj*> animObjs;  // EVIDENCE: the model's own .nsbta/.nsbma animation objects, stepped a frame each draw. Was unk_60.
    u8 loaded;  // EVIDENCE: set by loadModelSlot, cleared by unloadModelSlot; only loaded slots are drawn. Was unk_6C.
    u8 failed;  // EVIDENCE: the model could not be loaded; drawVisual3dContext does not try again. Was unk_6D.
    FxVec3 center;  // EVIDENCE: Model::boundingX..Z (loadModelSlot); drawRenderObj and drawShadowVolume take it with radius (a bounding sphere). Was unk_70.
    fx32 radius;  // EVIDENCE: Model::boundingRadius (loadModelSlot; 0 when unloaded). Was unk_7C.

    ModelSlot(NameId<GraphicsNames> id) : name(id), resMdl(0), loaded(0), failed(0), radius(0) {}
};

// EVIDENCE: the class's pool is named "dsVisual3dContext" (visual3dContextPool, below); the prefix dropped as for
//   Visual2dSprite. Was dsVisual3dContext.
struct Visual3dContext : VisualContext {
    Unk_020738a0_PvsH pvsHandle;  // EVIDENCE: the PvsTable handle of the id when it has a .pvs (the constructor). Was unk_04.
    NameId<GraphicsNames> modelId;  // EVIDENCE: the id it was made for; the frame code remakes it when the Visual3d's differs. Was unk_08.
    Visual3d* visual;  // EVIDENCE: the Visual3d it draws (the constructor's p). Was unk_0C.
    Visual3dAnimSet* animSet;  // EVIDENCE: the Visual3d's animation set the animation objects were made for. Was unk_10.
    JointHandler* activeJointHandler;  // EVIDENCE: animSet's jointHandler when nodeCallback was set (addAnimations). Was unk_14.
    std::vector<NNSG3dAnmObj*> animObjs;  // EVIDENCE: one NNSG3dAnmObj per animation of animSet (0 when not loaded). Was unk_18.
    std::vector<s32> animNodeMasks;  // EVIDENCE: the node mask each animation object was last set to. Was unk_24.
    std::vector<Unk_020738a0_AnmH> animHandles;  // EVIDENCE: the AnimTable handles of those animations. Was unk_30.
    std::vector<ModelSlot> slots;  // EVIDENCE: its models: the id's, or each model the PvsData lists. Was unk_3C.
    Unk_020738a0_MdlH textureBatch;  // EVIDENCE: the PvsData's TextureBatch model (ModelTable handle). Was unk_48.
    Unk_020738a0_MdlH paintModelHandle;  // EVIDENCE: the "matt" material's palette model given by the Visual3d's shader (+0x1c). Was unk_4C.
    Model* paintModel;  // EVIDENCE: the model whose palette variants the "matt" material uses (that one, else the slot's). Was unk_50.
    s32 lastFrame;  // EVIDENCE: the frame drawVisual3dContext last stepped the animations for. Was unk_54.
    u32 paletteVram;  // EVIDENCE: the palette VRAM the texture manager gave for the "matt" palette (allocPaletteVram); given back in the destructor. Was unk_58.
    u16* paletteBuffer;  // EVIDENCE: paletteSize colours, filled by Model::fillPaletteVariant with the variant. Was unk_5C.
    u16 paletteSize;  // EVIDENCE: the paint model's palette size in colours (getCustomPaletteSize / 2). Was unk_60.
    u16 paletteVariant;  // EVIDENCE: the variant (Visual3d shader's +0x20) last loaded into paletteVram. Was unk_62.
    u32 nodeCount;  // EVIDENCE: the model's numNode: the node IDs the animation masks walk. Was unk_64.
    std::vector<MaterialHandler*> materialHandlers;  // EVIDENCE: one per material (0: none), materialCallback's. Was unk_68.
    u8 hasMaterialHandlers;  // EVIDENCE: set when loadModelSlot set materialCallback. Was unk_74.
    u8 unk_75;  // NOTE: only the constructor writes it (0); the draw code tests it with hasMaterialHandlers.
    u8 usesPvs;  // EVIDENCE: made from a PvsData: each frame its visible models are loaded and drawn, the others unloaded. Was unk_76.

    Visual3dContext(NameId<GraphicsNames> id, Visual3d* visual_);
    virtual ~Visual3dContext();
    // EVIDENCE: makes the NNSG3dAnmObj of each of animSet's animations not made yet (AnimTable get,
    //   NNS_G3dRenderObjAddAnmObj) and sets or resets nodeCallback for its joint handler. Was func_02071e04.
    void addAnimations();
    // EVIDENCE: NNS_G3dRenderObjRemoveAnmObj and frees each animation object, empties the animation vectors.
    //   Was func_0207223c.
    void removeAnimations();
    // EVIDENCE: frees the slot's animation objects, unbinds its model's textures (modelReleaseTextures), drops the handle
    //   and the material handlers. Was func_02072384.
    void unloadModelSlot(u32 slotIndex);
    // EVIDENCE: gets the slot's model, binds its textures (modelAcquireTextures), NNS_G3dRenderObjInit, adds its .nsbta /
    //   .nsbma animations and makes the material handlers by material name. Was func_0207261c.
    void loadModelSlot(u32 slotIndex);
    // EVIDENCE: pushes a ModelSlot for the name. Was func_02072fdc.
    void addModelSlot(const NameId<GraphicsNames>& id);

    static void operator delete(void* p, size_t size) { poolFree(&visual3dContextPool, p, size, size); }
};

struct NNSG3dResShp {
    NNSG3dResDict dict;
};
struct NNSG3dResShpData {
    u16 itemTag;
    u16 size;
    u32 flag;
    u32 ofsDL;
    u32 sizeDL;
};
struct NNSG3dResDictMatData {
    u32 offset;
};
struct NNSG3dResDictShpData {
    u32 offset;
};

static inline void* NNS_G3dGetResDataByIdx(const NNSG3dResDict* dict, u32 idx) {
    NNSG3dResDictEntryHeader* hdr = (NNSG3dResDictEntryHeader*)((u8*)dict + dict->ofsEntry);
    return (void*)(&hdr->data[0] + hdr->sizeUnit * idx);
}
static inline NNSG3dResMat* NNS_G3dGetMat(const NNSG3dResMdl* mdl) {
    return (NNSG3dResMat*)((u8*)mdl + mdl->ofsMat);
}
static inline NNSG3dResShp* NNS_G3dGetShp(const NNSG3dResMdl* mdl) {
    return (NNSG3dResShp*)((u8*)mdl + mdl->ofsShp);
}
static inline NNSG3dResMatData* NNS_G3dGetMatDataByIdx(const NNSG3dResMat* mat, u32 idx) {
    NNSG3dResDictMatData* data = (NNSG3dResDictMatData*)NNS_G3dGetResDataByIdx(&mat->dict, idx);
    return (NNSG3dResMatData*)((u8*)mat + data->offset);
}
static inline NNSG3dResShpData* NNS_G3dGetShpDataByIdx(const NNSG3dResShp* shp, u32 idx) {
    NNSG3dResDictShpData* data = (NNSG3dResDictShpData*)NNS_G3dGetResDataByIdx(&shp->dict, idx);
    return (NNSG3dResShpData*)((u8*)shp + data->offset);
}
static inline void NNS_G3dGeBufferData_N(const u32* args, u32 num) {
    NNS_G3dGeBufferOP_N(*args, args + 1, num - 1);
}
static inline void NNS_G3dGeScale(fx32 x, fx32 y, fx32 z) {
    VecFx32 vec;
    vec.x = x;
    vec.y = y;
    vec.z = z;
    NNS_G3dGeBufferOP_N(0x1b, (u32*)&vec, 3);
}

#include <nitro/dtcm_begin.h>
// EVIDENCE: set by materialCallback to the material's handler; shapeCallback calls its drawShape. Was data_027e0898.
MaterialHandler* currentMaterialHandler;
// EVIDENCE: set by drawVisual3dContext to the context's activeJointHandler; nodeCallback calls it. Was data_027e0894.
JointHandler* jointHandler;
// EVIDENCE: the context drawVisual3dContext is drawing; materialCallback reads its materialHandlers. Was data_027e0890.
Visual3dContext* drawingContext;
#include <nitro/dtcm_end.h>

int drawShadowVolume(Visual3dContext* context, Visual3d* visual, u32 camera, VecFx32* center, fx32 radius, BOOL noCull);

static inline void Unk_geScale(fx32 x, fx32 y, fx32 z) {
    u32 a[3];
    a[0] = x;
    a[1] = y;
    a[2] = z;
    NNS_G3dGeBufferOP_N(0x1b, a, 3);
}

#include <nitro/code32.h>

// An animation object made in a buffer of its size and added to a model's render object.
static inline NNSG3dAnmObj* Unk_newAnmObj(void* anm, NNSG3dResMdl* mdl, NNSG3dRenderObj* ro) {
    NNSG3dAnmObj* anmObj = (NNSG3dAnmObj*)operator new[](NNS_G3dAnmObjCalcSizeRequired(anm, mdl));
    if (anmObj == 0) {
        return 0;
    }
    NNS_G3dAnmObjInit(anmObj, anm, mdl, 0);
    NNS_G3dRenderObjAddAnmObj(ro, anmObj);
    return anmObj;
}

extern "C" int shapeCallback(NNSG3dRS_* rs);
Visual3dContext::Visual3dContext(NameId<GraphicsNames> id, Visual3d* visual_)
    : modelId(id), visual(visual_), animSet(0), activeJointHandler(0), paintModel(0), lastFrame(-1), paletteVram(0), paletteBuffer(0), paletteSize(0),
      paletteVariant(0xffff), nodeCount(0), hasMaterialHandlers(0), unk_75(0), usesPvs(0) {
    Unk_020738a0_PvsH handle = ResourceTable<PvsTable>::Single::getInstance()->get(id, 0);
    if (handle.isLoaded()) {
        pvsHandle = handle;
        usesPvs = 1;
        PvsData* pvs = (PvsData*)pvsHandle.p.ptr;
        if (pvs->hasTextureBatch) {
            NameId<GraphicsNames> k(pvs->textureBatch.c_str());
            textureBatch = ResourceTable<ModelTable>::Single::getInstance()->get(k, 0);
        }
        // REVISIT: the vector through a reference only so that the loop walks it by a byte offset, as the ROM does.
        std::vector<NameId<GraphicsNames> >& modelNames = pvs->modelNames;
        u32 n = modelNames.size();
        for (u32 i = 0; i < n; i++) {
            addModelSlot(modelNames[i]);
        }
    } else {
        slots.reserve(1);
        addModelSlot(id);
        loadModelSlot(0);
    }
}

Visual3dContext::~Visual3dContext() {
    u32 n = slots.size();
    for (u32 i = 0; i < n; i++) {
        unloadModelSlot(i);
    }
    if (paletteVram != 0) {
        getTextureManager()->freePaletteVram(paletteVram);
    }
    delete[] paletteBuffer;
    removeAnimations();
}

void Visual3dContext::addModelSlot(const NameId<GraphicsNames>& id) {
    slots.push_back(ModelSlot(id));
}

void Visual3dContext::loadModelSlot(u32 slotIndex) {
    ModelSlot& slot = slots[slotIndex];
    Unk_020738a0_MdlH handle = ResourceTable<ModelTable>::Single::getInstance()->get(slot.name, 1);
    Model* model = (Model*)handle.p.ptr;
    if (model != 0 && handle.p.ptr != 0 && handle.p.ptr->loaded != 0) {
        NNSG3dRenderObj* ro = &slot.renderObj;
        slot.model = handle;
        modelAcquireTextures(model);
        slot.resMdl = model->model;
        slot.loaded = 1;
        slot.radius = model->boundingRadius;
        fx32 y = model->boundingY;
        fx32 z = model->boundingZ;
        slot.center.x = model->boundingX;
        slot.center.y = y;
        slot.center.z = z;
        NNS_G3dRenderObjInit(ro, model->model);
        u32 n = 0;
        u32 matAnimCount;
        u32 k;
        if (model->hasTexAnim) {
            n = model->getAnimationCount((const NNSG3dResFileHeader*)model->texAnimData);
        }
        if (model->hasTexAnim) {
            for (u32 j = 0; j < n; j++) {
                void* anm = NNS_G3dGetAnmByIdx(model->texAnimData, j);
                NNSG3dResMdl* mdl = model->model;
                NNSG3dAnmObj* anmObj = Unk_newAnmObj(anm, mdl, ro);
                if (anmObj != 0) {
                    slot.animObjs.push_back(anmObj);
                }
            }
        }
        matAnimCount = 0;
        if (model->hasMatAnim) {
            matAnimCount = model->getAnimationCount((const NNSG3dResFileHeader*)model->matAnimData);
        }
        if (model->hasMatAnim) {
            for (u32 j = 0; j < matAnimCount; j++) {
                void* anm = NNS_G3dGetAnmByIdx(model->matAnimData, j);
                NNSG3dResMdl* mdl = model->model;
                NNSG3dAnmObj* anmObj = Unk_newAnmObj(anm, mdl, ro);
                if (anmObj != 0) {
                    slot.animObjs.push_back(anmObj);
                }
            }
        }
        VisualShader* src = (VisualShader*)visual->shader.ptr;
        if (src != 0) {
            NNS_G3dRenderObjSetCallBack(ro, (NNSG3dSbcCallBackFunc)materialCallback, 0, 4, 2);
            materialHandlers.resize(slot.resMdl->info.numMat);
            for (k = 0; k < slot.resMdl->info.numMat; k++) {
                const char* name = (const char*)Unk_matName(slot.resMdl, k);
                if (stricmp(name, "blight") == 0) {
                    materialHandlers[k] = new LampMaterial(0, 0x1f);
                } else if (stricmp(name, "rlight") == 0) {
                    materialHandlers[k] = new LampMaterial(1, 0x7fff);
                } else if (stricmp(name, "hlight") == 0) {
                    materialHandlers[k] = new LampMaterial(2, 0x7fff);
                } else if (stricmp(name, "StartRed") == 0) {
                    materialHandlers[k] = new LampMaterial(0, 0x1f);
                } else if (stricmp(name, "StartAmber") == 0) {
                    materialHandlers[k] = new LampMaterial(1, 0x3ef);
                } else if (stricmp(name, "StartGreen") == 0) {
                    materialHandlers[k] = new LampMaterial(2, 0x3e0);
                } else if (stricmp(name, "matt") == 0) {
                    paintModel = model;
                    VisualShader* shader = (VisualShader*)visual->shader.ptr;
                    if (shader->paintModelName.id >= 0) {
                        paintModelHandle = ResourceTable<ModelTable>::Single::getInstance()->get(shader->paintModelName, 0);
                        if (paintModelHandle.p.ptr != 0 && paintModelHandle.p.ptr != 0 && paintModelHandle.p.ptr->loaded != 0) {
                            paintModel = (Model*)paintModelHandle.p.ptr;
                        }
                    }
                    if (((VisualShader*)visual->shader.ptr)->paletteVram == 0) {
                        paletteSize = paintModel->getCustomPaletteSize() >> 1;
                        if (paletteSize != 0) {
                            paletteBuffer = new u16[paletteSize];
                            paletteVram = getTextureManager()->allocPaletteVram(paletteSize * 2);
                            ((VisualShader*)visual->shader.ptr)->paletteVram = paletteVram;
                            materialHandlers[k] = new PaletteMaterial(paletteVram);
                        }
                    } else {
                        materialHandlers[k] = new PaletteMaterial(((VisualShader*)visual->shader.ptr)->paletteVram);
                    }
                } else {
                    materialHandlers[k] = 0;
                }
            }
            hasMaterialHandlers = 1;
        }
        nodeCount = model->model->info.numNode;
    } else if (handle.p.ptr == 0 || !handle.p.ptr->isLoading()) {
        slot.failed = 1;
    }
}

void Visual3dContext::unloadModelSlot(u32 slotIndex) {
    ModelSlot& slot = slots[slotIndex];
    u32 n = slot.animObjs.size();
    for (u32 j = 0; j < n; j++) {
        delete[] (u8*)slot.animObjs[j];
    }
    slot.animObjs.clear();
    if (slot.model.p.ptr != 0 && slot.model.p.ptr != 0 && slot.model.p.ptr->loaded != 0) {
        modelReleaseTextures((Model*)slot.model.p.ptr);
    }
    slot.model.reset();
    slot.resMdl = 0;
    slot.loaded = 0;
    slot.radius = 0;
    nodeCount = 0;
    paintModel = 0;
    paintModelHandle.reset();
    for (int j = 0; j < materialHandlers.size(); j++) {
        delete materialHandlers[j];
    }
    materialHandlers.clear();
}

// EVIDENCE: the NNSG3dSbcCallBackFunc addAnimations sets (timing 6): passes each node's name, index and joint
//   rotation to jointHandler. Was func_0207230c.
static int nodeCallback(NNSG3dRS* rs) {
    int id = (rs->flag & 0x10) ? rs->currentNodeDesc : -1;
    NNSG3dResMdl* mdl = rs->pRenderObj->resMdl;
    if (jointHandler->vf0(Unk_nodeName(mdl, id), id, &rs->pJntAnmResult->rot)) {
        rs->cbVecFunc[6] = 0;
        rs->cbVecTiming[6] = 0;
    }
    return 0;
}

void Visual3dContext::removeAnimations() {
    NNSG3dRenderObj* ro = &slots[0].renderObj;
    u32 n = animObjs.size();
    for (u32 i = 0; i < n; i++) {
        if (animObjs[i] != 0) {
            NNS_G3dRenderObjRemoveAnmObj(ro, animObjs[i]);
            delete[] (u8*)animObjs[i];
        }
    }
    animHandles.clear();
    animObjs.clear();
    animNodeMasks.clear();
    animSet = 0;
}

// ======== ITCM (0x01ffa7c0 .. 0x01ffb7c0) ========

extern "C" {
RefPtr<Visual3dAnimSet> visual3dGetAnimSet(Visual3d* self);
// EVIDENCE: the game's NNS_G3dDraw (src/vendor/nns_g3d/src/sbc_tm.c, its a): unless noCull, culls a sphere (center, radius)
//   against the camera (returns 1 without drawing), then sets NNS_G3dGlb's base matrix and scale from the visual and
//   runs ro's SBC. Was func_01ffd518.
int drawRenderObj(NNSG3dRenderObj* ro, u32 camera, Visual3d* v, VecFx32* center, fx32 radius, BOOL noCull);
void mtxLookAt(MtxFx43* dst, const VecFx32* pos, const VecFx32* target, const VecFx32* up);
void NNS_G3dAnmObjEnableID(NNSG3dAnmObj* pAnmObj, int id);
void NNS_G3dAnmObjDisableID(NNSG3dAnmObj* pAnmObj, int id);
void NNS_G3dGlbFlushP_TM(void);
void NNS_G3dGeSendDL(const void* pDL, u32 size);
extern MtxFx43 cameraInModelSpace;
extern MtxFx43 data_027e0b74;
extern VisualShader* drawingShader;
}
extern "C" GraphicsManager* graphicsManagerObject;

// An animation resource's header (frames at +4, the loop flag in +8's bit 0).
// EVIDENCE: an animation resource's header (numFrame, the loop flag). Was Unk_020738a0_AnmRes.
struct AnimResHeader {
    u32 unk_00;
    u16 numFrame;
    u16 unk_06;
    u32 flag;
};


#include <nitro/itcm_begin.h>
// EVIDENCE: the first 16 materials' diffAmb, kept while drawVisual3dContext draws with the Visual3d's colours. Was data_01ffff58.
static u32 savedDiffAmb[16];
// EVIDENCE: the same for polyAttr (the Visual3d's alpha). Was data_01ffff98.
static u32 savedPolyAttr[16];

// A model's first material and first shape, drawn with the model's position scale (NNS_G3dDraw1Mat1Shp, cut down).
static inline void Unk_draw1Mat1Shp(const NNSG3dResMdl* mdl) {
    if (mdl->info.posScale != FX32_ONE) {
        NNS_G3dGeScale(mdl->info.posScale, mdl->info.posScale, mdl->info.posScale);
    }
    const NNSG3dResMatData* mat = NNS_G3dGetMatDataByIdx(NNS_G3dGetMat(mdl), 0);
    u32 cmd[4];
    cmd[0] = 0x293130;
    cmd[1] = mat->diffAmb;
    cmd[2] = mat->specEmi;
    cmd[3] = mat->polyAttr;
    NNS_G3dGeBufferData_N(cmd, 4);
    const NNSG3dResShpData* shp = NNS_G3dGetShpDataByIdx(NNS_G3dGetShp(mdl), 0);
    NNS_G3dGeSendDL((u8*)shp + shp->ofsDL, shp->sizeDL);
    if (mdl->info.invPosScale != FX32_ONE) {
        NNS_G3dGeScale(mdl->info.invPosScale, mdl->info.invPosScale, mdl->info.invPosScale);
    }
}

// The material callback (0x0207261c sets it): the material's light object, if it has one.
// EVIDENCE: set by loadModelSlot (NNS_G3dRenderObjSetCallBack, timing 4): applyMaterial of the material's handler,
//   shapeCallback for its shapes. Was func_01ffb49c.
extern "C" int materialCallback(NNSG3dRS* rs) {
    int id = (rs->flag & 8) ? rs->currentMat : -1;
    MaterialHandler* materialHandler = drawingContext->materialHandlers[id];
    if (materialHandler != 0) {
        currentMaterialHandler = materialHandler;
        materialHandler->applyMaterial(rs);
        rs->cbVecFunc[5] = (NNSG3dSbcCallBackFunc)shapeCallback;
        rs->cbVecTiming[5] = 1;
        return 1;
    } else {
        currentMaterialHandler = 0;
        rs->cbVecFunc[5] = 0;
        rs->cbVecTiming[5] = 0;
        return 0;
    }
}

// The shape callback the material callback sets: the light object draws the shape.
// drawShape takes rs as a third argument: the ROM keeps rs in r3 up to the call.
// EVIDENCE: set by materialCallback for the shapes (cbVecFunc[5]): currentMaterialHandler's drawShape. Was func_01ffb448.
extern "C" int shapeCallback(NNSG3dRS* rs) {
    currentMaterialHandler->drawShape(rs->c[1], NNS_G3dGetShpDataByIdx(rs->pResShp, rs->c[1]), (NNSG3dRS_*)rs);
    return 1;
}

#include <nitro/itcm_end.h>
// Stand-in (nothing calls it; the link drops it). The object's two 4-byte .data temporaries are sorted by size only,
// so their order comes from the order they are created: addLoaded<AnimTable>'s 0 (0x020e02d4) has to exist
// before addAnimations's -1 (0x020e02d0). Created by addUser<AnimTable> at the end of the file, it comes
// second and the two swap.
// REVISIT: stand-in. Find what in the original used the animation table's addLoaded before addAnimations (a
// function the link removed?).
void func_tmp_standin(const ResourceTable<AnimTable>::Key& name) {
    ResourceTable<AnimTable>::Single::getInstance()->addLoaded(name);
}

void Visual3dContext::addAnimations() {
    if (slots.size() == 0) {
        return;
    }
    Model* model = (Model*)slots[0].model.p.ptr;
    if (model == 0) {
        return;
    }
    if (model != 0 && model->isLoading()) {
        return;
    }
    u32 n = animSet->anims.size();
    for (u32 i = animObjs.size(); i < n;) {
        Visual3dAnim* anim = Unk_AtT<std::vector<Visual3dAnim*> >::ref(animSet->anims, i);
        Unk_020738a0_AnmH handle = ResourceTable<AnimTable>::Single::getInstance()->get(anim->name, 0);
        if (!(handle.p.ptr != 0 && model != 0 && handle.isLoaded())) {
            animObjs.push_back(0);
            i++;
            continue;
        }
        NNSG3dRenderObj* ro = &slots[0].renderObj;
        void* anm = ((void**)handle.p.ptr)[5];
        NNSG3dResMdl* mdl = model->model;
        NNSG3dAnmObj* anmObj = Unk_newAnmObj(anm, mdl, ro);
        animHandles.push_back(handle);
        animObjs.push_back(anmObj);
        animNodeMasks.push_back(-1);
        i++;
    }
    NNSG3dRenderObj* ro = &slots[0].renderObj;
    if (activeJointHandler != 0 && animSet->jointHandler == 0) {
        NNS_G3dRenderObjResetCallBack(ro);
    }
    if (animSet->jointHandler != 0) {
        NNS_G3dRenderObjSetCallBack(ro, (NNSG3dSbcCallBackFunc)nodeCallback, 0, 6, 2);
    }
    activeJointHandler = animSet->jointHandler;
    animSet->changed = 0;
}

#include <nitro/itcm_begin.h>
// EVIDENCE: what drawFrame calls for each element of type 1: steps the animations (once per frame), loads,
//   unloads and draws the PvsData's visible models or the one model (drawRenderObj), with the Visual3d's colours
//   and alpha, or drawShadowVolume. Was func_01ffa9b4.
extern "C" int drawVisual3dContext(Visual3dContext* drawingContext_, u32 frame, u32 camera, BOOL noCull) {
    int ret = 0;
    Visual3dAnimSet* set = visual3dGetAnimSet(drawingContext_->visual);
    if (drawingContext_->animSet != set || (set != 0 && set->changed)) {
        drawingContext_->removeAnimations();
    }
    if (set != 0 && drawingContext_->animSet == 0) {
        drawingContext_->animSet = set;
    }
    if (drawingContext_->animSet != 0 && (drawingContext_->animSet->anims.size() != drawingContext_->animObjs.size() || drawingContext_->activeJointHandler != drawingContext_->animSet->jointHandler)) {
        drawingContext_->addAnimations();
    }
    if (drawingContext_->animSet != 0 && drawingContext_->lastFrame != frame) {
        u32 n = drawingContext_->animSet->anims.size();
        for (u32 i = 0; i < n; i++) {
            NNSG3dAnmObj* anmObj;
            if (i < drawingContext_->animObjs.size() && (anmObj = drawingContext_->animObjs[i]) != 0) {
                u32 j;
                Visual3dAnim* an = Unk_AtT<std::vector<Visual3dAnim*> >::ref(drawingContext_->animSet->anims, i);
                fx32 ratio = an->ratio;
                if (!an->enabled) {
                    ratio = 0;
                }
                if (an->loop) {
                    ((AnimResHeader*)anmObj->resAnm)->flag |= 1;
                } else {
                    ((AnimResHeader*)anmObj->resAnm)->flag &= ~1;
                }
                fx32 end = ((AnimResHeader*)anmObj->resAnm)->numFrame << 12;
                anmObj->frame = an->frame;
                if (anmObj->frame >= end) {
                    anmObj->frame %= end;
                }
                anmObj->ratio = ratio;
                s32& mask = drawingContext_->animNodeMasks[i];
                if (mask != an->nodeMask) {
                    mask = an->nodeMask;
                    for (j = 0; j < drawingContext_->nodeCount; j++) {
                        if ((1 << j) & drawingContext_->animNodeMasks[i]) {
                            NNS_G3dAnmObjDisableID(anmObj, j);
                        } else {
                            NNS_G3dAnmObjEnableID(anmObj, j);
                        }
                    }
                }
                an->numFrames = end;
            }
        }
        jointHandler = drawingContext_->activeJointHandler;
    }
    if (drawingContext_->lastFrame != frame) {
        u32 n = drawingContext_->slots.size();
        BOOL useAnimFrame = drawingContext_->visual->useAnimFrame;
        for (u32 i = 0; i < n; i++) {
            ModelSlot& slot = drawingContext_->slots[i];
            if (slot.loaded) {
                u32 animCount = slot.animObjs.size();
                for (u32 j = 0; j < animCount; j++) {
                    NNSG3dAnmObj* anmObj = slot.animObjs[j];
                    if (useAnimFrame) {
                        anmObj->frame = drawingContext_->visual->animFrame;
                    } else {
                        anmObj->frame += FX32_ONE;
                    }
                    if (anmObj->frame >= (fx32)(((AnimResHeader*)anmObj->resAnm)->numFrame << 12)) {
                        anmObj->frame %= ((AnimResHeader*)anmObj->resAnm)->numFrame << 12;
                    }
                }
            }
        }
    }
    if (drawingContext_->hasMaterialHandlers || drawingContext_->unk_75) {
        MtxFx43 inverse;
        MI_CpuCopyFast(&drawingContext_->visual->matrix, &inverse, sizeof(MtxFx43));
        MTX_Inverse43(&inverse, &inverse);
        MI_CpuCopyFast(&((Camera*)graphicsManagerObject->currentCamera)->matrix, &cameraInModelSpace, sizeof(MtxFx43));
        MTX_Concat43(&cameraInModelSpace, &inverse, &cameraInModelSpace);
        if (drawingContext_->unk_75) {
            VecFx32 target;
            VecFx32 eye;
            VecFx32 up;
            target.x = -0x93d;
            target.y = -0x93d;
            target.z = -0x93d;
            up.x = 0;
            up.y = FX32_ONE;
            up.z = 0;
            eye.x = 0;
            eye.y = 0;
            eye.z = 0;
            mtxLookAt(&data_027e0b74, &eye, &target, &up);
            MTX_Concat43(&data_027e0b74, &inverse, &data_027e0b74);
        }
    }
    VisualShader* src = (VisualShader*)drawingContext_->visual->shader.ptr;
    drawingShader = src;
    if (src != 0 && drawingContext_->paletteVariant != src->paletteVariant && drawingContext_->paletteVram != 0 && drawingContext_->slots[0].loaded) {
        Model* mm = drawingContext_->paintModel;
        if (mm == 0) {
            mm = (Model*)drawingContext_->slots[0].model.p.ptr;
        }
        if (mm != 0) {
            BOOL modelLoaded = FALSE;
            if (drawingContext_->slots[0].model.p.ptr != 0 && drawingContext_->slots[0].model.p.ptr->loaded) {
                modelLoaded = TRUE;
            }
            if (modelLoaded && mm->fillPaletteVariant(src->paletteVariant, drawingContext_->paletteVram, drawingContext_->paletteBuffer, drawingContext_->paletteSize)) {
                drawingContext_->paletteVariant = drawingShader->paletteVariant;
            }
        }
    }
    drawingContext = drawingContext_;
    if (drawingContext_->usesPvs) {
        PvsData* pvs = (PvsData*)drawingContext_->pvsHandle.p.ptr;
        u32 n = drawingContext_->slots.size();
        pvs->updateVisibility();
        std::vector<bool>& bits = pvs->visible;
        for (u32 i = 0; i < n; i++) {
            ModelSlot& slot = drawingContext_->slots[i];
            if (!bits[i] && slot.loaded) {
                drawingContext_->unloadModelSlot(i);
            }
        }
        for (u32 i = 0; i < n; i++) {
            ModelSlot& slot = drawingContext_->slots[i];
            if (bits[i] && !slot.loaded && !slot.failed) {
                drawingContext_->loadModelSlot(i);
            }
        }
        for (u32 i = 0; i < n; i++) {
            ModelSlot& slot = drawingContext_->slots[i];
            if (slot.loaded && bits[i]) {
                drawRenderObj(&slot.renderObj, camera, drawingContext_->visual, &slot.center, slot.radius, 0);
            }
        }
    } else {
        if (!drawingContext_->slots[0].loaded && !drawingContext_->slots[0].failed) {
            drawingContext_->loadModelSlot(0);
        }
        ModelSlot& slot = drawingContext_->slots[0];
        if (slot.loaded) {
            Visual3d* visual = drawingContext_->visual;
            if (visual->shadowVolume) {
                ret = drawShadowVolume(drawingContext_, visual, camera, &slot.center, slot.radius, noCull);
            } else {
                BOOL useAlpha = visual->useAlpha;
                BOOL useDiffuse = visual->useDiffuse;
                BOOL useAmbient = visual->useAmbient;
                u32 k;
                if (useAlpha || useDiffuse || useAmbient) {
                    for (k = 0; k < drawingContext_->slots[0].resMdl->info.numMat && k < 16; k++) {
                        NNSG3dResMatData* md = NNS_G3dGetMatDataByIdx(NNS_G3dGetMat(drawingContext_->slots[0].resMdl), k);
                        if (md->itemTag == 0) {
                            if (useDiffuse || useAmbient) {
                                savedDiffAmb[k] = md->diffAmb;
                                if (useAmbient) {
                                    const VecFx32* col = (const VecFx32*)&drawingContext_->visual->ambientR;
                                    md->diffAmb = (md->diffAmb & 0x8000ffff) |
                                                  ((u32)(GXRgb)GX_RGB(col->x / 132, col->y / 132, col->z / 132) << 16);
                                }
                                if (useDiffuse) {
                                    const VecFx32* col = (const VecFx32*)&drawingContext_->visual->diffuseR;
                                    md->diffAmb = (md->diffAmb & 0xffff8000) |
                                                  (GXRgb)GX_RGB(col->x / 132, col->y / 132, col->z / 132);
                                }
                            }
                            if (useAlpha) {
                                savedPolyAttr[k] = md->polyAttr;
                                md->polyAttr = (md->polyAttr & ~0x1f0000) | (drawingContext_->visual->alpha << 16);
                            }
                        }
                    }
                }
                ret = drawRenderObj(&drawingContext_->slots[0].renderObj, camera, drawingContext_->visual, &drawingContext_->slots[0].center, drawingContext_->slots[0].radius, noCull);
                if (useAlpha || useDiffuse || useAmbient) {
                    for (k = 0; k < drawingContext_->slots[0].resMdl->info.numMat && k < 16; k++) {
                        NNSG3dResMatData* md = NNS_G3dGetMatDataByIdx(NNS_G3dGetMat(drawingContext_->slots[0].resMdl), k);
                        if (md->itemTag == 0) {
                            if (useDiffuse || useAmbient) {
                                md->diffAmb = savedDiffAmb[k];
                            }
                            if (useAlpha) {
                                md->polyAttr = savedPolyAttr[k];
                            }
                        }
                    }
                }
            }
        }
    }
    drawingContext_->lastFrame = frame;
    return ret;
}

// The "matt" model: drawn twice, as the shadow volume's back faces and then its front faces.
// EVIDENCE: the model's first material and shape drawn twice as shadow polygons (polygon mode 3): back faces with
//   polygon ID 0 (the mask), then with ID 2 (the shadow), the DS's shadow volume sequence; drawVisual3dContext calls
//   it for a Visual3d with shadowVolume.
//   Was func_01ffa7c0.
int drawShadowVolume(Visual3dContext* context, Visual3d* visual, u32 camera, VecFx32* center, fx32 radius, BOOL noCull) {
    if (context->slots[0].resMdl == 0) {
        return 0;
    }
    MI_Copy48B(&visual->matrix, &NNS_G3dGlb.prmBaseRot);
    const VecFx32* sc = (const VecFx32*)&visual->scaleX;
    NNS_G3dGlb.prmBaseScale = *sc;
    NNS_G3dGlb.flag &= ~0xa4;
    NNS_G3dGlbFlushP_TM();
    NNSG3dResMdl* mdl = context->slots[0].resMdl;
    NNSG3dResMatData* md = NNS_G3dGetMatDataByIdx(NNS_G3dGetMat(mdl), 0);
    md->polyAttr = (md->polyAttr & 0xc0e0ff00) | 0x000e0070;
    Unk_draw1Mat1Shp(mdl);
    md->polyAttr = (md->polyAttr & 0xc0ffff30) | 0x020000c0;
    Unk_draw1Mat1Shp(mdl);
    return 0;
}

#include <nitro/itcm_end.h>