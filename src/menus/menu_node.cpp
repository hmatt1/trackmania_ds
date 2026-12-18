// 0x0208b8a4..0x0208e9e0 (.text), 0x020d3fd4..0x020d400c (.init), 0x020db64c..0x020db650 (.ctor),
// 0x020e1174..0x020e11c4 (.data), 0x020ffbe4..0x020ffc08 (.bss): one translation unit, Thumb. The text tree node
// (MenuNode), with the copies of its vectors and its string pool (0x020e11b0). The font and the layout before it
// are src/unk_0208a960.cpp.
#include "menus/ui_nodes.h"

// The four directions of the pad: navDown down, navRight right, navLeft left, navUp up (y
// grows down the screen).
// Defined in the order the static initialiser (0x020d3fd4) sets them.
// REVISIT: the two unused ints only steer the .bss order (the ROM's be8, bf0, bf8, c00): the compiler sorts the file's
// data by size with an unstable heapsort, so equal-sized items come out in an order that depends on every item made
// before and after them (docs/2026-11-30_mwcc_compiler_behaviour.md). They stand in for whatever else the original
// file defined; nothing refers to them and the link drops them.
// EVIDENCE: (-1, 0): navigateByDirection's direction for pad left (key 0x20). Was data_020ffbf8.
static Unk_Vec2 navLeft(-0xfff, 0);
static int Unk_0208b8a4_unused0;
static int Unk_0208b8a4_unused1;
// EVIDENCE: (1, 0): navigateByDirection's direction for pad right (key 0x10). Was data_020ffbf0.
static Unk_Vec2 navRight(0x1000, 0);
// EVIDENCE: (0, -1): navigateByDirection's direction for pad up (key 0x40). Was data_020ffc00.
static Unk_Vec2 navUp(0, -0xfff);
// EVIDENCE: (0, 1): the direction navigateByDirection measures in for pad down (key 0x80; y grows down). Was
//   data_020ffbe8.
static Unk_Vec2 navDown(0, 0x1000);

extern s32 menuNodeCount;

// Makes the character's sprite (in the next object).
extern "C" void createNodeSpriteVisual(NodeSprite* self);

// A sprite's position.
static inline void Unk_setPos(Visual2dSprite* self, s32 x, s32 y) {
    self->x = x;
    self->y = y;
}

// The sprites' cells for a state: idleCell (0), selectedCell (1), pressedCell (3), disabledCell; animated says which of the
// sprite's two cell fields it goes to.
#define UNK_SET_CELLS(name, field)                                                                                   \
    void MenuNode::name() {                                                                                          \
        for (std::vector<NodeSprite>::iterator g = sprites.begin(); g != sprites.end(); g++) {                       \
            Visual2dSprite* s = g->sprite.ptr;                                                                       \
            if (s != 0) {                                                                                            \
                if (g->animated != 0) {                                                                                \
                    u8 v = g->field;                                                                                 \
                    s->animated = 1;                                                                                 \
                    s->sequence = v;                                                                                 \
                } else {                                                                                             \
                    u8 v = g->field;                                                                                 \
                    s->animated = 0;                                                                                 \
                    s->cell = v;                                                                                     \
                }                                                                                                    \
                g->sprite.ptr->visible = visible != 0 && g->field != 0xff;                                           \
            }                                                                                                        \
        }                                                                                                            \
        for (std::vector<Unk_0208e034_Link>::iterator it = children.begin(); it != children.end(); it++) {           \
            (*it)->name();                                                                                           \
        }                                                                                                            \
    }

// One direction of 0x0208c898: the nearest sibling on that side (NEAR: it is on that side of this node, BEST: nearer
// than the best so far), else, if the node wraps (wraps), the farthest one on the other side (WRAP).
#define UNK_NAV(f, init, NEAR, BEST, WRAP)                                                                             \
    {                                                                                                                  \
        fx32 v = init;                                                                                                 \
        std::vector<Unk_0208e034_Link>::iterator it;                                                                   \
        for (it = sib.begin(); it != sib.end(); it++) {                                                                \
            MenuNode* c = it->ptr;                                                                                     \
            if (c != this && c->isSelectable() && c->f NEAR f && c->f BEST v) {                                        \
                best = c;                                                                                              \
                v = c->f;                                                                                              \
            }                                                                                                          \
        }                                                                                                              \
        if (best == this && wraps != 0) {                                                                             \
            v = f;                                                                                                     \
            for (it = sib.begin(); it != sib.end(); it++) {                                                            \
                MenuNode* c = it->ptr;                                                                                 \
                if (c != this && c->isSelectable() && c->f WRAP v) {                                                   \
                    best = c;                                                                                          \
                    v = c->f;                                                                                          \
                }                                                                                                      \
            }                                                                                                          \
        }                                                                                                              \
        if (f == best->f) {                                                                                            \
            best = this;                                                                                               \
        }                                                                                                              \
    }

