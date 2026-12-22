// The save tables: SaveTables holds ten objects derived from SaveTable (entries 3i, 3i + 1, 3i + 2 for
// i = 0..2, and 9) and creates the one SavedTracks (savedTracks). Its functions write each object's data through
// SaveWriter to the object behind cardBackup, and read it back through SaveReader. Both put the bits through
// a shift register with the polynomial 0x04c11db7 (unk_04), and a 16-bit word (unk_10 / unk_14) at the start of
// every unk_14 / unk_18 bytes. src/io/save_tables_save_check.cpp and src/io/save_tables_load.cpp have the functions.
// SaveTable's and SavedTracks's inline destructors are ARM code in the ROM: their classes are read in ARM mode.
#ifndef UNK_02042600_H
#define UNK_02042600_H

#include <nitro/types.h>
#include <string.h>

// ---- what the unit uses from elsewhere (dsd's names) ----

struct CardBackupBase {
    virtual ~CardBackupBase();
    virtual u32 getSize();
    virtual u32 read(u32 src, void* dst, u32 len);
    virtual int write(u32 dst, void* src, u32 len);
    virtual void setBusy(u8 busy_);
};

// The tables of the game's progression and shops (src/io/progression.cpp reads them from the scripts
// "config/<name>"): the platform (platforms) and puzzle (puzzles) levels, 15 each (difficulty * 3 + level), the
// races (races, 90: race + difficulty * 15 + environment * 5), the three lists of blocks (blocks, one per
// environment, counts blockCounts), the tracks (tracks) and skins (skins) of the shops. The script entries are
// positional (no keys), so the fields are named from what the code does with them.
// Medal triples are gold, silver, bronze: getRequiredMedals' three outputs are printed by the locked message
// "LockedRequirementBronzeSilverGold" as (third, second, first) (src/overlay3/difficulty_menu.cpp vf29), and isLocked
// compares the first with the profile's count of kind 0, the second with kind 1, the third with kind 2.
// EVIDENCE: PlatformProgressionEntry, RaceProgressionEntry, PuzzleProgressionEntry: one is made per entry of the
//   script "config/PlatformProgression" / "config/RaceProgression" / "config/PuzzleProgression" (global tables of the
//   same names, 0x020bcb94 / 0x020bca40 / 0x020bc8d4). Were Unk_020ffd2c_Platform, Unk_020ffd2c_Race,
//   Unk_020ffd2c_Puzzle.
struct PlatformProgressionEntry {
    u8 index;  // EVIDENCE: index: its index (value 1 - 1), where loadPlatformProgression stores it. Was unk_00.
    u8 difficulty;  // EVIDENCE: difficulty: an index into difficultyNames ("practice", ... "custom"; 7 none). Was unk_01.
    // EVIDENCE: medals: 0..2 the gold/silver/bronze medals needed to unlock it (getRequiredMedals, isLocked), 3..5 the
    //   gold/silver/bronze targets the race result compares the run with (getPlatformMedalTargets). Was unk_02.
    u8 medals[6];
    s16 coppers;  // EVIDENCE: coppers: getCopperReward's value for it (added to the profile's coppers). Was unk_08.
};
struct RaceProgressionEntry {
    u8 index;  // EVIDENCE: index: its index (value 2 - 1). Was unk_00.
    u8 difficulty;  // EVIDENCE: difficulty: as PlatformProgressionEntry's. Was unk_01.
    u8 unk_02;  // NOTE: the entry's value 1; nothing in the ROM reads it here.
    u8 requiredMedals[3];  // EVIDENCE: requiredMedals: gold/silver/bronze needed (getRequiredMedals, isRaceLocked). Was unk_03.
    s16 coppers;    // EVIDENCE: coppers: getCopperReward's value for it. Was unk_06.
};
struct PuzzleProgressionEntry {
    u8 index;     // EVIDENCE: index: its index (value 1 - 1). Was unk_00.
    u8 difficulty;     // EVIDENCE: difficulty: as PlatformProgressionEntry's. Was unk_01.
    u8 requiredMedals[3];  // EVIDENCE: requiredMedals: gold/silver/bronze needed (getRequiredMedals, isLocked). Was unk_02.
    s32 goldTarget;    // EVIDENCE: goldTarget: getPuzzleMedalTargets' first (the result screen's gold). Was unk_08.
    s32 silverTarget;    // EVIDENCE: silverTarget: its second. Was unk_0C.
    s32 bronzeTarget;    // EVIDENCE: bronzeTarget: its third. Was unk_10.
    s16 coppers;    // EVIDENCE: coppers: getCopperReward's value for it. Was unk_14.
};
// EVIDENCE: BlockShopEntry, TrackShopEntry, SkinShopEntry: one per entry of "config/BlockShop" / "config/TrackShop" /
//   "config/SkinShop"; the shop list (src/overlay3/shop_lists_base.cpp vf28) shows each as an item (name, "%dc" price,
//   0x98 "already owned" when owned) and the purchase screen (src/overlay3/shop_purchase_confirm.cpp) takes the price from the
//   coppers and clears its ShopLocks flag. Were Unk_020ffd2c_Block, Unk_020ffd2c_Track, Unk_020ffd2c_Skin.
//   Its partial views, replaced by it (V3): Was Unk_020bce94_Rec.
struct BlockShopEntry {
    s16 price;  // EVIDENCE: price: the shop's price ("%dc"), taken from the coppers on purchase. Was unk_00.
    u8 unk_02;   // NOTE: the entry's value 3; not read here.
    u8 owned;   // EVIDENCE: owned: set from ShopLocks (flag 0) by getBlockShopEntry; 0x98 "owned" in the shop. Was unk_03.
    u8 pieceId;   // EVIDENCE: pieceId: the editor asks isBlockLocked with its piece's id (src/overlay2/ov002_editor_ui.cpp). Was unk_04.
    char* name;  // EVIDENCE: name: the shop item's name. Was unk_08.
    s32 modelScale;  // EVIDENCE: "config/BlockShop" value 5, in thousandths; ShopBlockListScreen::loadBlockModel scales the shop's piece model by it (its modelScale). Was unk_0C.
    s32 offsetZ;  // EVIDENCE: value 6, thousandths; loadBlockModel copies it to ShopBlockListScreen::offsetZ (model position offset). Was unk_10.
    s32 offsetY;  // EVIDENCE: value 7, thousandths; to ShopBlockListScreen::offsetY. Was unk_14.
    s32 offsetX;  // EVIDENCE: value 8, thousandths; to ShopBlockListScreen::offsetX. Was unk_18.
};
struct TrackShopEntry {
    u8 unk_00;   // NOTE: the shop list puts it in the item's id ((unk_00 << 3) | kind); what it is is not shown.
    s16 price;  // EVIDENCE: price: as BlockShopEntry's. Was unk_02.
    s32 environment;  // EVIDENCE: environment: the shop's per-environment track lists (src/overlay3/shop_track_lists.cpp) show the
                 //   entries whose environment is 0..2. Was unk_04.
    s32 unk_08;
    u8 unk_0C;
    u8 owned;     // EVIDENCE: owned: set from ShopLocks' track flag (0) by getTrackShopEntry. Was unk_0D.
    char* name;  // EVIDENCE: name: the shop item's name. Was unk_10.
};
struct SkinShopEntry {
    u8 unk_00;   // NOTE: as TrackShopEntry's unk_00.
    s16 price;  // EVIDENCE: price: as BlockShopEntry's. Was unk_02.
    s32 car;  // EVIDENCE: car: the shop's per-car skin lists (src/overlay3/shop_skin_lists.cpp) show the entries whose
                 //   car is 0..2. Was unk_04.
    u8 notInShop;   // EVIDENCE: notInShop: 1 leaves it out of the shop list, and isSkinLocked never calls it locked. Was unk_08.
    u8 owned;   // EVIDENCE: owned: set by getSkinShopEntry (not notInShop and ShopLocks' flag 0). Was unk_09.
    char* name;  // EVIDENCE: name: the shop item's name. Was unk_0C.
};
// EVIDENCE: Progression: the progression and shop tables, read from the six "config/*Progression" and "config/*Shop"
//   scripts by its constructor (0x020bc444's unit); the menus ask it what is locked (isLocked, "Locked*Message").
//   Was Unk_020ffd2c.
struct Progression {
    u8 unlockAll;  // Was unk_00. non-zero unlocks everything: platform and puzzle modes (isPlatformModeOpen, isPuzzleModeOpen) and editor piece-pick when the grid is full or shop-locked; nothing here sets it.
    // EVIDENCE: cheats: bit n set by setCheat for the name-entry code n (findCheat; "CheatUnlockMsgTracks" 1, "Blocks"
    //   2, "Skins" 3, "Coppers" 4); bit 1 unlocks progression, 2 blocks, 3 skins, 4 gives 99999 coppers; any bit set
    //   turns saving off (SaveTables::save, isDirty). Was unk_04. Session 20261217-130435: 0x1e after the four codes
    //   (cheatCodes, src/io/progression.cpp); in session 20261217-135014 (cheats on) the editor's save button refused.
    u32 cheats;
    PlatformProgressionEntry* platforms[15];  // EVIDENCE: platforms. Was unk_08.
    RaceProgressionEntry* races[90];      // EVIDENCE: races. Was unk_44.
    PuzzleProgressionEntry* puzzles[15];   // EVIDENCE: puzzles. Was unk_1AC.
    BlockShopEntry* blocks[3][64];  // EVIDENCE: blocks: per environment (the shop passes the menu's environment). Was unk_1E8.
    u32 blockCounts[3];                  // EVIDENCE: blockCounts. Was unk_4E8.
    TrackShopEntry* tracks[48];     // EVIDENCE: tracks. Was unk_4F4.
    u32 trackCount;                     // EVIDENCE: trackCount. Was unk_5B4.
    SkinShopEntry* skins[49];      // EVIDENCE: skins. Was unk_5B8.
    u32 skinCount;                     // EVIDENCE: skinCount. Was unk_67C.
    Progression();
};

