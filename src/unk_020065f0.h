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
// EVIDENCE: addRef/release on the object's refCount, deleting it at 0 (the copy constructor, assignment and
//   destructor below). Was Unk_0203fb84_T.
template <class T>
struct RefPtr {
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
    RefPtr() : ptr(0) {}
    RefPtr(const RefPtr& other) : ptr(other.ptr) { addRef(); }
    // From a plain pointer (unk_02046e5c.cpp: the manager's constructor sets unk_730..unk_738 so).
    RefPtr(T* p) : ptr(p) { addRef(); }
    ~RefPtr() { release(); }
    // Assignment from another counted pointer (0x02047164, 0x02047588, 0x020479a4, 0x0204cd68).
    RefPtr& operator=(const RefPtr& other) {
        if (ptr != other.ptr) {
            release();
            ptr = other.ptr;
            addRef();
        }
        return *this;
    }
    RefPtr& operator=(T* p) {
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
