// The resource tables' template members that are not defined in their classes (src/unk_02046e5c.h). Included by
// every object that instantiates them, after src/unk_02046e5c.h (which has no include guard), where
// src/unk_02046e5c.cpp had them.
#ifndef UNK_0204C114_IMPL_H
#define UNK_0204C114_IMPL_H


// The handle is made by its (key, flag, pointer) constructor: inlined here, that constructor holds a call that
// stays a call (getInstance), so none of its calls are inlined (p's constructor, func_0204c1d4, p's operator=), as in
// the ROM. Written as `Handle h; load; h = e.unk_0C;` they are all inlined.
template <class T>
inline typename Unk_0204c114_T<T>::Handle Unk_0204c114_T<T>::func_0204c114(const Key& k, bool flag) {
    if (!func_0204d208(k)) {
        func_0204d138(k);
    }
    Elem& e = unk_00.at(k.id + 1);
    return Handle(k, flag, e.unk_0C);
}

template <class T>
inline void Unk_0204c114_T<T>::func_0204c1d4(const Key& k, bool flag) {
    func_0204d12c(k)->func_0204bf70_a(flag);
}

template <class T>
inline Unk_0204cc20_T<T>::Unk_0204cc20_T(const Unk_0204cc20_T& o) : p(o.p) {
    if (p) {
        Table::Single::getInstance()->func_0204c1d4(p->func_020485ac(), 1);
    }
}

template <class T>
inline Unk_0204cc20_T<T>::~Unk_0204cc20_T() {
    if (p) {
        Table::Single::getInstance()->func_02048584(p->func_020485ac());
    }
}

template <class T>
inline void Unk_0204cc20_T<T>::func_0204c9d0_a() {
    if (p) {
        Table::Single::getInstance()->func_02048584(p->func_020485ac());
        p = 0;
    }
}

// Inlined twice in vf67, where everything it calls stays a call (0x02048584 and 0x020485ac are copies).
template <class T>
inline Unk_0204cc20_T<T>& Unk_0204cc20_T<T>::operator=(const Unk_0204cc20_T& o) {
    if (p != o.p) {
        if (p) {
            Table::Single::getInstance()->func_02048584(p->func_020485ac());
        }
        p = o.p;
        if (p) {
            Table::Single::getInstance()->func_0204c1d4(p->func_020485ac(), TRUE);
        }
    }
    return *this;
}

template <class T>
inline void Unk_0204d0f4_T<T>::func_0204bf70_a(bool flag) {
    if (unk_00++ == 0) {
        if (!unk_0C && unk_04.func_02047380()) {
            unk_0C = T::create(unk_04, flag);
            unk_0C->func_020472d0(unk_04);
            if (unk_0C) {
                unk_08 = Table::Single::getInstance()->func_0204c04c(unk_04);
                if (flag == 0) {
                    unk_0C->vf5();
                }
            }
        }
        if (unk_0C) {
            unk_0C->vf2();
        }
    }
    if (unk_0C && !unk_0C->func_02047290() && flag == 0) {
        unk_0C->vf5();
    }
}

template <class T>
inline Unk_0204cc20_T<T>::Unk_0204cc20_T() {}

// A new user of the entry k (func_0204c1d4 counts it and loads the object on the first), then its object.
template <class T>
inline Unk_0204cc20_T<T>::Unk_0204cc20_T(const typename Table::Key& k, bool flag, const Unk_0203fb84_T<Obj>& o) {
    Table::Single::getInstance()->func_0204c1d4(k, flag);
    p = o;
}

#endif
