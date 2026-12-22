// 0x02041c40..0x02041e40 (.text): one translation unit, Thumb.
//
// The save tables' save and checks (src/io/save_tables.h). It is a file of its own: 0x02041d50 calls the writer's
// 0x02041f34 (src/io/save_tables_load.cpp), which the compiler would inline if they were in one file. The object's functions
// come in the reverse of their order here.
// Names are placeholders except where an EVIDENCE comment gives the reason for one.
#include <nitro/types.h>
#include <string.h>

#include "save_tables.h"

// EVIDENCE: save: writes every dirty table through a SaveWriter (then its 32-bit check value) and clears dirty; the save
//   screen calls it for its "Saving" jobs (src/menus/save_screen.cpp). Nothing while a cheat is on. Was func_02041d50.
//   Workbench session 20261217-135433 (editor, no cheats, a track saved to a new slot): SaveScreen::update calls it at
//   f5944 (after TrackEditor::saveTrack f5909); it writes ProfileProgress (f5944) and SavedTrackSlots (f5951) through
//   SaveWriter (writeBits, flush f5948..5951).
int SaveTables::save() {
    if (savedTracks->repairCopy() == 1) {
        return 1;
    }
    if (progression->cheats != 0) {
        return 0;
    }
    for (u32 i = 0; i < 10; i++) {
        SaveTable* table = tables[i].table;
        if (table != NULL && table->unk_05 && table->dirty) {
            SaveWriter w(tables[i].offset, tables[i].size);
            table->save(&w);
            w.writeBits(w.crc, 32);
            w.flush();
            if (w.failed) {
                delete[] w.buffer;
                return 1;
            }
            table->dirty = 0;
            delete[] w.buffer;
        }
    }
    return 0;
}

// EVIDENCE: erase: writes zeros over the whole storage and marks every table dirty; the save screen's "Deleting" job.
//   Was func_02041cf0.
BOOL SaveTables::erase() {
    u32 size = cardBackup->getSize();
    u8* buf = new u8[size];
    memset(buf, 0, size);
    if (cardBackup->write(0, buf, size) == 0) {
        delete[] buf;
        return TRUE;
    }
    delete[] buf;
    for (u32 i = 0; i < 10; i++) {
        if (tables[i].table != NULL) {
            tables[i].table->dirty = 1;
        }
    }
    return FALSE;
}

// EVIDENCE: canReadStorage: TRUE when a one-byte read of the storage returns one byte; the save screen's job 4 reports
//   error 2 otherwise. Was func_02041cc8.
BOOL SaveTables::canReadStorage() {
    u8 b;
    if (cardBackup->read(0, &b, 1) == 1) {
        return TRUE;
    }
    return FALSE;
}

// EVIDENCE: TRUE when the dirty tables' vf5 values add up to 400 or more (FALSE under a cheat); when FALSE
//   SaveScreen::enter's job 1 saves at once, without the "Saving" message and the loading screen that step 0 shows
//   (src/menus/save_screen.cpp). Was func_02041c78.
BOOL SaveTables::needsSavingMessage() {
    u32 n = 0;
    if (progression->cheats != 0) {
        return FALSE;
    }
    for (u32 i = 0; i < 10; i++) {
        SaveTable* table = tables[i].table;
        if (table != NULL && table->unk_05 && table->dirty) {
            n += table->vf5();
        }
    }
    if (n >= 400) {
        return TRUE;
    }
    return FALSE;
}

// EVIDENCE: isDirty: some table has unsaved changes; the options and profile menus refuse to leave while it is TRUE
//   (src/overlay3/options_menu.cpp, src/overlay3/profile_menu.cpp: a message, then the save screen 0x55).
//   Was func_02041c40.
BOOL SaveTables::isDirty() {
    if (progression->cheats != 0) {
        return FALSE;
    }
    for (u32 i = 0; i < 10; i++) {
        SaveTable* table = tables[i].table;
        if (table != NULL && table->unk_05 && table->dirty) {
            return TRUE;
        }
    }
    return FALSE;
}
