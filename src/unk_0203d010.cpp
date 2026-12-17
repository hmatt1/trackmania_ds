// 0x0203d010..0x0203d16c (.text), 0x020dce30..0x020dcf7c (.data), 0x020f35cc..0x020f35d0 (.bss):
// Sound sequence-archive name table (SoundBankNames, singleton soundBankNames). All ARM code.
#include <nitro/types.h>

#define UNK_020069B8_NO_FUNC_02044DB4
#include "unk_020069b8.h"

#include <nitro/code32.h>

typedef NameId<SoundNames> SoundName;

// EVIDENCE: the 21 "SEQARC_*" names ("SEQARC_DRIVING", "SEQARC_MENU", "SEQARC_HORN_00", ...) AudioManager loads
//   through soundSystem->load for the menus, the editor and a race; each field is named after its string.
//   Was Unk_0203d010.
struct SoundBankNames {
    SoundName driving;  // EVIDENCE: "SEQARC_DRIVING". Was unk_00.
    SoundName menuBasic;  // EVIDENCE: "SEQARC_MENU_BASIC". Was unk_04.
    SoundName menu;  // EVIDENCE: "SEQARC_MENU". Was unk_08.
    SoundName editor;  // EVIDENCE: "SEQARC_EDITOR". Was unk_0C.
    SoundName stadium;  // EVIDENCE: "SEQARC_STADIUM". Was unk_10.
    SoundName rally;  // EVIDENCE: "SEQARC_RALLY". Was unk_14.
    SoundName desert;  // EVIDENCE: "SEQARC_DESERT". Was unk_18.
    SoundName carStadium;  // EVIDENCE: "SEQARC_CAR_STADIUM". Was unk_1C.
    SoundName carRally;  // EVIDENCE: "SEQARC_CAR_RALLY". Was unk_20.
    SoundName carDesert;  // EVIDENCE: "SEQARC_CAR_DESERT". Was unk_24.
    SoundName horn0;  // EVIDENCE: "SEQARC_HORN_00". Was unk_28.
    SoundName horn1;  // EVIDENCE: "SEQARC_HORN_01". Was unk_2C.
    SoundName horn2;  // EVIDENCE: "SEQARC_HORN_02". Was unk_30.
    SoundName horn3;  // EVIDENCE: "SEQARC_HORN_03". Was unk_34.
    SoundName horn4;  // EVIDENCE: "SEQARC_HORN_04". Was unk_38.
    SoundName horn5;  // EVIDENCE: "SEQARC_HORN_05". Was unk_3C.
    SoundName horn6;  // EVIDENCE: "SEQARC_HORN_06". Was unk_40.
    SoundName horn7;  // EVIDENCE: "SEQARC_HORN_07". Was unk_44.
    SoundName ambientStadium;  // EVIDENCE: "SEQARC_AMB_STADIUM". Was unk_48.
    SoundName ambientDesert;  // EVIDENCE: "SEQARC_AMB_DESERT". Was unk_4C.
    SoundName ambientRally;  // EVIDENCE: "SEQARC_AMB_RALLY". Was unk_50.

    SoundBankNames();
};

extern "C" SoundBankNames* soundBankNames;
// EVIDENCE: SoundBankNames' singleton, made on first use. Was data_020f35cc.
SoundBankNames* soundBankNames;

SoundBankNames::SoundBankNames()
    : driving("SEQARC_DRIVING"),
      menuBasic("SEQARC_MENU_BASIC"),
      menu("SEQARC_MENU"),
      editor("SEQARC_EDITOR"),
      stadium("SEQARC_STADIUM"),
      rally("SEQARC_RALLY"),
      desert("SEQARC_DESERT"),
      carStadium("SEQARC_CAR_STADIUM"),
      carRally("SEQARC_CAR_RALLY"),
      carDesert("SEQARC_CAR_DESERT"),
      horn0("SEQARC_HORN_00"),
      horn1("SEQARC_HORN_01"),
      horn2("SEQARC_HORN_02"),
      horn3("SEQARC_HORN_03"),
      horn4("SEQARC_HORN_04"),
      horn5("SEQARC_HORN_05"),
      horn6("SEQARC_HORN_06"),
      horn7("SEQARC_HORN_07"),
      ambientStadium("SEQARC_AMB_STADIUM"),
      ambientDesert("SEQARC_AMB_DESERT"),
      ambientRally("SEQARC_AMB_RALLY") {}
