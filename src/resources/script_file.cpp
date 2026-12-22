// 0x020562b4..0x020567e0 (.text), 0x020ddfdc..0x020de1e8 (.data): one translation unit, Thumb.
//
// ScriptFile, the objects of the startup unit's table ScriptTable (tag ScriptNames): a script loaded by name
// from "scripts/<name>.lua", "scripts/<name>.luac", "scenes/<name>.dcs" or "scenes/<name>.dcsc", the first that
// exists (fileData the file, NUL-terminated unless it is a compiled Lua chunk, fileSize its size), and its loader
// ScriptTable::create. Its base is src/resources/model_resource.cpp's FileResource for this tag. The object's functions come in the reverse of their
// order here, then the copies (the bases' functions) and the thunks.
// Names still in placeholder form (an address, a vtable slot or an offset) say nothing about what a thing is for.
#include <nitro.h>
#include <string.h>

#include "graphics_manager.h"
#include "file_stream.h"
#include "file_system.h"

#include <stdio.h>

#define LUA_SIGNATURE "Lua"  // lua.h

// EVIDENCE: load reads "scripts/%s.lua", "scripts/%s.luac", "scenes/%s.dcs" or "scenes/%s.dcsc" into fileData;
//   ScriptTable's object. Was Unk_020de088.
struct ScriptFile : FileResource<ScriptNames> {
    char* fileData;  // EVIDENCE: the script file load reads (NUL-terminated unless a compiled chunk); the destructor delete[]s it. Was unk_14.
    s32 fileSize;  // EVIDENCE: the file's size (+1 for the NUL load adds). Was unk_18.

    ScriptFile() : fileData(0), fileSize(0) {}
    virtual ~ScriptFile();
    virtual void onFirstUser();
    virtual void onLastUser();
    virtual void onLoaded();
    virtual BOOL load(const char* name_);
    virtual void freeFileData();
};

// The tables' objects' destructor (declared in src/graphics/graphics_manager.h).
template <class Tag>
inline Resource<Tag>::~Resource() {}

template <class Tag>
void FileResource<Tag>::vf0() {}

template <class Tag>
BOOL FileResource<Tag>::poll() { return TRUE; }

template <class Tag>
BOOL FileResource<Tag>::isLoading() { return loading; }

RefPtr<Resource<ScriptNames> > ScriptTable::create(const NameId<ScriptNames>& name, BOOL) {
    RefPtr<ScriptFile> p = new ScriptFile();
    BOOL ok = p->load(const_cast<NameId<ScriptNames>&>(name).c_str());
    p->loading = 0;
    if (ok) {
        ScriptFile* o = p.ptr;
        o->loaded = 1;
        o->onLoaded();
    }
    return p.ptr;
}

BOOL ScriptFile::load(const char* name_) {
    char path[256];
    int n = snprintf(path, sizeof(path), "scripts/%s.lua", name_);
    if (!fileSystem->exists(path)) {
        path[n] = 'c';
        path[n + 1] = 0;
        if (!fileSystem->exists(path)) {
            n = snprintf(path, sizeof(path), "scenes/%s.dcs", name_);
            if (!fileSystem->exists(path)) {
                path[n] = 'c';
                path[n + 1] = 0;
                if (!fileSystem->exists(path)) {
                    return FALSE;
                }
            }
        }
    }
    FileStream* stream = fileSystem->open(path, 1);
    if (stream != 0) {
        if (stream->isOpen()) {
            fileSize = stream->getSize();
            fileData = new char[fileSize + 1];
            if (fileData != 0) {
                s32 size = fileSize;
                if (size == stream->read(fileData, size)) {
                    if (!(fileData[0] == LUA_SIGNATURE[0] && fileData[1] == LUA_SIGNATURE[1] &&
                          fileData[2] == LUA_SIGNATURE[2] && fileData[3] == LUA_SIGNATURE[3])) {
                        fileData[size] = 0;
                        fileSize++;
                    }
                    delete stream;
                    return TRUE;
                }
            }
        }
        delete stream;
    }
    fileSize = 0;
    return FALSE;
}

ScriptFile::~ScriptFile() { delete[] fileData; }

void ScriptFile::freeFileData() {}
void ScriptFile::onLoaded() {}
void ScriptFile::onLastUser() {}
void ScriptFile::onFirstUser() {}
