// 0x02046e5c..0x02053314 (.text; game code up to 0x0204e844, then template copies), 0x020d37dc (.init, __sinit),
// 0x020da12c..0x020da154 (.rodata), 0x020db5f0 (.ctor), 0x020dd440..0x020dd8e8 (.data), 0x020f56c0..0x020f56e8
// (.bss), DTCM 0x027e04a4..0x027e0504, ITCM 0x01ff842c..0x01ff9748 (.itcm) and 0x01ffff20..0x01ffff58 (.itcm.bss):
// one translation unit, Thumb except vf6/vf7 and two ITCM functions (ARM). The functions stand in the reverse of
// their order in the ROM.
//
// Unk_020dd464 (0xb80 bytes, created by NitroMain, singleton pointer data_020e54c4) is the 2D/3D graphics and text
// manager: VRAM and BG modes (vf2), fonts and glyphs (func_0204e580 maps characters to glyphs), palettes, lights,
// fog, and the ten resource tables (Unk_0204c114_T, one per table instance, keyed by an Unk_020069b8_T id) that load
// models and animations from "graphics/" files. Its abstract base Unk_020dd5c8 has 79 pure virtual functions.
#include "unk_02046e5c.h"
#include "unk_0203df5c.h"
#include "unk_0208a344.h"
#include "unk_020f5720.h"
#include "unk_020f5728.h"

#include <nitro.h>
#include <stdarg.h>
#include <stdio.h>

// 0x80 (data_020da150, this unit's last .rodata word): the number of glyphs (func_0204e580 returns it less 1,
// func_020498cc loops over them, vf20 recolours 32 bytes each). It is loaded, not folded, and comes
// after func_0204d574's local initializers in .rodata: a class template's static member does both (instantiated
// late); a const global or a class's static member is folded or comes first. T says nothing.
template <class T>
struct Unk_020da150_T {
    static const u32 n;
};
template <class T>
const u32 Unk_020da150_T<T>::n = 0x80;

// ======== outside things ========

struct Unk_020fc150;
struct Unk_020fc1b4;

extern "C" {
// pools (func_0207a784 takes a block, func_0207a6e4 gives one back)
extern Unk_020fbef4 data_020fbf2c;
extern Unk_020fbef4 data_020f56f4;
extern Unk_020fbef4 data_020ff974;
extern Unk_020fbef4 data_020fc0ec;
extern Unk_020fbef4 data_020fc124;
extern Unk_020fbef4 data_020fc3b4;
extern Unk_020fbef4 data_020fbf64;
extern Unk_020fbef4 data_020fc160;
extern Unk_020fbef4 data_020ffc18;
void func_0207a6e4(Unk_020fbef4* pool, void* p, u32 size, u32 b);

extern u8 data_020f3640[128];
extern u16 data_020f36c0[64][32];
extern u16 data_020f46c0[64][32];
extern u32 data_020ddfd4;
extern u32 data_020ddfd8;
extern u32 data_027e08b0[2];
extern u32 data_027e089c;
extern u32 data_027e08a0;
extern s32 data_027e005c;
extern u8 data_027e049c;  // the mirror flag (unk_05), for another object's ITCM code

void func_01ffe5a8(void);
void func_01ffe380(int a);
void func_01ff95a0(void);
int func_01ffa9b4(Unk_020738a0* p, u32 frame, u32 camera, BOOL a);
void func_01ffb7c0(u32 frame, MtxFx43* m, std::vector<u32>* v);
void func_01ffc744(Unk_020fc150* p);
void func_020689e8(void);
void func_02067a7c(void);
void func_02091624(Unk_020918c4* p);
void func_0207ebf8(u32 a);
void func_02089010(u32 a);
void func_02083018(Unk_02084368* p);
void func_0208953c(Unk_02089b20* p);
void func_02089244(Unk_02089b20* p);
void func_0207f000(Unk_02080778* p);
void func_020696e8(void);
BOOL func_0207cd60(Unk_020fc1b4* p);
void func_0207cd10(Unk_020fc1b4* p);
int func_02077294(void);
u8* func_0208a398(char* s);
void func_0207fe4c(Unk_02080778* p, u8 i, u16 v);

int func_020912f8(Unk_020918c4* p, int x, int y);
void func_02091344(Unk_020918c4* p, u32 a, u32 b);
void func_02091354(Unk_020918c4* p, int x, int y, u32 a);
void func_020915f4(Unk_020918c4* p);
void func_020913ac(Unk_020918c4* p, Unk_02084368* q, u32 a, u32 b);
void func_02088bc4(Unk_02089b20* a, Unk_02084368* b, u32 c, u8 d);
void func_02082070(Unk_02084368* a, u32 b, u16* c, u8* d);
void func_01ffd97c(Unk_02084368* a);
void func_02084470(s32* a, s32* b, s32* c);

s32 func_02078394(Unk_0207841c* p, Unk_020711d4* q, int i, int b);
void func_020782bc(Unk_0207841c* p, s32 i);
void func_02077ae0(Unk_02077d68* p, Unk_02071cc4* q, u16 n);
void func_020714c8(Unk_0207179c* p, int a, int b);
void func_0207197c(Unk_02071cc4* p, u32 a);
void func_02070f2c(Unk_020711d4* p, u32 a);
void func_02077290(int a);
void func_02077944(Unk_02077d68* p);
void func_02077d18(Unk_02077d68* p);
void func_02077b94(Unk_02077d68* p, int engine, void* vram, u32 size, int a, int b);
void func_020783d4(Unk_0207841c* p);
void func_020783e0(Unk_0207841c* p, void* pltt);
void func_0207a5f0(Unk_0207a648* p);
void func_0207a600(Unk_0207a648* p, void* vram, u32 size, int engine);
u32 NNS_GfdGetLnkTexVramManagerWorkSize(u32 numMemBlk);
void NNS_GfdInitLnkTexVramManager(u32 szByte, u32 szByteFor4x4, void* pManagementWork, u32 szByteManagementWork,
                                  BOOL bUseAsDefault);
void NNS_GfdInitLnkPlttVramManager(u32 szByte, void* pManagementWork, u32 szByteManagementWork, BOOL bUseAsDefault);

void func_020548cc(Unk_0204ce98_T<Unk_020f35f0>* p);
void func_020548b4(Unk_0204ce98_T<Unk_020f35f0>* p);
void func_02053e08(Unk_0204ce98_T<Unk_020f35f0>* p);
}

void func_0204383c(s32 a, s32 b, s32 c);

// NitroSystem's G3D global state (nnsys/g3d/glbstate.h; that include path is not in the build).
typedef struct {
    u32 cmd0;
    u32 mtxmode_proj;
    MtxFx44 projMtx;
    u32 mtxmode_posvec;
    MtxFx43 cameraMtx;
    u32 cmd1;
    u32 lightVec[4];
    u32 cmd2;
    u32 prmMatColor0;
    u32 prmMatColor1;
    u32 prmPolygonAttr;
    u32 prmViewPort;
    u32 cmd3;
    u32 lightColor[4];
    u32 cmd4;
    MtxFx33 prmBaseRot;
    VecFx32 prmBaseTrans;
    VecFx32 prmBaseScale;
    u32 prmTexImageParam;
    u32 flag;
    MtxFx43 invCameraMtx;
    MtxFx43 srtCameraMtx;
    MtxFx43 invSrtCameraMtx;
    MtxFx43 invBaseMtx;
    MtxFx44 invProjMtx;
    MtxFx44 invCameraProjMtx;
    VecFx32 camPos;
    VecFx32 camUp;
    VecFx32 camTarget;
} NNSG3dGlb;

extern "C" {
extern NNSG3dGlb NNS_G3dGlb;
void NNS_G3dInit(void);
void NNS_G3dGlbFlushP(void);
void NNS_G3dGlbSetBaseTrans(const VecFx32* pTrans);
void NNS_G3dGlbSetBaseScale(const VecFx32* pScale);
void NNS_G3dGlbLightVector(GXLightId lightID, fx16 x, fx16 y, fx16 z);
void NNS_G3dGlbLightColor(GXLightId lightID, GXRgb rgb);
void NNS_G3dGeFlushBuffer(void);
int NNS_G3dScrPosToWorldLine(int px, int py, VecFx32* pNear, VecFx32* pFar);
int NNS_G3dWorldPosToScrPos(const VecFx32* pWorld, int* px, int* py);
}

static inline void NNS_G3dGlbLookAt(const VecFx32* camPos, const VecFx32* camUp, const VecFx32* target) {
    NNS_G3dGlb.camPos = *camPos;
    NNS_G3dGlb.camUp = *camUp;
    NNS_G3dGlb.camTarget = *target;
    MTX_LookAt(camPos, camUp, target, &NNS_G3dGlb.cameraMtx);
    NNS_G3dGlb.flag &= ~(0x08 | 0x80 | 0x20 | 0x40);
}

static inline void NNS_G3dGlbPerspectiveW(fx32 fovySin, fx32 fovyCos, fx32 aspect, fx32 n, fx32 f, fx32 scaleW) {
    MTX_PerspectiveW(fovySin, fovyCos, aspect, n, f, scaleW, &NNS_G3dGlb.projMtx);
    NNS_G3dGlb.flag &= ~(0x10 | 0x40);
}

static inline void NNS_G3dGlbOrthoW(fx32 t, fx32 b, fx32 l, fx32 r, fx32 n, fx32 f, fx32 scaleW) {
    MTX_OrthoW(t, b, l, r, n, f, scaleW, &NNS_G3dGlb.projMtx);
    NNS_G3dGlb.flag &= ~(0x10 | 0x40);
}

static inline void NNS_G3dGlbSetBaseRot(const MtxFx33* pRot) {
    MTX_Copy33(pRot, &NNS_G3dGlb.prmBaseRot);
    NNS_G3dGlb.flag &= ~(0x80 | 0x04 | 0x20);
}

// NitroSystem G3D's model resources (nnsys/g3d/binres/res_struct.h), the parts vf54 reads.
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

struct NNSG3dResMdlSet {
    u32 kind;
    u32 size;
    NNSG3dResDict dict;
};

static inline void* NNS_G3dGetResDataByIdx(const NNSG3dResDict* dict, u32 idx) {
    NNSG3dResDictEntryHeader* hdr = (NNSG3dResDictEntryHeader*)((u8*)dict + dict->ofsEntry);
    return (void*)(&hdr->data[0] + hdr->sizeUnit * idx);
}

static inline NNSG3dResMdl* NNS_G3dGetMdlByIdx(const NNSG3dResMdlSet* mdlSet, u32 idx) {
    u32* data = (u32*)NNS_G3dGetResDataByIdx(&mdlSet->dict, idx);
    return (NNSG3dResMdl*)((u8*)mdlSet + *data);
}

static inline NNSG3dResMdlInfo* NNS_G3dGetMdlInfo(const NNSG3dResMdl* mdl) {
    return (NNSG3dResMdlInfo*)&mdl->info;
}

// Singletons made on first use.
struct Unk_020fc150 {
    s32 unk_00;
    s32 unk_04;
    s32 unk_08;
    u8 unk_0C[0x24];
    Unk_020fc150();  // 0x02078b88
};
struct Unk_020fc1b4 {
    u8 unk_00[0xcc];
    Unk_020fc1b4();  // 0x0207cef8
};
extern "C" Unk_020fc150* data_020fc150;
extern "C" Unk_020fc1b4* data_020fc1b4;

static inline Unk_020fc150* getUnk_020fc150() {
    if (data_020fc150 == 0) {
        data_020fc150 = new Unk_020fc150();
    }
    return data_020fc150;
}
static inline Unk_020fc1b4* getUnk_020fc1b4() {
    if (data_020fc1b4 == 0) {
        data_020fc1b4 = new Unk_020fc1b4();
    }
    return data_020fc1b4;
}
static inline Unk_020f5728* getUnk_020f5728() {
    if (data_020f5728 == 0) {
        data_020f5728 = new Unk_020f5728();
    }
    return data_020f5728;
}

// X (vtable 0x020dd5b8): only a virtual destructor.
struct Unk_020dd5b8 {
    virtual ~Unk_020dd5b8() {}
};

// What func_0204ab30 and the ITCM frame code walk (data_020f5724, made by func_02058424): unk_14 is the next one.
struct Unk_02057a08_Elem : virtual Unk_020065f0 {
    u32 unk_04;
    u8 unk_08[4];
    Unk_020dd5b8* unk_0C;
    u8 unk_10;
    Unk_0203fb84_T<Unk_02057a08_Elem> unk_14;
    Unk_0203fb84_T<Unk_02057a08_Elem> func_0204d558();
};
struct Unk_02057d90;  // src/unk_0203df5c.h
extern "C" Unk_02057a08_Elem** func_02057a0c(Unk_02057d90* p);
struct Unk_020f5724_00 {
    Unk_02057d90* unk_00;
};
struct Unk_020f5724 {
    std::vector<Unk_020f5724_00> unk_00;
    Unk_020f5724();  // 0x02058424
};
extern "C" Unk_020f5724* data_020f5724;

// Defined here, in DTCM: the static initializer (__sinit_020d37dc) constructs them (0x0205330c) and registers
// their destructor (0x020532b8, element 0x020532d4) with the chain object at 0x027e04a4.
#include <nitro/dtcm_begin.h>
extern "C" Unk_027e04b0 data_027e04b0[3];
Unk_027e04b0 data_027e04b0[3];
#include <nitro/dtcm_end.h>

// The tables' vector code (0x0204e8cc..0x020500b0) comes in the order the file first needs their classes:
// Unk_027e04b0 needs Unk_020f56e0's, then these. This unused function (no code) stands for what did that.
static inline void func_classes() {
    (void)sizeof(Unk_0204c114_T<Unk_020f56d4>);
    (void)sizeof(Unk_0204c114_T<Unk_020f56cc>);
    (void)sizeof(Unk_0204c114_T<Unk_020f56d0>);
    (void)sizeof(Unk_0204c114_T<Unk_020f56d8>);
    (void)sizeof(Unk_0204c114_T<Unk_020f56e4>);
    (void)sizeof(Unk_0204c114_T<Unk_020f56c8>);
    (void)sizeof(Unk_0204c114_T<Unk_020f56c4>);
    (void)sizeof(Unk_0204c114_T<Unk_020f56c0>);
    (void)sizeof(Unk_0204c114_T<Unk_020f56dc>);
}

// ======== the tables' template members ========

// The handle is made by its (key, flag, pointer) constructor: inlined here, that constructor holds a call that
// stays a call (getInstance), so none of its calls are inlined (p's constructor, func_0204c1d4, p's operator=), as in
// the ROM. Written as `Handle h; load; h = e.unk_0C;` they are all inlined.
template <class T>
inline typename Unk_0204c114_T<T>::Handle Unk_0204c114_T<T>::func_0204c114(const Key& k, bool flag) {
    if (!func_0204d208(k)) {
        func_0204d138(k);
    }
    Elem& e = unk_00.at(k.id + 1);
    return Handle(k, flag, e.unk_0C);
}

template <class T>
inline void Unk_0204c114_T<T>::func_0204c1d4(const Key& k, bool flag) {
    func_0204d12c(k)->func_0204bf70_a(flag);
}

template <class T>
inline Unk_0204cc20_T<T>::Unk_0204cc20_T(const Unk_0204cc20_T& o) : p(o.p) {
    if (p) {
        Table::Single::getInstance()->func_0204c1d4(p->func_020485ac(), 1);
    }
}

