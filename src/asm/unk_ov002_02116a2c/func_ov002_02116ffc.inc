// 0x02116ffc (func_ov002_02116ffc) from the ROM by windows/asm_func.py, without its prologue and final epilogue: the compiler makes
// them around the asm block.
// Needs: data_020f35d4, func_ov002_021171c4
    ldr r4, =data_020f35d4
    mov r6, r0
    ldr r9, [r4]
    mov r5, r1
    mov r0, r9
    ldr r8, [r0]
    add r1, r6, r5, lsl #5
    ldr r1, [r1, #576]
    ldr r8, [r8, #60]
    mov r4, r2
    mov r7, r3
    blx r8
    cmp r0, #0
    ldmnefd sp!, {r4, r5, r6, r7, r8, r9, r10, pc}
    mov r1, #51
    mov r3, #0
    umull ip, r8, r7, r1
    ldr r0, [sp, #32]
    mla r8, r7, r3, r8
    mov r10, r7, asr #31
    cmp r0, #0
    mla r8, r10, r1, r8
    rsblt r0, r0, #0
    mov r2, #2048
    adds r7, ip, r2
    mov r1, #4161536
    umull r10, ip, r0, r1
    adc lr, r8, #0
    mov r8, r7, lsr #12
    adds r7, r10, r2
    orr r8, r8, lr, lsl #20
    mov lr, r7, lsr #12
    mla ip, r0, r3, ip
    mov r10, r0, asr #31
    mla ip, r10, r1, ip
    adc r0, ip, #0
    orr lr, lr, r0, lsl #20
    mov r0, lr, asr #12
    umull r10, lr, r8, r1
    adds r2, r10, r2
    mla lr, r8, r3, lr
    mov r7, r8, asr #31
    mla lr, r7, r1, lr
    adc r1, lr, #0
    mov r2, r2, lsr #12
    orr r2, r2, r1, lsl #20
    mov r1, r2, asr #12
    mul r1, r0, r1
    ldr ip, =0x81020409
    smull r0, r2, ip, r1
    add r2, r1, r2
    mov r0, r1, lsr #31
    mov r2, r2, asr #6
    add r2, r0, r2
    cmp r2, #32
    movlt r2, #32
    blt @Lf0
    cmp r2, #254
    movgt r2, #254
@Lf0:
    add r0, r6, #572
    add r5, r0, r5, lsl #5
    str r2, [r5, #16]
    ldr r1, [r6]
    ldr r0, [r5, #16]
    mov r2, r5
    cmp r0, r1
    strgt r1, [r5, #16]
    ldr r1, [r6, #40]
    mov r0, r6
    add r1, r1, #16
    mov r3, #0
    bl func_ov002_021171c4
    mov r0, #2457600
    mov r1, #0
    umull r3, r2, r8, r0
    mla r2, r8, r1, r2
    ldr r6, [r4]
    mov r1, #2048
    str r6, [r5, #20]
    ldr r6, [r4, #4]
    mla r2, r7, r0, r2
    adds r3, r3, r1
    str r6, [r5, #24]
    adc r1, r2, #0
    mov r2, r3, lsr #12
    ldr r4, [r4, #8]
    orr r2, r2, r1, lsl #20
    mov r6, r2, asr #12
    str r4, [r5, #28]
    cmp r6, #2457600
    movgt r6, r0
    mov r4, #0
@L174:
    mov r0, r9
    ldr r2, [r0]
    add r1, r5, r4, lsl #2
    ldr r1, [r1, #4]
    ldr r2, [r2, #60]
    blx r2
    cmp r0, #0
    beq @L1b0
    mov r0, r9
    ldr r3, [r0]
    add r1, r5, r4, lsl #2
    ldr r1, [r1, #4]
    ldr r3, [r3, #56]
    mov r2, r6
    blx r3
@L1b0:
    add r4, r4, #1
    cmp r4, #2
    blt @L174
