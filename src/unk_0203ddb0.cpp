// 0x0203ddb0..0x0203df5c (.text), 0x020dcff8..0x020dd130 (.data), 0x020f35dc..0x020f35e0 (.bss):
// Sound effect name table (SoundEffectNames, singleton soundEffectNames). All ARM code.
#include <nitro/types.h>

#define UNK_020069B8_NO_FUNC_02044DB4
#include "unk_020069b8.h"

#include <nitro/code32.h>

typedef NameId<SoundNames> SoundName;

// EVIDENCE: 26 sound names ("COUNTDOWN_1", "MENU_SELECT", "MENU_BACK", "MENU_MOVE", ..., "AMBIENT") that the screens
//   pass to AudioManager::playSound; each field is named after its string. Was Unk_0203ddb0.
struct SoundEffectNames {
    SoundName countdown1;  // EVIDENCE: "COUNTDOWN_1". Was unk_00.
    SoundName countdown2;  // EVIDENCE: "COUNTDOWN_2". Was unk_04.
    SoundName skidTarmac;  // EVIDENCE: "SKID_TARMAC". Was unk_08.
    SoundName skidDirt;  // EVIDENCE: "SKID_DIRT". Was unk_0C.
    SoundName collisionMetal1;  // EVIDENCE: "COLLISION_METAL_1". Was unk_10.
    SoundName collisionMetal2;  // EVIDENCE: "COLLISION_METAL_2". Was unk_14.
    SoundName collisionMetal3;  // EVIDENCE: "COLLISION_METAL_3". Was unk_18.
    SoundName collisionWood1;  // EVIDENCE: "COLLISION_WOOD_1". Was unk_1C.
    SoundName menuMove;  // EVIDENCE: "MENU_MOVE". Was unk_20.
    SoundName menuSelect;  // EVIDENCE: "MENU_SELECT". Was unk_24.
    SoundName menuBack;  // EVIDENCE: "MENU_BACK". Was unk_28.
    SoundName menuError;  // EVIDENCE: "MENU_ERROR". Was unk_2C.
    SoundName menuSlide;  // EVIDENCE: "MENU_SLIDE". Was unk_30.
    SoundName menuKeypress;  // EVIDENCE: "MENU_KEYPRESS". Was unk_34.
    SoundName editorStamp;  // EVIDENCE: "EDITOR_STAMP". Was unk_38.
    SoundName editorDelete;  // EVIDENCE: "EDITOR_DELETE". Was unk_3C.
    SoundName editorRotate;  // EVIDENCE: "EDITOR_ROTATE". Was unk_40.
    SoundName editorPieceSelect;  // EVIDENCE: "EDITOR_PIECE_SELECT". Was unk_44.
    SoundName checkpoint;  // EVIDENCE: "CHECKPOINT". Was unk_48.
    SoundName lap;  // EVIDENCE: "LAP". Was unk_4C.
    SoundName speedBoost;  // EVIDENCE: "SPEEDBOOST". Was unk_50.
    SoundName carIdle;  // EVIDENCE: "CAR_IDLE". Was unk_54.
    SoundName carLow;  // EVIDENCE: "CAR_LOW". Was unk_58.
    SoundName carMed;  // EVIDENCE: "CAR_MED". Was unk_5C.
    SoundName horn;  // EVIDENCE: "HORN". Was unk_60.
    SoundName ambient;  // EVIDENCE: "AMBIENT". Was unk_64.

    SoundEffectNames();
};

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
