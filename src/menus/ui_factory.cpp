// 0x02090c14..0x020912f8 (.text), 0x020e1284..0x020e1300 (.data), 0x020ffc08 (.bss): one translation unit, Thumb.
//
// The font set behind uiFactory (UiFactory, src/menus/ui_nodes.h): its constructor (NitroMain calls it), the
// loader that reads five fonts from a script ("font20" to "font48": "resource", "height", "spaceWidth",
// "upperCaseOnly" and the "glyphs" table, a character and its width each), and the functions that make the texts'
// nodes from it; and three functions of a text's character (NodeSprite) that set its sprite from an entry.
// The object has the functions in the reverse of this file's order.
// The object has no -1 halfwords of src/resources/name_table.h's add (see there).
#define UNK_020069B8_NO_FUNC_02044DB4
#include "menus/ui_nodes.h"
#include "lua_ref.h"
#include "script_loader.h"

extern "C" void* poolAlloc(ObjectPool* pool, u32 size, u32 blockSize);
inline void* operator new(size_t size, ObjectPool& pool) {
    return poolAlloc(&pool, size, size);
}

static inline void setCell(Visual2dSprite* self, u16 cell) {
    self->animated = 0;
    self->cell = cell;
}

extern "C" {
// EVIDENCE: the one UiFactory (NitroMain makes it; uiSpriteTable loads it). Was data_020ffc08.
UiFactory* uiFactory;


// REVISIT: a stand-in for the order of the strings in the pool (the ROM's: the five font names, then "resource",
// "height", "spaceWidth", "upperCaseOnly", "glyphs"). The pointers below are defined in the order that gives the
// ROM's order of them in .data (the size sort's, with this array in the batch), which alone would put their strings
// in another order; this array, which nothing reads (the link drops it), has the strings first. What the original
// source had is not known.
static const char* s_strings_standin[10] = {"font20", "font28", "font32", "font40", "font48",
                                           "resource", "height", "spaceWidth", "upperCaseOnly", "glyphs"};

// EVIDENCE: the globals at 0x020e1284..0x020e12a8 point at (read from the ROM): 0x020e1284 "spaceWidth", 0x020e1288
//   "glyphs", 0x020e128c "height", 0x020e1290 "resource", 0x020e1294 "upperCaseOnly", 0x020e1298..
//   "font20".."font48"; loadFonts reads each font's keys with them. Were data_020e1298, data_020e128c, data_020e1284,
//   data_020e1294, data_020e1288, data_020e1290.
const char* fontNames[5] = {"font20", "font28", "font32", "font40", "font48"};
const char* heightKey = "height";
const char* spaceWidthKey = "spaceWidth";
const char* upperCaseOnlyKey = "upperCaseOnly";
const char* glyphsKey = "glyphs";
const char* resourceKey = "resource";
}

UiFactory::UiFactory() : spriteEntries(0), spriteEntryCount(0), soundsOn(1) {}

