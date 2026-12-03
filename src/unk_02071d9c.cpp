// 0x02071d9c..0x02074d0c (.text), 0x01ffa7c0..0x01ffb7c0 (.itcm), 0x01ffff58..0x01ffffd8 (.itcm.bss), 0x027e0890..
// 0x027e089c (DTCM .bss), 0x020d3b30 (.init), 0x020db610 (.ctor), 0x020e02d0..0x020e03b8 (.data), 0x020fbf58..
// 0x020fbf90 (.bss): one translation unit, ARM (the six NitroSystem accessors at 0x02071d9c.. and a few copies Thumb).
//
// dsVisual3dContext, the 3D context of an elVisual3d (0x78 bytes from the pool data_020fbf64, named
// "dsVisual3dContext"): its model, animations, lights and the ITCM drawing the frame code calls (func_01ffa9b4).
// The functions come in the reverse of their order here; the ITCM block is split around func_02071e04 so that the
// copies each part needs land in the ROM's section (docs/2026-11-30_mwcc_compiler_behaviour.md).
// REVISIT: the file ends in ARM (no codereset.h after code32.h): with it, the vector copies come out Thumb and do
// not match. The Thumb functions (0x02071d9c.., 0x02072608, 0x02072fb4, 0x02073338, 0x02073d20) still come out Thumb.
// REVISIT: unk_02046e5c.h has a view of dsVisual3dContext (what the frame code uses); this file renames it with a
// #define while including the header. The class needs the G3D structs defined here, so it is not in a shared
// header yet.
#include <nitro.h>
#include <string.h>
#include <vector>
#include <new>

#define dsVisual3dContext dsVisual3dContext_View
#include "unk_02046e5c.h"
#undef dsVisual3dContext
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
void func_020548b4(Unk_02054d08* m);
void func_020548cc(Unk_02054d08* m);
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

// What elVisual3d::unk_18 points to when the model has lights or a "matt" material.
struct Unk_020738a0_Src {
    u8 unk_00[0x1c];
    Unk_020069b8_T<Unk_020f35f0> unk_1C;
    u8 unk_20;
    u32 unk_24;
};

extern "C" int func_01ffb49c(NNSG3dRS_* rs);

// ---- the lights' objects (vtable 0x020e02e8: only a virtual destructor) ----
struct Unk_020e02e8 {
    virtual ~Unk_020e02e8() {}
    virtual void vf2(NNSG3dRS_* rs) = 0;
    virtual void vf3(u32 idx, const void* shp, NNSG3dRS_* rs) = 0;
};
struct Unk_02088ba8 : Unk_020e02e8 {
    u8 unk_04[8];
    Unk_02088ba8(int kind, u16 color);
    virtual void vf2(NNSG3dRS_* rs);
    virtual void vf3(u32 idx, const void* shp, NNSG3dRS_* rs);
};
struct Unk_0208a1fc : Unk_020e02e8 {
    u32 unk_04;
    Unk_0208a1fc(u32 v);
    virtual void vf2(NNSG3dRS_* rs);
    virtual void vf3(u32 idx, const void* shp, NNSG3dRS_* rs);
};

// What the DTCM global 0x027e0894 points to while a context draws.
struct Unk_027e0894 {
    virtual BOOL vf0(const NNSG3dResName* name, int node, MtxFx33* rot) = 0;
};


