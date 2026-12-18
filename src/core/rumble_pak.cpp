// 0x02091b64..0x02091d48 (.text), 0x020e1334..0x020e137c (.data: three vtables), 0x020ffc4c..0x020ffc54 (.bss): one
// translation unit, Thumb.
//
// The Rumble Pak (NitroSDK's VIB library): RumblePak, which NitroMain makes (rumblePakInstance) and starts
// (init), on an interface RumblePakBase whose base keeps the instance in rumblePak. The functions
// come in the reverse of their order here, then the copies of the middle class's and the base's destructors.
// See docs/2026-12-07_object_02091b64_notes.md.
#include <nitro.h>

struct RumblePak;

extern "C" {
extern RumblePak* rumblePakInstance;
extern void* rumblePak;
}

// The interface's base: the instance is kept while it lives.
// EVIDENCE: its constructor points rumblePak at the object, its destructor clears it (as VideoPlayerHolder,
//   WirelessLayerHolder). Was Unk_02091d34; rumblePak was data_020ffc50.
// REVISIT: a class template only for the order of the destructor copies (middle D1, D0, then the base's D0, D1)
// and of the vtables (derived, middle, base); probably a singleton template, with rumblePak its T* static
// member. T is unused here.
template <class T> struct RumblePakHolder {
    RumblePakHolder() { rumblePak = this; }
    virtual ~RumblePakHolder() { rumblePak = 0; }
};

// A rumble: pulses of on and off times, a rest after them and how many times to repeat them (0: no end), in the
// units of VIBPulseState times 100.
// EVIDENCE: startRumble copies it into a VIBPulseState (pulse_num, on_time/off_time, repeat_num, rest_time) for
//   VIB_StartPulse. Was Unk_02091cd0_Pulses.
struct RumblePulses {
    u32 pulseNum;  // EVIDENCE: VIBPulseState pulse_num (startRumble). Was unk_00.
    struct {
        u32 onTime;  // EVIDENCE: on_time * 100 (startRumble). Was unk_00.
        u32 offTime;  // EVIDENCE: off_time * 100. Was unk_04.
    } pulses[VIB_PULSE_NUM_MAX];  // EVIDENCE: each pulse's on and off time (startRumble). Was unk_04.
    u32 repeatNum;  // EVIDENCE: VIBPulseState repeat_num (0: no end). Was unk_34.
    u32 restTime;  // EVIDENCE: rest_time * 100. Was unk_38.
};

// The interface. No destructor of its own: with a user-declared one its copies come after the base's.
// EVIDENCE: RumblePak's interface (slots 2..4 pure); CarRumble and the options screen call it through rumblePak.
//   Was Unk_02091cd0.
struct RumblePakBase : RumblePakHolder<RumblePakBase> {
    virtual void startRumble(const RumblePulses* pulses) = 0;  // EVIDENCE: VIB_StartPulse (RumblePak's). Was vf2.
    virtual void stopRumble() = 0;  // EVIDENCE: VIB_StopPulse. Was vf3.
    virtual u8 isInserted() = 0;  // EVIDENCE: VIB_IsCartridgeEnabled at construction, cleared on pull-out. Was vf4.
};

// EVIDENCE: the Rumble Pak through NitroSDK's VIB library: VIB_Init (init), VIB_StartPulse/VIB_StopPulse,
//   VIB_IsCartridgeEnabled, VIB_SetCartridgePulloutCallback(onPulledOut), VIB_End in the destructor. NitroMain makes
//   it (getInstance) and calls init. Was Unk_02091c98; rumblePakInstance was data_020ffc4c.
struct RumblePak : RumblePakBase {
    // EVIDENCE: VIB_IsCartridgeEnabled at construction; onPulledOut clears it; startRumble does nothing
    //   without it; isInserted returns it. Was unk_04.
    u8 inserted;

    RumblePak();
    virtual ~RumblePak();
    virtual void startRumble(const RumblePulses* pulses);
    virtual void stopRumble();
    virtual u8 isInserted();
    void init();  // EVIDENCE: VIB_Init and the pull-out callback; NitroMain calls it. Was func_02091c1c.
    // EVIDENCE: VIB_SetCartridgePulloutCallback's callback: clears the inserted flag. Was func_02091b68.
    static void onPulledOut();

    static RumblePak* getInstance() {
        if (rumblePakInstance == 0) {
            rumblePakInstance = new RumblePak();
        }
        return rumblePakInstance;
    }
};

// Defined in this order for their order in .bss.
extern "C" {
void* rumblePak;
RumblePak* rumblePakInstance;
}


RumblePak::RumblePak() {
    inserted = 0;
    if (VIB_IsCartridgeEnabled()) {
        inserted = 1;
    }
}

RumblePak::~RumblePak() { VIB_End(); }

void RumblePak::init() {
    VIB_Init();
    VIB_SetCartridgePulloutCallback(onPulledOut);
}

void RumblePak::startRumble(const RumblePulses* pulses) {
    if (inserted) {
        VIBPulseState st;
        st.pulse_num = pulses->pulseNum;
        st.rest_time = pulses->restTime / 100;
        st.repeat_num = pulses->repeatNum;
        for (u32 i = 0; i < st.pulse_num; i++) {
            st.on_time[i] = pulses->pulses[i].onTime / 100;
            st.off_time[i] = pulses->pulses[i].offTime / 100;
        }
        VIB_StartPulse(&st);
    }
}

void RumblePak::stopRumble() { VIB_StopPulse(); }

// The Rumble Pak was pulled out.
void RumblePak::onPulledOut() { getInstance()->inserted = 0; }

u8 RumblePak::isInserted() { return inserted; }
