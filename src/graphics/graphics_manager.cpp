// 0x02046e5c..0x02053314 (.text; game code up to 0x0204e844, then template copies), 0x020d37dc (.init, __sinit),
// 0x020da12c..0x020da154 (.rodata), 0x020db5f0 (.ctor), 0x020dd440..0x020dd8e8 (.data), 0x020f3640..0x020f56e8
// (.bss), DTCM 0x027e049c..0x027e0504, ITCM 0x01ff842c..0x01ff9748 (.itcm) and 0x01ffff20..0x01ffff58 (.itcm.bss):
// one translation unit, Thumb except worldToScreen/screenToWorldLine and two ITCM functions (ARM). The functions stand in the reverse of
// their order in the ROM.
//
// GraphicsManager (0xb80 bytes, created by NitroMain, singleton pointer graphicsManager) is the 2D/3D graphics and text
// manager: VRAM and BG modes (setDisplayMode), fonts and glyphs (charToGlyph maps characters to glyphs), palettes, lights,
// fog, and the ten resource tables (ResourceTable, one per table instance, keyed by an NameId id) that load
// models and animations from "graphics/" files. Its abstract base GraphicsManagerBase has 79 pure virtual functions.

// The unit's own .bss, 0x020f3640..0x020f56c0 (before the resource tables' s_instance copies, a later batch): the
// shininess table and the two screens' BG1 text maps (printMain.. fill them, flushTextMaps loads them).
// REVISIT: match-only placement. The data items' size sort (docs, "The .bss order is the size sort's heapsort")
// gives the ROM's order of the .data constants only with the table made before <vector>'s nibble tables and the
// two maps between those and <string>'s items; defined anywhere in the file (289 places tried) they reshuffle the
// 2- and 4-byte .data items. The original's header items or order were probably not ours.
extern "C" {
// EVIDENCE: initialize fills it (a power curve of 2i + 1 over 128 steps) and passes it to G3_Shininess. Was data_020f3640.
unsigned char shininessTable[128];
}
#include <vector>
extern "C" {
// EVIDENCE: the sub screen's BG1 text map (printSub writes glyphs, flushTextMaps GXS_LoadBG1Scr). Was data_020f36c0.
unsigned short subTextMap[64][32];
// EVIDENCE: the main screen's BG1 text map (printMain, GX_LoadBG1Scr). Was data_020f46c0.
unsigned short mainTextMap[64][32];
}

#include "graphics_manager.h"
#include "application.h"
#include "menus/string_helpers.h"
#include "file_system.h"
#include "layer_list.h"
#include "debug_draw.h"

#include <nitro.h>
#include <stdarg.h>
#include <stdio.h>

// 0x80 (data_020da150, this unit's last .rodata word): the number of glyphs loaded into the text layer's character
// area (setupTextLayer adds glyphs 0..0x7f, setTextColor recolours 32 bytes each; charToGlyph's fallback is it less 1). It is loaded, not folded, and comes
// after drawPerfBars's local initializers in .rodata: a class template's static member does both (instantiated
// late); a const global or a class's static member is folded or comes first. T says nothing.
// EVIDENCE: holds how many of the font's glyphs are loaded (n = 0x80): setupTextLayer's and setTextColor's loop
//   count; charToGlyph returns n - 1 (127) for a character it does not know. Not the font's glyph count:
//   charToGlyph returns glyphs up to 145. Was Unk_020da150_T, then GlyphCount.
template <class T>
struct LoadedGlyphCount {
    static const u32 n;
};
template <class T>
const u32 LoadedGlyphCount<T>::n = 0x80;

// ======== outside things ========

struct TextureManager;
struct VideoPlayer;

extern "C" {
// pools (poolAlloc takes a block, poolFree gives one back)
extern ObjectPool mapPool;
extern ObjectPool visual3dPool;
extern ObjectPool visualShaderPool;
extern ObjectPool particlePool;
extern ObjectPool particleContextPool;
extern ObjectPool visual3dContextPool;
extern ObjectPool texturePool;
extern ObjectPool extendedMapContextPool;
void poolFree(ObjectPool* pool, void* block, u32 size, u32 blockSize);

extern u8 shininessTable[128];
extern u16 subTextMap[64][32];
extern u16 mainTextMap[64][32];
extern u32 fontNclr;
extern u32 fontNcgr;
extern u32 objCharShift[2];
extern u32 subObjPaletteState;
extern u32 mainObjPaletteState;
extern s32 loadingPaletteLevel;

void beginOamFrame(void);
void flushOam(int waitForVBlank);
void hblankHandler(void);
int drawVisual3dContext(Visual3dContext* drawingContext_, u32 frame, u32 camera, BOOL noCull);
void drawVisualParticles(u32 frame, MtxFx43* cameraMatrix, std::vector<u32>* particles);
void loadQueuedTextures(TextureManager* self);
void bitmapBgFlush(Visual2dTileMapContextExtended* self);
void flushTileMap(u32 self);
void drawAffineMap(u32 self);
void hideAffineMap(Visual2dTileMapContextAffine* self);
void queueAffineMap(Visual2dTileMapContextAffine* self);
void updateTileMap(Visual2dTileMapContext* self);
void drawDebugShapes(void);
int heapFreeBytes(void);
u8* toUpperLatin1(char* str);
void setTileMapColor(Visual2dTileMapContext* self, u8 colorIndex, u16 color);

int bitmapBgGetPixel(Visual2dTileMapContextExtended* self, int x, int y);
void bitmapBgSetColor(Visual2dTileMapContextExtended* self, u32 paletteIndex, u32 color);
void bitmapBgSetPixel(Visual2dTileMapContextExtended* self, int x, int y, u32 pixel);
void bitmapBgClear(Visual2dTileMapContextExtended* self);
void bitmapBgDrawSprite(Visual2dTileMapContextExtended* self, Visual2dSpriteContextFast* sprite, const FxVec2* pos, u32 pal);
void addSpriteToAffineMap(Visual2dTileMapContextAffine* self, Visual2dSpriteContextFast* sprite, u32 pos, u8 id);
void getFirstVramTransfer(s32* src, s32* dst, s32* size);

void func_02077290(int unused);
void objVramRelease(ObjVramAllocator* self);
void objVramInit(ObjVramAllocator* self, void* vram, u32 size, int engine);
u32 NNS_GfdGetLnkTexVramManagerWorkSize(u32 numMemBlk);
void NNS_GfdInitLnkTexVramManager(u32 szByte, u32 szByteFor4x4, void* pManagementWork, u32 szByteManagementWork,
                                  BOOL bUseAsDefault);
void NNS_GfdInitLnkPlttVramManager(u32 szByte, void* pManagementWork, u32 szByteManagementWork, BOOL bUseAsDefault);

void modelReleaseTextures(Resource<GraphicsNames>* self);
void modelAcquireTextures(Resource<GraphicsNames>* self);
void modelFreeTextureData(Resource<GraphicsNames>* self);
}

void setLoadingAnimDma(s32 loadingAnimFrames_, s32 loadingAnimDest_, s32 loadingAnimSize_);

// The wireless layer (src/network/wireless_layer.cpp): getWirelessLayer gets or makes it, and the frame code calls its
// per-frame step. A view with that one member.
struct WirelessLayer {
    void update();
};
WirelessLayer* getWirelessLayer();

#include "nns_g3d_glb.h"

// NitroSystem G3D's model resources (nnsys/g3d/binres/res_struct.h), the parts getModelSize reads.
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
#include "texture_manager.h"
#include "video_player.h"

// EVIDENCE: gets or makes the VideoPlayer (videoPlayerInstance). Was getUnk_020fc1b4.
static inline VideoPlayer* getVideoPlayer() {
    if (videoPlayerInstance == 0) {
        videoPlayerInstance = new VideoPlayer();
    }
    return videoPlayerInstance;
}
// EVIDENCE: gets or makes debugDraw (as src/collision/trimesh_primitive.cpp's getDebugDraw). Was getUnk_020f5728.
static inline DebugDraw* getDebugDraw() {
    if (debugDraw == 0) {
        debugDraw = new DebugDraw();
    }
    return debugDraw;
}

#include "visual_context.h"

// What deleteContexts and the ITCM frame code walk (layerList, made by func_02058424): next is the next one.
// EVIDENCE: a view of Visual3d: next at 0x14 (Visual3d::next) is the chain the frame code walks; named apart from the other Visual3dView subsets (rename.py keeps one per name). Was Unk_02057a08_Elem.
struct Visual3dChainView : Visual {
    RefPtr<Visual3dChainView> next;  // See src/graphics/visual3d.h (Visual3d). Was unk_14.
    RefPtr<Visual3dChainView> getNext();  // EVIDENCE: returns next (was unk_14), the next element drawFrame draws. Was func_0204d558.
};
struct Layer;  // src/core/application.h
extern "C" Visual3dChainView** layerGetVisuals(Layer* self);
extern "C" LayerList* layerList;

// Defined here, in DTCM: the static initializer (__sinit_020d37dc) constructs them (0x0205330c) and registers
// their destructor (0x020532b8, element 0x020532d4) with the chain object at 0x027e04a4. Before them (the size
// sort: 1, 4, 12, 0x54 bytes) the mirror flag the frame code sets from unk_05 (sbc_tm.c's billboards and
// unk_020774f0.cpp's particles read it) and NitroMain's pointer to the graphics manager (0x027e04a0, read all over
// the game). REVISIT: that these two are this object's is read from their place and use (2026-12-10,
// docs/2026-12-10_dtcm_notes.md), not shown: any object linked after NitroMain's (whose u8 would sort before its
// words) and up to this one could hold them (the flag in the pointer's object or an earlier one). Of those objects
// only this one refers to the flag (its frame code sets it); none refers to the pointer. Each choice links to the
// same bytes; only the original's source or map would decide.
#include <nitro/dtcm_begin.h>
extern "C" LinePaletteTransfer linePaletteTransfers[3];
// EVIDENCE: setLinePalette's three LinePaletteTransfers (hblankHandler, onVBlank run them). Was data_027e04b0.
LinePaletteTransfer linePaletteTransfers[3];
// NOTE: the frame code's copy of mirrored (the billboards' and particles' mirror flag); kept as data_027e049c because
//   the vendor file src/vendor/nns_g3d/src/sbc_tm.c reads it by that name.
u8 data_027e049c;  // the mirror flag (mirrored)
extern "C" GraphicsManager* graphicsManagerObject;
// EVIDENCE: NitroMain's own pointer to the GraphicsManager it creates (as the class, where graphicsManager is the
//   same object as GraphicsManagerBase); NitroMain and many files call the class's functions through it.
//   Was data_027e04a0.
GraphicsManager* graphicsManagerObject;
#include <nitro/dtcm_end.h>

// The tables' vector code (0x0204e8cc..0x020500b0) comes in the order the file first needs their classes:
// LinePaletteTransfer needs MapPaletteTable's, then these. This unused function (no code) stands for what did that.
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

// The sprite context's class: included after func_classes (its ResourceHandle members, included earlier, put the
// sprite tables' template copies ahead of the others).
#include "visual2d_sprite_context_fast.h"
#include "visual2d_tile_map_context.h"
#include "visual2d_tile_map_context_affine.h"

// ======== the tables' template members ========

#include "resource_table_impl.h"

// ======== the root, the abstract base and X (their constructors are inlined into the manager's) ========

