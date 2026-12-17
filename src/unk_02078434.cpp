// 0x02078434..0x02079064 (.text), 0x01ffc744..0x01ffc950 (.itcm), 0x020d3d20..0x020d3d68 (.init), 0x020db628
// (.ctor), 0x020e0774..0x020e07c0 (.data), 0x020fc150..0x020fc18c (.bss): one translation unit, Thumb.
//
// TextureManager, the texture manager (src/unk_020fc150.h, where its names carry their evidence), and the textures
// it makes (Texture, from the pool texturePool). The functions come in the reverse of their order here, then the
// copies of the load queue's vector.
#include <nitro.h>

#include "unk_02046e5c.h"
#include "unk_020578d4.h"
#include "unk_020fc150.h"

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

static inline NNSG3dResDict* Unk_plttDict(NNSG3dResTex* tex) {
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
// EVIDENCE: see src/unk_020fc150.h. Was data_020fc150.
TextureManager* textureManager;
// EVIDENCE: the pool of Texture, named "dsTexture" (0x60 blocks). Was data_020fc160.
Unk_020fbef4 texturePool(0x60, "dsTexture");
}

inline void* Texture::operator new(size_t size) { return func_0207a784(&texturePool, size, size); }
inline void Texture::operator delete(void* p, size_t size) { func_0207a6e4(&texturePool, p, size, size); }

Texture::~Texture() { getTextureManager()->freeTexture(this); }

TextureManager::TextureManager() : unk_00(0), unk_04(0), unk_08(0) {
    unk_0C.reserve(0x50);
    unk_24.reserve(0x30);
    unk_18.resize(0x60);
    for (u32 i = 0; i < 0x60; i++) {
        unk_18[i] = 0;
    }
}

Texture* TextureManager::createTexture(Model* o, void* p, int i) {
    NNSG3dResTex* tex = (NNSG3dResTex*)p;
    u32 fmt;
    const NNSG3dResName* name = NNS_G3dGetResNameByIdx(&tex->dict, i);
    for (u32 k = 0; k < 0x60; k++) {
        if (unk_18[k] != 0) {
            Texture* t = (Texture*)unk_18[k];
            if (UNK_NAME_EQ(t->unk_08, name->val)) {
                return t;
            }
        }
    }
    u32* data = (u32*)NNS_G3dGetResDataByIdx(&tex->dict, i);
    Texture* t = new Texture;
    t->unk_28 = data[0];
    t->unk_2C = data[1];
    MI_CpuCopy8(name, t->unk_08, 0x10);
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
    MI_CpuCopy8(name, t->unk_18, 0x10);
    u32 n;
    for (n = 0; n < 0x10; n++) {
        if (t->unk_18c[n] == 0) {
            break;
        }
    }
    if (n < 0x10) {
        t->unk_18c[n++] = '_';
    }
    if (n < 0x10) {
        t->unk_18c[n++] = 'p';
    }
    if (n < 0x10) {
        t->unk_18c[n] = 'l';
    }
    u16* pd = (u16*)NNS_G3dGetResDataByName(Unk_plttDict(tex), (const NNSG3dResName*)t->unk_18);
    if (pd != 0) {
        t->unk_3E = pd[0];
        t->unk_40 = pd[1];
        t->unk_3C = getPaletteSize(tex, (const char*)t->unk_18, fmt);
    }
    t->unk_38 = size;
    t->unk_30 = (*NNS_GfdDefaultFuncAllocTexVram)(size, fmt == 5, 0);
    if (t->unk_30 == 0) {
        t->unk_38 = 0;
        t->unk_3C = 0;
        delete t;
        return 0;
    }
    if (t->unk_3C != 0) {
        t->unk_34 = (*NNS_GfdDefaultFuncAllocPlttVram)(t->unk_3C, 0, 1);
        if (t->unk_34 == 0) {
            t->unk_38 = 0;
            t->unk_3C = 0;
            delete t;
            return 0;
        }
        unk_08 += t->unk_3C;
    }
    if (fmt == 5) {
        unk_04 += size;
    } else {
        unk_00 += size;
    }
    TextureLoad e;
    e.unk_14 = 1;
    e.unk_00 = t;
    e.unk_04 = o;
    unk_0C.push_back(e);
    for (u32 k = 0; k < 0x60; k++) {
        if (unk_18[k] == 0) {
            unk_18[k] = (u32)t;
            k = 0x60;
        }
    }
    return t;
}