fx32 directionalDistance(Unk_Vec2 from, Unk_Vec2 to, const Unk_Vec2& dir);

// One direction of 0x0208ce90: the sibling on that side nearest by directionalDistance, else, if the node wraps, the one
// nearest to (WX, WY) by WDIR.
#define UNK_NAV2(f, NEAR, dir, WX, WY, wdir)                                                                           \
    {                                                                                                                  \
        fx32 bd = 0x7fffffff;                                                                                          \
        std::vector<Unk_0208e034_Link>::iterator it;                                                                   \
        for (it = sib.begin(); it != sib.end(); it++) {                                                                \
            MenuNode* c = it->ptr;                                                                                     \
            if (c != this && c->isSelectable() && c->f NEAR f) {                                                       \
                fx32 d = directionalDistance(getPos(), c->getPos(), dir);                                                    \
                if (d < bd) {                                                                                          \
                    best = c;                                                                                          \
                    bd = d;                                                                                            \
                }                                                                                                      \
            }                                                                                                          \
        }                                                                                                              \
        if (best == this && wraps != 0) {                                                                             \
            bd = 0x7fffffff;                                                                                           \
            for (it = sib.begin(); it != sib.end(); it++) {                                                            \
                MenuNode* c = it->ptr;                                                                                 \
                if (c != this && c->isSelectable()) {                                                                  \
                    fx32 d = directionalDistance(Unk_Vec2(WX, WY), c->getPos(), wdir);                                       \
                    if (d < bd) {                                                                                      \
                        best = c;                                                                                      \
                        bd = d;                                                                                        \
                    }                                                                                                  \
                }                                                                                                      \
            }                                                                                                          \
        }                                                                                                              \
        if (f == best->f) {                                                                                            \
            best = this;                                                                                               \
        }                                                                                                              \
    }


extern s32 menuNodeCount;





// How far `to` is from `from` in the direction dir: the distance, weighted by the angle; 0x7fffffff when `to` is behind.
// EVIDENCE: as above; navigateByDirection picks the sibling with the smallest. Was func_0208e1f4.
// REVISIT: the asserts make no code; they keep the function from being inlined into 0x0208ce90's eight calls, as the
// ROM has it (see the README's "Inlining": a function called more than once is inlined only while compact). What made it
// a call in the original is not known.
fx32 directionalDistance(Unk_Vec2 from, Unk_Vec2 to, const Unk_Vec2& dir) {
    SDK_ASSERT(&from.x != 0);
    SDK_ASSERT(&to.x != 0);
    SDK_ASSERT(&dir != 0);
    fx32 dy = to.y - from.y;
    fx32 dx = to.x - from.x;
    CP_SetSqrt64((u64)dx * (u64)dx + (u64)dy * (u64)dy);
    fx32 len = (fx32)CP_GetSqrtResult32();
    fx64c inv = FX_InvFx64c(len);
    fx32 nx = FX_Mul32x64cInline(dx, inv);
    fx32 ny = FX_Mul32x64cInline(dy, inv);
    fx32 dot = (fx32)(((fx64)nx * dir.x + (fx64)ny * dir.y + 0x800) >> FX32_SHIFT);
    if (dot < 0) {
        return 0x7fffffff;
    }
    if (dot > FX32_ONE) {
        dot = FX32_ONE;
    }
    return (((FX32_ONE - dot) >> 9) + 1) * (len >> FX32_SHIFT);
}
// EVIDENCE: MenuNode's constructor adds 1, its destructor takes 1. Was data_020ffbe4.
s32 menuNodeCount;

