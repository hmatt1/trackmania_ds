// The main module's class ShopBlockListScreen (vtable 0x020e4efc): the screen with "ShopMenuTitle" that shows a model of
// the item chosen (the shop's blocks), on overlay 3's ShopListScreen. Its own functions and the copies of its
// inline functions are src/unk_020cf7e8.cpp; overlay 3's block lists (src/unk_ov003_02118458.cpp) derive from it.
// Include it inside a code32 block (the inline functions are ARM code), after "unk_ov003_0211fbb0.h",
// "unk_020065f0.h", "unk_020559dc.h" and "unk_0203df5c.h".
// Names are placeholders except where the code shows what a thing is.
#ifndef UNK_020D0734_H
#define UNK_020D0734_H

#include <nitro/types.h>
#include <nitro/fx/fx.h>
#include <string>
#include <map>

struct LuaScript;

// EVIDENCE: ShopBlockListScreen: the main module's base of the shop's block lists (overlay 3's
//   ShopBlocksStadiumScreen.. 0x7e..0x80, kind 1 of ShopListScreen::addShopItem), showing the chosen block's model: the
//   twin of overlay 3's ShopSkinListScreen with a block in place of a car's skin. Was Unk_020d0734.
struct ShopBlockListScreen : ShopListScreen {
    s32 unk_E8;
    s32 unk_EC;
    u32 unk_F0;
    Unk_0203fb84_T<elVisual3d> unk_F4;
    Unk_0203fb84_T<Unk_02057d90> unk_F8;
    std::map<int, std::string> unk_FC;
    u8 unk_108;
    u8 unk_109;
    VecFx32 unk_10C;
    fx32 unk_118;
    fx32 unk_11C;
    fx32 unk_120;
    fx32 unk_124;
    fx32 unk_128;
    fx32 unk_12C;
    fx32 unk_130;
    fx32 unk_134;

    ShopBlockListScreen(u32 index);
    // REVISIT: inline for the order of its copies (D1, the inline virtual functions, D0 at the start of the object).
    virtual ~ShopBlockListScreen() {}
    virtual void enter(int arg);
    virtual void update(int arg);
    virtual void leave(int arg);
    virtual void makeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b);
    virtual const char* topScreenBackground() { return 0; }
    virtual const char* bottomScreenBackground() { return 0; }
    virtual void onSelectionChanged(int i);

    void func_020cf998(LuaScript* obj, const char* name);
    void func_020cfb40();
    void func_020cfce8(int id);
    // REVISIT: an inline ARM function (its copy 0x020cff7c follows its first user) setting the model's key; whose
    // it was in the original is not known. The key by value keeps the compiler from inlining it, as in the ROM.
    static void func_020cff7c(elVisual3d* v, Unk_020069b8_T<Unk_020f35f0> key) { v->unk_1C = key; }
};

#endif
