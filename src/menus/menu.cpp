#include "menus/ui_nodes.h"

#define UNK_KEY(key, node)                                                                                            \
    if (in->isHeld(key)) {                                                                                            \
        repeatKey = key;                                                                                              \
        repeatTimer = 20;                                                                                             \
        selected->navigate(repeatKey);                                                                                \
        if (node.ptr != 0) {                                                                                          \
            node->showPressedCells();                                                                                 \
        }                                                                                                             \
    } else if (node.ptr != 0) {                                                                                       \
        node->showIdleCells();                                                                                        \
    }



Menu::Menu() : mode(0), padEnabled(1), unk_19(1), repeatKey(0), repeatTimer(0), lastResult(-1) {
    root = new MenuNode(0, 0, 0, 0, -1);
    root->depth = 100;
}

Menu::Menu(RefPtr<Layer> layer_, s32 mode_)
    : mode(mode_), padEnabled(1), repeatKey(0), repeatTimer(0), lastResult(-1) {
    root = new MenuNode(0, 0, 0, 0, -1);
    root->depth = 100;
    attachToLayer(layer_, mode_);
}

Menu::~Menu() { detachFromLayer(); }

// EVIDENCE: moves the root to (-x, -y). Was func_02090820.
void Menu::scrollTo(fx32 x, fx32 y) { root->setPos(-x, -y); }

// EVIDENCE: adds a node under the root, onto the layer, selecting it if selectable and none is. Was func_0209073c.
void Menu::addNode(Unk_Ptr<MenuNode> node) {
    root->addChild(node);
    if (layer.ptr != 0) {
        putNodeOnLayer(node);
    }
    if (node->unk_51 != 0) {
        MenuNode* selected_ = root->getSelected().ptr;
        if (selected_ == 0) {
            root->selectDescendant(node);
        }
    }
}

// EVIDENCE: removes a node from the root and the layer, and from selected and the key nodes. Was func_020905a8.
void Menu::removeNode(Unk_Ptr<MenuNode> node) {
    root->removeChild(node);
    if (layer.ptr != 0) {
        node->removeFromLayer(layer);
    }
    if (node == selected) {
        selected = (MenuNode*)0;
    }
    if (node == leftNode) {
        leftNode = (MenuNode*)0;
    }
    if (node == rightNode) {
        rightNode = (MenuNode*)0;
    }
    if (node == upNode) {
        upNode = (MenuNode*)0;
    }
    if (node == downNode) {
        downNode = (MenuNode*)0;
    }
}

// EVIDENCE: the root's removeAllChildren. Was func_0209059c.
void Menu::removeAllNodes() { root->removeAllChildren(); }

// EVIDENCE: detaches, then puts the tree on a layer in a mode. Was func_02090508.
void Menu::attachToLayer(RefPtr<Layer> layer_, s32 mode_) {
    detachFromLayer();
    this->layer = layer_;
    this->mode = mode_;
    putNodeOnLayer(root);
    repeatKey = 0;
    repeatTimer = 0;
    lastResult = -1;
}

// EVIDENCE: takes the tree off its layer. Was func_0209046c.
void Menu::detachFromLayer() {
    if (layer.ptr != 0) {
        root->removeFromLayer(layer);
    }
    layer = (Layer*)0;
    repeatKey = 0;
    repeatTimer = 0;
    lastResult = -1;
}

// EVIDENCE: the root's setVisible. Was func_02090460.
void Menu::setNodesVisible(u8 visible) { root->setVisible(visible); }

// EVIDENCE: runs the tree one frame: the root's update, pad navigation with repeat (20 then 10 frames), and returns
//   the activated node's id (1000 the A button, 1001 B, ...; the screens' updateScreen / onOtherResult) or -1. Was func_020901f8.
s32 Menu::update() {
    s32 result = root->update();
    u8 held = 0;
    if (result != -1 && selected.ptr != 0) {
        if (result == -2) {
            result = -1;
            repeatKey = 0x20;
            held = padEnabled;
        } else if (result == -3) {
            result = -1;
            repeatKey = 0x10;
            held = padEnabled;
        } else if (result == -4) {
            result = -1;
            repeatKey = 0x40;
            held = padEnabled;
        } else if (result == -5) {
            result = -1;
            repeatKey = 0x80;
            held = padEnabled;
        }
        if (held != 0 && repeatTimer == 0) {
            repeatTimer = 21;
            selected->navigate(repeatKey);
        }
    }
    if (padEnabled != 0) {
        selected = root->getSelected();
    }
    if (selected.ptr != 0 && padEnabled != 0) {
        Input* in = inputDevice;
        if (repeatKey != 0) {
            if (in->isHeld(repeatKey) || held != 0) {
                if (--repeatTimer == 0) {
                    selected->navigate(repeatKey);
                    repeatTimer = 10;
                }
            } else {
                repeatKey = 0;
                repeatTimer = 0;
            }
        } else {
            UNK_KEY(0x40, upNode)
            UNK_KEY(0x80, downNode)
            UNK_KEY(0x20, leftNode)
            UNK_KEY(0x10, rightNode)
        }
    }
    if (result != -1) {
        if (lastResult != result) {
            repeatTimer = 20;
            lastResult = result;
        } else if (--repeatTimer == 0) {
            Unk_Ptr<MenuNode> node = findNode(result);
            node->activate();
            repeatTimer = 10;
        } else {
            result = -1;
        }
    } else {
        lastResult = -1;
    }
    return result;
}

