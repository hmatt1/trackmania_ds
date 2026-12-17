// 0x0205cc9c..0x0205d1ac (.text), 0x020de6c8..0x020de760 (.data), 0x020f5730 (.bss, data_020f5730): one
// translation unit, Thumb.
//
// The object behind data_020f362c, which the save tables (src/unk_02042600.h) read and write through: the backup
// memory of the card. Unk_0204382c owns a device object made by func_0205cdd0 for one of five backup types
// (EEPROM 4/64/512 kbit, flash 2 Mbit, FRAM 256 kbit) and reads, writes and sizes the backup while holding the
// card's backup lock. Its interface Unk_020f362c has the five slots pure; BackupHolder under it keeps
// data_020f362c pointing at the one object. The object's functions come in the reverse of their order here, then the
// copies of the inline functions its vtables need.
// Names are placeholders: an address, a vtable slot or an offset, nothing about what a thing is for.
#include <nitro.h>

// The card's backup lock, held for the life of the object (an OS lock id; OS_LOCK_ID_ERROR when none).
struct Unk_0205cc9c_Lock {
    s32 unk_00;
    Unk_0205cc9c_Lock() : unk_00(OS_LOCK_ID_ERROR) {
        unk_00 = OS_GetLockID();
        CARD_LockBackup((u16)unk_00);
    }
    ~Unk_0205cc9c_Lock() {
        if (unk_00 != OS_LOCK_ID_ERROR) {
            CARD_UnlockBackup((u16)unk_00);
            OS_ReleaseLockID((u16)unk_00);
        }
    }
};

// ---- BackupHolder and Unk_020f362c (vtables 0x020de750, 0x020de72c) ----
// The base keeps data_020f362c pointing at the object while it lives.
// REVISIT: the base is a class template only because that gives the ROM's order of its destructor copies (the
// deleting one after the interface's, the other one last); with a plain class they come first. A singleton
// template of the original (with data_020f362c as its static member?) would fit; check other singletons for it.
// The interface declares no destructor for the same reason.

struct Unk_020f362c;
extern Unk_020f362c* data_020f362c;

// EVIDENCE: its constructor points data_020f362c at the object, its destructor clears it; the object is the card's
//   backup memory (CARD_LockBackup, CARD_ReadEeprom / CARD_WriteAndVerifyEeprom, ... below). Was Unk_020de750_T.
template <class T>
struct BackupHolder {
    BackupHolder() { data_020f362c = (T*)this; }
    virtual ~BackupHolder() { data_020f362c = 0; }
};

struct Unk_020f362c : BackupHolder<Unk_020f362c> {
    virtual u32 vf2() = 0;
    virtual u32 vf3(u32 src, void* dst, u32 len) = 0;
    virtual BOOL vf4(u32 dst, const void* src, u32 len) = 0;
    virtual void vf5(u8 v) = 0;
    virtual u8 func_0204382c() = 0;
};

// ---- the devices (vtables 0x020de71c, 0x020de70c, 0x020de6fc, 0x020de6ec) ----

struct Unk_020de71c {
    virtual u32 vf0(u32 src, void* dst, u32 len) = 0;
    virtual BOOL vf1(u32 dst, const void* src, u32 len) = 0;
};

struct Unk_020de70c : Unk_020de71c {
    virtual u32 vf0(u32 src, void* dst, u32 len) {
        if (CARD_IsBackupEeprom() && CARD_ReadEeprom(src, dst, len)) {
            return len;
        }
        return 0;
    }
    virtual BOOL vf1(u32 dst, const void* src, u32 len) {
        if (CARD_IsBackupEeprom() && CARD_WriteAndVerifyEeprom(dst, src, len)) {
            return TRUE;
        }
        return FALSE;
    }
};

struct Unk_020de6fc : Unk_020de71c {
    virtual u32 vf0(u32 src, void* dst, u32 len) {
        if (CARD_IsBackupFlash() && CARD_ReadFlash(src, dst, len)) {
            return len;
        }
        return 0;
    }
    virtual BOOL vf1(u32 dst, const void* src, u32 len) {
        if (CARD_IsBackupFlash() && CARD_WriteAndVerifyFlash(dst, src, len)) {
            return TRUE;
        }
        return FALSE;
    }
};

struct Unk_020de6ec : Unk_020de71c {
    virtual u32 vf0(u32 src, void* dst, u32 len) {
        if (CARD_IsBackupFram() && CARD_ReadFram(src, dst, len)) {
            return len;
        }
        return 0;
    }
    virtual BOOL vf1(u32 dst, const void* src, u32 len) {
        if (CARD_IsBackupFram() && CARD_WriteAndVerifyFram(dst, src, len)) {
            return TRUE;
        }
        return FALSE;
    }
};


// ---- Unk_0204382c (vtable 0x020de6c8) ----

struct Unk_0204382c : Unk_020f362c {
    Unk_020de71c* unk_04;
    u8 unk_08;

    Unk_0204382c();
    virtual ~Unk_0204382c();
    virtual u32 vf2();
    virtual u32 vf3(u32 src, void* dst, u32 len);
    virtual BOOL vf4(u32 dst, const void* src, u32 len);
    virtual void vf5(u8 v);
    virtual u8 func_0204382c();  // src/unk_020437a0.cpp
    void func_0205cdd0(u32 type);
};

// Made on first use by NitroMain (src/unk_02003000.cpp).
Unk_0204382c* data_020f5730;

Unk_0204382c::Unk_0204382c() : unk_04(0), unk_08(0) {
    CARD_Init();
}

Unk_0204382c::~Unk_0204382c() {
    delete unk_04;
}

void Unk_0204382c::func_0205cdd0(u32 type) {
    CARDBackupType t = CARD_BACKUP_TYPE_EEPROM_4KBITS;
    switch (type) {
    case 0:
        unk_04 = new Unk_020de70c();
        break;
    case 1:
        t = CARD_BACKUP_TYPE_EEPROM_64KBITS;
        unk_04 = new Unk_020de70c();
        break;
    case 2:
        t = CARD_BACKUP_TYPE_EEPROM_512KBITS;
        unk_04 = new Unk_020de70c();
        break;
    case 3:
        t = CARD_BACKUP_TYPE_FLASH_2MBITS;
        unk_04 = new Unk_020de6fc();
        break;
    case 4:
        t = CARD_BACKUP_TYPE_FRAM_256KBITS;
        unk_04 = new Unk_020de6ec();
        break;
    }
    Unk_0205cc9c_Lock lock;
    if (lock.unk_00 != OS_LOCK_ID_ERROR) {
        CARD_IdentifyBackup(t);
    }
}

u32 Unk_0204382c::vf2() {
    Unk_0205cc9c_Lock lock;
    return CARD_GetBackupTotalSize();
}

u32 Unk_0204382c::vf3(u32 src, void* dst, u32 len) {
    Unk_0205cc9c_Lock lock;
    if (unk_04 != 0) {
        return unk_04->vf0(src, dst, len);
    }
    return 0;
}

BOOL Unk_0204382c::vf4(u32 dst, const void* src, u32 len) {
    Unk_0205cc9c_Lock lock;
    if (unk_04 != 0) {
        return unk_04->vf1(dst, src, len);
    }
    return FALSE;
}

void Unk_0204382c::vf5(u8 v) {
    unk_08 = v;
}