extern CardBackupBase* cardBackup;
extern Progression* progression;

struct SavedTracks;
extern SavedTracks* savedTracks;


// ---- SaveWriter, SaveReader ----

// EVIDENCE: SaveWriter: SaveTables::save hands it to each table's save, which writes its fields through writeBits /
//   writeByteBits (n bits, lowest first, into a CRC-like register, polynomial 0x04c11db7, crc); flush writes the
//   buffer to the object behind cardBackup at cardOffset; a 16-bit word (blockMarker, 0x3a44) starts every blockSize bytes.
//   Was Unk_02041e40; flush/writeBits/writeByteBits were func_02041e40/func_02041f34/func_02041fcc.
struct SaveWriter {
    u8* buffer;  // EVIDENCE: the bytes writeByteBits fills and flush writes to cardBackup. Was unk_00.
    u32 crcPolynomial;  // EVIDENCE: 0x04c11db7, xored into crc when its top bit is set. Was unk_04.
    u32 bitPos;  // EVIDENCE: the bits written into buffer (flush writes bitPos >> 3 bytes). Was unk_08.
    u32 bufferBits;  // EVIDENCE: buffer's size in bits (init: size << 3); writeByteBits flushes at it. Was unk_0C.
    u16 blockMarker;  // EVIDENCE: the 16-bit word (0x3a44) written at the start of every blockSize bytes. Was unk_10.
    u32 blockSize;  // EVIDENCE: see blockMarker (0x100). Was unk_14.
    u32 bytesLeft;  // EVIDENCE: init's d; flush takes off what it wrote. Was unk_18.
    u32 cardOffset;  // EVIDENCE: where flush writes on cardBackup (init's c), moved on by what it wrote. Was unk_1C.
    u8 failed;  // EVIDENCE: flush sets it when cardBackup->write fails or there is no room. Was unk_20.
    u32 crc;  // EVIDENCE: the CRC-like register each written bit goes into (init: 1). Was unk_24.
    u32 bitsWritten;  // EVIDENCE: writeByteBits counts every bit (and the markers' 16). Was unk_28.

