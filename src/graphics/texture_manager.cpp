// 0x02078434..0x02079064 (.text), 0x01ffc744..0x01ffc950 (.itcm), 0x020d3d20..0x020d3d68 (.init), 0x020db628
// (.ctor), 0x020e0774..0x020e07c0 (.data), 0x020fc150..0x020fc18c (.bss): one translation unit, Thumb.
//
// TextureManager, the texture manager (src/graphics/texture_manager.h, where its names carry their evidence), and the textures
// it makes (Texture, from the pool texturePool). The functions come in the reverse of their order here, then the
// copies of the load queue's vector.
#include <nitro.h>

#include "graphics_manager.h"
#include "visual.h"
#include "texture_manager.h"

// NitroSystem's texture data (only what is read here).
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

struct NNSG3dResTex {
    u32 kind;
    u32 size;
    u32 texVramKey;
    u16 texSize;
    u16 texOfsDict;
    u16 texFlag;
    u16 texDummy;
    u32 texOfsTex;
    u32 tex4x4VramKey;
    u16 tex4x4Size;
    u16 tex4x4OfsDict;
    u16 tex4x4Flag;
    u16 tex4x4Dummy;
    u32 tex4x4OfsTex;
    u32 tex4x4OfsTexPlttIdx;
    u32 plttVramKey;
    u16 plttSize;
    u16 plttFlag;
    u16 plttOfsDict;
    u16 plttDummy;
    u32 plttOfsPlttData;
    NNSG3dResDict dict;
};

extern "C" {
void* NNS_G3dGetResDataByName(const NNSG3dResDict* dict, const NNSG3dResName* name);
int NNS_G3dGetResDictIdxByName(const NNSG3dResDict* dict, const NNSG3dResName* name);
u16 NNS_G3dPlttGetRequiredSize(const NNSG3dResTex* tex);

extern u32 (*NNS_GfdDefaultFuncAllocTexVram)(u32 size, BOOL is4x4, u32 opt);
extern int (*NNS_GfdDefaultFuncFreeTexVram)(u32 key);
extern u32 (*NNS_GfdDefaultFuncAllocPlttVram)(u32 size, BOOL is4pltt, u32 opt);
extern int (*NNS_GfdDefaultFuncFreePlttVram)(u32 key);

extern GraphicsManager* graphicsManagerObject;
}

static inline NNSG3dResDict* getPaletteDict(NNSG3dResTex* tex) {
    return (NNSG3dResDict*)((u8*)tex + tex->plttOfsDict);
}

static inline const NNSG3dResName* NNS_G3dGetResNameByIdx(const NNSG3dResDict* dict, u32 idx) {
    NNSG3dResDictEntryHeader* hdr = (NNSG3dResDictEntryHeader*)((u8*)dict + dict->ofsEntry);
    return (NNSG3dResName*)((u8*)hdr + hdr->ofsName + sizeof(NNSG3dResName) * idx);
}

static inline void* NNS_G3dGetResDataByIdx(const NNSG3dResDict* dict, u32 idx) {
    NNSG3dResDictEntryHeader* hdr = (NNSG3dResDictEntryHeader*)((u8*)dict + dict->ofsEntry);
    return (void*)(&hdr->data[0] + hdr->sizeUnit * idx);
}

// Two resource names equal (four words), as a condition.
#define UNK_NAME_EQ(a, b) ((a)[0] == (b)[0] && (a)[1] == (b)[1] && (a)[2] == (b)[2] && (a)[3] == (b)[3])

extern "C" {
// EVIDENCE: see src/graphics/texture_manager.h. Was data_020fc150.
TextureManager* textureManager;
// EVIDENCE: the pool of Texture, named "dsTexture" (0x60 blocks). Was data_020fc160.
ObjectPool texturePool(0x60, "dsTexture");
}

inline void* Texture::operator new(size_t size) { return poolAlloc(&texturePool, size, size); }
inline void Texture::operator delete(void* p, size_t size) { poolFree(&texturePool, p, size, size); }

Texture::~Texture() { getTextureManager()->freeTexture(this); }

TextureManager::TextureManager() : texVramUsed(0), tex4x4VramUsed(0), plttVramUsed(0) {
    loadQueue.reserve(0x50);
    models.reserve(0x30);
    textures.resize(0x60);
    for (u32 i = 0; i < 0x60; i++) {
        textures[i] = 0;
    }
}