extern "C" {

// EVIDENCE: reads the five fonts (fontNames) of a script ("config/ui") into the factory, with the palette and the UI
//   sprite table. Was func_020910bc.
void loadFonts(UiFactory* self, const ScriptName& path, const SpriteNameId& paletteName, UiSpriteEntry* entries,
                   u32 count) {
    LuaScriptPtr obj = ScriptLoader::getInstance()->load(path);
    for (u32 i = 0; i < 5; i++) {
        LuaRef font = obj->getGlobal(fontNames[i]);
        SpriteNameId res(font.getString(resourceKey));
        fx32 height = font.getNumber(heightKey);
        fx32 space = font.getNumber(spaceWidthKey);
        bool upper = font.getBool(upperCaseOnlyKey);
        u8 widths[0x100];
        u8 cells[0x100];
        memset(widths, 0, sizeof(widths));
        memset(cells, 0xff, sizeof(cells));
        LuaRef glyphs = font.get(glyphsKey);
        u8 n = 0;
        for (LuaRef key = glyphs.first(); key.type != 0; key = glyphs.next(key)) {
            LuaRef glyph = glyphs.get(key);
            u8 ch = *glyph.getString(0);
            widths[ch] = glyph.getNumber(1) >> FX32_SHIFT;
            cells[ch] = n++;
        }
        self->fonts[i] = new Font(res, paletteName, height, space, upper, widths, cells);
    }
    self->paletteName = paletteName;
    self->spriteEntries = entries;
    self->spriteEntryCount = count;
}

// EVIDENCE: returns font fontIndex. Was func_020910a4.
Ptr<Font> getFont(UiFactory* self, int fontIndex) {
    return self->fonts[fontIndex];
}

// EVIDENCE: returns UI sprite table entry spriteIndex (entry 0 when out of range). Was func_02091090.
UiSpriteEntry* getSpriteEntry(UiFactory* self, u32 spriteIndex) {
    if (spriteIndex >= self->spriteEntryCount) {
        return self->spriteEntries;
    }
    return &self->spriteEntries[spriteIndex];
}

TextNode* makeText(UiFactory* self, const char* text, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);

// EVIDENCE: makeText of the string table's text of that name. Was func_02091010.
TextNode* makeTextByName(UiFactory* self, const char* name, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width) {
    TextTable* textTable_ = textTable;
    const char* text = textTableGetText(textTable_, textTableFindId(textTable_, name));
    return makeText(self, text, x, y, font, halign, valign, width);
}

// EVIDENCE: a new TextNode of a string with font i. Was func_02090fa4.
TextNode* makeText(UiFactory* self, const char* text, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width) {
    return new TextNode(text, x, y, getFont(self, font), halign, valign, width);
}

// EVIDENCE: a node of one sprite (resource, cell). Was func_02090f14.
MenuNode* makeSpriteNode(UiFactory* self, const SpriteNameId& res, int cell, const FxVec2& pos) {
    NodeSprite sprite;
    sprite.offset = FxVec2(0, 0);
    sprite.depth = 0;
    sprite.idleCell = cell;
    sprite.selectedCell = cell;
    sprite.pressedCell = cell;
    sprite.disabledCell = cell;
    sprite.animated = 0;
    sprite.cellsName = res;
    MenuNode* n = new MenuNode(pos.x, pos.y, 0, 0, -1);
    n->addSprite(sprite);
    n->unk_50 = 0;
    n->unk_51 = 0;
    return n;
}

// EVIDENCE: a node of a UI sprite table entry (its size, cells, the select/move sounds), not selectable. Was
//   func_02090e0c.
MenuNode* makeEntryNode(UiFactory* self, u32 kind, const FxVec2& pos) {
    UiSpriteEntry* spriteEntry = getSpriteEntry(self, kind);
    MenuNode* n = new MenuNode(pos.x, pos.y, (fx32)(0.5 + (double)(spriteEntry->width << FX32_SHIFT)),
                                       (fx32)(0.5 + (double)(spriteEntry->height << FX32_SHIFT)), -1);
    n->selectSound = self->selectSound;
    n->moveSound = self->moveSound;
    n->unk_50 = 0;
    n->unk_51 = 0;
    if (kind != 0) {
        NodeSprite sprite;
        sprite.offset = FxVec2(0, 0);
        sprite.depth = spriteEntry->depth;
        sprite.idleCell = spriteEntry->idleCell;
        sprite.selectedCell = spriteEntry->selectedCell;
        sprite.pressedCell = spriteEntry->pressedCell;
        sprite.disabledCell = spriteEntry->disabledCell;
        sprite.animated = spriteEntry->animated;
        sprite.cellsName = spriteEntry->cellsName;
        n->addSprite(sprite);
    }
    return n;
}

// EVIDENCE: makeEntryNode with an id and keys, selectable: the uiSpriteTable buttons (1000 with key A, 1001 with B,
//   ...). Was func_02090de8.
MenuNode* makeButton(UiFactory* self, u32 kind, u32 id, u32 keys, const FxVec2& pos) {
    MenuNode* n = makeEntryNode(self, kind, pos);
    n->keys = keys;
    n->id = id;
    n->unk_50 = 1;
    n->unk_51 = 1;
    return n;
}

// EVIDENCE: makeEntryNode with an id and keys, no sounds, not selectable. Was func_02090d94.
MenuNode* makeSilentButton(UiFactory* self, u32 kind, u32 id, u32 keys, const FxVec2& pos) {
    MenuNode* n = makeEntryNode(self, kind, pos);
    n->selectSound = SoundNameId();
    n->moveSound = SoundNameId();
    n->keys = keys;
    n->id = id;
    n->unk_50 = 0;
    n->unk_51 = 0;
    return n;
}

}  // extern "C"

static inline void setOtherCell(Visual2dSprite* self, u16 cell) {
    self->animated = 1;
    self->sequence = cell;
}

extern "C" {

// Makes the character's sprite.
// EVIDENCE: makes a NodeSprite's Visual2dSprite (cells, the factory's palette, its idle cell; the animation when
//   animated). Was func_02090cd4.
void createNodeSpriteVisual(NodeSprite* self) {
    self->sprite = new (spritePool) Visual2dSprite(self->cellsName, uiFactory->paletteName, 0, 0, self->idleCell);
    if (self->animated != 0) {
        Visual2dSprite* sprite = self->sprite;
        sprite->animationName = self->cellsName;
        sprite->hasAnimation = 1;
        setOtherCell(self->sprite, self->idleCell);
    }
    self->sprite->visible = self->idleCell != 0xff;
}

}  // extern "C"

extern "C" {

// Takes the entry's cells and depth; the sprite keeps showing the cell of the same state.
// EVIDENCE: takes a UI sprite table entry's cells, keeping the state shown. Was func_02090c38.
void setNodeSpriteEntry(NodeSprite* self, const UiSpriteEntry* entry) {
    self->depth = entry->depth;
    Visual2dSprite* sprite = self->sprite;
    if (sprite != 0) {
        u16 cur = sprite->cell;
        if (self->selectedCell == cur) {
            setCell(sprite, entry->selectedCell);
        } else if (self->pressedCell == cur) {
            setCell(sprite, entry->pressedCell);
        } else if (self->disabledCell == cur) {
            setCell(sprite, entry->disabledCell);
        } else {
            setCell(sprite, entry->idleCell);
        }
    }
    self->idleCell = entry->idleCell;
    self->selectedCell = entry->selectedCell;
    self->pressedCell = entry->pressedCell;
    self->disabledCell = entry->disabledCell;
    self->animated = entry->animated;
}

// EVIDENCE: sets all four cells and the sprite's to one cell. Was func_02090c14.
void setNodeSpriteCell(NodeSprite* self, u8 cell) {
    self->idleCell = cell;
    self->selectedCell = cell;
    self->pressedCell = cell;
    self->disabledCell = cell;
    Visual2dSprite* sprite = self->sprite;
    if (sprite != 0) {
        setCell(sprite, cell);
    }
}

}  // extern "C"

