// 0x0205cc9c..0x0205d1ac (.text), 0x020de6c8..0x020de760 (.data), 0x020f5730 (.bss, cardBackupObject): one
// translation unit, Thumb.
//
// The object behind cardBackup, which the save tables (src/io/save_tables.h) read and write through: the backup
// memory of the card. CardBackup owns a device object made by identify for one of five backup types
// (EEPROM 4/64/512 kbit, flash 2 Mbit, FRAM 256 kbit) and reads, writes and sizes the backup while holding the
// card's backup lock. Its interface CardBackupBase has the five slots pure; BackupHolder under it keeps
// cardBackup pointing at the one object. The object's functions come in the reverse of their order here, then the
// copies of the inline functions its vtables need.
// Names are placeholders except where an EVIDENCE comment gives the reason for one.
#include <nitro.h>

// The card's backup lock, held for the life of the object (an OS lock id; OS_LOCK_ID_ERROR when none).
// EVIDENCE: OS_GetLockID + CARD_LockBackup in the constructor, CARD_UnlockBackup + OS_ReleaseLockID in the
//   destructor. Was Unk_0205cc9c_Lock.
struct BackupLock {
    s32 lockId;  // Was unk_00. lock ID from OS_GetLockID, used with CARD_LockBackup/UnlockBackup.
    BackupLock() : lockId(OS_LOCK_ID_ERROR) {
        lockId = OS_GetLockID();
        CARD_LockBackup((u16)lockId);
    }
    ~BackupLock() {
        if (lockId != OS_LOCK_ID_ERROR) {
            CARD_UnlockBackup((u16)lockId);
            OS_ReleaseLockID((u16)lockId);
        }
    }
};

// ---- BackupHolder and CardBackupBase (vtables 0x020de750, 0x020de72c) ----
// The base keeps cardBackup pointing at the object while it lives.
// REVISIT: the base is a class template only because that gives the ROM's order of its destructor copies (the
// deleting one after the interface's, the other one last); with a plain class they come first. A singleton
// template of the original (with cardBackup as its static member?) would fit; check other singletons for it.
// The interface declares no destructor for the same reason.

struct CardBackupBase;
extern CardBackupBase* cardBackup;

// EVIDENCE: its constructor points cardBackup at the object, its destructor clears it; the object is the card's
//   backup memory (CARD_LockBackup, CARD_ReadEeprom / CARD_WriteAndVerifyEeprom, ... below). Was Unk_020de750_T.
template <class T>
struct BackupHolder {
    BackupHolder() { cardBackup = (T*)this; }
    virtual ~BackupHolder() { cardBackup = 0; }
};

// EVIDENCE: the interface behind cardBackup (its one implementation CardBackup); the save tables size, read and
//   write the card's backup through it. Slot names: CardBackup's bodies. Was Unk_020f362c.
struct CardBackupBase : BackupHolder<CardBackupBase> {
    virtual u32 getSize() = 0;  // EVIDENCE: CARD_GetBackupTotalSize(); the save tables bound their reads and writes by it. Was vf2.
    virtual u32 read(u32 src, void* dst, u32 len) = 0;  // EVIDENCE: the device's CARD_Read{Eeprom,Flash,Fram}(src, dst, len); len, or 0 on failure; SaveReader reads with it. Was vf3.
    virtual BOOL write(u32 dst, const void* src, u32 len) = 0;  // EVIDENCE: the device's CARD_WriteAndVerify{Eeprom,Flash,Fram}; SaveWriter writes with it. Was vf4.
    // EVIDENCE: keeps a flag: the save screen (state 0x55) sets 1 on enter and 0 on leave or error; NitroMain does not
    //   PM_GoSleepMode on a closed lid while isBusy() is set. Was vf5.
    virtual void setBusy(u8 busy_) = 0;
    virtual u8 isBusy() = 0;  // EVIDENCE: returns setBusy's flag (NitroMain's lid check). Was func_0204382c.
};

// ---- the devices (vtables 0x020de71c, 0x020de70c, 0x020de6fc, 0x020de6ec) ----

// EVIDENCE: the per-type reader/writer CardBackup::identify makes: EEPROM, flash or FRAM (CARD_Read*/
//   CARD_WriteAndVerify* below). Was Unk_020de71c.
struct BackupDevice {
    virtual u32 read(u32 src, void* dst, u32 len) = 0;  // Was vf0.
    virtual BOOL write(u32 dst, const void* src, u32 len) = 0;  // Was vf1.
};

