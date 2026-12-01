// Counted objects (Unk_020065f0, a virtual base holding the count) and the counted pointer to them. 0x020065f0 is the
// base's destructor (D1).
#ifndef UNK_020065F0_H
#define UNK_020065F0_H

#include <nitro/types.h>

// Counted objects: the count is in a virtual base.
struct Unk_020065f0 {
    Unk_020065f0() : refCount(0) {}
    virtual ~Unk_020065f0() {}
    s32 refCount;
};

// A counted pointer.
template <class T>
struct Unk_0203fb84_T {
    T* ptr;

    void release() {
        if (ptr != 0) {
            Unk_020065f0& p = *ptr;
            p.refCount--;
            if (p.refCount == 0) {
                delete &p;
            }
        }
    }
    void addRef() {
        if (ptr != 0) {
            ptr->refCount++;
        }
    }
    Unk_0203fb84_T() : ptr(0) {}
    Unk_0203fb84_T(const Unk_0203fb84_T& other) : ptr(other.ptr) { addRef(); }
    // From a plain pointer (unk_02046e5c.cpp: the manager's constructor sets unk_730..unk_738 so).
    Unk_0203fb84_T(T* p) : ptr(p) { addRef(); }
    ~Unk_0203fb84_T() { release(); }
    // Assignment from another counted pointer (0x02047164, 0x02047588, 0x020479a4, 0x0204cd68).
    Unk_0203fb84_T& operator=(const Unk_0203fb84_T& other) {
        if (ptr != other.ptr) {
            release();
            ptr = other.ptr;
            addRef();
        }
        return *this;
    }
    Unk_0203fb84_T& operator=(T* p) {
        if (ptr != p) {
            if (ptr != 0) {
                Unk_020065f0& b = *ptr;
                b.refCount--;
                if (b.refCount == 0) {
                    delete &b;
                }
            }
            ptr = p;
            if (ptr != 0) {
                ptr->refCount++;
            }
        }
        return *this;
    }
    T* operator->() const { return ptr; }
    operator T*() const { return ptr; }
};

#endif