MenuNode::MenuNode(fx32 x, fx32 y, u32 width, u32 height, u32 id_)
    : id(id_), state(0), pressState(0), navMode(0), navAxes(3), parent(0), pos(x, y), absX(0), absY(0),
      size(width, height), keys(0), pressedKey(0), visitMask(0), screen(0), depth(-1), paletteOffset(0), spansScreens(0), visible(1),
      unk_50(1), unk_51(1), wraps(1), inputEnabled(1), touchable(1), repeatWhileHeld(0), unk_56(1), stepX(0), stepY(0), targetX(0),
      targetY(0), moveDelay(0), delayLeft(0), selectSoundCount(1) {
    sprites.reserve(8);
    menuNodeCount++;
}

MenuNode::~MenuNode() {
    for (std::vector<Unk_0208e034_Link>::iterator it = children.begin(); it != children.end(); it++) {
        (*it)->parent = 0;
    }
    menuNodeCount--;
}

// EVIDENCE: pushes the child into children, sets its parent and position, and puts it on the node's layer. Was
//   func_0208dda4.
void MenuNode::addChild(Unk_Ptr<MenuNode> child) {
    children.push_back(child);
    child->parent = this;
    child->absX = absX + child->pos.x;
    child->absY = absY + child->pos.y;
    child->updatePositions();
    if (layer != 0) {
        child->addToLayer(layer, screen, spansScreens);
    }
}

// EVIDENCE: erases the child from children and clears its parent. Was func_0208dd30.
void MenuNode::removeChild(Unk_Ptr<MenuNode> child) {
    std::vector<Unk_0208e034_Link>::iterator it = std::find(children.begin(), children.end(), child);
    if (it != children.end()) {
        children.erase(it);
    }
    child->parent = 0;
    child->updatePositions();
}

// Lets go of all the children.
// EVIDENCE: takes every child off the layer and clears children. Was func_0208dc98.
void MenuNode::removeAllChildren() {
    for (std::vector<Unk_0208e034_Link>::iterator it = children.begin(); it != children.end(); it++) {
        if (layer != 0) {
            (*it)->removeFromLayer(layer);
        }
        (*it)->parent = 0;
    }
    children.clear();
}

// EVIDENCE: pushes a NodeSprite into sprites. Was func_0208db68.
void MenuNode::addSprite(const NodeSprite& sprite) {
    sprites.push_back(sprite);
}

// Puts the sprites of this node and the nodes below on the layer.
// EVIDENCE: makes the sprites (createNodeSpriteVisual), places them and adds them to the layer (addVisual), then
//   the children's. Was func_0208d99c.
void MenuNode::addToLayer(RefPtr<Layer> layer_, s32 screen_, u8 spansScreens_) {
    s32 depth_ = this->depth;
    for (MenuNode* parent_ = parent; parent_ != 0; parent_ = parent_->parent) {
        depth_ += parent_->depth;
    }
    fx32 x = absX;
    fx32 y = absY;
    for (std::vector<NodeSprite>::iterator g = sprites.begin(); g != sprites.end(); g++) {
        if (g->sprite == 0) {
            createNodeSpriteVisual(&*g);
            g->sprite->paletteOffset = paletteOffset;
        }
        RefPtr<Visual2dSprite> sprite = g->sprite;
        sprite->depth = depth_ - g->depth;
        Unk_setPos(sprite, x + g->offset.x, y + g->offset.y);
        sprite->screen = screen_;
        layer_->addVisual(sprite);
        if (sprite->cell != 0xff) {
            sprite->visible = visible;
        }
    }
    for (std::vector<Unk_0208e034_Link>::iterator it = children.begin(); it != children.end(); it++) {
        (*it)->addToLayer(layer_, screen_, spansScreens_);
    }
    switch (state) {
    case 0:
        break;
    case 1:
        showSelectedCells();
        break;
    case 3:
        state = 0;
        showIdleCells();
        break;
    }
    spansScreens = spansScreens_;
    this->layer = layer_;
    screen = screen_;
    pressState = 0;
}

// Takes the sprites of this node and the nodes below off the layer.
// EVIDENCE: takes the sprites of the node and its children off the layer (removeVisual). Was func_0208d81c.
void MenuNode::removeFromLayer(RefPtr<Layer> layer_) {
    for (std::vector<NodeSprite>::iterator g = sprites.begin(); g != sprites.end(); g++) {
        RefPtr<Visual2dSprite> sprite = g->sprite;
        if (sprite != 0) {
            layer_->removeVisual(sprite);
            g->sprite = 0;
        }
    }
    for (std::vector<Unk_0208e034_Link>::iterator it = children.begin(); it != children.end(); it++) {
        (*it)->removeFromLayer(layer_);
    }
    state = 0;
    spansScreens = 0;
    this->layer = 0;
    pressState = 0;
    onRemovedFromLayer();
}

