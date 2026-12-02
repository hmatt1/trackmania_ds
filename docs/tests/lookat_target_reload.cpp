// Which source makes mwccarm 1.2 SP3 reload a just-computed local vector through its pointer, as the ROM's
// 0x01ff8484 (Unk_020dd464::func_01ff8484, ITCM) does for NNS_G3dGlbLookAt's target? See
// docs/2026-12-01_func_01ff8484.md.
//
//     python windows/cw_try.py docs/tests/lookat_target_reload.cpp test
//
// The ROM (0x01ff85d0..0x01ff865c):
//     ldr r3,[sp,#0x30]; ldr r2,[sp,#0x24]; ldr r1,[sp,#0x34]; add r6,r3,r2; ldr r0,[sp,#0x28]
//     str r6,[sp,#0x3c]                          target.x stored at once
//     add r3,r1,r0; ... add r1,r2,r1; str r1,[sp,#0x44]; str r3,[sp,#0x40]
//     ldr r2,[r0] ... str [glb,#0x240..]         camPos, camUp copied through r0, r1
//     add r2,sp,#0x3c; ldr r7,[r2]; str r7,[glb,#0x258] ...
//                                                camTarget copied back from the stack through r2
// testA..testC store the three sums from registers into g.target (no reload), as every shape tried does except a
// pointer the compiler cannot follow: testD, through a u32, gives the ROM's code (src/unk_02046e5c.cpp uses it).
#include <nitro.h>
#include <nitro/code32.h>

struct G {
    VecFx32 pos;
    VecFx32 up;
    VecFx32 target;
    MtxFx43 cam;
};
extern "C" G g;
extern "C" void use(const VecFx32* a, const VecFx32* b, const VecFx32* c, MtxFx43* m);
extern "C" void get(MtxFx43* m);

// NNS_G3dGlbLookAt's body (nnsys/g3d/glbstate_inline.h), with g for NNS_G3dGlb and use for MTX_LookAt.
static inline void lookAt(const VecFx32* camPos, const VecFx32* camUp, const VecFx32* target) {
    g.pos = *camPos;
    g.up = *camUp;
    g.target = *target;
    use(camPos, camUp, target, &g.cam);
}

// The shape src/unk_02046e5c.cpp would have: the target from rows 3 and 2 of the camera matrix.
void testA() {
    MtxFx43 m;
    get(&m);
    const VecFx32* pos = (const VecFx32*)&m._30;
    const VecFx32* up = (const VecFx32*)&m._10;
    VecFx32 target = {m._30 + m._20, m._31 + m._21, m._32 + m._22};
    lookAt(pos, up, &target);
}

// The target's address taken (and passed to a call) before it is filled: still no reload.
void testB() {
    MtxFx43 m;
    VecFx32 target;
    get(&m);
    get((MtxFx43*)&target);
    target.x = m._30 + m._20;
    target.y = m._31 + m._21;
    target.z = m._32 + m._22;
    lookAt((const VecFx32*)&m._30, (const VecFx32*)&m._10, &target);
}

// The target a local of an inline helper that takes the matrix: still no reload.
static inline void setCam(const MtxFx43* m) {
    VecFx32 target;
    target.x = m->_30 + m->_20;
    target.y = m->_31 + m->_21;
    target.z = m->_32 + m->_22;
    lookAt((const VecFx32*)&m->_30, (const VecFx32*)&m->_10, &target);
}
void testC() {
    MtxFx43 m;
    get(&m);
    setCam(&m);
}

// The target's address through a u32: stored as computed, read back through r2, as in the ROM.
void testD() {
    MtxFx43 m;
    get(&m);
    const VecFx32* pos = (const VecFx32*)&m._30;
    const VecFx32* up = (const VecFx32*)&m._10;
    VecFx32 target = {m._30 + m._20, m._31 + m._21, m._32 + m._22};
    lookAt(pos, up, (const VecFx32*)(u32)&target);
}

#include <nitro/codereset.h>
