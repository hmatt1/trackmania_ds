// 0x02046e5c..0x02053314 (.text; game code up to 0x0204e844, then template copies), 0x020d37dc (.init, __sinit),
// 0x020da12c..0x020da154 (.rodata), 0x020db5f0 (.ctor), 0x020dd440..0x020dd8e8 (.data), 0x020f3640..0x020f56e8
// (.bss), DTCM 0x027e049c..0x027e0504, ITCM 0x01ff842c..0x01ff9748 (.itcm) and 0x01ffff20..0x01ffff58 (.itcm.bss):
// one translation unit, Thumb except vf6/vf7 and two ITCM functions (ARM). The functions stand in the reverse of
// their order in the ROM.
//
// GraphicsManager (0xb80 bytes, created by NitroMain, singleton pointer graphicsManager) is the 2D/3D graphics and text
// manager: VRAM and BG modes (vf2), fonts and glyphs (func_0204e580 maps characters to glyphs), palettes, lights,
// fog, and the ten resource tables (ResourceTable, one per table instance, keyed by an NameId id) that load
// models and animations from "graphics/" files. Its abstract base GraphicsManagerBase has 79 pure virtual functions.

// The unit's own .bss, 0x020f3640..0x020f56c0 (before the resource tables' s_instance copies, a later batch): the
// glyph table and the two screens' BG1 maps (func_020498cc fills them, vf3 loads them).
// REVISIT: match-only placement. The data items' size sort (docs, "The .bss order is the size sort's heapsort")
// gives the ROM's order of the .data constants only with the table made before <vector>'s nibble tables and the
// two maps between those and <string>'s items; defined anywhere in the file (289 places tried) they reshuffle the
// 2- and 4-byte .data items. The original's header items or order were probably not ours.
extern "C" {
unsigned char data_020f3640[128];
}
#include <vector>
extern "C" {
unsigned short data_020f36c0[64][32];
unsigned short data_020f46c0[64][32];
}

#include "unk_02046e5c.h"
#include "unk_0203df5c.h"
#include "unk_0208a344.h"
#include "unk_020f5720.h"
#include "unk_020f5724.h"
#include "unk_020f5728.h"

#include <nitro.h>
#include <stdarg.h>
#include <stdio.h>

// 0x80 (data_020da150, this unit's last .rodata word): the number of glyphs (func_0204e580 returns it less 1,
// func_020498cc loops over them, setTextColor recolours 32 bytes each). It is loaded, not folded, and comes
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
struct VideoPlayer;

extern "C" {
// pools (func_0207a784 takes a block, func_0207a6e4 gives one back)
extern Unk_020fbef4 mapPool;
extern Unk_020fbef4 visual3dPool;
extern Unk_020fbef4 data_020ff974;
extern Unk_020fbef4 particlePool;
extern Unk_020fbef4 particleContextPool;
extern Unk_020fbef4 mapContextPool;
extern Unk_020fbef4 visual3dContextPool;
extern Unk_020fbef4 data_020fc160;
extern Unk_020fbef4 extendedMapContextPool;
void func_0207a6e4(Unk_020fbef4* pool, void* p, u32 size, u32 b);

extern u8 data_020f3640[128];
extern u16 data_020f36c0[64][32];
extern u16 data_020f46c0[64][32];
extern u32 data_020ddfd4;
extern u32 data_020ddfd8;
extern u32 objCharShift[2];
extern u32 data_027e089c;
extern u32 data_027e08a0;
extern s32 loadingPaletteLevel;

void beginOamFrame(void);
void flushOam(int a);
void func_01ff95a0(void);
int func_01ffa9b4(Visual3dContext* p, u32 frame, u32 camera, BOOL a);
void drawVisualParticles(u32 frame, MtxFx43* m, std::vector<u32>* v);
void func_01ffc744(Unk_020fc150* p);
void func_02091624(Visual2dTileMapContextExtended* p);
void func_0207ebf8(u32 a);
void drawAffineMap(u32 a);
void hideAffineMap(Visual2dTileMapContextAffine* p);
void func_02089244(Visual2dTileMapContextAffine* p);
void func_0207f000(Visual2dTileMapContext* p);
void drawDebugShapes(void);
int func_02077294(void);
u8* toUpperLatin1(char* s);
void func_0207fe4c(Visual2dTileMapContext* p, u8 i, u16 v);

int func_020912f8(Visual2dTileMapContextExtended* p, int x, int y);
void func_02091344(Visual2dTileMapContextExtended* p, u32 a, u32 b);
void func_02091354(Visual2dTileMapContextExtended* p, int x, int y, u32 a);
void func_020915f4(Visual2dTileMapContextExtended* p);
void func_020913ac(Visual2dTileMapContextExtended* p, Visual2dSpriteContextFast* q, u32 a, u32 b);
void addSpriteToAffineMap(Visual2dTileMapContextAffine* a, Visual2dSpriteContextFast* b, u32 c, u8 d);
void getFirstVramTransfer(s32* a, s32* b, s32* c);

void func_02077290(int a);
void func_0207a5f0(Unk_0207a648* p);
void func_0207a600(Unk_0207a648* p, void* vram, u32 size, int engine);
u32 NNS_GfdGetLnkTexVramManagerWorkSize(u32 numMemBlk);
void NNS_GfdInitLnkTexVramManager(u32 szByte, u32 szByteFor4x4, void* pManagementWork, u32 szByteManagementWork,
                                  BOOL bUseAsDefault);
void NNS_GfdInitLnkPlttVramManager(u32 szByte, void* pManagementWork, u32 szByteManagementWork, BOOL bUseAsDefault);

void func_020548cc(Resource<GraphicsNames>* p);
void func_020548b4(Resource<GraphicsNames>* p);
void func_02053e08(Resource<GraphicsNames>* p);
}

void setLoadingAnimDma(s32 a, s32 b, s32 c);

// The wireless layer (src/unk_0206472c.cpp): getWirelessLayer gets or makes it, and the frame code calls its
// per-frame step. A view with that one member.
struct WirelessLayer {
    void update();
};
WirelessLayer* getWirelessLayer();

