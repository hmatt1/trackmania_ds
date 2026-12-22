// The main module's class ShopBlockListScreen (vtable 0x020e4efc): the screen with "ShopMenuTitle" that shows a model of
// the item chosen (the shop's blocks), on overlay 3's ShopListScreen. Its own functions and the copies of its
// inline functions are src/menus/shop_block_list_screen.cpp; overlay 3's block lists (src/overlay3/shop_block_lists.cpp) derive from it.
// Include it inside a code32 block (the inline functions are ARM code), after "unk_ov003_0211fbb0.h",
// "unk_020065f0.h", "visual3d.h" and "unk_0203df5c.h".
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
    s32 environment;  // EVIDENCE: the derived lists' constructors set 0/1/2 (stadium/desert/rally); getEnvironmentShortNameOf and getBlockShopEntry take it. Was unk_E8.
    s32 blockId;  // EVIDENCE: the chosen item's block number (menuItems[i].unk_14 >> 3), the key into blockModelNames; updateBlockModel loads it. Was unk_EC.
    u32 savedDisplayMode;  // EVIDENCE: enter keeps getDisplayMode() before setDisplayMode(1), leave gives it back. Was unk_F0.
    RefPtr<Visual3d> model;  // EVIDENCE: the block's Visual3d (loadBlockModel makes it; updateBlockModel turns it). Was unk_F4.
    RefPtr<Layer> layer;  // EVIDENCE: application->getLayer(0), which the model is added to / removed from. Was unk_F8.
    std::map<int, std::string> blockModelNames;  // EVIDENCE: the block models' names by id, from the "TrackPieceLayout" script (readLayoutFolder); loadBlockModel's "Tracks/%s/%s". Was unk_FC.
    u8 loadPending;  // EVIDENCE: set by onSelectionChanged after starting a fade; updateBlockModel loads blockId when the fade is over and clears it. Was unk_108.
    u8 firstLoad;  // EVIDENCE: set by enter; onSelectionChanged loads at once (no fade) while set, then clears it. Was unk_109.
    VecFx32 modelSize;  // EVIDENCE: getModelSize of the block's model (loadBlockModel). Was unk_10C.
    fx32 modelScale;  // EVIDENCE: the shop entry's first number / 1000; loadBlockModel scales the model by it (x, y, z). Was unk_118.
    fx32 offsetZ;  // EVIDENCE: the shop entry's second number; updateBlockModel turns (offsetX, 0, offsetZ) with the model and adds it to its position. Was unk_11C.
    fx32 offsetX;  // EVIDENCE: the shop entry's fourth number; as offsetZ. Was unk_120.
    fx32 offsetY;  // EVIDENCE: the shop entry's third number; added to the model's Y position. Was unk_124.
    fx32 fov;  // EVIDENCE: enter passes it to the camera's setFov (0x37000). Was unk_128.
    fx32 angle;  // EVIDENCE: the model's Y rotation (MTX_RotY43), updateBlockModel adds 41 each frame. Was unk_12C.
    fx32 unk_130;
    fx32 unk_134;  // NOTE: cleared by enter (src/menus/shop_block_list_screen.cpp), nothing reads it (session 20261217-143041 f13311)

    ShopBlockListScreen(u32 index_);
    // NOTE: inline for the order of its copies (D1, the inline virtual functions, D0 at the start of
    // the object): docs/2026-11-30_mwcc_compiler_behaviour.md, "Copies of a vtable's inline functions".
    virtual ~ShopBlockListScreen() {}
    virtual void enter(int prevState);
    virtual void update(int frames);
    virtual void leave(int nextState);
    virtual void makeMenus(Ptr<Menu> titleMenu_, Ptr<Menu> itemMenu_);
    virtual const char* topScreenBackground() { return 0; }
    virtual const char* bottomScreenBackground() { return 0; }
    virtual void onSelectionChanged(int itemIndex);

    void readLayoutFolder(LuaScript* obj, const char* name);
    void updateBlockModel();
    void loadBlockModel(int id);
    // EVIDENCE: visual->modelName = key (its only store); the shop screens, PlayerCar, track pieces, TriggerMarker and
    //   the track scene (sky, backdrops) give a Visual3d its model through it. Was func_020cff7c.
    // REVISIT: an inline ARM function (its copy 0x020cff7c follows its first user) setting the model's key; whose
    // it was in the original is not known. The key by value keeps the compiler from inlining it, as in the ROM.
    // Overlay 2 calls the copy by its mangled name with the key by reference (src/menus/set_model_name.h).
    static void setModelName(Visual3d* visual, NameId<GraphicsNames> key) { visual->modelName = key; }
};

#endif
