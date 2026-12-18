// The texts' classes: the text objects from 0x0208a960 (A and B are drafts in docs/drafts; the text node and the
// tree are linked) and the font set (src/unk_02090c14.cpp).
#ifndef UNK_0208A960_H
#define UNK_0208A960_H
#include <nitro.h>
#include <string.h>
#include <algorithm>
#include <vector>
#include <new>

#include "ref_counted.h"
#include "application.h"
#include "name_table.h"
#include "visual2d_sprite.h"
#include "visual_context.h"
#include "sound_system.h"
#include "input.h"
#include "menus/text_table.h"
#include "menus/string_helpers.h"

extern "C" {
u32 stringLength(const char* str);
}

typedef NameId<SpriteNames> Unk_H;

// A font (vtable 0x020e10d8): two resources, the width of each character (plus one) and the cell of each character
// (0xff: none).
// EVIDENCE: five are read from "config/ui" ("font20".."font48") by loadFonts; holds each character's width and cell,
//   a line height, "spaceWidth" and "upperCaseOnly"; getTextWidth/layoutText measure and lay out text with it. Was
//   Unk_0208afe0.
struct Font : RefCounted {
    Unk_H cellsName;  // EVIDENCE: the font's "resource": the cells each character's sprite shows. Was unk_08.
    Unk_H paletteName;  // EVIDENCE: the palette given to each character's sprite ("fonts/cell/font"). Was unk_0C.
    fx32 lineHeight;  // EVIDENCE: the font's "height". Was unk_10.
    u8 widths[0x100];  // EVIDENCE: each character's width plus one (the "glyphs" table; [' '] the "spaceWidth"). Was unk_14.
    u8 cells[0x100];  // EVIDENCE: each character's cell (0xff: none). Was unk_114.

    // upper: a bool (the constructor reads a byte, 0x0208b03a); src/unk_02090c14.cpp passes getBool's bool on as it
    // is.
    Font(const Unk_H& cellsName_, const Unk_H& paletteName_, u32 lineHeight_, fx32 space, bool upper, const u8* widths_, const u8* cells_);
    virtual ~Font() {}
    void copy(int to, int from) {
        cells[to] = cells[from];
        widths[to] = widths[from];
    }
};

// A 2D vector (fx32): src/unk_vec2.h.
#include "unk_vec2.h"

// A size (copied as a whole).
struct Unk_Size {
    fx32 x;
    fx32 y;
    Unk_Size() {}
    Unk_Size(fx32 x_, fx32 y_) : x(x_), y(y_) {}
};

// One character of a text (24 bytes).
// EVIDENCE: one sprite of a MenuNode (its sprites vector): a character of a laid-out text or a button's picture, with
//   the cells of the node's states. Was Unk_0208b3b8.
struct NodeSprite {
    Unk_Vec2 offset;  // EVIDENCE: its position in the node (layoutText's character position). Was unk_00.
    Unk_H cellsName;  // EVIDENCE: the cells resource the sprite is made with. Was unk_08.
    RefPtr<Visual2dSprite> sprite;  // EVIDENCE: the Visual2dSprite made for it (createNodeSpriteVisual). Was unk_0C.
    s8 depth;  // EVIDENCE: taken from the node's depth for the sprite's (addToLayer). Was unk_10.
    u8 idleCell;  // EVIDENCE: the cell of state 0 (showIdleCells). Was unk_11.
    u8 selectedCell;  // EVIDENCE: the cell of state 1, the node the pad is on (showSelectedCells). Was unk_12.
    u8 pressedCell;  // EVIDENCE: the cell of state 3, activated or held (showPressedCells). Was unk_13.
    u8 disabledCell;  // EVIDENCE: the cell shown greyed out (showDisabledCells, with inputEnabled 0). Was unk_14.
    u8 animated;  // EVIDENCE: the cells are animation sequences (sets the sprite's animated). Was unk_15.
};

// REVISIT: names the glyph vector before the node's members do: its out-of-class members are then instantiated, and
// emitted, before the children vector's, as in the ROM (0x0208e2ec..0x0208e3c8 before 0x0208e404..). What in the
// original header did that is not known.
enum { Unk_0208b3b8_vecSize = sizeof(std::vector<NodeSprite>) };