    SaveWriter(u32 cardOffset_, u32 bytesLeft_) : buffer(NULL), crcPolynomial(0x04c11db7) { init(0x200, 0x3a44, 0x100, cardOffset_, bytesLeft_); }
    void init(u32 size, u16 blockMarker_, u32 blockSize_, u32 cardOffset_, u32 bytesLeft_) {
        delete[] buffer;
        bitPos = 0;
        bufferBits = size << 3;
        blockMarker = blockMarker_;
        blockSize = blockSize_;
        cardOffset = cardOffset_;
        failed = 0;
        crc = 1;
        bitsWritten = 0;
        bytesLeft = bytesLeft_;
        buffer = new u8[size];
        memset(buffer, 0, size);
    }
    BOOL flush();
    void writeBits(u32 value, u32 bitCount);
    void writeByteBits(u8 value, u32 count);
    // EVIDENCE: writeByteBits(p[i], 8) for count bytes (the profile's playTime, the saved track's buffer). ARM:
    //   src/io/profile_progress.cpp. Was func_020cc4f4.
    void writeBytes(const void* src, u32 count);
};

// EVIDENCE: SaveReader: SaveTables::load hands it to each table's load, which reads its fields through readBits (the same
//   register, crc, compared with the saved 32-bit value after the table); readBlockHeader reads the next block
//   and its 16-bit word (counted in blockCount, matches with 0x3a44 in goodBlocks). Was Unk_0204228c;
//   init/readBlockHeader/readBits were func_0204245c/func_02042354/func_0204228c.
struct SaveReader {
    u8* buffer;  // EVIDENCE: the bytes read from cardBackup (init, readBlockHeader). Was unk_00.
    u32 crcPolynomial;  // EVIDENCE: 0x04c11db7, as SaveWriter's. Was unk_04.
    u32 bitPos;  // EVIDENCE: the bit readBits reads next in buffer. Was unk_08.
    u32 bufferBits;  // EVIDENCE: buffer's size in bits (init: size << 3). Was unk_0C.
    u32 bufferBytes;  // EVIDENCE: the bytes read into buffer (readBlockHeader reads more past them). Was unk_10.
    u16 blockMarker;  // EVIDENCE: 0x3a44, compared with each block's 16-bit word (goodBlocks). Was unk_14.
    u32 blockSize;  // EVIDENCE: 0x100: readBlockHeader gives blockBitsLeft blockSize * 8 - 16. Was unk_18.
    u32 blockBitsLeft;  // EVIDENCE: readBits reads the next block's header when it is 0. Was unk_1C.
    u32 bytesLeft;  // EVIDENCE: what is left to read on the card (init's d). Was unk_20.
    u32 cardOffset;  // EVIDENCE: where the next cardBackup->read reads (init's c). Was unk_24.
    u8 failed;  // EVIDENCE: a cardBackup->read came up short (SaveTables::load resets the tables). Was unk_28.
    u32 crc;  // EVIDENCE: the CRC-like register; SaveTables::load compares it with the saved 32-bit value. Was unk_2C.
    u32 blockCount;  // EVIDENCE: readBlockHeader counts the blocks. Was unk_30.
    u32 goodBlocks;  // EVIDENCE: the blocks whose word is blockMarker (load: under 40% resets). Was unk_34.
    u32 bitsRead;  // EVIDENCE: every bit read (load: the table's size). Was unk_38.

    SaveReader() : buffer(NULL), crcPolynomial(0x04c11db7) {}
    void init(u32 size, u16 blockMarker_, u32 blockSize_, u32 cardOffset_, u32 bytesLeft_);
    void readBlockHeader();
    u32 readBits(u32 count);
    // EVIDENCE: p[i] = readBits(8) for count bytes (as writeBytes). ARM: src/io/profile_progress.cpp. Was func_020cc728.
    void readBytes(u32 count, void* dst);
};

// ---- SavedTracks and the objects of SaveTables (vtables 0x020dd2e0, 0x020dd2f0) ----

#include <nitro/code32.h>

