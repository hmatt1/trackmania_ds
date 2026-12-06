// 0x0203ddb0..0x0203df5c (.text), 0x020dcff8..0x020dd130 (.data), 0x020f35dc..0x020f35e0 (.bss):
// Sound effect name table (Unk_0203ddb0, singleton data_020f35dc). All ARM code.
#include <nitro/types.h>

#define UNK_020069B8_NO_FUNC_02044DB4
#include "unk_020069b8.h"

#include <nitro/code32.h>

typedef Unk_020069b8_T<Unk_020f360c> SoundName;

struct Unk_0203ddb0 {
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
    SoundName unk_54;
    SoundName unk_58;
    SoundName unk_5C;
    SoundName unk_60;
    SoundName unk_64;

    Unk_0203ddb0();
};

extern "C" Unk_0203ddb0* data_020f35dc;
Unk_0203ddb0* data_020f35dc;

Unk_0203ddb0::Unk_0203ddb0()
    : unk_00("COUNTDOWN_1"),
      unk_04("COUNTDOWN_2"),
      unk_08("SKID_TARMAC"),
      unk_0C("SKID_DIRT"),
      unk_10("COLLISION_METAL_1"),
      unk_14("COLLISION_METAL_2"),
      unk_18("COLLISION_METAL_3"),
      unk_1C("COLLISION_WOOD_1"),
      unk_20("MENU_MOVE"),
      unk_24("MENU_SELECT"),
      unk_28("MENU_BACK"),
      unk_2C("MENU_ERROR"),
      unk_30("MENU_SLIDE"),
      unk_34("MENU_KEYPRESS"),
      unk_38("EDITOR_STAMP"),
      unk_3C("EDITOR_DELETE"),
      unk_40("EDITOR_ROTATE"),
      unk_44("EDITOR_PIECE_SELECT"),
      unk_48("CHECKPOINT"),
      unk_4C("LAP"),
      unk_50("SPEEDBOOST"),
      unk_54("CAR_IDLE"),
      unk_58("CAR_LOW"),
      unk_5C("CAR_MED"),
      unk_60("HORN"),
      unk_64("AMBIENT") {}