// REVISIT: a counted pointer to the nodes whose count changes go through two compact inline functions: the walks
// inlined into themselves (0x0208bdb0) call them out of line one level down (0x0208c000, 0x0208bfe0) and the pointer's
// own constructor and destructor (0x0208bfc8, 0x0208bfa4) a level further. Its real name and home are not known.
template <class T>
inline void Unk_addRef(T* object) {
    object->refCount++;
}
template <class T>
inline void Unk_release(T* object) {
    object->refCount--;
    if (object->refCount == 0) {
        // Through the base: deleting the derived class would make each unit emit its inline destructors (the
        // choice node's object, linked before the text node's, would keep its copies).
        delete static_cast<RefCounted*>(object);
    }
}
template <class T>
struct Unk_Ptr {
    T* ptr;
    Unk_Ptr() : ptr(0) {}
    Unk_Ptr(T* ptr_) : ptr(ptr_) {
        if (ptr != 0) {
            Unk_addRef(ptr);
        }
    }
    Unk_Ptr(const Unk_Ptr& other) : ptr(other.ptr) {
        if (ptr != 0) {
            Unk_addRef(ptr);
        }
    }
    ~Unk_Ptr() {
        if (ptr != 0) {
            Unk_release(ptr);
        }
    }
    Unk_Ptr& operator=(const Unk_Ptr& o) {
        if (ptr != o.ptr) {
            if (ptr != 0) {
                Unk_release(ptr);
            }
            ptr = o.ptr;
            if (ptr != 0) {
                Unk_addRef(ptr);
            }
        }
        return *this;
    }
    Unk_Ptr& operator=(T* p) {
        if (ptr != p) {
            if (ptr != 0) {
                Unk_release(ptr);
            }
            ptr = p;
            if (ptr != 0) {
                Unk_addRef(ptr);
            }
        }
        return *this;
    }
    T* operator->() const { return ptr; }
    // A named local read only through `.ptr` is released with the pointer re-read from its slot; one read at least once
    // through an inline member (operator->, get) keeps it in a register (docs/2026-11-30_mwcc_compiler_behaviour.md).
    T* get() const { return ptr; }
    bool operator==(const Unk_Ptr& o) const { return ptr == o.ptr; }
};

// REVISIT: what Menu::getSelectedNode returns (the node the pad is on): a counted pointer whose destructor
// decrements the count through the pointer's slot read again as a base pointer, and tests it (and deletes the object)
// through the value passed in. Both callers (the base screen's vf25 0x020b9ca4, the editor's settings' update
// 0x020c41f6) read the node's id and release it at once, and there the ROM tests and counts through the first read
// of the pointer and decrements through a second. Unk_Ptr's own release reads the pointer once there; no way of
// writing it with the pointer's own type gives the ROM's two reads, the cast does. As Unk_Ptr's destructor the same
// release loses the ROM's code where a temporary is released after a call (0x020b8c88), so it is a type of its own.
// What the original had (a base class holding a RefCounted*, a helper taking the slot) is not known.
template <class T>
inline void Unk_release(T* object, RefCounted** slot) {
    (*slot)->refCount--;
    if (object->refCount == 0) {
        delete static_cast<RefCounted*>(object);
    }
}
template <class T>
struct Unk_020ba574_Ptr {
    T* ptr;
    Unk_020ba574_Ptr(const Unk_Ptr<T>& other) : ptr(other.ptr) {
        if (ptr != 0) {
            Unk_addRef(ptr);
        }
    }
    ~Unk_020ba574_Ptr() {
        if (ptr != 0) {
            Unk_release(ptr, (RefCounted**)&ptr);
        }
    }
    T* operator->() const { return ptr; }
};

// REVISIT: 0x0208f868 makes a counted pointer from a pointer to a derived class (the choice node's constructor
// adds its text nodes so); not a constructor, as it does not return the object. Its real form is not known.
// The linked copy is toNodePtr in src/unk_0208e9e0.cpp (C linkage, the name the other units call); the units that
// declare toNodePtr point here, as do the ARM twins choiceNodePtr (src/unk_020c2230.cpp) and 0x020cb6e4
// (src/unk_020caeec.cpp).
template <class T, class U>
Unk_Ptr<T> Unk_ptrFrom(U* p) {
    return Unk_Ptr<T>(p);
}