s32 MenuNode::update() {
    if (delayLeft > 0) {
        delayLeft--;
    }
    if (delayLeft <= 0) {
        bool moved = false;
        if (stepX != 0) {
            pos.x += stepX;
            if ((stepX > 0 && pos.x >= targetX) || (stepX < 0 && pos.x <= targetX)) {
                pos.x = targetX;
                stepX = 0;
            }
            moved = true;
        }
        if (stepY != 0) {
            pos.y += stepY;
            if ((stepY > 0 && pos.y >= targetY) || (stepY < 0 && pos.y <= targetY)) {
                pos.y = targetY;
                stepY = 0;
            }
            moved = true;
        }
        if (moved) {
            updatePositions();
        }
    }
    s32 result = -1;
    for (std::vector<Unk_0208e034_Link>::iterator it = children.begin(); it != children.end(); it++) {
        s32 childResult = (*it)->update();
        if (childResult != -1) {
            result = childResult;
        }
    }
    if (visible == 0) {
        return result;
    }
    if (inputEnabled == 0) {
        return result;
    }
    bool release = false;
    if (result == -1 && id != -1) {
        Input* in = inputDevice;
        switch (pressState) {
        case 0: {
            if (touchable != 0 && in->isTouchStarted()) {
                s32 x;
                s32 y;
                in->getTouchPoint(0, &x, &y);
                x <<= 12;
                y <<= 12;
                if (x >= absX && x <= absX + size.x && y >= absY && y <= absY + size.y) {
                    activate();
                    result = id;
                    pressState = 2;
                }
            }
            u32 keys_ = this->keys;
            for (u32 bit = 1; keys_ != 0; bit <<= 1) {
                if ((keys_ & bit) != 0) {
                    if (in->isPressed(bit)) {
                        activate();
                        result = id;
                        pressState = 1;
                        pressedKey = bit;
                        break;
                    }
                    keys_ &= ~bit;
                }
            }
            break;
        }
        case 1:
            if (!in->isHeld(pressedKey)) {
                setState(unk_51 != 0 ? 1 : 0);
                pressState = 0;
            } else if (repeatWhileHeld != 0) {
                result = id;
            }
            break;
        case 2: {
            if (!in->isTouching()) {
                release = true;
            } else {
                s32 x;
                s32 y;
                in->getTouchPoint(0, &x, &y);
                x <<= 12;
                y <<= 12;
                if (x < absX || x > absX + size.x || y < absY || y > absY + size.y) {
                    release = true;
                } else {
                    result = id;
                    setState(3);
                }
            }
            if (release) {
                setState(unk_51 != 0 ? 1 : 0);
                pressState = 0;
            }
            break;
        }
        }
    } else if (state != 0 && result != -1) {
        setState(0);
    }
    return result;
}


void MenuNode::navigate(u32 key) {
    switch (navMode) {
    case 0:
        navigateByDirection(key);
        break;
    case 1:
        navigateAlongAxes(key);
        break;
    default:
        navigateByDirection(key);
        break;
    }
}

// REVISIT: 0x0208e4bc and 0x0208e8a4 are the children vector's reallocate_copy and its allocate, which nothing in
// the ROM calls: what reserve() leaves out of line. This unused function stands in for whatever called reserve() in
// the original; the link drops it (as func_020b9448_standin's in src/unk_020b8b00.cpp). Its place in the file is
// not checked yet: match.py compare does not check the order of functions.
void func_0208e4bc_standin(std::vector<Unk_0208e034_Link>* v, u32 n) {
    v->reserve(n);
}