template <class T>
inline Unk_0204cc20_T<T>::~Unk_0204cc20_T() {
    if (p) {
        Table::Single::getInstance()->func_02048584(p->func_020485ac());
    }
}

template <class T>
inline void Unk_0204cc20_T<T>::func_0204c9d0_a() {
    if (p) {
        Table::Single::getInstance()->func_02048584(p->func_020485ac());
        p = 0;
    }
}

// Inlined twice in vf67, where everything it calls stays a call (0x02048584 and 0x020485ac are copies).
template <class T>
inline Unk_0204cc20_T<T>& Unk_0204cc20_T<T>::operator=(const Unk_0204cc20_T& o) {
    if (p != o.p) {
        if (p) {
            Table::Single::getInstance()->func_02048584(p->func_020485ac());
        }
        p = o.p;
        if (p) {
            Table::Single::getInstance()->func_0204c1d4(p->func_020485ac(), TRUE);
        }
    }
    return *this;
}

template <class T>
inline void Unk_0204d0f4_T<T>::func_0204bf70_a(bool flag) {
    if (unk_00++ == 0) {
        if (!unk_0C && unk_04.func_02047380()) {
            unk_0C = T::create(unk_04, flag);
            unk_0C->func_020472d0(unk_04);
            if (unk_0C) {
                unk_08 = Table::Single::getInstance()->func_0204c04c(unk_04);
                if (flag == 0) {
                    unk_0C->vf5();
                }
            }
        }
        if (unk_0C) {
            unk_0C->vf2();
        }
    }
    if (unk_0C && !unk_0C->func_02047290() && flag == 0) {
        unk_0C->vf5();
    }
}

template <class T>
inline Unk_0204cc20_T<T>::Unk_0204cc20_T() {}

// A new user of the entry k (func_0204c1d4 counts it and loads the object on the first), then its object.
template <class T>
inline Unk_0204cc20_T<T>::Unk_0204cc20_T(const typename Table::Key& k, bool flag, const Unk_0203fb84_T<Obj>& o) {
    Table::Single::getInstance()->func_0204c1d4(k, flag);
    p = o;
}

// ======== the root, the abstract base and X (their constructors are inlined into the manager's) ========

template <class T>
inline Unk_020dd714_T<T>::Unk_020dd714_T() { data_020e54c4 = static_cast<T*>(this); }
template <class T>
inline Unk_020dd714_T<T>::~Unk_020dd714_T() { data_020e54c4 = 0; }
inline Unk_020dd5c8::Unk_020dd5c8() : unk_04(0), unk_05(0) {}


// ======== 0x0204e580: characters to glyph numbers ========

extern "C" u16 func_0204e580(char c) {
    char s[2] = {0, 0};
    s[0] = c;
    u8 ch = *func_0208a398(s);
    if (ch < 0x80) {
        return ch - 0x20;
    }
    if (ch == 0xf7) return 73;
    if (ch == 0xe4) return 96;
    if (ch == 0xeb) return 97;
    if (ch == 0xef) return 98;
    if (ch == 0xf6) return 99;
    if (ch == 0xfc) return 100;
    if (ch == 0xe1) return 101;
    if (ch == 0xe9) return 102;
    if (ch == 0xed) return 103;
    if (ch == 0xf3) return 104;
    if (ch == 0xfa) return 105;
    if (ch == 0xe0) return 106;
    if (ch == 0xe8) return 107;
    if (ch == 0xec) return 108;
    if (ch == 0xf2) return 109;
    if (ch == 0xf9) return 110;
    if (ch == 0xe2) return 111;
    if (ch == 0xea) return 112;
    if (ch == 0xee) return 113;
    if (ch == 0xf4) return 114;
    if (ch == 0xfb) return 115;
    if (ch == 0xdf) return 116;
    if (ch == 0xe7) return 117;
    if (ch == 0xc7) return 117;
    if (ch == 0xf1) return 118;
    if (ch == 0xc0) return 119;
    if (ch == 0xc4) return 120;
    if (ch == 0x9c) return 121;
    if (ch == 0x84) return 122;
    if (ch == 0xab) return 123;
    if (ch == 0xbb) return 124;
    if (ch == 0xc1) return 125;
    if (ch == 0xc8) return 126;
    if (ch == 0xc9) return 127;
    if (ch == 0xca) return 128;
    if (ch == 0xcb) return 129;
    if (ch == 0xcf) return 130;
    if (ch == 0xcd) return 131;
    if (ch == 0xcc) return 132;
    if (ch == 0xce) return 133;
    if (ch == 0xd6) return 134;
    if (ch == 0xd3) return 135;
    if (ch == 0xd2) return 136;
    if (ch == 0xd4) return 137;
    if (ch == 0xdc) return 138;
    if (ch == 0xda) return 139;
    if (ch == 0xd9) return 140;
    if (ch == 0xdb) return 141;
    if (ch == 0xc2) return 142;
    if (ch == 0xa1) return 143;
    if (ch == 0xd1) return 144;
    if (ch == 0xbf) return 145;
    return Unk_020da150_T<int>::n - 1;
}

// ======== the manager: 0x0204e0b8 .. 0x0204d4dc ========

Unk_020dd464::Unk_020dd464()
    : unk_008(0), unk_00C(0), unk_010(0), unk_70C(0), unk_70D(0), unk_730(0), unk_734(0), unk_738(0), unk_73C(0),
      unk_740(0), unk_744(0), unk_748(0), unk_74C(0), unk_750(0), unk_754(0), unk_758(0), unk_75C(0), unk_760(0),
      unk_764(-1.0f), unk_768(0), unk_769(0), unk_76C(0), unk_770(0), unk_774(0), unk_778(0), unk_77C(0),
      unk_780(0), unk_784(0), unk_785(0), unk_7AC(4), unk_7B0(4), unk_7B4(0), unk_7B5(4), unk_7B6(12), unk_89C(3),
      unk_8A0(0x400), unk_8A4(0), unk_8E8(0), unk_8EC(0), unk_900(0), unk_90C(0), unk_90D(0), unk_90E(0),
      unk_90F(0), unk_A14(0), unk_A30(0), unk_A31(0), unk_A32(0) {
    unk_018.reserve(8);
    unk_024.reserve(4);
    unk_03C.reserve(48);
    unk_048.reserve(0x100);
    unk_054.reserve(192);
    unk_060.resize(1);
    for (int i = 0; i < 2; i++) {
        unk_904[i] = 0;
        unk_708[i] = 0;
        unk_8D0[i] = 0;
        unk_014[i] = 0;
        unk_8E4[i] = 0;
        unk_8E6[i] = 0;
    }
    for (int i = 0; i < 4; i++) {
        unk_878[i] = 1;
    }
    for (int i = 0; i < 4; i++) {
        unk_5EC[i] = unk_5DC[i] = 0;
    }
    for (int i = 0; i < unk_7AC; i++) {
        unk_78C[0][i] = unk_78C[1][i] = -1;
    }
    for (u32 i = 0; i < 3; i++) {
        data_027e04b0[i].unk_04 = 0;
        data_027e04b0[i].unk_08 = 0;
        data_027e04b0[i].unk_00 = 0x10000;
        data_027e04b0[i].unk_0C = -1;
        data_027e04b0[i].unk_10 = 0;
        data_027e04b0[i].unk_14 = 0;
    }
    for (u32 i = 0; i < 8; i++) {
        unk_A34[i].unk_00 = 0;
        unk_A34[i].unk_24 = 0;
    }
}

Unk_020dd464::~Unk_020dd464() {}

int Unk_020dd464::vf15() { return func_02077294(); }

BOOL Unk_020dd464::func_0204d8e4() {
    GX_SetBankForLCDC(GX_VRAM_LCDC_ALL);
    MI_CpuClearFast((void*)HW_LCDC_VRAM, HW_LCDC_VRAM_SIZE);
    GX_DisableBankForLCDC();
    MI_CpuFillFast((void*)HW_OAM, 192, HW_OAM_SIZE);
    MI_CpuFillFast((void*)HW_DB_OAM, 192, HW_DB_OAM_SIZE);
    MI_CpuClearFast((void*)HW_PLTT, HW_PLTT_SIZE);
    MI_CpuClearFast((void*)HW_DB_PLTT, HW_DB_PLTT_SIZE);
    NNS_G3dInit();
    G3X_InitMtxStack();
    GX_SetVisiblePlane(GX_PLANEMASK_BG0 | GX_PLANEMASK_BG1 | GX_PLANEMASK_OBJ);
    GXS_SetVisiblePlane(GX_PLANEMASK_BG1 | GX_PLANEMASK_OBJ);
    G2_SetWnd0Position(0, 0, 0, 192);
    G2_SetWnd1Position(0, 0, 0, 192);
    G3X_SetShading(GX_SHADING_TOON);
    G3X_AntiAlias(TRUE);
    G3X_EdgeMarking(FALSE);
    func_020499d8();
    G3X_AlphaTest(FALSE, 0);
    G3X_AlphaBlend(TRUE);
    G3_ViewPort(0, 0, 255, 191);
    G2_SetBlendBrightness(GX_BLEND_PLANEMASK_BG0 | GX_BLEND_PLANEMASK_BG1 | GX_BLEND_PLANEMASK_BG2 |
                              GX_BLEND_PLANEMASK_BG3 | GX_BLEND_PLANEMASK_OBJ | GX_BLEND_PLANEMASK_BD,
                          15);
    G2S_SetBlendBrightness(GX_BLEND_PLANEMASK_BG0 | GX_BLEND_PLANEMASK_BG1 | GX_BLEND_PLANEMASK_BG2 |
                               GX_BLEND_PLANEMASK_BG3 | GX_BLEND_PLANEMASK_OBJ | GX_BLEND_PLANEMASK_BD,
                           15);
    GX_SetMasterBrightness(0);
    u8* table = data_020f3640;
    for (u8 i = 0; i < 127; i++) {
        u8 n = 9;
        u8 x = 2 * i + 1;
        u32 v = x;
        for (; n - 1 > 0; n--) {
            v = (u16)((v * x) >> 8);
        }
        table[i] = v;
    }
    table[127] = 0xff;
    G3_Shininess((u32*)table);
    u32 fog[8];
    for (int i = 0; i < 8; i++) {
        fog[i] = (i * 16) | ((i * 16 + 4) << 8) | ((i * 16 + 8) << 16) | ((i * 16 + 12) << 24);
    }
    G3X_SetFogTable(fog);
    Unk_020dd464_7B8 c0(0, 0, 0, 0);
    vf9(&c0);
    {
        VecFx32 d;
        Unk_020dd464_7B8 c(FX32_ONE, FX32_ONE, FX32_ONE, FX32_ONE);
        VEC_Set(&d, -0x93d, -0x93d, -0x93d);
        vf10(0, &d, &c);
    }
    {
        VecFx32 d;
        Unk_020dd464_7B8 c(0x666, 0x666, 0x666, FX32_ONE);
        VEC_Set(&d, 0x93d, 0x93d, 0x93d);
        vf10(1, &d, &c);
    }
    {
        VecFx32 d;
        Unk_020dd464_7B8 c(0x19a, 0x19a, 0x19a, FX32_ONE);
        VEC_Set(&d, 0, -FX32_ONE, 0);
        vf10(2, &d, &c);
    }
    {
        VecFx32 d;
        Unk_020dd464_7B8 c(0x19a, 0x19a, 0x19a, FX32_ONE);
        VEC_Set(&d, 0, 0xfff, 0);
        vf10(3, &d, &c);
    }
    vf2(1);
    G3_SwapBuffers(GX_SORTMODE_AUTO, GX_BUFFERMODE_W);
    getUnk_020fc1b4();
    func_0207a6e4(&data_020fbef4, func_0207a784(&data_020fbef4, 88, 88), 88, 88);
    func_0207a6e4(&data_020fbf2c, func_0207a784(&data_020fbf2c, 120, 120), 120, 120);
    func_0207a6e4(&data_020f56f4, func_0207a784(&data_020f56f4, 144, 144), 144, 144);
    func_0207a6e4(&data_020ff974, func_0207a784(&data_020ff974, 76, 76), 76, 76);
    func_0207a6e4(&data_020fc0ec, func_0207a784(&data_020fc0ec, 64, 64), 64, 64);
    func_0207a6e4(&data_020fc124, func_0207a784(&data_020fc124, 44, 44), 44, 44);
    func_0207a6e4(&data_020fc3b4, func_0207a784(&data_020fc3b4, 224, 224), 224, 224);
    func_0207a6e4(&data_020ff9b0, func_0207a784(&data_020ff9b0, 128, 128), 128, 128);
    func_0207a6e4(&data_020fc428, func_0207a784(&data_020fc428, 80, 80), 80, 80);
    func_0207a6e4(&data_020fbf64, func_0207a784(&data_020fbf64, 120, 120), 120, 120);
    func_0207a6e4(&data_020fc160, func_0207a784(&data_020fc160, 68, 68), 68, 68);
    Unk_0204c114_T<Unk_020f56e0>::reserve(32);
    Unk_0204c114_T<Unk_020f56d8>::reserve(32);
    Unk_0204c114_T<Unk_020f56e4>::reserve(32);
    Unk_0204c114_T<Unk_020f56dc>::reserve(80);
    Unk_0204c114_T<Unk_020f56c8>::reserve(80);
    Unk_0204c114_T<Unk_020f56c4>::reserve(80);
    Unk_0204c114_T<Unk_020f56c0>::reserve(80);
    Unk_0204c114_T<Unk_020f56cc>::reserve(0x180);
    Unk_0204c114_T<Unk_020f56d4>::reserve(0x180);
    Unk_0204c114_T<Unk_020f56d0>::reserve(8);
    unk_B74.reserve(64);
    getUnk_020f5728();
    getUnk_020fc150();
    GX_DispOn();
    GXS_DispOn();
    func_01ffe5a8();
    return TRUE;
}

void Unk_020dd464::vf4(u8 v) {
    if (v != unk_90F) {
        unk_90F = v;
        GX_SetDispSelect(v ? GX_DISP_SELECT_SUB_MAIN : GX_DISP_SELECT_MAIN_SUB);
    }
}

// A filled rectangle on the 3D screen.
void func_0204d804(GXRgb color, int x, int y, int w, int h) {
    if (w == 0 || h == 0) {
        return;
    }
    G3_MaterialColorDiffAmb(color, color, TRUE);
    u16 x0 = (x << 5) - 0x1000;
    u16 y0 = (y - 96) * 43;
    G3_Begin(GX_BEGIN_QUADS);
    u16 y1 = y0 + h * 43;
    G3_Vtx(x0, y1, 1);
    u16 x1 = x0 + (w << 5);
    G3_Vtx(x1, y1, 1);
    G3_Vtx(x1, y0, 1);
    G3_Vtx(x0, y0, 1);
    G3_End();
}