// One entry of the table the font set keeps (16 bytes): a sprite resource, its size in pixels, four cells and a
// depth (src/unk_02090c14.cpp copies them into a character).
// EVIDENCE: an entry of the UI sprite table UiSpriteTable fills (162 of them: "FE/Cell/Wireless", "FE/Cell/AB", ...)
//   and loadFonts keeps; makeEntryNode makes a node from one. Was Unk_02091090_Entry.
struct UiSpriteEntry {
    Unk_H cellsName;  // EVIDENCE: the cells resource ("FE/Cell/LR", ...). Was unk_00.
    u16 width;  // EVIDENCE: in pixels: makeEntryNode's node size. Was unk_04.
    u16 height;  // EVIDENCE: as width. Was unk_06.
    u8 idleCell;  // EVIDENCE: NodeSprite::idleCell. Was unk_08.
    u8 selectedCell;  // EVIDENCE: NodeSprite::selectedCell. Was unk_09.
    u8 pressedCell;  // EVIDENCE: NodeSprite::pressedCell. Was unk_0A.
    u8 disabledCell;  // EVIDENCE: NodeSprite::disabledCell. Was unk_0B.
    u8 animated;  // EVIDENCE: NodeSprite::animated. Was unk_0C.
    s8 depth;  // EVIDENCE: NodeSprite::depth. Was unk_0D.
    u8 unk_0E[2];
};

// The UI factory behind uiFactory (src/unk_02090c14.cpp; NitroMain creates it): a palette, five fonts read from a
// script, the UI sprite table, and three sound names (src/unk_0203d16c.cpp sets them).
// EVIDENCE: what the menus make their texts and buttons with: loadFonts reads its fonts from "config/ui", it keeps
//   the UI sprite table and the MENU_SELECT/MENU_BACK/MENU_MOVE sounds, and makeText/makeButton/makeEntryNode build
//   MenuNodes from them. Was Unk_020ffc08.
struct UiFactory {
    Unk_H paletteName;  // EVIDENCE: "fonts/cell/font", the palette of every node sprite (createNodeSpriteVisual). Was unk_00.
    Unk_Ptr<Font> fonts[5];  // EVIDENCE: the five fonts of "config/ui" (getFont). Was unk_04.
    UiSpriteEntry* spriteEntries;  // EVIDENCE: the UI sprite table (getSpriteEntry). Was unk_18.
    u32 spriteEntryCount;  // EVIDENCE: 162. Was unk_1C.
    u8 soundsOn;  // EVIDENCE: the nodes play their sounds only while set (src/unk_0203d16c.cpp sets it with the sound switch). Was unk_20.
    NameId<SoundNames> selectSound;  // EVIDENCE: the "MENU_SELECT" name (src/unk_0203d16c.cpp copies SoundEffectNames::menuSelect). Was unk_24.
    NameId<SoundNames> backSound;  // EVIDENCE: "MENU_BACK" (SoundEffectNames::menuBack); the B button's. Was unk_28.
    NameId<SoundNames> moveSound;  // EVIDENCE: "MENU_MOVE" (SoundEffectNames::menuMove). Was unk_2C.

    UiFactory();
};
extern UiFactory* uiFactory;

// The children vector's element: a counted pointer (0x0208dda4 counts the child it adds); the walks inlined into
// themselves call its operator-> one level down (0x0208bf94, after the iterator's operator* 0x0208bf98).
struct MenuNode;
typedef Unk_Ptr<MenuNode> Unk_0208e034_Link;

// The four directions of the pad: down, right, left, up (y grows down the screen).