// REVISIT: the pad navigation's nearest node (`best` in 0x0208c898 and 0x0208ce90). A counted pointer as
// RefPtr, but its assignment from a plain pointer decrements the old node's count through the slot read again
// as a base pointer and tests it (and deletes) through the value read before: at the eight `best = this` of the two
// functions the ROM holds the pointer in r0 for the compares and loads it again into r2 for the decrement, and
// RefPtr's own assignment gives the two registers the other way round. In RefPtr's assignment the
// same release breaks 0x0208d81c, so it is a type of its own; what the original had is not known (see
// Unk_020ba574_Ptr, src/unk_0208a960.h, for the same release in a destructor).
template <class T>
struct Unk_0208c898_T {
    T* ptr;
    Unk_0208c898_T(T* ptr_) : ptr(ptr_) {
        if (ptr != 0) {
            ptr->refCount++;
        }
    }
    ~Unk_0208c898_T() {
        if (ptr != 0) {
            RefCounted& p = *ptr;
            p.refCount--;
            if (p.refCount == 0) {
                delete &p;
            }
        }
    }
    Unk_0208c898_T& operator=(T* p) {
        if (ptr != p) {
            if (ptr != 0) {
                Unk_release(ptr, (RefCounted**)&ptr);
            }
            ptr = p;
            if (ptr != 0) {
                ptr->refCount++;
            }
        }
        return *this;
    }
    T* operator->() const { return ptr; }
    operator T*() const { return ptr; }
};

// REVISIT: the wrapping searches look from the far edge in the direction away from the nodes (and up's from
// (unk_24, 192)), so they find nothing; written as the ROM has them.
// EVIDENCE: navigate's mode 0 (and default): moves the selection to the selectable sibling nearest in the pad
//   key's direction (directionalDistance). Was func_0208ce90.
void MenuNode::navigateByDirection(u32 key) {
    if (parent == 0) {
        return;
    }
    std::vector<Unk_0208e034_Link>& sib = parent->children;
    Unk_0208c898_T<MenuNode> best(this);
    if (key == 0x40) {
        UNK_NAV2(pos.y, <, navUp, pos.y, 0xc0000, navDown)
    } else if (key == 0x80) {
        UNK_NAV2(pos.y, >, navDown, pos.x, -0xfff, navUp)
    } else if (key == 0x20) {
        UNK_NAV2(pos.x, <, navLeft, 0x100000, pos.y, navRight)
    } else if (key == 0x10) {
        UNK_NAV2(pos.x, >, navRight, -0xfff, pos.y, navLeft)
    }
    if (best != this) {
        MenuNode* next = best;
        if (next->moveSound.id >= 0 && uiFactory->soundsOn != 0) {
            soundSystem->play(next->moveSound);
        }
        next->setState(1);
    }
}

// EVIDENCE: navigate's mode 1: moves the selection to the nearest selectable sibling on the key's side along x or
//   y, only on the axes navAxes allows (bit 0 left/right, bit 1 up/down). Was func_0208c898.
void MenuNode::navigateAlongAxes(u32 key) {
    if (parent == 0) {
        return;
    }
    std::vector<Unk_0208e034_Link>& sib = parent->children;
    Unk_0208c898_T<MenuNode> best(this);
    if ((navAxes & 2) != 0 && key == 0x40) {
        UNK_NAV(pos.y, 0, <, >, >)
    } else if ((navAxes & 2) != 0 && key == 0x80) {
        UNK_NAV(pos.y, 0x7fffffff, >, <, <)
    } else if ((navAxes & 1) != 0 && key == 0x20) {
        UNK_NAV(pos.x, 0, <, >, >)
    } else if ((navAxes & 1) != 0 && key == 0x10) {
        UNK_NAV(pos.x, 0x7fffffff, >, <, <)
    }
    if (best != this) {
        MenuNode* next = best;
        if (next->moveSound.id >= 0 && uiFactory->soundsOn != 0) {
            soundSystem->play(next->moveSound);
        }
        next->setState(1);
    }
}


// EVIDENCE: moves pos to (x, y) over time frames (stepX/stepY, after moveDelay); at once for 0. Was func_0208c7ec.
void MenuNode::moveTo(fx32 x, fx32 y, int time) {
    if (time == 0) {
        setPos(x, y);
        return;
    }
    targetX = x;
    targetY = y;
    fx32 dx = x - pos.x;
    double frames = 0.5 + (double)(time << 12);
    stepX = (fx32)frames == 0 ? 0 : FX_Div(dx, (fx32)frames);
    fx32 dy = y - pos.y;
    stepY = (fx32)frames == 0 ? 0 : FX_Div(dy, (fx32)frames);
    delayLeft = moveDelay;
}

