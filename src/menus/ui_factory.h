// The UI factory's C functions (uiFactory, src/menus/ui_factory.cpp): the texts' and buttons' nodes made from its
// fonts and UI sprite table, and the node sprites' setters. Light: the classes are only named here (src/menus/ui_nodes.h
// has them, and includes this file).
#ifndef UI_FACTORY_H
#define UI_FACTORY_H

#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "menus/ui_ptr.h"

struct UiFactory;
struct UiSpriteEntry;
struct MenuNode;
struct TextNode;
struct Font;
struct NodeSprite;
struct FxVec2;
struct SpriteNames;
struct ScriptNames;
template <class T>
struct NameId;

extern "C" {
extern UiFactory* uiFactory;

// halign/valign: 0 left/top, 1 centre, 2 right/bottom (layoutText); width: where the text wraps.
TextNode* makeText(UiFactory* self, const char* text, fx32 x, fx32 y, int font, s32 halign, s32 valign, fx32 width);
TextNode* makeTextByName(UiFactory* self, const char* name, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                         fx32 width);
MenuNode* makeEntryNode(UiFactory* self, u32 kind, const FxVec2& pos);
MenuNode* makeButton(UiFactory* self, u32 kind, u32 id, u32 keys, const FxVec2& pos);
MenuNode* makeSilentButton(UiFactory* self, u32 kind, u32 id, u32 keys, const FxVec2& pos);
MenuNode* makeSpriteNode(UiFactory* self, const NameId<SpriteNames>& res, int cell, const FxVec2& pos);
Ptr<Font> getFont(UiFactory* self, int fontIndex);
UiSpriteEntry* getSpriteEntry(UiFactory* self, u32 spriteIndex);
void setNodeSpriteCell(NodeSprite* self, u8 cell);
void setNodeSpriteEntry(NodeSprite* self, const UiSpriteEntry* entry);
void createNodeSpriteVisual(NodeSprite* self);
// path: the script with the fonts ("config/ui"); paletteName: the node sprites' palette ("fonts/cell/font").
void loadFonts(UiFactory* self, const NameId<ScriptNames>& path, const NameId<SpriteNames>& paletteName,
               UiSpriteEntry* entries, u32 count);
}

#endif
