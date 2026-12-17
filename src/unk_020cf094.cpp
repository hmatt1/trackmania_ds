// 0x020cf094..0x020cf7e8 (.text), 0x020e4e98..0x020e4ef4 (.data): one translation unit, all ARM code.
//
// PlayerNameBacking, a particle system (ParticleSystem, src/unk_02077390.h) that draws one quad: overlay 2 creates it
// (0x0210e326, with a text and a polygon id) and calls updateFromPosition with a position (0x0210cac8). The quad's
// size and alpha follow the distance from the camera of layer 0 to that position; the constructor loads
// "network/font", but PlayerCar draws it with "hud/backing" (its element's texture). The
// functions come in the reverse of their order here, then the virtual base thunks.
// Names are placeholders except where the code shows what a thing is.
#include <nitro.h>

#include "unk_02077390.h"
#include "unk_0203df5c.h"
#include "unk_02046e5c.h"
#include "unk_0208a960.h"

#include <nitro/code32.h>

// ---- what the unit uses from elsewhere (dsd's names) ----

// REVISIT: the system settings object (src/unk_0207a998.cpp has the class); only the slot used here is declared.
struct OwnerInfoBase {
    virtual void vf0();
    virtual void vf1();
    virtual u32 getLanguage() = 0;
    virtual void setLanguage(u32 language) = 0;
    virtual u16* getNickname() = 0;
    virtual u8* getNicknameChars() = 0;
    virtual void getDate(u32* year, u32* month, u32* day) = 0;
    virtual void getTime(u32* hour, u32* minute, u32* second) = 0;
    virtual void toUpperCase(u8* str) = 0;  // upper-cases s in place
};
extern OwnerInfoBase* ownerInfo;

// ---- the unit ----

// EVIDENCE: PlayerCar makes it with PlayerNameText's text and draws it with "hud/backing" (visualParticleSetTexture)
//   at the same place: one quad as wide as the name, behind it (its nameBacking). Was Unk_020cf6a8.
struct PlayerNameBacking : ParticleSystem {
    u8 chars[12];  // EVIDENCE: as PlayerNameText's: the text (8-bit characters, nul-ended; ownerInfo's toUpperCase rewrites it). Was unk_14.
    fx32 scale;  // EVIDENCE: from the camera's distance (updateFromPosition); the quads' size. Was unk_20.
    u8 polygonId;  // EVIDENCE: the polygon id (G3_PolygonAttr), the constructor's second argument. Was unk_24.
    u8 alpha;  // EVIDENCE: the polygon alpha, 0 to 31, stepped by updateFromPosition; 0 hides it (isHidden). Was unk_25.
    u8 length;  // EVIDENCE: as PlayerNameText's: the text's length (stringLength). Was unk_26.

    PlayerNameBacking(const u8* text, u8 id);
    virtual ~PlayerNameBacking();
    virtual void update(u32 frame);
    virtual BOOL hasCustomDraw();
    virtual void draw(VecFx32* right, VecFx32* up);
    virtual BOOL isHidden();

    void updateFromPosition(VecFx32* pos);
};

PlayerNameBacking::PlayerNameBacking(const u8* text, u8 id) {
    polygonId = id;
    alpha = 0;
    length = stringLength((const char*)text);
    for (u8 i = 0; i < length; i++) {
        chars[i] = *text++;
    }
    chars[length] = 0;
    ownerInfo->toUpperCase(chars);
    graphicsManager->loadModel(NameId<GraphicsNames>("network/font"), 0);
}

PlayerNameBacking::~PlayerNameBacking() {}

// EVIDENCE: as PlayerNameText::updateFromPosition (playerCarUpdate calls both with the car's position). Was
//   func_020cf49c.
void PlayerNameBacking::updateFromPosition(VecFx32* pos) {
    fx32 distance = VEC_Distance((VecFx32*)&application->getLayer(0)->camera->matrix.m[3], pos);
    if (alpha != 0 && (distance > 0x37000 || distance < 0x4b33)) {
        alpha--;
    } else {
        alpha++;
    }
    if (alpha > 0x1f) {
        alpha = 0x1f;
    }
    if (distance > 0x37000) {
        distance = 0x37000;
    }
    scale = distance - 0x4b33;
    scale = FX_MUL(scale, 0x28f);
    scale += 0xff8;
    scale >>= 1;
}

void PlayerNameBacking::update(u32 frame) {}

// REVISIT: FX_MUL through an inline function: written as nested FX_MUL macros the second multiply comes out with
// its operands the other way round (smull lo, hi, w, t; the ROM has t, w and a new register for the low word).
inline fx32 Unk_020cf6a8_mul(fx32 a, fx32 b) {
    return FX_MUL(a, b);
}

void PlayerNameBacking::draw(VecFx32* right, VecFx32* up) {
    if (alpha == 0) {
        return;
    }
    G3_PolygonAttr(GX_LIGHTMASK_NONE, GX_POLYGONMODE_MODULATE, GX_CULL_NONE, polygonId, alpha, 0);
    G3_Begin(GX_BEGIN_QUADS);
    G3_Color(0x7fff);
    fx32 scale_ = scale;
    fx32 w = FX_MUL((fx32)(length / 2 * FX32_ONE + 0.5), FX_MUL(scale_, 0x1800));
    fx32 rx = Unk_020cf6a8_mul(Unk_020cf6a8_mul(right->x, 0x400), w);
    fx32 ry = Unk_020cf6a8_mul(Unk_020cf6a8_mul(right->y, 0x400), w);
    fx32 rz = Unk_020cf6a8_mul(Unk_020cf6a8_mul(right->z, 0x400), w);
    fx32 h = FX_MUL(scale_, 0x119a);
    fx32 ux = Unk_020cf6a8_mul(Unk_020cf6a8_mul(up->x, 0x400), h);
    fx32 uy = Unk_020cf6a8_mul(Unk_020cf6a8_mul(up->y, 0x400), h);
    fx32 uz = Unk_020cf6a8_mul(Unk_020cf6a8_mul(up->z, 0x400), h);
    G3_TexCoord(64 * FX32_ONE, 0);
    fx32 ax = (ux >> 1) - (rx >> 2);
    fx32 ay = (uy >> 1) - (ry >> 2);
    fx32 az = (uz >> 1) - (rz >> 2);
    fx32 bx = ax + rx;
    fx32 by = ay + ry;
    fx32 bz = az + rz;
    fx32 dx = ax - ux;
    fx32 dy = ay - uy;
    fx32 dz = az - uz;
    fx32 cx = bx - ux;
    fx32 cy = by - uy;
    fx32 cz = bz - uz;
    G3_Vtx(ax, ay + 0xc00, az);
    G3_TexCoord(0, 0);
    G3_Vtx(bx, by + 0xc00, bz);
    G3_TexCoord(0, 32 * FX32_ONE);
    G3_Vtx(cx, cy + 0xc00, cz);
    G3_TexCoord(64 * FX32_ONE, 32 * FX32_ONE);
    G3_Vtx(dx, dy + 0xc00, dz);
    G3_End();
}

BOOL PlayerNameBacking::hasCustomDraw() {
    return TRUE;
}

BOOL PlayerNameBacking::isHidden() {
    return alpha == 0;
}
