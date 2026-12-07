#include "unk_0208a960.h"

Unk_0208fd8c::Unk_0208fd8c(const char* s, fx32 x, fx32 y, const Unk_Ptr<Unk_0208afe0>& font, s32 halign,
                           s32 valign, fx32 width)
    : Unk_0208e034(x, y, 0, 0, -1), unk_94(font), unk_98(halign), unk_9C(valign), unk_A0(width) {
    unk_50 = 0;
    unk_51 = 0;
    Unk_Size size;
    func_0208a9fc(&size, font.ptr, s, unk_88, 0, 0, halign, valign, width);
    unk_30 = Unk_Size(size.x, size.y);
}

void Unk_0208fd8c::func_0208fd64(const char* name) {
    Unk_020ffbe0* t = data_020ffbe0;
    func_0208fbfc(func_0208a4a4(t, func_0208a4c8(t, name)));
}

void Unk_0208fd8c::func_0208fbfc(const char* s) {
    Unk_0203fb84_T<Unk_02057d90> layer = unk_44;
    Unk_Size size;
    if (layer.ptr != 0) {
        func_0208d81c(layer);
    }
    func_0208a9fc(&size, unk_94.ptr, s, unk_88, 0, 0, unk_98, unk_9C, unk_A0);
    unk_30 = Unk_Size(size.x, size.y);
    s32 depth = 0;
    for (Unk_0208e034* p = unk_1C; p != 0; p = p->unk_1C) {
        depth += p->unk_4C;
    }
    s8 old = unk_4C;
    unk_4C = old + (5 - depth);
    if (layer.ptr != 0) {
        func_0208d99c(layer, unk_48, unk_4E);
        unk_4F = unk_4F == 0;
        func_0208c4d8(unk_4F == 0);
    }
    unk_4C = old;
}