// Its vtable has four empty (pure) slots after the destructors; the classes built on it fill them.
// EVIDENCE: SaveTable: the base of the ten objects SaveTables saves and loads; SaveTables::load calls each one's
//   load (vf3) with a SaveReader, SaveTables::save each one's save (vf4) with a SaveWriter, and both call reset (vf2)
//   to put back the defaults (the constructors call it too; ShopLocks' sets every flag, ProfileProgress's zeroes the
//   counts). Was Unk_02042710; reset/load/save were vf2/vf3/vf4.
struct SaveTable {
    // From the derived constructors (src/io/shop_locks.cpp): dirty 0, unk_05 1.
    SaveTable() : dirty(0), unk_05(1) {}
    virtual ~SaveTable() {}
    virtual void reset() = 0;
    virtual void load(SaveReader* reader) = 0;
    virtual void save(SaveWriter* writer) = 0;
    virtual u32 vf5() = 0;  // NOTE: 22, 0x84, 12, 410 by class; SaveTables::needsSavingMessage sums it over dirty tables (>= 400)

    // EVIDENCE: dirty: the setters set it, SaveTables::save writes only tables with it set and clears it, isDirty
    //   reports it (the options/profile menus refuse to leave while it is set). Was unk_04.
    u8 dirty;
    u8 unk_05;  // NOTE: 1 from the constructor; save/isDirty skip tables without it
};

// The type of the record's unk_04. It is an enumeration: where the ROM copies a record member by member into a local
// (0x020c06c4, src/menus/race_result_screens.cpp) it drops only the copies of bytes 0..3, which an enum at 4 gives and s32 does
// not (docs/2026-12-07_object_020bdbf0_notes.md, 0x020c06c4).
// REVISIT: no enumerator's name is known, so the values stay numbers and assignments from numbers cast.
// Was Unk_02093828_04.
enum TrackEnvironment { TrackEnvironment_None = 0 };

// Its functions are at 0x020935fc..0x02093890 (draft: docs/drafts/unk_020935ac.cpp.txt).
// EVIDENCE: a track's header: trackLoaderLoadTrack (ov002 0x0212a9d8) fills it from the track script's "Track"
//   table ("LapCount", "Environment", "TimeOfDay", "AuthorTime", "AuthorName"), trackLoaderPack/Unpack write it
//   before the pieces; RaceTrack keeps one, the 60 saved tracks are 60 of them (SavedTracks). Was Unk_02093828.
struct TrackInfo {
    TrackInfo();
    // EVIDENCE: sets lapCount, pieceCount, environment, timeOfDay and difficulty in one call (the track editor's start:
    //   1, 0, the environment, the time of day, 2). Was func_02093808.
    void setup(u8 lapCount_, u8 pieceCount_, s32 environment_, s32 timeOfDay_, s32 difficulty_);
    void copyFrom(const TrackInfo& other);
    BOOL isValidated();
    void stampDate();
    void setAuthorTime(s32 authorTime_);
    // EVIDENCE: authorRetries = authorRetries_ (at most 250) and the gold/silver/bronze retries authorRetries_ + 1, + 2, + 3 (0xff: none); the
    //   result screen calls it with the retries of the editor's platform test drive, as setAuthorTime with the time.
    //   Was func_020935fc.
    void setAuthorRetries(u8 authorRetries_);

    u8 lapCount;  // EVIDENCE: the "LapCount" key (trackLoaderLoadTrack). Was unk_00.
    // EVIDENCE: 1 a platform track, 0 a race track: isValidated wants authorRetries or authorTime by it, the result
    //   screen shows retries targets or the gold time by it, the editor test drive records retries or the time.
    //   Was unk_01.
    u8 isPlatform;
    u8 authorRetries;  // EVIDENCE: the retries of the editor's platform test drive (setAuthorRetries); 0xff none. Was unk_02.
    u8 pieceCount;  // EVIDENCE: trackLoaderPack counts the grid's pieces into it and writes that many. Was unk_03.
    TrackEnvironment environment;  // EVIDENCE: the "Environment" key; copied to RaceSetup::environment by 0x0204037c and 0x020404ac. Was unk_04.
    s32 timeOfDay;  // EVIDENCE: the "TimeOfDay" key; copied to RaceSetup::timeOfDay. Was unk_08.
    // EVIDENCE: TrackSettingsScreen's "DifficultyType" choice (DifficultyPractice..DifficultyExtreme) sets and shows
    //   it; setup gives 2. Was unk_0C.
    s32 difficulty;
    s32 authorTime;  // EVIDENCE: the "AuthorTime" key, through setAuthorTime. Was unk_10.
    char trackName[12];  // EVIDENCE: shown as a custom track's name where campaign tracks show getTrackName (src/overlay2/ov002_race_hud.cpp). Was unk_14.
    char authorName[12];  // EVIDENCE: the "AuthorName" key. Was unk_20.
    u32 year;  // EVIDENCE: stampDate (0x0209368c): ownerInfo's getDate (year, month, day). Was unk_2C.
    u32 month;  // EVIDENCE: see year. Was unk_30.
    u32 day;  // EVIDENCE: see year. Was unk_34.
    u32 hour;  // EVIDENCE: stampDate: vf7 (hour, minute, second). Was unk_38.
    u32 minute;  // EVIDENCE: see hour. Was unk_3C.
    u32 second;  // EVIDENCE: see hour. Was unk_40.
    s32 goldTime;  // EVIDENCE: authorTime + 0x2000 (setAuthorTime); read as gold beside silver and bronze (src/menus/race_result_screens.cpp), the HUD's target times (src/overlay2/ov002_race_hud.cpp). Was unk_44.
    s32 silverTime;  // EVIDENCE: goldTime + 0x3000; the silver time beside it. Was unk_48.
    s32 bronzeTime;  // EVIDENCE: silverTime + 0x5000; the bronze time beside it. Was unk_4C.
    u8 goldRetries;    // EVIDENCE: authorRetries + 1 (setAuthorRetries); getPlatformMedalTargets' gold, shown by the gold icon (135). Was unk_50.
    u8 silverRetries;  // EVIDENCE: goldRetries + 1; the silver target. Was unk_51.
    u8 bronzeRetries;  // EVIDENCE: silverRetries + 1; the bronze target. Was unk_52.
};

