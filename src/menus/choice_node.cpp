#include "menus/ui_nodes.h"

// In the next object (from 0x02090c14): 0x020910a4 gives font i of uiFactory, 0x02091090 entry i of a table of
// 16-byte entries (unk_04: a width), 0x02090de8 makes a node of a kind at a position with an id and keys.
extern "C" {
Unk_Ptr<Font> getFont(UiFactory* self, int fontIndex);
UiSpriteEntry* getSpriteEntry(UiFactory* self, u32 spriteIndex);
MenuNode* makeButton(UiFactory* self, int kind, u32 id, u32 keys, const Unk_Vec2& pos);
}

// NOTE: 0x0208f868 makes the counted pointer to the node from a text node's; it is defined here under the plain name
// the other units call (src/unk_020c4f64.cpp, src/unk_020c6010.cpp, ...). Its real form: see the REVISIT at
// Unk_ptrFrom in src/unk_0208a960.h.
// EVIDENCE: returns Unk_Ptr<MenuNode>(text); the screens pass a text node's pointer through it to addNode.
//   Was func_0208f868.
extern "C" Unk_Ptr<MenuNode> toNodePtr(TextNode* text) {
    return Unk_Ptr<MenuNode>(text);
}

// REVISIT: the line height read through an inline getter: its value then takes the last slot before the font (sp+64)
// as in the ROM; read directly it is slotted with the declared locals.
static inline fx32 Unk_0208f1e8_height(const Unk_Ptr<Font>& font) { return font->lineHeight; }

ChoiceNode::ChoiceNode(fx32 x, fx32 y, fx32 width, u32 id_, u32 count, bool compact, fx32 unused)
    : MenuNode(x, y, width, 0x20000, id_), choice(0), leftPressed(0), arrowHeld(0), wasSelected(0), disabledPalette(1) {
    choices.reserve(count);
    int leftKind;
    int rightKind;
    fx32 arrow;
    UiFactory* factory = uiFactory;
    unk_50 = 1;
    unk_51 = 1;
    moveSound = factory->moveSound;
    Unk_Ptr<Font> font = getFont(factory, 0);
    fx32 lineHeight = Unk_0208f1e8_height(font);
    s32 textX;
    Unk_Vec2 leftPos;
    Unk_Vec2 rightPos;
    if (compact) {
        size.y = 0xf000;
        arrow = (fx32)(0.5 + (double)(getSpriteEntry(factory, 20)->width << 12));
        textX = width / 2 - arrow;
        leftPos.x = -width / 2 + textX;
        leftPos.y = 0x4000;
        rightPos.x = textX * 2;
        rightPos.y = 0x4000;
        leftKind = 19;
        rightKind = 20;
        label = new TextNode("", textX, lineHeight, font.ptr, 1, 0, width);
        valueText = new TextNode("", textX, lineHeight, font.ptr, 1, 0, width);
        size.x -= arrow * 2;
    } else {
        // REVISIT: the else branch's arrow as a local of its own: it then keeps the early slot (sp+28), before the
        // temporaries, as in the ROM; one `arrow` for both branches is slotted after them.
        fx32 arrowB = (fx32)(0.5 + (double)(getSpriteEntry(factory, 20)->width << 12));
        textX = width / 2 - arrowB;
        leftPos.x = -width / 2 + textX;
        leftPos.y = 0xa000;
        rightPos.x = textX * 2;
        rightPos.y = 0xa000;
        leftKind = 19;
        rightKind = 20;
        label = new TextNode("", textX, lineHeight, font.ptr, 1, 0, width);
        valueText = new TextNode("", textX, lineHeight * 2, font.ptr, 1, 0, width);
        size.x -= arrowB * 2;
    }
    pos.x -= textX;
    addChild(toNodePtr(label.ptr));
    addChild(toNodePtr(valueText.ptr));
    leftArrow = makeButton(factory, leftKind, 1008, 0, leftPos);
    leftArrow->unk_50 = 0;
    leftArrow->unk_51 = 0;
    leftArrow->visitMask = 0x10000000;
    leftArrow->selectSound = factory->moveSound;
    leftArrow->moveSound = Unk_02060e30_Name();
    addChild(leftArrow);
    rightArrow = makeButton(factory, rightKind, 1009, 0, rightPos);
    rightArrow->unk_50 = 0;
    rightArrow->unk_51 = 0;
    rightArrow->visitMask = 0x20000000;
    rightArrow->selectSound = factory->moveSound;
    rightArrow->moveSound = Unk_02060e30_Name();
    addChild(rightArrow);
}

ChoiceNode::~ChoiceNode() {
    for (std::vector<ChoiceEntry>::iterator it = choices.begin(); it != choices.end(); it++) {
        if (it->isTextId == 0) {
            delete[] (char*)it->text;
        }
    }
}

