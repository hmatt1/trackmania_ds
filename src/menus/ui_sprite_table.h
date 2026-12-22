// The UI sprite table (uiSpriteTable, src/menus/ui_sprite_table.cpp) and the C functions there that make texts and
// buttons at fixed places: a subtitle, a text in the biggest font that fits, the buttons of the pad's keys
// (makeButton's kinds, at the corners) and the on-screen keyboard. Light: the classes are only named here.
#ifndef UI_SPRITE_TABLE_H
#define UI_SPRITE_TABLE_H

#include <nitro/types.h>

struct UiSpriteTable;
struct MenuNode;
struct TextNode;
struct OnScreenKeyboard;

extern "C" {
extern UiSpriteTable* uiSpriteTable;

OnScreenKeyboard* makeKeyboard(UiSpriteTable* self, s32 language);
TextNode* makeSubtitle(UiSpriteTable* self, const char* text_);
TextNode* makeSubtitleByName(UiSpriteTable* self, const char* name);
TextNode* makeFittedText(UiSpriteTable* self, const char* text_);
TextNode* makeFittedTextByName(UiSpriteTable* self, const char* name);
// The buttons: id 1000.. with the key's mask (A 1000, B 1001, R 1005, L 1004, up 1006, down 1007).
MenuNode* makeDownButton(UiSpriteTable* self, u32 kind);
MenuNode* makeUpButton(UiSpriteTable* self, u32 kind);
MenuNode* makeRButton(UiSpriteTable* self, u32 kind);
MenuNode* makeLButton(UiSpriteTable* self, u32 kind);
MenuNode* makeBButton(UiSpriteTable* self, u32 kind);
MenuNode* makeAButton(UiSpriteTable* self, u32 kind);
}

#endif