// An animation set (unk_10): its animations by key.
struct Unk_020738a0_Anm {
    u32 unk_00;
    Unk_020069b8_T<Unk_020f3604> unk_04;
    fx32 unk_08;
    fx32 unk_0C;
    fx32 unk_10;
    u32 unk_14;
    u8 unk_18;
    u8 unk_19;
};
struct Unk_020738a0_AnmSet : virtual Unk_020065f0 {
    Unk_027e0894* unk_04;
    std::vector<Unk_020738a0_Anm*> unk_08;
    u8 unk_14;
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

Unk_020fbef4 data_020fbf64(0x145, "dsVisual3dContext");

typedef Unk_0204cc20_T<Unk_020f56d4> Unk_020738a0_MdlH;
typedef Unk_0204cc20_T<Unk_020f56cc> Unk_020738a0_PvsH;
typedef Unk_0204cc20_T<Unk_020f56d0> Unk_020738a0_AnmH;

// A vector with a copy constructor of its own (its copy is 0x02056f54, Thumb, in an earlier object).
// REVISIT: guessed type. Entry's copy (0x02073238) calls 0x02056f54 for unk_70; a plain VecFx32 is copied inline.
// It may be the vector class of the math range 0x020567e0..0x02057850 (not decompiled).
struct Unk_020738a0_Vec : VecFx32 {
    Unk_020738a0_Vec() {}
    Unk_020738a0_Vec(const Unk_020738a0_Vec& o) {
        x = o.x;
        y = o.y;
        z = o.z;
    }
};

// One model of the context (0x80 bytes).
struct Unk_020738a0_Entry {
    Unk_020069b8_T<Unk_020f35f0> unk_00;
    NNSG3dRenderObj unk_04;
    NNSG3dResMdl* unk_58;
    Unk_020738a0_MdlH unk_5C;
    std::vector<NNSG3dAnmObj*> unk_60;
    u8 unk_6C;
    u8 unk_6D;
    Unk_020738a0_Vec unk_70;
    fx32 unk_7C;

    Unk_020738a0_Entry(Unk_020069b8_T<Unk_020f35f0> id) : unk_00(id), unk_58(0), unk_6C(0), unk_6D(0), unk_7C(0) {}
};

struct dsVisual3dContext : Unk_020dd5b8 {
    Unk_020738a0_PvsH unk_04;
    Unk_020069b8_T<Unk_020f35f0> unk_08;
    elVisual3d* unk_0C;
    Unk_020738a0_AnmSet* unk_10;
    Unk_027e0894* unk_14;
    std::vector<NNSG3dAnmObj*> unk_18;
    std::vector<s32> unk_24;
    std::vector<Unk_020738a0_AnmH> unk_30;
    std::vector<Unk_020738a0_Entry> unk_3C;
    Unk_020738a0_MdlH unk_48;
    Unk_020738a0_MdlH unk_4C;
    Unk_02054d08* unk_50;
    s32 unk_54;
    u32 unk_58;
    u16* unk_5C;
    u16 unk_60;
    u16 unk_62;
    u32 unk_64;
    std::vector<Unk_020e02e8*> unk_68;
    u8 unk_74;
    u8 unk_75;
    u8 unk_76;

    dsVisual3dContext(Unk_020069b8_T<Unk_020f35f0> id, elVisual3d* p);
    virtual ~dsVisual3dContext();
    void func_02071e04();
    void func_0207223c();
    void func_02072384(u32 i);
    void func_0207261c(u32 i);
    void func_02072fdc(const Unk_020069b8_T<Unk_020f35f0>& id);