#include "nns_g3d_glb.h"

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
#include "unk_020fc150.h"
#include "unk_020fc1b4.h"

static inline VideoPlayer* getUnk_020fc1b4() {
    if (data_020fc1b4 == 0) {
        data_020fc1b4 = new VideoPlayer();
    }
    return data_020fc1b4;
}
static inline DebugDraw* getUnk_020f5728() {
    if (debugDraw == 0) {
        debugDraw = new DebugDraw();
    }
    return debugDraw;
}

#include "unk_020dd5b8.h"

// What func_0204ab30 and the ITCM frame code walk (data_020f5724, made by func_02058424): unk_14 is the next one.
struct Unk_02057a08_Elem : Unk_020578d4 {
    Unk_0203fb84_T<Unk_02057a08_Elem> unk_14;
    Unk_0203fb84_T<Unk_02057a08_Elem> func_0204d558();
};
struct Layer;  // src/unk_0203df5c.h
extern "C" Unk_02057a08_Elem** func_02057a0c(Layer* p);
extern "C" Unk_020f5724* data_020f5724;

// Defined here, in DTCM: the static initializer (__sinit_020d37dc) constructs them (0x0205330c) and registers
// their destructor (0x020532b8, element 0x020532d4) with the chain object at 0x027e04a4. Before them (the size
// sort: 1, 4, 12, 0x54 bytes) the mirror flag the frame code sets from unk_05 (sbc_tm.c's billboards and
// unk_020774f0.cpp's particles read it) and NitroMain's pointer to the graphics manager (0x027e04a0, read all over
// the game). REVISIT: that these two are this object's is read from their place and use (2026-12-10,
// docs/2026-12-10_dtcm_notes.md), not shown.
#include <nitro/dtcm_begin.h>
extern "C" Unk_027e04b0 data_027e04b0[3];
Unk_027e04b0 data_027e04b0[3];
u8 data_027e049c;  // the mirror flag (unk_05)
extern "C" GraphicsManager* graphicsManagerObject;
// EVIDENCE: NitroMain's own pointer to the GraphicsManager it creates (as the class, where graphicsManager is the
//   same object as GraphicsManagerBase); NitroMain and many files call the class's functions through it.
//   Was data_027e04a0.
GraphicsManager* graphicsManagerObject;
#include <nitro/dtcm_end.h>

// The tables' vector code (0x0204e8cc..0x020500b0) comes in the order the file first needs their classes:
// Unk_027e04b0 needs MapPaletteTable's, then these. This unused function (no code) stands for what did that.
static inline void func_classes() {
    (void)sizeof(ResourceTable<ModelTable>);
    (void)sizeof(ResourceTable<PvsTable>);
    (void)sizeof(ResourceTable<AnimTable>);
    (void)sizeof(ResourceTable<MapScreenTable>);
    (void)sizeof(ResourceTable<MapCharTable>);
    (void)sizeof(ResourceTable<SpriteAnimTable>);
    (void)sizeof(ResourceTable<SpriteCellTable>);
    (void)sizeof(ResourceTable<SpriteCharTable>);
    (void)sizeof(ResourceTable<SpritePaletteTable>);
}

// ======== the tables' template members ========

#include "unk_0204c114_impl.h"

// ======== the root, the abstract base and X (their constructors are inlined into the manager's) ========

template <class T>
inline GraphicsManagerHolder<T>::GraphicsManagerHolder() { graphicsManager = static_cast<T*>(this); }
template <class T>
inline GraphicsManagerHolder<T>::~GraphicsManagerHolder() { graphicsManager = 0; }
inline GraphicsManagerBase::GraphicsManagerBase() : unk_04(0), unk_05(0) {}


// ======== 0x0204e580: characters to glyph numbers ========

