// TextureManager, the texture manager (the singleton textureManager, made on first use): it places the models' textures
// and palettes in texture and palette VRAM (NitroSystem's default VRAM functions), counts the bytes used (texVramUsed,
// tex4x4VramUsed, plttVramUsed) and queues their loads, which the ITCM function loadQueuedTextures does
// during the vertical blank. src/graphics/texture_manager.cpp has its functions.
#ifndef UNK_020FC150_H
#define UNK_020FC150_H

#include <nitro/types.h>
#include <vector>

#include "ref_counted.h"

struct Model;  // src/resources/model_resource.h
struct Texture;  // src/resources/model_resource.h
struct NNSG3dResName;

// A queued load (0x18 bytes): the texture and the model whose file has its data (0: plttSrc/texSrc point at it),
// the palette's VRAM address (in 8-byte units) and size, and whether it is still to load.
// EVIDENCE: what createTexture queues and loadQueuedTextures loads into VRAM (GX_LoadTex, GX_LoadTexPltt) and
//   clears pending of. Was Unk_020fc150_Load.
struct TextureLoad {
    Texture* texture;  // EVIDENCE: the Texture createTexture queued (loadQueuedTextures loads its texture and palette). Was unk_00.
    Model* model;  // EVIDENCE: the model whose texture data (getTextureData) the load copies from; unregisterModel drops its loads. Was unk_04.
    void* plttSrc;  // EVIDENCE: the palette's source when there is no model (GX_LoadTexPltt's source). Was unk_08.
    void* texSrc;  // EVIDENCE: the texture's source when there is no model (GX_LoadTex's source). Was unk_0C.
    u16 plttAddr;  // EVIDENCE: a palette-only load's VRAM address in 8-byte units (GX_LoadTexPltt(plttSrc, plttAddr << 3, ...)). Was unk_10.
    u16 plttLoadSize;  // EVIDENCE: a palette-only load's size (GX_LoadTexPltt's size). Was unk_12.
    u8 pending;  // EVIDENCE: 1 when queued; loadQueuedTextures clears it once loaded, freeTexture / unregisterModel when dropped. Was unk_14.

    TextureLoad() : texture(0), model(0), plttSrc(0), texSrc(0), pending(0) {}
};

// EVIDENCE: makes the models' Texture objects (pool "dsTexture"), allocates and frees their texture and palette VRAM
//   (NNS_GfdDefaultFuncAllocTexVram, ...) and queues their loads; Model binds its textures through it. Was
//   Unk_020fc150.
struct TextureManager {
    s32 texVramUsed;  // EVIDENCE: the texture bytes allocated (createTexture adds, freeTexture subtracts texSize; not 4x4); drawPerfBars shows it. Was unk_00.
    s32 tex4x4VramUsed;  // EVIDENCE: the same for 4x4-compressed textures (format 5). Was unk_04.
    s32 plttVramUsed;  // EVIDENCE: the palette bytes allocated (plttSize). Was unk_08.
    std::vector<TextureLoad> loadQueue;  // EVIDENCE: the loads createTexture queues, loadQueuedTextures runs and waitForLoads waits for. Was unk_0C.
    std::vector<u32> textures;  // EVIDENCE: 0x60 slots: the textures made (Texture*), searched by name before making one. Was unk_18.
    std::vector<u32> models;  // EVIDENCE: the registered models (Model*, registerModel / unregisterModel), searched by findTexture. Was unk_24.

    TextureManager();
    // EVIDENCE: OS_WaitVBlankIntr and loadQueuedTextures until the load queue is empty. Was func_02078434.
    void waitForLoads();
    // EVIDENCE: NNS_GfdDefaultFuncFreePlttVram(key). Was func_02078450.
    void freePaletteVram(u32 key);
    // EVIDENCE: NNS_GfdDefaultFuncAllocPlttVram(size, 0, 1). Was func_02078464.
    u32 allocPaletteVram(u32 size);
    // EVIDENCE: the byte size of the palette `name` in the texture data (by format, else up to the next palette). Was
    //   func_0207847c.
    u32 getPaletteSize(void* tex, const char* name, int fmt);
    // EVIDENCE: adds the model to models (the models findTexture searches) and, in one mode, makes all its textures
    //   into v; Model::load calls it. Was func_02078528.
    void registerModel(Model* model, std::vector<RefPtr<Texture> >* textures_);
    // EVIDENCE: the texture named name: made from a registered model's texture data, or one already made. Was
    //   func_02078664.
    Texture* findTexture(Model* model, const NNSG3dResName* name);
    // EVIDENCE: drops the model's queued loads and removes it from models; Model's destructor calls it. Was
    //   func_02078748.
    void unregisterModel(Model* model);
    // EVIDENCE: Texture's destructor calls it: gives back its VRAM, its slot and its queued load. Was func_0207880c.
    void freeTexture(Texture* texture);
    // EVIDENCE: a new Texture for entry idx of the texture data (or the one of that name already made): VRAM allocated,
    //   its load queued. Was func_020788a4.
    Texture* createTexture(Model* model, void* tex, int idx);
};

// EVIDENCE: the one TextureManager (getTextureManager makes it). Was data_020fc150.
extern "C" TextureManager* textureManager;

// EVIDENCE: textureManager, made on first use. Was getUnk_020fc150.
static inline TextureManager* getTextureManager() {
    if (textureManager == 0) {
        textureManager = new TextureManager();
    }
    return textureManager;
}

// EVIDENCE: in VCount 180..240, GX_LoadTex/GX_LoadTexPltt of the queued loads (up to 0xabe0 bytes a frame); the
//   graphics manager calls it each frame (ITCM). Was func_01ffc744.
extern "C" void loadQueuedTextures(TextureManager* self);

#endif