// Stand-in (nothing calls it; the link drops it) for code outside this file's matched functions that loaded
// entries of the tables before vf31..vf38 did. It only fixes the order of the nine zero temporaries in .data
// (0x020dd440..0x020dd460): the compiler sorts each batch of data objects by size with MSL's heapsort, so
// equal-sized items come out in an order set by when each was created; func_0204c04c<T> creates table T's
// temporary when the first function needing it is compiled. The ROM's order (e0 e4 d0 d4 c0 cc d8 c4 dc) comes
// from this creation order (d8 dc e4 c4 e0 cc d0 d4 c0) with this file's other data: the permutation depends on
// every item's size and place, so adding or moving a data item changes which order is needed. The heapsort
// compares sizes only, so the permutation of these slots can be read off one compile and inverted. Where it stands
// matters too: anywhere from the root's section to here it gives .rodata's three vectors (func_0204d574's) the ROM's
// order.
// REVISIT: stand-in. Which original functions created these temporaries first is not known (unused functions of
// this object the link removed, most likely). Try the overlays' callers of the tables' functions; when found,
// replace this and re-check .data 0x020dd440..0x020dd460.
void func_tables_standin(const Unk_020069b8_T<Unk_020f35f0>& a, const Unk_020069b8_T<Unk_020f3604>& b,
                         const Unk_020069b8_T<Unk_020f3600>& c, const Unk_020069b8_T<Unk_020f3610>& d) {
    Unk_0204c114_T<Unk_020f56d8>::Single::getInstance()->func_0204c114(c, 0);
    Unk_0204c114_T<Unk_020f56dc>::Single::getInstance()->func_0204c114(d, 0);
    Unk_0204c114_T<Unk_020f56e4>::Single::getInstance()->func_0204c114(c, 0);
    Unk_0204c114_T<Unk_020f56c4>::Single::getInstance()->func_0204c114(d, 0);
    Unk_0204c114_T<Unk_020f56e0>::Single::getInstance()->func_0204c114(c, 0);
    Unk_0204c114_T<Unk_020f56cc>::Single::getInstance()->func_0204c114(a, 0);
    Unk_0204c114_T<Unk_020f56d0>::Single::getInstance()->func_0204c114(b, 0);
    Unk_0204c114_T<Unk_020f56d4>::Single::getInstance()->func_0204c114(a, 0);
    Unk_0204c114_T<Unk_020f56c0>::Single::getInstance()->func_0204c114(d, 0);
}

void Unk_020dd464::func_0204d574() {
    MtxFx33 rot;
    MTX_Identity33(&rot);
    NNS_G3dGlbSetBaseRot(&rot);
    VecFx32 scale = {FX32_ONE, FX32_ONE, FX32_ONE};
    NNS_G3dGlbSetBaseScale(&scale);
    VecFx32 pos = {0, 0, 0};
    NNS_G3dGlbSetBaseTrans(&pos);
    VecFx32 up = {0, FX32_ONE, 0};
    VecFx32 target = {0, 0, FX32_ONE};
    NNS_G3dGlbLookAt(&pos, &up, &target);
    NNS_G3dGlbOrthoW(FX32_ONE, -0xfff, FX32_ONE, -0xfff, 0, FX32_CONST(100), FX32_ONE);
    NNS_G3dGlbFlushP();
    NNS_G3dGlbFlushP();
    NNS_G3dGeFlushBuffer();
    G3_PushMtx();
    G3_PolygonAttr(GX_LIGHTMASK_NONE, GX_POLYGONMODE_MODULATE, GX_CULL_NONE, 62, 31, 0);
    int y = 20;
    func_0204d804(0x3ff, 7, 2, 1, 24);
    func_0204d804(0x3ff, 249, 2, 1, 24);
    if (unk_784) {
        G3X_ResetListRamOverflow();
    }
    if (unk_785) {
        G3X_ResetLineBufferUnderflow();
    }
    s32 w = unk_770 * 240 / 1900;
    if (w > 240) {
        w = 240;
    }
    func_0204d804(0x3f0, 8, y + 1, w, 4);
    y -= 6;
    if (unk_77C != 0) {
        w = getUnk_020fc150()->unk_00 * 240 / unk_77C;
        func_0204d804(0x701f, 8, y + 1, w, 4);
        y -= 6;
    }
    if (unk_780 != 0) {
        w = getUnk_020fc150()->unk_04 * 240 / unk_780;
        func_0204d804(0x7f00, 8, y + 1, w, 4);
        y -= 6;
    }
    if (unk_778 != 0) {
        w = getUnk_020fc150()->unk_08 * 240 / unk_778;
        func_0204d804(0x1317, 8, y + 1, w, 4);
        y -= 6;
    }
    G3_PopMtx(1);
}

Unk_0203fb84_T<Unk_02057a08_Elem> Unk_02057a08_Elem::func_0204d558() { return unk_14; }

#include <nitro/code32.h>

BOOL Unk_020dd464::vf6(u32 a, const VecFx32* pWorld, int* px, int* py) {
    func_01ff8484((Unk_020538ec*)a, 0);
    return NNS_G3dWorldPosToScrPos(pWorld, px, py) == 0;
}

BOOL Unk_020dd464::vf7(u32 a, int px, int py, VecFx32* pNear, VecFx32* pFar) {
    func_01ff8484((Unk_020538ec*)a, 0);
    return NNS_G3dScrPosToWorldLine(px, py, pNear, pFar) == 0;
}

#include <nitro/codereset.h>

// ======== 0x0204d2a4 .. 0x0204bf70: the resource-loading virtuals ========
// Inlining: a function inlined into another does not get the calls in its own body inlined (func_0204bf70_a in
// func_0204c1d4, func_0204d208/func_0204d138 in func_0204c114, func_0204d050_a/_b/_c in vf32/vf31); that is what
// makes the copies of the small functions (size, capacity, the pointer's members, ...) and keeps strcpy a call.


BOOL Unk_020dd464::vf31(const Unk_020069b8_T<Unk_020f35f0>& k) {
    if (Unk_0204c114_T<Unk_020f56d4>::func_0204d050_a(k)) {
        return TRUE;
    }
    Unk_0204c114_T<Unk_020f56d4>::func_0204d050_b(k);
    char path[256];
    // Through a pointer: strcpy with the literal itself is expanded inline, the ROM calls it.
    // REVISIT: the pointer is only there to keep strcpy a call. The original may have had the directory
    // elsewhere (a constant, a macro, a member) or used another copy function.
    const char* const dir = "graphics/";
    strcpy(path, dir);
    strcat(path, const_cast<Unk_020069b8_T<Unk_020f35f0>&>(k).func_020444e4());
    strcat(path, ".pvs");
    if (data_020f5720->vf1(path)) {
        return TRUE;
    }
    path[strlen(path) - 3] = 0;
    strcat(path, "nsbmd");
    return data_020f5720->vf1(path);
}

BOOL Unk_020dd464::vf32(const Unk_020069b8_T<Unk_020f3604>& k) {
    if (Unk_0204c114_T<Unk_020f56d0>::func_0204d050_a(k)) {
        return TRUE;
    }
    Unk_0204c114_T<Unk_020f56d0>::func_0204d050_b(k);
    char path[256];
    // Through a pointer: strcpy with the literal itself is expanded inline, the ROM calls it.
    // REVISIT: the pointer is only there to keep strcpy a call. The original may have had the directory
    // elsewhere (a constant, a macro, a member) or used another copy function.
    const char* const dir = "graphics/";
    strcpy(path, dir);
    strcat(path, const_cast<Unk_020069b8_T<Unk_020f3604>&>(k).func_020444e4());
    strcat(path, ".nsbca");
    return data_020f5720->vf1(path);
}

void Unk_020dd464::vf33(const Unk_020069b8_T<Unk_020f35f0>& k, BOOL flag) {
    Unk_0204c114_T<Unk_020f56cc>::Single::getInstance()->func_0204c114(k, 0);
    Unk_0204c114_T<Unk_020f56d4>::Single::getInstance()->func_0204c114(k, flag ? true : false);
}

void Unk_020dd464::vf34(const Unk_020069b8_T<Unk_020f3604>& k) {
    Unk_0204c114_T<Unk_020f56d0>::Single::getInstance()->func_0204c114(k, 0);
}

void Unk_020dd464::vf35(const Unk_020069b8_T<Unk_020f35f0>& k) {
    Unk_0204c114_T<Unk_020f56cc>::Handle h = Unk_0204c114_T<Unk_020f56cc>::Single::getInstance()->func_0204c114(k, 0);
    BOOL ok = FALSE;
    if (h.p.ptr != 0 && h.p.ptr->unk_08 != 0) {
        ok = TRUE;
    }
    if (ok) {
        Unk_020598f8* o = static_cast<Unk_020598f8*>(h.p.ptr);
        if (o->unk_6C != 0) {
            Unk_020069b8_T<Unk_020f35f0> n(o->unk_5C.c_str());
            Unk_0204c114_T<Unk_020f56d4>::Single::getInstance()->func_0204c114(n, 0);
        }
        std::vector<Unk_020069b8_T<Unk_020f35f0> >& v = o->unk_20;
        u32 cnt = v.size();
        for (u32 i = 0; i < cnt; i++) {
            Unk_0204c114_T<Unk_020f56d4>::Single::getInstance()->func_0204c114(v[i], 0);
        }
        h.func_0204c9d0_a();
    }
}

void Unk_020dd464::vf36(const Unk_020069b8_T<Unk_020f3600>& k, BOOL flag) {
    if (flag) {
        Unk_0204c114_T<Unk_020f56e0>::Single::getInstance()->func_0204c114(k, 0);
    }
    Unk_0204c114_T<Unk_020f56d8>::Single::getInstance()->func_0204c114(k, 0);
    Unk_0204c114_T<Unk_020f56e4>::Single::getInstance()->func_0204c114(k, 0);
}

void Unk_020dd464::vf37(const Unk_020069b8_T<Unk_020f3610>& k) {
    Unk_0204c114_T<Unk_020f56dc>::Single::getInstance()->func_0204c114(k, 0);
}

// ======== 0x0204bde8 .. 0x0204ab30 ========

void Unk_020dd464::vf38(const Unk_020069b8_T<Unk_020f3610>& k) {
    Unk_0204c114_T<Unk_020f56c4>::Single::getInstance()->func_0204c114(k, 0);
    Unk_0204c114_T<Unk_020f56c0>::Single::getInstance()->func_0204c114(k, 0);
}

void Unk_020dd464::vf39(const Unk_020069b8_T<Unk_020f35f0>& k) {
    Unk_0204c114_T<Unk_020f56cc>::Handle h = Unk_0204c114_T<Unk_020f56cc>::Single::getInstance()->func_0204c114(k, 0);
    BOOL ok = FALSE;
    Unk_020598f8* o = static_cast<Unk_020598f8*>(h.p.ptr);
    if (o != 0 && o->unk_08 != 0) {
        ok = TRUE;
    }
    if (ok) {
        if (o->unk_6C != 0) {
            Unk_020069b8_T<Unk_020f35f0> n(o->unk_5C.c_str());
            Unk_0204c114_T<Unk_020f56d4>::func_0204d050_b(n);
        }
        std::vector<Unk_020069b8_T<Unk_020f35f0> >& v = o->unk_20;
        u32 cnt = v.size();
        for (u32 i = 0; i < cnt; i++) {
            Unk_0204c114_T<Unk_020f56d4>::func_0204d050_b(v[i]);
        }
        h.func_0204c9d0_a();
    }
    Unk_0204c114_T<Unk_020f56d4>::func_0204d050_b(k);
    Unk_0204c114_T<Unk_020f56cc>::func_0204d050_b(k);
}

void Unk_020dd464::vf40() {
    Unk_0204c114_T<Unk_020f56d4>::func_releaseAll();
    Unk_0204c114_T<Unk_020f56cc>::func_releaseAll();
}

void Unk_020dd464::vf41(const Unk_020069b8_T<Unk_020f3604>& k) {
    Unk_0204c114_T<Unk_020f56d0>::func_0204d050_b(k);
}

void Unk_020dd464::vf42() {
    Unk_0204c114_T<Unk_020f56d0>::func_releaseAll();
}

void Unk_020dd464::vf43() {
    vf44();
    Unk_0204c114_T<Unk_020f56dc>::func_releaseAll();
    Unk_0204c114_T<Unk_020f56c8>::func_releaseAll();
    Unk_0204c114_T<Unk_020f56c4>::func_releaseAll();
    Unk_0204c114_T<Unk_020f56c0>::func_releaseAll();
}

void Unk_020dd464::vf44() {
    Unk_0204c114_T<Unk_020f56e0>::func_releaseAll();
    Unk_0204c114_T<Unk_020f56d8>::func_releaseAll();
    Unk_0204c114_T<Unk_020f56e4>::func_releaseAll();
}

void Unk_020dd464::vf9(const Unk_020dd464_7B8* c) {
    G3X_SetClearColor(GX_RGB(c->unk_00 / 0x84, c->unk_04 / 0x84, c->unk_08 / 0x84), c->unk_0C * 31 / 0x1000, 0x7fff,
                      63, FALSE);
}

void Unk_020dd464::func_0204ae7c(u32 x) {
    for (u32* p = &*unk_018.begin(); p != &*unk_018.end(); p++) {
        if (*p == x) {
            return;
        }
    }
    unk_018.push_back(x);
}

void Unk_020dd464::func_0204ae04(u32 x) {
    for (u32* p = &*unk_024.begin(); p != &*unk_024.end(); p++) {
        if (*p == x) {
            return;
        }
    }
    unk_024.push_back(x);
}

void Unk_020dd464::vf52(const Unk_020069b8_T<Unk_020f35f0>& k, int b) {
    Unk_020dd464_B74 h = Unk_0204c114_T<Unk_020f56d4>::Single::getInstance()->func_0204c114(k, 0);
    Unk_0204ce98_T<Unk_020f35f0>* o = h.p.ptr;
    if (o != 0 && o != 0 && o->unk_08 != 0) {
        unk_B74.push_back(h);
        func_020548b4(o);
        if (b == 0) {
            func_02053e08(o);
        }
    }
}

void Unk_020dd464::vf53() {
    u32 n = unk_B74.size();
    for (u32 i = 0; i < n; i++) {
        func_020548cc(unk_B74[i].p);
    }
    unk_B74.clear();
}

Unk_02077d68* Unk_020dd464::func_0204ac04(int a, int i) {
    if (a != 0) {
        return unk_5EC[i];
    }
    return unk_5DC[i];
}

Unk_0207841c* Unk_020dd464::func_0204abf0(int i) {
    return &unk_294[i];
}

Unk_0207841c* Unk_020dd464::func_0204abe0(int i) {
    return &unk_06C[i];
}

Unk_0207a648* Unk_020dd464::func_0204abd0(int i) {
    return &unk_710[i];
}

// ======== ITCM (0x01ff842c .. 0x01ff9748) ========
// vf10 (vtable slot 10), 0x01ff8484 (projection and camera, ARM), the frame code 0x01ff897c (ARM), the HBlank handler
// 0x01ff95a0 and std::sort's copy 0x01ff95f4 (instantiated here, so in .itcm, Thumb). The functions before
// 0x01ff842c (0x01ff831c, NitroMain's VBlank handler, and its DMA callback) are another object's. Where the block
// stands decides where the inline functions' copies it shares with .text code go: a copy is in the section of the
// first function that needs it and comes after the last one: anywhere from vf34 to here, the copies the frame
// code shares with .text code (Unk_020069b8_T<Unk_020f35f0>'s, Unk_020dd5b8's destructor) are .text ones placed
// after func_0204ab30 and vf80, as in the ROM. See docs/2026-12-01_func_01ff8484.md.
#include <nitro/itcm_begin.h>

// The HBlank handler (vf2 sets it): the palette transfers due at or before this line.
extern "C" void func_01ff95a0(void) {
    int line = GX_GetVCount();
    if (line < 192) {
        for (u32 i = 0; i < 3; i++) {
            Unk_027e04b0& e = data_027e04b0[i];
            if (line >= e.unk_00 && e.unk_14 == 0) {
                MIi_CpuCopy16(e.unk_04, e.unk_08, e.unk_10);
                e.unk_14 = 1;
            }
        }
    }
    OS_SetIrqCheckFlag(OS_IE_H_BLANK);
}

