// 0x02111f44 (func_ov002_02111f44) from the ROM by windows/asm_func.py.
// Needs: func_ov002_021108fc, MIi_CpuCopyFast, _ZN18Unk_ov002_02110e0019func_ov002_02110bd8EPK7MtxFx43, func_ov002_0210cbcc, func_ov002_0210cb80, data_ov002_0212b738
    stmfd sp!, {r4, r5, r6, r7, r8, r9, r10, r11, lr}
    sub sp, sp, #148
    mov r6, r0
    ldr r0, [r6, #212]
    mov r4, #15
    add r3, r0, #15
    mov r2, #44
@L1c:
    mov r1, r3, lsr #31
    rsb r0, r1, r3, lsl #28
    add r1, r1, r0, ror #28
    mla r0, r1, r2, r6
    ldrb r0, [r0, #272]
    cmp r0, #0
    bne @L44
    sub r3, r3, #1
    subs r4, r4, #1
    bpl @L1c
@L44:
    cmp r4, #1
    ldrlt r0, [r6, #224]
    add r2, r6, #232
    strlt r0, [r6, #220]
    ldr r0, [r6, #220]
    cmp r0, #0
    movne r0, #1
    strneb r0, [r6, #228]
    moveq r0, #0
    streqb r0, [r6, #228]
    ldr r1, [r6, #212]
    mov r0, #44
    mla r9, r1, r0, r2
    ldrb r0, [r9, #40]
    cmp r0, #0
    beq @L298
    ldrb r0, [r9, #41]
    cmp r0, #0
    bne @La8
    mov r0, r6
    bl func_ov002_021108fc
    add r1, sp, #12
    mov r2, #48
    bl MIi_CpuCopyFast
    b @L120
@La8:
    ldr r7, [r9, #12]
    str r7, [sp, #24]
    ldr r5, [r9, #16]
    str r5, [sp, #28]
    ldr r0, [r9, #20]
    str r0, [sp, #32]
    ldr r4, [r9, #24]
    str r4, [sp, #36]
    ldr r3, [r9, #28]
    mul r1, r0, r4
    str r3, [sp, #40]
    ldr r2, [r9, #32]
    mul r8, r0, r3
    mul r10, r5, r2
    mul r0, r7, r2
    sub r8, r10, r8
    sub r0, r1, r0
    add r1, r8, #2048
    add r0, r0, #2048
    mov r1, r1, asr #12
    mov r0, r0, asr #12
    mul r8, r7, r3
    mul r3, r5, r4
    sub r3, r8, r3
    add r3, r3, #2048
    mov r3, r3, asr #12
    str r2, [sp, #44]
    str r1, [sp, #12]
    str r0, [sp, #16]
    str r3, [sp, #20]
@L120:
    ldr r3, [r9]
    add r0, sp, #60
    str r3, [sp, #48]
    ldr r2, [r9, #4]
    str r2, [sp, #52]
    ldr r10, [r9, #8]
    str r10, [sp, #56]
    ldr r8, [r6, #76]
    add r1, r8, #172
    ldr r7, [r8, #172]
    ldr r5, [r1, #4]
    ldr r4, [r1, #8]
    sub r3, r3, r7
    sub r2, r2, r5
    sub r1, r10, r4
    str r3, [sp, #60]
    str r2, [sp, #64]
    str r1, [sp, #68]
    bl VEC_Mag
    cmp r0, #32768
    ble @L19c
    mov r0, #0
    ldr r7, [sp, #48]
    ldr r5, [sp, #52]
    ldr r4, [sp, #56]
    str r0, [sp, #60]
    str r0, [sp, #64]
    str r0, [sp, #68]
    str r0, [r6, #936]
    str r0, [r6, #940]
    str r0, [r6, #944]
@L19c:
    ldr r3, [r6, #936]
    ldr r11, [sp, #60]
    ldr r2, [r6, #940]
    ldr r10, [sp, #64]
    sub ip, r11, r3
    ldr r1, [r6, #944]
    ldr r0, [sp, #68]
    sub r11, r10, r2
    ldr lr, =0x8cd
    sub r10, r0, r1
    mul r0, ip, lr
    mul ip, r11, lr
    mul r11, r10, lr
    add r0, r3, r0, asr #12
    add r2, r2, ip, asr #12
    add r1, r1, r11, asr #12
    add r0, r7, r0
    add r2, r5, r2
    add r1, r4, r1
    str r0, [sp, #48]
    str r2, [sp, #52]
    str r1, [sp, #56]
    sub r0, r0, r7
    str r0, [r6, #936]
    sub r0, r2, r5
    str r0, [r6, #940]
    sub r2, r1, r4
    add r1, sp, #12
    mov r0, r6
    str r2, [r6, #944]
    bl _ZN18Unk_ov002_02110e0019func_ov002_02110bd8EPK7MtxFx43
    ldrb r0, [r9, #41]
    cmp r0, #0
    beq @L288
    ldr r0, [r9, #36]
    mov r0, r0, lsr #27
    ands r0, r0, #1
    movne r1, #1
    moveq r1, #0
    mov r0, r8
    bl func_ov002_0210cbcc
    ldr r0, [r9, #36]
    mov r0, r0, lsr #28
    ands r0, r0, #1
    movne r1, #1
    moveq r1, #0
    mov r0, r8
    bl func_ov002_0210cb80
    ldr r0, [r9, #36]
    mov r0, r0, lsr #8
    and r0, r0, #127
    mov r0, r0, lsl #4
    str r0, [r6, #208]
    ldr r1, [r6, #208]
    ands r0, r1, #1024
    movne r0, #2048
    rsbne r0, r0, #0
    orrne r0, r1, r0
    strne r0, [r6, #208]
@L288:
    mov r0, #0
    strb r0, [r9, #40]
    strb r0, [r9, #41]
    b @L424
@L298:
    ldrb r0, [r6, #228]
    cmp r0, #0
    bne @L424
    ldr r8, =data_ov002_0212b738
    add r7, sp, #72
    ldmia r8!, {r0, r1, r2, r3}
    mov r5, #1
    mov r4, r7
    stmia r7!, {r0, r1, r2, r3}
    mov r3, #0
    ldmia r8, {r0, r1, r2}
    stmia r7, {r0, r1, r2}
    str r3, [sp, #4]
    str r5, [sp]
    str r5, [sp, #8]
    mov r11, #48
    ldr r7, =0x8cd
    b @L414
@L2e0:
    ldr r0, [r6, #212]
    add r2, r6, #232
    add r0, r0, r5
    mov r1, r0, lsr #31
    rsb r0, r1, r0, lsl #28
    add r1, r1, r0, ror #28
    mov r0, #44
    mla r9, r1, r0, r2
    ldrb r0, [r9, #40]
    cmp r0, #0
    beq @L410
    mov r0, r6
    ldr r8, [r6, #76]
    bl func_ov002_021108fc
    add r1, sp, #100
    mov r2, r11
    bl MIi_CpuCopyFast
    ldr r0, [r9, #36]
    ldr r1, [sp, #140]
    ands r0, r0, #8388608
    ldrne r0, [sp]
    add ip, r8, #172
    ldreq r0, [sp, #4]
    sub r2, r5, r0
    ldr r0, [r9, #4]
    ldr r3, [r4, r2, lsl #2]
    sub r0, r0, r1
    mul r0, r3, r0
    add r0, r1, r0, asr #12
    ldr r2, [r9, #8]
    ldr r1, [sp, #144]
    ldr r9, [r9]
    sub r2, r2, r1
    mul r2, r3, r2
    add r1, r1, r2, asr #12
    ldr r2, [sp, #136]
    str r0, [sp, #140]
    sub r9, r9, r2
    mul r9, r3, r9
    add r2, r2, r9, asr #12
    str r1, [sp, #144]
    str r2, [sp, #136]
    ldr r10, [r8, #172]
    ldr r9, [ip, #4]
    ldr r8, [ip, #8]
    ldr lr, [r6, #936]
    sub r2, r2, r10
    sub r2, r2, lr
    mul r3, r2, r7
    ldr ip, [r6, #940]
    sub r0, r0, r9
    sub r0, r0, ip
    add r2, lr, r3, asr #12
    mul r3, r0, r7
    add r0, ip, r3, asr #12
    add r3, r9, r0
    add ip, r10, r2
    sub r2, r3, r9
    ldr r9, [r6, #944]
    sub r1, r1, r8
    sub r1, r1, r9
    str r3, [sp, #140]
    mul r3, r1, r7
    add r1, r9, r3, asr #12
    add r1, r8, r1
    sub r10, ip, r10
    str ip, [sp, #136]
    str r1, [sp, #144]
    str r10, [r6, #936]
    sub r3, r1, r8
    str r2, [r6, #940]
    mov r0, r6
    add r1, sp, #100
    str r3, [r6, #944]
    bl _ZN18Unk_ov002_02110e0019func_ov002_02110bd8EPK7MtxFx43
    ldr r3, [sp, #8]
@L410:
    add r5, r5, #1
@L414:
    cmp r5, #7
    bge @L424
    cmp r3, #0
    beq @L2e0
@L424:
    ldrb r0, [r6, #228]
    cmp r0, #0
    addne sp, sp, #148
    ldmnefd sp!, {r4, r5, r6, r7, r8, r9, r10, r11, pc}
    ldr r0, [r6, #216]
    add r0, r0, #1
    str r0, [r6, #216]
    ldr r0, [r6, #212]
    add r0, r0, #1
    str r0, [r6, #212]
    ldr r0, [r6, #212]
    cmp r0, #16
    movge r0, #0
    strge r0, [r6, #212]
    add sp, sp, #148
    ldmfd sp!, {r4, r5, r6, r7, r8, r9, r10, r11, pc}
