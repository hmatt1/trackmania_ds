// 0x020425e0..0x02042750 (.text), 0x020dd2e0..0x020dd310 (.data): the end of an object, Thumb with ARM regions.
// Not in delinks.txt yet: the object starts before 0x020425e0 (README, "0x020425e0 to 0x02042750 is not added
// yet"). Each of these functions has the ROM's bytes.
//
// Unk_02042600 holds ten objects derived from Unk_02042710 and creates the one Unk_02042720 (data_020ffdc8). The
// destructors of Unk_02042710 and Unk_02042720 here are copies of inline functions their vtables need.
// Names are placeholders: an address, a vtable slot or an offset, nothing about what a thing is for.
#include <nitro/types.h>

// ---- Unk_02042720 and the objects of Unk_02042600 (vtables 0x020dd2e0, 0x020dd2f0) ----

#include <nitro/code32.h>

// Its vtable has four empty (pure) slots after the destructors; the classes built on it fill them.
struct Unk_02042710 {
    virtual ~Unk_02042710() {}
    virtual void vf2() = 0;
    virtual void vf3() = 0;
    virtual void vf4() = 0;
    virtual void vf5() = 0;
};

struct Unk_02093828 {
    Unk_02093828();
    u8 unk_00[0x54];
};

struct Unk_02042720 {
    Unk_02042720() : unk_444(0) {}
    virtual ~Unk_02042720() {}

    u8 unk_004[0x440];
    u8 unk_444;
    u8 unk_445[0xb];
    Unk_02093828 unk_450[60];
    u32 unk_1800;
};

#include <nitro/codereset.h>

#define UNK_02042710_CLASS(name, size)  \
    struct name : Unk_02042710 {        \
        name();                         \
        virtual void vf2();             \
        virtual void vf3();             \
        virtual void vf4();             \
        virtual void vf5();             \
        u8 unk_04[(size) - 4];          \
    }

UNK_02042710_CLASS(Unk_020b00a4, 0xa8);
UNK_02042710_CLASS(Unk_020cc8b0, 0x474);
UNK_02042710_CLASS(Unk_020c5cdc, 0x128);
UNK_02042710_CLASS(Unk_020b5344, 0x80);

extern Unk_02042720* data_020ffdc8;

struct Unk_02042600_Entry {
    Unk_02042710* unk_00;
    u32 unk_04;
    u32 unk_08;
    u32 unk_0C;  // the size of unk_00's object
    Unk_02042600_Entry() : unk_00(NULL), unk_04(0), unk_08(0), unk_0C(0) {}
};

struct Unk_02042600 {
    u8 unk_00;
    u8 unk_01;
    u8 unk_02;
    Unk_02042600_Entry unk_04[10];

    Unk_02042600();
};

Unk_02042600::Unk_02042600() : unk_01(0), unk_02(0) {
    for (int i = 0; i < 3; i++) {
        unk_04[i * 3].unk_00 = new Unk_020b00a4;
        unk_04[i * 3].unk_0C = sizeof(Unk_020b00a4);
        unk_04[i * 3 + 2].unk_00 = new Unk_020cc8b0;
        unk_04[i * 3 + 2].unk_0C = sizeof(Unk_020cc8b0);
    }
    for (int i = 0; i < 3; i++) {
        unk_04[i * 3 + 1].unk_00 = new Unk_020c5cdc;
        unk_04[i * 3 + 1].unk_0C = sizeof(Unk_020c5cdc);
    }
    unk_04[9].unk_00 = new Unk_020b5344;
    unk_04[9].unk_0C = sizeof(Unk_020b5344);
    if (data_020ffdc8 == NULL) {
        data_020ffdc8 = new Unk_02042720;
    }
    for (u32 i = 0; i < 10; i++) {
        if (unk_04[i].unk_00 != NULL) {
            unk_04[i].unk_00->vf2();
        }
    }
}