// The end of the frame: each of unk_018 and unk_024 passed on and emptied (as inline functions: written in
// the frame code, the vectors' clear() temporaries get other stack slots).
// REVISIT: the helpers exist only for the stack layout. The original may have had a member function or a
// shared helper of the vector type here.
static inline void Unk_flush018(Unk_020dd464* m) {
    if (m->unk_018.size() != 0) {
        for (u32* q = &*m->unk_018.begin(); q != &*m->unk_018.end(); q++) {
            func_0207ebf8(*q);
        }
        m->unk_018.clear();
    }
}
static inline void Unk_flush024(Unk_020dd464* m) {
    if (m->unk_024.size() != 0) {
        for (u32* q = &*m->unk_024.begin(); q != &*m->unk_024.end(); q++) {
            func_02089010(*q);
        }
        m->unk_024.clear();
    }
}

#include <nitro/code32.h>

// The frame: 3D state, then each layer of data_020f5724 with its camera and viewport and its objects by type,
// the 2D objects sorted, then the buffers swapped and the blends and the capture set for the next frame.
void Unk_020dd464::func_01ff897c() {
    G3X_AlphaTest(FALSE, 0);
    G3X_AlphaBlend(TRUE);
    G3X_EdgeMarking(FALSE);
    G3X_Reset();
    G3X_SetFog(unk_8A4, GX_FOGBLEND_COLOR_ALPHA, (GXFogSlope)unk_89C, unk_8A0);
    NNS_G3dGlbFlushP();
    if (!unk_04) {
        unk_010++;
    }
    data_027e049c = unk_05;
    func_01ffe5a8();
    if (unk_768) {
        func_0204d574();
    }
    if (data_020f5724 == 0) {
        data_020f5724 = new Unk_020f5724();
    }
    Unk_020f5724* p = data_020f5724;
    for (std::vector<Unk_020f5724_00>::iterator it = p->unk_00.begin(); it != p->unk_00.end(); it++) {
        Unk_02057d90* layer = it->unk_00;
        if (!layer->unk_2C) {
            continue;
        }
        unk_008 = (u32)layer->unk_28.ptr;
        if (unk_008) {
            func_01ff8484((Unk_020538ec*)unk_008, layer);
        }
        NNS_G3dGlb.prmViewPort = layer->unk_14 | (layer->unk_18 << 8) | (layer->unk_1C << 16) | (layer->unk_20 << 24);
        Unk_02057a08_Elem** arr = func_02057a0c(layer);
        u32 n = func_02057a08(layer);
        for (u32 i = 0; i < n; i++) {
            Unk_02057a08_Elem* e = arr[i];
            if (e == 0 || e->unk_04 != 3 || e->unk_10) {
                continue;
            }
            Unk_02047bfc* e3 = (Unk_02047bfc*)e;
            if (e3->unk_6D_5 != 1) {
                continue;
            }
            if (e->unk_0C) {
                u32 bg = e3->unk_34;
                if (bg <= 3) {
                    u32 planes = GX_GetVisiblePlane();
                    u32 bit = 1 << bg;
                    if (planes & bit) {
                        GX_SetVisiblePlane(planes & ~bit);
                    }
                } else {
                    u32 planes = GXS_GetVisiblePlane();
                    u32 bit = 1 << (bg - 4);
                    if (planes & bit) {
                        GXS_SetVisiblePlane(planes & ~bit);
                    }
                }
                if (!e3->unk_6D_7) {
                    delete e->unk_0C;
                    e->unk_0C = 0;
                } else if (e->unk_0C) {
                    func_0208953c((Unk_02089b20*)e->unk_0C);
                }
            }
            e3->unk_6D_5 = e->unk_10;
        }
        for (u32 i = 0; i < n; i++) {
            Unk_02057a08_Elem* e = arr[i];
            if (e == 0) {
                continue;
            }
            if (e->unk_10) {
                u32 type = e->unk_04;
                if (type == 1 && unk_748 != 7) {
                    int done = 0;
                    BOOL first = ((Unk_02046f04*)e)->unk_86_5;
                    Unk_02057a08_Elem* c = e;
                    while (c != 0 && done == 0) {
                        Unk_02046f04* e1 = (Unk_02046f04*)c;
                        Unk_020738a0* obj = e1->unk_0C;
                        if (obj != 0 && obj->unk_08 != e1->unk_1C.id) {
                            delete (Unk_020dd5b8*)obj;
                            obj = 0;
                        }
                        if (obj == 0) {
                            obj = new (data_020fbf64) Unk_020738a0(e1->unk_1C, e1);
                            e1->unk_0C = obj;
                        }
                        if (c->unk_10) {
                            done = func_01ffa9b4(obj, unk_010, unk_008, !first);
                        }
                        first = FALSE;
                        c = c->func_0204d558();
                    }
                } else if (type == 4 && unk_748 != 7) {
                    if (((Unk_02057a08_E4*)e)->unk_34) {
                        unk_060[0] = (u32)e;
                        func_01ffb7c0(unk_010, &((Unk_020538ec*)unk_008)->unk_28, &unk_060);
                    } else {
                        // REVISIT: unk_03C is a vector<u32> holding element pointers, and the pun gives the
                        // ROM's code (the element is stored, then passed by address). Its real element type is
                        // probably a pointer; see the std::vector<u32> stand-in in unk_02046e5c.h.
                        unk_03C.push_back(*(u32*)&e);
                    }
                } else if (type == 2) {
                    Unk_02070894* o = (Unk_02070894*)e;
                    if (o->unk_4A == 0) {
                        unk_054.push_back(o);
                    } else {
                        unk_048.push_back(o);
                    }
                } else if (type == 3) {
                    Unk_02047bfc* e3 = (Unk_02047bfc*)e;
                    if (e3->unk_6D_7) {
                        Unk_02089b20* q = (Unk_02089b20*)e3->unk_0C;
                        if (q == 0) {
                            if (!e3->unk_6D_2) {
                                continue;
                            }
                            q = new (data_020ff9b0) Unk_02089b20(e3->unk_38, e3, 0);
                            e3->unk_0C = (Unk_02080778*)q;
                        }
                        func_02089244(q);
                    } else {
                        Unk_02080778* q = e3->unk_0C;
                        if (q == 0) {
                            if (!e3->unk_6D_2) {
                                continue;
                            }
                            q = new (data_020fc3b4) Unk_02080778(e3->unk_38, e3);
                            e3->unk_0C = q;
                        }
                        func_0207f000(q);
                    }
                }
            } else if (e->unk_04 == 2) {
                Unk_02084368* q = ((Unk_02070894*)e)->unk_0C;
                if (q != 0 && q->unk_38 != -1) {
                    func_02083018(q);
                }
            }
        }
        if (unk_048.size() != 0 || unk_054.size() != 0) {
            std::sort(unk_048.begin(), unk_048.end());
            for (int k = 0; k < 2; k++) {
                std::vector<Unk_020dd464_48>& v = k == 0 ? unk_048 : unk_054;
                u32 m = v.size();
                for (int j = 0; j < m; j++) {
                    func_01ffd97c(v[j].unk_00->getUnk0C());
                }
            }
            unk_048.clear();
            unk_054.clear();
        }
        if (unk_008 && unk_03C.size() != 0) {
            func_01ffb7c0(unk_010, &((Unk_020538ec*)unk_008)->unk_28, &unk_03C);
            unk_03C.clear();
        }
    }
    func_020696e8();
    for (u32 i = 0; i < 8; i++) {
        if (unk_87C[i]) {
            func_01ffd97c(unk_87C[i]->unk_0C);
        }
    }
    func_02049140();
    if (func_0207cd60(getUnk_020fc1b4())) {
        func_0207cd60(getUnk_020fc1b4());
    }
    unk_784 = G3X_IsListRamOverflow() != 0;
    unk_785 = G3X_IsLineBufferUnderflow() != 0;
    if (unk_785) {
        unk_788 = 0;
    } else {
        unk_788++;
    }
    if (unk_788 > 60) {
        unk_788 = 60;
    }
    G3_SwapBuffers(unk_00C ? GX_SORTMODE_MANUAL : GX_SORTMODE_AUTO, GX_BUFFERMODE_W);
    unk_770 = G3X_GetPolygonListRamCount();
    unk_774 = G3X_GetVtxListRamCount();
    OS_WaitVBlankIntr();
    func_01ffc744(getUnk_020fc150());
    func_020689e8();
    func_02067a7c();
    if (unk_7B4) {
        GX_SetCapture(GX_CAPTURE_SIZE_256x192, GX_CAPTURE_MODE_AB, GX_CAPTURE_SRCA_2D3D, GX_CAPTURE_SRCB_VRAM_0x00000,
                      GX_CAPTURE_DEST_VRAM_C_0x00000, unk_7B5, unk_7B6);
    }
    if (unk_8A8[0].unk_10) {
        G2_SetBlendAlpha(unk_8A8[0].unk_00, unk_8A8[0].unk_04, unk_8A8[0].unk_08, unk_8A8[0].unk_0C);
    }
    if (unk_8A8[1].unk_10) {
        G2S_SetBlendAlpha(unk_8A8[1].unk_00, unk_8A8[1].unk_04, unk_8A8[1].unk_08, unk_8A8[1].unk_0C);
    }
    if (unk_8A8[0].unk_11) {
        G2_SetBlendBrightness(unk_8A8[0].unk_00, unk_8A8[0].unk_04);
    }
    if (unk_8A8[1].unk_11) {
        G2S_SetBlendBrightness(unk_8A8[1].unk_00, unk_8A8[1].unk_04);
    }
    unk_8A8[0].unk_10 = 0;
    unk_8A8[1].unk_10 = 0;
    unk_8A8[0].unk_11 = 0;
    unk_8A8[1].unk_11 = 0;
    if (unk_900) {
        func_02048714();
    }
    if (unk_904[0]) {
        func_02091624(unk_904[0]);
    }
    if (unk_904[1]) {
        func_02091624(unk_904[1]);
    }
    func_0207cd10(getUnk_020fc1b4());
    Unk_flush018(this);
    Unk_flush024(this);
    func_01ffe380(unk_90E);
}

#include <nitro/codereset.h>

// REVISIT: these two helpers are shaped to reproduce the ROM's code (the radians step separate, so the sine's and
// the cosine's copies each test the sign). The original probably had a game or SDK macro for degrees to an index.
// An angle in fx32 radians as an FX_SinIdx/FX_CosIdx index (0x6488: 2 pi).
static inline int Unk_radToIdx(fx32 rad) {
    BOOL neg = rad < 0;
    if (neg) {
        rad = -rad;
    }
    rad = FX_ModS32(rad, 0x6488);
    if (neg) {
        rad = 0x6488 - rad;
    }
    return rad * 0xffff / 0x6488;
}

// An angle in fx32 degrees (0x47: pi / 180).
static inline int Unk_degToIdx(fx32 deg) {
    fx32 rad = (fx32)(((fx64)deg * 0x47 + 0x800) >> 12);
    return Unk_radToIdx(rad);
}

struct Unk_01ffff28 {
    MtxFx43 m;
    Unk_01ffff28() {}
};

#include <nitro/code32.h>

void Unk_020dd464::func_01ff8484(Unk_020538ec* c, Unk_02057d90* v) {
    NNS_G3dGlbPerspectiveW(c->unk_5C, c->unk_60, c->unk_04, c->unk_08, c->unk_0C, FX32_ONE);
    MtxFx43 m;
    MI_CpuCopyFast(&c->unk_28, &m, sizeof(MtxFx43));
    if (unk_05) {
        static bool s_init;
        static Unk_01ffff28 s_mirror;
        if (!s_init) {
            MTX_Identity43(&s_mirror.m);
            s_mirror.m._00 = FX_Mul(s_mirror.m._00, -0xfff);
            s_mirror.m._01 = FX_Mul(s_mirror.m._01, -0xfff);
            s_mirror.m._02 = FX_Mul(s_mirror.m._02, -0xfff);
            s_init = true;
        }
        MTX_Concat43(&m, &s_mirror.m, &m);
    }
    const VecFx32* pos = (const VecFx32*)&m._30;
    const VecFx32* up = (const VecFx32*)&m._10;
    VecFx32 target = {m._30 + m._20, m._31 + m._21, m._32 + m._22};
    // REVISIT: the cast through u32 only makes the compiler reload target, as the ROM does; what the original wrote
    // is not known (a macro or function taking the address as an integer?). docs/tests/lookat_target_reload.cpp
    // has the shapes tried.
    NNS_G3dGlbLookAt(pos, up, (const VecFx32*)(u32)&target);
    if (v == 0) {
        return;
    }
    s32 half = c->unk_58 / 2;
    fx32 dy = v->unk_20 - v->unk_18;
    fx32 dx = v->unk_1C - v->unk_14;
    fx32 t = FX_Mul(dy == 0 ? 0 : FX_Div(dx, dy), half);
    MtxFx43 r;
    VecFx32 w[2];
    w[0].x = FX32_ONE;
    w[0].y = 0;
    w[0].z = 0;
    MTX_RotY43(&r, FX_SinIdx(Unk_degToIdx(t)), FX_CosIdx(Unk_degToIdx(t)));
    MTX_MultVec43(&w[0], &r, &w[0]);
    w[1].x = -0xfff;
    w[1].y = 0;
    w[1].z = 0;
    MTX_RotY43(&r, FX_SinIdx(Unk_degToIdx(-t)), FX_CosIdx(Unk_degToIdx(-t)));
    MTX_MultVec43(&w[1], &r, &w[1]);
    MI_CpuCopyFast(&c->unk_28, &r, sizeof(MtxFx43));
    r._30 = 0;
    r._31 = 0;
    r._32 = 0;
    int i;
    VecFx32* p;
    for (i = 0, p = w; i < 2; i++, p++) {
        MTX_MultVec43(p, &r, p);
        c->unk_10[i] = *p;
    }
}

#include <nitro/codereset.h>

void Unk_020dd464::vf10(int i, const VecFx32* a, const Unk_020dd464_7B8* b) {
    NNS_G3dGlbLightVector((GXLightId)i, (fx16)a->x, (fx16)a->y, (fx16)a->z);
    NNS_G3dGlbLightColor((GXLightId)i, GX_RGB(b->unk_00 / 0x84, b->unk_04 / 0x84, b->unk_08 / 0x84));
}

#include <nitro/itcm_end.h>

void Unk_020dd464::func_0204ab30() {
    if (data_020f5724 == 0) {
        data_020f5724 = new Unk_020f5724();
    }
    Unk_020f5724* p = data_020f5724;
    for (std::vector<Unk_020f5724_00>::iterator it = p->unk_00.begin(); it != p->unk_00.end(); it++) {
        Unk_02057d90* q = it->unk_00;
        Unk_02057a08_Elem** arr = func_02057a0c(q);
        u32 n = func_02057a08(q);
        for (u32 i = 0; i < n; i++) {
            Unk_02057a08_Elem* e = arr[i];
            if (e != 0) {
                delete e->unk_0C;
                e->unk_0C = 0;
            }
        }
    }
}

// ======== 0x02049d30 .. 0x02049744 ========

