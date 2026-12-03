// The tables' objects of Unk_020f56d4 (tag Unk_020f35f0): Unk_02054d08, made by its loader (0x02054d08) from a
// name, and its bases. src/unk_02054d08.cpp has the functions. Included by src/unk_02046e5c.h, after
// Unk_0204ce98_T.
#ifndef UNK_02054D08_H
#define UNK_02054D08_H

#include <vector>

struct NNSG3dResMdlSet;
struct NNSG3dResMdl;
struct NNSG3dResFileHeader;

// A second base with two pure slots (vtable 0x020ddbbc: both 0). Unk_020fc1b0 holds such objects (func_0207bdbc
// removes one).
struct Unk_020ddbbc {
    virtual void vf0() = 0;
    virtual BOOL vf1() = 0;
    ~Unk_020ddbbc() {}
};

// What Unk_020fc150's func_02078664 and func_020788a4 give (a counted object: unk_04 is its count): unk_08 and
// unk_18 are compared with the names of a model's texture and palette dictionaries, and give the materials'
// texture parameters (unk_28, unk_2C: width and height, unk_30) and palette base (unk_34, unk_40 bit 0).
// Made by src/unk_02078434.cpp from the pool data_020fc160 (0x44-byte blocks): unk_08 the texture's name, unk_18
// its palette's ("<name>_pl"), unk_28/unk_2C the texture's two dictionary words, unk_30/unk_34 its texture and
// palette VRAM keys, unk_38 the texture's size, unk_3C the palette's size, unk_3E/unk_40 the palette dictionary's
// two halfwords. Its destructor gives its VRAM back (Unk_020fc150::func_0207880c). The name: the pool is named
// "dsTexture", its blocks are sizeof(dsTexture), and only this class's D0 frees to it (as elVisual3d's pool).
struct dsTexture : Unk_020065f0 {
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

    dsTexture() : unk_28(0), unk_2C(0), unk_30(0), unk_34(0), unk_38(0), unk_3C(0), unk_3E(0), unk_40(0) {}
    virtual ~dsTexture();
    static void* operator new(size_t size);
    static void operator delete(void* p, size_t size);
};

// REVISIT: a counted pointer like Unk_0203fb84_T whose release reads ptr again after the count's decrement, as the
// temporaries in Unk_02054d08::func_02053f14's first loop and Unk_020fc150::func_02078528 do (Unk_0203fb84_T keeps
// it, as the vectors' copies need). Which type the original pushed (or what made it read ptr again) is not known.
struct Unk_02053f14_Ref {
    dsTexture* ptr;
    Unk_02053f14_Ref(dsTexture* p) : ptr(p) {
        if (ptr != 0) {
            ptr->refCount++;
        }
    }
    ~Unk_02053f14_Ref() {
        if (ptr != 0) {
            ptr->refCount--;
            if (ptr->refCount == 0) {
                delete static_cast<Unk_020065f0*>(ptr);
            }
        }
    }
};

// The base of Unk_02054d08 (vtable 0x020ddadc for this tag). A class template: the object at 0x02055e14 has the
// same base for Unk_020f3604, and as a template its vtables come after Unk_02054d08's in .data, as in the ROM.
template <class Tag>
struct Unk_020ddadc_T : Unk_0204ce98_T<Tag>, Unk_020ddbbc {
    u8 unk_10;
    Unk_020ddadc_T() : unk_10(1) {}
    virtual BOOL vf7(const char* name) = 0;
    virtual void vf0();
    virtual BOOL vf1();
    // REVISIT: declared after vf1 only for the ROM's order of their code (vf1, then vf6); vf6 overrides the base's
    // slot, so its place here changes nothing else.
    virtual BOOL vf6();
};

// A model (.nsbmd, with .nsbta and .nsbma when there are such files): unk_30 its model set, unk_34 its textures
// (the file's second block, unk_38 bytes), unk_14 the textures bound to it.
struct Unk_02054d08 : Unk_020ddadc_T<Unk_020f35f0> {
    std::vector<Unk_0203fb84_T<dsTexture> > unk_14;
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

    Unk_02054d08(u8 flag);
    virtual ~Unk_02054d08();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual BOOL vf7(const char* name);
    virtual void vf0();
    virtual BOOL vf1();
    virtual void vf10();

    BOOL func_02053ea0(u8 a, u32 b, u16* c, u16 n);
    u32 func_02053ea4();
    void* func_02053efc();
    u8 func_02053f00(const NNSG3dResFileHeader* file);
    BOOL func_02053f14();
    void func_020543ac();
    BOOL func_02054908(std::string path, const char* ext);
    BOOL func_02054aec(std::string path, const char* ext, void** out);
    void func_02053e4c();
    // REVISIT: the loader's last step once vf7 has loaded it, as an inline only so that 0x02054d08 keeps the object
    // in one register for both statements; written in the loader it reloads it. What the original had is not known.
    void func_02054d08_a() {
        unk_08 = 1;
        vf4();
    }
};

#endif
