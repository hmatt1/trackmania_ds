// Ptr: the counted pointer of the menu nodes (src/menus/ui_nodes.h, where it was defined until 2026-12-21), on its
// own so that a header can hold a Ptr member without the rest of ui_nodes.h (src/race/recording_manager.h).
#ifndef UI_PTR_H
#define UI_PTR_H

#include "ref_counted.h"

// REVISIT: a counted pointer to the nodes whose count changes go through two compact inline functions: the walks
// inlined into themselves (0x0208bdb0) call them out of line one level down (0x0208c000, 0x0208bfe0) and the pointer's
// own constructor and destructor (0x0208bfc8, 0x0208bfa4) a level further. Its real name and home are not known.
template <class T>
inline void PtrAddRef(T* object) {
    object->refCount++;
}
template <class T>
inline void PtrRelease(T* object) {
    object->refCount--;
    if (object->refCount == 0) {
        // Through the base: deleting the derived class would make each unit emit its inline destructors (the
        // choice node's object, linked before the text node's, would keep its copies).
        delete static_cast<RefCounted*>(object);
    }
}
template <class T>
struct Ptr {
    T* ptr;
    Ptr() : ptr(0) {}
    Ptr(T* ptr_) : ptr(ptr_) {
        if (ptr != 0) {
            PtrAddRef(ptr);
        }
    }
    Ptr(const Ptr& other) : ptr(other.ptr) {
        if (ptr != 0) {
            PtrAddRef(ptr);
        }
    }
    ~Ptr() {
        if (ptr != 0) {
            PtrRelease(ptr);
        }
    }
    Ptr& operator=(const Ptr& o) {
        if (ptr != o.ptr) {
            if (ptr != 0) {
                PtrRelease(ptr);
            }
            ptr = o.ptr;
            if (ptr != 0) {
                PtrAddRef(ptr);
            }
        }
        return *this;
    }
    Ptr& operator=(T* p) {
        if (ptr != p) {
            if (ptr != 0) {
                PtrRelease(ptr);
            }
            ptr = p;
            if (ptr != 0) {
                PtrAddRef(ptr);
            }
        }
        return *this;
    }
    T* operator->() const { return ptr; }
    // A named local read only through `.ptr` is released with the pointer re-read from its slot; one read at least once
    // through an inline member (operator->, get) keeps it in a register (docs/2026-11-30_mwcc_compiler_behaviour.md).
    T* get() const { return ptr; }
    bool operator==(const Ptr& o) const { return ptr == o.ptr; }
};

#endif