void Unk_020dd464::vf2(int mode) {
    if (unk_748 == mode) {
        return;
    }
    func_02077290(1);
    OS_WaitVBlankIntr();
    vf53();
    func_0204ab30();
    int subPlanes = GX_PLANEMASK_BG1 | GX_PLANEMASK_OBJ;
    GX_SetVisiblePlane(0);
    GXS_SetVisiblePlane(0);
    GX_DisableBankForLCDC();
    GX_DisableBankForTexPltt();
    GX_DisableBankForTex();
    GX_DisableBankForBG();
    GX_DisableBankForOBJ();
    GX_DisableBankForBGExtPltt();
    GX_DisableBankForOBJExtPltt();
    GX_DisableBankForSubBG();
    GX_DisableBankForSubOBJ();
    GX_DisableBankForSubBGExtPltt();
    GX_DisableBankForSubOBJExtPltt();
    delete[] unk_74C;
    delete[] unk_750;
    unk_74C = 0;
    unk_750 = 0;
    for (int i = 0; i < 4; i++) {
        unk_5DC[i] = unk_5EC[i] = 0;
    }
    for (int i = 0; i < 6; i++) {
        func_02077944(&unk_4BC[i]);
        func_02077d18(&unk_4BC[i]);
    }
    func_020783d4(&unk_06C[0]);
    func_020783d4(&unk_06C[1]);
    func_020783d4(&unk_294[0]);
    func_020783d4(&unk_294[1]);
    func_0207a5f0(&unk_710[0]);
    func_0207a5f0(&unk_710[1]);
    delete[] unk_8E8;
    delete[] unk_8EC;
    unk_8E8 = 0;
    unk_8EC = 0;
    delete unk_904[0];
    delete unk_904[1];
    unk_904[0] = 0;
    unk_904[1] = 0;

    int mainChar = 0;
    int subChar = 0;
    int mainBgSize = 0x7000;
    int subBgSize = 0x8000;
    int mainObjSize = 0x4000;
    int subObjSize = 0x4000;
    BOOL flag = FALSE;
    GXBGScrSizeText scrSize[2][4];
    GXBGScrBase scrBase[2][4];
    unk_77C = 0x80000;
    unk_780 = 0x20000;
    unk_778 = 0x10000;
    unk_90E = 0;
    unk_788 = 60;
    unk_90C = 0;
    unk_90D = 0;
    unk_8E6[0] = 0;
    unk_8E6[1] = 0;
    unk_8E4[0] = 0;
    unk_8E4[1] = 0;
    unk_7B4 = 0;
    scrSize[0][1] = (GXBGScrSizeText)0;
    scrSize[0][2] = (GXBGScrSizeText)1;
    scrSize[0][3] = (GXBGScrSizeText)1;
    scrBase[0][1] = (GXBGScrBase)16;
    scrBase[0][2] = (GXBGScrBase)17;
    scrBase[0][3] = (GXBGScrBase)19;
    scrSize[1][0] = (GXBGScrSizeText)1;
    scrSize[1][1] = (GXBGScrSizeText)0;
    scrSize[1][2] = (GXBGScrSizeText)1;
    scrSize[1][3] = (GXBGScrSizeText)1;
    scrBase[1][0] = (GXBGScrBase)16;
    scrBase[1][1] = (GXBGScrBase)18;
    scrBase[1][2] = (GXBGScrBase)19;
    scrBase[1][3] = (GXBGScrBase)21;
    G2_SetBG1Priority(0);
    G2_SetBG2Priority(1);
    G2_SetBG0Priority(2);
    G2_SetBG3Priority(3);
    G2S_SetBG0Priority(1);
    G2S_SetBG1Priority(0);
    G2S_SetBG2Priority(2);
    G2S_SetBG3Priority(3);

    if (mode == 7) {
        GX_SetBankForLCDC(GX_VRAM_LCDC_A | GX_VRAM_LCDC_B);
        GX_SetBankForSubOBJ(GX_VRAM_SUB_OBJ_128_D);
        GX_SetBankForSubBG(GX_VRAM_SUB_BG_128_C);
        mainObjSize = 0;
        unk_77C = unk_780 = unk_778 = 0;
        mainBgSize = 0;
        subObjSize = 0x10000;
        subBgSize = 0x10000;
        MI_CpuClearFast((void*)HW_LCDC_VRAM_A, 0x40000);
    } else if (mode == 1) {
        GX_SetBankForTex(GX_VRAM_TEX_012_ABC);
        GX_SetBankForTexPltt(GX_VRAM_TEXPLTT_0123_E);
        GX_SetGraphicsMode(GX_DISPMODE_GRAPHICS, GX_BGMODE_0, GX_BG0_AS_3D);
        GX_SetBankForBG(GX_VRAM_BG_16_F);
        GX_SetBankForOBJ(GX_VRAM_OBJ_16_G);
        GX_SetBankForBGExtPltt(GX_VRAM_BGEXTPLTT_NONE);
        GX_SetBankForSubBG(GX_VRAM_SUB_BG_48_HI);
        GX_SetBankForSubBGExtPltt(GX_VRAM_SUB_BGEXTPLTT_NONE);
        GX_SetBankForSubOBJ(GX_VRAM_SUB_OBJ_128_D);
        GXS_SetGraphicsMode(GX_BGMODE_0);
        G2S_SetBG0Priority(2);
        G2S_SetBG2Priority(1);
        unk_77C = 0x60000;
        subObjSize = 0x20000;
        unk_780 = 0x20000;
        unk_778 = 0x10000;
        mainBgSize = 0x3000;
        mainObjSize = 0x4000;
        subBgSize = 0x2000;
        subChar = 0;
        unk_8E4[0] = 0;
        scrSize[0][1] = (GXBGScrSizeText)0;
        scrSize[0][2] = (GXBGScrSizeText)0;
        scrSize[0][3] = (GXBGScrSizeText)0;
        scrBase[0][1] = (GXBGScrBase)6;
        scrBase[0][2] = (GXBGScrBase)7;
        scrBase[0][3] = (GXBGScrBase)7;
        unk_90C = 1;
        scrSize[1][0] = (GXBGScrSizeText)0;
        scrSize[1][1] = (GXBGScrSizeText)0;
        scrSize[1][2] = (GXBGScrSizeText)1;
        scrSize[1][3] = (GXBGScrSizeText)0;
        scrBase[1][0] = (GXBGScrBase)4;
        scrBase[1][1] = (GXBGScrBase)5;
        scrBase[1][2] = (GXBGScrBase)6;
        scrBase[1][3] = (GXBGScrBase)6;
        subPlanes &= ~GX_PLANEMASK_BG3;
    } else if (mode == 2) {
        GX_SetBankForTex(GX_VRAM_TEX_012_ABC);
        GX_SetBankForTexPltt(GX_VRAM_TEXPLTT_0123_E);
        GX_SetBankForBG(GX_VRAM_BG_16_F);
        GX_SetBankForOBJ(GX_VRAM_OBJ_16_G);
        GX_SetBankForBGExtPltt(GX_VRAM_BGEXTPLTT_NONE);
        GX_SetBankForSubBG(GX_VRAM_SUB_BG_48_HI);
        GX_SetBankForSubBGExtPltt(GX_VRAM_SUB_BGEXTPLTT_NONE);
        GX_SetBankForSubOBJ(GX_VRAM_SUB_OBJ_128_D);
        GX_SetGraphicsMode(GX_DISPMODE_GRAPHICS, GX_BGMODE_0, GX_BG0_AS_3D);
        GXS_SetGraphicsMode(GX_BGMODE_0);
        G2_SetBG0Priority(2);
        G2_SetBG1Priority(0);
        G2_SetBG2Priority(1);
        OS_WaitVBlankIntr();
        unk_77C = 0x60000;
        subObjSize = 0x20000;
        unk_780 = 0x20000;
        unk_778 = 0x10000;
        mainBgSize = 0x3000;
        mainObjSize = 0x4000;
        subBgSize = 0x1800;
        subChar = 0;
        unk_8E4[0] = 0;
        scrSize[0][1] = (GXBGScrSizeText)0;
        scrSize[0][2] = (GXBGScrSizeText)0;
        scrSize[0][3] = (GXBGScrSizeText)0;
        scrBase[0][1] = (GXBGScrBase)6;
        scrBase[0][2] = (GXBGScrBase)7;
        scrBase[0][3] = (GXBGScrBase)7;
        unk_90C = 1;
        scrSize[1][0] = (GXBGScrSizeText)1;
        scrSize[1][1] = (GXBGScrSizeText)0;
        scrSize[1][2] = (GXBGScrSizeText)1;
        scrSize[1][3] = (GXBGScrSizeText)0;
        scrBase[1][0] = (GXBGScrBase)3;
        scrBase[1][1] = (GXBGScrBase)4;
        scrBase[1][2] = (GXBGScrBase)5;
        scrBase[1][3] = (GXBGScrBase)6;
    } else if (mode == 3) {
        GX_SetBankForTex(GX_VRAM_TEX_01_AB);
        GX_SetBankForTexPltt(GX_VRAM_TEXPLTT_0123_E);
        GX_SetGraphicsMode(GX_DISPMODE_GRAPHICS, GX_BGMODE_5, GX_BG0_AS_3D);
        GX_SetBankForBG(GX_VRAM_BG_16_F);
        GX_SetBankForOBJ(GX_VRAM_OBJ_16_G);
        GX_SetBankForBGExtPltt(GX_VRAM_BGEXTPLTT_NONE);
        GX_SetBankForSubBGExtPltt(GX_VRAM_SUB_BGEXTPLTT_0123_H);
        GX_SetBankForSubOBJ(GX_VRAM_SUB_OBJ_128_D);
        GX_SetBankForSubBG(GX_VRAM_SUB_BG_128_C);
        GXS_SetGraphicsMode(GX_BGMODE_5);
        scrSize[1][0] = (GXBGScrSizeText)1;
        scrSize[1][1] = (GXBGScrSizeText)1;
        scrSize[1][2] = (GXBGScrSizeText)1;
        scrSize[1][3] = (GXBGScrSizeText)1;
        scrBase[1][0] = (GXBGScrBase)24;
        scrBase[1][1] = (GXBGScrBase)26;
        scrBase[1][2] = (GXBGScrBase)28;
        scrBase[1][3] = (GXBGScrBase)30;
        scrSize[0][1] = (GXBGScrSizeText)1;
        unk_8E4[0] = 1;
        scrBase[0][1] = (GXBGScrBase)6;
        scrBase[0][2] = (GXBGScrBase)6;
        scrBase[0][3] = (GXBGScrBase)6;
        subChar = 7;
        unk_8E6[1] = 1;
        unk_8E4[0] = 1;
        unk_8E4[1] = 1;
        unk_77C = 0x40000;
        unk_780 = 0x10000;
        unk_778 = 0x10000;
        mainBgSize = 0x3000;
        mainObjSize = 0x4000;
        subBgSize = 0x4000;
        subObjSize = 0x20000;
    } else if (mode == 4) {
        GX_SetBankForTex(GX_VRAM_TEX_NONE);
        GX_SetBankForTexPltt(GX_VRAM_TEXPLTT_0_F);
        GX_SetGraphicsMode(GX_DISPMODE_GRAPHICS, GX_BGMODE_5, GX_BG0_AS_3D);
        GX_SetBankForBG(GX_VRAM_BG_128_B);
        GX_SetBankForOBJ(GX_VRAM_OBJ_128_A);
        GX_SetBankForBGExtPltt(GX_VRAM_BGEXTPLTT_0123_E);
        GX_SetBankForSubBGExtPltt(GX_VRAM_SUB_BGEXTPLTT_0123_H);
        GX_SetBankForSubOBJ(GX_VRAM_SUB_OBJ_128_D);
        GX_SetBankForSubBG(GX_VRAM_SUB_BG_128_C);
        GXS_SetGraphicsMode(GX_BGMODE_5);
        scrSize[1][0] = (GXBGScrSizeText)1;
        scrSize[1][1] = (GXBGScrSizeText)1;
        scrSize[1][2] = (GXBGScrSizeText)1;
        scrSize[1][3] = (GXBGScrSizeText)1;
        scrBase[1][0] = (GXBGScrBase)24;
        scrBase[1][1] = (GXBGScrBase)26;
        scrBase[1][2] = (GXBGScrBase)28;
        scrBase[1][3] = (GXBGScrBase)30;
        scrSize[0][0] = (GXBGScrSizeText)1;
        scrSize[0][1] = (GXBGScrSizeText)1;
        scrSize[0][2] = (GXBGScrSizeText)1;
        scrSize[0][3] = (GXBGScrSizeText)1;
        scrBase[0][0] = (GXBGScrBase)24;
        scrBase[0][1] = (GXBGScrBase)26;
        scrBase[0][2] = (GXBGScrBase)28;
        scrBase[0][3] = (GXBGScrBase)30;
        subChar = 7;
        mainChar = 7;
        unk_90E = 1;
        unk_8E6[0] = 1;
        unk_8E6[1] = 1;
        unk_8E4[0] = 1;
        unk_8E4[1] = 1;
        unk_77C = 0;
        unk_780 = 0;
        unk_778 = 0x8000;
        mainBgSize = 0x4000;
        mainObjSize = 0x20000;
        subBgSize = mainBgSize;
        subObjSize = mainObjSize;
    } else if (mode == 5) {
        GX_SetBankForTex(GX_VRAM_TEX_01_AB);
        GX_SetBankForTexPltt(GX_VRAM_TEXPLTT_0123_E);
        GX_SetGraphicsMode(GX_DISPMODE_GRAPHICS, GX_BGMODE_5, GX_BG0_AS_3D);
        GX_SetBankForBG(GX_VRAM_BG_NONE);
        GX_SetBankForOBJ(GX_VRAM_OBJ_32_FG);
        GX_SetBankForBGExtPltt(GX_VRAM_BGEXTPLTT_NONE);
        GX_SetBankForSubBGExtPltt(GX_VRAM_SUB_BGEXTPLTT_0123_H);
        GX_SetBankForSubOBJ(GX_VRAM_SUB_OBJ_128_D);
        GX_SetBankForSubBG(GX_VRAM_SUB_BG_128_C);
        GXS_SetGraphicsMode(GX_BGMODE_5);
        scrSize[1][0] = (GXBGScrSizeText)1;
        scrSize[1][1] = (GXBGScrSizeText)1;
        scrSize[1][2] = (GXBGScrSizeText)1;
        scrSize[1][3] = (GXBGScrSizeText)1;
        scrBase[1][0] = (GXBGScrBase)24;
        scrBase[1][1] = (GXBGScrBase)26;
        scrBase[1][2] = (GXBGScrBase)28;
        scrBase[1][3] = (GXBGScrBase)30;
        scrSize[0][1] = (GXBGScrSizeText)1;
        subChar = 7;
        unk_8E6[1] = 1;
        unk_8E4[0] = 1;
        unk_8E4[1] = 1;
        unk_77C = 0x40000;
        unk_780 = 0x10000;
        unk_778 = 0x10000;
        mainBgSize = 0;
        mainObjSize = 0x8000;
        subBgSize = 0x4000;
        subObjSize = 0x20000;
    } else if (mode == 6) {
        GX_SetBankForTex(GX_VRAM_TEX_01_AB);
        GX_SetBankForTexPltt(GX_VRAM_TEXPLTT_0_F);
        GX_SetGraphicsMode(GX_DISPMODE_GRAPHICS, GX_BGMODE_0, GX_BG0_AS_3D);
        GX_SetBankForBG(GX_VRAM_BG_64_E);
        GX_SetBankForOBJ(GX_VRAM_OBJ_16_G);
        GX_SetBankForBGExtPltt(GX_VRAM_BGEXTPLTT_NONE);
        GX_SetBankForSubBGExtPltt(GX_VRAM_SUB_BGEXTPLTT_NONE);
        GX_SetBankForSubOBJ(GX_VRAM_SUB_OBJ_128_D);
        GX_SetBankForSubBG(GX_VRAM_SUB_BG_128_C);
        GXS_SetGraphicsMode(GX_BGMODE_0);
        G2S_SetBG2Priority(3);
        G2S_SetBG3Priority(2);
        scrSize[1][0] = (GXBGScrSizeText)1;
        scrSize[1][1] = (GXBGScrSizeText)1;
        scrSize[1][2] = (GXBGScrSizeText)1;
        scrSize[1][3] = (GXBGScrSizeText)1;
        scrBase[1][0] = (GXBGScrBase)16;
        scrBase[1][1] = (GXBGScrBase)18;
        scrBase[1][2] = (GXBGScrBase)20;
        scrBase[1][3] = (GXBGScrBase)22;
        unk_8E8 = new u8[0x20000];
        unk_8EC = new u16[0x1000];
        MI_CpuClearFast(unk_8E8, 0x20000);
        MI_CpuClearFast(unk_8EC, 0x2000);
        flag = TRUE;
        unk_8E4[0] = 1;
        scrSize[0][1] = (GXBGScrSizeText)1;
        scrBase[0][1] = (GXBGScrBase)22;
        unk_77C = 0x40000;
        unk_780 = 0x10000;
        unk_778 = 0x8000;
        mainBgSize = 0xc800;
        mainObjSize = 0x4000;
        subBgSize = 0x1c000;
        subObjSize = 0x20000;
        subPlanes |= GX_PLANEMASK_BG3;
    }

    MI_CpuClearFast((void*)HW_BG_VRAM, 0x80000);
    MI_CpuClearFast((void*)HW_DB_BG_VRAM, 0x20000);
    GX_SetBGCharOffset(GX_BGCHAROFFSET_0x00000);
    GX_SetBGScrOffset(GX_BGSCROFFSET_0x00000);
    G2_BG0Mosaic(FALSE);
    G2_BG1Mosaic(FALSE);
    G2_BG2Mosaic(FALSE);
    G2_BG3Mosaic(FALSE);
    G2_SetBG1Control(scrSize[0][1], GX_BG_COLORMODE_16, scrBase[0][1],
                     (GXBGCharBase)mainChar, GX_BG_EXTPLTT_01);
    if (unk_8E6[0]) {
        G2_SetBG2Control256x16Pltt((GXBGScrSize256x16Pltt)scrSize[0][2], GX_BG_AREAOVER_REPEAT,
                                   scrBase[0][2], GX_BG_CHARBASE_0x00000);
    } else {
        G2_SetBG2ControlText(scrSize[0][2], GX_BG_COLORMODE_16, scrBase[0][2],
                             (GXBGCharBase)mainChar);
    }
    if (unk_8E6[0]) {
        G2_SetBG3Control256x16Pltt((GXBGScrSize256x16Pltt)scrSize[0][3], GX_BG_AREAOVER_REPEAT,
                                   scrBase[0][3], GX_BG_CHARBASE_0x10000);
    } else if (unk_90D) {
        G2_SetBG3ControlText(scrSize[0][3], GX_BG_COLORMODE_16, scrBase[0][3],
                             GX_BG_CHARBASE_0x10000);
    } else {
        G2_SetBG3ControlText(scrSize[0][3], GX_BG_COLORMODE_16, scrBase[0][3],
                             (GXBGCharBase)mainChar);
    }
    G2S_BG0Mosaic(FALSE);
    G2S_BG1Mosaic(FALSE);
    G2S_BG2Mosaic(FALSE);
    G2S_BG3Mosaic(FALSE);
    // [vf2] written out: G2S_SetBG0Control (inline, parameters loaded first) gives other registers here
    reg_G2S_DB_BG0CNT = (u16)((reg_G2S_DB_BG0CNT & (REG_G2S_DB_BG0CNT_PRIORITY_MASK | REG_G2S_DB_BG0CNT_MOSAIC_MASK)) |
                              (scrSize[1][0] << REG_G2S_DB_BG0CNT_SCREENSIZE_SHIFT) |
                              (scrBase[1][0] << REG_G2S_DB_BG0CNT_SCREENBASE_SHIFT) |
                              (subChar << REG_G2S_DB_BG0CNT_CHARBASE_SHIFT));
    G2S_SetBG1Control(scrSize[1][1], GX_BG_COLORMODE_16, scrBase[1][1],
                      (GXBGCharBase)subChar, GX_BG_EXTPLTT_01);
    if (unk_8E6[1]) {
        G2S_SetBG2Control256x16Pltt((GXBGScrSize256x16Pltt)scrSize[1][2], GX_BG_AREAOVER_REPEAT,
                                    scrBase[1][2], GX_BG_CHARBASE_0x00000);
    } else if (unk_90C) {
        G2S_SetBG2ControlText(scrSize[1][2], GX_BG_COLORMODE_16, scrBase[1][2],
                              GX_BG_CHARBASE_0x04000);
    } else {
        G2S_SetBG2ControlText(scrSize[1][2], GX_BG_COLORMODE_16, scrBase[1][2],
                              (GXBGCharBase)subChar);
    }
    if (unk_8E6[1]) {
        G2S_SetBG3Control256x16Pltt((GXBGScrSize256x16Pltt)scrSize[1][3], GX_BG_AREAOVER_REPEAT,
                                    scrBase[1][3], GX_BG_CHARBASE_0x10000);
    } else if (flag) {
        G2S_SetBG3ControlText(scrSize[1][3], GX_BG_COLORMODE_16, scrBase[1][3],
                              GX_BG_CHARBASE_0x10000);
    } else {
        G2S_SetBG3ControlText(scrSize[1][3], GX_BG_COLORMODE_16, scrBase[1][3],
                              (GXBGCharBase)subChar);
    }
    if (mainBgSize > 0x8000) {
        mainBgSize = 0x8000;
    }
    if (subBgSize > 0x8000) {
        subBgSize = 0x8000;
    }
    func_02077b94(&unk_4BC[0], 0, (void*)(HW_BG_VRAM + mainChar * 0x4000), mainBgSize, 32, 1);
    func_02077b94(&unk_4BC[1], 1, (void*)(HW_DB_BG_VRAM + subChar * 0x4000), subBgSize, 32, 1);
    for (int i = 0; i < 4; i++) {
        unk_5DC[i] = &unk_4BC[0];
        unk_5EC[i] = &unk_4BC[1];
    }
    if (unk_90D) {
        func_02077b94(&unk_4BC[2], 0, (void*)(HW_BG_VRAM + 0x10000), 0x8000, 32, 1);
        unk_5DC[3] = &unk_4BC[2];
    } else if (unk_8E6[0]) {
        func_02077b94(&unk_4BC[2], 0, (void*)HW_BG_VRAM, 0xc000, 64, 0);
        func_02077b94(&unk_4BC[3], 0, (void*)(HW_BG_VRAM + 0x10000), 0xc000, 64, 0);
        unk_5DC[2] = &unk_4BC[2];
        unk_5DC[3] = &unk_4BC[3];
        unk_904[0] = new (data_020ffc18) Unk_020918c4(2);
    }
    if (unk_90C) {
        func_02077b94(&unk_4BC[4], 1, (void*)(HW_DB_BG_VRAM + 0x4000), 0x8000, 32, 1);
        unk_5EC[2] = &unk_4BC[4];
    } else if (unk_8E6[1]) {
        func_02077b94(&unk_4BC[4], 1, (void*)HW_DB_BG_VRAM, 0xc000, 64, 0);
        func_02077b94(&unk_4BC[5], 1, (void*)(HW_DB_BG_VRAM + 0x10000), 0xc000, 64, 0);
        unk_5EC[2] = &unk_4BC[4];
        unk_5EC[3] = &unk_4BC[5];
        unk_904[1] = new (data_020ffc18) Unk_020918c4(6);
    }
    GX_SetOBJVRamModeChar(mainObjSize > 0x10000 ? GX_OBJVRAMMODE_CHAR_1D_128K
                          : mainObjSize > 0x8000 ? GX_OBJVRAMMODE_CHAR_1D_64K
                                                 : GX_OBJVRAMMODE_CHAR_1D_32K);
    GXS_SetOBJVRamModeChar(subObjSize > 0x10000 ? GX_OBJVRAMMODE_CHAR_1D_128K
                           : subObjSize > 0x8000 ? GX_OBJVRAMMODE_CHAR_1D_64K
                                                 : GX_OBJVRAMMODE_CHAR_1D_32K);
    data_027e08b0[0] = mainObjSize > 0x10000 ? 2 : mainObjSize > 0x8000 ? 1 : 0;
    data_027e08b0[1] = subObjSize > 0x10000 ? 2 : subObjSize > 0x8000 ? 1 : 0;
    func_0207a600(&unk_710[0], (void*)HW_OBJ_VRAM, mainObjSize, 0);
    func_0207a600(&unk_710[1], (void*)HW_DB_OBJ_VRAM, subObjSize, 1);
    func_020783e0(&unk_294[0], (void*)HW_BG_PLTT);
    func_020783e0(&unk_294[1], (void*)HW_DB_BG_PLTT);
    func_020783e0(&unk_06C[0], (void*)HW_OBJ_PLTT);
    func_020783e0(&unk_06C[1], (void*)HW_DB_OBJ_PLTT);
    if (unk_77C != 0) {
        u32 size = NNS_GfdGetLnkTexVramManagerWorkSize(128);
        unk_74C = new u8[size];
        NNS_GfdInitLnkTexVramManager(unk_77C, unk_780, unk_74C, size, TRUE);
    }
    if (unk_778 != 0) {
        u32 size = NNS_GfdGetLnkTexVramManagerWorkSize(128);
        unk_750 = new u8[size];
        NNS_GfdInitLnkPlttVramManager(unk_778, unk_750, size, TRUE);
    }
    func_020498cc();
    if (mode == 6) {
        vf58();
    }
    MtxFx22 mtx;
    mtx._00 = FX32_ONE;
    mtx._01 = 0;
    mtx._10 = 0;
    mtx._11 = FX32_ONE;
    if (unk_8E6[0]) {
        G2_SetBG2Affine(&mtx, 0, 0, 0, 0);
        G2_SetBG3Affine(&mtx, 0, 0, 0, 0);
    }
    if (unk_8E6[1]) {
        G2S_SetBG2Affine(&mtx, 0, 0, 0, 0);
        G2S_SetBG3Affine(&mtx, 0, 0, 0, 0);
    }
    GX_SetVisiblePlane(GX_PLANEMASK_BG0 | GX_PLANEMASK_BG1 | GX_PLANEMASK_OBJ);
    GXS_SetVisiblePlane(subPlanes);
    func_02077290(0);
    unk_748 = mode;
}

