// 020a15f0 (func_020a15f0) from the ROM by windows/asm_func.py.
// Needs: func_01fff308, _ZNSt13__vec_deleterI16Unk_0205d438_HitSaIS0_EE12erase_at_endEmN10Metrowerks8int2typeILi0EEE, _ZN14Unk_020dec44_TI12Unk_020debe8E10s_instanceE
    stmfd sp!, {r4, r5, r6, r7, r8, r9, r10, r11, lr}
    sub sp, sp, #76
    mov r11, sp
    mov r4, r0
    str r2, [r11]
    add r0, r11, #32
    add r2, r4, #212
    mov r8, r1
    bl func_01fff308
    ldr r5, [r4, #224]
    mov r0, #6144
    umull r1, ip, r5, r0
    mov r2, #0
    ldr r9, [r11, #36]
    mla ip, r5, r2, ip
    str r9, [r11, #12]
    ldr r9, [r11, #40]
    mov lr, r5, asr #31
    ldr r6, [r4, #228]
    str r1, [r11, #20]
    umull r1, r3, r6, r0
    ldr r8, [r8, #52]
    str r9, [r11, #16]
    mla ip, lr, r0, ip
    smull lr, r9, r5, r8
    ldr r7, [r4, #232]
    str r1, [r11, #24]
    mov r1, r7, asr #31
    str r1, [r11, #4]
    mov r1, r6, asr #31
    str r1, [r11, #8]
    mov r1, #2048
    adds r5, lr, r1
    mla r3, r6, r2, r3
    ldr r10, [r11, #32]
    adc r9, r9, #0
    mov r5, r5, lsr #12
    orr r5, r5, r9, lsl #20
    sub r9, r10, r5
    ldr r5, [r11, #8]
    mla r3, r5, r0, r3
    smull r5, lr, r6, r8
    adds r5, r5, r1
    adc r6, lr, #0
    mov r5, r5, lsr #12
    orr r5, r5, r6, lsl #20
    ldr r6, [r11, #12]
    sub r5, r6, r5
    smull r8, r6, r7, r8
    adds r8, r8, r1
    adc r6, r6, #0
    mov r8, r8, lsr #12
    orr r8, r8, r6, lsl #20
    ldr r6, [r11, #16]
    sub r8, r6, r8
    ldr r6, [r11, #20]
    adds r6, r6, r1
    adc r10, ip, #0
    mov r6, r6, lsr #12
    orr r6, r6, r10, lsl #20
    add r6, r9, r6
    ldr r9, [r11, #24]
    str r6, [r11, #44]
    adds r9, r9, r1
    adc r3, r3, #0
    mov r9, r9, lsr #12
    orr r9, r9, r3, lsl #20
    add r3, r5, r9
    umull r9, r5, r7, r0
    mla r5, r7, r2, r5
    ldr r2, [r11, #4]
    adds r1, r9, r1
    mla r5, r2, r0, r5
    adc r0, r5, #0
    mov r1, r1, lsr #12
    orr r1, r1, r0, lsl #20
    add r0, r8, r1
    cmp r3, #20
    movlt r3, #20
    str r0, [r11, #52]
    str r3, [r11, #48]
    ldr r3, [r4, #232]
    ldr r2, [r4, #228]
    ldr r1, [r4, #224]
    ldr r0, =0x2b32
    rsb r3, r3, #0
    rsb r2, r2, #0
    str r0, [r11, #68]
    rsb r1, r1, #0
    str r2, [r11, #60]
    str r3, [r11, #64]
    ldr r0, [r11]
    str r1, [r11, #56]
    ldr r1, [r0, #4]
    add r2, r11, #28
    mov r0, #0
    strb r0, [r2]
    sub r3, sp, #4
    ldr r0, [r11]
    mov sp, r3
    ldrb r2, [r2]
    strb r2, [r3]
    ldmia r3, {r2}
    add sp, r3, #4
    bl _ZNSt13__vec_deleterI16Unk_0205d438_HitSaIS0_EE12erase_at_endEmN10Metrowerks8int2typeILi0EEE
    ldr r0, =_ZN14Unk_020dec44_TI12Unk_020debe8E10s_instanceE
    ldr r2, [r11]
    ldr r0, [r0]
    add r1, r11, #44
    ldr r3, [r0]
    ldr r3, [r3, #40]
    blx r3
    add sp, r11, #76
    ldmfd sp!, {r4, r5, r6, r7, r8, r9, r10, r11, pc}