// The table of 60 records (TrackInfo) and two save buffers (src/io/saved_tracks.cpp, all ARM code). The records are
// read back from a buffer's bits (bitPos: the bit position); the buffers go through SaveWriter / SaveReader to
// 0xd00 + slot * 0x1fc of the object behind cardBackup (0x8500 + slot * 0x1fc: the second copy).
// EVIDENCE: the saved tracks: 60 TrackInfo records (infos) with their packed data in the save, slot by slot through
//   SavedTrackSlots; TrackEditor::saveTrack stores the grid with storeTrack, loadTrack reads it with readTrack; the
//   save/load screens (SavedTrackScreen, LoadChallengeScreen) list savedCount() records by getInfo. Was
//   Unk_02042720.
struct SavedTracks {
    SavedTracks() : needsRepair(0) {}
    virtual ~SavedTracks() {}

    // One bit from buf at bitPos. readBits goes through it: with the bit's expression written in readBits' loop the
    // 1-bit read of 0x020d0ec8 takes other scratch registers.
    u32 readBit(const u8* buf) {
        u32 bit = (buf[bitPos >> 3] & (1u << (bitPos & 7))) >> (bitPos & 7);
        bitPos++;
        return bit;
    }

    // count bits from buf at bitPos, the first one lowest.
    u32 readBits(const u8* buf, u32 count) {
        u32 v = 0;
        for (u32 i = 0; i < count; i++) {
            v |= readBit(buf) << i;
        }
        return v;
    }

    u32 readU32(const u8* buf);
    void parseInfo(const u8* buf, TrackInfo* out);
    void setPackedTrackName(u8* dst, const u8* src);
    void deleteTrack(int slot);
    int repairCopy();
    int writeTrack();
    void storeTrack(int slot, u32 pendingSize_, const u8* src);
    u8* readCopy(int slot, u16* size, s32* error, u8 second);
    u8* readTrack(int repairSlot_, u16* size, s32* error);
    void getInfo(int slot, TrackInfo* out);
    u8 getPieceCount(int slot);
    s32 getEnvironment(int slot);
    BOOL hasFreeSlot();
    u32 freeSlotCount();
    int savedCount();
    int loadHeaders();

    u8 trackBuffer[0x21c];  // EVIDENCE: readCopy reads a slot's data into it; storeTrack copies the data to write. Was unk_004.
    u8 backupBuffer[0x21c];  // EVIDENCE: the good second copy readTrack found, for repairCopy to write back. Was unk_220.
    u32 pendingIndex;  // EVIDENCE: storeTrack's slot index, written by writeTrack. Was unk_43C.
    u32 pendingSize;  // EVIDENCE: storeTrack's data size, written by writeTrack. Was unk_440.
    u8 needsRepair;  // EVIDENCE: readTrack set it when the first copy failed its check and the second was good. Was unk_444.
    u32 repairSlot;  // EVIDENCE: the slot of backupBuffer (readTrack). Was unk_448.
    u16 repairSize;  // EVIDENCE: the size of backupBuffer (readTrack). Was unk_44C.
    TrackInfo infos[60];  // EVIDENCE: the 60 tracks' headers (parseInfo; getInfo copies one). Was unk_450.
    u32 bitPos;  // EVIDENCE: the bit position readBit reads at. Was unk_1800.
};

#include <nitro/codereset.h>

#define UNK_02042710_CLASS(name, size)              \
    struct name : SaveTable {                    \
        name();                                     \
        virtual void reset();                         \
        virtual void load(SaveReader* r);          \
        virtual void save(SaveWriter* w);          \
        virtual u32 vf5();                          \
        u8 unk_08[(size) - 8];                      \
    }

// The first save table (src/io/profile.cpp): vf5 gives 22; overlay code reads and sets the fields through the
// plain functions there.
// EVIDENCE: Profile: a player profile's own settings, the first of the three tables per profile (SaveTables::tables
//   [profile * 3]): the profile's name (the profile select's item text, "ProfileNameButton"), whether the slot is in
//   use ("ProfileSelectNewSlot" when not), its language, the control, display and sound options' choices, the hot
//   seat players' names and the car skin per environment (VehicleSelectScreen). Was Unk_020b00a4.
//   Its partial views, replaced by it (V3): Was Unk_02092458_Rec, Unk_02093194_Rec, Unk_020942c0_Rec, Unk_020957d4_Rec,
//   Unk_02098704_Rec, Unk_020a759c_Rec, Unk_020bdbf0_Names, Unk_ov003_02100bfc_Profile, Unk_ov003_02106e70_Profile,
//   Unk_ov003_0211c938_Profile, Unk_ov002_0210bddc_SaveEntry.
struct Profile : SaveTable {
    Profile();
    virtual ~Profile();
    virtual void reset();
    virtual void load(SaveReader* reader);
    virtual void save(SaveWriter* writer);
    virtual u32 vf5();