// Inlined at the top of 0x0208c6d4 and in 0x0208c7ec; a call in 0x0208c6d4's inlined copy of itself and from the
// tree and a visitor, which are in another file (src/unk_0208fbfc.cpp).
// EVIDENCE: puts the node at (x, y) less the parent's pos and stops its move. Was func_0208c7bc.
void MenuNode::setPos(fx32 x, fx32 y) {
    MenuNode* parent_ = parent;
    fx32 px = parent_ != 0 ? parent_->pos.x : 0;
    fx32 py = parent_ != 0 ? parent_->pos.y : 0;
    pos.x = x - px;
    pos.y = y - py;
    stepX = 0;
    stepY = 0;
    delayLeft = 0;
    updatePositions();
}

// EVIDENCE: puts every moving node of the tree at its target. Was func_0208c6d4.
void MenuNode::finishMoves() {
    if (isMoving() || delayLeft != 0) {
        setPos(targetX, targetY);
    }
    for (std::vector<Unk_0208e034_Link>::const_iterator it = children.begin(); it != children.end(); ++it) {
        (*it)->finishMoves();
    }
}

// EVIDENCE: whether the node or a node below moves (isMoving). Was func_0208c558.
bool MenuNode::isAnyMoving() const {
    if (isMoving()) {
        return true;
    }
    for (std::vector<Unk_0208e034_Link>::const_iterator it = children.begin(); it != children.end(); ++it) {
        if ((*it)->isAnyMoving()) {
            return true;
        }
    }
    return false;
}

// EVIDENCE: sets visible and the sprites' drawn flag, down the tree. Was func_0208c4d8.
void MenuNode::setVisible(u8 visible_) {
    if (visible == visible_) {
        return;
    }
    visible = visible_;
    for (std::vector<NodeSprite>::iterator g = sprites.begin(); g != sprites.end(); g++) {
        Visual2dSprite* sprite = g->sprite.ptr;
        if (sprite != 0 && sprite->cell != 0xff) {
            sprite->visible = visible_;
        }
    }
    for (std::vector<Unk_0208e034_Link>::iterator it = children.begin(); it != children.end(); it++) {
        (*it)->setVisible(visible_);
    }
}

// EVIDENCE: sets paletteOffset and the sprites'. Was func_0208c494.
void MenuNode::setPaletteOffset(u8 paletteOffset_) {
    paletteOffset = paletteOffset_;
    for (std::vector<NodeSprite>::iterator g = sprites.begin(); g != sprites.end(); g++) {
        if (g->sprite.ptr != 0) {
            g->sprite.ptr->paletteOffset = paletteOffset_;
        }
    }
}

// EVIDENCE: sets state 1 on the node of the id below (true when found). Was func_0208c328.
bool MenuNode::selectById(u32 id_) {
    if (this->id == id_) {
        setState(1);
        return true;
    }
    for (std::vector<Unk_0208e034_Link>::iterator it = children.begin(); it != children.end(); ++it) {
        if ((*it)->selectById(id_)) {
            return true;
        }
    }
    return false;
}

// EVIDENCE: sets state 1 on the given node if it is below (true when found). Was func_0208c2a8.
bool MenuNode::selectDescendant(Unk_Ptr<MenuNode> target) {
    if (this == target.ptr) {
        setState(1);
        return true;
    }
    for (std::vector<Unk_0208e034_Link>::iterator it = children.begin(); it != children.end(); it++) {
        if ((*it)->selectDescendant(target)) {
            return true;
        }
    }
    return false;
}

// EVIDENCE: returns the node of state 1 below, or none. Was func_0208c1d4.
Unk_Ptr<MenuNode> MenuNode::getSelected() {
    if (state == 1) {
        return this;
    }
    Unk_Ptr<MenuNode> found;
    for (std::vector<Unk_0208e034_Link>::iterator it = children.begin(); it != children.end(); it++) {
        found = (*it)->getSelected();
        if (found.ptr != 0) {
            break;
        }
    }
    return found;
}

// EVIDENCE: returns the node of the id below, or none. Was func_0208c0fc.
Unk_Ptr<MenuNode> MenuNode::findById(u32 id_) {
    if (this->id == id_) {
        return this;
    }
    Unk_Ptr<MenuNode> found;
    for (std::vector<Unk_0208e034_Link>::iterator it = children.begin(); it != children.end(); it++) {
        found = (*it)->findById(id_);
        if (found.ptr != 0) {
            break;
        }
    }
    return found;
}

