// 0x020a5320..0x020a6050 (.text), 0x020e1f24..0x020e1f48 (.data, the string pool): Unk_020a58ac's own functions
// (src/unk_020a58ac.h), ARM.
//
// REVISIT: probably the end of one translation unit with the functions 0x020a0350..0x020a5320 (which work on the same
// object): its string pool continues the "SURFACE_*" strings without a gap, and 0x020a5ca4, which only those
// functions call, sits among this object's template copies. Linked as an object of its own until they are
// decompiled.
//
// The constructor clears the fields, reserves room for four hits in each of the 16 hit lists, sets unk_3FA or unk_3FB
// when the id is "desert" or "rally", then calls func_020a2e18 and seeds the generator with 0. func_020a5528 resets
// most fields; func_020a5320 is the per-frame step. The functions come in the reverse of their order here, then the
// copies of std::vector's templates.
#include <nitro.h>

// The object has no data of src/unk_020069b8.h's func_02044db4.
#define UNK_020069B8_NO_FUNC_02044DB4
#include "unk_020a58ac.h"

#include <nitro/code32.h>

// REVISIT: a stand-in nothing calls (the link leaves it out): it makes the copy of operator* (0x020a5ca4) that the
// functions 0x020a0350..0x020a5320 call, which would make it themselves once they are in this file.
void func_020a5ca4_standin(Unk_020738a0_Vec* d, fx32 s, const Unk_020738a0_Vec& v) {
    *d = s * v;
}

Unk_020a58ac::Unk_020a58ac(const Unk_020069b8& id)
    : unk_030(0), unk_034(0), unk_038(0), unk_040(0), unk_044(0), unk_050(0), unk_054(FX32_ONE), unk_058(0),
      unk_05C(0), unk_060(0), unk_064(0), unk_068(0), unk_06C(0), unk_070(0), unk_074(0), unk_07C(0), unk_080(0),
      unk_084(0), unk_088(0), unk_08C(0), unk_090(0), unk_094(0), unk_098(0), unk_09C(0), unk_0A0(0), unk_0A4(0),
      unk_0A8(0), unk_0AC(0), unk_0B0(0), unk_0B4(0), unk_0B8(0), unk_0BC(0), unk_0C0(0), unk_0C4(0), unk_0C8(0),
      unk_0CC(0), unk_0D0(0), unk_104(0), unk_10C(0), unk_110(0), unk_114(0), unk_118(0), unk_11C(0), unk_120(0),
      unk_124(0), unk_128(0), unk_12C(0), unk_130(0), unk_134(0), unk_138(0), unk_13C(0), unk_140(1), unk_144(0),
      unk_148(0), unk_14C(0), unk_150(0), unk_218(FX32_ONE), unk_21C(FX32_ONE), unk_220(0), unk_224(0), unk_228(0),
      unk_22C(0), unk_230(0), unk_234(0), unk_238(0), unk_23C(0), unk_240(0), unk_250(0), unk_254(0), unk_258(0),
      unk_25C(0), unk_260(0), unk_264(0), unk_268(0), unk_26C(0), unk_270(0), unk_274(0), unk_278(0), unk_27C(0),
      unk_280(0), unk_284(0), unk_288(0), unk_28C(0), unk_290(0), unk_294(0), unk_2C8(0), unk_2CC(0), unk_2E0(0),
      unk_2E4(0), unk_2E8(0), unk_2EC(0), unk_2F0(0), unk_2F4(0), unk_2F8(0), unk_2FC(0), unk_300(0), unk_304(0),
      unk_308(0), unk_30C(0), unk_310(0), unk_314(1), unk_315(1), unk_318(id), unk_31C(0), unk_320(0),
      unk_324(-0x1fff), unk_328(FX32_ONE), unk_32C(0), unk_368(0), unk_369(0), unk_36A(0), unk_36B(0), unk_36C(0),
      unk_3AC(0), unk_3B0(0x10), unk_3B4(0x5666), unk_3B8(0x3666), unk_3BC(0x3800), unk_3C0(0x800), unk_3C4(0),
      unk_3C8(0), unk_3CC(0), unk_3D4(0), unk_3EC(0), unk_3F0(0), unk_3F8(0), unk_3F9(0), unk_3FA(0), unk_3FB(0) {
    for (int i = 0; i < 8; i++) {
        unk_154[i].reserve(4);
        unk_1B4[i].reserve(4);
    }
    if (id == Unk_020069b8("desert")) {
        unk_3FA = 1;
    } else if (id == Unk_020069b8("rally")) {
        unk_3FB = 1;
    }
    func_020a2e18(id);
    unk_2CC.func_0205d388(0);
}