    static void operator delete(void* p, size_t size) { func_0207a6e4(&data_020fbf64, p, size, size); }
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
Unk_020e02e8* data_027e0898;
Unk_027e0894* data_027e0894;
dsVisual3dContext* data_027e0890;
#include <nitro/dtcm_end.h>

int func_01ffa7c0(dsVisual3dContext* c, elVisual3d* v, u32 camera, VecFx32* center, fx32 radius, BOOL a);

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
    NNSG3dAnmObj* o = (NNSG3dAnmObj*)operator new[](NNS_G3dAnmObjCalcSizeRequired(anm, mdl));
    if (o == 0) {
        return 0;
    }
    NNS_G3dAnmObjInit(o, anm, mdl, 0);
    NNS_G3dRenderObjAddAnmObj(ro, o);
    return o;
}

extern "C" int func_01ffb448(NNSG3dRS_* rs);
dsVisual3dContext::dsVisual3dContext(Unk_020069b8_T<Unk_020f35f0> id, elVisual3d* p)
    : unk_08(id), unk_0C(p), unk_10(0), unk_14(0), unk_50(0), unk_54(-1), unk_58(0), unk_5C(0), unk_60(0),
      unk_62(0xffff), unk_64(0), unk_74(0), unk_75(0), unk_76(0) {
    Unk_020738a0_PvsH h = Unk_0204c114_T<Unk_020f56cc>::Single::getInstance()->func_0204c114(id, 0);
    if (h.func_isLoaded()) {
        unk_04 = h;
        unk_76 = 1;
        Unk_020598f8* pvs = (Unk_020598f8*)unk_04.p.ptr;
        if (pvs->unk_6C) {
            Unk_020069b8_T<Unk_020f35f0> k(pvs->unk_5C.c_str());
            unk_48 = Unk_0204c114_T<Unk_020f56d4>::Single::getInstance()->func_0204c114(k, 0);
        }
        // REVISIT: the vector through a reference only so that the loop walks it by a byte offset, as the ROM does.
        std::vector<Unk_020069b8_T<Unk_020f35f0> >& v = pvs->unk_20;
        u32 n = v.size();
        for (u32 i = 0; i < n; i++) {
            func_02072fdc(v[i]);
        }
    } else {
        unk_3C.reserve(1);
        func_02072fdc(id);
        func_0207261c(0);
    }
}

dsVisual3dContext::~dsVisual3dContext() {
    u32 n = unk_3C.size();
    for (u32 i = 0; i < n; i++) {
        func_02072384(i);
    }
    if (unk_58 != 0) {
        getUnk_020fc150()->func_02078450(unk_58);
    }
    delete[] unk_5C;
    func_0207223c();
}

void dsVisual3dContext::func_02072fdc(const Unk_020069b8_T<Unk_020f35f0>& id) {
    unk_3C.push_back(Unk_020738a0_Entry(id));
}

void dsVisual3dContext::func_0207261c(u32 i) {
    Unk_020738a0_Entry& e = unk_3C[i];
    Unk_020738a0_MdlH h = Unk_0204c114_T<Unk_020f56d4>::Single::getInstance()->func_0204c114(e.unk_00, 1);
    Unk_02054d08* m = (Unk_02054d08*)h.p.ptr;
    if (m != 0 && h.p.ptr != 0 && h.p.ptr->unk_08 != 0) {
        NNSG3dRenderObj* ro = &e.unk_04;
        e.unk_5C = h;
        func_020548b4(m);
        e.unk_58 = m->unk_20;
        e.unk_6C = 1;
        e.unk_7C = m->unk_58;
        fx32 y = m->unk_60;
        fx32 z = m->unk_64;
        e.unk_70.x = m->unk_5C;
        e.unk_70.y = y;
        e.unk_70.z = z;
        NNS_G3dRenderObjInit(ro, m->unk_20);
        u32 n = 0;
        u32 n2;
        u32 k;
        if (m->unk_45) {
            n = m->func_02053f00((const NNSG3dResFileHeader*)m->unk_3C);
        }
        if (m->unk_45) {
            for (u32 j = 0; j < n; j++) {
                void* anm = NNS_G3dGetAnmByIdx(m->unk_3C, j);
                NNSG3dResMdl* mdl = m->unk_20;
                NNSG3dAnmObj* o = Unk_newAnmObj(anm, mdl, ro);
                if (o != 0) {
                    e.unk_60.push_back(o);
                }
            }
        }
        n2 = 0;
        if (m->unk_46) {
            n2 = m->func_02053f00((const NNSG3dResFileHeader*)m->unk_40);
        }
        if (m->unk_46) {
            for (u32 j = 0; j < n2; j++) {
                void* anm = NNS_G3dGetAnmByIdx(m->unk_40, j);
                NNSG3dResMdl* mdl = m->unk_20;
                NNSG3dAnmObj* o = Unk_newAnmObj(anm, mdl, ro);
                if (o != 0) {
                    e.unk_60.push_back(o);
                }
            }
        }
        Unk_020738a0_Src* src = (Unk_020738a0_Src*)unk_0C->unk_18.ptr;
        if (src != 0) {
            NNS_G3dRenderObjSetCallBack(ro, (NNSG3dSbcCallBackFunc)func_01ffb49c, 0, 4, 2);
            unk_68.resize(e.unk_58->info.numMat);
            for (k = 0; k < e.unk_58->info.numMat; k++) {
                const char* name = (const char*)Unk_matName(e.unk_58, k);
                if (stricmp(name, "blight") == 0) {
                    unk_68[k] = new Unk_02088ba8(0, 0x1f);
                } else if (stricmp(name, "rlight") == 0) {
                    unk_68[k] = new Unk_02088ba8(1, 0x7fff);
                } else if (stricmp(name, "hlight") == 0) {
                    unk_68[k] = new Unk_02088ba8(2, 0x7fff);
                } else if (stricmp(name, "StartRed") == 0) {
                    unk_68[k] = new Unk_02088ba8(0, 0x1f);
                } else if (stricmp(name, "StartAmber") == 0) {
                    unk_68[k] = new Unk_02088ba8(1, 0x3ef);
                } else if (stricmp(name, "StartGreen") == 0) {
                    unk_68[k] = new Unk_02088ba8(2, 0x3e0);
                } else if (stricmp(name, "matt") == 0) {
                    unk_50 = m;
                    Unk_020738a0_Src* t = (Unk_020738a0_Src*)unk_0C->unk_18.ptr;
                    if (t->unk_1C.id >= 0) {
                        unk_4C = Unk_0204c114_T<Unk_020f56d4>::Single::getInstance()->func_0204c114(t->unk_1C, 0);
                        if (unk_4C.p.ptr != 0 && unk_4C.p.ptr != 0 && unk_4C.p.ptr->unk_08 != 0) {
                            unk_50 = (Unk_02054d08*)unk_4C.p.ptr;
                        }
                    }
                    if (((Unk_020738a0_Src*)unk_0C->unk_18.ptr)->unk_24 == 0) {
                        unk_60 = unk_50->func_02053ea4() >> 1;
                        if (unk_60 != 0) {
                            unk_5C = new u16[unk_60];
                            unk_58 = getUnk_020fc150()->func_02078464(unk_60 * 2);
                            ((Unk_020738a0_Src*)unk_0C->unk_18.ptr)->unk_24 = unk_58;
                            unk_68[k] = new Unk_0208a1fc(unk_58);
                        }
                    } else {
                        unk_68[k] = new Unk_0208a1fc(((Unk_020738a0_Src*)unk_0C->unk_18.ptr)->unk_24);
                    }
                } else {
                    unk_68[k] = 0;
                }
            }
            unk_74 = 1;
        }
        unk_64 = m->unk_20->info.numNode;
    } else if (h.p.ptr == 0 || !h.p.ptr->vf6()) {
        e.unk_6D = 1;
    }
}

void dsVisual3dContext::func_02072384(u32 i) {
    Unk_020738a0_Entry& e = unk_3C[i];
    u32 n = e.unk_60.size();
    for (u32 j = 0; j < n; j++) {
        delete[] (u8*)e.unk_60[j];
    }
    e.unk_60.clear();
    if (e.unk_5C.p.ptr != 0 && e.unk_5C.p.ptr != 0 && e.unk_5C.p.ptr->unk_08 != 0) {
        func_020548cc((Unk_02054d08*)e.unk_5C.p.ptr);
    }
    e.unk_5C.func_0204c9d0_a();
    e.unk_58 = 0;
    e.unk_6C = 0;
    e.unk_7C = 0;
    unk_64 = 0;
    unk_50 = 0;
    unk_4C.func_0204c9d0_a();
    for (int j = 0; j < unk_68.size(); j++) {
        delete unk_68[j];
    }
    unk_68.clear();
}

static int func_0207230c(NNSG3dRS* rs) {
    int id = (rs->flag & 0x10) ? rs->currentNodeDesc : -1;
    NNSG3dResMdl* mdl = rs->pRenderObj->resMdl;
    if (data_027e0894->vf0(Unk_nodeName(mdl, id), id, &rs->pJntAnmResult->rot)) {
        rs->cbVecFunc[6] = 0;
        rs->cbVecTiming[6] = 0;
    }
    return 0;
}

void dsVisual3dContext::func_0207223c() {
    NNSG3dRenderObj* ro = &unk_3C[0].unk_04;
    u32 n = unk_18.size();
    for (u32 i = 0; i < n; i++) {
        if (unk_18[i] != 0) {
            NNS_G3dRenderObjRemoveAnmObj(ro, unk_18[i]);
            delete[] (u8*)unk_18[i];
        }
    }
    unk_30.clear();
    unk_18.clear();
    unk_24.clear();
    unk_10 = 0;
}

// ======== ITCM (0x01ffa7c0 .. 0x01ffb7c0) ========

extern "C" {
Unk_0203fb84_T<Unk_020738a0_AnmSet> func_0203cfe0(elVisual3d* v);
int func_01ffd518(NNSG3dRenderObj* ro, u32 camera, elVisual3d* v, VecFx32* center, fx32 radius, BOOL a);
void func_01ff9748(MtxFx43* m, const VecFx32* t, const VecFx32* s, const VecFx32* r);
void NNS_G3dAnmObjEnableID(NNSG3dAnmObj* pAnmObj, int id);
void NNS_G3dAnmObjDisableID(NNSG3dAnmObj* pAnmObj, int id);
void NNS_G3dGlbFlushP_TM(void);
void NNS_G3dGeSendDL(const void* pDL, u32 size);
extern MtxFx43 data_027e0b44;
extern MtxFx43 data_027e0b74;
extern Unk_020738a0_Src* data_027e0b40;
}
extern "C" Unk_020dd464* data_027e04a0;

// An animation resource's header (frames at +4, the loop flag in +8's bit 0).
struct Unk_020738a0_AnmRes {
    u32 unk_00;
    u16 numFrame;
    u16 unk_06;
    u32 flag;
};


#include <nitro/itcm_begin.h>
static u32 data_01ffff58[16];
static u32 data_01ffff98[16];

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
extern "C" int func_01ffb49c(NNSG3dRS* rs) {
    int id = (rs->flag & 8) ? rs->currentMat : -1;
    Unk_020e02e8* l = data_027e0890->unk_68[id];
    if (l != 0) {
        data_027e0898 = l;
        l->vf2(rs);
        rs->cbVecFunc[5] = (NNSG3dSbcCallBackFunc)func_01ffb448;
        rs->cbVecTiming[5] = 1;
        return 1;
    } else {
        data_027e0898 = 0;
        rs->cbVecFunc[5] = 0;
        rs->cbVecTiming[5] = 0;
        return 0;
    }
}

// The shape callback the material callback sets: the light object draws the shape.
// vf3 takes rs as a third argument: the ROM keeps rs in r3 up to the call.
extern "C" int func_01ffb448(NNSG3dRS* rs) {
    data_027e0898->vf3(rs->c[1], NNS_G3dGetShpDataByIdx(rs->pResShp, rs->c[1]), (NNSG3dRS_*)rs);
    return 1;
}

#include <nitro/itcm_end.h>
// Stand-in (nothing calls it; the link drops it). The object's two 4-byte .data temporaries are sorted by size only,
// so their order comes from the order they are created: func_0204c04c<Unk_020f56d0>'s 0 (0x020e02d4) has to exist
// before func_02071e04's -1 (0x020e02d0). Created by func_0204bf70_a<Unk_020f56d0> at the end of the file, it comes
// second and the two swap.
// REVISIT: stand-in. Find what in the original used the animation table's func_0204c04c before func_02071e04 (a
// function the link removed?).
void func_tmp_standin(const Unk_0204c114_T<Unk_020f56d0>::Key& k) {
    Unk_0204c114_T<Unk_020f56d0>::Single::getInstance()->func_0204c04c(k);
}

void dsVisual3dContext::func_02071e04() {
    if (unk_3C.size() == 0) {
        return;
    }
    Unk_02054d08* m = (Unk_02054d08*)unk_3C[0].unk_5C.p.ptr;
    if (m == 0) {
        return;
    }
    if (m != 0 && m->vf6()) {
        return;
    }
    u32 n = unk_10->unk_08.size();
    for (u32 i = unk_18.size(); i < n;) {
        Unk_020738a0_Anm* a = Unk_AtT<std::vector<Unk_020738a0_Anm*> >::ref(unk_10->unk_08, i);
        Unk_020738a0_AnmH h = Unk_0204c114_T<Unk_020f56d0>::Single::getInstance()->func_0204c114(a->unk_04, 0);
        if (!(h.p.ptr != 0 && m != 0 && h.func_isLoaded())) {
            unk_18.push_back(0);
            i++;
            continue;
        }
        NNSG3dRenderObj* ro = &unk_3C[0].unk_04;
        void* anm = ((void**)h.p.ptr)[5];
        NNSG3dResMdl* mdl = m->unk_20;
        NNSG3dAnmObj* o = Unk_newAnmObj(anm, mdl, ro);
        unk_30.push_back(h);
        unk_18.push_back(o);
        unk_24.push_back(-1);
        i++;
    }
    NNSG3dRenderObj* ro = &unk_3C[0].unk_04;
    if (unk_14 != 0 && unk_10->unk_04 == 0) {
        NNS_G3dRenderObjResetCallBack(ro);
    }
    if (unk_10->unk_04 != 0) {
        NNS_G3dRenderObjSetCallBack(ro, (NNSG3dSbcCallBackFunc)func_0207230c, 0, 6, 2);
    }
    unk_14 = unk_10->unk_04;
    unk_10->unk_14 = 0;
}

#include <nitro/itcm_begin.h>
extern "C" int func_01ffa9b4(dsVisual3dContext* c, u32 frame, u32 camera, BOOL a) {
    int ret = 0;
    Unk_020738a0_AnmSet* set = func_0203cfe0(c->unk_0C);
    if (c->unk_10 != set || (set != 0 && set->unk_14)) {
        c->func_0207223c();
    }
    if (set != 0 && c->unk_10 == 0) {
        c->unk_10 = set;
    }
    if (c->unk_10 != 0 && (c->unk_10->unk_08.size() != c->unk_18.size() || c->unk_14 != c->unk_10->unk_04)) {
        c->func_02071e04();
    }
    if (c->unk_10 != 0 && c->unk_54 != frame) {
        u32 n = c->unk_10->unk_08.size();
        for (u32 i = 0; i < n; i++) {
            NNSG3dAnmObj* o;
            if (i < c->unk_18.size() && (o = c->unk_18[i]) != 0) {
                u32 j;
                Unk_020738a0_Anm* an = Unk_AtT<std::vector<Unk_020738a0_Anm*> >::ref(c->unk_10->unk_08, i);
                fx32 ratio = an->unk_08;
                if (!an->unk_18) {
                    ratio = 0;
                }
                if (an->unk_19) {
                    ((Unk_020738a0_AnmRes*)o->resAnm)->flag |= 1;
                } else {
                    ((Unk_020738a0_AnmRes*)o->resAnm)->flag &= ~1;
                }
                fx32 end = ((Unk_020738a0_AnmRes*)o->resAnm)->numFrame << 12;
                o->frame = an->unk_0C;
                if (o->frame >= end) {
                    o->frame %= end;
                }
                o->ratio = ratio;
                s32& mask = c->unk_24[i];
                if (mask != an->unk_14) {
                    mask = an->unk_14;
                    for (j = 0; j < c->unk_64; j++) {
                        if ((1 << j) & c->unk_24[i]) {
                            NNS_G3dAnmObjDisableID(o, j);
                        } else {
                            NNS_G3dAnmObjEnableID(o, j);
                        }
                    }
                }
                an->unk_10 = end;
            }
        }
        data_027e0894 = c->unk_14;
    }
    if (c->unk_54 != frame) {
        u32 n = c->unk_3C.size();
        BOOL f = c->unk_0C->unk_86_0;
        for (u32 i = 0; i < n; i++) {
            Unk_020738a0_Entry& e = c->unk_3C[i];
            if (e.unk_6C) {
                u32 m = e.unk_60.size();
                for (u32 j = 0; j < m; j++) {
                    NNSG3dAnmObj* o = e.unk_60[j];
                    if (f) {
                        o->frame = c->unk_0C->unk_60;
                    } else {
                        o->frame += FX32_ONE;
                    }
                    if (o->frame >= (fx32)(((Unk_020738a0_AnmRes*)o->resAnm)->numFrame << 12)) {
                        o->frame %= ((Unk_020738a0_AnmRes*)o->resAnm)->numFrame << 12;
                    }
                }
            }
        }
    }
    if (c->unk_74 || c->unk_75) {
        MtxFx43 m;
        MI_CpuCopyFast(&c->unk_0C->unk_20, &m, sizeof(MtxFx43));
        MTX_Inverse43(&m, &m);
        MI_CpuCopyFast(&((Unk_020538ec*)data_027e04a0->unk_008)->unk_28, &data_027e0b44, sizeof(MtxFx43));
        MTX_Concat43(&data_027e0b44, &m, &data_027e0b44);
        if (c->unk_75) {
            VecFx32 s;
            VecFx32 t;
            VecFx32 r;
            s.x = -0x93d;
            s.y = -0x93d;
            s.z = -0x93d;
            r.x = 0;
            r.y = FX32_ONE;
            r.z = 0;
            t.x = 0;
            t.y = 0;
            t.z = 0;
            func_01ff9748(&data_027e0b74, &t, &s, &r);
            MTX_Concat43(&data_027e0b74, &m, &data_027e0b74);
        }
    }
    Unk_020738a0_Src* src = (Unk_020738a0_Src*)c->unk_0C->unk_18.ptr;
    data_027e0b40 = src;
    if (src != 0 && c->unk_62 != src->unk_20 && c->unk_58 != 0 && c->unk_3C[0].unk_6C) {
        Unk_02054d08* mm = c->unk_50;
        if (mm == 0) {
            mm = (Unk_02054d08*)c->unk_3C[0].unk_5C.p.ptr;
        }
        if (mm != 0) {
            BOOL b = FALSE;
            if (c->unk_3C[0].unk_5C.p.ptr != 0 && c->unk_3C[0].unk_5C.p.ptr->unk_08) {
                b = TRUE;
            }
            if (b && mm->func_02053ea0(src->unk_20, c->unk_58, c->unk_5C, c->unk_60)) {
                c->unk_62 = data_027e0b40->unk_20;
            }
        }
    }
    data_027e0890 = c;
    if (c->unk_76) {
        Unk_020598f8* pvs = (Unk_020598f8*)c->unk_04.p.ptr;
        u32 n = c->unk_3C.size();
        pvs->func_02058484();
        std::vector<bool>& bits = pvs->unk_2C;
        for (u32 i = 0; i < n; i++) {
            Unk_020738a0_Entry& e = c->unk_3C[i];
            if (!bits[i] && e.unk_6C) {
                c->func_02072384(i);
            }
        }
        for (u32 i = 0; i < n; i++) {
            Unk_020738a0_Entry& e = c->unk_3C[i];
            if (bits[i] && !e.unk_6C && !e.unk_6D) {
                c->func_0207261c(i);
            }
        }
        for (u32 i = 0; i < n; i++) {
            Unk_020738a0_Entry& e = c->unk_3C[i];
            if (e.unk_6C && bits[i]) {
                func_01ffd518(&e.unk_04, camera, c->unk_0C, &e.unk_70, e.unk_7C, 0);
            }
        }
    } else {
        if (!c->unk_3C[0].unk_6C && !c->unk_3C[0].unk_6D) {
            c->func_0207261c(0);
        }
        Unk_020738a0_Entry& e = c->unk_3C[0];
        if (e.unk_6C) {
            elVisual3d* v = c->unk_0C;
            if (v->unk_86_1) {
                ret = func_01ffa7c0(c, v, camera, &e.unk_70, e.unk_7C, a);
            } else {
                BOOL b4 = v->unk_86_4;
                BOOL b3 = v->unk_86_3;
                BOOL b2 = v->unk_86_2;
                u32 k;
                if (b4 || b3 || b2) {
                    for (k = 0; k < c->unk_3C[0].unk_58->info.numMat && k < 16; k++) {
                        NNSG3dResMatData* md = NNS_G3dGetMatDataByIdx(NNS_G3dGetMat(c->unk_3C[0].unk_58), k);
                        if (md->itemTag == 0) {
                            if (b3 || b2) {
                                data_01ffff58[k] = md->diffAmb;
                                if (b2) {
                                    const VecFx32* col = (const VecFx32*)&c->unk_0C->unk_64;
                                    md->diffAmb = (md->diffAmb & 0x8000ffff) |
                                                  ((u32)(GXRgb)GX_RGB(col->x / 132, col->y / 132, col->z / 132) << 16);
                                }
                                if (b3) {
                                    const VecFx32* col = (const VecFx32*)&c->unk_0C->unk_74;
                                    md->diffAmb = (md->diffAmb & 0xffff8000) |
                                                  (GXRgb)GX_RGB(col->x / 132, col->y / 132, col->z / 132);
                                }
                            }
                            if (b4) {
                                data_01ffff98[k] = md->polyAttr;
                                md->polyAttr = (md->polyAttr & ~0x1f0000) | (c->unk_0C->unk_85 << 16);
                            }
                        }
                    }
                }
                ret = func_01ffd518(&c->unk_3C[0].unk_04, camera, c->unk_0C, &c->unk_3C[0].unk_70, c->unk_3C[0].unk_7C, a);
                if (b4 || b3 || b2) {
                    for (k = 0; k < c->unk_3C[0].unk_58->info.numMat && k < 16; k++) {
                        NNSG3dResMatData* md = NNS_G3dGetMatDataByIdx(NNS_G3dGetMat(c->unk_3C[0].unk_58), k);
                        if (md->itemTag == 0) {
                            if (b3 || b2) {
                                md->diffAmb = data_01ffff58[k];
                            }
                            if (b4) {
                                md->polyAttr = data_01ffff98[k];
                            }
                        }
                    }
                }
            }
        }
    }
    c->unk_54 = frame;
    return ret;
}

// The "matt" model: drawn twice, as the shadow volume's back faces and then its front faces.
int func_01ffa7c0(dsVisual3dContext* c, elVisual3d* v, u32 camera, VecFx32* center, fx32 radius, BOOL a) {
    if (c->unk_3C[0].unk_58 == 0) {
        return 0;
    }
    MI_Copy48B(&v->unk_20, &NNS_G3dGlb.prmBaseRot);
    const VecFx32* sc = (const VecFx32*)&v->unk_50;
    NNS_G3dGlb.prmBaseScale = *sc;
    NNS_G3dGlb.flag &= ~0xa4;
    NNS_G3dGlbFlushP_TM();
    NNSG3dResMdl* mdl = c->unk_3C[0].unk_58;
    NNSG3dResMatData* md = NNS_G3dGetMatDataByIdx(NNS_G3dGetMat(mdl), 0);
    md->polyAttr = (md->polyAttr & 0xc0e0ff00) | 0x000e0070;
    Unk_draw1Mat1Shp(mdl);
    md->polyAttr = (md->polyAttr & 0xc0ffff30) | 0x020000c0;
    Unk_draw1Mat1Shp(mdl);
    return 0;
}

#include <nitro/itcm_end.h>