// 0x0209f8cc..0x020a0350 (.text), 0x020e1dd0..0x020e1e68 (.data): one translation unit, all ARM code.
//
// PlayerNameText, a particle system (ParticleSystem, src/unk_02077390.h) that draws a text, one quad for each
// character, centred on a position and facing the camera. It is the twin of PlayerNameBacking (src/unk_020cf094.cpp),
// which draws the same kind of text as one quad: the same members, constructor and updateFromPosition (the alpha and
// the size from the distance between the camera of view 0 and a position), and only draw differs. The texture is
// "network/font", 16 by 16 characters of 16 texels. As the first object in link order with a class whose virtual
// base is at 40, it has the link's copy of the construction vtable _ZTV14ParticleSystem__10RefCounted_at_40.
// The functions come in the reverse of their order here, then the virtual base thunks.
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

// EVIDENCE: PlayerCar makes it in a network race for another player's car with the player's name
//   (networkGame->getPlayerName) and draws it with "network/font", one quad a character, over the car (its
//   nameText). Was Unk_020a0210.
struct PlayerNameText : ParticleSystem {
    u8 chars[12];  // EVIDENCE: the text (8-bit characters, nul-ended; ownerInfo's toUpperCase rewrites it). Was unk_14.
    fx32 scale;  // EVIDENCE: from the camera's distance (updateFromPosition); the quads' size. Was unk_20.
    u8 polygonId;  // EVIDENCE: the polygon id (G3_PolygonAttr), the constructor's second argument. Was unk_24.
    u8 alpha;  // EVIDENCE: the polygon alpha, 0 to 31, stepped by updateFromPosition; 0 hides it (isHidden). Was unk_25.
    u8 length;  // EVIDENCE: the text's length (stringLength). Was unk_26.

    PlayerNameText(const u8* text, u8 id);
    virtual ~PlayerNameText();
    virtual void update(u32 frame);
    virtual BOOL hasCustomDraw();
    virtual void draw(VecFx32* right, VecFx32* up);
    virtual BOOL isHidden();

    void updateFromPosition(VecFx32* pos);
};

PlayerNameText::PlayerNameText(const u8* text, u8 id) {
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

PlayerNameText::~PlayerNameText() {}

// EVIDENCE: PlayerCar's update (playerCarUpdate) calls it with the car's position: alpha and scale follow the
//   distance from the camera to it. Was func_020a0004.
void PlayerNameText::updateFromPosition(VecFx32* pos) {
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

void PlayerNameText::update(u32 frame) {}

// REVISIT: FX_MUL through an inline function: written as nested FX_MUL macros the second multiply comes out with
// its operands the other way round (smull lo, hi, w, t; the ROM has t, w and a new register for the low word).
inline fx32 Unk_020a0210_mul(fx32 a, fx32 b) {
    return FX_MUL(a, b);
}

void PlayerNameText::draw(VecFx32* right, VecFx32* up) {
    if (alpha == 0) {
        return;
    }
    // REVISIT: the locals are declared first and in this order because the order decides the registers and the
    // stack slots: i before everything (r3, where it is also the high word of the 64-bit 0x8cd), the steps before
    // the corners, and p and s0 before the corners (sp+0 and sp+4).
    int i;
    fx32 s;
    fx32 rx, ry, rz;
    fx32 ux, uy, uz;
    fx32 gx, gy, gz;
    u8* p;
    fx32 s0;
    fx32 ax, ay, az;
    fx32 bx, by, bz;
    fx32 cx, cy, cz;
    fx32 dx, dy, dz;
    int n;
    fx32 hx, hy, hz;
    int c;
    fx32 t0;
    G3_PolygonAttr(GX_LIGHTMASK_NONE, GX_POLYGONMODE_MODULATE, GX_CULL_NONE, polygonId, alpha, 0);
    G3_Begin(GX_BEGIN_QUADS);
    G3_Color(0x7fff);
    s = scale;
    rx = Unk_020a0210_mul(Unk_020a0210_mul(right->x, 0x400), s);
    ry = Unk_020a0210_mul(Unk_020a0210_mul(right->y, 0x400), s);
    rz = Unk_020a0210_mul(Unk_020a0210_mul(right->z, 0x400), s);
    ux = Unk_020a0210_mul(Unk_020a0210_mul(up->x, 0x400), s);
    uy = Unk_020a0210_mul(Unk_020a0210_mul(up->y, 0x400), s);
    uz = Unk_020a0210_mul(Unk_020a0210_mul(up->z, 0x400), s);
    ax = (ux >> 1) - (rx >> 1);
    ay = (uy >> 1) - (ry >> 1);
    az = (uz >> 1) - (rz >> 1);
    bx = ax + rx;
    by = ay + ry;
    bz = az + rz;
    cx = bx - ux;
    cy = by - uy;
    cz = bz - uz;
    dx = ax - ux;
    dy = ay - uy;
    dz = az - uz;
    ay += 0xc00;
    by += 0xc00;
    cy += 0xc00;
    dy += 0xc00;
    // The step from one character to the next. REVISIT: 0x8cd is unsigned: the ROM multiplies 64 by 64 bits
    // (umull and two mla) where a signed constant gives smull.
    gx = FX_MUL(rx, 0x8cdu);
    gy = FX_MUL(ry, 0x8cdu);
    gz = FX_MUL(rz, 0x8cdu);
    n = length / 2;
    for (i = 0; i < n; i++) {
        ax += gx;
        ay += gy;
        az += gz;
        bx += gx;
        by += gy;
        bz += gz;
        cx += gx;
        cy += gy;
        cz += gz;
        dx += gx;
        dy += gy;
        dz += gz;
    }
    // Half a step more: the text is centred on the position.
    hz = FX_MUL(gz, 0x800);
    hy = FX_MUL(gy, 0x800);
    hx = FX_MUL(gx, 0x800);
    ax += hx;
    ay += hy;
    az += hz;
    bx += hx;
    by += hy;
    bz += hz;
    cx += hx;
    cy += hy;
    cz += hz;
    dx += hx;
    dy += hy;
    dz += hz;
    for (p = chars; *p != 0; p++) {
        c = *p;
        s0 = (fx32)(0.5 + (s8)(c % 16) * FX32_ONE) << 4;
        t0 = (fx32)(0.5 + (s8)(c >> 4) * FX32_ONE) << 4;
        G3_TexCoord(s0 + 16 * FX32_ONE, t0);
        G3_Vtx(ax, ay, az);
        G3_TexCoord(s0, t0);
        G3_Vtx(bx, by, bz);
        G3_TexCoord(s0, t0 + 16 * FX32_ONE);
        G3_Vtx(cx, cy, cz);
        G3_TexCoord(s0 + 16 * FX32_ONE, t0 + 16 * FX32_ONE);
        G3_Vtx(dx, dy, dz);
        ax -= gx;
        ay -= gy;
        az -= gz;
        bx -= gx;
        by -= gy;
        bz -= gz;
        cx -= gx;
        cy -= gy;
        cz -= gz;
        dx -= gx;
        dy -= gy;
        dz -= gz;
    }
    G3_End();
}

BOOL PlayerNameText::hasCustomDraw() {
    return TRUE;
}

BOOL PlayerNameText::isHidden() {
    return alpha == 0;
}