// EVIDENCE: moves the nodes of visit masks 0x10000000/0x20000000 in from the left/right over time frames
//   (MoveBackVisitor). Was func_02090190.
void Menu::slideIn(int time) {
    {
        MoveBackVisitor visitor(-0xfffff, 0, time);
        root->visit(0x10000000, &visitor);
    }
    {
        MoveBackVisitor visitor(0x100000, 0, time);
        root->visit(0x20000000, &visitor);
    }
}

// EVIDENCE: moves them out to the left/right over time frames (MoveByVisitor). Was func_02090120.
void Menu::slideOut(int time) {
    root->finishMoves();
    {
        MoveByVisitor visitor(-0xfffff, 0, time);
        root->visit(0x10000000, &visitor);
    }
    {
        MoveByVisitor visitor(0x100000, 0, time);
        root->visit(0x20000000, &visitor);
    }
}

// EVIDENCE: puts them out at once (MoveByVisitor, time 0). Was func_020900b4.
void Menu::moveOut() {
    root->finishMoves();
    {
        MoveByVisitor visitor(0x100000, 0, 0);
        root->visit(0x10000000, &visitor);
    }
    {
        MoveByVisitor visitor(-0xfffff, 0, 0);
        root->visit(0x20000000, &visitor);
    }
}

// EVIDENCE: the root's selectById. Was func_020900a8.
bool Menu::selectNodeById(u32 id) { return root->selectById(id); }

// EVIDENCE: the root's selectDescendant. Was func_0209006c.
void Menu::selectNode(Unk_Ptr<MenuNode> node) { root->selectDescendant(node); }

// EVIDENCE: the root's findById. Was func_02090060.
Unk_Ptr<MenuNode> Menu::findNode(u32 id) { return root->findById(id); }

// EVIDENCE: sets padEnabled and the root's setInputEnabled. Was func_02090054.
void Menu::setPadEnabled(u8 padEnabled_) {
    padEnabled = padEnabled_;
    root->setInputEnabled(padEnabled_);
}

// EVIDENCE: sets upNode (id -4, no sound). Was func_0208fff8.
void Menu::setUpNode(const Unk_Ptr<MenuNode>& node) {
    upNode = node;
    node->id = -4;
    node->selectSound = Unk_02060e30_Name();
}

// EVIDENCE: sets downNode (id -5, no sound). Was func_0208ff9c.
void Menu::setDownNode(const Unk_Ptr<MenuNode>& node) {
    downNode = node;
    node->id = -5;
    node->selectSound = Unk_02060e30_Name();
}

// REVISIT: a stand-in nothing calls (the link drops it). It only asks for the two visitors' D1 copies here, so they come
// right after 0x0208fe88 (be8's at 0x0208ff74, then bcc's at 0x0208ff88: a function's copies come in the reverse of
// the order it needs them), where the ROM has them; without it they follow 0x020900b4 and 0x02090190, their first
// users. What the original had at this place is not known.
void func_visitors_standin() {
    { MoveByVisitor v(0, 0, 0); }
    { MoveBackVisitor v(0, 0, 0); }
}

// EVIDENCE: addToLayer on the tree's layer by mode (0 main, 1 sub, else spanning). Was func_0208fe88.
void Menu::putNodeOnLayer(Unk_Ptr<MenuNode> node) {
    if (mode == 0) {
        node->addToLayer(layer, 0, 0);
    } else if (mode == 1) {
        node->addToLayer(layer, 1, 0);
    } else {
        node->addToLayer(layer, 0, 1);
    }
}

