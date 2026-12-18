#include "menus/ui_nodes.h"

TextNode::TextNode(const char* text, fx32 x, fx32 y, const Unk_Ptr<Font>& font_, s32 halign_,
                           s32 valign_, fx32 width)
    : MenuNode(x, y, 0, 0, -1), font(font_), halign(halign_), valign(valign_), wrapWidth(width) {
    unk_50 = 0;
    unk_51 = 0;
    Unk_Size size_;
    layoutText(&size_, font_.ptr, text, sprites, 0, 0, halign_, valign_, width);
    this->size = Unk_Size(size_.x, size_.y);
}

// EVIDENCE: setText of the string table's text of that name (textTableFindId, textTableGetText). Was func_0208fd64.
void TextNode::setTextByName(const char* name) {
    TextTable* textTable_ = textTable;
    setText(textTableGetText(textTable_, textTableFindId(textTable_, name)));
}

// EVIDENCE: lays the string out again (layoutText) and puts the sprites back on the layer. Was func_0208fbfc.
void TextNode::setText(const char* text) {
    RefPtr<Layer> layer_ = this->layer;
    Unk_Size size_;
    if (layer_.ptr != 0) {
        removeFromLayer(layer_);
    }
    layoutText(&size_, font.ptr, text, sprites, 0, 0, halign, valign, wrapWidth);
    this->size = Unk_Size(size_.x, size_.y);
    s32 depth_ = 0;
    for (MenuNode* parent_ = parent; parent_ != 0; parent_ = parent_->parent) {
        depth_ += parent_->depth;
    }
    s8 old = this->depth;
    this->depth = old + (5 - depth_);
    if (layer_.ptr != 0) {
        addToLayer(layer_, screen, spansScreens);
        visible = visible == 0;
        setVisible(visible == 0);
    }
    this->depth = old;
}