    u8 unk_06;  // NOTE: 1 bit, 1 by default; no reader found
    // EVIDENCE: the language select shows and sets it (profileSetLanguage); ProfileSlotMenuScreen's play sets the
    //   texts' language from it (-1: none yet, the texts' one is stored). 3 bits; 7 is kept as -1. Was unk_08.
    s32 language;
    // EVIDENCE: ControlOptionsScreen's "ControlRight" (choice 0) when 1, "ControlLeft" when 0; the race's
    //   controlScheme is rightHanded == 0 (src/overlay2/ov002_editor_ui.cpp). Was unk_0C.
    u8 rightHanded;
    u8 unk_0D;  // NOTE: 1 bit, 1 by default; no reader found
    u8 unk_0E;  // NOTE: 1 bit, 0 by default; no reader found
    // EVIDENCE: ControlOptionsScreen's "RumbleOn" (choice 0) when 1; the Rumble Pak object (src/core/car_rumble.cpp)
    //   rumbles only while it is set. Was unk_0F.
    u8 rumble;
    // EVIDENCE: InGameMode::enter (src/core/in_game_mode.cpp) puts the main (3D) screen at the bottom unless it is set
    //   (setMainOnBottom(mainOnTop == 0)); 1 bit, 1 by default; nothing sets it. Was unk_10.
    u8 mainOnTop;
    // EVIDENCE: DisplayOptionsScreen's "StadiumCamera", "DesertCamera", "RallyCamera" (0 "CameraTypeChase1", 1
    //   "CameraTypeBumper", 2 "CameraTypeChase2"), by environment; the race's camera switch stores its choice here
    //   (profileSetCamera, src/overlay2/ov002_camera_manager.cpp). Was unk_14.
    s32 cameras[3];
    u8 unk_20;  // NOTE: 1 bit, 1 by default; no reader found. Was unk_20[0].
    u8 unk_21;  // NOTE: 1 bit, 1 by default; no reader found. Was unk_20[1].
    // EVIDENCE: DisplayOptionsScreen's "OpponentNamesOn" (choice 0) when 1 (profileSetShowOpponentNames); in a network
    //   race PlayerCar makes the other players' name texts only while it is set (src/overlay2/ov002_player_car.cpp). Was
    //   unk_20[2].
    u8 showOpponentNames;
    // EVIDENCE: FrontEndMode::enter and the state 3 entered from 0x55 turn the music on or off by it
    //   (audioManagerSetMusicOn). Was unk_20[3] (unk_23 in the partial views).
    u8 menuMusic;
    // EVIDENCE: FrontEndMode::enter turns the sounds on or off by it (audioManagerSetSoundsOn). Was unk_20[4].
    u8 menuSounds;
    // EVIDENCE: InGameMode::enter (src/core/in_game_mode.cpp) turns the music on or off by it (audioManagerSetMusicOn).
    //   Was unk_20[5] (unk_25 in the partial views).
    u8 raceMusic;
    // EVIDENCE: InGameMode::enter turns the sounds on or off by it (audioManagerSetSoundsOn). Not saved. Was
    //   unk_20[6].
    u8 raceSounds;
    // EVIDENCE: both modes' enter turn the ambient sounds on or off by it (audioManagerSetAmbientOn). Not saved. Was
    //   unk_20[7].
    u8 ambient;
    // EVIDENCE: SoundOptionsScreen's "SoundModeStereo" (0), "SoundModeSurround" (1), "SoundModeHeadphones" (2); the
    //   modes give soundSystem->setSoundMode 1, 2, 3 from it. 2 bits; 3 is kept as 0. Was unk_28.
    s32 soundMode;
    // EVIDENCE: the slot holds a profile: ProfileSelectScreen lists it by name (else "ProfileSelectNewSlot"), refuses
    //   to leave on a profile without it ("ProfileMissingErrorTitle"); set when the name entry stores a name, the
    //   backup's free slot is the first without it. Was unk_2C.
    u8 inUse;
    // EVIDENCE: the profile's name: the name entry stores it (profileSetName), the profile select's item text, the
    //   network name (startChild), a saved track's authorName. Up to 10 characters. Was unk_2D.
    char name[11];
    // EVIDENCE: the hot seat players' names: HotSeatPlayersScreen's eight name buttons, "HotSeatPlayer",
    //   "HotSeatWinner"; HotSeatSetupScreen sets the first to name and the others to "HotseatDefault". Was unk_38.
    char hotSeatNames[8][11];
    u8 unk_90;  // NOTE: 1 bit, 1 by default; DeleteDataScreen sets it (profileSetUnk90) after a reset; no reader found
    s32 unk_94;  // NOTE: 7 bits, 0 by default; no reader found
    // EVIDENCE: VehicleSelectScreen shows and sets each environment's car's skin ("%d/%d" of 16, skipping the ones
    //   isSkinLocked refuses; profileGetCarSkin, profileSetCarSkin); raceSetupSetRace gives it to the local player
    //   (raceSetupAddPlayer's car) and picks the ghosts' others. Was unk_98.
    s32 carSkins[3];
    // EVIDENCE: the next race's time of day (RaceSetup::timeOfDay): raceSetupSetRace and the hot seat setup take it
    //   and move it on, 0..2. Was unk_A4.
    //   u32: both wrap it with an unsigned compare (> 2), src/race/race_setup.cpp's needs the type.
    u32 nextTimeOfDay;
};
// The third save table (src/io/profile_progress.cpp). The 15-entry tables are indexed a * 3 + b (a < 5, b < 3), the 90-entry
// ones b * 15 + a * 5 + c; "mode" arguments go through one mapping to 0..4 (src/io/profile_progress.cpp).
// EVIDENCE: ProfileProgress: a profile's progress, the third of its three tables (SaveTables::tables[profile * 3 +
//   2]): its coppers ("[%uc]" on the profile screens, spent by the shop), medal counts and medals per track, best
//   times and retries, and the statistics pages' counts ("StatisticsPlayTime", "StatisticsRacesWon", ...);
//   RaceResultScreen's saveMedal/saveRecord write it. Was Unk_020cc8b0.
struct ProfileProgress : SaveTable {
    ProfileProgress();
    virtual void reset();
    virtual void load(SaveReader* reader);
    virtual void save(SaveWriter* writer);
    virtual u32 vf5();
    void splitChallengeIndex(u32 kind, u32 index, u32* environment, u32* difficulty, u8* challenge);
    void setTrackSaved();
    void countRaceLost();
    void countRaceWon();
    u32 getFavouriteNetworkMode();
    void countNetworkMode(u32 networkMode);
    BOOL getFavouriteChallenge(u32 kind, u32* environment, u32* difficulty, u8* challenge);
    u32 getFavouriteEnvironment();
    BOOL hasRacedEveryEnvironment();
    void countFinish(int mode);
    void countChallenge(int mode);
    void countReset(int mode);
    void addPlayTime(int mode, s32 time);
    BOOL recordPuzzleTime(u32 difficulty, u32 challenge, s32 time);
    s32 getPuzzleBestTime(u32 difficulty, u32 challenge);
    BOOL recordPlatformRetries(int mode, u32 difficulty, u32 challenge, u8 retries);
    u8 getPlatformBestRetries(int mode, u32 difficulty, u32 challenge);
    BOOL recordRaceTime(u32 environment, u32 difficulty, u32 challenge, s32 time);
    s32 getRaceBestTime(u32 environment, u32 difficulty, u8 challenge);
    u8 getMedals(int mode, u32 environment, u32 difficulty, u8 challenge);
    u32 awardMedal(u32 medal, int mode, u32 environment, u32 difficulty, u8 challenge);
    u32 getMedalCount(u32 medal, int mode);
    u32 spendCoppers(u32 amount);
    u32 addCoppers(u32 amount, u32 mode);
    u32 getCoppers(u32 kind);