Texture* TextureManager::createTexture(Model* model, void* texData, int idx) {
    NNSG3dResTex* tex = (NNSG3dResTex*)texData;
    u32 fmt;
    const NNSG3dResName* name = NNS_G3dGetResNameByIdx(&tex->dict, idx);
    for (u32 k = 0; k < 0x60; k++) {
        if (textures[k] != 0) {
            Texture* texture = (Texture*)textures[k];
            if (UNK_NAME_EQ(texture->name, name->val)) {
                return texture;
            }
        }
    }
    u32* data = (u32*)NNS_G3dGetResDataByIdx(&tex->dict, idx);
    Texture* texture = new Texture;
    texture->texImageParam = data[0];
    texture->extraParam = data[1];
    MI_CpuCopy8(name, texture->name, 0x10);
    u16 w = data[1] & 0x7ff;
    u16 h = (data[1] >> 11) & 0x7ff;
    fmt = (data[0] & 0x1c000000) >> 26;
    s32 size;
    switch (fmt) {
    case 7:
        size = w * h * 2;
        break;
    case 2:
    case 5:
        size = w * h / 4;
        break;
    case 3:
        size = w * h / 2;
        break;
    default:
        size = w * h;
        break;
    }
    MI_CpuCopy8(name, texture->paletteName, 0x10);
    u32 n;
    for (n = 0; n < 0x10; n++) {
        if (texture->paletteNameChars[n] == 0) {
            break;
        }
    }
    if (n < 0x10) {
        texture->paletteNameChars[n++] = '_';
    }
    if (n < 0x10) {
        texture->paletteNameChars[n++] = 'p';
    }
    if (n < 0x10) {
        texture->paletteNameChars[n] = 'l';
    }
    u16* pd = (u16*)NNS_G3dGetResDataByName(getPaletteDict(tex), (const NNSG3dResName*)texture->paletteName);
    if (pd != 0) {
        texture->plttOffset = pd[0];
        texture->plttFlag = pd[1];
        texture->plttSize = getPaletteSize(tex, (const char*)texture->paletteName, fmt);
    }
    texture->texSize = size;
    texture->texVramKey = (*NNS_GfdDefaultFuncAllocTexVram)(size, fmt == 5, 0);
    if (texture->texVramKey == 0) {
        texture->texSize = 0;
        texture->plttSize = 0;
        delete texture;
        return 0;
    }
    if (texture->plttSize != 0) {
        texture->plttVramKey = (*NNS_GfdDefaultFuncAllocPlttVram)(texture->plttSize, 0, 1);
        if (texture->plttVramKey == 0) {
            texture->texSize = 0;
            texture->plttSize = 0;
            delete texture;
            return 0;
        }
        plttVramUsed += texture->plttSize;
    }
    if (fmt == 5) {
        tex4x4VramUsed += size;
    } else {
        texVramUsed += size;
    }
    TextureLoad load;
    load.pending = 1;
    load.texture = texture;
    load.model = model;
    loadQueue.push_back(load);
    for (u32 k = 0; k < 0x60; k++) {
        if (textures[k] == 0) {
            textures[k] = (u32)texture;
            k = 0x60;
        }
    }
    return texture;
}

void TextureManager::freeTexture(Texture* texture) {
    if (((texture->texImageParam & 0x1c000000) >> 26) == 5) {
        tex4x4VramUsed -= texture->texSize;
    } else {
        texVramUsed -= texture->texSize;
    }
    plttVramUsed -= texture->plttSize;
    if (texture->texVramKey != 0) {
        (*NNS_GfdDefaultFuncFreeTexVram)(texture->texVramKey);
    }
    if (texture->plttVramKey != 0) {
        (*NNS_GfdDefaultFuncFreePlttVram)(texture->plttVramKey);
    }
    for (u32 i = 0; i < 0x60; i++) {
        if ((Texture*)textures[i] == texture) {
            textures[i] = 0;
            // REVISIT: the loop is left by setting the index past the end, as the ROM's code does (a `break` gives other code).
            i = 0x60;
        }
    }
    u32 n = loadQueue.size();
    for (u32 i = 0; i < n; i++) {
        TextureLoad& load = loadQueue[i];
        if (load.pending != 0 && texture == load.texture) {
            load.pending = 0;
        }
    }
}