// EVIDENCE: sets inputEnabled down the tree. Was func_0208c008.
void MenuNode::setInputEnabled(u8 inputEnabled_) {
    inputEnabled = inputEnabled_;
    for (std::vector<Unk_0208e034_Link>::const_iterator it = children.begin(); it != children.end(); ++it) {
        (*it)->setInputEnabled(inputEnabled_);
    }
}

// EVIDENCE: calls the NodeVisitor for each node below with a bit of mask in visitMask. Was func_0208bdb0.
bool MenuNode::visit(u32 mask, NodeVisitor* visitor) {
    if ((visitMask & mask) != 0 && !visitor->visit(this)) {
        return false;
    }
    for (std::vector<Unk_0208e034_Link>::const_iterator it = children.begin(); it != children.end(); ++it) {
        if (!(*it)->visit(mask, visitor)) {
            return false;
        }
    }
    return true;
}
// EVIDENCE: shows NodeSprite::disabledCell; the callers (editorUiEnableUndo/Redo, SavedTrackScreen::onItemsMade, the
//   front end's list buttons) call it with inputEnabled = 0 and showIdleCells with inputEnabled = 1. Was func_0208bd00.
UNK_SET_CELLS(showDisabledCells, disabledCell)
// EVIDENCE: showIdleCells, showSelectedCells, showPressedCells: the sprites show NodeSprite::idleCell (state 0),
//   selectedCell (state 1), pressedCell (state 3), as setState calls them. Were func_0208bc50, func_0208bba0,
//   func_0208baf0.
UNK_SET_CELLS(showIdleCells, idleCell)
UNK_SET_CELLS(showSelectedCells, selectedCell)

UNK_SET_CELLS(showPressedCells, pressedCell)

// EVIDENCE: recomputes absX/absY and the sprites' positions (and screens) down the tree. Was func_0208b974.
void MenuNode::updatePositions() {
    MenuNode* parent_ = parent;
    fx32 px = parent_ != 0 ? parent_->absX : 0;
    fx32 py = parent_ != 0 ? parent_->absY : 0;
    absX = px + pos.x;
    absY = py + pos.y;
    for (std::vector<NodeSprite>::iterator g = sprites.begin(); g != sprites.end(); g++) {
        RefPtr<Visual2dSprite> sprite = g->sprite;
        if (sprite == 0) {
            continue;
        }
        s32 x;
        s32 y;
        y = absY + g->offset.y;
        x = absX + g->offset.x;
        if (spansScreens != 0) {
            if (y >= 0xc0000 && sprite->screen == 0) {
                sprite->screen = 1;
                Unk_setPos(sprite, x, y - 0xc0000);
                delete sprite->context;
                sprite->context = 0;
            } else if (y < 0xc0000 && sprite->screen == 1) {
                sprite->screen = 0;
                Unk_setPos(sprite, x, y);
                delete sprite->context;
                sprite->context = 0;
            } else if (y >= 0xc0000) {
                Unk_setPos(sprite, x, y - 0xc0000);
            } else {
                Unk_setPos(sprite, x, y);
            }
        } else {
            Unk_setPos(sprite, x, y);
        }
    }
    for (std::vector<Unk_0208e034_Link>::iterator it = children.begin(); it != children.end(); it++) {
        (*it)->updatePositions();
    }
}

// EVIDENCE: sets state (0 idle, 1 selected, 3 pressed) and its cells; selecting one unselects its siblings. Was
//   func_0208b8f0.
void MenuNode::setState(int state_) {
    if (state_ == state) {
        return;
    }
    state = state_;
    switch (state) {
    case 0:
        showIdleCells();
        break;
    case 1:
        showSelectedCells();
        break;
    case 3:
        showPressedCells();
        break;
    }
    MenuNode* parent_ = parent;
    if (parent_ == 0) {
        return;
    }
    if (state_ == 1 || (state_ == 3 && unk_51 != 0)) {
        for (std::vector<Unk_0208e034_Link>::iterator it = parent_->children.begin(); it != parent_->children.end(); it++) {
            MenuNode* child = it->ptr;
            if (child != this && child->state == 1) {
                child->setState(0);
            }
        }
    }
}

void MenuNode::activate() {
    if (selectSound.id >= 0 && uiFactory->soundsOn != 0) {
        for (int i = 0; i < selectSoundCount; i++) {
            soundSystem->play(selectSound);
        }
    }
    setState(3);
}



