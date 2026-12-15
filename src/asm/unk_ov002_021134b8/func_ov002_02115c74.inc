// 0x02115c74 (func_ov002_02115c74) from the ROM by windows/asm_func.py, without its prologue and epilogue
// (stmfd/sub sp, #4 and add sp, #4/ldmfd: the compiler makes them around the asm block).
// Needs: data_020f35e0, _ZN12Unk_020f35e013func_0203e140Ev, data_027e0bb4, func_ov002_021200f8, data_ov002_0212e5c0, func_ov002_0211b8d8, _ZN12Unk_020b86ec13func_020b7f84El, data_027e0bac, func_ov002_0211d9b8, func_ov002_0211dc4c, func_ov002_021108fc, func_ov002_0211dcf8, data_027e0ba8, _ZN12Unk_027e0ba813func_020aa35cEv, data_027e0bb8, func_ov002_02121ee4, data_ov002_0212e518, func_ov002_0210fc08, data_ov002_0212e5bc, _Znwm, _ZN18Unk_ov002_02119484C1Ev, func_ov002_02118028, func_ov002_02106c90, func_ov002_02106bc0, _ZN21Unk_0209d25c_e598Elem13func_0209d150Ev, func_ov002_02120d64, func_ov002_02115730, data_020ffc58, func_ov002_021149b8
    ldr r1, =data_020f35e0
    mov r5, r0
    ldr r4, [r1]
    mov r0, r4
    bl _ZN12Unk_020f35e013func_0203e140Ev
    mov r1, #0
    ldr r0, =data_027e0bb4
    str r1, [r4, #40]
    ldr r4, [r0]
    mov r0, r4
    bl func_ov002_021200f8
    ldr r0, =data_ov002_0212e5c0
    ldr r0, [r0]
    bl func_ov002_0211b8d8
    ldr r2, =data_ov002_0212e5c0
    add r0, r5, #8192
    mov r1, #0
    str r1, [r0, #1200]
    ldr r1, [r0, #1200]
    ldr r0, [r2]
    add r0, r0, #612
    blx _ZN12Unk_020b86ec13func_020b7f84El
    add r0, r5, #8192
    ldr r2, [r0, #1204]
    ldr r0, =data_027e0bac
    cmp r2, #0
    ldr r7, [r0]
    ldrlt r0, =data_027e0bb4
    ldr r1, [r4]
    ldrlt r0, [r0]
    ldrlt r2, [r0, #52]
    mov r0, r7
    ldr r6, [r1, r2, lsl #2]
    blx func_ov002_0211d9b8
    mov r1, r0
    mov r0, r7
    mov r2, #1
    blx func_ov002_0211dc4c
    mov r0, r6
    bl func_ov002_021108fc
    mov r1, r0
    add r2, r6, #148
    mov r0, r7
    mov r3, #0
    blx func_ov002_0211dcf8
    ldr r0, =data_027e0ba8
    ldr r0, [r0]
    bl _ZN12Unk_027e0ba813func_020aa35cEv
    ldr r0, =data_027e0bb8
    ldr r0, [r0]
    bl func_ov002_02121ee4
    mov r0, r4
    bl func_ov002_021200f8
    ldr r0, =data_027e0ba8
    ldr r0, [r0]
    bl _ZN12Unk_027e0ba813func_020aa35cEv
    ldr r0, =data_ov002_0212e518
    ldr r0, [r0]
    bl func_ov002_0210fc08
    ldr r0, =data_ov002_0212e5bc
    ldr r0, [r0]
    cmp r0, #0
    bne @L120
    mov r0, #792
    blx _Znwm
    cmp r0, #0
    beq @L118
    bl _ZN18Unk_ov002_02119484C1Ev
@L118:
    ldr r1, =data_ov002_0212e5bc
    str r0, [r1]
@L120:
    ldr r0, =data_ov002_0212e5bc
    ldr r0, [r0]
    bl func_ov002_02118028
    mov r1, #0
    mov r2, r1
@L134:
    add r0, r5, r1, lsl #2
    add r0, r0, #8192
    add r1, r1, #1
    str r2, [r0, #928]
    cmp r1, #5
    blt @L134
    add r0, r5, #8192
    ldr r1, [r0, #412]
    mov r4, #0
    cmp r1, #0
    strne r2, [r0, #412]
    add r0, r5, #8192
    str r4, [r0, #416]
    ldr r0, [r0, #412]
    cmp r0, #0
    bne @L1d4
    ldr r0, [r5, #92]
    cmp r0, #0
    bls @L1d0
@L180:
    add r0, r5, r4, lsl #2
    ldr r0, [r0, #96]
    bl func_ov002_02106c90
    cmp r0, #0
    bne @L1a8
    add r0, r5, r4, lsl #2
    ldr r0, [r0, #96]
    bl func_ov002_02106bc0
    cmp r0, #0
    beq @L1c0
@L1a8:
    add r0, r5, r4, lsl #2
    ldr r1, [r0, #96]
    add r0, r5, #8192
    str r1, [r0, #412]
    ldr r0, [r0, #412]
    b @L1d4
@L1c0:
    ldr r0, [r5, #92]
    add r4, r4, #1
    cmp r4, r0
    bcc @L180
@L1d0:
    mov r0, #0
@L1d4:
    cmp r0, #0
    addeq sp, sp, #4
    ldmeqfd sp!, {r4, r5, r6, r7, pc}
    add r0, r5, #8192
    ldr r1, [r0, #412]
    add r0, sp, #0
    bl _ZN21Unk_0209d25c_e598Elem13func_0209d150Ev
    ldr r0, =data_027e0bb8
    ldr r1, [sp]
    ldr r0, [r0]
    bl func_ov002_02120d64
    ldr r1, [sp]
    cmp r1, #0
    beq @L244
    ldr r0, [r1]
    ldr r0, [r0, #-12]
    add r0, r1, r0
    ldr r1, [r0, #4]
    sub r1, r1, #1
    str r1, [r0, #4]
    ldr r1, [r0, #4]
    cmp r1, #0
    bne @L244
    cmp r0, #0
    beq @L244
    ldr r1, [r0]
    ldr r1, [r1, #4]
    blx r1
@L244:
    ldr r2, [r5, #92]
    add r0, r5, #8192
    cmp r2, #0
    ldr r3, [r0, #412]
    mov r1, #0
    bls @L278
@L25c:
    add r0, r5, r1, lsl #2
    ldr r0, [r0, #96]
    cmp r0, r3
    beq @L27c
    add r1, r1, #1
    cmp r1, r2
    bcc @L25c
@L278:
    mov r1, #0
@L27c:
    mov r2, #0
    mov r0, r5
    mov r3, r2
    bl func_ov002_02115730
    ldr r0, =data_020ffc58
    mov r2, #7
    ldr r1, [r0]
    ldr r0, [r1, #32]
    cmp r0, #1
    bne @L2bc
    ldr r0, [r1, #40]
    cmp r0, #0
    bne @L2bc
    ldr r0, [r1, #44]
    cmp r0, #3
    moveq r2, #4
@L2bc:
    add r0, r5, #8192
    str r2, [r0, #1076]
    mov r1, #8192
    str r1, [r5]
    ldrb r1, [r0, #1165]
    cmp r1, #0
    addne sp, sp, #4
    ldmnefd sp!, {r4, r5, r6, r7, pc}
    ldr r1, [r0, #412]
    mov r0, r5
    add r1, r1, #40
    mov r2, #1
    bl func_ov002_021149b8
