// 0x02043858..0x02046e5c (.text), 0x020dd390..0x020dd440 (.data): one translation unit, Thumb.
//
// The functions of Unk_020069b8_T<T> and Unk_020069f8_T<T> (src/unk_020069b8.h), instantiated for ten tag types,
// and the std::vector and std::string functions they need. The linker drops what nothing calls (some tags' handles
// have no constructor from a name, for example).
#include <nitro/types.h>
#include <string.h>

#include "unk_020069b8.h"

template <class T>
void Unk_020069b8_T<T>::release() {
    if (id >= 0) {
        Unk_02006a40_Elem* e = M::lookup(id);
        e->refCount--;
        if (e->refCount == 0) {
            M::func_02044d1c(id);
        }
        id = -1;
    }
}

template <class T>
Unk_020069b8_T<T>::Unk_020069b8_T(const char* str) {
    id = -1;
    if (str == NULL) {
        release();
    } else {
        std::string s = M::func_02044c4c(str);
        int i = M::func_02044ea4(s.c_str());
        if (i >= 0) {
            id = i;
        } else {
            id = M::func_02044db4(s.c_str());
        }
        M::lookup(id)->addRef();
    }
}

template <class T>
const char* Unk_020069b8_T<T>::func_020444e4() {
    const char* r = NULL;
    if (id >= 0) {
        r = M::lookup(id)->unk_00.c_str();
    }
    return r;
}

template <class T>
Unk_020069b8_T<T>& Unk_020069b8_T<T>::operator=(const Unk_020069b8_T& other) {
    if (id != other.id) {
        if (id >= 0) {
            Unk_02006a40_Elem* e = M::lookup(id);
            e->refCount--;
            if (e->refCount == 0) {
                M::func_02044d1c(id);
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
Unk_020069b8_T<T>& Unk_020069b8_T<T>::func_020443bc(const char* str) {
    if (str == NULL) {
        release();
    } else {
        std::string s = M::func_02044c4c(str);
        int i = M::func_02044ea4(s.c_str());
        if (i >= 0) {
            if (id != i) {
                if (id >= 0) {
                    Unk_02006a40_Elem* e = M::lookup(id);
                    e->refCount--;
                    if (e->refCount == 0) {
                        M::func_02044d1c(id);
                    }
                }
                id = i;
                M::lookup(id)->addRef();
            }
        } else {
            if (id >= 0) {
                Unk_02006a40_Elem* e = M::lookup(id);
                e->refCount--;
                if (e->refCount == 0) {
                    M::func_02044d1c(id);
                }
            }
            id = M::func_02044db4(s.c_str());
            M::lookup(id)->addRef();
        }
    }
    return *this;
}

template <class T>
int Unk_020069f8_T<T>::func_02044ea4(const char* name) {
    int r = -1;
    u32 n = getInstance()->unk_04.unk_30;
    for (u32 i = 0; i < n; i++) {
        if (strcmp(getInstance()->unk_04.unk_24.at(i).unk_00.c_str(), name) == 0) {
            r = getInstance()->unk_04.unk_0C[i];
            break;
        }
    }
    return r;
}

template <class T>
int Unk_020069f8_T<T>::func_02044db4(const char* name) {
    int id = getInstance()->getUnk04()->func_02044db4();
    lookup(id)->unk_00.func_02080f4c(name);
    return id;
}

template <class T>
void Unk_020069f8_T<T>::func_02044d1c(int id) {
    getInstance()->getUnk04()->func_02044d1c(id);
}

template <class T>
std::string Unk_020069f8_T<T>::func_02044c4c(const char* name) {
    std::string s(name);
    u32 n = s.size();
    for (u32 i = 0; i < n; i++) {
        u32 c = s[i];
        if (!getInstance()->unk_3C.unk_00 && c >= 'A' && c <= 'Z') {
            c += 0x20;
        }
        if (getInstance()->unk_3C.unk_01 && (c == '/' || c == '\\')) {
            c = getInstance()->unk_3C.unk_02;
        }
        s[i] = c;
    }
    return s;
}

template struct Unk_020069f8_T<Unk_020f3600>;
template struct Unk_020069f8_T<Unk_020f3610>;
template struct Unk_020069f8_T<Unk_020f3604>;
template struct Unk_020069f8_T<Unk_020f35f0>;
template struct Unk_020069f8_T<Unk_020f360c>;
template struct Unk_020069f8_T<Unk_020f35f4>;
template struct Unk_020069f8_T<Unk_020f35f8>;
template struct Unk_020069f8_T<Unk_020f3608>;
template struct Unk_020069f8_T<Unk_020e54cc>;
template struct Unk_020069f8_T<Unk_020f35fc>;
template struct Unk_020069b8_T<Unk_020f35fc>;
template struct Unk_020069b8_T<Unk_020e54cc>;
template struct Unk_020069b8_T<Unk_020f3608>;
template struct Unk_020069b8_T<Unk_020f35f8>;
template struct Unk_020069b8_T<Unk_020f35f4>;
template struct Unk_020069b8_T<Unk_020f360c>;
template struct Unk_020069b8_T<Unk_020f35f0>;
template struct Unk_020069b8_T<Unk_020f3604>;
template struct Unk_020069b8_T<Unk_020f3610>;
template struct Unk_020069b8_T<Unk_020f3600>;

// ======== 0x02046db4, 0x02046e28 ========
// std::operator+(const string&, const char*) (0x02046db4) and string::replace(pos, n, const string&) (0x02046e28)
// are this object's last template copies; code elsewhere calls them (overlay 2's trackPieceSetPosition and
// trackLoaderAddPieceFiles, and func_020589f0). Nothing here calls them, so what asked for them in the original is not
// known. A stand-in: the compiler makes the copies a function needs after those already asked for, one round per
// level of copies, and the ROM has these after the vectors' last copies (erase_at_end, 0x02046d8c), operator+ a
// round before replace. Two chains of unused template functions ask for them at those depths (4 and 5; one less
// for either gives another order). The link drops the chains and func_strings_standin: nothing calls them.
// REVISIT: stand-in. Find what in the original asked for operator+ and replace (a function the link removed, or
// one in a header); the callers elsewhere (func_020589f0, overlay 2's 0x021096e8, 0x02128f0c) may show it. Replace
// the two chains with it when found.
#pragma dont_inline on
template <int N, class T>
struct Unk_plus_T {
    static void f(std::string& a, const std::string& b);
};
template <int N, class T>
void Unk_plus_T<N, T>::f(std::string& a, const std::string& b) { Unk_plus_T<N - 1, T>::f(a, b); }
template <class T>
struct Unk_plus_T<0, T> {
    static void f(std::string& a, const std::string& b);
};
template <class T>
void Unk_plus_T<0, T>::f(std::string& a, const std::string& b) { b + ""; }

template <int N, class T>
struct Unk_replace_T {
    static void f(std::string& a, const std::string& b);
};
template <int N, class T>
void Unk_replace_T<N, T>::f(std::string& a, const std::string& b) { Unk_replace_T<N - 1, T>::f(a, b); }
template <class T>
struct Unk_replace_T<0, T> {
    static void f(std::string& a, const std::string& b);
};
template <class T>
void Unk_replace_T<0, T>::f(std::string& a, const std::string& b) { a.replace(0, 0, b); }

void func_strings_standin(std::string& a, const std::string& b) {
    Unk_plus_T<4, int>::f(a, b);
    Unk_replace_T<5, int>::f(a, b);
}
#pragma dont_inline reset