// EVIDENCE: setTextByName of label. Was func_0208f024.
void ChoiceNode::setLabelByName(const char* name) { label->setTextByName(name); }

// EVIDENCE: adds a string table text by its name (textTableFindId). Was func_0208ef8c.
void ChoiceNode::addChoiceByName(const char* name) {
    ChoiceEntry entry;
    entry.isTextId = 1;
    entry.text = textTableFindId(textTable, name);
    choices.push_back(entry);
    if (choices.size() == 1) {
        valueText->setTextByName(name);
    }
}

// EVIDENCE: adds a copy of the string. Was func_0208eeec.
void ChoiceNode::addChoice(const char* text) {
    u32 len = stringLength(text);
    ChoiceEntry entry;
    entry.isTextId = 0;
    char* textCopy = new char[len + 1];
    entry.text = (u32)textCopy;
    copyString(textCopy, text);
    choices.push_back(entry);
    if (choices.size() == 1) {
        valueText->setText(text);
    }
}

s32 ChoiceNode::update() {
    wasSelected = state == 1;
    s32 result = MenuNode::update();
    if (inputEnabled == 0) {
        leftArrow->setVisible(0);
        rightArrow->setVisible(0);
        return result;
    }
    s32 touched = result;
    Unk_Ptr<MenuNode> selected = getSelected();
    bool active = true;
    bool onAny = true;
    bool onThis = true;
    if (selected.get() != this && selected.get() != leftArrow.ptr) {
        onThis = false;
    }
    if (!onThis && selected.get() != rightArrow.ptr) {
        onAny = false;
    }
    if (!onAny && result != (s32)id) {
        active = false;
    }
    if (result == 1008) {
        if (arrowHeld == 0 && choices.size() != 0) {
            if (choice == 0) {
                choice = choices.size() - 1;
            } else {
                choice = choice - 1;
            }
            show();
            leftArrow->activate();
        }
        leftPressed = 1;
        leftArrow->showPressedCells();
        active = true;
        arrowHeld = 1;
        result = id;
    } else if (result == 1009) {
        if (arrowHeld == 0 && choices.size() != 0) {
            if (choice == choices.size() - 1) {
                choice = 0;
            } else {
                choice = choice + 1;
            }
            show();
            rightArrow->activate();
        }
        leftPressed = 0;
        rightArrow->showPressedCells();
        active = true;
        arrowHeld = 1;
        result = id;
    } else {
        if (arrowHeld != 0) {
            active = true;
            selectDescendant(Unk_Ptr<MenuNode>(this));
            arrowHeld = 0;
        }
        leftPressed = 0;
    }
    if (active) {
        Input* in = inputDevice;
        if (in->isHeld(0x20)) {
            leftArrow->showPressedCells();
        } else if (touched != 1008) {
            leftArrow->showIdleCells();
        }
        if (in->isHeld(0x10)) {
            rightArrow->showPressedCells();
        } else if (touched != 1009) {
            rightArrow->showIdleCells();
        }
        leftArrow->setVisible(1);
        rightArrow->setVisible(1);
    } else {
        leftArrow->setVisible(0);
        rightArrow->setVisible(0);
    }
    return result;
}

void ChoiceNode::navigate(u32 key) {
    if (inputEnabled != 0 && key == 0x20) {
        if (choices.size() == 0) {
            return;
        }
        if (choice == 0) {
            choice = choices.size() - 1;
        } else {
            choice = choice - 1;
        }
        show();
        leftArrow->activate();
    } else if (inputEnabled != 0 && key == 0x10) {
        if (choices.size() == 0) {
            return;
        }
        if (choice == choices.size() - 1) {
            choice = 0;
        } else {
            choice = choice + 1;
        }
        show();
        rightArrow->activate();
    } else {
        MenuNode::navigate(key);
    }
}

void ChoiceNode::activate() {
    MenuNode::activate();
    // REVISIT: the ROM tests wasSelected after the call and does nothing either way.
    if (wasSelected != 0) {
        return;
    }
}

// EVIDENCE: sets choice and shows it. Was func_0208ea54.
void ChoiceNode::setChoice(u32 choice_) {
    choice = choice_;
    show();
}

void ChoiceNode::setDisabled(bool disabled, u8 disabledPalette_) {
    u8 enabled = disabled == 0;
    setInputEnabled(enabled);
    unk_50 = enabled;
    unk_51 = enabled;
    if (!disabled) {
        disabledPalette_ = 0;
    }
    disabledPalette = disabledPalette_;
    label->setPaletteOffset(disabledPalette);
    valueText->setPaletteOffset(disabledPalette);
}

// EVIDENCE: setVisible(0) on both arrows. Was func_0208e9e0.
void ChoiceNode::hideArrows(int unused) {
    leftArrow->setVisible(0);
    rightArrow->setVisible(0);
}

