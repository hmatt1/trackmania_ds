#include "unk_0208a960.h"

#define UNK_KEY(key, node)                                                                                            \
    if (in->vf2(key)) {                                                                                               \
        unk_1C = key;                                                                                                 \
        unk_20 = 20;                                                                                                  \
        unk_14->vf3(unk_1C);                                                                                          \
        if (node.ptr != 0) {                                                                                          \
            node->func_0208baf0();                                                                                    \
        }                                                                                                             \
    } else if (node.ptr != 0) {                                                                                       \
        node->func_0208bc50();                                                                                        \
    }



Unk_02090a08::Unk_02090a08() : unk_10(0), unk_18(1), unk_19(1), unk_1C(0), unk_20(0), unk_24(-1) {
    unk_08 = new Unk_0208e034(0, 0, 0, 0, -1);
    unk_08->unk_4C = 100;
}

Unk_02090a08::Unk_02090a08(Unk_0203fb84_T<Unk_02057d90> layer, s32 mode)
    : unk_10(mode), unk_18(1), unk_1C(0), unk_20(0), unk_24(-1) {
    unk_08 = new Unk_0208e034(0, 0, 0, 0, -1);
    unk_08->unk_4C = 100;
    func_02090508(layer, mode);
}

Unk_02090a08::~Unk_02090a08() { func_0209046c(); }

void Unk_02090a08::func_02090820(fx32 x, fx32 y) { unk_08->func_0208c7bc(-x, -y); }

void Unk_02090a08::func_0209073c(Unk_Ptr<Unk_0208e034> node) {
    unk_08->func_0208dda4(node);
    if (unk_0C.ptr != 0) {
        func_0208fe88(node);
    }
    if (node->unk_51 != 0) {
        Unk_0208e034* selected = unk_08->func_0208c1d4().ptr;
        if (selected == 0) {
            unk_08->func_0208c2a8(node);
        }
    }
}

void Unk_02090a08::func_020905a8(Unk_Ptr<Unk_0208e034> node) {
    unk_08->func_0208dd30(node);
    if (unk_0C.ptr != 0) {
        node->func_0208d81c(unk_0C);
    }
    if (node == unk_14) {
        unk_14 = (Unk_0208e034*)0;
    }
    if (node == unk_28) {
        unk_28 = (Unk_0208e034*)0;
    }
    if (node == unk_2C) {
        unk_2C = (Unk_0208e034*)0;
    }
    if (node == unk_30) {
        unk_30 = (Unk_0208e034*)0;
    }
    if (node == unk_34) {
        unk_34 = (Unk_0208e034*)0;
    }
}

void Unk_02090a08::func_0209059c() { unk_08->func_0208dc98(); }

void Unk_02090a08::func_02090508(Unk_0203fb84_T<Unk_02057d90> layer, s32 mode) {
    func_0209046c();
    unk_0C = layer;
    unk_10 = mode;
    func_0208fe88(unk_08);
    unk_1C = 0;
    unk_20 = 0;
    unk_24 = -1;
}

void Unk_02090a08::func_0209046c() {
    if (unk_0C.ptr != 0) {
        unk_08->func_0208d81c(unk_0C);
    }
    unk_0C = (Unk_02057d90*)0;
    unk_1C = 0;
    unk_20 = 0;
    unk_24 = -1;
}

void Unk_02090a08::func_02090460(u8 v) { unk_08->func_0208c4d8(v); }