template <class T>
inline GraphicsManagerHolder<T>::GraphicsManagerHolder() { graphicsManager = static_cast<T*>(this); }
template <class T>
inline GraphicsManagerHolder<T>::~GraphicsManagerHolder() { graphicsManager = 0; }
inline GraphicsManagerBase::GraphicsManagerBase() : paused(0), mirrored(0) {}


// ======== 0x0204e580: characters to glyph numbers ========
// EVIDENCE: a character (upper-cased Latin-1) to its glyph number in the font: ASCII less 0x20, the accented letters
//   96..145, else glyph 127 (LoadedGlyphCount less 1); printMain looks the glyph's slot up with it. Was func_0204e580.

extern "C" u16 charToGlyph(char c) {
    char str[2] = {0, 0};
    str[0] = c;
    u8 ch = *toUpperLatin1(str);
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
    return LoadedGlyphCount<int>::n - 1;
}

// ======== the manager: 0x0204e0b8 .. 0x0204d4dc ========

GraphicsManager::GraphicsManager()
    : currentCamera(0), manualSort(0), frameCount(0), unk_70C(0), unk_70D(0), fontScreen(0), font(0), fontPalette(0), fontScreenData(0),
      fontCharData(0), fontPaletteData(0), displayMode(0), texVramWork(0), plttVramWork(0), unk_754(0), unk_758(0), unk_75C(0), unk_760(0),
      unk_764(-1.0f), showPerfBars(0), unk_769(0), unk_76C(0), polygonCount(0), vertexCount(0), plttVramSize(0), texVramSize(0),
      tex4x4VramSize(0), listRamOverflow(0), lineBufferUnderflow(0), mainTextColorCount(4), subTextColorCount(4), captureEnabled(0), captureEva(4), captureEvb(12), fogSlope(3),
      fogOffset(0x400), fogEnabled(0), canvasChars(0), canvasScreen(0), canvasDirty(0), subBg2OwnChars(0), mainBg3OwnChars(0), waitForVBlank(0),
      mainOnBottom(0), scrollTextActive(0), scrollTextLoop(0), hblankEnabled(0), paletteCopiesPending(0) {
    tileMapCopies.reserve(8);
    affineMapDraws.reserve(4);
    deferredParticles.reserve(48);
    sortedSprites.reserve(0x100);
    unsortedSprites.reserve(192);
    immediateParticle.resize(1);
    for (int i = 0; i < 2; i++) {
        bitmapBgs[i] = 0;
        unk_708[i] = 0;
        textScrollPending[i] = 0;
        autoClearText[i] = 0;
        wideTextMap[i] = 0;
        extendedBg[i] = 0;
    }
    for (int i = 0; i < 4; i++) {
        materialLights[i] = 1;
    }
    for (int i = 0; i < 4; i++) {
        subCharAreas[i] = mainCharAreas[i] = 0;
    }
    for (int i = 0; i < mainTextColorCount; i++) {
        textColorPalettes[0][i] = textColorPalettes[1][i] = -1;
    }
    for (u32 i = 0; i < 3; i++) {
        linePaletteTransfers[i].src = 0;
        linePaletteTransfers[i].dst = 0;
        linePaletteTransfers[i].line = 0x10000;
        linePaletteTransfers[i].paletteIndex = -1;
        linePaletteTransfers[i].size = 0;
        linePaletteTransfers[i].done = 0;
    }
    for (u32 i = 0; i < 8; i++) {
        paletteCopies[i].dst = 0;
        paletteCopies[i].size = 0;
    }
}

GraphicsManager::~GraphicsManager() {}

int GraphicsManager::getFreeMemory() { return heapFreeBytes(); }

BOOL GraphicsManager::initialize() {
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
    loadFont();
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
    u8* table = shininessTable;
    for (u8 i = 0; i < 127; i++) {
        u8 n = 9;
        u8 x = 2 * i + 1;
        u32 power = x;
        for (; n - 1 > 0; n--) {
            power = (u16)((power * x) >> 8);
        }
        table[i] = power;
    }
    table[127] = 0xff;
    G3_Shininess((u32*)table);
    u32 fog[8];
    for (int i = 0; i < 8; i++) {
        fog[i] = (i * 16) | ((i * 16 + 4) << 8) | ((i * 16 + 8) << 16) | ((i * 16 + 12) << 24);
    }
    G3X_SetFogTable(fog);
    FxColor clearColor(0, 0, 0, 0);
    setClearColor(&clearColor);
    {
        VecFx32 direction;
        FxColor color(FX32_ONE, FX32_ONE, FX32_ONE, FX32_ONE);
        VEC_Set(&direction, -0x93d, -0x93d, -0x93d);
        setLight(0, &direction, &color);
    }
    {
        VecFx32 direction;
        FxColor color(0x666, 0x666, 0x666, FX32_ONE);
        VEC_Set(&direction, 0x93d, 0x93d, 0x93d);
        setLight(1, &direction, &color);
    }
    {
        VecFx32 direction;
        FxColor color(0x19a, 0x19a, 0x19a, FX32_ONE);
        VEC_Set(&direction, 0, -FX32_ONE, 0);
        setLight(2, &direction, &color);
    }
    {
        VecFx32 direction;
        FxColor color(0x19a, 0x19a, 0x19a, FX32_ONE);
        VEC_Set(&direction, 0, 0xfff, 0);
        setLight(3, &direction, &color);
    }
    setDisplayMode(1);
    G3_SwapBuffers(GX_SORTMODE_AUTO, GX_BUFFERMODE_W);
    getVideoPlayer();
    poolFree(&spritePool, poolAlloc(&spritePool, 88, 88), 88, 88);
    poolFree(&mapPool, poolAlloc(&mapPool, 120, 120), 120, 120);
    poolFree(&visual3dPool, poolAlloc(&visual3dPool, 144, 144), 144, 144);
    poolFree(&visualShaderPool, poolAlloc(&visualShaderPool, 76, 76), 76, 76);
    poolFree(&particlePool, poolAlloc(&particlePool, 64, 64), 64, 64);
    poolFree(&particleContextPool, poolAlloc(&particleContextPool, 44, 44), 44, 44);
    poolFree(&mapContextPool, poolAlloc(&mapContextPool, 224, 224), 224, 224);
    poolFree(&affineMapContextPool, poolAlloc(&affineMapContextPool, 128, 128), 128, 128);
    poolFree(&spriteContextPool, poolAlloc(&spriteContextPool, 80, 80), 80, 80);
    poolFree(&visual3dContextPool, poolAlloc(&visual3dContextPool, 120, 120), 120, 120);
    poolFree(&texturePool, poolAlloc(&texturePool, 68, 68), 68, 68);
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
    keptModels.reserve(64);
    getDebugDraw();
    getTextureManager();
    GX_DispOn();
    GXS_DispOn();
    beginOamFrame();
    return TRUE;
}

void GraphicsManager::setMainOnBottom(u8 mainOnBottom_) {
    if (mainOnBottom_ != mainOnBottom) {
        mainOnBottom = mainOnBottom_;
        GX_SetDispSelect(mainOnBottom_ ? GX_DISP_SELECT_SUB_MAIN : GX_DISP_SELECT_MAIN_SUB);
    }
}