// A node of the texts' tree (vtable 0x020e1174).
// EVIDENCE: a node of the menus' tree (Menu): a box with sprites, an id returned when its keys are pressed or it is
//   touched (update), pad navigation between siblings (navigate), states idle/selected/pressed with their cells, and
//   moves. Base of TextNode, ChoiceNode and the keyboard. Was Unk_0208e034.
struct MenuNode : RefCounted {
    u32 id;  // EVIDENCE: what update returns when the node is activated (1000.. for the buttons; findById). Was unk_08.
    s32 state;  // EVIDENCE: 0 idle, 1 selected (the pad is on it), 3 pressed (setState). Was unk_0C.
    u32 pressState;  // EVIDENCE: update's: 0 waiting, 1 a key held, 2 touched. Was unk_10.
    u32 navMode;  // EVIDENCE: navigate's mode: 0 by direction (0x0208ce90), 1 along navAxes (0x0208c898). Was unk_14.
    u32 navAxes;  // EVIDENCE: bit 0: left/right move, bit 1: up/down (0x0208c898). Was unk_18.
    MenuNode* parent;  // EVIDENCE: addChild sets it. Was unk_1C.
    Unk_Vec2 pos;  // EVIDENCE: the position relative to the parent. Was unk_20.
    fx32 absX;  // EVIDENCE: parent's absX + pos.x (updatePositions); the touch box's left. Was unk_28.
    fx32 absY;  // EVIDENCE: as absX. Was unk_2C.
    Unk_Size size;  // EVIDENCE: the touch box (update). Was unk_30.
    u32 keys;  // EVIDENCE: the key bits that activate it (update tests isPressed on each). Was unk_38.
    u32 pressedKey;  // EVIDENCE: the key that activated it (update waits for its release). Was unk_3C.
    u32 visitMask;  // EVIDENCE: visit calls the visitor for nodes with a bit of the mask; the choice arrows set 0x10000000/0x20000000 (Menu::slideOut). Was unk_40.
    RefPtr<Layer> layer;  // EVIDENCE: the layer addToLayer put the sprites on. Was unk_44.
    u32 screen;  // EVIDENCE: addToLayer's screen argument, given to the sprites. Was unk_48.
    s8 depth;  // EVIDENCE: summed over the parents into the sprites' depth (addToLayer). Was unk_4C.
    u8 paletteOffset;  // EVIDENCE: given to the sprites (setPaletteOffset). Was unk_4D.
    u8 spansScreens;  // EVIDENCE: set: sprites below y 192 go to the sub screen (updatePositions). Was unk_4E.
    u8 visible;  // EVIDENCE: setVisible; the sprites are drawn while set. Was unk_4F.
    u8 unk_50;
    u8 unk_51;
    // EVIDENCE: navigation wraps: with no sibling on that side, 0x0208c898 goes to the farthest one on the other
    //   (UNK_NAV's WRAP); the menu screens set it on their rows when all items are shown. Was unk_52.
    u8 wraps;
    u8 inputEnabled;  // EVIDENCE: update tests keys and touch only while set (setInputEnabled). Was unk_53.
    u8 touchable;  // EVIDENCE: update tests the touch panel only while set. Was unk_54.
    u8 repeatWhileHeld;  // EVIDENCE: update returns id again each frame the key stays held. Was unk_55.
    u8 unk_56;
    fx32 stepX;  // EVIDENCE: moveTo's step a frame. Was unk_58.
    fx32 stepY;  // EVIDENCE: as stepX. Was unk_5C.
    fx32 targetX;  // EVIDENCE: moveTo's target. Was unk_60.
    fx32 targetY;  // EVIDENCE: as targetX. Was unk_64.
    s32 moveDelay;  // EVIDENCE: frames moveTo waits before moving. Was unk_68.
    s32 delayLeft;  // EVIDENCE: frames left of it. Was unk_6C.
    Unk_02060e30_Name selectSound;  // EVIDENCE: played by activate (UiFactory::selectSound, "MENU_SELECT"). Was unk_70.
    Unk_02060e30_Name moveSound;  // EVIDENCE: played when navigate lands on the node (UiFactory::moveSound, "MENU_MOVE"). Was unk_74.
    s32 selectSoundCount;  // EVIDENCE: how many times activate plays selectSound. Was unk_78.
    std::vector<Unk_0208e034_Link> children;  // EVIDENCE: addChild/removeChild. Was unk_7C.
    std::vector<NodeSprite> sprites;  // EVIDENCE: addSprite; drawn by addToLayer. Was unk_88.