extern "C" u16 func_0204e580(char c) {
    char s[2] = {0, 0};
    s[0] = c;
    u8 ch = *toUpperLatin1(s);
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

GraphicsManager::GraphicsManager()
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

GraphicsManager::~GraphicsManager() {}

int GraphicsManager::vf15() { return func_02077294(); }

BOOL GraphicsManager::func_0204d8e4() {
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
    setClearColor(&c0);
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
    func_0207a6e4(&spritePool, func_0207a784(&spritePool, 88, 88), 88, 88);
    func_0207a6e4(&mapPool, func_0207a784(&mapPool, 120, 120), 120, 120);
    func_0207a6e4(&visual3dPool, func_0207a784(&visual3dPool, 144, 144), 144, 144);
    func_0207a6e4(&data_020ff974, func_0207a784(&data_020ff974, 76, 76), 76, 76);
    func_0207a6e4(&particlePool, func_0207a784(&particlePool, 64, 64), 64, 64);
    func_0207a6e4(&particleContextPool, func_0207a784(&particleContextPool, 44, 44), 44, 44);
    func_0207a6e4(&mapContextPool, func_0207a784(&mapContextPool, 224, 224), 224, 224);
    func_0207a6e4(&affineMapContextPool, func_0207a784(&affineMapContextPool, 128, 128), 128, 128);
    func_0207a6e4(&spriteContextPool, func_0207a784(&spriteContextPool, 80, 80), 80, 80);
    func_0207a6e4(&visual3dContextPool, func_0207a784(&visual3dContextPool, 120, 120), 120, 120);
    func_0207a6e4(&data_020fc160, func_0207a784(&data_020fc160, 68, 68), 68, 68);
    ResourceTable<MapPaletteTable>::reserve(32);
    ResourceTable<MapScreenTable>::reserve(32);
    ResourceTable<MapCharTable>::reserve(32);
    ResourceTable<SpritePaletteTable>::reserve(80);
    ResourceTable<SpriteAnimTable>::reserve(80);
    ResourceTable<SpriteCellTable>::reserve(80);
    ResourceTable<SpriteCharTable>::reserve(80);
    ResourceTable<PvsTable>::reserve(0x180);
    ResourceTable<ModelTable>::reserve(0x180);
    ResourceTable<AnimTable>::reserve(8);
    unk_B74.reserve(64);
    getUnk_020f5728();
    getUnk_020fc150();
    GX_DispOn();
    GXS_DispOn();
    beginOamFrame();
    return TRUE;
}

void GraphicsManager::setMainOnBottom(u8 v) {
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
// entries of the tables before modelExists..loadSprite did. It only fixes the order of the nine zero temporaries in .data
// (0x020dd440..0x020dd460): the compiler sorts each batch of data objects by size with MSL's heapsort, so
// equal-sized items come out in an order set by when each was created; func_0204c04c<T> creates table T's
// temporary when the first function needing it is compiled. The ROM's order (e0 e4 d0 d4 c0 cc d8 c4 dc) comes
// from this creation order (dc c4 e4 e0 d4 c0 d8 d0 cc) with this file's other data (it was d8 dc e4 c4 e0 cc d0 d4
// c0 before the DTCM data_027e049c and graphicsManagerObject joined the batch, 2026-12-10): the permutation depends on
// every item's size and place, so adding or moving a data item changes which order is needed. The heapsort
// compares sizes only, so the permutation of these slots can be read off one compile and inverted. Where it stands
// matters too: anywhere from the root's section to here it gives .rodata's three vectors (func_0204d574's) the ROM's
// order.
// REVISIT: stand-in. Which original functions created these temporaries first is not known (unused functions of
// this object the link removed, most likely). Try the overlays' callers of the tables' functions; when found,
// replace this and re-check .data 0x020dd440..0x020dd460.
void func_tables_standin(const NameId<GraphicsNames>& a, const NameId<AnimNames>& b,
                         const NameId<MapNames>& c, const NameId<SpriteNames>& d) {
    ResourceTable<SpritePaletteTable>::Single::getInstance()->get(d, 0);
    ResourceTable<SpriteCellTable>::Single::getInstance()->get(d, 0);
    ResourceTable<MapCharTable>::Single::getInstance()->get(c, 0);
    ResourceTable<MapPaletteTable>::Single::getInstance()->get(c, 0);
    ResourceTable<ModelTable>::Single::getInstance()->get(a, 0);
    ResourceTable<SpriteCharTable>::Single::getInstance()->get(d, 0);
    ResourceTable<MapScreenTable>::Single::getInstance()->get(c, 0);
    ResourceTable<AnimTable>::Single::getInstance()->get(b, 0);
    ResourceTable<PvsTable>::Single::getInstance()->get(a, 0);
}

void GraphicsManager::func_0204d574() {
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

BOOL GraphicsManager::vf6(u32 a, const VecFx32* pWorld, int* px, int* py) {
    func_01ff8484((Camera*)a, 0);
    return NNS_G3dWorldPosToScrPos(pWorld, px, py) == 0;
}

BOOL GraphicsManager::vf7(u32 a, int px, int py, VecFx32* pNear, VecFx32* pFar) {
    func_01ff8484((Camera*)a, 0);
    return NNS_G3dScrPosToWorldLine(px, py, pNear, pFar) == 0;
}

#include <nitro/codereset.h>

// ======== 0x0204d2a4 .. 0x0204bf70: the resource-loading virtuals ========
// Inlining: a function inlined into another does not get the calls in its own body inlined (addUser in
// addUser, func_0204d208/func_0204d138 in get, func_0204d050_a/release/_c in animExists/modelExists); that is what
// makes the copies of the small functions (size, capacity, the pointer's members, ...) and keeps strcpy a call.


BOOL GraphicsManager::modelExists(const NameId<GraphicsNames>& k) {
    if (ResourceTable<ModelTable>::func_0204d050_a(k)) {
        return TRUE;
    }
    ResourceTable<ModelTable>::release(k);
    char path[256];
    // Through a pointer: strcpy with the literal itself is expanded inline, the ROM calls it.
    // REVISIT: the pointer is only there to keep strcpy a call. The original may have had the directory
    // elsewhere (a constant, a macro, a member) or used another copy function.
    const char* const dir = "graphics/";
    strcpy(path, dir);
    strcat(path, const_cast<NameId<GraphicsNames>&>(k).c_str());
    strcat(path, ".pvs");
    if (fileSystem->exists(path)) {
        return TRUE;
    }
    path[strlen(path) - 3] = 0;
    strcat(path, "nsbmd");
    return fileSystem->exists(path);
}

BOOL GraphicsManager::animExists(const NameId<AnimNames>& k) {
    if (ResourceTable<AnimTable>::func_0204d050_a(k)) {
        return TRUE;
    }
    ResourceTable<AnimTable>::release(k);
    char path[256];
    // Through a pointer: strcpy with the literal itself is expanded inline, the ROM calls it.
    // REVISIT: the pointer is only there to keep strcpy a call. The original may have had the directory
    // elsewhere (a constant, a macro, a member) or used another copy function.
    const char* const dir = "graphics/";
    strcpy(path, dir);
    strcat(path, const_cast<NameId<AnimNames>&>(k).c_str());
    strcat(path, ".nsbca");
    return fileSystem->exists(path);
}

void GraphicsManager::loadModel(const NameId<GraphicsNames>& k, BOOL flag) {
    ResourceTable<PvsTable>::Single::getInstance()->get(k, 0);
    ResourceTable<ModelTable>::Single::getInstance()->get(k, flag ? true : false);
}

void GraphicsManager::loadAnim(const NameId<AnimNames>& k) {
    ResourceTable<AnimTable>::Single::getInstance()->get(k, 0);
}

void GraphicsManager::loadPvsModels(const NameId<GraphicsNames>& k) {
    ResourceTable<PvsTable>::Handle h = ResourceTable<PvsTable>::Single::getInstance()->get(k, 0);
    BOOL ok = FALSE;
    if (h.p.ptr != 0 && h.p.ptr->loaded != 0) {
        ok = TRUE;
    }
    if (ok) {
        PvsData* o = static_cast<PvsData*>(h.p.ptr);
        if (o->hasTextureBatch != 0) {
            NameId<GraphicsNames> n(o->textureBatch.c_str());
            ResourceTable<ModelTable>::Single::getInstance()->get(n, 0);
        }
        std::vector<NameId<GraphicsNames> >& v = o->modelNames;
        u32 cnt = v.size();
        for (u32 i = 0; i < cnt; i++) {
            ResourceTable<ModelTable>::Single::getInstance()->get(v[i], 0);
        }
        h.reset();
    }
}

void GraphicsManager::loadMap(const NameId<MapNames>& k, BOOL flag) {
    if (flag) {
        ResourceTable<MapPaletteTable>::Single::getInstance()->get(k, 0);
    }
    ResourceTable<MapScreenTable>::Single::getInstance()->get(k, 0);
    ResourceTable<MapCharTable>::Single::getInstance()->get(k, 0);
}

void GraphicsManager::loadSpritePalette(const NameId<SpriteNames>& k) {
    ResourceTable<SpritePaletteTable>::Single::getInstance()->get(k, 0);
}

// ======== 0x0204bde8 .. 0x0204ab30 ========

void GraphicsManager::loadSprite(const NameId<SpriteNames>& k) {
    ResourceTable<SpriteCellTable>::Single::getInstance()->get(k, 0);
    ResourceTable<SpriteCharTable>::Single::getInstance()->get(k, 0);
}

void GraphicsManager::releaseModel(const NameId<GraphicsNames>& k) {
    ResourceTable<PvsTable>::Handle h = ResourceTable<PvsTable>::Single::getInstance()->get(k, 0);
    BOOL ok = FALSE;
    PvsData* o = static_cast<PvsData*>(h.p.ptr);
    if (o != 0 && o->loaded != 0) {
        ok = TRUE;
    }
    if (ok) {
        if (o->hasTextureBatch != 0) {
            NameId<GraphicsNames> n(o->textureBatch.c_str());
            ResourceTable<ModelTable>::release(n);
        }
        std::vector<NameId<GraphicsNames> >& v = o->modelNames;
        u32 cnt = v.size();
        for (u32 i = 0; i < cnt; i++) {
            ResourceTable<ModelTable>::release(v[i]);
        }
        h.reset();
    }
    ResourceTable<ModelTable>::release(k);
    ResourceTable<PvsTable>::release(k);
}

void GraphicsManager::releaseAllModels() {
    ResourceTable<ModelTable>::releaseAll();
    ResourceTable<PvsTable>::releaseAll();
}

void GraphicsManager::releaseAnim(const NameId<AnimNames>& k) {
    ResourceTable<AnimTable>::release(k);
}

void GraphicsManager::releaseAllAnims() {
    ResourceTable<AnimTable>::releaseAll();
}

void GraphicsManager::releaseAll2d() {
    releaseAllMaps();
    ResourceTable<SpritePaletteTable>::releaseAll();
    ResourceTable<SpriteAnimTable>::releaseAll();
    ResourceTable<SpriteCellTable>::releaseAll();
    ResourceTable<SpriteCharTable>::releaseAll();
}

void GraphicsManager::releaseAllMaps() {
    ResourceTable<MapPaletteTable>::releaseAll();
    ResourceTable<MapScreenTable>::releaseAll();
    ResourceTable<MapCharTable>::releaseAll();
}

void GraphicsManager::setClearColor(const Unk_020dd464_7B8* c) {
    G3X_SetClearColor(GX_RGB(c->unk_00 / 0x84, c->unk_04 / 0x84, c->unk_08 / 0x84), c->unk_0C * 31 / 0x1000, 0x7fff,
                      63, FALSE);
}

void GraphicsManager::func_0204ae7c(u32 x) {
    for (u32* p = &*unk_018.begin(); p != &*unk_018.end(); p++) {
        if (*p == x) {
            return;
        }
    }
    unk_018.push_back(x);
}

void GraphicsManager::func_0204ae04(u32 x) {
    for (u32* p = &*unk_024.begin(); p != &*unk_024.end(); p++) {
        if (*p == x) {
            return;
        }
    }
    unk_024.push_back(x);
}

void GraphicsManager::vf52(const NameId<GraphicsNames>& k, int b) {
    ModelHandle h = ResourceTable<ModelTable>::Single::getInstance()->get(k, 0);
    Resource<GraphicsNames>* o = h.p.ptr;
    if (o != 0 && o != 0 && o->loaded != 0) {
        unk_B74.push_back(h);
        func_020548b4(o);
        if (b == 0) {
            func_02053e08(o);
        }
    }
}

void GraphicsManager::vf53() {
    u32 n = unk_B74.size();
    for (u32 i = 0; i < n; i++) {
        func_020548cc(unk_B74[i].p);
    }
    unk_B74.clear();
}

Unk_02077d68* GraphicsManager::func_0204ac04(int a, int i) {
    if (a != 0) {
        return unk_5EC[i];
    }
    return unk_5DC[i];
}

Unk_0207841c* GraphicsManager::func_0204abf0(int i) {
    return &unk_294[i];
}

Unk_0207841c* GraphicsManager::func_0204abe0(int i) {
    return &unk_06C[i];
}

Unk_0207a648* GraphicsManager::func_0204abd0(int i) {
    return &unk_710[i];
}

// ======== ITCM (0x01ff842c .. 0x01ff9748) ========
// vf10 (vtable slot 10), 0x01ff8484 (projection and camera, ARM), the frame code 0x01ff897c (ARM), the HBlank handler
// 0x01ff95a0 and std::sort's copy 0x01ff95f4 (instantiated here, so in .itcm, Thumb). The functions before
// 0x01ff842c (0x01ff831c, NitroMain's VBlank handler, and its DMA callback) are another object's. Where the block
// stands decides where the inline functions' copies it shares with .text code go: a copy is in the section of the
// first function that needs it and comes after the last one: anywhere from loadAnim to here, the copies the frame
// code shares with .text code (NameId<GraphicsNames>'s, Unk_020dd5b8's destructor) are .text ones placed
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
static inline void Unk_flush018(GraphicsManager* m) {
    if (m->unk_018.size() != 0) {
        for (u32* q = &*m->unk_018.begin(); q != &*m->unk_018.end(); q++) {
            func_0207ebf8(*q);
        }
        m->unk_018.clear();
    }
}
static inline void Unk_flush024(GraphicsManager* m) {
    if (m->unk_024.size() != 0) {
        for (u32* q = &*m->unk_024.begin(); q != &*m->unk_024.end(); q++) {
            drawAffineMap(*q);
        }
        m->unk_024.clear();
    }
}

#include <nitro/code32.h>

// The frame: 3D state, then each layer of data_020f5724 with its camera and viewport and its objects by type,
// the 2D objects sorted, then the buffers swapped and the blends and the capture set for the next frame.
void GraphicsManager::func_01ff897c() {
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
    beginOamFrame();
    if (unk_768) {
        func_0204d574();
    }
    if (data_020f5724 == 0) {
        data_020f5724 = new Unk_020f5724();
    }
    Unk_020f5724* p = data_020f5724;
    for (std::vector<Layer*>::iterator it = p->unk_00.begin(); it != p->unk_00.end(); it++) {
        Layer* layer = *it;
        if (!layer->unk_2C) {
            continue;
        }
        unk_008 = (u32)layer->camera.ptr;
        if (unk_008) {
            func_01ff8484((Camera*)unk_008, layer);
        }
        NNS_G3dGlb.prmViewPort =
            layer->viewportX1 | (layer->viewportY1 << 8) | (layer->viewportX2 << 16) | (layer->viewportY2 << 24);
        Unk_02057a08_Elem** arr = func_02057a0c(layer);
        u32 n = func_02057a08(layer);
        for (u32 i = 0; i < n; i++) {
            Unk_02057a08_Elem* e = arr[i];
            if (e == 0 || e->unk_04 != 3 || e->unk_10) {
                continue;
            }
            Visual2dMap* e3 = (Visual2dMap*)e;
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
                    hideAffineMap((Visual2dTileMapContextAffine*)e->unk_0C);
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
                    BOOL first = ((Visual3d*)e)->unk_86_5;
                    Unk_02057a08_Elem* c = e;
                    while (c != 0 && done == 0) {
                        Visual3d* e1 = (Visual3d*)c;
                        Visual3dContext* obj = (Visual3dContext*)e1->unk_0C;
                        if (obj != 0 && obj->unk_08 != e1->unk_1C.id) {
                            delete (Unk_020dd5b8*)obj;
                            obj = 0;
                        }
                        if (obj == 0) {
                            obj = new (visual3dContextPool) Visual3dContext(e1->unk_1C, e1);
                            e1->unk_0C = (Unk_020dd5b8*)obj;
                        }
                        if (c->unk_10) {
                            done = func_01ffa9b4(obj, unk_010, unk_008, !first);
                        }
                        first = FALSE;
                        c = c->func_0204d558();
                    }
                } else if (type == 4 && unk_748 != 7) {
                    if (((Unk_02057a08_E4*)e)->drawImmediately) {
                        unk_060[0] = (u32)e;
                        drawVisualParticles(unk_010, &((Camera*)unk_008)->matrix, &unk_060);
                    } else {
                        // REVISIT: unk_03C is a vector<u32> holding element pointers, and the pun gives the
                        // ROM's code (the element is stored, then passed by address). Its real element type is
                        // probably a pointer; see the std::vector<u32> stand-in in unk_02046e5c.h.
                        unk_03C.push_back(*(u32*)&e);
                    }
                } else if (type == 2) {
                    Visual2dSprite* o = (Visual2dSprite*)e;
                    if (o->depth == 0) {
                        unk_054.push_back(o);
                    } else {
                        unk_048.push_back(o);
                    }
                } else if (type == 3) {
                    Visual2dMap* e3 = (Visual2dMap*)e;
                    if (e3->unk_6D_7) {
                        Visual2dTileMapContextAffine* q = (Visual2dTileMapContextAffine*)e3->unk_0C;
                        if (q == 0) {
                            if (!e3->unk_6D_2) {
                                continue;
                            }
                            q = new (affineMapContextPool) Visual2dTileMapContextAffine(&e3->unk_38, e3, 0);
                            e3->unk_0C = (Unk_020dd5b8*)q;
                        }
                        func_02089244(q);
                    } else {
                        Visual2dTileMapContext* q = (Visual2dTileMapContext*)e3->unk_0C;
                        if (q == 0) {
                            if (!e3->unk_6D_2) {
                                continue;
                            }
                            q = new (mapContextPool) Visual2dTileMapContext(&e3->unk_38, e3);
                            e3->unk_0C = (Unk_020dd5b8*)q;
                        }
                        func_0207f000(q);
                    }
                }
            } else if (e->unk_04 == 2) {
                Visual2dSpriteContextFast* q = (Visual2dSpriteContextFast*)((Visual2dSprite*)e)->unk_0C;
                if (q != 0 && q->unk_38 != -1) {
                    q->freeVram();
                }
            }
        }
        if (unk_048.size() != 0 || unk_054.size() != 0) {
            std::sort(unk_048.begin(), unk_048.end());
            for (int k = 0; k < 2; k++) {
                std::vector<Unk_020dd464_48>& v = k == 0 ? unk_048 : unk_054;
                u32 m = v.size();
                for (int j = 0; j < m; j++) {
                    v[j].unk_00->getContext()->drawSprite();
                }
            }
            unk_048.clear();
            unk_054.clear();
        }
        if (unk_008 && unk_03C.size() != 0) {
            drawVisualParticles(unk_010, &((Camera*)unk_008)->matrix, &unk_03C);
            unk_03C.clear();
        }
    }
    drawDebugShapes();
    for (u32 i = 0; i < 8; i++) {
        if (unk_87C[i]) {
            ((Visual2dSpriteContextFast*)unk_87C[i]->unk_0C)->drawSprite();
        }
    }
    func_02049140();
    if (getUnk_020fc1b4()->func_0207cd60()) {
        getUnk_020fc1b4()->func_0207cd60();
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
    getWirelessLayer()->update();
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
    getUnk_020fc1b4()->func_0207cd10();
    Unk_flush018(this);
    Unk_flush024(this);
    flushOam(unk_90E);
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

void GraphicsManager::func_01ff8484(Camera* c, Layer* v) {
    NNS_G3dGlbPerspectiveW(c->fovSin, c->fovCos, c->aspect, c->nearClip, c->farClip, FX32_ONE);
    MtxFx43 m;
    MI_CpuCopyFast(&c->matrix, &m, sizeof(MtxFx43));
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
    s32 half = c->fov / 2;
    fx32 dy = v->viewportY2 - v->viewportY1;
    fx32 dx = v->viewportX2 - v->viewportX1;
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
    MI_CpuCopyFast(&c->matrix, &r, sizeof(MtxFx43));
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

void GraphicsManager::vf10(int i, const VecFx32* a, const Unk_020dd464_7B8* b) {
    NNS_G3dGlbLightVector((GXLightId)i, (fx16)a->x, (fx16)a->y, (fx16)a->z);
    NNS_G3dGlbLightColor((GXLightId)i, GX_RGB(b->unk_00 / 0x84, b->unk_04 / 0x84, b->unk_08 / 0x84));
}

#include <nitro/itcm_end.h>

void GraphicsManager::func_0204ab30() {
    if (data_020f5724 == 0) {
        data_020f5724 = new Unk_020f5724();
    }
    Unk_020f5724* p = data_020f5724;
    for (std::vector<Layer*>::iterator it = p->unk_00.begin(); it != p->unk_00.end(); it++) {
        Layer* q = *it;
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

void GraphicsManager::vf2(int mode) {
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
        unk_904[0] = new (extendedMapContextPool) Visual2dTileMapContextExtended(2);
    }
    if (unk_90C) {
        func_02077b94(&unk_4BC[4], 1, (void*)(HW_DB_BG_VRAM + 0x4000), 0x8000, 32, 1);
        unk_5EC[2] = &unk_4BC[4];
    } else if (unk_8E6[1]) {
        func_02077b94(&unk_4BC[4], 1, (void*)HW_DB_BG_VRAM, 0xc000, 64, 0);
        func_02077b94(&unk_4BC[5], 1, (void*)(HW_DB_BG_VRAM + 0x10000), 0xc000, 64, 0);
        unk_5EC[2] = &unk_4BC[4];
        unk_5EC[3] = &unk_4BC[5];
        unk_904[1] = new (extendedMapContextPool) Visual2dTileMapContextExtended(6);
    }
    GX_SetOBJVRamModeChar(mainObjSize > 0x10000 ? GX_OBJVRAMMODE_CHAR_1D_128K
                          : mainObjSize > 0x8000 ? GX_OBJVRAMMODE_CHAR_1D_64K
                                                 : GX_OBJVRAMMODE_CHAR_1D_32K);
    GXS_SetOBJVRamModeChar(subObjSize > 0x10000 ? GX_OBJVRAMMODE_CHAR_1D_128K
                           : subObjSize > 0x8000 ? GX_OBJVRAMMODE_CHAR_1D_64K
                                                 : GX_OBJVRAMMODE_CHAR_1D_32K);
    objCharShift[0] = mainObjSize > 0x10000 ? 2 : mainObjSize > 0x8000 ? 1 : 0;
    objCharShift[1] = subObjSize > 0x10000 ? 2 : subObjSize > 0x8000 ? 1 : 0;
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

void GraphicsManager::vf48(u32 i, u8 a, Unk_020dd464_7B8 b, Unk_020dd464_7B8 c, Unk_020dd464_7B8 d) {
    if (i <= 3) {
        unk_7B8[i] = b;
        unk_7F8[i] = c;
        unk_838[i] = d;
        unk_878[i] = a;
    }
}

u8 GraphicsManager::func_02049bd8(u32 i, Unk_020dd464_7B8* a, Unk_020dd464_7B8* b, Unk_020dd464_7B8* c) {
    if (i > 3) {
        return 0;
    }
    *a = unk_7B8[i];
    *b = unk_7F8[i];
    *c = unk_838[i];
    return unk_878[i];
}

void GraphicsManager::vf49(u32 a, Unk_020dd464_7B8 color, s32 b, int c) {
    G3X_SetFogColor(GX_RGB(color.unk_00 / 0x84, color.unk_04 / 0x84, color.unk_08 / 0x84), 0);
    unk_8A4 = a;
    unk_89C = b;
    unk_8A0 = c;
}

void GraphicsManager::func_020499d8() {
    if (unk_730 != 0) {
        return;
    }
    unk_730 = new MapScreen();
    unk_734 = new MapCharacters();
    unk_738 = new MapPalette();
    unk_730->func_020714c8(0x20, 0x20);
    unk_734->func_0207197c((void*)data_020ddfd8);
    unk_738->func_02070f2c(data_020ddfd4);
    unk_73C = (u32)unk_730->unk_18.unk_1C;
    unk_740 = unk_734->unk_18->unk_14;
    unk_744 = (u32)unk_738->unk_18->unk_0C;
    MI_CpuClearFast(data_020f46c0, sizeof(data_020f46c0));
    MI_CpuClearFast(data_020f36c0, sizeof(data_020f36c0));
}

void GraphicsManager::func_020498cc() {
    for (int i = 0; i < 16; i++) {
        unk_688[0][i] = -1;
        unk_688[1][i] = -1;
        unk_608[0][i] = 0;
        unk_608[1][i] = 0;
    }
    for (int j = 0; j < 2; j++) {
        s32 n = func_02078394(&unk_294[j], unk_738, 7, 0);
        if (n != -1) {
            unk_738->unk_24[j][7] = n;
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

void GraphicsManager::vf27(int a) {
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

void GraphicsManager::vf28(int a) {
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
inline void GraphicsManager::func_02049744_inl(int s, int a) {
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

void GraphicsManager::vf29(int a) {
    func_02049744_inl(0, a);
}

void GraphicsManager::vf30(int a) {
    func_02049744_inl(1, a);
}

// ======== 0x02049684 .. 0x020485b0 ========

void GraphicsManager::printMain(int x, int y, int color, const char* fmt, ...) {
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

void GraphicsManager::vf17(int x, int y, int color, const char* fmt, ...) {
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

void GraphicsManager::printSub(int x, int y, int color, const char* fmt, ...) {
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

void GraphicsManager::vf19(int x, int y, int color, const char* fmt, ...) {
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

void GraphicsManager::setTextColor(u32 color, int sel) {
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

void GraphicsManager::printMainCentered(int y, int color, const char* fmt, ...) {
    char buf[33];
    va_list va;
    va_start(va, fmt);
    vsnprintf(buf, 33, fmt, va);
    int len = strlen(buf);
    printMain(16 - (len >> 1), y, color, buf);
}

void GraphicsManager::printSubCentered(int y, int color, const char* fmt, ...) {
    char buf[33];
    va_list va;
    va_start(va, fmt);
    vsnprintf(buf, 33, fmt, va);
    int len = strlen(buf);
    printSub(16 - (len >> 1), y, color, buf);
}

void GraphicsManager::vf23(s32 a, s32 b) {
    unk_8D0[0] = 1;
    unk_8D4 = a;
    unk_8D8 = b;
}

void GraphicsManager::vf24(s32 a, s32 b) {
    unk_8D0[1] = 1;
    unk_8DC = a;
    unk_8E0 = b;
}

void GraphicsManager::func_02049140() {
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

void GraphicsManager::setBlendAlpha(u32 a, s32 b, s32 c, s32 d, u8 sub) {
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

void GraphicsManager::setBrightness(u32 a, s32 b, BOOL sub) {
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

void GraphicsManager::setLoadingSprites(Visual2dSprite** objs, u32 n, int mode, u8 flag) {
    for (u32 i = 0; i < n; i++) {
        unk_87C[i] = objs[i];
    }
    if (n != 0) {
        G2_SetBlendBrightness(63, 16);
        OS_WaitVBlankIntr();
        if (flag) {
            beginOamFrame();
            flushOam(0);
            clearSpritePalette(0);
        }
        G3_SwapBuffers(GX_SORTMODE_MANUAL, GX_BUFFERMODE_W);
        for (u32 i = 0; i < n; i++) {
            if (unk_87C[i]) {
                Visual2dSpriteContextFast* q = (Visual2dSpriteContextFast*)unk_87C[i]->unk_0C;
                if (q == 0) {
                    q = new (spriteContextPool) Visual2dSpriteContextFast(&unk_87C[i]->cellsName, unk_87C[i]);
                }
                unk_87C[i]->unk_0C = (Unk_020dd5b8*)q;
                q->drawSprite();
            }
        }
        s32 a = 0;
        s32 b = 0;
        s32 c = 0;
        getFirstVramTransfer(&a, &b, &c);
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
            loadingPaletteLevel = 0;
        } else {
            loadingPaletteLevel = -1;
        }
        flushOam(0);
        setLoadingAnimDma(a, b, c);
    } else {
        for (u32 i = 0; i < 8; i++) {
            unk_87C[i] = 0;
        }
        unk_A14 = 0;
        setLoadingAnimDma(0, 0, 0);
        OS_WaitVBlankIntr();
        G2_SetBlendBrightness(63, 16);
    }
}

void GraphicsManager::vf51(int i, s32 v) {
    if (i >= 0 && i < sizeof(unk_87C) / sizeof(unk_87C[0])) {
        Visual2dSprite* o = unk_87C[i];
        if (o != 0) {
            Visual2dSpriteContextFast* q = (Visual2dSpriteContextFast*)o->unk_0C;
            if (q != 0) {
                o->animated = 0;
                o->cell = v;
                q->drawSprite();
            }
        }
    }
}

BOOL GraphicsManager::vf54(const NameId<GraphicsNames>& k, VecFx32* out) {
    ModelHandle h = ResourceTable<ModelTable>::Single::getInstance()->get(k, 0);
    bool ok = h.p.ptr != 0 && h.p.ptr->loaded != 0;
    Model* o = static_cast<Model*>(h.p.ptr);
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

void GraphicsManager::vf55(Visual2dSprite* obj, u32 a) {
    if (unk_8EC != 0) {
        obj->getContext()->stampCell((const fx32*)a, unk_8EC, unk_8E8);
        unk_900 = 1;
    }
}

void GraphicsManager::vf56(const VecFx32* pos) {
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

void GraphicsManager::vf57(const VecFx32* a, const VecFx32* b) {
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

void GraphicsManager::vf58() {
    GXS_SetVisiblePlane(GXS_GetVisiblePlane() | GX_PLANEMASK_BG3);
    MI_CpuClearFast(unk_8E8, 0x20000);
    MI_CpuClearFast(unk_8EC, 0x2000);
    unk_900 = 1;
}

void GraphicsManager::func_02048714() {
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

void GraphicsManager::vf59(Unk_020486a8_A* a, Visual2dSprite* b, u32 c, u8 d) {
    addSpriteToAffineMap(a->getContext(), b->getContext(), c, d);
}

void GraphicsManager::vf60(Visual2dSprite* obj, u32 a, u32 b) {
    Visual2dSpriteContextFast* q = obj->getContext();
    if (unk_904[obj->screen] != 0) {
        func_020913ac(unk_904[obj->screen], q, a, b);
    }
}

void GraphicsManager::vf61(int i) {
    if (unk_904[i] != 0) {
        func_020915f4(unk_904[i]);
    }
}

void GraphicsManager::vf62(const VecFx32* pos, u32 a, int i) {
    if (unk_904[i] != 0) {
        func_02091354(unk_904[i], pos->x >> 12, pos->y >> 12, a);
    }
}

void GraphicsManager::vf63(u32 a, u32 b, int i) {
    if (unk_904[i] != 0) {
        func_02091344(unk_904[i], a, b);
    }
}

int GraphicsManager::vf64(const VecFx32* pos, int i) {
    if (unk_904[i] != 0) {
        return func_020912f8(unk_904[i], pos->x >> 12, pos->y >> 12);
    }
    return 0;
}

BOOL GraphicsManager::func_020485b0() {
    if (unk_748 != 6) {
        return TRUE;
    }
    return FALSE;
}

// ======== 0x0204820c .. 0x02046db4 ========

void GraphicsManager::vf67(u32 a, int b, const NameId<MapNames>& id, u8 sub) {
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
    ResourceTable<MapPaletteTable>::Handle h = ResourceTable<MapPaletteTable>::Single::getInstance()->get(id, 0);
    MapPalette* p = static_cast<MapPalette*>(h.p.ptr);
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
        found->unk_18.reset();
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

void GraphicsManager::vf68() {
    if (unk_A31) {
        OS_DisableIrqMask(2);
    }
    unk_A31 = 0;
    for (u32 i = 0; i < 3; i++) {
        Unk_027e04b0& e = data_027e04b0[i];
        e.unk_18.reset();
        e.unk_04 = 0;
        e.unk_08 = 0;
        e.unk_00 = 0x10000;
        e.unk_0C = -1;
        e.unk_10 = 0;
        e.unk_14 = 0;
    }
}

void GraphicsManager::vf69(BOOL sub, int start, int count, const void* src) {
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

void GraphicsManager::func_02047ffc() {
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

void GraphicsManager::vf65(const u8* str, s32 a, s32 b, s32 c, u8 d, s32 e) {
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
        formatString((char*)unk_914, 0x100, "%s", str);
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
    printMain(0, unk_A20, unk_A24, (char*)buf);
}

void GraphicsManager::vf66(s32 v) { unk_A28 = v; }

void GraphicsManager::func_02047d30() {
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
        printMain(i, unk_A20, unk_A24, c);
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

u8 GraphicsManager::func_02047d24(int i) { return unk_8E6[i]; }

void GraphicsManager::setSpritePalette(const NameId<SpriteNames>& id, int which) {
    Unk_0207841c& t = unk_06C[which];
    ResourceTable<SpritePaletteTable>::Handle h = ResourceTable<SpritePaletteTable>::Single::getInstance()->get(id, 0);
    SpritePaletteView* o = static_cast<SpritePaletteView*>(h.p.ptr);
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

void GraphicsManager::clearSpritePalette(BOOL which) {
    if (which) {
        data_027e089c = 0;
    } else {
        data_027e08a0 = 0;
    }
}

void GraphicsManager::vf74(Visual2dMap* p, u32 i, u16 v) {
    if (p == 0) {
        unk_294[1].unk_108[i] = v;
        unk_294[0].unk_108[i] = v;
        return;
    }
    Visual2dTileMapContext* q = (Visual2dTileMapContext*)p->unk_0C;
    if (q == 0) {
        q = new (mapContextPool) Visual2dTileMapContext(&p->unk_38, p);
        p->unk_0C = (Unk_020dd5b8*)q;
    }
    func_0207fe4c(q, i, v);
}

BOOL GraphicsManager::copySpritePalette(const NameId<SpriteNames>& id, void* dst, int start, int count) {
    ResourceTable<SpritePaletteTable>::Handle h = ResourceTable<SpritePaletteTable>::Single::getInstance()->get(id, 0);
    if (h.p.ptr != 0) {
        MIi_CpuCopy16(static_cast<SpritePaletteView*>(h.p.ptr)->unk_14->unk_0C + start, dst, count * 2);
        return TRUE;
    }
    return FALSE;
}

BOOL GraphicsManager::copyMapPalette(const NameId<MapNames>& id, void* dst, int start, int count) {
    ResourceTable<MapPaletteTable>::Handle h = ResourceTable<MapPaletteTable>::Single::getInstance()->get(id, 0);
    if (h.p.ptr != 0) {
        MIi_CpuCopy16(static_cast<MapPalette*>(h.p.ptr)->unk_18->unk_0C + start, dst, count * 2);
        return TRUE;
    }
    return FALSE;
}

void GraphicsManager::vf79(const NameId<GraphicsNames>& id) {
    ModelHandle h = ResourceTable<ModelTable>::Single::getInstance()->get(id, 0);
    if (h.isLoaded()) {
        func_02053e08(h.p.ptr);
    }
}

void GraphicsManager::vf80(Visual3d* p) {
    if (p != 0 && p->unk_0C == 0) {
        Visual3dContext* q = new (visual3dContextPool) Visual3dContext(p->unk_1C, p);
        p->unk_0C = (Unk_020dd5b8*)q;
    }
}

void GraphicsManager::vf78(u8 v) { unk_90E = v; }
u8 GraphicsManager::vf77() { return unk_784; }
BOOL GraphicsManager::vf76() { return unk_788 < 15; }
u8 GraphicsManager::vf75() { return unk_785; }
void GraphicsManager::vf47(u8 a, u8 b) {
    unk_7B5 = a;
    unk_7B6 = b;
}

u8 GraphicsManager::vf82() { return unk_014[1]; }
u8 GraphicsManager::vf81() { return unk_014[0]; }
void GraphicsManager::vf26(u8 v) { unk_014[1] = v; }
void GraphicsManager::vf25(u8 v) { unk_014[0] = v; }
u32 GraphicsManager::vf14() { return unk_774; }
u32 GraphicsManager::vf13() { return unk_770; }
u32 GraphicsManager::vf12() { return unk_76C; }
void GraphicsManager::vf11(u8 v) { unk_769 = v; }
void GraphicsManager::vf8(u8 v) { unk_00C = v; }
u8 GraphicsManager::vf5() { return unk_90F; }
u32 GraphicsManager::vf3() { return unk_748; }

// 0x02046db4 (std::operator+(const string&, const char*)) and 0x02046e28 (string::replace) are not this unit's:
// instantiating them here brings do_replace/reserve and their strings into this pool, which the ROM's (0x020dd894)
// does not have. They are src/unk_02043858.cpp's last copies.

