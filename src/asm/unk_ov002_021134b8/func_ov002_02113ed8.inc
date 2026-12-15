// 0x02113ed8 (func_ov002_02113ed8) from the ROM by windows/asm_func.py, without its prologue and epilogue
// (stmfd/sub sp, #92 and add sp, #92/ldmfd: the compiler makes them around the asm block, the 92 bytes
// from the u32 frame[22] that the first store names).
// Needs: memset, func_ov002_02106cec, data_ov002_0212e678, _ZN18Unk_ov002_0212e67819func_ov002_02126f2cEl, func_ov002_021284e0, data_020ffc58, func_ov002_02107bb4, _ZN18Unk_ov002_0212e67819func_ov002_02126ee4El, func_ov002_02108438, func_ov002_021134b8
    mov r10, r0
    add r0, r10, #604
    mov r1, #255
    mov r2, #8000
    bl memset
    ldr r0, =0x23b4
    mov r1, #0
    add r0, r10, r0
    mov r2, #127
    bl memset
    ldr r0, [r10, #92]
    mov r9, #0
    cmp r0, #0
    bls @L2e0
    mov r0, #1
    str r9, [sp, #frame+40]
    str r9, [sp, #48]
    str r9, [sp, #32]
    str r9, [sp, #36]
    str r9, [sp, #44]
    str r0, [sp, #28]
@L5c:
    add r0, r10, r9, lsl #2
    ldr r11, [r0, #96]
    add r1, sp, #68
    mov r0, r11
    add r2, sp, #72
    add r3, sp, #76
    bl func_ov002_02106cec
    ldr r0, =data_ov002_0212e678
    ldr r1, [r11, #4]
    ldr r0, [r0]
    blx _ZN18Unk_ov002_0212e67819func_ov002_02126f2cEl
    str r0, [sp, #4]
    ldrb r0, [r11, #156]
    ldr r1, [sp, #4]
    bl func_ov002_021284e0
    mov r8, r0
    ldr r0, [sp, #4]
    ldrb r1, [r11, #156]
    ldrb r2, [r0, #8]
    ldrb r0, [r0, #10]
    cmp r1, #1
    str r2, [sp, #8]
    str r0, [sp, #12]
    beq @Lc4
    cmp r1, #3
    bne @Ld0
@Lc4:
    ldr r0, [sp, #12]
    str r0, [sp, #8]
    str r2, [sp, #12]
@Ld0:
    ldr r0, [r11, #176]
    cmp r0, #0
    beq @L220
    ldr r0, =data_020ffc58
    ldr r0, [r0]
    ldr r0, [r0, #32]
    cmp r0, #2
    ldreq r0, [sp, #28]
    streq r0, [sp]
    ldrne r0, [sp, #32]
    strne r0, [sp]
    ldr r0, [r11]
    str r0, [sp, #16]
    ldr r0, [sp, #36]
    str r0, [sp, #20]
    ldr r0, [sp, #72]
    cmp r0, #0
    ble @L220
    ldr r0, [sp, #8]
    mov r4, r10
    rsb r0, r0, #1
    str r0, [sp, #24]
@L128:
    ldr r0, [sp, #12]
    ldr r7, [sp, #40]
    cmp r0, #0
    mov r6, r7
    ble @L204
@L13c:
    ldr r0, [sp, #24]
    cmp r0, #0
    mov r5, r0
    bgt @L1f4
@L14c:
    ldr r0, [sp]
    cmp r0, #0
    beq @L1b8
    ldr r0, [sp, #16]
    cmp r0, #45
    bne @L1b8
    ldr r1, [sp, #68]
    mov r0, #20
    add r1, r1, r5
    mla r0, r1, r0, r4
    ldr r1, [sp, #76]
    add r1, r1, r6
    add r0, r1, r0
    ldrb r0, [r0, #604]
    cmp r0, #255
    beq @L1b8
    add r0, r10, r0, lsl #2
    ldr r0, [r0, #96]
    ldr r0, [r0]
    cmp r0, #57
    bne @L1b8
    ldr r2, [sp, #28]
    mov r0, r11
    add r1, r11, #40
    add r7, r7, #1
    bl func_ov002_02107bb4
    b @L1e8
@L1b8:
    ldrb r0, [r8, r7]
    add r7, r7, #1
    cmp r0, #0
    beq @L1e8
    ldr r1, [sp, #68]
    mov r0, #20
    add r1, r1, r5
    mla r0, r1, r0, r4
    ldr r1, [sp, #76]
    add r1, r1, r6
    add r0, r1, r0
    strb r9, [r0, #604]
@L1e8:
    add r5, r5, #1
    cmp r5, #0
    ble @L14c
@L1f4:
    ldr r0, [sp, #12]
    add r6, r6, #1
    cmp r6, r0
    blt @L13c
@L204:
    ldr r0, [sp, #20]
    ldr r1, [sp, #72]
    add r0, r0, #1
    add r4, r4, #400
    str r0, [sp, #20]
    cmp r0, r1
    blt @L128
@L220:
    ldr r0, [sp, #4]
    ldr r4, [sp, #44]
    ldrb r0, [r0, #9]
    mov r3, r4
    cmp r0, #0
    ble @L2cc
    ldr r0, [sp, #8]
    rsb r0, r0, #1
@L240:
    ldr r1, [sp, #12]
    ldr r2, [sp, #48]
    cmp r1, #0
    ble @L2b8
@L250:
    cmp r0, #0
    mov r1, r0
    bgt @L2a8
@L25c:
    ldrb r5, [r8, r4]
    add r4, r4, #1
    cmp r5, #0
    beq @L29c
    ldr r6, [sp, #72]
    mov r5, #400
    add r7, r6, r3
    mla r6, r7, r5, r10
    ldr r7, [sp, #68]
    mov r5, #20
    add r7, r7, r1
    mla r5, r7, r5, r6
    ldr r6, [sp, #76]
    add r6, r6, r2
    add r5, r6, r5
    strb r9, [r5, #604]
@L29c:
    add r1, r1, #1
    cmp r1, #0
    ble @L25c
@L2a8:
    ldr r1, [sp, #12]
    add r2, r2, #1
    cmp r2, r1
    blt @L250
@L2b8:
    ldr r1, [sp, #4]
    add r3, r3, #1
    ldrb r1, [r1, #9]
    cmp r3, r1
    blt @L240
@L2cc:
    add r0, r9, #1
    and r9, r0, #255
    ldr r0, [r10, #92]
    cmp r9, r0
    bcc @L5c
@L2e0:
    mov r6, #0
    add r7, sp, #80
    strb r6, [r7]
    strb r6, [r7, #1]
    strb r6, [r7, #2]
    strb r6, [r7, #3]
    strb r6, [r7, #4]
    strb r6, [r7, #5]
    strb r6, [r7, #6]
    strb r6, [r7, #7]
    strb r6, [r7, #8]
    ldr r0, =data_ov002_0212e678
    ldr r1, [r10, #92]
    ldr r8, [r0]
    cmp r1, #0
    mov r5, r6
    mov r4, r6
    addls sp, sp, #92
    ldmlsfd sp!, {r4, r5, r6, r7, r8, r9, r10, r11, pc}
    str r6, [sp, #60]
    str r6, [sp, #64]
    str r6, [sp, #56]
    mov r11, r6
    str r6, [sp, #52]
@L340:
    strb r11, [r7]
    strb r11, [r7, #1]
    strb r11, [r7, #2]
    strb r11, [r7, #3]
    strb r11, [r7, #4]
    strb r11, [r7, #5]
    strb r11, [r7, #6]
    strb r11, [r7, #7]
    strb r11, [r7, #8]
    add r0, r10, r4, lsl #2
    ldr r1, [r0, #96]
    mov r0, r8
    ldr r1, [r1]
    blx _ZN18Unk_ov002_0212e67819func_ov002_02126ee4El
    mov r9, r0
    ldrb r0, [r9, #8]
    ldr r3, [sp, #52]
    add r5, r5, r0
    ldr r0, [r10, #92]
    mov r2, r3
    cmp r0, #0
    bls @L3bc
    ldrb r1, [r9]
@L39c:
    add ip, r10, r2, lsl #2
    ldr ip, [ip, #96]
    add r2, r2, #1
    ldr ip, [ip]
    cmp r1, ip
    addeq r3, r3, #1
    cmp r2, r0
    bcc @L39c
@L3bc:
    cmp r3, #1
    bne @L3e0
    add r0, r10, r4, lsl #2
    ldrb r2, [r9, #9]
    ldr r0, [r0, #96]
    ldr r1, [sp, #56]
    add r6, r6, r2
    bl func_ov002_02108438
    b @L46c
@L3e0:
    add r0, r10, r4, lsl #2
    ldr r1, [r0, #96]
    mov r0, r10
    mov r2, r7
    bl func_ov002_021134b8
    cmp r0, #0
    beq @L458
    ldrb r0, [r9, #9]
    ldr r9, [sp, #60]
    add r6, r6, r0
@L408:
    ldrb r0, [r7, r9]
    cmp r0, #0
    bne @L444
    add r0, r10, r4, lsl #2
    ldr r0, [r0, #96]
    mov r1, r9
    bl func_ov002_02108438
    ldr r0, =0x23b4
    add r1, r10, r4
    add r2, r1, r0
    add r0, r1, #8192
    ldrb r0, [r0, #948]
    cmp r0, r9
    strccb r9, [r2]
    b @L46c
@L444:
    add r0, r9, #1
    and r9, r0, #255
    cmp r9, #9
    bcc @L408
    b @L46c
@L458:
    add r0, r10, r4, lsl #2
    ldr r0, [r0, #96]
    ldr r1, [sp, #64]
    add r6, r6, #1
    bl func_ov002_02108438
@L46c:
    ldr r0, [r10, #92]
    add r4, r4, #1
    cmp r4, r0
    bcc @L340