void Unk_020dd464::vf48(u32 i, u8 a, Unk_020dd464_7B8 b, Unk_020dd464_7B8 c, Unk_020dd464_7B8 d) {
    if (i <= 3) {
        unk_7B8[i] = b;
        unk_7F8[i] = c;
        unk_838[i] = d;
        unk_878[i] = a;
    }
}

u8 Unk_020dd464::func_02049bd8(u32 i, Unk_020dd464_7B8* a, Unk_020dd464_7B8* b, Unk_020dd464_7B8* c) {
    if (i > 3) {
        return 0;
    }
    *a = unk_7B8[i];
    *b = unk_7F8[i];
    *c = unk_838[i];
    return unk_878[i];
}

void Unk_020dd464::vf49(u32 a, Unk_020dd464_7B8 color, s32 b, int c) {
    G3X_SetFogColor(GX_RGB(color.unk_00 / 0x84, color.unk_04 / 0x84, color.unk_08 / 0x84), 0);
    unk_8A4 = a;
    unk_89C = b;
    unk_8A0 = c;
}

void Unk_020dd464::func_020499d8() {
    if (unk_730 != 0) {
        return;
    }
    unk_730 = new Unk_0207179c();
    unk_734 = new Unk_02071cc4();
    unk_738 = new Unk_020711d4();
    func_020714c8(unk_730, 0x20, 0x20);
    func_0207197c(unk_734, data_020ddfd8);
    func_02070f2c(unk_738, data_020ddfd4);
    unk_73C = unk_730->unk_34;
    unk_740 = unk_734->unk_18->unk_14;
    unk_744 = unk_738->unk_18->unk_0C;
    MI_CpuClearFast(data_020f46c0, sizeof(data_020f46c0));
    MI_CpuClearFast(data_020f36c0, sizeof(data_020f36c0));
}

void Unk_020dd464::func_020498cc() {
    for (int i = 0; i < 16; i++) {
        unk_688[0][i] = -1;
        unk_688[1][i] = -1;
        unk_608[0][i] = 0;
        unk_608[1][i] = 0;
    }
    for (int j = 0; j < 2; j++) {
        s32 n = func_02078394(&unk_294[j], unk_738, 7, 0);
        if (n != -1) {
            unk_738->unk_20[j].unk_20 = n;
            unk_688[j][n] = 7;
            unk_608[j][7] = 1;
            func_020782bc(&unk_294[j], n);
        }
    }
    for (int k = 0; k < 2; k++) {
        Unk_02077d68* p = k != 0 ? unk_5EC[1] : unk_5DC[1];
        for (u32 n = 0; n < Unk_020da150_T<int>::n; n++) {
            func_02077ae0(p, unk_734, n);
        }
    }
    G2_SetBG1Offset(0, 0);
    G2S_SetBG1Offset(0, 0);
    *(u16*)HW_DB_BG_PLTT = 0x7fff;
}

void Unk_020dd464::vf27(int a) {
    int row;
    int col;
    u16* p;
    for (row = 0; row < 24; row++) {
        if (a != 0) {
            p = data_020f46c0[row + 32];
        } else {
            p = data_020f46c0[row];
        }
        for (col = 0; col < 32; col++) {
            *p++ = 0;
        }
    }
}

void Unk_020dd464::vf28(int a) {
    int row;
    int col;
    u16* p;
    for (row = 0; row < 24; row++) {
        if (a != 0) {
            p = data_020f36c0[row + 32];
        } else {
            p = data_020f36c0[row];
        }
        for (col = 0; col < 32; col++) {
            *p++ = 0;
        }
    }
}

// vf29 and vf30 (screens 0 and 1) share this code.
inline void Unk_020dd464::func_02049744_inl(int s, int a) {
    Unk_0207841c* p = &unk_294[s];
    for (int i = 0; i < 4; i++) {
        if (a != 0) {
            unk_78C[s][i] = func_02078394(p, unk_738, i, 0);
            if (unk_78C[s][i] != -1) {
                MIi_CpuCopy16((void*)(data_020ddfd4 + 0x28 + (i + 1) * 0x10),
                              (u8*)p->unk_108 + unk_78C[s][i] * 0x20, 0x10);
            }
        } else if (unk_78C[s][i] != -1) {
            func_020782bc(p, unk_78C[s][i]);
        }
    }
}

void Unk_020dd464::vf29(int a) {
    func_02049744_inl(0, a);
}

void Unk_020dd464::vf30(int a) {
    func_02049744_inl(1, a);
}

// ======== 0x02049684 .. 0x020485b0 ========

void Unk_020dd464::vf16(int x, int y, int color, const char* fmt, ...) {
    char buf[33];
    va_list va;
    va_start(va, fmt);
    vsnprintf(buf, 33, fmt, va);
    int pal;
    if (color < 0) {
        pal = -1 - color;
    } else {
        color %= unk_7AC;
        pal = unk_78C[0][color] & 15;
    }
    for (const char* p = buf; *p != 0; p++) {
        u32 g = func_0204e580(p[0]);
        data_020f46c0[y][x] = (u16)(pal << 12) | unk_734->unk_20[0][g];
        if (++x >= 0x100) {
            break;
        }
    }
    if (unk_A14) {
        func_02049140();
    }
}

