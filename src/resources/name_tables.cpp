// 0x02043858..0x02046e5c (.text), 0x020dd390..0x020dd440 (.data): one translation unit, Thumb.
//
// The functions of NameId<T> and NameTable<T> (src/resources/name_table.h), instantiated for ten tag types,
// and the std::vector and std::string functions they need. The linker drops what nothing calls (some tags' handles
// have no constructor from a name, for example).
#include <nitro/types.h>
#include <string.h>

#include "name_table.h"

template <class T>
void NameId<T>::release() {
    if (id >= 0) {
        NameTableEntry* entry = M::lookup(id);
        entry->refCount--;
        if (entry->refCount == 0) {
            M::remove(id);
        }
        id = -1;
    }
}

template <class T>
NameId<T>::NameId(const char* str) {
    id = -1;
    if (str == NULL) {
        release();
    } else {
        std::string s = M::normalize(str);
        int i = M::find(s.c_str());
        if (i >= 0) {
            id = i;
        } else {
            id = M::add(s.c_str());
        }
        M::lookup(id)->addRef();
    }
}

template <class T>
const char* NameId<T>::c_str() {
    const char* result = NULL;
    if (id >= 0) {
        result = M::lookup(id)->name.c_str();
    }
    return result;
}

template <class T>
NameId<T>& NameId<T>::operator=(const NameId& other) {
    if (id != other.id) {
        if (id >= 0) {
            NameTableEntry* e = M::lookup(id);
            e->refCount--;
            if (e->refCount == 0) {
                M::remove(id);
            }
        }
        id = other.id;
        if (id >= 0) {
            M::lookup(id)->addRef();
        }
    }
    return *this;
}

template <class T>
NameId<T>& NameId<T>::assign(const char* str) {
    if (str == NULL) {
        release();
    } else {
        std::string s = M::normalize(str);
        int i = M::find(s.c_str());
        if (i >= 0) {
            if (id != i) {
                if (id >= 0) {
                    NameTableEntry* entry = M::lookup(id);
                    entry->refCount--;
                    if (entry->refCount == 0) {
                        M::remove(id);
                    }
                }
                id = i;
                M::lookup(id)->addRef();
            }
        } else {
            if (id >= 0) {
                NameTableEntry* entry = M::lookup(id);
                entry->refCount--;
                if (entry->refCount == 0) {
                    M::remove(id);
                }
            }
            id = M::add(s.c_str());
            M::lookup(id)->addRef();
        }
    }
    return *this;
}

template <class T>
int NameTable<T>::find(const char* name) {
    int id = -1;
    u32 n = getInstance()->storage.count;
    for (u32 i = 0; i < n; i++) {
        if (strcmp(getInstance()->storage.entries.at(i).name.c_str(), name) == 0) {
            id = getInstance()->storage.idOfSlot[i];
            break;
        }
    }
    return id;
}

template <class T>
int NameTable<T>::add(const char* name) {
    int id = getInstance()->getStorage()->add();
    lookup(id)->name.assign(name);
    return id;
}

template <class T>
void NameTable<T>::remove(int id) {
    getInstance()->getStorage()->remove(id);
}

template <class T>
std::string NameTable<T>::normalize(const char* name) {
    std::string s(name);
    u32 n = s.size();
    for (u32 i = 0; i < n; i++) {
        u32 ch = s[i];
        if (!getInstance()->options.keepCase && ch >= 'A' && ch <= 'Z') {
            ch += 0x20;
        }
        if (getInstance()->options.mapSlashes && (ch == '/' || ch == '\\')) {
            ch = getInstance()->options.slash;
        }
        s[i] = ch;
    }
    return s;
}

template struct NameTable<MapNames>;
template struct NameTable<SpriteNames>;
template struct NameTable<AnimNames>;
template struct NameTable<GraphicsNames>;
template struct NameTable<SoundNames>;
template struct NameTable<XmlNames>;
template struct NameTable<LayerNames>;
template struct NameTable<ScriptNames>;
template struct NameTable<GeneralNames>;
template struct NameTable<CameraNames>;
template struct NameId<CameraNames>;
template struct NameId<GeneralNames>;
template struct NameId<ScriptNames>;
template struct NameId<LayerNames>;
template struct NameId<XmlNames>;
template struct NameId<SoundNames>;
template struct NameId<GraphicsNames>;
template struct NameId<AnimNames>;
template struct NameId<SpriteNames>;
template struct NameId<MapNames>;

// ======== 0x02046db4, 0x02046e28 ========
// std::operator+(const string&, const char*) (0x02046db4) and string::replace(pos, n, const string&) (0x02046e28)
// are this object's last template copies; code elsewhere calls them (overlay 2's trackPieceSetPosition and
// trackLoaderAddPieceFiles, and PvsData::load, 0x020589f0). Nothing here calls them, so what asked for them in the original is not
// known. A stand-in: the compiler makes the copies a function needs after those already asked for, one round per
// level of copies, and the ROM has these after the vectors' last copies (erase_at_end, 0x02046d8c), operator+ a
// round before replace. Two chains of unused template functions ask for them at those depths (4 and 5; one less
// for either gives another order). The link drops the chains and func_strings_standin: nothing calls them.
// REVISIT: stand-in. Find what in the original asked for operator+ and replace (a function the link removed, or
// one in a header); the callers elsewhere (PvsData::load, overlay 2's trackPieceSetPosition, trackLoaderAddPieceFiles) may show it. Replace
// the two chains with it when found.
#pragma dont_inline on
template <int N, class T>
struct StringPlusChainT {
    static void f(std::string& a, const std::string& b);
};
template <int N, class T>
void StringPlusChainT<N, T>::f(std::string& a, const std::string& b) { StringPlusChainT<N - 1, T>::f(a, b); }
template <class T>
struct StringPlusChainT<0, T> {
    static void f(std::string& a, const std::string& b);
};
template <class T>
void StringPlusChainT<0, T>::f(std::string& a, const std::string& b) { b + ""; }

template <int N, class T>
struct StringReplaceChainT {
    static void f(std::string& a, const std::string& b);
};
template <int N, class T>
void StringReplaceChainT<N, T>::f(std::string& a, const std::string& b) { StringReplaceChainT<N - 1, T>::f(a, b); }
template <class T>
struct StringReplaceChainT<0, T> {
    static void f(std::string& a, const std::string& b);
};
template <class T>
void StringReplaceChainT<0, T>::f(std::string& a, const std::string& b) { a.replace(0, 0, b); }

void func_strings_standin(std::string& a, const std::string& b) {
    StringPlusChainT<4, int>::f(a, b);
    StringReplaceChainT<5, int>::f(a, b);
}
#pragma dont_inline reset