void TextureManager::freeTexture(Texture* t) {
    if (((t->unk_28 & 0x1c000000) >> 26) == 5) {
        unk_04 -= t->unk_38;
    } else {
        unk_00 -= t->unk_38;
    }
    unk_08 -= t->unk_3C;
    if (t->unk_30 != 0) {
        (*NNS_GfdDefaultFuncFreeTexVram)(t->unk_30);
    }
    if (t->unk_34 != 0) {
        (*NNS_GfdDefaultFuncFreePlttVram)(t->unk_34);
    }
    for (u32 i = 0; i < 0x60; i++) {
        if ((Texture*)unk_18[i] == t) {
            unk_18[i] = 0;
            // REVISIT: the loop is left by setting the index past the end, as the ROM's code does (a `break` gives other code).
            i = 0x60;
        }
    }
    u32 n = unk_0C.size();
    for (u32 i = 0; i < n; i++) {
        TextureLoad& e = unk_0C[i];
        if (e.unk_14 != 0 && t == e.unk_00) {
            e.unk_14 = 0;
        }
    }
}

void TextureManager::unregisterModel(Model* o) {
    u32 n = unk_0C.size();
    for (u32 i = 0; i < n; i++) {
        TextureLoad& e = unk_0C[i];
        if (e.unk_14 != 0 && o == e.unk_04) {
            e.unk_14 = 0;
        }
    }
    u32 m = unk_24.size();
    for (u32 i = 0; i < m; i++) {
        if ((Model*)unk_24[i] == o) {
            if (i != m - 1) {
                unk_24[i] = unk_24.begin()[m - 1];
            }
            unk_24.resize(m - 1);
        }
    }
}

Texture* TextureManager::findTexture(Model* o, const NNSG3dResName* name) {
    u32 n;
    u32 i;
    NNSG3dResTex* tex;
    u32 j;
    n = unk_24.size();
    for (i = 0; i < n; i++) {
        tex = (NNSG3dResTex*)((Model*)unk_24[i])->getTextureData();
        if (tex != 0) {
            for (j = 0; j < tex->dict.numEntry; j++) {
                // REVISIT: the name pointer as a local, with the count read in the loop test, only together give the ROM's
                // spilled count; the original's shape is unknown.
                const u32* v = NNS_G3dGetResNameByIdx(&tex->dict, j)->val;
                if (UNK_NAME_EQ(name->val, v)) {
                    return createTexture((Model*)unk_24[i], tex, j);
                }
            }
        }
    }
    for (u32 k = 0; k < 0x60; k++) {
        if (unk_18[k] != 0) {
            Texture* t = (Texture*)unk_18[k];
            if (UNK_NAME_EQ(t->unk_08, name->val)) {
                return t;
            }
        }
    }
    return 0;
}

void TextureManager::registerModel(Model* o, std::vector<RefPtr<Texture> >* v) {
    // REVISIT: unk_24 is a vector<u32> holding model pointers; the pun gives the ROM's push (its real element type
    // is probably a pointer).
    unk_24.push_back(*(u32*)&o);
    if (graphicsManagerObject->func_020485b0()) {
        NNSG3dResTex* tex = (NNSG3dResTex*)o->getTextureData();
        if (tex != 0) {
            v->reserve(tex->dict.numEntry);
            for (u32 i = 0; i < tex->dict.numEntry; i++) {
                Unk_02053f14_Ref r(createTexture(o, tex, i));
                v->push_back(reinterpret_cast<const RefPtr<Texture>&>(r));
            }
        }
    }
}