    MenuNode(fx32 x, fx32 y, u32 width, u32 height, u32 id_);
    virtual ~MenuNode();
    // EVIDENCE: moves the node and its children one frame and returns the id of the node activated (key, touch) or
    //   -1; Menu::update calls it on the root. Was vf2.
    virtual s32 update();
    // EVIDENCE: moves the selection to a sibling for a pad direction (0x10/0x20/0x40/0x80), playing moveSound. Was
    //   vf3.
    virtual void navigate(u32 key);
    // EVIDENCE: plays selectSound and sets state 3 (pressed). Was vf4.
    virtual void activate();
    // EVIDENCE: called at the end of removeFromLayer. Was vf5.
    virtual void onRemovedFromLayer() {}
    void setState(int state_);
    void updatePositions();
    void showPressedCells();
    void showSelectedCells();
    void showIdleCells();
    void showDisabledCells();
    bool visit(u32 mask, struct NodeVisitor* visitor);
    void setInputEnabled(u8 inputEnabled_);
    Unk_Ptr<MenuNode> findById(u32 id_);
    Unk_Ptr<MenuNode> getSelected();
    bool selectDescendant(Unk_Ptr<MenuNode> target);
    bool selectById(u32 id_);
    // paletteOffset_: a byte. 0x0208c494 stores it twice with no truncation of its own, so the callers truncate (a u8 parameter).
    // REVISIT: the HUD's callers pass `x ? 4 : 0` with no truncation, which a u8 parameter gives only for
    // `x ? (u8)4 : (u8)0`; a one-byte enum (#pragma enumsalwaysint off) with enumerators for 4 and 0 gives the same
    // code in callee and callers, but nothing else in the game shows such enums.
    void setPaletteOffset(u8 paletteOffset_);
    void setVisible(u8 visible_);
    // Moving (0x0208c6b4, out of line in the walk).
    bool isMoving() const { return stepX != 0 || stepY != 0; }
    // const: the copies after it in the ROM (0x0208c680..0x0208c6d0) are the const vector's and const_iterator's.
    bool isAnyMoving() const;
    void finishMoves();
    void setPos(fx32 x, fx32 y);
    void moveTo(fx32 x, fx32 y, int time);
    // Can be moved to with the pad (0x0208c898).
    bool isSelectable() const { return visible != 0 && unk_50 != 0 && unk_51 != 0 && inputEnabled != 0; }
    void navigateAlongAxes(u32 key);
    void navigateByDirection(u32 key);
    Unk_Vec2 getPos() const { return Unk_Vec2(pos.x, pos.y); }
    void removeFromLayer(RefPtr<Layer> layer_);
    void addToLayer(RefPtr<Layer> layer_, s32 screen_, u8 spansScreens_);
    void addSprite(const NodeSprite& sprite);
    void removeAllChildren();
    void removeChild(Unk_Ptr<MenuNode> child);
    void addChild(Unk_Ptr<MenuNode> child);
};

// A visitor of the tree's nodes (0x0208bdb0): false from visit stops the walk.
// EVIDENCE: what visit calls for each node with a bit of the mask (false stops the walk). Was Unk_0208bdb0_V.
struct NodeVisitor {
    virtual ~NodeVisitor() {}
    // EVIDENCE: what MenuNode::visit calls on each node with a bit of the mask; false stops the walk. Was vf2.
    virtual bool visit(Unk_Ptr<MenuNode> node) = 0;
};

// The two visitors leave their destructors implicit: declared `virtual ~X() {}` the copies at the end of
// src/unk_0208fe88.o come out class by class (base D1, D0, then each class's vf2 and D0), not the ROM's D0, D0, base
// D1, D0, vf2, vf2.
// Moves each node it visits by (dx, dy) over time frames (vtable 0x020e1264).
// EVIDENCE: moves each node visited by an offset over a time (moveTo); Menu::slideOut. Was Unk_02090bcc_V.
struct MoveByVisitor : NodeVisitor {
    fx32 dx;  // EVIDENCE: the constructor's x, added to each node's x (moveTo). Was unk_04.
    fx32 dy;  // EVIDENCE: as dx. Was unk_08.
    int time;  // EVIDENCE: the constructor's time, moveTo's frames. Was unk_0C.
    MoveByVisitor(fx32 x, fx32 y, int time_) : dx(x), dy(y), time(time_) {}
    virtual bool visit(Unk_Ptr<MenuNode> node) {  // NodeVisitor::visit. Was vf2.
        node->moveTo(node->pos.x + dx, node->pos.y + dy, this->time);
        return true;
    }
};

// Puts each node it visits at (dx, dy) from where it is and moves it back over time frames (vtable
// 0x020e1250).
// EVIDENCE: puts each node visited at an offset and moves it back (setPos then moveTo); Menu::slideIn. Was
//   Unk_02090be8_V.
struct MoveBackVisitor : NodeVisitor {
    fx32 dx;  // EVIDENCE: the constructor's x, the offset each node starts at (setPos). Was unk_04.
    fx32 dy;  // EVIDENCE: as dx. Was unk_08.
    int time;  // EVIDENCE: the constructor's time, moveTo's frames back. Was unk_0C.
    MoveBackVisitor(fx32 x, fx32 y, int time_) : dx(x), dy(y), time(time_) {}
    virtual bool visit(Unk_Ptr<MenuNode> node) {  // NodeVisitor::visit. Was vf2.
        fx32 y = node->pos.y;
        fx32 x = node->pos.x;
        node->setPos(x + dx, y + dy);
        node->moveTo(x, y, this->time);
        return true;
    }
};