// EVIDENCE: CARD_IsBackupEeprom, CARD_ReadEeprom, CARD_WriteAndVerifyEeprom. Was Unk_020de70c.
struct EepromDevice : BackupDevice {
    virtual u32 read(u32 src, void* dst, u32 len) {
        if (CARD_IsBackupEeprom() && CARD_ReadEeprom(src, dst, len)) {
            return len;
        }
        return 0;
    }
    virtual BOOL write(u32 dst, const void* src, u32 len) {
        if (CARD_IsBackupEeprom() && CARD_WriteAndVerifyEeprom(dst, src, len)) {
            return TRUE;
        }
        return FALSE;
    }
};

// EVIDENCE: CARD_IsBackupFlash, CARD_ReadFlash, CARD_WriteAndVerifyFlash. Was Unk_020de6fc.
struct FlashDevice : BackupDevice {
    virtual u32 read(u32 src, void* dst, u32 len) {
        if (CARD_IsBackupFlash() && CARD_ReadFlash(src, dst, len)) {
            return len;
        }
        return 0;
    }
    virtual BOOL write(u32 dst, const void* src, u32 len) {
        if (CARD_IsBackupFlash() && CARD_WriteAndVerifyFlash(dst, src, len)) {
            return TRUE;
        }
        return FALSE;
    }
};

// EVIDENCE: CARD_IsBackupFram, CARD_ReadFram, CARD_WriteAndVerifyFram. Was Unk_020de6ec.
struct FramDevice : BackupDevice {
    virtual u32 read(u32 src, void* dst, u32 len) {
        if (CARD_IsBackupFram() && CARD_ReadFram(src, dst, len)) {
            return len;
        }
        return 0;
    }
    virtual BOOL write(u32 dst, const void* src, u32 len) {
        if (CARD_IsBackupFram() && CARD_WriteAndVerifyFram(dst, src, len)) {
            return TRUE;
        }
        return FALSE;
    }
};


// ---- CardBackup (vtable 0x020de6c8) ----

// EVIDENCE: the card's backup memory: CARD_Init, CARD_IdentifyBackup for the type NitroMain gives (2: EEPROM
//   512 kbit), CARD_GetBackupTotalSize and the device's CARD_Read*/CARD_WriteAndVerify* under CARD_LockBackup.
//   Was Unk_0204382c.
struct CardBackup : CardBackupBase {
    BackupDevice* device;  // EVIDENCE: identify's EepromDevice/FlashDevice/FramDevice; read/write go through it. Was unk_04.
    u8 busy;               // EVIDENCE: setBusy/isBusy's flag. Was unk_08.

    CardBackup();
    virtual ~CardBackup();
    virtual u32 getSize();
    virtual u32 read(u32 src, void* dst, u32 len);
    virtual BOOL write(u32 dst, const void* src, u32 len);
    virtual void setBusy(u8 busy_);
    virtual u8 isBusy();  // src/core/startup_globals.cpp
    // EVIDENCE: makes the device for type 0..4 and CARD_IdentifyBackup(EEPROM 4/64/512 kbit, FLASH 2 Mbit, FRAM
    //   256 kbit); NitroMain calls it with 2. Was func_0205cdd0.
    void identify(u32 type);
};

// Made on first use by NitroMain (src/core/nitro_main.cpp).
// EVIDENCE: NitroMain's getCardBackup() makes the CardBackup here and calls identify(2) on it. Was data_020f5730.
CardBackup* cardBackupObject;

CardBackup::CardBackup() : device(0), busy(0) {
    CARD_Init();
}

CardBackup::~CardBackup() {
    delete device;
}

void CardBackup::identify(u32 type) {
    CARDBackupType backupType = CARD_BACKUP_TYPE_EEPROM_4KBITS;
    switch (type) {
    case 0:
        device = new EepromDevice();
        break;
    case 1:
        backupType = CARD_BACKUP_TYPE_EEPROM_64KBITS;
        device = new EepromDevice();
        break;
    case 2:
        backupType = CARD_BACKUP_TYPE_EEPROM_512KBITS;
        device = new EepromDevice();
        break;
    case 3:
        backupType = CARD_BACKUP_TYPE_FLASH_2MBITS;
        device = new FlashDevice();
        break;
    case 4:
        backupType = CARD_BACKUP_TYPE_FRAM_256KBITS;
        device = new FramDevice();
        break;
    }
    BackupLock lock;
    if (lock.lockId != OS_LOCK_ID_ERROR) {
        CARD_IdentifyBackup(backupType);
    }
}

u32 CardBackup::getSize() {
    BackupLock lock;
    return CARD_GetBackupTotalSize();
}

u32 CardBackup::read(u32 src, void* dst, u32 len) {
    BackupLock lock;
    if (device != 0) {
        return device->read(src, dst, len);
    }
    return 0;
}

BOOL CardBackup::write(u32 dst, const void* src, u32 len) {
    BackupLock lock;
    if (device != 0) {
        return device->write(dst, src, len);
    }
    return FALSE;
}

void CardBackup::setBusy(u8 busy_) {
    busy = busy_;
}