    // The statistics pages' counts (StatisticsPageScreen), by mode index (0 race, 1 puzzle, 2 platform, 4 network).
    s32 playTime[5];  // EVIDENCE: "StatisticsPlayTime" ("StatisticsRaceTime" for puzzle); addPlayTime adds raceHud's raceTime. Was unk_08.
    u32 resetCount[3];  // EVIDENCE: "StatisticsResetCount"; countReset on the restart key (src/race/update_race.cpp). Was unk_1C.
    u32 challengeCount[5];  // EVIDENCE: "StatisticsNumChallenges" ("StatisticsNumRaces" for network); countChallenge at the race's start. Was unk_28.
    u32 finishCount[3];  // EVIDENCE: "StatisticsFinishCount"; countFinish from RaceResultScreen::saveRecord. Was unk_3C.
    u32 raceCoppers;  // EVIDENCE: addCoppers' share of race modes 1 and 3; getCoppers(0) ("StatisticsCoppers"). Was unk_48.
    u32 platformCoppers;  // EVIDENCE: addCoppers' share of mode 8 (platform); getCoppers(2). Was unk_4C.
    u32 puzzleCoppers;  // EVIDENCE: addCoppers' share of mode 7 (puzzle); getCoppers(1). Was unk_50.
    u32 networkCoppers;  // EVIDENCE: addCoppers' share of mode 2 (network); getCoppers(4) on the performance page. Was unk_54.
    // EVIDENCE: the coppers to spend: every addCoppers adds to it, spendCoppers takes the shop's prices from it, the
    //   profile screens show it ("[%uc]", getCoppers(3)); 99999 under the "Coppers" cheat. Was unk_58.
    u32 coppers;
    // EVIDENCE: medals won by mode index (0 race, 1 puzzle, 2 platform) and medal (0 gold, 1 silver, 2 bronze, 3
    //   author: RaceResultScreen::saveMedal); awardMedal counts, getMedalCount reads; the menus' medal counts and the
    //   unlock conditions (requiredMedals). Was unk_5C.
    u32 medalCounts[3][4];
    s32 raceBestTimes[90];  // EVIDENCE: the best time per race track (recordRaceTime keeps the lower; the HUD's "Best"). Was unk_8C.
    u8 platformBestRetries[15];  // EVIDENCE: the fewest retries per platform track (recordPlatformRetries; 0xff none). Was unk_1F4.
    s32 puzzleBestTimes[15];  // EVIDENCE: the best time per puzzle track (recordPuzzleTime keeps the lower). Was unk_204.
    // EVIDENCE: the medals won per race track, a bit each (1 author, 2 gold, 4 silver, 8 bronze: awardMedal); the
    //   track lists' medal icons (getMedals). Was unk_240.
    u8 raceMedals[90];
    u8 platformMedals[15];  // EVIDENCE: as raceMedals, per platform track (mode index 2). Was unk_29A.
    u8 puzzleMedals[15];  // EVIDENCE: as raceMedals, per puzzle track (mode index 1). Was unk_2A9.
    u16 raceFinishes[90];  // EVIDENCE: each recordRaceTime counts one; "StatisticsFavouriteEnvironment"/"...Challenge" pick the most. Was unk_2B8.
    u16 platformFinishes[15];  // EVIDENCE: each recordPlatformRetries counts one; the favourite platform challenge. Was unk_36C.
    u16 puzzleFinishes[15];  // EVIDENCE: each recordPuzzleTime counts one; the favourite puzzle challenge. Was unk_38A.
    u16 unk_3A8[90];  // NOTE: getFavouriteChallenge's kind 4 counts; nothing found adds to it
    u8 trackSaved;  // EVIDENCE: set by setTrackSaved when the editor stores a track (src/editor/track_editor.cpp); isPuzzleModeOpen. Was unk_45C.
    u32 networkModeCounts[3];  // EVIDENCE: countNetworkMode per network race's mode; "StatisticsFavouriteMode" (getFavouriteNetworkMode). Was unk_460.
    u32 racesWon;  // EVIDENCE: "StatisticsRacesWon"; countRaceWon when the local player wins a network race. Was unk_46C.
    u32 racesLost;  // EVIDENCE: "StatisticsRacesLost"; countRaceLost otherwise. Was unk_470.
};

