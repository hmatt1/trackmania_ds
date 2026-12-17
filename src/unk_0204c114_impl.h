// The resource tables' template members that are not defined in their classes (src/unk_02046e5c.h). Included by
// every object that instantiates them, after src/unk_02046e5c.h (which has no include guard), where
// src/unk_02046e5c.cpp had them.
#ifndef UNK_0204C114_IMPL_H
#define UNK_0204C114_IMPL_H


// The handle is made by its (key, flag, pointer) constructor: inlined here, that constructor holds a call that
// stays a call (getInstance), so none of its calls are inlined (p's constructor, addUser, p's operator=), as in
// the ROM. Written as `Handle h; load; h = e.unk_0C;` they are all inlined.
template <class T>
inline typename ResourceTable<T>::Handle ResourceTable<T>::get(const Key& k, bool flag) {
    if (!hasNamedEntry(k)) {
        makeEntry(k);
    }
    Elem& e = entries.at(k.id + 1);
    return Handle(k, flag, e.object);
}

template <class T>
inline void ResourceTable<T>::addUser(const Key& k, bool flag) {
    entryOf(k)->addUser(flag);
}

template <class T>
inline ResourceHandle<T>::ResourceHandle(const ResourceHandle& o) : p(o.p) {
    if (p) {
        Table::Single::getInstance()->addUser(p->getName(), 1);
    }
}

template <class T>
inline ResourceHandle<T>::~ResourceHandle() {
    if (p) {
        Table::Single::getInstance()->removeUser(p->getName());
    }
}

template <class T>
inline void ResourceHandle<T>::reset() {
    if (p) {
        Table::Single::getInstance()->removeUser(p->getName());
        p = 0;
    }
}

// Inlined twice in vf67, where everything it calls stays a call (0x02048584 and 0x020485ac are copies).
template <class T>
inline ResourceHandle<T>& ResourceHandle<T>::operator=(const ResourceHandle& o) {
    if (p != o.p) {
        if (p) {
            Table::Single::getInstance()->removeUser(p->getName());
        }
        p = o.p;
        if (p) {
            Table::Single::getInstance()->addUser(p->getName(), TRUE);
        }
    }
    return *this;
}

template <class T>
inline void ResourceEntry<T>::addUser(bool flag) {
    if (users++ == 0) {
        if (!object && name.hasName()) {
            object = T::create(name, flag);
            object->setName(name);
            if (object) {
                listPos = Table::Single::getInstance()->addLoaded(name);
                if (flag == 0) {
                    object->finishLoading();
                }
            }
        }
        if (object) {
            object->onFirstUser();
        }
    }
    if (object && !object->isLoaded() && flag == 0) {
        object->finishLoading();
    }
}

template <class T>
inline ResourceHandle<T>::ResourceHandle() {}

// A new user of the entry k (addUser counts it and loads the object on the first), then its object.
template <class T>
inline ResourceHandle<T>::ResourceHandle(const typename Table::Key& k, bool flag, const RefPtr<Obj>& o) {
    Table::Single::getInstance()->addUser(k, flag);
    p = o;
}

#endif
