// 0x02091b64..0x02091d48 (.text), 0x020e1334..0x020e137c (.data: three vtables), 0x020ffc4c..0x020ffc54 (.bss): one
// translation unit, Thumb.
//
// The Rumble Pak (NitroSDK's VIB library): Unk_02091c98, which NitroMain makes (data_020ffc4c) and starts
// (func_02091c1c), on an interface Unk_02091cd0 whose base keeps the instance in data_020ffc50. The functions
// come in the reverse of their order here, then the copies of the middle class's and the base's destructors.
// See docs/2026-12-07_object_02091b64_notes.md.
#include <nitro.h>

struct Unk_02091c98;

extern "C" {
extern Unk_02091c98* data_020ffc4c;
extern void* data_020ffc50;
}

// The interface's base: the instance is kept while it lives.
// REVISIT: a class template only for the order of the destructor copies (middle D1, D0, then the base's D0, D1)
// and of the vtables (derived, middle, base); probably a singleton template, with data_020ffc50 its T* static
// member. T is unused here.
template <class T> struct Unk_02091d34 {
    Unk_02091d34() { data_020ffc50 = this; }
    virtual ~Unk_02091d34() { data_020ffc50 = 0; }
};

// A rumble: pulses of on and off times, a rest after them and how many times to repeat them (0: no end), in the
// units of VIBPulseState times 100.
struct Unk_02091cd0_Pulses {
    u32 unk_00;  // how many pulses
    struct {
        u32 unk_00;  // on
        u32 unk_04;  // off
    } unk_04[VIB_PULSE_NUM_MAX];
    u32 unk_34;  // repeat
    u32 unk_38;  // rest
};

// The interface. No destructor of its own: with a user-declared one its copies come after the base's.
struct Unk_02091cd0 : Unk_02091d34<Unk_02091cd0> {
    virtual void vf2(const Unk_02091cd0_Pulses* p) = 0;  // starts a rumble
    virtual void vf3() = 0;                               // stops it
    virtual u8 vf4() = 0;                                 // a Rumble Pak is in
};

struct Unk_02091c98 : Unk_02091cd0 {
    u8 unk_04;  // a Rumble Pak is in

    Unk_02091c98();
    virtual ~Unk_02091c98();
    virtual void vf2(const Unk_02091cd0_Pulses* p);
    virtual void vf3();
    virtual u8 vf4();
    void func_02091c1c();
    static void func_02091b68();

    static Unk_02091c98* getInstance() {
        if (data_020ffc4c == 0) {
            data_020ffc4c = new Unk_02091c98();
        }
        return data_020ffc4c;
    }
};

// Defined in this order for their order in .bss.
extern "C" {
void* data_020ffc50;
Unk_02091c98* data_020ffc4c;
}


Unk_02091c98::Unk_02091c98() {
    unk_04 = 0;
    if (VIB_IsCartridgeEnabled()) {
        unk_04 = 1;
    }
}

Unk_02091c98::~Unk_02091c98() { VIB_End(); }

void Unk_02091c98::func_02091c1c() {
    VIB_Init();
    VIB_SetCartridgePulloutCallback(func_02091b68);
}

void Unk_02091c98::vf2(const Unk_02091cd0_Pulses* p) {
    if (unk_04) {
        VIBPulseState st;
        st.pulse_num = p->unk_00;
        st.rest_time = p->unk_38 / 100;
        st.repeat_num = p->unk_34;
        for (u32 i = 0; i < st.pulse_num; i++) {
            st.on_time[i] = p->unk_04[i].unk_00 / 100;
            st.off_time[i] = p->unk_04[i].unk_04 / 100;
        }
        VIB_StartPulse(&st);
    }
}

void Unk_02091c98::vf3() { VIB_StopPulse(); }

// The Rumble Pak was pulled out.
void Unk_02091c98::func_02091b68() { getInstance()->unk_04 = 0; }

u8 Unk_02091c98::vf4() { return unk_04; }
