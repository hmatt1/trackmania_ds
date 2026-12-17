#include "unk_0208a960.h"

TextNode::TextNode(const char* s, fx32 x, fx32 y, const Unk_Ptr<Font>& font, s32 halign,
                           s32 valign, fx32 width)
    : MenuNode(x, y, 0, 0, -1), font(font), halign(halign), valign(valign), wrapWidth(width) {
    unk_50 = 0;
    unk_51 = 0;
    Unk_Size size;
    layoutText(&size, font.ptr, s, sprites, 0, 0, halign, valign, width);
    this->size = Unk_Size(size.x, size.y);
}

// EVIDENCE: setText of the string table's text of that name (textTableFindId, textTableGetText). Was func_0208fd64.
void TextNode::setTextByName(const char* name) {
    TextTable* t = textTable;
    setText(textTableGetText(t, textTableFindId(t, name)));
}

// EVIDENCE: lays the string out again (layoutText) and puts the sprites back on the layer. Was func_0208fbfc.
void TextNode::setText(const char* s) {
    Unk_0203fb84_T<Layer> layer = this->layer;
    Unk_Size size;
    if (layer.ptr != 0) {
        removeFromLayer(layer);
    }
    layoutText(&size, font.ptr, s, sprites, 0, 0, halign, valign, wrapWidth);
    this->size = Unk_Size(size.x, size.y);
    s32 depth = 0;
    for (MenuNode* p = parent; p != 0; p = p->parent) {
        depth += p->depth;
    }
    s8 old = this->depth;
    this->depth = old + (5 - depth);
    if (layer.ptr != 0) {
        addToLayer(layer, screen, spansScreens);
        visible = visible == 0;
        setVisible(visible == 0);
    }
    this->depth = old;
}
