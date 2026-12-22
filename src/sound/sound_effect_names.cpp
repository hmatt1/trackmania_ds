// 0x0203ddb0..0x0203df5c (.text), 0x020dcff8..0x020dd130 (.data), 0x020f35dc..0x020f35e0 (.bss):
// Sound effect name table (SoundEffectNames, singleton soundEffectNames). All ARM code.
#include <nitro/types.h>

#define UNK_020069B8_NO_FUNC_02044DB4
#include "name_table.h"
#include "sound_effect_names.h"

#include <nitro/code32.h>

extern "C" SoundEffectNames* soundEffectNames;
// EVIDENCE: SoundEffectNames' singleton, made on first use. Was data_020f35dc.
SoundEffectNames* soundEffectNames;

SoundEffectNames::SoundEffectNames()
    : countdown1("COUNTDOWN_1"),
      countdown2("COUNTDOWN_2"),
      skidTarmac("SKID_TARMAC"),
      skidDirt("SKID_DIRT"),
      collisionMetal1("COLLISION_METAL_1"),
      collisionMetal2("COLLISION_METAL_2"),
      collisionMetal3("COLLISION_METAL_3"),
      collisionWood1("COLLISION_WOOD_1"),
      menuMove("MENU_MOVE"),
      menuSelect("MENU_SELECT"),
      menuBack("MENU_BACK"),
      menuError("MENU_ERROR"),
      menuSlide("MENU_SLIDE"),
      menuKeypress("MENU_KEYPRESS"),
      editorStamp("EDITOR_STAMP"),
      editorDelete("EDITOR_DELETE"),
      editorRotate("EDITOR_ROTATE"),
      editorPieceSelect("EDITOR_PIECE_SELECT"),
      checkpoint("CHECKPOINT"),
      lap("LAP"),
      speedBoost("SPEEDBOOST"),
      carIdle("CAR_IDLE"),
      carLow("CAR_LOW"),
      carMed("CAR_MED"),
      horn("HORN"),
      ambient("AMBIENT") {}