void Unk_020dd464::vf17(int x, int y, int color, const char* fmt, ...) {
    char buf[33];
    va_list va;
    va_start(va, fmt);
    vsnprintf(buf, 33, fmt, va);
    int pal;
    if (color < 0) {
        pal = -1 - color;
    } else {
        color %= unk_7AC;
        pal = unk_78C[0][color] & 15;
    }
    y += 32;
    for (const char* p = buf; *p != 0; p++) {
        u32 g = func_0204e580(p[0]);
        data_020f46c0[y][x] = (u16)(pal << 12) | unk_734->unk_20[0][g];
        if (++x >= 0x100) {
            break;
        }
    }
}

void Unk_020dd464::vf18(int x, int y, int color, const char* fmt, ...) {
    char buf[33];
    va_list va;
    va_start(va, fmt);
    vsnprintf(buf, 33, fmt, va);
    int pal;
    if (color < 0) {
        pal = -1 - color;
    } else {
        color %= unk_7B0;
        pal = unk_78C[1][color] & 15;
    }
    for (const char* p = buf; *p != 0; p++) {
        u32 g = func_0204e580(p[0]);
        data_020f36c0[y][x] = (u16)(pal << 12) | unk_734->unk_20[1][g];
        if (++x >= 0x100) {
            break;
        }
    }
}

void Unk_020dd464::vf19(int x, int y, int color, const char* fmt, ...) {
    char buf[33];
    va_list va;
    va_start(va, fmt);
    vsnprintf(buf, 33, fmt, va);
    int pal;
    if (color < 0) {
        pal = -1 - color;
    } else {
        color %= unk_7B0;
        pal = unk_78C[1][color] & 15;
    }
    y += 32;
    for (const char* p = buf; *p != 0; p++) {
        u32 g = func_0204e580(p[0]);
        data_020f36c0[y][x] = (u16)(pal << 12) | unk_734->unk_20[1][g];
        if (++x >= 0x100) {
            break;
        }
    }
}

void Unk_020dd464::vf20(u32 color, int sel) {
    Unk_02077d68* t;
    if (sel) {
        t = unk_5EC[1];
    } else {
        t = unk_5DC[1];
    }
    u8* buf = unk_734->unk_18->unk_14;
    u8* dst = t->unk_20;
    u8 lo = color & 15;
    u8 hi = lo << 4;
    u8 both = hi | lo;
    u8* p = buf;
    u32 size;
    u32 n = Unk_020da150_T<int>::n;
    size = n * 32;
    for (u32 i = 0; i < size; p++, i++) {
        u8 b = *p;
        u32 h = b & 0xf0;
        if (h != 0) {
            if ((b & 0xf) != 0) {
                *p = both;
            } else {
                *p = hi;
            }
        } else if (h != 0) {
            *p = hi;
        } else if (b != 0) {
            *p = lo;
        }
    }
    DC_FlushRange(buf, size);
    for (u32 i = 0; i < n; i++) {
        MI_DmaCopy16(3, buf, dst + unk_734->unk_20[sel][(u16)i] * 32, 32);
        buf += 32;
    }
}

void Unk_020dd464::vf21(int y, int color, const char* fmt, ...) {
    char buf[33];
    va_list va;
    va_start(va, fmt);
    vsnprintf(buf, 33, fmt, va);
    int len = strlen(buf);
    vf16(16 - (len >> 1), y, color, buf);
}

void Unk_020dd464::vf22(int y, int color, const char* fmt, ...) {
    char buf[33];
    va_list va;
    va_start(va, fmt);
    vsnprintf(buf, 33, fmt, va);
    int len = strlen(buf);
    vf18(16 - (len >> 1), y, color, buf);
}

void Unk_020dd464::vf23(s32 a, s32 b) {
    unk_8D0[0] = 1;
    unk_8D4 = a;
    unk_8D8 = b;
}

void Unk_020dd464::vf24(s32 a, s32 b) {
    unk_8D0[1] = 1;
    unk_8DC = a;
    unk_8E0 = b;
}

void Unk_020dd464::func_02049140() {
    if ((GX_GetVisiblePlane() & GX_PLANEMASK_BG1) && unk_748 != 7 && unk_748 != 5) {
        if (unk_8D0[0]) {
            unk_8D0[0] = 0;
            *(vu32*)0x4000014 = (unk_8D4 & 0xffff) | (unk_8D8 << 16);
            DC_FlushRange(data_020f46c0, (unk_8E4[0] ? 4 : 2) << 10);
            GX_LoadBG1Scr(data_020f46c0, 0, (unk_8E4[0] ? 4 : 2) << 10);
        } else {
            DC_FlushRange(data_020f46c0, (unk_8E4[0] ? 4 : 2) << 10);
            GX_LoadBG1Scr(data_020f46c0, 0, (unk_8E4[0] ? 4 : 2) << 10);
        }
        if (unk_014[0]) {
            vf27(0);
        }
    }
    if (GXS_GetVisiblePlane() & GX_PLANEMASK_BG1) {
        if (unk_8D0[1]) {
            unk_8D0[1] = 0;
            *(vu32*)0x4001014 = (unk_8DC & 0xffff) | (unk_8E0 << 16);
            DC_FlushRange(data_020f36c0, (unk_8E4[1] ? 4 : 2) << 10);
            GXS_LoadBG1Scr(data_020f36c0, 0, (unk_8E4[1] ? 4 : 2) << 10);
        } else {
            DC_FlushRange(data_020f36c0, (unk_8E4[1] ? 4 : 2) << 10);
            GXS_LoadBG1Scr(data_020f36c0, 0, (unk_8E4[1] ? 4 : 2) << 10);
        }
        if (unk_014[1]) {
            vf28(0);
        }
    }
}

void Unk_020dd464::vf45(u32 a, s32 b, s32 c, s32 d, u8 sub) {
    s32 cc = c << 12;
    s32 dd = d << 12;
    if (sub) {
        unk_8A8[1].unk_11 = 0;
        unk_8A8[1].unk_10 = 1;
        unk_8A8[1].unk_00 = a;
        unk_8A8[1].unk_04 = b;
        unk_8A8[1].unk_08 = cc / 0x6400;
        unk_8A8[1].unk_0C = dd / 0x6400;
    } else {
        unk_8A8[0].unk_11 = 0;
        unk_8A8[0].unk_10 = 1;
        unk_8A8[0].unk_00 = a;
        unk_8A8[0].unk_04 = b;
        unk_8A8[0].unk_08 = cc / 0x6400;
        unk_8A8[0].unk_0C = dd / 0x6400;
    }
}

void Unk_020dd464::vf46(u32 a, s32 b, BOOL sub) {
    b = (b << 4) >> 12;
    if (sub) {
        unk_8A8[1].unk_11 = 1;
        unk_8A8[1].unk_10 = 0;
        unk_8A8[1].unk_00 = a;
        unk_8A8[1].unk_04 = b;
    } else {
        unk_8A8[0].unk_11 = 1;
        unk_8A8[0].unk_10 = 0;
        unk_8A8[0].unk_00 = a;
        unk_8A8[0].unk_04 = b;
    }
}

void Unk_020dd464::vf50(Unk_02070894** objs, u32 n, int mode, u8 flag) {
    for (u32 i = 0; i < n; i++) {
        unk_87C[i] = objs[i];
    }
    if (n != 0) {
        G2_SetBlendBrightness(63, 16);
        OS_WaitVBlankIntr();
        if (flag) {
            func_01ffe5a8();
            func_01ffe380(0);
            vf73(0);
        }
        G3_SwapBuffers(GX_SORTMODE_MANUAL, GX_BUFFERMODE_W);
        for (u32 i = 0; i < n; i++) {
            if (unk_87C[i]) {
                Unk_02084368* q = unk_87C[i]->unk_0C;
                if (q == 0) {
                    q = new (data_020fc428) Unk_02084368(&unk_87C[i]->unk_14, unk_87C[i]);
                }
                unk_87C[i]->unk_0C = q;
                func_01ffd97c(q);
            }
        }
        s32 a = 0;
        s32 b = 0;
        s32 c = 0;
        func_02084470(&a, &b, &c);
        OS_WaitVBlankIntr();
        if (mode != 0) {
            u16 orig[16];
            u16 target[16];
            for (int i = 0; i < 16; i++) {
                u16 col = ((u16*)0x5000200)[i];
                orig[i] = col;
                int tr = col & 31;
                int ar = tr;
                int g = (col & 0x3e0) >> 5;
                int ag = g;
                int bl = (col & 0x7c00) >> 10;
                int ab = bl;
                int tg = g;
                int tb = bl;
                if (mode == 1) {
                    ar = bl;
                    ab = tr;
                    tb = tr;
                    tr = bl - 8;
                    tg += 8;
                    if (tr < 0) {
                        tr = 0;
                    }
                    if (tg > 31) {
                        tg = 31;
                    }
                } else if (mode == 2) {
                    tr += 6;
                    tg = g - 4;
                    tb = bl - 4;
                    if (tr > 31) {
                        tr = 31;
                    }
                    if (tg < 0) {
                        tg = 0;
                    }
                    if (tb < 0) {
                        tb = 0;
                    }
                } else if (mode == 3) {
                    ar = g;
                    ag = tr;
                    tr -= 6;
                    tg = g + 1;
                    tb = bl - 6;
                    if (tg > 31) {
                        tg = 31;
                    }
                    if (tr < 0) {
                        tr = 0;
                    }
                    if (tb < 0) {
                        tb = 0;
                    }
                } else if (mode == 5) {
                    ab = g;
                    ag = bl + 3;
                    tr -= 2;
                    tg = g + 1;
                    if (ag > 31) {
                        ag = 31;
                    }
                    if (tr < 0) {
                        tr = 0;
                    }
                    if (tg > 31) {
                        tg = 31;
                    }
                } else if (mode == 6) {
                    ag = bl + 4;
                    tg = bl + 4;
                    tb = g + 5;
                    ab = g - 3;
                    ar += 9;
                    if (ag > 31) {
                        ag = 31;
                    }
                    if (tg > 31) {
                        tg = 31;
                    }
                    if (ar > 31) {
                        ar = 31;
                    }
                    if (tb > 31) {
                        tb = 31;
                    }
                    if (ab < 0) {
                        ab = 0;
                    }
                }
                if (i >= 3) {
                    ab &= 31;
                    ar &= 31;
                    ag &= 31;
                    orig[i] = (ab << 10) | (ar | (ag << 5));
                }
                tb &= 31;
                tr &= 31;
                tg &= 31;
                target[i] = (tb << 10) | (tr | (tg << 5));
            }
            for (int k = 0; k < 15; k++) {
                u16* dst = (u16*)(0x5000200 + k * 32);
                for (int j = 0; j < 16; j++) {
                    if (j < 3) {
                        dst[j] = orig[j];
                    } else {
                        u16 c0 = orig[j];
                        int r0 = c0 & 31;
                        int g0 = (c0 & 0x3e0) >> 5;
                        int b0 = (c0 & 0x7c00) >> 10;
                        u16 c1 = target[j];
                        int t1 = k;
                        t1 *= (c1 & 31) - r0;
                        u8 r = r0 + (t1 >> 4);
                        int t2 = k;
                        t2 *= ((c1 & 0x3e0) >> 5) - g0;
                        u8 g = g0 + (t2 >> 4);
                        u8 bb = b0 + ((k * (((c1 & 0x7c00) >> 10) - b0)) >> 4);
                        if (r > 31) {
                            r = 31;
                        }
                        if (g > 31) {
                            g = 31;
                        }
                        if (bb > 31) {
                            bb = 31;
                        }
                        dst[j] = ((bb & 31) << 10) | ((r & 31) | ((g & 31) << 5));
                    }
                }
            }
            data_027e005c = 0;
        } else {
            data_027e005c = -1;
        }
        func_01ffe380(0);
        func_0204383c(a, b, c);
    } else {
        for (u32 i = 0; i < 8; i++) {
            unk_87C[i] = 0;
        }
        unk_A14 = 0;
        func_0204383c(0, 0, 0);
        OS_WaitVBlankIntr();
        G2_SetBlendBrightness(63, 16);
    }
}

void Unk_020dd464::vf51(int i, u16 v) {
    if (i >= 0 && i < sizeof(unk_87C) / sizeof(unk_87C[0])) {
        Unk_02070894* o = unk_87C[i];
        if (o != 0) {
            Unk_02084368* q = o->unk_0C;
            if (q != 0) {
                o->unk_4E_6 = 0;
                o->unk_46 = v;
                func_01ffd97c(q);
            }
        }
    }
}

BOOL Unk_020dd464::vf54(const Unk_020069b8_T<Unk_020f35f0>& k, VecFx32* out) {
    Unk_020dd464_B74 h = Unk_0204c114_T<Unk_020f56d4>::Single::getInstance()->func_0204c114(k, 0);
    bool ok = h.p.ptr != 0 && h.p.ptr->unk_08 != 0;
    Unk_02054d08* o = static_cast<Unk_02054d08*>(h.p.ptr);
    if (ok && o->unk_30 != 0) {
        NNSG3dResMdl* mdl = NNS_G3dGetMdlByIdx(o->unk_30, 0);
        if (mdl != 0) {
            NNSG3dResMdlInfo* info = NNS_G3dGetMdlInfo(mdl);
            fx32 scale = info->posScale;
            out->x = FX_MulInline(info->boxW, scale);
            out->y = FX_MulInline(info->boxH, scale);
            out->z = FX_MulInline(info->boxD, scale);
            return TRUE;
        }
    }
    return FALSE;
}

void Unk_020dd464::vf55(Unk_02070894* obj, u32 a) {
    if (unk_8EC != 0) {
        func_02082070(obj->getUnk0C(), a, unk_8EC, unk_8E8);
        unk_900 = 1;
    }
}

void Unk_020dd464::vf56(const VecFx32* pos) {
    if (unk_8EC != 0) {
        int base = 0;
        int x = (pos->x >> 12) / 8;
        int y = (pos->y >> 12) / 8;
        if (x > 31 && y > 31) {
            base = 0xc00;
        } else if (x > 31) {
            base = 0x400;
        } else if (y > 31) {
            base = 0x800;
        }
        MI_CpuClearFast(unk_8E8 + (base + x % 32 + (y % 32) * 32) * 32, 32);
        unk_900 = 1;
    }
}

void Unk_020dd464::vf57(const VecFx32* a, const VecFx32* b) {
    unk_8F0 = a->x;
    unk_8F4 = a->y;
    if (unk_8F0 < 0) {
        unk_8F0 = 0;
    }
    if (unk_8F0 > 0xff000) {
        unk_8F0 = 0xff000;
    }
    if (unk_8F4 < 0) {
        unk_8F4 = 0;
    }
    if (unk_8F4 > 0xff000) {
        unk_8F4 = 0xff000;
    }
    unk_8F8 = b->x;
    unk_8FC = b->y;
    unk_900 = 1;
}

void Unk_020dd464::vf58() {
    GXS_SetVisiblePlane(GXS_GetVisiblePlane() | GX_PLANEMASK_BG3);
    MI_CpuClearFast(unk_8E8, 0x20000);
    MI_CpuClearFast(unk_8EC, 0x2000);
    unk_900 = 1;
}

