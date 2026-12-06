// 0x0203d010..0x0203d16c (.text), 0x020dce30..0x020dcf7c (.data), 0x020f35cc..0x020f35d0 (.bss):
// Sound sequence-archive name table (Unk_0203d010, singleton data_020f35cc). All ARM code.
#include <nitro/types.h>

#define UNK_020069B8_NO_FUNC_02044DB4
#include "unk_020069b8.h"

#include <nitro/code32.h>

typedef Unk_020069b8_T<Unk_020f360c> SoundName;

struct Unk_0203d010 {
    SoundName unk_00;
    SoundName unk_04;
    SoundName unk_08;
    SoundName unk_0C;
    SoundName unk_10;
    SoundName unk_14;
    SoundName unk_18;
    SoundName unk_1C;
    SoundName unk_20;
    SoundName unk_24;
    SoundName unk_28;
    SoundName unk_2C;
    SoundName unk_30;
    SoundName unk_34;
    SoundName unk_38;
    SoundName unk_3C;
    SoundName unk_40;
    SoundName unk_44;
    SoundName unk_48;
    SoundName unk_4C;
    SoundName unk_50;

    Unk_0203d010();
};

extern "C" Unk_0203d010* data_020f35cc;
Unk_0203d010* data_020f35cc;

Unk_0203d010::Unk_0203d010()
    : unk_00("SEQARC_DRIVING"),
      unk_04("SEQARC_MENU_BASIC"),
      unk_08("SEQARC_MENU"),
      unk_0C("SEQARC_EDITOR"),
      unk_10("SEQARC_STADIUM"),
      unk_14("SEQARC_RALLY"),
      unk_18("SEQARC_DESERT"),
      unk_1C("SEQARC_CAR_STADIUM"),
      unk_20("SEQARC_CAR_RALLY"),
      unk_24("SEQARC_CAR_DESERT"),
      unk_28("SEQARC_HORN_00"),
      unk_2C("SEQARC_HORN_01"),
      unk_30("SEQARC_HORN_02"),
      unk_34("SEQARC_HORN_03"),
      unk_38("SEQARC_HORN_04"),
      unk_3C("SEQARC_HORN_05"),
      unk_40("SEQARC_HORN_06"),
      unk_44("SEQARC_HORN_07"),
      unk_48("SEQARC_AMB_STADIUM"),
      unk_4C("SEQARC_AMB_DESERT"),
      unk_50("SEQARC_AMB_RALLY") {}
