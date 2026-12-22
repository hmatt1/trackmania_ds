// The tables' objects of ModelTable (tag GraphicsNames): Model, made by its loader (0x02054d08) from a
// name, and its bases. src/resources/model_resource.cpp has the functions. Included by src/graphics/graphics_manager.h, after
// Resource.
#ifndef UNK_02054D08_H
#define UNK_02054D08_H

#include <vector>

struct NNSG3dResMdlSet;
struct NNSG3dResMdl;
struct NNSG3dResFileHeader;

#include "polled_task.h"

// What TextureManager's findTexture and createTexture give (a counted object): name and paletteName are compared
// with the names of a model's texture and palette dictionaries, and give the materials' texture parameters
// (texImageParam, extraParam: width and height, texVramKey) and palette base (plttVramKey, plttFlag bit 0).
// Made by src/graphics/texture_manager.cpp from the pool texturePool (0x44-byte blocks). Its destructor gives its VRAM back (TextureManager::freeTexture). The name: the pool is named
// "dsTexture", its blocks are sizeof(Texture), and only this class's D0 frees to it (as Visual3d's pool).
// EVIDENCE: the pool its blocks come from is named "dsTexture" (texturePool, src/graphics/texture_manager.cpp); the prefix
//   dropped as for Visual2dSprite. Was dsTexture.
struct Texture : RefCounted {
    u32 name[4];  // EVIDENCE: the texture's NNSG3dResName (createTexture copies it; findTexture and bindTextures compare it). Was unk_08.
    union {
        u32 paletteName[4];  // EVIDENCE: the name with "_pl" appended: its palette's name in the palette dictionary (bindTextures compares it). Was unk_18.
        char paletteNameChars[16];  // REVISIT: one name read as words and as characters; what the original declared is not known. Was unk_18c.
    };
    u32 texImageParam;  // EVIDENCE: the texture dictionary's first word: format (bits 26..28), VRAM offset; bindTextures puts it in the materials' texImageParam. Was unk_28.
    u32 extraParam;  // EVIDENCE: the dictionary's second word: width (bits 0..10) and height (11..21) (createTexture's size, bindTextures' magW/magH). Was unk_2C.
    u32 texVramKey;  // EVIDENCE: NNS_GfdDefaultFuncAllocTexVram's key (freed by freeTexture; loadQueuedTextures' address). Was unk_30.
    u32 plttVramKey;  // EVIDENCE: NNS_GfdDefaultFuncAllocPlttVram's key (bindTextures' texPlttBase). Was unk_34.
    u32 texSize;  // EVIDENCE: the texture's byte size by format (createTexture; VRAM allocated and loaded). Was unk_38.
    u16 plttSize;  // EVIDENCE: getPaletteSize of paletteName (palette VRAM allocated and loaded). Was unk_3C.
    u16 plttOffset;  // EVIDENCE: the palette dictionary entry's first halfword: the palette data's offset in 8-byte units (loadQueuedTextures). Was unk_3E.
    u16 plttFlag;  // EVIDENCE: the entry's second halfword; bit 0 clear: bindTextures halves the palette base (NNS bindMdlPltt's 4-colour flag). Was unk_40.

    Texture() : texImageParam(0), extraParam(0), texVramKey(0), plttVramKey(0), texSize(0), plttSize(0), plttOffset(0), plttFlag(0) {}
    virtual ~Texture();
    static void* operator new(size_t size);
    static void operator delete(void* p, size_t size);
};

// REVISIT: a counted pointer like RefPtr whose release reads ptr again after the count's decrement, as the
// temporaries in Model::bindTextures's first loop and TextureManager::registerModel do (RefPtr keeps
// it, as the vectors' copies need). Which type the original pushed (or what made it read ptr again) is not known.
// EVIDENCE: a counted pointer to a Texture (addRef in the constructor, release in the destructor). Was Unk_02053f14_Ref.
struct TextureRef {
    Texture* ptr;
    TextureRef(Texture* ptr_) : ptr(ptr_) {
        if (ptr != 0) {
            ptr->refCount++;
        }
    }
    ~TextureRef() {
        if (ptr != 0) {
            ptr->refCount--;
            if (ptr->refCount == 0) {
                delete static_cast<RefCounted*>(ptr);
            }
        }
    }
};