Unk_020a58ac::~Unk_020a58ac() {
    delete unk_308;
    unk_308 = 0;
    for (int i = 0; i < (int)unk_244.size(); i++) {
        delete unk_244[i];
    }
    unk_244.clear();
}

void Unk_020a58ac::func_020a5528() {
    MTX_Identity43((MtxFx43*)&unk_0D4);
    MI_CpuCopyFast(&unk_0D4, &unk_298, sizeof(Unk_020a58ac_Mtx));
    unk_280 = 0;
    unk_104 = 0;
    unk_105 = 0;
    unk_10C = 0;
    unk_110 = 0;
    unk_114 = 0;
    unk_118 = 0;
    unk_11C = 0;
    unk_120 = 0;
    unk_124 = 0;
    unk_128 = 0;
    unk_12C = 0;
    unk_130 = 0;
    unk_134 = 0;
    unk_138 = 0;
    unk_13C = 0;
    unk_140 = 1;
    unk_144 = 0;
    unk_148 = 0;
    unk_14C = 0;
    unk_150 = 0;
    for (int i = 0; i < 4; i++) {
        unk_106[i] = 0;
    }
    unk_220 = 0;
    unk_224 = 0;
    unk_228 = 0;
    unk_22C = 0;
    unk_230 = 0;
    unk_264 = 0;
    unk_268 = 0;
    unk_26C = 0;
    unk_270 = 0;
    unk_278 = 0;
    unk_27C = 0;
    unk_284 = 0;
    unk_288 = 0;
    unk_28C = 0;
    unk_290 = 0;
    unk_294 = 0;
    unk_2E4 = 0;
    unk_368 = 0;
    unk_369 = 0;
    unk_36A = 0;
    unk_36B = 0;
    unk_36C = 0;
    unk_3F9 = 0;
    unk_3D8 = 0;
    unk_3A0 = 0;
    unk_3A4 = FX32_ONE;
    unk_3A8 = 0;
    unk_3EC = 0;
    unk_3F0 = 0;
    unk_3F8 = 0;
    unk_3F4 = 0;
    unk_338 = 0;
    unk_340 = 0;
    unk_330 = 0;
    unk_334 = 0;
    unk_234 = 0;
    unk_23C = 0;
    unk_240 = 0;
    unk_250 = 0;
    unk_258 = 0;
    unk_274 = 0;
    unk_2E0 = 0;
    unk_2F8 = 0;
    unk_2FC = 0;
    unk_300 = 0;
    unk_30C = 0;
    unk_314 = 1;
    unk_018 = unk_000;
    unk_328 = FX32_ONE;
    unk_32C = 0;
    unk_3AC = 0;
    unk_3D4 = 0;
    unk_320 = 0;
    unk_2E8 = 0;
    unk_2EC = 0;
    unk_2F0 = 0;
    unk_2F4 = 0;
    unk_324 = -0x1fff;
    for (u32 i = 0; i < unk_244.size(); i++) {
        unk_244[i]->func_020a0350();
    }
    unk_308->func_02112b08();
    for (u32 i = 0; i < 8; i++) {
        unk_154[i].clear();
        unk_1B4[i].clear();
    }
    unk_2CC.func_0205d388(0);
}

void Unk_020a58ac::func_020a5320() {
    unk_2FC++;
    func_020a074c();
    func_020a32a4();
    func_020a5024();
    func_020a49a0();
    func_020a3fe4();
    func_020a0444();
    func_020a17c0();
    for (int i = 0; i < 4; i++) {
        unk_244[i]->func_01fff404();
    }
    func_020a35c0();
    for (int i = 0; i < 4; i++) {
        unk_244[i]->func_01fff404();
    }
    switch (unk_2E0) {
    case 0:
        unk_0D4.row2.normalize();
        break;
    case 1:
        unk_0D4.row0 = unk_0D4.row1.cross(unk_0D4.row2);
        break;
    case 2:
        unk_0D4.row0.normalize();
        break;
    case 3:
        unk_0D4.row1 = unk_0D4.row2.cross(unk_0D4.row0);
        break;
    }
    unk_2E0 = (unk_2E0 + 1) & 3;
    func_020a25a8();
    MI_CpuCopyFast(&unk_0D4, &unk_298, sizeof(Unk_020a58ac_Mtx));
    unk_274 += 0x44;
}