// The texts' tree with its input (vtable 0x020e1240).
// EVIDENCE: the tree of a menu screen: the root node, the layer, the node the pad is on, key repeat; update returns
//   the activated node's id (1000 confirm, 1001 back, ... from the uiSpriteTable buttons), and the screens'
//   updateScreen takes it (onOtherResult the ones it does not handle itself). Was Unk_02090a08.
struct Menu : RefCounted {
    Unk_Ptr<MenuNode> root;  // EVIDENCE: the root MenuNode (made by the constructors). Was unk_08.
    RefPtr<Layer> layer;  // EVIDENCE: attachToLayer's layer. Was unk_0C.
    s32 mode;  // EVIDENCE: attachToLayer's: 0 main, 1 sub, else spanning (putNodeOnLayer). Was unk_10.
    Unk_Ptr<MenuNode> selected;  // EVIDENCE: the node the pad is on (getSelected). Was unk_14.
    u8 padEnabled;  // EVIDENCE: update handles the pad only while set (setPadEnabled). Was unk_18.
    u8 unk_19;
    u32 repeatKey;  // EVIDENCE: the direction key held. Was unk_1C.
    s32 repeatTimer;  // EVIDENCE: frames to the next repeat (20, then 10). Was unk_20.
    s32 lastResult;  // EVIDENCE: the id update returned last (held: repeated). Was unk_24.
    Unk_Ptr<MenuNode> leftNode;  // EVIDENCE: the node shown pressed while left (0x20) is held. Was unk_28.
    Unk_Ptr<MenuNode> rightNode;  // EVIDENCE: right (0x10). Was unk_2C.
    Unk_Ptr<MenuNode> upNode;  // EVIDENCE: up (0x40; setUpNode, id -4). Was unk_30.
    Unk_Ptr<MenuNode> downNode;  // EVIDENCE: down (0x80; setDownNode, id -5). Was unk_34.

    Menu(RefPtr<Layer> layer_, s32 mode_);
    Menu();
    virtual ~Menu();
    void putNodeOnLayer(Unk_Ptr<MenuNode> node);
    void setDownNode(const Unk_Ptr<MenuNode>& node);
    void setUpNode(const Unk_Ptr<MenuNode>& node);
    void setPadEnabled(u8 padEnabled_);
    Unk_Ptr<MenuNode> findNode(u32 id);
    void selectNode(Unk_Ptr<MenuNode> node);
    bool selectNodeById(u32 id);
    void moveOut();
    void slideOut(int time);
    void slideIn(int time);
    s32 update();
    void setNodesVisible(u8 visible);
    void detachFromLayer();
    void attachToLayer(RefPtr<Layer> layer_, s32 mode_);
    void removeAllNodes();
    void removeNode(Unk_Ptr<MenuNode> node);
    void addNode(Unk_Ptr<MenuNode> node);
    void scrollTo(fx32 x, fx32 y);
    // EVIDENCE: getSelectedNode returns selected, the node the pad is on (the base screen reads its id). Was
    //   func_020ba574.
#ifdef UNK_020BB914_OWN
    // REVISIT: an ARM copy in the base screen's object (0x020ba574); in-class there only, under code32.
#include <nitro/code32.h>
    Unk_020ba574_Ptr<MenuNode> getSelectedNode() { return selected; }
#else
    Unk_020ba574_Ptr<MenuNode> getSelectedNode();
#endif
};
#ifdef UNK_020BB914_OWN
#include <nitro/codereset.h>
#endif

extern "C" s32 getTextWidth(Font* self, const char* text);
extern "C" void layoutText(Unk_Size* size, Font* font, const char* text, std::vector<NodeSprite>& glyphs,
                              fx32 x0, fx32 y0, int halign, int valign, fx32 width);