void Unk_020dd464::func_02048714() {
    unk_900 = 0;
    if (unk_8E8 != 0) {
        int px = unk_8F0 >> 12;
        int tx = px / 8;
        int py = unk_8F4 >> 12;
        int ty = py / 8;
        if (tx < 0) {
            tx = 0;
        }
        if (ty < 0) {
            ty = 0;
        }
        *(vu32*)0x400101c = ((px % 8 - (unk_8F8 >> 12)) & 0xffff) | ((py % 8 - (unk_8FC >> 12)) << 16);
        int n = 0;
        for (int row = 0; row < 25; row++) {
            for (int col = 0; col < 32; col++) {
                int base = 0;
                int x = tx + col;
                int y = ty + row;
                if (x > 31 && y > 31) {
                    base = 0xc00;
                } else if (x > 31) {
                    base = 0x400;
                } else if (y > 31) {
                    base = 0x800;
                }
                int t = base + x % 32 + (y % 32) * 32;
                DC_FlushRange(unk_8E8 + t * 32, 32);
                MI_CpuCopy16(unk_8E8 + t * 32, (u8*)0x6210000 + n * 32, 32);
                ((u16*)0x620b000)[n] = (n & 0x3ff) | (unk_8EC[t] & 0xf000);
                n++;
            }
        }
        for (int row = 0, x = tx + 32; row < 25; row++) {
            int base = 0;
            int y = ty + row;
            if (x > 31 && y > 31) {
                base = 0xc00;
            } else if (x > 31) {
                base = 0x400;
            } else if (y > 31) {
                base = 0x800;
            }
            int t = base + x % 32 + (y % 32) * 32;
            DC_FlushRange(unk_8E8 + t * 32, 32);
            MI_CpuCopy16(unk_8E8 + t * 32, (void*)(0x6210000 + (0x32f + row) * 32), 32);
            ((u16*)0x620b000)[0x400 + row * 32] = ((0x32f + row) & 0x3ff) | (unk_8EC[t] & 0xf000);
        }
        OS_WaitVBlankIntr();
    }
}

void Unk_020dd464::vf59(Unk_020486a8_A* a, Unk_02070894* b, u32 c, u8 d) {
    func_02088bc4(a->getUnk0C(), b->getUnk0C(), c, d);
}

void Unk_020dd464::vf60(Unk_02070894* obj, u32 a, u32 b) {
    Unk_02084368* q = obj->getUnk0C();
    if (unk_904[obj->unk_4C] != 0) {
        func_020913ac(unk_904[obj->unk_4C], q, a, b);
    }
}

void Unk_020dd464::vf61(int i) {
    if (unk_904[i] != 0) {
        func_020915f4(unk_904[i]);
    }
}

void Unk_020dd464::vf62(const VecFx32* pos, u32 a, int i) {
    if (unk_904[i] != 0) {
        func_02091354(unk_904[i], pos->x >> 12, pos->y >> 12, a);
    }
}

void Unk_020dd464::vf63(u32 a, u32 b, int i) {
    if (unk_904[i] != 0) {
        func_02091344(unk_904[i], a, b);
    }
}

int Unk_020dd464::vf64(const VecFx32* pos, int i) {
    if (unk_904[i] != 0) {
        return func_020912f8(unk_904[i], pos->x >> 12, pos->y >> 12);
    }
    return 0;
}

BOOL Unk_020dd464::func_020485b0() {
    if (unk_748 != 6) {
        return TRUE;
    }
    return FALSE;
}

// ======== 0x0204820c .. 0x02046db4 ========

void Unk_020dd464::vf67(u32 a, int b, const Unk_020069b8_T<Unk_020f3600>& id, u8 sub) {
    if (a == 0) {
        a = 0x200;
    }
    u16* pal = sub ? unk_294[1].unk_108 : unk_294[0].unk_108;
    Unk_027e04b0* found = 0;
    BOOL same = FALSE;
    for (u32 i = 0; i < 3; i++) {
        if (a == data_027e04b0[i].unk_00 && b == data_027e04b0[i].unk_0C && data_027e04b0[i].unk_08 == pal + b * 16) {
            same = TRUE;
            found = &data_027e04b0[i];
            break;
        }
    }
    if (found == 0) {
        for (u32 i = 0; i < 3; i++) {
            if (data_027e04b0[i].unk_04 == 0) {
                found = &data_027e04b0[i];
                break;
            }
        }
    }
    if (found == 0) {
        return;
    }
    BOOL fail = TRUE;
    OSIntrMode state;  // declared here: with the declaration at its assignment the stack slots of p and state swap
    Unk_0204c114_T<Unk_020f56e0>::Handle h = Unk_0204c114_T<Unk_020f56e0>::Single::getInstance()->func_0204c114(id, 0);
    Unk_02070e28* p = static_cast<Unk_02070e28*>(h.p.ptr);
    if (p != 0) {
        if (same && p != 0 && p->unk_18 != 0) {
            state = OS_DisableInterrupts();
            found->unk_18 = h;
            found->unk_04 = p->unk_18->unk_0C;
            found->unk_08 = pal + b * 16;
            found->unk_10 = p->unk_20 << 5;
            fail = FALSE;
            OS_RestoreInterrupts(state);
        } else if (p != 0 && p->unk_18 != 0) {
            found->unk_18 = h;
            found->unk_04 = p->unk_18->unk_0C;
            found->unk_08 = pal + b * 16;
            found->unk_10 = p->unk_20 << 5;
            fail = FALSE;
        }
    }
    if (fail) {
        found->unk_00 = 0x10000;
        found->unk_18.func_0204c9d0_a();
        found->unk_04 = 0;
        found->unk_0C = -1;
        found->unk_10 = 0;
        found->unk_14 = 0;
        BOOL any = FALSE;
        for (u32 i = 0; i < 3; i++) {
            if (data_027e04b0[i].unk_04 != 0 && data_027e04b0[i].unk_00 != 0x200) {
                any = TRUE;
                break;
            }
        }
        if (!any) {
            OS_DisableIrqMask(2);
            unk_A31 = 0;
        }
        return;  // the ROM destroys h on each path
    }
    found->unk_0C = b;
    found->unk_00 = a;
    if (!unk_A31 && a != 0x200) {
        OS_SetIrqFunction(2, func_01ff95a0);
        OS_EnableIrqMask(2);
        GX_HBlankIntr(TRUE);
        unk_A31 = 1;
    }
}

void Unk_020dd464::vf68() {
    if (unk_A31) {
        OS_DisableIrqMask(2);
    }
    unk_A31 = 0;
    for (u32 i = 0; i < 3; i++) {
        Unk_027e04b0& e = data_027e04b0[i];
        e.unk_18.func_0204c9d0_a();
        e.unk_04 = 0;
        e.unk_08 = 0;
        e.unk_00 = 0x10000;
        e.unk_0C = -1;
        e.unk_10 = 0;
        e.unk_14 = 0;
    }
}

void Unk_020dd464::vf69(BOOL sub, int start, int count, const void* src) {
    u16* dst = (sub ? (u16*)0x5000600 : (u16*)0x5000200) + start;
    OSIntrMode state = OS_DisableInterrupts();
    BOOL found = FALSE;
    if (unk_A32) {
        for (u32 i = 0; i < 8; i++) {
            if (unk_A34[i].unk_00 == dst) {
                memcpy(unk_A34[i].unk_04, src, count * 2);
                unk_A34[i].unk_24 = count * 2;
                found = TRUE;
                break;
            }
        }
    }
    if (!found) {
        for (u32 i = 0; i < 8; i++) {
            if (unk_A34[i].unk_24 == 0) {
                memcpy(unk_A34[i].unk_04, src, count * 2);
                unk_A34[i].unk_00 = dst;
                unk_A34[i].unk_24 = count * 2;
                break;
            }
        }
    }
    unk_A32 = 1;
    OS_RestoreInterrupts(state);
}

void Unk_020dd464::func_02047ffc() {
    for (u32 i = 0; i < 3; i++) {
        Unk_027e04b0& e = data_027e04b0[i];
        if (e.unk_00 == 0x200) {
            MIi_CpuCopy16(e.unk_04, e.unk_08, e.unk_10);
            e.unk_14 = 1;
        } else {
            e.unk_14 = 0;
        }
    }
    if (unk_A32) {
        for (u32 i = 0; i < 8; i++) {
            if (unk_A34[i].unk_24 != 0) {
                MIi_CpuCopy16(unk_A34[i].unk_04, unk_A34[i].unk_00, unk_A34[i].unk_24);
                unk_A34[i].unk_24 = 0;
            }
        }
        unk_A32 = 0;
    }
    if (unk_A14) {
        func_02047d30();
    }
}

void Unk_020dd464::vf65(const u8* str, s32 a, s32 b, s32 c, u8 d, s32 e) {
    vf27(TRUE);
    vf27(FALSE);
    if (str == 0 || *str == 0) {
        unk_A14 = 0;
        return;
    }
    unk_A2C = e;
    unk_A28 = c;
    unk_A20 = b;
    unk_A24 = a;
    unk_A1C = 0;
    unk_A18 = 0x100;
    unk_A14 = 1;
    unk_910 = unk_914;
    unk_A30 = d;
    if (unk_914 != str) {
        func_0208a344((char*)unk_914, 0x100, "%s", str);
    }
    vf23(unk_A18, 0);
    u8 buf[40];
    s8 i = 0;
    u8* p = buf;
    for (; i < 32 && *str; i++) {
        *p = *str++;
        unk_910++;
        p++;
    }
    buf[i] = 0;
    vf16(0, unk_A20, unk_A24, (char*)buf);
}

void Unk_020dd464::vf66(s32 v) { unk_A28 = v; }

void Unk_020dd464::func_02047d30() {
    unk_A18 += unk_A28;
    s32 r = unk_A18 % unk_A28;
    if (r != 0) {
        unk_A18 -= r;
    }
    if (unk_A18 >= 0x3ff) {
        unk_A18 = 0x1ff;
    }
    if (unk_A18 >= 0x200 && unk_A18 < 0x300) {
        if (unk_A18 % 8 == 0) {
            int i = (unk_A18 - 0x200) / 8;
            char c[2];
            if (unk_910 != 0 && *unk_910 != 0) {
                c[0] = *unk_910;
                unk_910++;
            } else {
                unk_A1C++;
                c[0] = ' ';
            }
            c[1] = 0;
            vf17(i, unk_A20, unk_A24, c);
        }
    } else if (unk_A18 >= 0x300 && unk_A18 % 8 == 0) {
        int i = (unk_A18 - 0x300) / 8;
        char c[2];
        if (unk_910 != 0 && *unk_910 != 0) {
            c[0] = *unk_910;
            unk_910++;
        } else {
            unk_A1C++;
            c[0] = ' ';
        }
        c[1] = 0;
        vf16(i, unk_A20, unk_A24, c);
    }
    if (unk_A1C == 33) {
        if (unk_A30) {
            vf65(unk_914, unk_A24, unk_A20, unk_A28, 1, unk_A2C);
        } else {
            vf65(0, 0, 0, 0, 0, 0);
        }
    }
    vf23(unk_A18, unk_A2C);
    func_02049140();
}

u8 Unk_020dd464::func_02047d24(int i) { return unk_8E6[i]; }

void Unk_020dd464::vf72(const Unk_020069b8_T<Unk_020f3610>& id, int which) {
    Unk_0207841c& t = unk_06C[which];
    Unk_0204c114_T<Unk_020f56dc>::Handle h = Unk_0204c114_T<Unk_020f56dc>::Single::getInstance()->func_0204c114(id, 0);
    Unk_0207a1c8* o = static_cast<Unk_0207a1c8*>(h.p.ptr);
    if (h.p.ptr != 0) {
        if (h.p.ptr != 0 && o->unk_14 != 0 && o->unk_14->unk_0C != 0) {
            MIi_CpuCopy16(o->unk_14->unk_0C, t.unk_108, 0x200);
        }
        if (which) {
            data_027e089c = 2;
        } else {
            data_027e08a0 = 2;
        }
    }
}

void Unk_020dd464::vf73(BOOL which) {
    if (which) {
        data_027e089c = 0;
    } else {
        data_027e08a0 = 0;
    }
}

void Unk_020dd464::vf74(Unk_02047bfc* p, u32 i, u16 v) {
    if (p == 0) {
        unk_294[1].unk_108[i] = v;
        unk_294[0].unk_108[i] = v;
        return;
    }
    Unk_02080778* q = p->unk_0C;
    if (q == 0) {
        q = new (data_020fc3b4) Unk_02080778(p->unk_38, p);
        p->unk_0C = q;
    }
    func_0207fe4c(q, i, v);
}

BOOL Unk_020dd464::vf70(const Unk_020069b8_T<Unk_020f3610>& id, void* dst, int start, int count) {
    Unk_0204c114_T<Unk_020f56dc>::Handle h = Unk_0204c114_T<Unk_020f56dc>::Single::getInstance()->func_0204c114(id, 0);
    if (h.p.ptr != 0) {
        MIi_CpuCopy16(static_cast<Unk_0207a1c8*>(h.p.ptr)->unk_14->unk_0C + start, dst, count * 2);
        return TRUE;
    }
    return FALSE;
}

BOOL Unk_020dd464::vf71(const Unk_020069b8_T<Unk_020f3600>& id, void* dst, int start, int count) {
    Unk_0204c114_T<Unk_020f56e0>::Handle h = Unk_0204c114_T<Unk_020f56e0>::Single::getInstance()->func_0204c114(id, 0);
    if (h.p.ptr != 0) {
        MIi_CpuCopy16(static_cast<Unk_02070e28*>(h.p.ptr)->unk_18->unk_0C + start, dst, count * 2);
        return TRUE;
    }
    return FALSE;
}

void Unk_020dd464::vf79(const Unk_020069b8_T<Unk_020f35f0>& id) {
    Unk_020dd464_B74 h = Unk_0204c114_T<Unk_020f56d4>::Single::getInstance()->func_0204c114(id, 0);
    if (h.func_isLoaded()) {
        func_02053e08(h.p.ptr);
    }
}

void Unk_020dd464::vf80(Unk_02046f04* p) {
    if (p != 0 && p->unk_0C == 0) {
        Unk_020738a0* q = new (data_020fbf64) Unk_020738a0(p->unk_1C, p);
        p->unk_0C = q;
    }
}

void Unk_020dd464::vf78(u8 v) { unk_90E = v; }
u8 Unk_020dd464::vf77() { return unk_784; }
BOOL Unk_020dd464::vf76() { return unk_788 < 15; }
u8 Unk_020dd464::vf75() { return unk_785; }
void Unk_020dd464::vf47(u8 a, u8 b) {
    unk_7B5 = a;
    unk_7B6 = b;
}

u8 Unk_020dd464::vf82() { return unk_014[1]; }
u8 Unk_020dd464::vf81() { return unk_014[0]; }
void Unk_020dd464::vf26(u8 v) { unk_014[1] = v; }
void Unk_020dd464::vf25(u8 v) { unk_014[0] = v; }
u32 Unk_020dd464::vf14() { return unk_774; }
u32 Unk_020dd464::vf13() { return unk_770; }
u32 Unk_020dd464::vf12() { return unk_76C; }
void Unk_020dd464::vf11(u8 v) { unk_769 = v; }
void Unk_020dd464::vf8(u8 v) { unk_00C = v; }
u8 Unk_020dd464::vf5() { return unk_90F; }
u32 Unk_020dd464::vf3() { return unk_748; }

// 0x02046db4 (std::operator+(const string&, const char*)) and 0x02046e28 (string::replace) are not this unit's:
// instantiating them here brings do_replace/reserve and their strings into this pool, which the ROM's (0x020dd894)
// does not have. They are src/unk_02043858.cpp's last copies.

