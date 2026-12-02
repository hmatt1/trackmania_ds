// Unk_02060a0c (singleton s_instance 0x020f57bc, src/unk_02060598.cpp): makes the Lua objects (Unk_02060598_Obj)
// of the scripts in the 11th resource table; Unk_02060598_Ptr is its counted pointer to them.
#ifndef UNK_02060A0C_H
#define UNK_02060A0C_H

#include "unk_020069b8.h"
#include "unk_02060598.h"

struct Unk_02060598_Ptr {
    Unk_02060598_Obj* ptr;
    Unk_02060598_Ptr() : ptr(0) {}
    Unk_02060598_Ptr& operator=(Unk_02060598_Obj* o) {
        Unk_02060598_Obj* p = ptr;
        if (p != o) {
            if (p != 0) {
                p->refCount--;
                if (p->refCount == 0) {
                    delete p;
                }
            }
            ptr = o;
            if (ptr != 0) {
                ptr->refCount++;
            }
        }
        return *this;
    }
    Unk_02060598_Obj* operator->() const { return ptr; }
    ~Unk_02060598_Ptr() {
        Unk_02060598_Obj* p = ptr;
        if (p != 0) {
            p->refCount--;
            if (p->refCount == 0) {
                delete p;
            }
        }
    }
};

struct Unk_02060a0c {
    static Unk_02060a0c* s_instance;
    Unk_02060a0c();
    static Unk_02060a0c* getInstance() {
        if (s_instance == 0) {
            s_instance = new Unk_02060a0c();
        }
        return s_instance;
    }
    Unk_02060598_Ptr func_02060598(const Unk_02044310& path);
};

#endif
