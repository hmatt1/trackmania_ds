// 0x02117790 (func_ov002_02117790) from the ROM by windows/asm_func.py, without its prologue and final epilogue: the compiler makes
// them around the asm block (the frame from the u32 frame[8] the block names).
// Needs: data_020f35d4, func_ov002_02116a2c, func_ov002_02117b60, func_ov002_021171c4, _s32_div_f
    mov r5, r0
    ldrb r7, [r5, #13]
    ldr r3, =data_020f35d4
    mov r6, r1
    cmp r7, #0
    ldr r1, [r3]
    ldr r7, [r5, #40]
    moveq r0, #0
    mov r4, r2
    str r1, [sp, #frame+4]
    streq r0, [r7, #12]
    beq @L40
    mov r1, r7
    bl func_ov002_02116a2c
@L40:
    ldrb r0, [r5, #12]
    mov r1, r6
    mov r3, r7
    cmp r0, #0
    moveq r2, #1
    movne r2, #0
    mov r0, r5
    bl func_ov002_02117b60
    ldr r0, [r7, #8]
    ldr r2, [r4, #460]
    cmp r0, #0
    blt @L84
    cmp r0, #0
    subgt r0, r0, #1
    cmp r0, #6
    movge r0, #5
    mov r2, r0
@L84:
    ldr r0, [r4, #456]
    ldr r1, [r7, #4]
    str r0, [sp]
    cmp r1, r0
    strle r1, [sp]
    add r1, r4, #96
    mov r0, #60
    mla r8, r2, r0, r1
    mov r0, #0
    str r0, [sp, #8]
    mov r6, r0
    mov r11, r0
    str r0, [sp, #12]
    str r0, [sp, #20]
    mov r0, #1
    str r0, [sp, #16]
@Lc4:
    ldr r1, [r8, #16]
    ldr r0, [sp]
    cmp r0, r1
    bgt @Le0
    ldr r1, [r8, #4]
    cmp r0, r1
    bge @L170
@Le0:
    ldr r0, [sp, #12]
    ldr r9, [sp, #12]
    str r0, [r4, #16]
    ldr r0, =data_020f35d4
    ldr r10, [r0]
@Lf4:
    mov r0, r10
    add r1, r4, r9, lsl #2
    ldr r1, [r1, #4]
    ldr r2, [r0]
    ldr r2, [r2, #60]
    blx r2
    cmp r0, #0
    beq @L154
    mov r0, r10
    add r1, r4, r9, lsl #2
    ldr r1, [r1, #4]
    mov r2, r6
    ldr r3, [r0]
    ldr r3, [r3, #52]
    blx r3
    mov r0, r10
    add r1, r4, r9, lsl #2
    ldr r1, [r1, #4]
    mov r2, r11
    ldr r3, [r0]
    ldr r3, [r3, #32]
    blx r3
    add r1, r4, r9, lsl #2
    str r0, [r1, #4]
@L154:
    add r9, r9, #1
    cmp r9, #2
    blt @Lf4
    ldrb r0, [r4, #12]
    bic r0, r0, #1
    strb r0, [r4, #12]
    b @L1a4
@L170:
    ldr r0, [sp, #4]
    ldr r1, [r4, #4]
    ldr r2, [r0]
    ldr r2, [r2, #60]
    blx r2
    cmp r0, #0
    bne @L1a4
    ldr r1, [r5, #40]
    ldr r3, [sp, #16]
    mov r0, r5
    mov r2, r4
    add r1, r1, #16
    bl func_ov002_021171c4
@L1a4:
    ldr r0, [sp, #4]
    ldr r1, [r4, #4]
    ldr r2, [r0]
    ldr r2, [r2, #60]
    blx r2
    cmp r0, #0
    beq @L2fc
    ldr r1, [r8, #8]
    ldr r0, [sp]
    cmp r0, r1
    bge @L218
    ldr r3, [r8, #4]
    ldr r2, [r8]
    sub r0, r0, r3
    mul r0, r2, r0
    sub r1, r1, r3
    bl _s32_div_f
    mov r9, r0
    ldr r0, [r5]
    ldr r1, [r4, #4]
    cmp r9, r0
    movgt r9, r0
    ldr r0, [sp, #4]
    mov r2, r9
    ldr r3, [r0]
    ldr r3, [r3, #52]
    blx r3
    str r9, [r4, #16]
    b @L2d4
@L218:
    ldr r1, [r8, #12]
    cmp r0, r1
    ble @L26c
    ldr r3, [r8, #16]
    ldr r2, [r8]
    sub r0, r3, r0
    mul r0, r2, r0
    sub r1, r3, r1
    bl _s32_div_f
    mov r9, r0
    ldr r0, [r5]
    ldr r1, [r4, #4]
    cmp r9, r0
    movgt r9, r0
    ldr r0, [sp, #4]
    mov r2, r9
    ldr r3, [r0]
    ldr r3, [r3, #52]
    blx r3
    str r9, [r4, #16]
    b @L2d4
@L26c:
    ldr r2, [r5]
    ldr r1, [r8]
    cmp r1, r2
    ble @L2a8
    ldr r0, [r4, #16]
    cmp r0, r2
    beq @L29c
    ldr r0, [sp, #4]
    ldr r1, [r4, #4]
    ldr r3, [r0]
    ldr r3, [r3, #52]
    blx r3
@L29c:
    ldr r0, [r5]
    str r0, [r4, #16]
    b @L2d4
@L2a8:
    ldr r0, [r4, #16]
    cmp r0, r1
    beq @L2cc
    ldr r0, [sp, #4]
    mov r2, r1
    ldr r3, [r0]
    ldr r1, [r4, #4]
    ldr r3, [r3, #52]
    blx r3
@L2cc:
    ldr r0, [r8]
    str r0, [r4, #16]
@L2d4:
    ldr r2, [r5, #40]
    ldr r3, [r4, #16]
    ldr r9, [r2, #12]
    mov r2, #3
    ldr r0, [sp, #4]
    mla r2, r3, r2, r9
    ldr r3, [r0]
    ldr r1, [r4, #4]
    ldr r3, [r3, #56]
    blx r3
@L2fc:
    ldr r0, =data_020f35d4
    ldr r9, [sp, #20]
    ldr r10, [r0]
@L308:
    mov r0, r10
    add r1, r4, r9, lsl #2
    ldr r1, [r1, #4]
    ldr r2, [r0]
    ldr r2, [r2, #60]
    blx r2
    cmp r0, #0
    beq @L39c
    ldr r2, [r5]
    ldr r0, [r4, #16]
    cmp r0, r2
    blt @L350
    mov r0, r10
    add r1, r4, r9, lsl #2
    ldr r1, [r1, #4]
    ldr r3, [r0]
    ldr r3, [r3, #52]
    blx r3
@L350:
    ldr r2, [r7, #24]
    ldr r0, [r4, #28]
    ldr r1, [r7, #20]
    add r2, r2, r0
    ldr r0, [r4, #24]
    ldr ip, [r7, #16]
    ldr r3, [r4, #20]
    add r1, r1, r0
    add r3, ip, r3
    str r1, [sp, #28]
    str r2, [sp, #32]
    mov r0, r10
    str r3, [sp, #24]
    ldr r3, [r0]
    add r1, r4, r9, lsl #2
    ldr r1, [r1, #4]
    ldr r3, [r3, #48]
    add r2, sp, #24
    blx r3
@L39c:
    add r9, r9, #1
    cmp r9, #2
    blt @L308
    ldr r0, [sp, #8]
    add r8, r8, #20
    add r0, r0, #1
    add r4, r4, #32
    str r0, [sp, #8]
    cmp r0, #3
    bcc @Lc4