// A text node (vtable 0x020e1220).
// EVIDENCE: a MenuNode of laid-out text: layoutText with its font, alignments and wrap width; setText/setTextByName
//   relay it out. Was Unk_0208fd8c.
struct TextNode : MenuNode {
    Unk_Ptr<Font> font;  // EVIDENCE: layoutText's font. Was unk_94.
    s32 halign;  // EVIDENCE: layoutText's horizontal alignment. Was unk_98.
    s32 valign;  // EVIDENCE: its vertical alignment. Was unk_9C.
    fx32 wrapWidth;  // EVIDENCE: its wrap width. Was unk_A0.

    TextNode(const char* text, fx32 x, fx32 y, const Unk_Ptr<Font>& font_, s32 halign_, s32 valign_,
                 fx32 width);
    virtual ~TextNode() {}
    void setText(const char* text);
    void setTextByName(const char* name);
};

// One choice of a choice node: a string of its own (deleted with the node) or a text number of textTable.
// EVIDENCE: one choice of a ChoiceNode (addChoice/addChoiceByName). Was Unk_0208eeec_Entry.
struct ChoiceEntry {
    u8 isTextId;  // EVIDENCE: text is a string table id (addChoiceByName), else a string of its own. Was unk_00.
    u32 text;  // EVIDENCE: the string or the id. Was unk_04.
};

// A node to choose one of several texts with the pad's left and right (vtable 0x020e11c4): the choices, the
// one shown (drawn by the text node valueText; label a second text node), the arrows leftArrow and rightArrow.
// EVIDENCE: a MenuNode that cycles a value with left/right (keys 0x20/0x10 or its arrows, ids 1008/1009): choices,
//   the one shown, a label and a value text, two arrows. Was Unk_0208f1e8.
struct ChoiceNode : MenuNode {
    std::vector<ChoiceEntry> choices;  // EVIDENCE: addChoice/addChoiceByName. Was unk_94.
    u32 choice;  // EVIDENCE: the index shown (setChoice; left/right wrap). Was unk_A0.
    Unk_Ptr<TextNode> label;  // EVIDENCE: the first text node (setLabelByName). Was unk_A4.
    Unk_Ptr<TextNode> valueText;  // EVIDENCE: the text node show() writes the choice to. Was unk_A8.
    Unk_Ptr<MenuNode> leftArrow;  // EVIDENCE: the button of id 1008 (UI sprite 19). Was unk_AC.
    Unk_Ptr<MenuNode> rightArrow;  // EVIDENCE: the button of id 1009 (UI sprite 20). Was unk_B0.
    u8 leftPressed;  // EVIDENCE: update sets it when the left arrow (1008) stepped the choice, clears it otherwise. Was unk_B4.
    u8 arrowHeld;  // EVIDENCE: an arrow is held: update steps the choice only on the press, not again until release. Was unk_B5.
    u8 wasSelected;  // EVIDENCE: update keeps state == 1 (selected) from before MenuNode::update. Was unk_B6.
    u8 disabledPalette;  // EVIDENCE: the texts' palette offset while input is off (setDisabled, show). Was unk_B7.

    // REVISIT: the editor (src/unk_020c2230.cpp) passes a seventh value (its x again) that the constructor does not
    // read.
    ChoiceNode(fx32 x, fx32 y, fx32 width, u32 id_, u32 count, bool compact, fx32 unused);
    virtual ~ChoiceNode();
    virtual s32 update();
    virtual void navigate(u32 key);
    virtual void activate();
    const char* getText() const {
        const ChoiceEntry& entry = choices[choice];
        const char* text = (const char*)entry.text;
        if (entry.isTextId != 0) {
            text = textTableGetText(textTable, entry.text);
        }
        return text;
    }
    void show() {
        const char* text = getText();
        valueText->setText(text);
        valueText->setPaletteOffset(inputEnabled != 0 ? 0 : disabledPalette);
    }
    // REVISIT: the editor (src/unk_020c2230.cpp) passes it a 0 it does not read.
    void hideArrows(int unused);
    // EVIDENCE: a set: input off (setInputEnabled(0), unk_50/unk_51 0) and the label and value texts in palette disabledPalette_
    //   (disabledPalette); a clear: input on, palette 0. The track settings screen calls it on the locked laps choice
    //   and the medal arrows of the mode not in use, the setup screens on their choices. Was func_0208e9fc.
    void setDisabled(bool disabled, u8 disabledPalette_);
    void setChoice(u32 choice_);
    void addChoice(const char* text);
    void addChoiceByName(const char* name);
    void setLabelByName(const char* name);
};

#endif