// The base of Model (vtable 0x020ddadc for this tag). A class template: the object at 0x02055e14 has the
// same base for AnimNames, and as a template its vtables come after Model's in .data, as in the ROM.
// EVIDENCE: the base of every table object made from a file: each derived class's load reads its file by
//   name, the loaders (T::create) call load and then set loaded. Was Unk_020ddadc_T.
template <class Tag>
struct FileResource : Resource<Tag>, PolledTask {
    // EVIDENCE: 1 from construction until the loader (T::create) has called load, then 0; isLoading returns it.
    //   Was unk_10.
    u8 loading;
    FileResource() : loading(1) {}
    // EVIDENCE: reads the object's file by name ("graphics/<name>.nsbmd", ".nsbca", ...); FALSE when it is
    //   missing. Was vf7.
    virtual BOOL load(const char* name_) = 0;
    // NOTE: PolledTask's first slot; nothing calls it (the vtables' readers and the code have no call), every
    //   override is empty. Kept as vf0.
    virtual void vf0();
    // EVIDENCE: PolledTask's poll (PolledTaskList::pollAll calls it each frame and drops the object when it returns
    //   TRUE); TRUE here, FALSE for Model. Was vf1.
    virtual BOOL poll();
    // REVISIT: declared after poll only for the ROM's order of their code (poll, then isLoading); isLoading
    // overrides the base's slot, so its place here changes nothing else.
    // EVIDENCE: returns loading (1 until the loader has called load). Was vf6.
    virtual BOOL isLoading();
};

// A model (.nsbmd, with .nsbta and .nsbma when there are such files): modelSet its model set, textureData its textures
// (the file's second block, textureDataSize bytes), textures the textures bound to it.
// EVIDENCE: load reads "graphics/<name>" .nsbmd (and .nsbta, .nsbma); ModelTable's object. Was Unk_02054d08.
struct Model : FileResource<GraphicsNames> {
    std::vector<RefPtr<Texture> > textures;  // EVIDENCE: bindTextures pushes the texture manager's Texture of each texture-dictionary entry; the last user clears it (modelReleaseTextures). Was unk_14.
    NNSG3dResMdl* model;  // EVIDENCE: setupModel: NNS_G3dGetMdlByIdx(modelSet, 0); setupMaterials sets its materials. Was unk_20.
    u32 unk_24;  // NOTE: load clears it with model when it frees the file data; nothing else reads or writes it.
    s32 textureUsers;  // EVIDENCE: counted up by modelAcquireTextures (bindTextures at 1), down by modelReleaseTextures (textures cleared at 0). Was unk_28.
    void* unk_2C;  // NOTE: setupModel deletes and clears it; nothing sets it.
    NNSG3dResMdlSet* modelSet;  // EVIDENCE: loadModelFile reads the .nsbmd's first block (the model set) into it; getModelSize (vf54) reads it. Was unk_30.
    void* textureData;  // EVIDENCE: the .nsbmd's second block (the textures) read by loadModelFile; getTextureData, createTexture read it. Was unk_34.
    u32 textureDataSize;  // EVIDENCE: textureData's size (loadModelFile; modelFreeTextureData's DC_FlushRange). Was unk_38.
    void* texAnimData;  // EVIDENCE: the whole ".nsbta" file (readWholeFile in load). Was unk_3C.
    void* matAnimData;  // EVIDENCE: the whole ".nsbma" file (readWholeFile in load). Was unk_40.
    u8 unk_44;  // NOTE: load clears it after reading the .nsbmd; nothing else reads or writes it.
    u8 hasTexAnim;  // EVIDENCE: readWholeFile's result for ".nsbta" (load). Was unk_45.
    u8 hasMatAnim;  // EVIDENCE: readWholeFile's result for ".nsbma" (load). Was unk_46.
    // NOTE: unk_48..unk_50: the destructor passes each to the file system's cancelLoad unless -1 (the constructor's);
    //   nothing here sets them.
    s32 unk_48;
    s32 unk_4C;
    s32 unk_50;
    u8 unk_54;  // NOTE: only the constructor writes it (0).
    u8 isTextureBatch;  // EVIDENCE: the loader sets it for names with "texturebatch"/"textureBatch"; load then registers the model with the texture manager (registerModel), bindTextures does nothing. Was unk_55.
    fx32 boundingRadius;  // EVIDENCE: bindTextures: VEC_Mag of the bounding box size (boxW/H/D * boxPosScale) * 0x10cd (~1.05). Was unk_58.
    fx32 boundingX;  // EVIDENCE: bindTextures: boxX * boxPosScale (the box's corner). Was unk_5C.
    fx32 boundingY;  // EVIDENCE: boxY * boxPosScale. Was unk_60.
    fx32 boundingZ;  // EVIDENCE: boxZ * boxPosScale. Was unk_64.
    u8 isCar;  // EVIDENCE: load sets it when the name has "cars"; setupMaterials then gives the materials polygon ID 2 and the manager's material colours 0. Was unk_68.
    u8 isTrackOrMisc;  // EVIDENCE: load sets it when the name has "tracks" or "misc"; setupMaterials then gives the materials the manager's material colours 1. Was unk_69.