u32 TextureManager::getPaletteSize(void* p, const char* name, int fmt) {
    NNSG3dResTex* tex = (NNSG3dResTex*)p;
    u16* d = (u16*)NNS_G3dGetResDataByName(Unk_plttDict(tex), (const NNSG3dResName*)name);
    if (d == 0) {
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
    int idx = NNS_G3dGetResDictIdxByName(Unk_plttDict(tex), (const NNSG3dResName*)name);
    NNSG3dResDict* dict = Unk_plttDict(tex);
    // REVISIT: incremented after the dictionary is computed only for the ROM's registers (with `+ 1` on the call
    // the dictionary takes the dead tex's register).
    idx++;
    if (idx < dict->numEntry) {
        NNSG3dResDictEntryHeader* hdr = (NNSG3dResDictEntryHeader*)((u8*)dict + dict->ofsEntry);
        u16 a = d[0];
        u16 b = *(u16*)(&hdr->data[0] + hdr->sizeUnit * idx);
        if (b > a) {
            return (u16)((b - a) * 8);
        }
        return (u16)(size - a * 8);
    }
    return (u16)(size - d[0] * 8);
}

u32 TextureManager::allocPaletteVram(u32 size) { return (*NNS_GfdDefaultFuncAllocPlttVram)(size, 0, 1); }

void TextureManager::freePaletteVram(u32 key) { (*NNS_GfdDefaultFuncFreePlttVram)(key); }

void TextureManager::waitForLoads() {
    while (unk_0C.size() != 0) {
        OS_WaitVBlankIntr();
        loadQueuedTextures(this);
    }
}

// ======== ITCM ========
#include <nitro/itcm_begin.h>

extern "C" void loadQueuedTextures(TextureManager* p) {
    if (p->unk_0C.size() != 0) {
        s32 v = GX_GetVCount();
        if (v <= 240 && v >= 180) {
            GX_BeginLoadTex();
            GX_BeginLoadTexPltt();
            // REVISIT: declared before `loaded` only because that order gives t, loaded and e the ROM's callee-saved
            // registers; the original's declarations are unknown.
            BOOL left = FALSE;
            u32 loaded = 0;
            u32 n = p->unk_0C.size();
            for (u32 i = 0; i < n; i++) {
                Texture* t;
                TextureLoad* e = &p->unk_0C[i];
                if (e->unk_14 != 0 && (t = e->unk_00) != 0) {
                    u32 param = t->unk_28;
                    u32 fmt = (t->unk_28 & 0x1c000000) >> 26;
                    u32 sz = 0;
                    u32 key = t->unk_30;
                    if (key != 0) {
                        if (fmt == 5) {
                            sz += t->unk_38;
                            sz += t->unk_38 >> 1;
                        } else {
                            sz += t->unk_38;
                        }
                    }
                    if (t->unk_34 != 0) {
                        sz += t->unk_3C;
                    }
                    if (loaded == 0 || loaded + sz < 0xabe0) {
                        Model* o = e->unk_04;
                        if (key != 0) {
                            if (fmt == 5) {
                                u32 ofs = (param & 0xffff) << 3;
                                u32 size = t->unk_38;
                                u32 addr = (key & 0xffff) << 3;
                                if (o != 0) {
                                    NNSG3dResTex* tex = (NNSG3dResTex*)o->getTextureData();
                                    void* idx = (u8*)tex + tex->tex4x4OfsTexPlttIdx + (ofs >> 1);
                                    GX_LoadTex((u8*)tex + tex->tex4x4OfsTex + ofs, addr, size);
                                    GX_LoadTex(idx, ((addr & 0x1ffff) >> 1) + 0x20000 + ((addr & 0x40000) >> 2), size >> 1);
                                    loaded += size;
                                    loaded += size >> 1;
                                }
                            } else {
                                u32 ofs = (param & 0xffff) << 3;
                                u32 size = t->unk_38;
                                u32 addr = (key & 0xffff) << 3;
                                void* src;
                                if (o != 0) {
                                    NNSG3dResTex* tex = (NNSG3dResTex*)o->getTextureData();
                                    src = (u8*)tex + tex->texOfsTex + ofs;
                                } else {
                                    src = e->unk_0C;
                                }
                                if (src != 0) {
                                    GX_LoadTex(src, addr, size);
                                }
                                loaded += size;
                            }
                        }
                        if (t->unk_34 != 0) {
                            u32 ofs = (t->unk_3E & 0xffff) << 3;
                            u16 size = t->unk_3C;
                            u32 addr = (t->unk_34 & 0xffff) << 3;
                            void* src;
                            if (o != 0) {
                                NNSG3dResTex* tex = (NNSG3dResTex*)o->getTextureData();
                                src = (u8*)tex + tex->plttOfsPlttData + ofs;
                            } else {
                                src = e->unk_08;
                            }
                            if (src != 0) {
                                GX_LoadTexPltt(src, addr, size);
                            }
                            loaded += size;
                        }
                        e->unk_14 = 0;
                    } else {
                        left = TRUE;
                    }
                } else if (e->unk_14 != 0 && e->unk_08 != 0) {
                    GX_LoadTexPltt(e->unk_08, e->unk_10 << 3, e->unk_12);
                    e->unk_14 = 0;
                }
            }
            GX_EndLoadTex();
            GX_EndLoadTexPltt();
            if (loaded == 0 || !left) {
                p->unk_0C.clear();
            }
        }
    }
}

#include <nitro/itcm_end.h>
