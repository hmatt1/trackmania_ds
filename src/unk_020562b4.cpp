// 0x020562b4..0x020567e0 (.text), 0x020ddfdc..0x020de1e8 (.data): one translation unit, Thumb.
//
// ScriptFile, the objects of the startup unit's table ScriptTable (tag ScriptNames): a script loaded by name
// from "scripts/<name>.lua", "scripts/<name>.luac", "scenes/<name>.dcs" or "scenes/<name>.dcsc", the first that
// exists (unk_14 the file, NUL-terminated unless it is a compiled Lua chunk, unk_18 its size), and its loader
// ScriptTable::create. Its base is src/unk_02054d08.cpp's FileResource for this tag. The object's functions come in the reverse of their
// order here, then the copies (the bases' functions) and the thunks.
// Names are placeholders: an address, a vtable slot or an offset, nothing about what a thing is for.
#include <nitro.h>
#include <string.h>

#include "unk_02046e5c.h"
#include "unk_020dd150.h"
#include "unk_020f5720.h"

#include <stdio.h>

#define LUA_SIGNATURE "Lua"  // lua.h

// EVIDENCE: load reads "scripts/%s.lua", "scripts/%s.luac", "scenes/%s.dcs" or "scenes/%s.dcsc" into unk_14;
//   ScriptTable's object. Was Unk_020de088.
struct ScriptFile : FileResource<ScriptNames> {
    char* unk_14;
    s32 unk_18;

    ScriptFile() : unk_14(0), unk_18(0) {}
    virtual ~ScriptFile();
    virtual void onFirstUser();
    virtual void onLastUser();
    virtual void onLoaded();
    virtual BOOL load(const char* name);
    virtual void freeFileData();
};

// The tables' objects' destructor (declared in src/unk_02046e5c.h).
template <class Tag>
inline Resource<Tag>::~Resource() {}

template <class Tag>
void FileResource<Tag>::vf0() {}

template <class Tag>
BOOL FileResource<Tag>::poll() { return TRUE; }

template <class Tag>
BOOL FileResource<Tag>::isLoading() { return loading; }

RefPtr<Resource<ScriptNames> > ScriptTable::create(const NameId<ScriptNames>& k, BOOL) {
    RefPtr<ScriptFile> p = new ScriptFile();
    BOOL ok = p->load(const_cast<NameId<ScriptNames>&>(k).c_str());
    p->loading = 0;
    if (ok) {
        ScriptFile* o = p.ptr;
        o->loaded = 1;
        o->onLoaded();
    }
    return p.ptr;
}

BOOL ScriptFile::load(const char* name) {
    char path[256];
    int n = snprintf(path, sizeof(path), "scripts/%s.lua", name);
    if (!fileSystem->exists(path)) {
        path[n] = 'c';
        path[n + 1] = 0;
        if (!fileSystem->exists(path)) {
            n = snprintf(path, sizeof(path), "scenes/%s.dcs", name);
            if (!fileSystem->exists(path)) {
                path[n] = 'c';
                path[n + 1] = 0;
                if (!fileSystem->exists(path)) {
                    return FALSE;
                }
            }
        }
    }
    FileStream* f = fileSystem->open(path, 1);
    if (f != 0) {
        if (f->isOpen()) {
            unk_18 = f->getSize();
            unk_14 = new char[unk_18 + 1];
            if (unk_14 != 0) {
                s32 size = unk_18;
                if (size == f->read(unk_14, size)) {
                    if (!(unk_14[0] == LUA_SIGNATURE[0] && unk_14[1] == LUA_SIGNATURE[1] &&
                          unk_14[2] == LUA_SIGNATURE[2] && unk_14[3] == LUA_SIGNATURE[3])) {
                        unk_14[size] = 0;
                        unk_18++;
                    }
                    delete f;
                    return TRUE;
                }
            }
        }
        delete f;
    }
    unk_18 = 0;
    return FALSE;
}

ScriptFile::~ScriptFile() { delete[] unk_14; }

void ScriptFile::freeFileData() {}
void ScriptFile::onLoaded() {}
void ScriptFile::onLastUser() {}
void ScriptFile::onFirstUser() {}
