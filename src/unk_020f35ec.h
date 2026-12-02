// data_020f35ec: the object behind the network layer's first backend (see src/unk_02095370.cpp), the wireless
// layer of src/unk_0206472c.cpp. Unk_020df4ec_T keeps data_020f35ec pointing at the object; Unk_020f35ec is the
// interface (vtable 0x020df434, 44 slots), whose slots the game calls.
#ifndef UNK_020F35EC_H
#define UNK_020F35EC_H

#include <nitro/types.h>

struct Unk_020f35ec;
extern "C" Unk_020f35ec* data_020f35ec;

// ---- the base: keeps data_020f35ec ----

template <class T>
struct Unk_020df4ec_T {
    Unk_020df4ec_T() { data_020f35ec = (T*)this; }
    virtual ~Unk_020df4ec_T() { data_020f35ec = 0; }
};

// ---- the interface (vtable 0x020df434) ----

struct Unk_020f35ec : Unk_020df4ec_T<Unk_020f35ec> {
    virtual BOOL vf2() = 0;
    virtual BOOL vf3() = 0;
    virtual BOOL vf4() = 0;
    virtual BOOL vf5() = 0;
    virtual BOOL vf6() = 0;
    virtual u32 vf7(u32 max, u32 parentSize, u32 childSize) = 0;
    virtual void vf8(u32 ggid) = 0;
    virtual u32 vf9() = 0;
    virtual void vf10(const char* name, const char* intro) = 0;
    virtual void vf11(const u16* name, const u16* intro) = 0;
    virtual BOOL vf12(const char* path) = 0;
    virtual BOOL vf13(u32 flags, int size, const char* name, const void* data, u32 dataSize) = 0;
    virtual BOOL vf14(u32 flags, int size, const char* name, const void* data, u32 dataSize) = 0;
    virtual BOOL vf15() = 0;
    virtual BOOL vf16() = 0;
    virtual u32 vf17() = 0;
    virtual void vf18() = 0;
    virtual int vf19(const void* data, u16 size, int a) = 0;
    virtual void* vf20(u32* aid) = 0;
    virtual void vf21() = 0;
    virtual s32 vf22() = 0;
    virtual BOOL vf23() = 0;
    virtual BOOL vf24() = 0;
    virtual BOOL vf25() = 0;
    virtual void vf26() = 0;
    virtual void vf27() = 0;
    virtual BOOL vf28(u32 i) = 0;
    virtual BOOL vf29() { return 0; }
    virtual s32 vf30() { return 0; }
    virtual u32 vf31() = 0;
    virtual u32 vf32() = 0;
    virtual u32 vf33() = 0;
    virtual u32 vf34() = 0;
    virtual BOOL vf35(int i, char* buf, u32 size) = 0;
    virtual u32 vf36(int i, void* buf, u32 size) = 0;
    virtual BOOL vf37(int i) = 0;
    virtual BOOL vf38() = 0;
    virtual int vf39() = 0;
    virtual u32 vf40() = 0;
    virtual u8 vf41() = 0;
    virtual void vf42(u32 v) = 0;
    virtual u8 vf43() = 0;
};

#endif