void TextureManager::unregisterModel(Model* model) {
    u32 n = loadQueue.size();
    for (u32 i = 0; i < n; i++) {
        TextureLoad& load = loadQueue[i];
        if (load.pending != 0 && model == load.model) {
            load.pending = 0;
        }
    }
    u32 count = models.size();
    for (u32 i = 0; i < count; i++) {
        if ((Model*)models[i] == model) {
            if (i != count - 1) {
                models[i] = models.begin()[count - 1];
            }
            models.resize(count - 1);
        }
    }
}

Texture* TextureManager::findTexture(Model* model, const NNSG3dResName* name) {
    u32 n;
    u32 i;
    NNSG3dResTex* tex;
    u32 j;
    n = models.size();
    for (i = 0; i < n; i++) {
        tex = (NNSG3dResTex*)((Model*)models[i])->getTextureData();
        if (tex != 0) {
            for (j = 0; j < tex->dict.numEntry; j++) {
                // REVISIT: the name pointer as a local, with the count read in the loop test, only together give the ROM's
                // spilled count; the original's shape is unknown.
                const u32* v = NNS_G3dGetResNameByIdx(&tex->dict, j)->val;
                if (UNK_NAME_EQ(name->val, v)) {
                    return createTexture((Model*)models[i], tex, j);
                }
            }
        }
    }
    for (u32 k = 0; k < 0x60; k++) {
        if (textures[k] != 0) {
            Texture* texture = (Texture*)textures[k];
            if (UNK_NAME_EQ(texture->name, name->val)) {
                return texture;
            }
        }
    }
    return 0;
}

void TextureManager::registerModel(Model* model, std::vector<RefPtr<Texture> >* textures_) {
    // REVISIT: models is a vector<u32> holding model pointers; the pun gives the ROM's push (its real element type
    // is probably a pointer).
    models.push_back(*(u32*)&model);
    if (graphicsManagerObject->isNotCanvasMode()) {
        NNSG3dResTex* tex = (NNSG3dResTex*)model->getTextureData();
        if (tex != 0) {
            textures_->reserve(tex->dict.numEntry);
            for (u32 i = 0; i < tex->dict.numEntry; i++) {
                TextureRef texture(createTexture(model, tex, i));
                textures_->push_back(reinterpret_cast<const RefPtr<Texture>&>(texture));
            }
        }
    }
}

u32 TextureManager::getPaletteSize(void* texData, const char* name, int fmt) {
    NNSG3dResTex* tex = (NNSG3dResTex*)texData;
    u16* entry = (u16*)NNS_G3dGetResDataByName(getPaletteDict(tex), (const NNSG3dResName*)name);
    if (entry == 0) {
        return 0;
    }
    if (fmt == 4) {
        return 0x200;
    }
    if (fmt == 1) {
        return 0x40;
    }
    if (fmt == 3) {
        return 0x20;
    }
    if (fmt == 6) {
        return 0x10;
    }
    if (fmt == 2) {
        return 8;
    }
    u16 size = NNS_G3dPlttGetRequiredSize(tex);
    int idx = NNS_G3dGetResDictIdxByName(getPaletteDict(tex), (const NNSG3dResName*)name);
    NNSG3dResDict* dict = getPaletteDict(tex);
    // REVISIT: incremented after the dictionary is computed only for the ROM's registers (with `+ 1` on the call
    // the dictionary takes the dead tex's register).
    idx++;
    if (idx < dict->numEntry) {
        NNSG3dResDictEntryHeader* hdr = (NNSG3dResDictEntryHeader*)((u8*)dict + dict->ofsEntry);
        u16 offset = entry[0];
        u16 nextOffset = *(u16*)(&hdr->data[0] + hdr->sizeUnit * idx);
        if (nextOffset > offset) {
            return (u16)((nextOffset - offset) * 8);
        }
        return (u16)(size - offset * 8);
    }
    return (u16)(size - entry[0] * 8);
}

u32 TextureManager::allocPaletteVram(u32 size) { return (*NNS_GfdDefaultFuncAllocPlttVram)(size, 0, 1); }