// Three tables of flags (3 x 64, 48 and 49 bytes), saved and loaded one bit each; src/io/shop_locks.cpp.
// EVIDENCE: ShopLocks: one flag per BlockShop entry (per environment, 64 each), TrackShop entry (48) and SkinShop
//   entry (49), matching Progression's tables; reset sets them all (locked), the purchase screen clears the bought
//   thing's (src/overlay3/shop_purchase_confirm.cpp: "ShopConfirmPurchase", then setTrackLock/setBlockLock/setSkinLock(i, 0)),
//   and getTrackShopEntry & co. call an entry owned when its flag is 0. Was Unk_020c5cdc (its getters/setters were
//   func_020c5aa0/88/7c/68/5c/48).
struct ShopLocks : SaveTable {
    ShopLocks();
    virtual void reset();
    virtual void load(SaveReader* reader);
    virtual void save(SaveWriter* writer);
    virtual u32 vf5();
    u8 getBlockLock(u32 environment, u32 blockIndex);
    void setBlockLock(u32 environment, u32 blockIndex, u8 locked);
    u8 getTrackLock(u32 trackIndex);
    void setTrackLock(u32 trackIndex, u8 locked);
    u8 getSkinLock(u32 skinIndex);
    void setSkinLock(u32 skinIndex, u8 locked);

    u8 blockLocks[3][64];  // EVIDENCE: blockLocks: getBlockLock/setBlockLock. Was unk_06.
    u8 trackLocks[48];     // EVIDENCE: trackLocks: getTrackLock/setTrackLock. Was unk_C6.
    u8 skinLocks[49];      // EVIDENCE: skinLocks: getSkinLock/setSkinLock. Was unk_F6.
};
// The fourth save table (src/io/saved_track_slots.cpp): 60 slots of 10 bits; saveTables->tables[9]. vf5 gives 410.
// EVIDENCE: the slots of the 60 saved tracks: SavedTracks reads, stores and deletes a track through these slots (the
//   n-th used one, savedTrackSlotsFind) and counts them (savedTrackSlotsCount: savedCount, freeSlotCount). Was
//   Unk_020b5344.
struct SavedTrackSlots : SaveTable {
    SavedTrackSlots();
    virtual ~SavedTrackSlots();
    virtual void reset();
    virtual void load(SaveReader* reader);
    virtual void save(SaveWriter* writer);
    virtual u32 vf5();

    u16 sizes[60];  // EVIDENCE: each slot's saved data size (10 bits), 0 for a free slot; SavedTracks::storeTrack sets it. Was unk_06.
};

// EVIDENCE: SaveTableEntry: one of SaveTables' ten slots (a SaveTable and where its data lies). Was Unk_02042600_Entry.
struct SaveTableEntry {
    SaveTable* table;  // EVIDENCE: table: the object made by SaveTables' constructor. Was unk_00.
    u32 offset;        // EVIDENCE: offset: where its data starts (SaveTables::load sets it, save writes there). Was unk_04.
    u32 size;          // EVIDENCE: size: its data's size in bytes (set by load). Was unk_08.
    u32 objectSize;    // EVIDENCE: objectSize: sizeof the table's object (copyProfile copies that much). Was unk_0C.
    SaveTableEntry() : table(NULL), offset(0), size(0), objectSize(0) {}
};

// EVIDENCE: SaveTables: holds the ten SaveTables (three per profile, entries 3i..3i + 2, and one shared, entry 9) and
//   saves (save), loads (load) and erases (erase) them on the object behind cardBackup; the save screen
//   (src/menus/save_screen.cpp, "savescreen") calls load for job 0, save for 1 and 2 ("Saving"), erase for 3
//   ("Deleting"), canReadStorage for 4. Was Unk_02042600 (global data_020f361c, now saveTables).
//   Its partial views, replaced by it (V3): Was Unk_ov002_0210bddc_Save.
struct SaveTables {
    u8 unk_00;
    u8 hasProfile;  // Was unk_01. EVIDENCE: set to 1 when the profile screen is entered (profile_select.cpp:106); read to decide whether to load profile-specific settings (menu sounds/music/language/ambient) in front_end_mode.cpp:122, load_save_state.cpp:48, language_select.cpp:246/260.
    u8 profile;
    SaveTableEntry tables[10];  // EVIDENCE: tables. Was unk_04.

    SaveTables();
    ~SaveTables();
    void copyProfile(int to, int from);
    int load();
    int save();
    BOOL erase();
    BOOL canReadStorage();
    BOOL needsSavingMessage();
    BOOL isDirty();
};

extern "C" SaveTables* saveTables;

#endif