    Model(u8 flag);
    virtual ~Model();
    virtual void onFirstUser();
    virtual void onLastUser();
    virtual void onLoaded();
    virtual BOOL load(const char* name_);
    virtual void vf0();
    virtual BOOL poll();
    // EVIDENCE: the slot each file resource's destructor calls; MapPalette's, MapScreen's, MapCharacters' and the
    //   sprite banks' delete the file data they read (load) and clear the pointers into it; Model's is empty.
    //   Was vf10.
    virtual void freeFileData();

    // EVIDENCE: the paint context (src/graphics/visual3d_context.cpp) calls it to fill its paletteBuffer with a colour variant and
    //   uploads the buffer when it returns TRUE; this class's returns FALSE. Was func_02053ea0.
    // NOTE: empty stub in the ROM (returns FALSE); named from its callers (visual3d_context.cpp's paletteBuffer
    //   upload). Whether another class overrides it is not known (not virtual in the ROM).
    BOOL fillPaletteVariant(u8 a, u32 b, u16* c, u16 n);
    // EVIDENCE: getPaletteSize of the palette "custom_pl" in the model's texture data (0 without one); the paint
    //   context halves it as its palette's colour count. Was func_02053ea4.
    u32 getCustomPaletteSize();
    // EVIDENCE: returns textureData, the .nsbmd's texture block, which the texture manager reads textures from. Was
    //   func_02053efc.
    void* getTextureData();
    // EVIDENCE: the entry count of the file's first block's dictionary; the 3D element calls it on the .nsbta
    //   (texAnimData) and .nsbma (matAnimData) data for their animation count. Was func_02053f00.
    u8 getAnimationCount(const NNSG3dResFileHeader* file);
    // EVIDENCE: gets the textures from the texture manager (createTexture/findTexture), writes their VRAM places into
    //   the materials (texImageParam, texPlttBase) and computes the bounding sphere; called when the first user
    //   comes (modelAcquireTextures). Was func_02053f14.
    BOOL bindTextures();
    // EVIDENCE: sets every material's light flags, polygon attributes and colours (graphicsManager's
    //   getMaterialColors; "lights", "underside", "tracklight", "shadowback", ... by material name). Was
    //   func_020543ac.
    void setupMaterials();
    // EVIDENCE: reads path + ext (load passes ".nsbmd"): the model set block into modelSet and the texture block into
    //   textureData. Was func_02054908.
    BOOL loadModelFile(std::string path, const char* ext);
    // EVIDENCE: reads the whole file path + ext into a new buffer *out (load: ".nsbta", ".nsbma"). Was func_02054aec.
    BOOL readWholeFile(std::string path, const char* ext, void** out);
    // EVIDENCE: after the file is read (load): model = the first model, the texture vector reserved, setupMaterials.
    //   Was func_02053e4c.
    void setupModel();
    // REVISIT: the loader's last step once load has loaded it, as an inline only so that 0x02054d08 keeps the object
    // in one register for both statements; written in the loader it reloads it. What the original had is not known.
    // EVIDENCE: ModelTable::create's final step: loaded = 1, then onLoaded. Was func_02054d08_a, then create_a.
    void markLoaded() {
        loaded = 1;
        onLoaded();
    }
};

// Its textures' users (src/resources/model_resource.cpp): the first binds them, the last releases them.
extern "C" {
void modelReleaseTextures(Resource<GraphicsNames>* self);
void modelAcquireTextures(Resource<GraphicsNames>* self);
}

#endif
