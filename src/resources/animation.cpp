// 0x02055e14..0x020562b4 (.text), 0x020dddd8..0x020ddfd4 (.data), 0x020f5720 (.bss, fileSystem): one translation
// unit, Thumb.
//
// Animation, the objects of the table AnimTable (tag AnimNames): an animation loaded by name from
// "graphics/<name>.nsbca" (fileData the file, animation its first animation), and its loader AnimTable::create. Its
// base is src/resources/model_resource.cpp's FileResource for this tag. The object's functions come in the reverse of their
// order here, then the copies (the bases' functions) and the thunks.
// Names still in placeholder form (an address, a vtable slot or an offset) say nothing about what a thing is for.
#include <nitro.h>
#include <string.h>

#include "graphics_manager.h"
#include "file_stream.h"
#include "file_system.h"

extern "C" void* NNS_G3dGetAnmByIdx(const void* pRes, u32 idx);

// The file system (src/io/file_system.h), made by FileSystem::create (src/io/file_system.cpp).
// REVISIT: owner picked, not shown: it lies between src/graphics/visual3d.cpp's .bss (not that object's: its 0xc and
// 0x2c items would come after a 4-byte one in the size sort) and src/graphics/layer_list.cpp's layerList, so it is this
// object's or one of the next five (unk_020562b4.o, unk_020567e0.o, unk_02057850.o, unk_020578f0.o, or
// unk_02058368.o beside layerList). Of these, this one and src/resources/script_file.cpp use it (their load slots), and this
// one comes first; each choice links to the same bytes, so only the original's source or map would decide.
extern "C" {
FileSystem* fileSystem;
}

// EVIDENCE: load reads "graphics/<name>.nsbca" (NitroSystem character animation) and keeps its first
//   animation (NNS_G3dGetAnmByIdx). Was Unk_020dde84.
struct Animation : FileResource<AnimNames> {
    void* animation;  // EVIDENCE: NNS_G3dGetAnmByIdx(fileData, 0): the file's first animation. Was unk_14.
    u8* fileData;  // EVIDENCE: the .nsbca file load reads; freeFileData delete[]s it. Was unk_18.

    Animation() : animation(0), fileData(0) {}
    virtual ~Animation();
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

Animation::~Animation() {
    delete[] fileData;
    fileData = 0;
}

RefPtr<Resource<AnimNames> > AnimTable::create(const NameId<AnimNames>& name, BOOL) {
    RefPtr<Animation> p = new Animation();
    BOOL ok = p->load(const_cast<NameId<AnimNames>&>(name).c_str());
    p->loading = 0;
    if (ok) {
        Animation* o = p.ptr;
        o->loaded = 1;
        o->onLoaded();
    }
    return p.ptr;
}

BOOL Animation::load(const char* name_) {
    char path[304];
    // REVISIT: through a pointer only so that strcpy stays a call (with the literal it is expanded inline), as in
    // src/graphics/graphics_manager.cpp's vf31 and src/resources/model_resource.cpp; the original may have had the directory elsewhere.
    const char* const dir = "graphics/";
    strcpy(path, dir);
    strcat(path, name_);
    strcat(path, ".nsbca");
    FileStream* file = fileSystem->open(path, 1);
    if (file->isOpen()) {
        s32 size = file->getSize();
        if (size != 0) {
            delete[] fileData;
            fileData = new u8[size];
            if (fileData != 0 && file->read(fileData, size)) {
                file->close();
                delete file;
                animation = NNS_G3dGetAnmByIdx(fileData, 0);
                return TRUE;
            }
        }
    }
    delete file;
    delete[] fileData;
    fileData = 0;
    return FALSE;
}

void Animation::freeFileData() {}
void Animation::onLoaded() {}
void Animation::onLastUser() {}
void Animation::onFirstUser() {}
