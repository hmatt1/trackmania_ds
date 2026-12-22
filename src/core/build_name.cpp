// 0x02088700..0x02088894 (.text), 0x020e0f20..0x020e0f80 (.data), 0x020ff964 (.bss, buildNameObject): one
// translation unit, Thumb.
//
// BuildName (buildName, which NitroMain creates with new): it reads the file "raw:buildname.bin" into a
// string of its own (getName gives it), or keeps "BUILDNAME INVALID" when the file cannot be opened. Its two bases:
// the first sets buildName to the object and clears it in its destructor; the second has a byte unk_04
// (src/core/application.cpp clears it). The bases' vtables are 0x020e0f4c and 0x020e0f38.
// Names are placeholders except where an EVIDENCE comment gives the reason for one.
#include <nitro.h>
#include <string.h>
#include <new>

#include "file_stream.h"
#include "file_system.h"

extern "C" {
extern char* invalidBuildName;
}

struct BuildName;
extern "C" BuildName* buildName;  // defined in src/core/application.cpp

// The first base. REVISIT: a class template only for the order of its destructor copies (after the derived class's, D0 before
// D1, as the ROM has them); what its parameter was is not known.
// EVIDENCE: its constructor points buildName at the object, its destructor clears it. Was Unk_020e0f4c_T.
template <class T>
struct BuildNameHolder {  // vtable 0x020e0f4c
    BuildNameHolder() { buildName = (BuildName*)this; }
    virtual ~BuildNameHolder() { buildName = 0; }
};

// EVIDENCE: BuildName's interface (getName pure). Was Unk_020e0f38.
struct BuildNameBase : BuildNameHolder<BuildNameBase> {  // vtable 0x020e0f38
    u8 unk_04;
    BuildNameBase() : unk_04(0) {}
    // REVISIT: no destructor declared: a declared one puts its copies after the first base's D0, not before it.
    virtual char* getName() = 0;  // its vtable's third slot is 0. EVIDENCE: see BuildName::getName. Was vf2.
};

// EVIDENCE: holds the text of "raw:buildname.bin" ("BUILDNAME INVALID" when it cannot be opened). Was Unk_020f35e8.
struct BuildName : BuildNameBase {
    char* name;  // EVIDENCE: the build name read from "raw:buildname.bin" (or the INVALID text). Was unk_08.
    BuildName();
    virtual ~BuildName();
    virtual char* getName();
};

// EVIDENCE: the one BuildName, made by NitroMain (src/core/nitro_main.cpp, `new BuildName()`). Was data_020ff964.
BuildName* buildNameObject;

// EVIDENCE: "BUILDNAME INVALID": BuildName's constructor copies it when "raw:buildname.bin" cannot be opened. Was
//   data_020e0f20.
char* invalidBuildName = "BUILDNAME INVALID";

BuildName::BuildName() : name(0) {
    FileStream* file = fileSystem->open("raw:buildname.bin", 1);
    if (file->isOpen()) {
        s32 n = file->getSize();
        name = new char[n + 1];
        file->read(name, n);
        name[n] = 0;
        file->close();
    } else {
        name = new char[(strlen(invalidBuildName) + 1) * sizeof(char)];
        strcpy(name, invalidBuildName);
    }
    delete file;
}

BuildName::~BuildName() {
    delete[] name;
    name = 0;
}

// EVIDENCE: gives name. Was vf2.
char* BuildName::getName() {
    return name;
}
