// 0x02060598..0x02060e30 (.text), 0x020decf8..0x020ded38 (.data), 0x020f57bc (.bss, Unk_02060a0c::s_instance): one
// translation unit, Thumb. Unk_02060a0c makes the Lua object of a script: it takes the script from the 11th
// resource table (Unk_020f3614), runs it in a new Unk_02060598_Obj and releases the table's entry. The rest of the
// object is that table's template code it instantiates (src/unk_0204c114_impl.h). The object's functions come in
// the reverse of their order here, each followed by the copies it first needs.
#include "unk_02046e5c.h"
#include "unk_0204c114_impl.h"
#include "unk_02060a0c.h"

typedef Unk_0204c114_T<Unk_020f3614> Unk_020f3614_Table;

Unk_02060a0c* Unk_02060a0c::s_instance;

Unk_02060a0c::Unk_02060a0c() {}

Unk_02060598_Ptr Unk_02060a0c::func_02060598(const Unk_02044310& path) {
    Unk_02060598_Ptr ret;
    Unk_020f3614_Table* t = Unk_020f3614_Table::Single::getInstance();
    {
        Unk_020f3614_Table::Handle h = t->func_0204c114(path, false);
        ret = new Unk_02060598_Obj();
        // REVISIT: the script object (Unk_020de088, src/unk_020562b4.cpp) seen as func_02053ab0's argument view;
        // the two types should be one.
        ret->func_02053ab0((Unk_02053ab0_Arg*)h.p.ptr);
    }
    t->func_0204d050_c(path);
    ret->func_02053a6c();
    return ret;
}
