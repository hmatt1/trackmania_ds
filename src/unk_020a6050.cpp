// 0x020a6050..0x020a6218 (.text), 0x020e1f48..0x020e1f80 (.data): one translation unit, ARM.
//
// Trigger (src/unk_020a6154.h): its constructor, the three slots it implements and three setters of its fields
// that other files call. The functions come in the reverse of their order here, after the destructor's copies.
// Names still in placeholder form (an address, a vtable slot or an offset) say nothing about what a thing is for.
#include "unk_020a6154.h"

#include <nitro/code32.h>

Trigger::Trigger(const char* name_, const MtxFx43* matrix_) : name(name_) {
    MI_CpuCopyFast(matrix_, &matrix, sizeof(MtxFx43));
    MI_CpuCopyFast(matrix_, &savedMatrix, sizeof(MtxFx43));
    playerMask = -1;
    unk_74 = 0;
    insideMask = 0;
    // REVISIT: the ROM reads the halfword and masks it (ldrh; and ~0xffff; orr 0xffff) where a plain store would
    // do; a field macro or a 16-bit field of a wider packed struct in the original? Written out, it matches.
    cullIndex = (cullIndex & ~0xffff) | 0xffff;
    enabled = 1;
    unk_7E_1 = 0;
    markerVisible = 0;
    cameraTrigger = 0;
    unk_7E_4 = 0;
}

void Trigger::setPosition(const VecFx32* position) {
    matrix.m[3][0] = position->x;
    matrix.m[3][1] = position->y;
    matrix.m[3][2] = position->z;
}

void Trigger::setMatrix(const MtxFx43* matrix_) {
    MI_CpuCopyFast(matrix_, &matrix, sizeof(MtxFx43));
}

void Trigger::setCameraTrigger(u8 cameraTrigger_) {
    cameraTrigger = cameraTrigger_;
}

void Trigger::setMarkerVisible(u8 markerVisible_) {
    markerVisible = markerVisible_;
}

void Trigger::reset() {
    MI_CpuCopyFast(&savedMatrix, &matrix, sizeof(MtxFx43));
    enabled = 1;
    unk_7E_1 = 0;
    markerVisible = 0;
}

void Trigger::setCullIndex(u16 cullIndex_) {
    cullIndex = cullIndex_;
}