// A filled rectangle on the 3D screen.
// EVIDENCE: a G3_Begin(GX_BEGIN_QUADS) quad of the colour at (x, y, w, h); drawPerfBars' bars. Was func_0204d804.
void drawDebugRect(GXRgb color, int x, int y, int w, int h) {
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
// equal-sized items come out in an order set by when each was created; addLoaded<T> creates table T's
// temporary when the first function needing it is compiled. The ROM's order (e0 e4 d0 d4 c0 cc d8 c4 dc) comes
// from this creation order (dc c4 e4 e0 d4 c0 d8 d0 cc) with this file's other data (it was d8 dc e4 c4 e0 cc d0 d4
// c0 before the DTCM data_027e049c and graphicsManagerObject joined the batch, 2026-12-10): the permutation depends on
// every item's size and place, so adding or moving a data item changes which order is needed. The heapsort
// compares sizes only, so the permutation of these slots can be read off one compile and inverted. Where it stands
// matters too: anywhere from the root's section to here it gives .rodata's three vectors (drawPerfBars's) the ROM's
// order.
// REVISIT: stand-in. Which original functions created these temporaries first is not known (unused functions of
// this object the link removed, most likely). Try the overlays' callers of the tables' functions; when found,
// replace this and re-check .data 0x020dd440..0x020dd460.
void func_tables_standin(const NameId<GraphicsNames>& modelName, const NameId<AnimNames>& animName,
                         const NameId<MapNames>& mapName, const NameId<SpriteNames>& spriteName) {
    ResourceTable<SpritePaletteTable>::Single::getInstance()->get(spriteName, 0);
    ResourceTable<SpriteCellTable>::Single::getInstance()->get(spriteName, 0);
    ResourceTable<MapCharTable>::Single::getInstance()->get(mapName, 0);
    ResourceTable<MapPaletteTable>::Single::getInstance()->get(mapName, 0);
    ResourceTable<ModelTable>::Single::getInstance()->get(modelName, 0);
    ResourceTable<SpriteCharTable>::Single::getInstance()->get(spriteName, 0);
    ResourceTable<MapScreenTable>::Single::getInstance()->get(mapName, 0);
    ResourceTable<AnimTable>::Single::getInstance()->get(animName, 0);
    ResourceTable<PvsTable>::Single::getInstance()->get(modelName, 0);
}

void GraphicsManager::drawPerfBars() {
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
    drawDebugRect(0x3ff, 7, 2, 1, 24);
    drawDebugRect(0x3ff, 249, 2, 1, 24);
    if (listRamOverflow) {
        G3X_ResetListRamOverflow();
    }
    if (lineBufferUnderflow) {
        G3X_ResetLineBufferUnderflow();
    }
    s32 w = polygonCount * 240 / 1900;
    if (w > 240) {
        w = 240;
    }
    drawDebugRect(0x3f0, 8, y + 1, w, 4);
    y -= 6;
    if (texVramSize != 0) {
        w = getTextureManager()->texVramUsed * 240 / texVramSize;
        drawDebugRect(0x701f, 8, y + 1, w, 4);
        y -= 6;
    }
    if (tex4x4VramSize != 0) {
        w = getTextureManager()->tex4x4VramUsed * 240 / tex4x4VramSize;
        drawDebugRect(0x7f00, 8, y + 1, w, 4);
        y -= 6;
    }
    if (plttVramSize != 0) {
        w = getTextureManager()->plttVramUsed * 240 / plttVramSize;
        drawDebugRect(0x1317, 8, y + 1, w, 4);
        y -= 6;
    }
    G3_PopMtx(1);
}

RefPtr<Visual3dChainView> Visual3dChainView::getNext() { return next; }

#include <nitro/code32.h>

BOOL GraphicsManager::worldToScreen(u32 camera, const VecFx32* pWorld, int* px, int* py) {
    setupCamera((Camera*)camera, 0);
    return NNS_G3dWorldPosToScrPos(pWorld, px, py) == 0;
}

BOOL GraphicsManager::screenToWorldLine(u32 camera, int px, int py, VecFx32* pNear, VecFx32* pFar) {
    setupCamera((Camera*)camera, 0);
    return NNS_G3dScrPosToWorldLine(px, py, pNear, pFar) == 0;
}

#include <nitro/codereset.h>

// ======== 0x0204d2a4 .. 0x0204bf70: the resource-loading virtuals ========
// Inlining: a function inlined into another does not get the calls in its own body inlined (addUser in
// addUser, hasNamedEntry/makeEntry in get, isEntryLoaded/release/releaseEntry in animExists/modelExists); that is what
// makes the copies of the small functions (size, capacity, the pointer's members, ...) and keeps strcpy a call.


BOOL GraphicsManager::modelExists(const NameId<GraphicsNames>& name) {
    if (ResourceTable<ModelTable>::isEntryLoaded(name)) {
        return TRUE;
    }
    ResourceTable<ModelTable>::release(name);
    char path[256];
    // Through a pointer: strcpy with the literal itself is expanded inline, the ROM calls it.
    // REVISIT: the pointer is only there to keep strcpy a call. The original may have had the directory
    // elsewhere (a constant, a macro, a member) or used another copy function.
    const char* const dir = "graphics/";
    strcpy(path, dir);
    strcat(path, const_cast<NameId<GraphicsNames>&>(name).c_str());
    strcat(path, ".pvs");
    if (fileSystem->exists(path)) {
        return TRUE;
    }
    path[strlen(path) - 3] = 0;
    strcat(path, "nsbmd");
    return fileSystem->exists(path);
}

BOOL GraphicsManager::animExists(const NameId<AnimNames>& name) {
    if (ResourceTable<AnimTable>::isEntryLoaded(name)) {
        return TRUE;
    }
    ResourceTable<AnimTable>::release(name);
    char path[256];
    // Through a pointer: strcpy with the literal itself is expanded inline, the ROM calls it.
    // REVISIT: the pointer is only there to keep strcpy a call. The original may have had the directory
    // elsewhere (a constant, a macro, a member) or used another copy function.
    const char* const dir = "graphics/";
    strcpy(path, dir);
    strcat(path, const_cast<NameId<AnimNames>&>(name).c_str());
    strcat(path, ".nsbca");
    return fileSystem->exists(path);
}

void GraphicsManager::loadModel(const NameId<GraphicsNames>& name, BOOL flag) {
    ResourceTable<PvsTable>::Single::getInstance()->get(name, 0);
    ResourceTable<ModelTable>::Single::getInstance()->get(name, flag ? true : false);
}

void GraphicsManager::loadAnim(const NameId<AnimNames>& name) {
    ResourceTable<AnimTable>::Single::getInstance()->get(name, 0);
}

void GraphicsManager::loadPvsModels(const NameId<GraphicsNames>& name) {
    ResourceTable<PvsTable>::Handle handle = ResourceTable<PvsTable>::Single::getInstance()->get(name, 0);
    BOOL ok = FALSE;
    if (handle.p.ptr != 0 && handle.p.ptr->loaded != 0) {
        ok = TRUE;
    }
    if (ok) {
        PvsData* pvs = static_cast<PvsData*>(handle.p.ptr);
        if (pvs->hasTextureBatch != 0) {
            NameId<GraphicsNames> n(pvs->textureBatch.c_str());
            ResourceTable<ModelTable>::Single::getInstance()->get(n, 0);
        }
        std::vector<NameId<GraphicsNames> >& modelNames = pvs->modelNames;
        u32 cnt = modelNames.size();
        for (u32 i = 0; i < cnt; i++) {
            ResourceTable<ModelTable>::Single::getInstance()->get(modelNames[i], 0);
        }
        handle.reset();
    }
}

void GraphicsManager::loadMap(const NameId<MapNames>& name, BOOL flag) {
    if (flag) {
        ResourceTable<MapPaletteTable>::Single::getInstance()->get(name, 0);
    }
    ResourceTable<MapScreenTable>::Single::getInstance()->get(name, 0);
    ResourceTable<MapCharTable>::Single::getInstance()->get(name, 0);
}

void GraphicsManager::loadSpritePalette(const NameId<SpriteNames>& name) {
    ResourceTable<SpritePaletteTable>::Single::getInstance()->get(name, 0);
}

// ======== 0x0204bde8 .. 0x0204ab30 ========

void GraphicsManager::loadSprite(const NameId<SpriteNames>& name) {
    ResourceTable<SpriteCellTable>::Single::getInstance()->get(name, 0);
    ResourceTable<SpriteCharTable>::Single::getInstance()->get(name, 0);
}

void GraphicsManager::releaseModel(const NameId<GraphicsNames>& name) {
    ResourceTable<PvsTable>::Handle handle = ResourceTable<PvsTable>::Single::getInstance()->get(name, 0);
    BOOL ok = FALSE;
    PvsData* pvs = static_cast<PvsData*>(handle.p.ptr);
    if (pvs != 0 && pvs->loaded != 0) {
        ok = TRUE;
    }
    if (ok) {
        if (pvs->hasTextureBatch != 0) {
            NameId<GraphicsNames> n(pvs->textureBatch.c_str());
            ResourceTable<ModelTable>::release(n);
        }
        std::vector<NameId<GraphicsNames> >& modelNames = pvs->modelNames;
        u32 cnt = modelNames.size();
        for (u32 i = 0; i < cnt; i++) {
            ResourceTable<ModelTable>::release(modelNames[i]);
        }
        handle.reset();
    }
    ResourceTable<ModelTable>::release(name);
    ResourceTable<PvsTable>::release(name);
}

void GraphicsManager::releaseAllModels() {
    ResourceTable<ModelTable>::releaseAll();
    ResourceTable<PvsTable>::releaseAll();
}

void GraphicsManager::releaseAnim(const NameId<AnimNames>& name) {
    ResourceTable<AnimTable>::release(name);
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

void GraphicsManager::setClearColor(const FxColor* color) {
    G3X_SetClearColor(GX_RGB(color->r / 0x84, color->g / 0x84, color->b / 0x84), color->a * 31 / 0x1000, 0x7fff,
                      63, FALSE);
}

void GraphicsManager::queueTileMapCopy(u32 context) {
    for (u32* queued = &*tileMapCopies.begin(); queued != &*tileMapCopies.end(); queued++) {
        if (*queued == context) {
            return;
        }
    }
    tileMapCopies.push_back(context);
}

void GraphicsManager::queueAffineMapDraw(u32 context) {
    for (u32* queued = &*affineMapDraws.begin(); queued != &*affineMapDraws.end(); queued++) {
        if (*queued == context) {
            return;
        }
    }
    affineMapDraws.push_back(context);
}

void GraphicsManager::keepModel(const NameId<GraphicsNames>& name, int keepTextureData) {
    ModelHandle handle = ResourceTable<ModelTable>::Single::getInstance()->get(name, 0);
    Resource<GraphicsNames>* model = handle.p.ptr;
    if (model != 0 && model != 0 && model->loaded != 0) {
        keptModels.push_back(handle);
        modelAcquireTextures(model);
        if (keepTextureData == 0) {
            modelFreeTextureData(model);
        }
    }
}

void GraphicsManager::releaseKeptModels() {
    u32 n = keptModels.size();
    for (u32 i = 0; i < n; i++) {
        modelReleaseTextures(keptModels[i].p);
    }
    keptModels.clear();
}

CharArea* GraphicsManager::getCharArea(int sub, int bg) {
    if (sub != 0) {
        return subCharAreas[bg];
    }
    return mainCharAreas[bg];
}

PaletteSlots* GraphicsManager::getBgPalette(int bgPaletteIndex) {
    return &bgPalettes[bgPaletteIndex];
}

PaletteSlots* GraphicsManager::getObjPalette(int objPaletteIndex) {
    return &objPalettes[objPaletteIndex];
}

ObjVramAllocator* GraphicsManager::getObjVram(int objVramIndex) {
    return &objVram[objVramIndex];
}

// ======== ITCM (0x01ff842c .. 0x01ff9748) ========
// setLight (vtable slot 10), 0x01ff8484 setupCamera (projection and camera, ARM), the frame code 0x01ff897c (ARM), the HBlank handler
// 0x01ff95a0 and std::sort's copy 0x01ff95f4 (instantiated here, so in .itcm, Thumb). The functions before
// 0x01ff842c (0x01ff831c, NitroMain's VBlank handler, and its DMA callback) are another object's. Where the block
// stands decides where the inline functions' copies it shares with .text code go: a copy is in the section of the
// first function that needs it and comes after the last one: anywhere from loadAnim to here, the copies the frame
// code shares with .text code (NameId<GraphicsNames>'s, VisualContext's destructor) are .text ones placed
// after deleteContexts and makeVisual3dContext, as in the ROM. See docs/2026-12-01_func_01ff8484.md.
#include <nitro/itcm_begin.h>

// The HBlank handler (setLinePalette sets it): the palette transfers due at or before this line.
// EVIDENCE: set by OS_SetIrqFunction(OS_IE_H_BLANK) in setLinePalette; copies each linePaletteTransfers entry once
//   GX_GetVCount() reaches its line, then OS_SetIrqCheckFlag(OS_IE_H_BLANK). Was func_01ff95a0.
extern "C" void hblankHandler(void) {
    int line = GX_GetVCount();
    if (line < 192) {
        for (u32 i = 0; i < 3; i++) {
            LinePaletteTransfer& linePaletteTransfer = linePaletteTransfers[i];
            if (line >= linePaletteTransfer.line && linePaletteTransfer.done == 0) {
                MIi_CpuCopy16(linePaletteTransfer.src, linePaletteTransfer.dst, linePaletteTransfer.size);
                linePaletteTransfer.done = 1;
            }
        }
    }
    OS_SetIrqCheckFlag(OS_IE_H_BLANK);
}

// EVIDENCE (the two helpers): flushTileMap on each queued tile map context, drawAffineMap on each queued affine
//   map, then the vectors emptied. Were Unk_flush018, Unk_flush024.
// The end of the frame: each of tileMapCopies and affineMapDraws passed on and emptied (as inline functions: written in
// the frame code, the vectors' clear() temporaries get other stack slots).
// REVISIT: the helpers exist only for the stack layout. The original may have had a member function or a
// shared helper of the vector type here.
static inline void flushTileMapCopies(GraphicsManager* self) {
    if (self->tileMapCopies.size() != 0) {
        for (u32* queued = &*self->tileMapCopies.begin(); queued != &*self->tileMapCopies.end(); queued++) {
            flushTileMap(*queued);
        }
        self->tileMapCopies.clear();
    }
}
static inline void drawAffineMaps(GraphicsManager* self) {
    if (self->affineMapDraws.size() != 0) {
        for (u32* queued = &*self->affineMapDraws.begin(); queued != &*self->affineMapDraws.end(); queued++) {
            drawAffineMap(*queued);
        }
        self->affineMapDraws.clear();
    }
}

#include <nitro/code32.h>

// The frame: 3D state, then each layer of layerList with its camera and viewport and its objects by type,
// the 2D objects sorted, then the buffers swapped and the blends and the capture set for the next frame.
void GraphicsManager::drawFrame() {
    G3X_AlphaTest(FALSE, 0);
    G3X_AlphaBlend(TRUE);
    G3X_EdgeMarking(FALSE);
    G3X_Reset();
    G3X_SetFog(fogEnabled, GX_FOGBLEND_COLOR_ALPHA, (GXFogSlope)fogSlope, fogOffset);
    NNS_G3dGlbFlushP();
    if (!paused) {
        frameCount++;
    }
    data_027e049c = mirrored;
    beginOamFrame();
    if (showPerfBars) {
        drawPerfBars();
    }
    if (layerList == 0) {
        layerList = new LayerList();
    }
    LayerList* layers = layerList;
    for (std::vector<Layer*>::iterator it = layers->layers.begin(); it != layers->layers.end(); it++) {
        Layer* layer = *it;
        if (!layer->visible) {
            continue;
        }
        currentCamera = (u32)layer->camera.ptr;
        if (currentCamera) {
            setupCamera((Camera*)currentCamera, layer);
        }
        NNS_G3dGlb.prmViewPort =
            layer->viewportX1 | (layer->viewportY1 << 8) | (layer->viewportX2 << 16) | (layer->viewportY2 << 24);
        Visual3dChainView** arr = layerGetVisuals(layer);
        u32 n = layerGetVisualCount(layer);
        for (u32 i = 0; i < n; i++) {
            Visual3dChainView* element = arr[i];
            if (element == 0 || element->visualType != 3 || element->visible) {
                continue;
            }
            Visual2dMap* map = (Visual2dMap*)element;
            if (map->wasVisible != 1) {
                continue;
            }
            if (element->context) {
                u32 bg = map->bgLayer;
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
                if (!map->affine) {
                    delete element->context;
                    element->context = 0;
                } else if (element->context) {
                    hideAffineMap((Visual2dTileMapContextAffine*)element->context);
                }
            }
            map->wasVisible = element->visible;
        }
        for (u32 i = 0; i < n; i++) {
            Visual3dChainView* element = arr[i];
            if (element == 0) {
                continue;
            }
            if (element->visible) {
                u32 type = element->visualType;
                if (type == 1 && displayMode != 7) {
                    int done = 0;
                    BOOL first = ((Visual3d*)element)->cull;
                    Visual3dChainView* chain = element;
                    while (chain != 0 && done == 0) {
                        Visual3d* visual3d = (Visual3d*)chain;
                        Visual3dContext* obj = (Visual3dContext*)visual3d->context;
                        if (obj != 0 && obj->modelId != visual3d->modelName.id) {
                            delete (VisualContext*)obj;
                            obj = 0;
                        }
                        if (obj == 0) {
                            obj = new (visual3dContextPool) Visual3dContext(visual3d->modelName, visual3d);
                            visual3d->context = (VisualContext*)obj;
                        }
                        if (chain->visible) {
                            done = drawVisual3dContext(obj, frameCount, currentCamera, !first);
                        }
                        first = FALSE;
                        chain = chain->getNext();
                    }
                } else if (type == 4 && displayMode != 7) {
                    if (((VisualParticleView*)element)->drawImmediately) {
                        immediateParticle[0] = (u32)element;
                        drawVisualParticles(frameCount, &((Camera*)currentCamera)->matrix, &immediateParticle);
                    } else {
                        // REVISIT: deferredParticles is a vector<u32> holding element pointers, and the pun gives the
                        // ROM's code (the element is stored, then passed by address). Its real element type is
                        // probably a pointer; see the std::vector<u32> stand-in in src/graphics/graphics_manager.h.
                        deferredParticles.push_back(*(u32*)&element);
                    }
                } else if (type == 2) {
                    Visual2dSprite* sprite = (Visual2dSprite*)element;
                    if (sprite->depth == 0) {
                        unsortedSprites.push_back(sprite);
                    } else {
                        sortedSprites.push_back(sprite);
                    }
                } else if (type == 3) {
                    Visual2dMap* map = (Visual2dMap*)element;
                    if (map->affine) {
                        Visual2dTileMapContextAffine* context = (Visual2dTileMapContextAffine*)map->context;
                        if (context == 0) {
                            if (!map->hasScreen) {
                                continue;
                            }
                            context = new (affineMapContextPool) Visual2dTileMapContextAffine(&map->screenName, map, 0);
                            map->context = (VisualContext*)context;
                        }
                        queueAffineMap(context);
                    } else {
                        Visual2dTileMapContext* context = (Visual2dTileMapContext*)map->context;
                        if (context == 0) {
                            if (!map->hasScreen) {
                                continue;
                            }
                            context = new (mapContextPool) Visual2dTileMapContext(&map->screenName, map);
                            map->context = (VisualContext*)context;
                        }
                        updateTileMap(context);
                    }
                }
            } else if (element->visualType == 2) {
                Visual2dSpriteContextFast* context = (Visual2dSpriteContextFast*)((Visual2dSprite*)element)->context;
                if (context != 0 && context->vramOffset != -1) {
                    context->freeVram();
                }
            }
        }
        if (sortedSprites.size() != 0 || unsortedSprites.size() != 0) {
            std::sort(sortedSprites.begin(), sortedSprites.end());
            for (int k = 0; k < 2; k++) {
                std::vector<SpriteSortEntry>& sprites = k == 0 ? sortedSprites : unsortedSprites;
                u32 count = sprites.size();
                for (int j = 0; j < count; j++) {
                    sprites[j].sprite->getContext()->drawSprite();
                }
            }
            sortedSprites.clear();
            unsortedSprites.clear();
        }
        if (currentCamera && deferredParticles.size() != 0) {
            drawVisualParticles(frameCount, &((Camera*)currentCamera)->matrix, &deferredParticles);
            deferredParticles.clear();
        }
    }
    drawDebugShapes();
    for (u32 i = 0; i < 8; i++) {
        if (loadingSprites[i]) {
            ((Visual2dSpriteContextFast*)loadingSprites[i]->context)->drawSprite();
        }
    }
    flushTextMaps();
    if (getVideoPlayer()->func_0207cd60()) {
        getVideoPlayer()->func_0207cd60();
    }
    listRamOverflow = G3X_IsListRamOverflow() != 0;
    lineBufferUnderflow = G3X_IsLineBufferUnderflow() != 0;
    if (lineBufferUnderflow) {
        framesSinceUnderflow = 0;
    } else {
        framesSinceUnderflow++;
    }
    if (framesSinceUnderflow > 60) {
        framesSinceUnderflow = 60;
    }
    G3_SwapBuffers(manualSort ? GX_SORTMODE_MANUAL : GX_SORTMODE_AUTO, GX_BUFFERMODE_W);
    polygonCount = G3X_GetPolygonListRamCount();
    vertexCount = G3X_GetVtxListRamCount();
    OS_WaitVBlankIntr();
    loadQueuedTextures(getTextureManager());
    getWirelessLayer()->update();
    if (captureEnabled) {
        GX_SetCapture(GX_CAPTURE_SIZE_256x192, GX_CAPTURE_MODE_AB, GX_CAPTURE_SRCA_2D3D, GX_CAPTURE_SRCB_VRAM_0x00000,
                      GX_CAPTURE_DEST_VRAM_C_0x00000, captureEva, captureEvb);
    }
    if (blends[0].alphaPending) {
        G2_SetBlendAlpha(blends[0].plane1, blends[0].plane2OrBrightness, blends[0].ev1, blends[0].ev2);
    }
    if (blends[1].alphaPending) {
        G2S_SetBlendAlpha(blends[1].plane1, blends[1].plane2OrBrightness, blends[1].ev1, blends[1].ev2);
    }
    if (blends[0].brightnessPending) {
        G2_SetBlendBrightness(blends[0].plane1, blends[0].plane2OrBrightness);
    }
    if (blends[1].brightnessPending) {
        G2S_SetBlendBrightness(blends[1].plane1, blends[1].plane2OrBrightness);
    }
    blends[0].alphaPending = 0;
    blends[1].alphaPending = 0;
    blends[0].brightnessPending = 0;
    blends[1].brightnessPending = 0;
    if (canvasDirty) {
        flushCanvas();
    }
    if (bitmapBgs[0]) {
        bitmapBgFlush(bitmapBgs[0]);
    }
    if (bitmapBgs[1]) {
        bitmapBgFlush(bitmapBgs[1]);
    }
    getVideoPlayer()->swapFrame();
    flushTileMapCopies(this);
    drawAffineMaps(this);
    flushOam(waitForVBlank);
}

#include <nitro/codereset.h>

// REVISIT: these two helpers are shaped to reproduce the ROM's code (the radians step separate, so the sine's and
// the cosine's copies each test the sign). The original probably had a game or SDK macro for degrees to an index.
// An angle in fx32 radians as an FX_SinIdx/FX_CosIdx index (0x6488: 2 pi).
static inline int radiansToSinIdx(fx32 rad) {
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
static inline int degreesToSinIdx(fx32 deg) {
    fx32 rad = (fx32)(((fx64)deg * 0x47 + 0x800) >> 12);
    return radiansToSinIdx(rad);
}

// EVIDENCE: setupCamera's static s_mirror: identity with the x column negated, used while mirrored. Was Unk_01ffff28.
struct MirrorMatrix {
    MtxFx43 m;
    MirrorMatrix() {}
};

#include <nitro/code32.h>

void GraphicsManager::setupCamera(Camera* camera, Layer* layer) {
    NNS_G3dGlbPerspectiveW(camera->fovSin, camera->fovCos, camera->aspect, camera->nearClip, camera->farClip, FX32_ONE);
    MtxFx43 view;
    MI_CpuCopyFast(&camera->matrix, &view, sizeof(MtxFx43));
    if (mirrored) {
        static bool s_init;
        static MirrorMatrix s_mirror;
        if (!s_init) {
            MTX_Identity43(&s_mirror.m);
            s_mirror.m._00 = FX_Mul(s_mirror.m._00, -0xfff);
            s_mirror.m._01 = FX_Mul(s_mirror.m._01, -0xfff);
            s_mirror.m._02 = FX_Mul(s_mirror.m._02, -0xfff);
            s_init = true;
        }
        MTX_Concat43(&view, &s_mirror.m, &view);
    }
    const VecFx32* pos = (const VecFx32*)&view._30;
    const VecFx32* up = (const VecFx32*)&view._10;
    VecFx32 target = {view._30 + view._20, view._31 + view._21, view._32 + view._22};
    // REVISIT: the cast through u32 only makes the compiler reload target, as the ROM does; what the original wrote
    // is not known (a macro or function taking the address as an integer?). docs/tests/lookat_target_reload.cpp
    // has the shapes tried.
    NNS_G3dGlbLookAt(pos, up, (const VecFx32*)(u32)&target);
    if (layer == 0) {
        return;
    }
    s32 half = camera->fov / 2;
    fx32 dy = layer->viewportY2 - layer->viewportY1;
    fx32 dx = layer->viewportX2 - layer->viewportX1;
    fx32 halfAngle = FX_Mul(dy == 0 ? 0 : FX_Div(dx, dy), half);
    MtxFx43 rotation;
    VecFx32 w[2];
    w[0].x = FX32_ONE;
    w[0].y = 0;
    w[0].z = 0;
    MTX_RotY43(&rotation, FX_SinIdx(degreesToSinIdx(halfAngle)), FX_CosIdx(degreesToSinIdx(halfAngle)));
    MTX_MultVec43(&w[0], &rotation, &w[0]);
    w[1].x = -0xfff;
    w[1].y = 0;
    w[1].z = 0;
    MTX_RotY43(&rotation, FX_SinIdx(degreesToSinIdx(-halfAngle)), FX_CosIdx(degreesToSinIdx(-halfAngle)));
    MTX_MultVec43(&w[1], &rotation, &w[1]);
    MI_CpuCopyFast(&camera->matrix, &rotation, sizeof(MtxFx43));
    rotation._30 = 0;
    rotation._31 = 0;
    rotation._32 = 0;
    int i;
    VecFx32* normal;
    for (i = 0, normal = w; i < 2; i++, normal++) {
        MTX_MultVec43(normal, &rotation, normal);
        camera->sidePlaneNormals[i] = *normal;
    }
}

#include <nitro/codereset.h>

void GraphicsManager::setLight(int lightID, const VecFx32* direction, const FxColor* color) {
    NNS_G3dGlbLightVector((GXLightId)lightID, (fx16)direction->x, (fx16)direction->y, (fx16)direction->z);
    NNS_G3dGlbLightColor((GXLightId)lightID, GX_RGB(color->r / 0x84, color->g / 0x84, color->b / 0x84));
}

#include <nitro/itcm_end.h>

void GraphicsManager::deleteContexts() {
    if (layerList == 0) {
        layerList = new LayerList();
    }
    LayerList* layerList_ = layerList;
    for (std::vector<Layer*>::iterator it = layerList_->layers.begin(); it != layerList_->layers.end(); it++) {
        Layer* layer = *it;
        Visual3dChainView** arr = layerGetVisuals(layer);
        u32 n = layerGetVisualCount(layer);
        for (u32 i = 0; i < n; i++) {
            Visual3dChainView* visual = arr[i];
            if (visual != 0) {
                delete visual->context;
                visual->context = 0;
            }
        }
    }
}

// ======== 0x02049d30 .. 0x02049744 ========

void GraphicsManager::setDisplayMode(int mode) {
    if (displayMode == mode) {
        return;
    }
    func_02077290(1);
    OS_WaitVBlankIntr();
    releaseKeptModels();
    deleteContexts();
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
    delete[] texVramWork;
    delete[] plttVramWork;
    texVramWork = 0;
    plttVramWork = 0;
    for (int i = 0; i < 4; i++) {
        mainCharAreas[i] = subCharAreas[i] = 0;
    }
    for (int i = 0; i < 6; i++) {
        charAreaClear(&charAreas[i]);
        charAreaFree(&charAreas[i]);
    }
    paletteSlotsClose(&objPalettes[0]);
    paletteSlotsClose(&objPalettes[1]);
    paletteSlotsClose(&bgPalettes[0]);
    paletteSlotsClose(&bgPalettes[1]);
    objVramRelease(&objVram[0]);
    objVramRelease(&objVram[1]);
    delete[] canvasChars;
    delete[] canvasScreen;
    canvasChars = 0;
    canvasScreen = 0;
    delete bitmapBgs[0];
    delete bitmapBgs[1];
    bitmapBgs[0] = 0;
    bitmapBgs[1] = 0;

    int mainChar = 0;
    int subChar = 0;
    int mainBgSize = 0x7000;
    int subBgSize = 0x8000;
    int mainObjSize = 0x4000;
    int subObjSize = 0x4000;
    BOOL flag = FALSE;
    GXBGScrSizeText scrSize[2][4];
    GXBGScrBase scrBase[2][4];
    texVramSize = 0x80000;
    tex4x4VramSize = 0x20000;
    plttVramSize = 0x10000;
    waitForVBlank = 0;
    framesSinceUnderflow = 60;
    subBg2OwnChars = 0;
    mainBg3OwnChars = 0;
    extendedBg[0] = 0;
    extendedBg[1] = 0;
    wideTextMap[0] = 0;
    wideTextMap[1] = 0;
    captureEnabled = 0;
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
        texVramSize = tex4x4VramSize = plttVramSize = 0;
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
        texVramSize = 0x60000;
        subObjSize = 0x20000;
        tex4x4VramSize = 0x20000;
        plttVramSize = 0x10000;
        mainBgSize = 0x3000;
        mainObjSize = 0x4000;
        subBgSize = 0x2000;
        subChar = 0;
        wideTextMap[0] = 0;
        scrSize[0][1] = (GXBGScrSizeText)0;
        scrSize[0][2] = (GXBGScrSizeText)0;
        scrSize[0][3] = (GXBGScrSizeText)0;
        scrBase[0][1] = (GXBGScrBase)6;
        scrBase[0][2] = (GXBGScrBase)7;
        scrBase[0][3] = (GXBGScrBase)7;
        subBg2OwnChars = 1;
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
        texVramSize = 0x60000;
        subObjSize = 0x20000;
        tex4x4VramSize = 0x20000;
        plttVramSize = 0x10000;
        mainBgSize = 0x3000;
        mainObjSize = 0x4000;
        subBgSize = 0x1800;
        subChar = 0;
        wideTextMap[0] = 0;
        scrSize[0][1] = (GXBGScrSizeText)0;
        scrSize[0][2] = (GXBGScrSizeText)0;
        scrSize[0][3] = (GXBGScrSizeText)0;
        scrBase[0][1] = (GXBGScrBase)6;
        scrBase[0][2] = (GXBGScrBase)7;
        scrBase[0][3] = (GXBGScrBase)7;
        subBg2OwnChars = 1;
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
        wideTextMap[0] = 1;
        scrBase[0][1] = (GXBGScrBase)6;
        scrBase[0][2] = (GXBGScrBase)6;
        scrBase[0][3] = (GXBGScrBase)6;
        subChar = 7;
        extendedBg[1] = 1;
        wideTextMap[0] = 1;
        wideTextMap[1] = 1;
        texVramSize = 0x40000;
        tex4x4VramSize = 0x10000;
        plttVramSize = 0x10000;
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
        waitForVBlank = 1;
        extendedBg[0] = 1;
        extendedBg[1] = 1;
        wideTextMap[0] = 1;
        wideTextMap[1] = 1;
        texVramSize = 0;
        tex4x4VramSize = 0;
        plttVramSize = 0x8000;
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
        extendedBg[1] = 1;
        wideTextMap[0] = 1;
        wideTextMap[1] = 1;
        texVramSize = 0x40000;
        tex4x4VramSize = 0x10000;
        plttVramSize = 0x10000;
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
        canvasChars = new u8[0x20000];
        canvasScreen = new u16[0x1000];
        MI_CpuClearFast(canvasChars, 0x20000);
        MI_CpuClearFast(canvasScreen, 0x2000);
        flag = TRUE;
        wideTextMap[0] = 1;
        scrSize[0][1] = (GXBGScrSizeText)1;
        scrBase[0][1] = (GXBGScrBase)22;
        texVramSize = 0x40000;
        tex4x4VramSize = 0x10000;
        plttVramSize = 0x8000;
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
    if (extendedBg[0]) {
        G2_SetBG2Control256x16Pltt((GXBGScrSize256x16Pltt)scrSize[0][2], GX_BG_AREAOVER_REPEAT,
                                   scrBase[0][2], GX_BG_CHARBASE_0x00000);
    } else {
        G2_SetBG2ControlText(scrSize[0][2], GX_BG_COLORMODE_16, scrBase[0][2],
                             (GXBGCharBase)mainChar);
    }
    if (extendedBg[0]) {
        G2_SetBG3Control256x16Pltt((GXBGScrSize256x16Pltt)scrSize[0][3], GX_BG_AREAOVER_REPEAT,
                                   scrBase[0][3], GX_BG_CHARBASE_0x10000);
    } else if (mainBg3OwnChars) {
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
    // [setDisplayMode] written out: G2S_SetBG0Control (inline, parameters loaded first) gives other registers here
    reg_G2S_DB_BG0CNT = (u16)((reg_G2S_DB_BG0CNT & (REG_G2S_DB_BG0CNT_PRIORITY_MASK | REG_G2S_DB_BG0CNT_MOSAIC_MASK)) |
                              (scrSize[1][0] << REG_G2S_DB_BG0CNT_SCREENSIZE_SHIFT) |
                              (scrBase[1][0] << REG_G2S_DB_BG0CNT_SCREENBASE_SHIFT) |
                              (subChar << REG_G2S_DB_BG0CNT_CHARBASE_SHIFT));
    G2S_SetBG1Control(scrSize[1][1], GX_BG_COLORMODE_16, scrBase[1][1],
                      (GXBGCharBase)subChar, GX_BG_EXTPLTT_01);
    if (extendedBg[1]) {
        G2S_SetBG2Control256x16Pltt((GXBGScrSize256x16Pltt)scrSize[1][2], GX_BG_AREAOVER_REPEAT,
                                    scrBase[1][2], GX_BG_CHARBASE_0x00000);
    } else if (subBg2OwnChars) {
        G2S_SetBG2ControlText(scrSize[1][2], GX_BG_COLORMODE_16, scrBase[1][2],
                              GX_BG_CHARBASE_0x04000);
    } else {
        G2S_SetBG2ControlText(scrSize[1][2], GX_BG_COLORMODE_16, scrBase[1][2],
                              (GXBGCharBase)subChar);
    }
    if (extendedBg[1]) {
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
    charAreaInit(&charAreas[0], 0, (void*)(HW_BG_VRAM + mainChar * 0x4000), mainBgSize, 32, 1);
    charAreaInit(&charAreas[1], 1, (void*)(HW_DB_BG_VRAM + subChar * 0x4000), subBgSize, 32, 1);
    for (int i = 0; i < 4; i++) {
        mainCharAreas[i] = &charAreas[0];
        subCharAreas[i] = &charAreas[1];
    }
    if (mainBg3OwnChars) {
        charAreaInit(&charAreas[2], 0, (void*)(HW_BG_VRAM + 0x10000), 0x8000, 32, 1);
        mainCharAreas[3] = &charAreas[2];
    } else if (extendedBg[0]) {
        charAreaInit(&charAreas[2], 0, (void*)HW_BG_VRAM, 0xc000, 64, 0);
        charAreaInit(&charAreas[3], 0, (void*)(HW_BG_VRAM + 0x10000), 0xc000, 64, 0);
        mainCharAreas[2] = &charAreas[2];
        mainCharAreas[3] = &charAreas[3];
        bitmapBgs[0] = new (extendedMapContextPool) Visual2dTileMapContextExtended(2);
    }
    if (subBg2OwnChars) {
        charAreaInit(&charAreas[4], 1, (void*)(HW_DB_BG_VRAM + 0x4000), 0x8000, 32, 1);
        subCharAreas[2] = &charAreas[4];
    } else if (extendedBg[1]) {
        charAreaInit(&charAreas[4], 1, (void*)HW_DB_BG_VRAM, 0xc000, 64, 0);
        charAreaInit(&charAreas[5], 1, (void*)(HW_DB_BG_VRAM + 0x10000), 0xc000, 64, 0);
        subCharAreas[2] = &charAreas[4];
        subCharAreas[3] = &charAreas[5];
        bitmapBgs[1] = new (extendedMapContextPool) Visual2dTileMapContextExtended(6);
    }
    GX_SetOBJVRamModeChar(mainObjSize > 0x10000 ? GX_OBJVRAMMODE_CHAR_1D_128K
                          : mainObjSize > 0x8000 ? GX_OBJVRAMMODE_CHAR_1D_64K
                                                 : GX_OBJVRAMMODE_CHAR_1D_32K);
    GXS_SetOBJVRamModeChar(subObjSize > 0x10000 ? GX_OBJVRAMMODE_CHAR_1D_128K
                           : subObjSize > 0x8000 ? GX_OBJVRAMMODE_CHAR_1D_64K
                                                 : GX_OBJVRAMMODE_CHAR_1D_32K);
    objCharShift[0] = mainObjSize > 0x10000 ? 2 : mainObjSize > 0x8000 ? 1 : 0;
    objCharShift[1] = subObjSize > 0x10000 ? 2 : subObjSize > 0x8000 ? 1 : 0;
    objVramInit(&objVram[0], (void*)HW_OBJ_VRAM, mainObjSize, 0);
    objVramInit(&objVram[1], (void*)HW_DB_OBJ_VRAM, subObjSize, 1);
    paletteSlotsInit(&bgPalettes[0], (void*)HW_BG_PLTT);
    paletteSlotsInit(&bgPalettes[1], (void*)HW_DB_BG_PLTT);
    paletteSlotsInit(&objPalettes[0], (void*)HW_OBJ_PLTT);
    paletteSlotsInit(&objPalettes[1], (void*)HW_DB_OBJ_PLTT);
    if (texVramSize != 0) {
        u32 size = NNS_GfdGetLnkTexVramManagerWorkSize(128);
        texVramWork = new u8[size];
        NNS_GfdInitLnkTexVramManager(texVramSize, tex4x4VramSize, texVramWork, size, TRUE);
    }
    if (plttVramSize != 0) {
        u32 size = NNS_GfdGetLnkTexVramManagerWorkSize(128);
        plttVramWork = new u8[size];
        NNS_GfdInitLnkPlttVramManager(plttVramSize, plttVramWork, size, TRUE);
    }
    setupTextLayer();
    if (mode == 6) {
        clearCanvas();
    }
    MtxFx22 mtx;
    mtx._00 = FX32_ONE;
    mtx._01 = 0;
    mtx._10 = 0;
    mtx._11 = FX32_ONE;
    if (extendedBg[0]) {
        G2_SetBG2Affine(&mtx, 0, 0, 0, 0);
        G2_SetBG3Affine(&mtx, 0, 0, 0, 0);
    }
    if (extendedBg[1]) {
        G2S_SetBG2Affine(&mtx, 0, 0, 0, 0);
        G2S_SetBG3Affine(&mtx, 0, 0, 0, 0);
    }
    GX_SetVisiblePlane(GX_PLANEMASK_BG0 | GX_PLANEMASK_BG1 | GX_PLANEMASK_OBJ);
    GXS_SetVisiblePlane(subPlanes);
    func_02077290(0);
    displayMode = mode;
}

void GraphicsManager::setMaterialColors(u32 materialIndex, u8 lightFlags, FxColor ambient, FxColor diffuse, FxColor specular) {
    if (materialIndex <= 3) {
        materialAmbient[materialIndex] = ambient;
        materialDiffuse[materialIndex] = diffuse;
        materialSpecular[materialIndex] = specular;
        materialLights[materialIndex] = lightFlags;
    }
}

u8 GraphicsManager::getMaterialColors(u32 materialIndex, FxColor* ambient, FxColor* diffuse, FxColor* specular) {
    if (materialIndex > 3) {
        return 0;
    }
    *ambient = materialAmbient[materialIndex];
    *diffuse = materialDiffuse[materialIndex];
    *specular = materialSpecular[materialIndex];
    return materialLights[materialIndex];
}

void GraphicsManager::setFog(u32 fogEnabled_, FxColor color, s32 fogSlope_, int fogOffset_) {
    G3X_SetFogColor(GX_RGB(color.r / 0x84, color.g / 0x84, color.b / 0x84), 0);
    fogEnabled = fogEnabled_;
    fogSlope = fogSlope_;
    fogOffset = fogOffset_;
}

void GraphicsManager::loadFont() {
    if (fontScreen != 0) {
        return;
    }
    fontScreen = new MapScreen();
    font = new MapCharacters();
    fontPalette = new MapPalette();
    fontScreen->createBlank(0x20, 0x20);
    font->loadFromMemory((void*)fontNcgr);
    fontPalette->loadFromMemory(fontNclr);
    fontScreenData = (u32)fontScreen->screenData.entries;
    fontCharData = font->characterData->pRawData;
    fontPaletteData = (u32)fontPalette->paletteData->pRawData;
    MI_CpuClearFast(mainTextMap, sizeof(mainTextMap));
    MI_CpuClearFast(subTextMap, sizeof(subTextMap));
}

void GraphicsManager::setupTextLayer() {
    for (int i = 0; i < 16; i++) {
        bgSlotPalette[0][i] = -1;
        bgSlotPalette[1][i] = -1;
        bgPalettePlaced[0][i] = 0;
        bgPalettePlaced[1][i] = 0;
    }
    for (int j = 0; j < 2; j++) {
        s32 n = paletteSlotsAcquire(&bgPalettes[j], fontPalette, 7, 0);
        if (n != -1) {
            fontPalette->paletteSlots[j][7] = n;
            bgSlotPalette[j][n] = 7;
            bgPalettePlaced[j][7] = 1;
            paletteSlotsRelease(&bgPalettes[j], n);
        }
    }
    for (int k = 0; k < 2; k++) {
        CharArea* charArea = k != 0 ? subCharAreas[1] : mainCharAreas[1];
        for (u32 n = 0; n < LoadedGlyphCount<int>::n; n++) {
            charAreaAdd(charArea, font, n);
        }
    }
    G2_SetBG1Offset(0, 0);
    G2S_SetBG1Offset(0, 0);
    *(u16*)HW_DB_BG_PLTT = 0x7fff;
}

void GraphicsManager::clearMainText(int a) {
    int row;
    int col;
    u16* cell;
    for (row = 0; row < 24; row++) {
        if (a != 0) {
            cell = mainTextMap[row + 32];
        } else {
            cell = mainTextMap[row];
        }
        for (col = 0; col < 32; col++) {
            *cell++ = 0;
        }
    }
}

void GraphicsManager::clearSubText(int a) {
    int row;
    int col;
    u16* cell;
    for (row = 0; row < 24; row++) {
        if (a != 0) {
            cell = subTextMap[row + 32];
        } else {
            cell = subTextMap[row];
        }
        for (col = 0; col < 32; col++) {
            *cell++ = 0;
        }
    }
}

// loadMainTextColors and loadSubTextColors (screens 0 and 1) share this code.
inline void GraphicsManager::loadTextColors(int sub, int load) {
    PaletteSlots* bgPalette = &bgPalettes[sub];
    for (int i = 0; i < 4; i++) {
        if (load != 0) {
            textColorPalettes[sub][i] = paletteSlotsAcquire(bgPalette, fontPalette, i, 0);
            if (textColorPalettes[sub][i] != -1) {
                MIi_CpuCopy16((void*)(fontNclr + 0x28 + (i + 1) * 0x10),
                              (u8*)bgPalette->paletteMemory + textColorPalettes[sub][i] * 0x20, 0x10);
            }
        } else if (textColorPalettes[sub][i] != -1) {
            paletteSlotsRelease(bgPalette, textColorPalettes[sub][i]);
        }
    }
}

void GraphicsManager::loadMainTextColors(int load) {
    loadTextColors(0, load);
}

void GraphicsManager::loadSubTextColors(int load) {
    loadTextColors(1, load);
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
        color %= mainTextColorCount;
        pal = textColorPalettes[0][color] & 15;
    }
    for (const char* ch = buf; *ch != 0; ch++) {
        u32 glyph = charToGlyph(ch[0]);
        mainTextMap[y][x] = (u16)(pal << 12) | font->charSlots[0][glyph];
        if (++x >= 0x100) {
            break;
        }
    }
    if (scrollTextActive) {
        flushTextMaps();
    }
}

void GraphicsManager::printMainRight(int x, int y, int color, const char* fmt, ...) {
    char buf[33];
    va_list va;
    va_start(va, fmt);
    vsnprintf(buf, 33, fmt, va);
    int pal;
    if (color < 0) {
        pal = -1 - color;
    } else {
        color %= mainTextColorCount;
        pal = textColorPalettes[0][color] & 15;
    }
    y += 32;
    for (const char* ch = buf; *ch != 0; ch++) {
        u32 glyph = charToGlyph(ch[0]);
        mainTextMap[y][x] = (u16)(pal << 12) | font->charSlots[0][glyph];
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
        color %= subTextColorCount;
        pal = textColorPalettes[1][color] & 15;
    }
    for (const char* ch = buf; *ch != 0; ch++) {
        u32 glyph = charToGlyph(ch[0]);
        subTextMap[y][x] = (u16)(pal << 12) | font->charSlots[1][glyph];
        if (++x >= 0x100) {
            break;
        }
    }
}

void GraphicsManager::printSubRight(int x, int y, int color, const char* fmt, ...) {
    char buf[33];
    va_list va;
    va_start(va, fmt);
    vsnprintf(buf, 33, fmt, va);
    int pal;
    if (color < 0) {
        pal = -1 - color;
    } else {
        color %= subTextColorCount;
        pal = textColorPalettes[1][color] & 15;
    }
    y += 32;
    for (const char* ch = buf; *ch != 0; ch++) {
        u32 glyph = charToGlyph(ch[0]);
        subTextMap[y][x] = (u16)(pal << 12) | font->charSlots[1][glyph];
        if (++x >= 0x100) {
            break;
        }
    }
}

void GraphicsManager::setTextColor(u32 color, int sel) {
    CharArea* charArea;
    if (sel) {
        charArea = subCharAreas[1];
    } else {
        charArea = mainCharAreas[1];
    }
    u8* buf = font->characterData->pRawData;
    u8* dst = charArea->vram;
    u8 lo = color & 15;
    u8 hi = lo << 4;
    u8 both = hi | lo;
    u8* p = buf;
    u32 size;
    u32 n = LoadedGlyphCount<int>::n;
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
        MI_DmaCopy16(3, buf, dst + font->charSlots[sel][(u16)i] * 32, 32);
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

void GraphicsManager::setMainTextScroll(s32 mainTextScrollX_, s32 mainTextScrollY_) {
    textScrollPending[0] = 1;
    mainTextScrollX = mainTextScrollX_;
    mainTextScrollY = mainTextScrollY_;
}

void GraphicsManager::setSubTextScroll(s32 subTextScrollX_, s32 subTextScrollY_) {
    textScrollPending[1] = 1;
    subTextScrollX = subTextScrollX_;
    subTextScrollY = subTextScrollY_;
}

void GraphicsManager::flushTextMaps() {
    if ((GX_GetVisiblePlane() & GX_PLANEMASK_BG1) && displayMode != 7 && displayMode != 5) {
        if (textScrollPending[0]) {
            textScrollPending[0] = 0;
            *(vu32*)0x4000014 = (mainTextScrollX & 0xffff) | (mainTextScrollY << 16);
            DC_FlushRange(mainTextMap, (wideTextMap[0] ? 4 : 2) << 10);
            GX_LoadBG1Scr(mainTextMap, 0, (wideTextMap[0] ? 4 : 2) << 10);
        } else {
            DC_FlushRange(mainTextMap, (wideTextMap[0] ? 4 : 2) << 10);
            GX_LoadBG1Scr(mainTextMap, 0, (wideTextMap[0] ? 4 : 2) << 10);
        }
        if (autoClearText[0]) {
            clearMainText(0);
        }
    }
    if (GXS_GetVisiblePlane() & GX_PLANEMASK_BG1) {
        if (textScrollPending[1]) {
            textScrollPending[1] = 0;
            *(vu32*)0x4001014 = (subTextScrollX & 0xffff) | (subTextScrollY << 16);
            DC_FlushRange(subTextMap, (wideTextMap[1] ? 4 : 2) << 10);
            GXS_LoadBG1Scr(subTextMap, 0, (wideTextMap[1] ? 4 : 2) << 10);
        } else {
            DC_FlushRange(subTextMap, (wideTextMap[1] ? 4 : 2) << 10);
            GXS_LoadBG1Scr(subTextMap, 0, (wideTextMap[1] ? 4 : 2) << 10);
        }
        if (autoClearText[1]) {
            clearSubText(0);
        }
    }
}

void GraphicsManager::setBlendAlpha(u32 plane1, s32 plane2, s32 ev1Percent, s32 ev2Percent, u8 sub) {
    s32 cc = ev1Percent << 12;
    s32 dd = ev2Percent << 12;
    if (sub) {
        blends[1].brightnessPending = 0;
        blends[1].alphaPending = 1;
        blends[1].plane1 = plane1;
        blends[1].plane2OrBrightness = plane2;
        blends[1].ev1 = cc / 0x6400;
        blends[1].ev2 = dd / 0x6400;
    } else {
        blends[0].brightnessPending = 0;
        blends[0].alphaPending = 1;
        blends[0].plane1 = plane1;
        blends[0].plane2OrBrightness = plane2;
        blends[0].ev1 = cc / 0x6400;
        blends[0].ev2 = dd / 0x6400;
    }
}

void GraphicsManager::setBrightness(u32 plane, s32 brightness, BOOL sub) {
    brightness = (brightness << 4) >> 12;
    if (sub) {
        blends[1].brightnessPending = 1;
        blends[1].alphaPending = 0;
        blends[1].plane1 = plane;
        blends[1].plane2OrBrightness = brightness;
    } else {
        blends[0].brightnessPending = 1;
        blends[0].alphaPending = 0;
        blends[0].plane1 = plane;
        blends[0].plane2OrBrightness = brightness;
    }
}

void GraphicsManager::setLoadingSprites(Visual2dSprite** objs, u32 count, int mode, u8 flag) {
    for (u32 i = 0; i < count; i++) {
        loadingSprites[i] = objs[i];
    }
    if (count != 0) {
        G2_SetBlendBrightness(63, 16);
        OS_WaitVBlankIntr();
        if (flag) {
            beginOamFrame();
            flushOam(0);
            clearSpritePalette(0);
        }
        G3_SwapBuffers(GX_SORTMODE_MANUAL, GX_BUFFERMODE_W);
        for (u32 i = 0; i < count; i++) {
            if (loadingSprites[i]) {
                Visual2dSpriteContextFast* context = (Visual2dSpriteContextFast*)loadingSprites[i]->context;
                if (context == 0) {
                    context = new (spriteContextPool) Visual2dSpriteContextFast(&loadingSprites[i]->cellsName, loadingSprites[i]);
                }
                loadingSprites[i]->context = (VisualContext*)context;
                context->drawSprite();
            }
        }
        s32 transferSrc = 0;
        s32 transferDst = 0;
        s32 transferSize = 0;
        getFirstVramTransfer(&transferSrc, &transferDst, &transferSize);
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
                        u16 origColor = orig[j];
                        int r0 = origColor & 31;
                        int g0 = (origColor & 0x3e0) >> 5;
                        int b0 = (origColor & 0x7c00) >> 10;
                        u16 targetColor = target[j];
                        int t1 = k;
                        t1 *= (targetColor & 31) - r0;
                        u8 r = r0 + (t1 >> 4);
                        int t2 = k;
                        t2 *= ((targetColor & 0x3e0) >> 5) - g0;
                        u8 g = g0 + (t2 >> 4);
                        u8 bb = b0 + ((k * (((targetColor & 0x7c00) >> 10) - b0)) >> 4);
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
        setLoadingAnimDma(transferSrc, transferDst, transferSize);
    } else {
        for (u32 i = 0; i < 8; i++) {
            loadingSprites[i] = 0;
        }
        scrollTextActive = 0;
        setLoadingAnimDma(0, 0, 0);
        OS_WaitVBlankIntr();
        G2_SetBlendBrightness(63, 16);
    }
}

void GraphicsManager::setLoadingSpriteCell(int loadingSpriteIndex, s32 cell) {
    if (loadingSpriteIndex >= 0 && loadingSpriteIndex < sizeof(loadingSprites) / sizeof(loadingSprites[0])) {
        Visual2dSprite* loadingSprite = loadingSprites[loadingSpriteIndex];
        if (loadingSprite != 0) {
            Visual2dSpriteContextFast* context = (Visual2dSpriteContextFast*)loadingSprite->context;
            if (context != 0) {
                loadingSprite->animated = 0;
                loadingSprite->cell = cell;
                context->drawSprite();
            }
        }
    }
}

BOOL GraphicsManager::getModelSize(const NameId<GraphicsNames>& name, VecFx32* out) {
    ModelHandle handle = ResourceTable<ModelTable>::Single::getInstance()->get(name, 0);
    bool ok = handle.p.ptr != 0 && handle.p.ptr->loaded != 0;
    Model* model = static_cast<Model*>(handle.p.ptr);
    if (ok && model->modelSet != 0) {
        NNSG3dResMdl* mdl = NNS_G3dGetMdlByIdx(model->modelSet, 0);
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

void GraphicsManager::stampSpriteOnCanvas(Visual2dSprite* obj, u32 position) {
    if (canvasScreen != 0) {
        obj->getContext()->stampCell((const fx32*)position, canvasScreen, canvasChars);
        canvasDirty = 1;
    }
}

void GraphicsManager::clearCanvasTile(const VecFx32* pos) {
    if (canvasScreen != 0) {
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
        MI_CpuClearFast(canvasChars + (base + x % 32 + (y % 32) * 32) * 32, 32);
        canvasDirty = 1;
    }
}

void GraphicsManager::setCanvasScroll(const VecFx32* scroll, const VecFx32* offset) {
    canvasX = scroll->x;
    canvasY = scroll->y;
    if (canvasX < 0) {
        canvasX = 0;
    }
    if (canvasX > 0xff000) {
        canvasX = 0xff000;
    }
    if (canvasY < 0) {
        canvasY = 0;
    }
    if (canvasY > 0xff000) {
        canvasY = 0xff000;
    }
    canvasOffsetX = offset->x;
    canvasOffsetY = offset->y;
    canvasDirty = 1;
}

void GraphicsManager::clearCanvas() {
    GXS_SetVisiblePlane(GXS_GetVisiblePlane() | GX_PLANEMASK_BG3);
    MI_CpuClearFast(canvasChars, 0x20000);
    MI_CpuClearFast(canvasScreen, 0x2000);
    canvasDirty = 1;
}

void GraphicsManager::flushCanvas() {
    canvasDirty = 0;
    if (canvasChars != 0) {
        int px = canvasX >> 12;
        int tx = px / 8;
        int py = canvasY >> 12;
        int ty = py / 8;
        if (tx < 0) {
            tx = 0;
        }
        if (ty < 0) {
            ty = 0;
        }
        *(vu32*)0x400101c = ((px % 8 - (canvasOffsetX >> 12)) & 0xffff) | ((py % 8 - (canvasOffsetY >> 12)) << 16);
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
                int cell = base + x % 32 + (y % 32) * 32;
                DC_FlushRange(canvasChars + cell * 32, 32);
                MI_CpuCopy16(canvasChars + cell * 32, (u8*)0x6210000 + n * 32, 32);
                ((u16*)0x620b000)[n] = (n & 0x3ff) | (canvasScreen[cell] & 0xf000);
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
            int cell = base + x % 32 + (y % 32) * 32;
            DC_FlushRange(canvasChars + cell * 32, 32);
            MI_CpuCopy16(canvasChars + cell * 32, (void*)(0x6210000 + (0x32f + row) * 32), 32);
            ((u16*)0x620b000)[0x400 + row * 32] = ((0x32f + row) & 0x3ff) | (canvasScreen[cell] & 0xf000);
        }
        OS_WaitVBlankIntr();
    }
}

void GraphicsManager::addSpriteToAffineLayer(Visual2dMapView* map, Visual2dSprite* sprite, u32 pos, u8 id) {
    addSpriteToAffineMap(map->getContext(), sprite->getContext(), pos, id);
}

void GraphicsManager::drawSpriteToBitmap(Visual2dSprite* obj, const FxVec2* pos, u32 pal) {
    Visual2dSpriteContextFast* context = obj->getContext();
    if (bitmapBgs[obj->screen] != 0) {
        bitmapBgDrawSprite(bitmapBgs[obj->screen], context, pos, pal);
    }
}

void GraphicsManager::clearBitmap(int bitmapBgIndex) {
    if (bitmapBgs[bitmapBgIndex] != 0) {
        bitmapBgClear(bitmapBgs[bitmapBgIndex]);
    }
}

void GraphicsManager::setBitmapPixel(const VecFx32* pos, u32 color, int bitmapBgIndex) {
    if (bitmapBgs[bitmapBgIndex] != 0) {
        bitmapBgSetPixel(bitmapBgs[bitmapBgIndex], pos->x >> 12, pos->y >> 12, color);
    }
}

void GraphicsManager::setBitmapColor(u32 paletteIndex, u32 color, int bitmapBgIndex) {
    if (bitmapBgs[bitmapBgIndex] != 0) {
        bitmapBgSetColor(bitmapBgs[bitmapBgIndex], paletteIndex, color);
    }
}

int GraphicsManager::getBitmapPixel(const VecFx32* pos, int bitmapBgIndex) {
    if (bitmapBgs[bitmapBgIndex] != 0) {
        return bitmapBgGetPixel(bitmapBgs[bitmapBgIndex], pos->x >> 12, pos->y >> 12);
    }
    return 0;
}

// Was func_020485b0.
BOOL GraphicsManager::isNotCanvasMode() {
    if (displayMode != 6) {
        return TRUE;
    }
    return FALSE;
}

// ======== 0x0204820c .. 0x02046db4 ========

void GraphicsManager::setLinePalette(u32 line, int paletteIndex, const NameId<MapNames>& id, u8 sub) {
    if (line == 0) {
        line = 0x200;
    }
    u16* pal = sub ? bgPalettes[1].paletteMemory : bgPalettes[0].paletteMemory;
    LinePaletteTransfer* found = 0;
    BOOL same = FALSE;
    for (u32 i = 0; i < 3; i++) {
        if (line == linePaletteTransfers[i].line && paletteIndex == linePaletteTransfers[i].paletteIndex && linePaletteTransfers[i].dst == pal + paletteIndex * 16) {
            same = TRUE;
            found = &linePaletteTransfers[i];
            break;
        }
    }
    if (found == 0) {
        for (u32 i = 0; i < 3; i++) {
            if (linePaletteTransfers[i].src == 0) {
                found = &linePaletteTransfers[i];
                break;
            }
        }
    }
    if (found == 0) {
        return;
    }
    BOOL fail = TRUE;
    OSIntrMode state;  // declared here: with the declaration at its assignment the stack slots of palette and state swap
    ResourceTable<MapPaletteTable>::Handle handle = ResourceTable<MapPaletteTable>::Single::getInstance()->get(id, 0);
    MapPalette* palette = static_cast<MapPalette*>(handle.p.ptr);
    if (palette != 0) {
        if (same && palette != 0 && palette->paletteData != 0) {
            state = OS_DisableInterrupts();
            found->paletteHandle = handle;
            found->src = palette->paletteData->pRawData;
            found->dst = pal + paletteIndex * 16;
            found->size = palette->usedPalettes << 5;
            fail = FALSE;
            OS_RestoreInterrupts(state);
        } else if (palette != 0 && palette->paletteData != 0) {
            found->paletteHandle = handle;
            found->src = palette->paletteData->pRawData;
            found->dst = pal + paletteIndex * 16;
            found->size = palette->usedPalettes << 5;
            fail = FALSE;
        }
    }
    if (fail) {
        found->line = 0x10000;
        found->paletteHandle.reset();
        found->src = 0;
        found->paletteIndex = -1;
        found->size = 0;
        found->done = 0;
        BOOL any = FALSE;
        for (u32 i = 0; i < 3; i++) {
            if (linePaletteTransfers[i].src != 0 && linePaletteTransfers[i].line != 0x200) {
                any = TRUE;
                break;
            }
        }
        if (!any) {
            OS_DisableIrqMask(2);
            hblankEnabled = 0;
        }
        return;  // the ROM destroys handle on each path
    }
    found->paletteIndex = paletteIndex;
    found->line = line;
    if (!hblankEnabled && line != 0x200) {
        OS_SetIrqFunction(2, hblankHandler);
        OS_EnableIrqMask(2);
        GX_HBlankIntr(TRUE);
        hblankEnabled = 1;
    }
}

void GraphicsManager::clearLinePalettes() {
    if (hblankEnabled) {
        OS_DisableIrqMask(2);
    }
    hblankEnabled = 0;
    for (u32 i = 0; i < 3; i++) {
        LinePaletteTransfer& linePaletteTransfer = linePaletteTransfers[i];
        linePaletteTransfer.paletteHandle.reset();
        linePaletteTransfer.src = 0;
        linePaletteTransfer.dst = 0;
        linePaletteTransfer.line = 0x10000;
        linePaletteTransfer.paletteIndex = -1;
        linePaletteTransfer.size = 0;
        linePaletteTransfer.done = 0;
    }
}

void GraphicsManager::queuePaletteCopy(BOOL sub, int start, int count, const void* src) {
    u16* dst = (sub ? (u16*)0x5000600 : (u16*)0x5000200) + start;
    OSIntrMode state = OS_DisableInterrupts();
    BOOL found = FALSE;
    if (paletteCopiesPending) {
        for (u32 i = 0; i < 8; i++) {
            if (paletteCopies[i].dst == dst) {
                memcpy(paletteCopies[i].colors, src, count * 2);
                paletteCopies[i].size = count * 2;
                found = TRUE;
                break;
            }
        }
    }
    if (!found) {
        for (u32 i = 0; i < 8; i++) {
            if (paletteCopies[i].size == 0) {
                memcpy(paletteCopies[i].colors, src, count * 2);
                paletteCopies[i].dst = dst;
                paletteCopies[i].size = count * 2;
                break;
            }
        }
    }
    paletteCopiesPending = 1;
    OS_RestoreInterrupts(state);
}

void GraphicsManager::onVBlank() {
    for (u32 i = 0; i < 3; i++) {
        LinePaletteTransfer& linePaletteTransfer = linePaletteTransfers[i];
        if (linePaletteTransfer.line == 0x200) {
            MIi_CpuCopy16(linePaletteTransfer.src, linePaletteTransfer.dst, linePaletteTransfer.size);
            linePaletteTransfer.done = 1;
        } else {
            linePaletteTransfer.done = 0;
        }
    }
    if (paletteCopiesPending) {
        for (u32 i = 0; i < 8; i++) {
            if (paletteCopies[i].size != 0) {
                MIi_CpuCopy16(paletteCopies[i].colors, paletteCopies[i].dst, paletteCopies[i].size);
                paletteCopies[i].size = 0;
            }
        }
        paletteCopiesPending = 0;
    }
    if (scrollTextActive) {
        updateScrollingText();
    }
}

void GraphicsManager::startScrollingText(const u8* str, s32 scrollTextColor_, s32 scrollTextY_, s32 scrollTextSpeed_, u8 scrollTextLoop_, s32 scrollTextOffsetY_) {
    clearMainText(TRUE);
    clearMainText(FALSE);
    if (str == 0 || *str == 0) {
        scrollTextActive = 0;
        return;
    }
    scrollTextOffsetY = scrollTextOffsetY_;
    scrollTextSpeed = scrollTextSpeed_;
    scrollTextY = scrollTextY_;
    scrollTextColor = scrollTextColor_;
    scrollTextBlanks = 0;
    scrollTextPos = 0x100;
    scrollTextActive = 1;
    scrollTextNext = scrollText;
    scrollTextLoop = scrollTextLoop_;
    if (scrollText != str) {
        formatString((char*)scrollText, 0x100, "%s", str);
    }
    setMainTextScroll(scrollTextPos, 0);
    u8 buf[40];
    s8 i = 0;
    u8* dst = buf;
    for (; i < 32 && *str; i++) {
        *dst = *str++;
        scrollTextNext++;
        dst++;
    }
    buf[i] = 0;
    printMain(0, scrollTextY, scrollTextColor, (char*)buf);
}

void GraphicsManager::setScrollingTextSpeed(s32 scrollTextSpeed_) { scrollTextSpeed = scrollTextSpeed_; }

void GraphicsManager::updateScrollingText() {
    scrollTextPos += scrollTextSpeed;
    s32 excess = scrollTextPos % scrollTextSpeed;
    if (excess != 0) {
        scrollTextPos -= excess;
    }
    if (scrollTextPos >= 0x3ff) {
        scrollTextPos = 0x1ff;
    }
    if (scrollTextPos >= 0x200 && scrollTextPos < 0x300) {
        if (scrollTextPos % 8 == 0) {
            int i = (scrollTextPos - 0x200) / 8;
            char str[2];
            if (scrollTextNext != 0 && *scrollTextNext != 0) {
                str[0] = *scrollTextNext;
                scrollTextNext++;
            } else {
                scrollTextBlanks++;
                str[0] = ' ';
            }
            str[1] = 0;
            printMainRight(i, scrollTextY, scrollTextColor, str);
        }
    } else if (scrollTextPos >= 0x300 && scrollTextPos % 8 == 0) {
        int i = (scrollTextPos - 0x300) / 8;
        char str[2];
        if (scrollTextNext != 0 && *scrollTextNext != 0) {
            str[0] = *scrollTextNext;
            scrollTextNext++;
        } else {
            scrollTextBlanks++;
            str[0] = ' ';
        }
        str[1] = 0;
        printMain(i, scrollTextY, scrollTextColor, str);
    }
    if (scrollTextBlanks == 33) {
        if (scrollTextLoop) {
            startScrollingText(scrollText, scrollTextColor, scrollTextY, scrollTextSpeed, 1, scrollTextOffsetY);
        } else {
            startScrollingText(0, 0, 0, 0, 0, 0);
        }
    }
    setMainTextScroll(scrollTextPos, scrollTextOffsetY);
    flushTextMaps();
}

u8 GraphicsManager::isExtendedBg(int screen) { return extendedBg[screen]; }

void GraphicsManager::setSpritePalette(const NameId<SpriteNames>& id, int which) {
    PaletteSlots& objPalette = objPalettes[which];
    ResourceTable<SpritePaletteTable>::Handle handle = ResourceTable<SpritePaletteTable>::Single::getInstance()->get(id, 0);
    SpritePaletteView* palette = static_cast<SpritePaletteView*>(handle.p.ptr);
    if (handle.p.ptr != 0) {
        if (handle.p.ptr != 0 && palette->paletteData != 0 && palette->paletteData->pRawData != 0) {
            MIi_CpuCopy16(palette->paletteData->pRawData, objPalette.paletteMemory, 0x200);
        }
        if (which) {
            subObjPaletteState = 2;
        } else {
            mainObjPaletteState = 2;
        }
    }
}

void GraphicsManager::clearSpritePalette(BOOL which) {
    if (which) {
        subObjPaletteState = 0;
    } else {
        mainObjPaletteState = 0;
    }
}

void GraphicsManager::setMapColor(Visual2dMap* map, u32 colorIndex, u16 color) {
    if (map == 0) {
        bgPalettes[1].paletteMemory[colorIndex] = color;
        bgPalettes[0].paletteMemory[colorIndex] = color;
        return;
    }
    Visual2dTileMapContext* context = (Visual2dTileMapContext*)map->context;
    if (context == 0) {
        context = new (mapContextPool) Visual2dTileMapContext(&map->screenName, map);
        map->context = (VisualContext*)context;
    }
    setTileMapColor(context, colorIndex, color);
}

BOOL GraphicsManager::copySpritePalette(const NameId<SpriteNames>& id, void* dst, int start, int count) {
    ResourceTable<SpritePaletteTable>::Handle handle = ResourceTable<SpritePaletteTable>::Single::getInstance()->get(id, 0);
    if (handle.p.ptr != 0) {
        MIi_CpuCopy16(static_cast<SpritePaletteView*>(handle.p.ptr)->paletteData->pRawData + start, dst, count * 2);
        return TRUE;
    }
    return FALSE;
}

BOOL GraphicsManager::copyMapPalette(const NameId<MapNames>& id, void* dst, int start, int count) {
    ResourceTable<MapPaletteTable>::Handle handle = ResourceTable<MapPaletteTable>::Single::getInstance()->get(id, 0);
    if (handle.p.ptr != 0) {
        MIi_CpuCopy16(static_cast<MapPalette*>(handle.p.ptr)->paletteData->pRawData + start, dst, count * 2);
        return TRUE;
    }
    return FALSE;
}

void GraphicsManager::freeModelTextureData(const NameId<GraphicsNames>& id) {
    ModelHandle handle = ResourceTable<ModelTable>::Single::getInstance()->get(id, 0);
    if (handle.isLoaded()) {
        modelFreeTextureData(handle.p.ptr);
    }
}

void GraphicsManager::makeVisual3dContext(Visual3d* visual) {
    if (visual != 0 && visual->context == 0) {
        Visual3dContext* context = new (visual3dContextPool) Visual3dContext(visual->modelName, visual);
        visual->context = (VisualContext*)context;
    }
}

void GraphicsManager::setWaitForVBlank(u8 waitForVBlank_) { waitForVBlank = waitForVBlank_; }
u8 GraphicsManager::hasListRamOverflow() { return listRamOverflow; }
BOOL GraphicsManager::hadRecentUnderflow() { return framesSinceUnderflow < 15; }
u8 GraphicsManager::hasLineBufferUnderflow() { return lineBufferUnderflow; }
void GraphicsManager::setCaptureBlend(u8 captureEva_, u8 captureEvb_) {
    captureEva = captureEva_;
    captureEvb = captureEvb_;
}

u8 GraphicsManager::getAutoClearSubText() { return autoClearText[1]; }
u8 GraphicsManager::getAutoClearMainText() { return autoClearText[0]; }
void GraphicsManager::setAutoClearSubText(u8 enabled) { autoClearText[1] = enabled; }
void GraphicsManager::setAutoClearMainText(u8 enabled) { autoClearText[0] = enabled; }
u32 GraphicsManager::getVertexCount() { return vertexCount; }
u32 GraphicsManager::getPolygonCount() { return polygonCount; }
u32 GraphicsManager::vf12() { return unk_76C; }
void GraphicsManager::vf11(u8 v) { unk_769 = v; }
void GraphicsManager::setManualSort(u8 manualSort_) { manualSort = manualSort_; }
u8 GraphicsManager::isMainOnBottom() { return mainOnBottom; }
u32 GraphicsManager::getDisplayMode() { return displayMode; }

// 0x02046db4 (std::operator+(const string&, const char*)) and 0x02046e28 (string::replace) are not this unit's:
// instantiating them here brings do_replace/reserve and their strings into this pool, which the ROM's (0x020dd894)
// does not have. They are src/resources/name_tables.cpp's last copies.


