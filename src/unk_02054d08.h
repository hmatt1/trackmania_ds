// The tables' objects of ModelTable (tag GraphicsNames): Model, made by its loader (0x02054d08) from a
// name, and its bases. src/unk_02054d08.cpp has the functions. Included by src/unk_02046e5c.h, after
// Resource.
#ifndef UNK_02054D08_H
#define UNK_02054D08_H

#include <vector>

struct NNSG3dResMdlSet;
struct NNSG3dResMdl;
struct NNSG3dResFileHeader;

#include "unk_020ddbbc.h"

// What TextureManager's findTexture and createTexture give (a counted object: unk_04 is its count): unk_08 and
// unk_18 are compared with the names of a model's texture and palette dictionaries, and give the materials'
// texture parameters (unk_28, unk_2C: width and height, unk_30) and palette base (unk_34, unk_40 bit 0).
// Made by src/unk_02078434.cpp from the pool texturePool (0x44-byte blocks): unk_08 the texture's name, unk_18
// its palette's ("<name>_pl"), unk_28/unk_2C the texture's two dictionary words, unk_30/unk_34 its texture and
// palette VRAM keys, unk_38 the texture's size, unk_3C the palette's size, unk_3E/unk_40 the palette dictionary's
// two halfwords. Its destructor gives its VRAM back (TextureManager::freeTexture). The name: the pool is named
// "dsTexture", its blocks are sizeof(Texture), and only this class's D0 frees to it (as Visual3d's pool).
// EVIDENCE: the pool its blocks come from is named "dsTexture" (texturePool, src/unk_02078434.cpp); the prefix
//   dropped as for Visual2dSprite. Was dsTexture.
struct Texture : RefCounted {
    u32 unk_08[4];
    union {
        u32 unk_18[4];
        char unk_18c[16];  // REVISIT: one name read as words and as characters; what the original declared is not known
    };
    u32 unk_28;
    u32 unk_2C;
    u32 unk_30;
    u32 unk_34;
    u32 unk_38;
    u16 unk_3C;
    u16 unk_3E;
    u16 unk_40;

    Texture() : unk_28(0), unk_2C(0), unk_30(0), unk_34(0), unk_38(0), unk_3C(0), unk_3E(0), unk_40(0) {}
    virtual ~Texture();
    static void* operator new(size_t size);
    static void operator delete(void* p, size_t size);
};

// REVISIT: a counted pointer like RefPtr whose release reads ptr again after the count's decrement, as the
// temporaries in Model::bindTextures's first loop and TextureManager::registerModel do (RefPtr keeps
// it, as the vectors' copies need). Which type the original pushed (or what made it read ptr again) is not known.
struct Unk_02053f14_Ref {
    Texture* ptr;
    Unk_02053f14_Ref(Texture* p) : ptr(p) {
        if (ptr != 0) {
            ptr->refCount++;
        }
    }
    ~Unk_02053f14_Ref() {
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
    virtual BOOL load(const char* name) = 0;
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

// A model (.nsbmd, with .nsbta and .nsbma when there are such files): unk_30 its model set, unk_34 its textures
// (the file's second block, unk_38 bytes), unk_14 the textures bound to it.
// EVIDENCE: load reads "graphics/<name>" .nsbmd (and .nsbta, .nsbma); ModelTable's object. Was Unk_02054d08.
struct Model : FileResource<GraphicsNames> {
    std::vector<RefPtr<Texture> > unk_14;
    NNSG3dResMdl* unk_20;
    u32 unk_24;
    s32 unk_28;
    void* unk_2C;
    NNSG3dResMdlSet* unk_30;  // vf54
    void* unk_34;
    u32 unk_38;
    void* unk_3C;
    void* unk_40;
    u8 unk_44;
    u8 unk_45;
    u8 unk_46;
    s32 unk_48;
    s32 unk_4C;
    s32 unk_50;
    u8 unk_54;
    u8 unk_55;
    fx32 unk_58;
    fx32 unk_5C;
    fx32 unk_60;
    fx32 unk_64;
    u8 unk_68;
    u8 unk_69;

    Model(u8 flag);
    virtual ~Model();
    virtual void onFirstUser();
    virtual void onLastUser();
    virtual void onLoaded();
    virtual BOOL load(const char* name);
    virtual void vf0();
    virtual BOOL poll();
    // EVIDENCE: the slot each file resource's destructor calls; MapPalette's, MapScreen's, MapCharacters' and the
    //   sprite banks' delete the file data they read (load) and clear the pointers into it; Model's is empty.
    //   Was vf10.
    virtual void freeFileData();

    // EVIDENCE: the paint context (src/unk_02071d9c.cpp) calls it to fill its paletteBuffer with a colour variant and
    //   uploads the buffer when it returns TRUE; this class's returns FALSE. Was func_02053ea0.
    // NOTE: empty here (returns FALSE); whether another class overrides it is not known (not virtual in the ROM).
    BOOL fillPaletteVariant(u8 a, u32 b, u16* c, u16 n);
    // EVIDENCE: getPaletteSize of the palette "custom_pl" in the model's texture data (0 without one); the paint
    //   context halves it as its palette's colour count. Was func_02053ea4.
    u32 getCustomPaletteSize();
    // EVIDENCE: returns unk_34, the .nsbmd's texture block, which the texture manager reads textures from. Was
    //   func_02053efc.
    void* getTextureData();
    // EVIDENCE: the entry count of the file's first block's dictionary; the 3D element calls it on the .nsbta
    //   (unk_3C) and .nsbma (unk_40) data for their animation count. Was func_02053f00.
    u8 getAnimationCount(const NNSG3dResFileHeader* file);
    // EVIDENCE: gets the textures from the texture manager (createTexture/findTexture), writes their VRAM places into
    //   the materials (texImageParam, texPlttBase) and computes the bounding sphere; called when the first user
    //   comes (modelAcquireTextures). Was func_02053f14.
    BOOL bindTextures();
    // EVIDENCE: sets every material's light flags, polygon attributes and colours (graphicsManager's
    //   getMaterialColors; "lights", "underside", "tracklight", "shadowback", ... by material name). Was
    //   func_020543ac.
    void setupMaterials();
    // EVIDENCE: reads path + ext (load passes ".nsbmd"): the model set block into unk_30 and the texture block into
    //   unk_34. Was func_02054908.
    BOOL loadModelFile(std::string path, const char* ext);
    // EVIDENCE: reads the whole file path + ext into a new buffer *out (load: ".nsbta", ".nsbma"). Was func_02054aec.
    BOOL readWholeFile(std::string path, const char* ext, void** out);
    // EVIDENCE: after the file is read (load): unk_20 = the first model, the texture vector reserved, setupMaterials.
    //   Was func_02053e4c.
    void setupModel();
    // REVISIT: the loader's last step once load has loaded it, as an inline only so that 0x02054d08 keeps the object
    // in one register for both statements; written in the loader it reloads it. What the original had is not known.
    void func_02054d08_a() {
        loaded = 1;
        onLoaded();
    }
};

#endif