s32 Unk_02090a08::func_020901f8() {
    s32 result = unk_08->vf2();
    u8 held = 0;
    if (result != -1 && unk_14.ptr != 0) {
        if (result == -2) {
            result = -1;
            unk_1C = 0x20;
            held = unk_18;
        } else if (result == -3) {
            result = -1;
            unk_1C = 0x10;
            held = unk_18;
        } else if (result == -4) {
            result = -1;
            unk_1C = 0x40;
            held = unk_18;
        } else if (result == -5) {
            result = -1;
            unk_1C = 0x80;
            held = unk_18;
        }
        if (held != 0 && unk_20 == 0) {
            unk_20 = 21;
            unk_14->vf3(unk_1C);
        }
    }
    if (unk_18 != 0) {
        unk_14 = unk_08->func_0208c1d4();
    }
    if (unk_14.ptr != 0 && unk_18 != 0) {
        Unk_020e54c0* in = data_020e54c0;
        if (unk_1C != 0) {
            if (in->vf2(unk_1C) || held != 0) {
                if (--unk_20 == 0) {
                    unk_14->vf3(unk_1C);
                    unk_20 = 10;
                }
            } else {
                unk_1C = 0;
                unk_20 = 0;
            }
        } else {
            UNK_KEY(0x40, unk_30)
            UNK_KEY(0x80, unk_34)
            UNK_KEY(0x20, unk_28)
            UNK_KEY(0x10, unk_2C)
        }
    }
    if (result != -1) {
        if (unk_24 != result) {
            unk_20 = 20;
            unk_24 = result;
        } else if (--unk_20 == 0) {
            Unk_Ptr<Unk_0208e034> node = func_02090060(result);
            node->vf4();
            unk_20 = 10;
        } else {
            result = -1;
        }
    } else {
        unk_24 = -1;
    }
    return result;
}

void Unk_02090a08::func_02090190(int time) {
    {
        Unk_02090be8_V v(-0xfffff, 0, time);
        unk_08->func_0208bdb0(0x10000000, &v);
    }
    {
        Unk_02090be8_V v(0x100000, 0, time);
        unk_08->func_0208bdb0(0x20000000, &v);
    }
}

void Unk_02090a08::func_02090120(int time) {
    unk_08->func_0208c6d4();
    {
        Unk_02090bcc_V v(-0xfffff, 0, time);
        unk_08->func_0208bdb0(0x10000000, &v);
    }
    {
        Unk_02090bcc_V v(0x100000, 0, time);
        unk_08->func_0208bdb0(0x20000000, &v);
    }
}

void Unk_02090a08::func_020900b4() {
    unk_08->func_0208c6d4();
    {
        Unk_02090bcc_V v(0x100000, 0, 0);
        unk_08->func_0208bdb0(0x10000000, &v);
    }
    {
        Unk_02090bcc_V v(-0xfffff, 0, 0);
        unk_08->func_0208bdb0(0x20000000, &v);
    }
}

bool Unk_02090a08::func_020900a8(u32 id) { return unk_08->func_0208c328(id); }

void Unk_02090a08::func_0209006c(Unk_Ptr<Unk_0208e034> node) { unk_08->func_0208c2a8(node); }

Unk_Ptr<Unk_0208e034> Unk_02090a08::func_02090060(u32 id) { return unk_08->func_0208c0fc(id); }

void Unk_02090a08::func_02090054(u8 v) {
    unk_18 = v;
    unk_08->func_0208c008(v);
}

void Unk_02090a08::func_0208fff8(const Unk_Ptr<Unk_0208e034>& node) {
    unk_30 = node;
    node->unk_08 = -4;
    node->unk_70 = Unk_02060e30_Name();
}

void Unk_02090a08::func_0208ff9c(const Unk_Ptr<Unk_0208e034>& node) {
    unk_34 = node;
    node->unk_08 = -5;
    node->unk_70 = Unk_02060e30_Name();
}

// REVISIT: a stand-in nothing calls (the link drops it). It only asks for the two visitors' D1 copies here, so they come
// right after 0x0208fe88 (be8's at 0x0208ff74, then bcc's at 0x0208ff88: a function's copies come in the reverse of
// the order it needs them), where the ROM has them; without it they follow 0x020900b4 and 0x02090190, their first
// users. What the original had at this place is not known.
void func_visitors_standin() {
    { Unk_02090bcc_V v(0, 0, 0); }
    { Unk_02090be8_V v(0, 0, 0); }
}

void Unk_02090a08::func_0208fe88(Unk_Ptr<Unk_0208e034> node) {
    if (unk_10 == 0) {
        node->func_0208d99c(unk_0C, 0, 0);
    } else if (unk_10 == 1) {
        node->func_0208d99c(unk_0C, 1, 0);
    } else {
        node->func_0208d99c(unk_0C, 0, 1);
    }
}
