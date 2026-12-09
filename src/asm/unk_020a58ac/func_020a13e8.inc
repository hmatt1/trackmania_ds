// 020a13e8 (func_020a13e8) from the ROM by windows/asm_func.py.
// Needs: _ZN14Unk_020dec44_TI12Unk_020debe8E10s_instanceE
    stmfd sp!, {r4, r5, r6, r7, r8, r9, r10, lr}
    sub sp, sp, #56
    mov r8, r0
    ldrb r0, [r8, #874]
    mov r4, r1
    mov r5, r2
    cmp r0, #0
    addne sp, sp, #56
    ldmnefd sp!, {r4, r5, r6, r7, r8, r9, r10, pc}
    ldr r0, [r8, #1012]
    cmp r0, #6
    addgt sp, sp, #56
    ldmgtfd sp!, {r4, r5, r6, r7, r8, r9, r10, pc}
    ldr r7, [r3, #4]
    add r0, sp, #28
    ldr r6, [r3, #8]
    ldr r1, [r3]
    mov r2, r0
    str r1, [sp, #28]
    str r7, [sp, #32]
    str r6, [sp, #36]
    add r1, r8, #212
    bl MTX_MultVec43
    ldr r1, [r5]
    add r0, sp, #40
    str r1, [sp, #40]
    ldr r1, [r5, #4]
    mov r2, r0
    str r1, [sp, #44]
    ldr r3, [r5, #8]
    add r1, r8, #212
    str r3, [sp, #48]
    ldr r7, [sp, #28]
    ldr r6, [sp, #32]
    ldr r5, [sp, #36]
    bl MTX_MultVec43
    ldr r10, [sp, #40]
    ldr r0, [sp, #44]
    ldr r9, [sp, #48]
    sub r1, r7, r10
    sub r2, r6, r0
    str r0, [sp, #4]
    sub r3, r5, r9
    add r0, sp, #12
    str r1, [sp, #12]
    str r10, [sp]
    str r2, [sp, #16]
    str r3, [sp, #20]
    str r9, [sp, #8]
    bl VEC_Mag
    mov r5, r0
    bl FX_InvFx64c
    ldr r7, [sp, #12]
    add r10, r8, #436
    mov r2, #12
    mla r2, r4, r2, r10
    str r5, [sp, #24]
    ldr r5, [sp, #16]
    ldr ip, [sp, #20]
    mov r6, r7, asr #31
    umull r10, r4, r0, r7
    mla r4, r0, r6, r4
    mov r8, #-2147483648
    mla r4, r1, r7, r4
    adds r10, r10, r8
    adc r4, r4, #0
    str r4, [sp, #12]
    umull r6, r4, r0, r5
    mov lr, r5, asr #31
    mla r4, r0, lr, r4
    mla r4, r1, r5, r4
    adds r6, r6, r8
    adc r4, r4, #0
    str r4, [sp, #16]
    umull r5, r4, r0, ip
    mov r3, ip, asr #31
    mla r4, r0, r3, r4
    mla r4, r1, ip, r4
    adds r5, r5, r8
    adc r0, r4, #0
    ldr r9, =_ZN14Unk_020dec44_TI12Unk_020debe8E10s_instanceE
    str r0, [sp, #20]
    ldr r0, [r9]
    add r1, sp, #0
    ldr r3, [r0]
    ldr r3, [r3, #40]
    blx r3
    add sp, sp, #56
    ldmfd sp!, {r4, r5, r6, r7, r8, r9, r10, pc}