void TextureManager::freePaletteVram(u32 key) { (*NNS_GfdDefaultFuncFreePlttVram)(key); }

void TextureManager::waitForLoads() {
    while (loadQueue.size() != 0) {
        OS_WaitVBlankIntr();
        loadQueuedTextures(this);
    }
}

// ======== ITCM ========
#include <nitro/itcm_begin.h>

extern "C" void loadQueuedTextures(TextureManager* self) {
    if (self->loadQueue.size() != 0) {
        s32 vcount = GX_GetVCount();
        if (vcount <= 240 && vcount >= 180) {
            GX_BeginLoadTex();
            GX_BeginLoadTexPltt();
            // REVISIT: declared before `loaded` only because that order gives texture, loaded and load the ROM's callee-saved
            // registers; the original's declarations are unknown.
            BOOL left = FALSE;
            u32 loaded = 0;
            u32 n = self->loadQueue.size();
            for (u32 i = 0; i < n; i++) {
                Texture* texture;
                TextureLoad* load = &self->loadQueue[i];
                if (load->pending != 0 && (texture = load->texture) != 0) {
                    u32 param = texture->texImageParam;
                    u32 fmt = (texture->texImageParam & 0x1c000000) >> 26;
                    u32 sz = 0;
                    u32 key = texture->texVramKey;
                    if (key != 0) {
                        if (fmt == 5) {
                            sz += texture->texSize;
                            sz += texture->texSize >> 1;
                        } else {
                            sz += texture->texSize;
                        }
                    }
                    if (texture->plttVramKey != 0) {
                        sz += texture->plttSize;
                    }
                    if (loaded == 0 || loaded + sz < 0xabe0) {
                        Model* model = load->model;
                        if (key != 0) {
                            if (fmt == 5) {
                                u32 ofs = (param & 0xffff) << 3;
                                u32 size = texture->texSize;
                                u32 addr = (key & 0xffff) << 3;
                                if (model != 0) {
                                    NNSG3dResTex* tex = (NNSG3dResTex*)model->getTextureData();
                                    void* idx = (u8*)tex + tex->tex4x4OfsTexPlttIdx + (ofs >> 1);
                                    GX_LoadTex((u8*)tex + tex->tex4x4OfsTex + ofs, addr, size);
                                    GX_LoadTex(idx, ((addr & 0x1ffff) >> 1) + 0x20000 + ((addr & 0x40000) >> 2), size >> 1);
                                    loaded += size;
                                    loaded += size >> 1;
                                }
                            } else {
                                u32 ofs = (param & 0xffff) << 3;
                                u32 size = texture->texSize;
                                u32 addr = (key & 0xffff) << 3;
                                void* src;
                                if (model != 0) {
                                    NNSG3dResTex* tex = (NNSG3dResTex*)model->getTextureData();
                                    src = (u8*)tex + tex->texOfsTex + ofs;
                                } else {
                                    src = load->texSrc;
                                }
                                if (src != 0) {
                                    GX_LoadTex(src, addr, size);
                                }
                                loaded += size;
                            }
                        }
                        if (texture->plttVramKey != 0) {
                            u32 ofs = (texture->plttOffset & 0xffff) << 3;
                            u16 size = texture->plttSize;
                            u32 addr = (texture->plttVramKey & 0xffff) << 3;
                            void* src;
                            if (model != 0) {
                                NNSG3dResTex* tex = (NNSG3dResTex*)model->getTextureData();
                                src = (u8*)tex + tex->plttOfsPlttData + ofs;
                            } else {
                                src = load->plttSrc;
                            }
                            if (src != 0) {
                                GX_LoadTexPltt(src, addr, size);
                            }
                            loaded += size;
                        }
                        load->pending = 0;
                    } else {
                        left = TRUE;
                    }
                } else if (load->pending != 0 && load->plttSrc != 0) {
                    GX_LoadTexPltt(load->plttSrc, load->plttAddr << 3, load->plttLoadSize);
                    load->pending = 0;
                }
            }
            GX_EndLoadTex();
            GX_EndLoadTexPltt();
            if (loaded == 0 || !left) {
                self->loadQueue.clear();
            }
        }
    }
}

#include <nitro/itcm_end.h>
