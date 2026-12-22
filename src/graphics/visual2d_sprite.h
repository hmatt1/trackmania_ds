// Visual2dSprite: the layer elements of type 2 (0x58 bytes, from the pool spritePool, which src/graphics/visual2d_sprite.cpp
// names "elVisual2dSprite" and makes room for 0x1d6 of): the objects the graphics manager draws
// (GraphicsManager::loadingSprites, set by setLoadingSprites) and Application::showLoadingScreen shows. Counted (0x020ce538 keeps one in a
// counted pointer). src/graphics/visual2d_sprite.cpp has its constructors and destructors; src/core/application.cpp has
// setPaletteName, setCharsName and setCellsName; src/graphics/graphics_manager.h has getContext, which needs the graphics manager's classes.
#ifndef UNK_02070894_H
#define UNK_02070894_H

#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "ref_counted.h"
#include "name_table.h"
#include "visual.h"

struct Visual2dSpriteContextFast;

extern "C" ObjectPool spritePool;

// EVIDENCE: the class of the pool spritePool, which src/graphics/visual2d_sprite.cpp makes with the name "elVisual2dSprite" (pool
//   names are the pooled class's name: "elVisual3d", "dsVisual3dContext", ...); a layer element of type 2 (the
//   constructors set unk_04 = 2) drawn as a 2D sprite by Visual2dSpriteContextFast (drawSprite: OAM entries from its
//   cell or animation). Was Unk_02070894.
struct Visual2dSprite : Visual {
    typedef NameId<SpriteNames> H;

    H cellsName;  // EVIDENCE: SpriteCellTable name loadCells reads when hasCells ("cells"). Was unk_14.
    H paletteName;  // EVIDENCE: SpritePaletteTable name loadPalette reads when hasPalette ("palette"). Was unk_18.
    H charsName;  // EVIDENCE: SpriteCharTable name loadChars reads when hasChars ("char"). Was unk_1C.
    H animationName;  // EVIDENCE: SpriteAnimTable name loadAnimation reads when hasAnimation ("animation"). Was unk_20.
    fx32 scaleX;  // EVIDENCE: fx32, 1.0 by default; multiplies the cell's bounding box and is inverted into the OBJ affine matrix (drawCell). Was unk_24.
    fx32 scaleY;  // EVIDENCE: as scaleX, vertical. Was unk_28.
    s32 x;  // EVIDENCE: fx32 screen x: the OAM x is x >> 12 plus each OBJ's (drawCell). Was unk_2C.
    s32 y;  // EVIDENCE: fx32 screen y, as x. Was unk_30.
    u16 rotation;  // EVIDENCE: the FX_SinIdx/FX_CosIdx angle of the OBJ affine matrix (drawCell). Was unk_34.
    s32 width;  // EVIDENCE: scaleX * the cell's bounding-box width, set when a cell is shown. Was unk_38.
    s32 height;  // EVIDENCE: scaleY * its height, as width. Was unk_3C.
    u16 cellCount;  // EVIDENCE: numCells of the cell bank, set by the context's constructor. Was unk_40.
    u16 sequence;  // EVIDENCE: the animation sequence drawAnimation plays (NNS_G2dGetAnimSequenceByIdx), 0xffff none. Was unk_42.
    u16 unk_44;
    u16 cell;  // EVIDENCE: the cell index drawCell shows (NNS_G2dGetCellDataByIdx), 0xffff none. Was unk_46.
    u8 unk_48[2];
    u8 depth : 8;  // the order the graphics manager sorts them in  // EVIDENCE: bits 6-7 are the OAM priority (drawCell); MenuNode::addToLayer sets it to the node depth less the sprite's. Was unk_4A.
    u8 flip : 8;  // EVIDENCE: bit 0 flips the OBJs horizontally, bit 1 vertically (attr1 0x1000/0x2000, drawCell). Was unk_4B.
    u8 screen : 8;  // EVIDENCE: 0 main, 1 sub: picks oamBufferMain/oamBufferSub and the VRAM; MenuNode::updatePositions sets 1 below y 192. Was unk_4C.
    u8 paletteOffset : 8;  // EVIDENCE: added to each OBJ's palette number (drawCell). Was unk_4D.
    u8 hasCells : 1;  // bit fields are allocated from bit 0 up  // EVIDENCE: loadCells loads cellsName only when set. Was unk_4E_0.
    u8 hasPalette : 1;  // EVIDENCE: loadPalette, as hasCells. Was unk_4E_1.
    u8 hasChars : 1;  // EVIDENCE: loadChars, as hasCells. Was unk_4E_2.
    u8 hasAnimation : 1;  // EVIDENCE: loadAnimation, as hasCells. Was unk_4E_3.
    u8 unk_4E_4 : 1;
    u8 unk_4E_5 : 1;
    u8 animated : 1;  // EVIDENCE: drawSprite calls drawAnimation when set, drawCell otherwise; setCell clears it. Was unk_4E_6.
    u8 restartAnimation : 1;  // EVIDENCE: drawAnimation sets frame 0 and clears it. Was unk_4E_7.

    Visual2dSprite();
    Visual2dSprite(const H& spriteName, const H& paletteName_, int screen_, u8 depth_, int cell_);
    virtual ~Visual2dSprite();
    void setPaletteName(const H& paletteName_);
    void setCharsName(const H& charsName_);
    void setCellsName(const H& cellsName_);
    // EVIDENCE: returns depth (the graphics manager sorts its sprites by it). Was getUnk4A.
    int getDepth() const { return depth; }
    // REVISIT: inline setters, from the order of the stores in src/hud/split_time_display.cpp (the values are read before the
    // object is); their real form is not known.
    // EVIDENCE: sets x and y. Was setUnk2C.
    void setPos(s32 x_, s32 y_) {
        x = x_;
        y = y_;
    }
    // EVIDENCE: sets cell and clears animated (a still cell). Was setUnk46.
    void setCell(u16 cell_) {
        animated = 0;
        cell = cell_;
    }
    // EVIDENCE: makes (once) the Visual2dSpriteContextFast that draws this sprite (src/graphics/graphics_manager.h). Was getUnk0C.
    Visual2dSpriteContextFast* getContext();

    static void operator delete(void* p, size_t size) { poolFree(&spritePool, p, size, size); }
};

#endif
