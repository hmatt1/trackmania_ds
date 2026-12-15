// 0x02109394 (func_ov002_02109394) from the ROM by windows/asm_func.py, without its prologue and final epilogue: the compiler makes
// them around the asm block.
// Needs: data_ov002_0212b654, MIi_CpuCopyFast, func_ov002_02109394, func_ov002_02107ca4
    mov r5, r0
    movs r4, r1
    ldrneb r0, [r5, #156]
    ldr r1, =s_unk_0212b654
    subne r0, r0, #1
    strneb r0, [r5, #156]
    ldrneb r0, [r5, #156]
    ldreqb r0, [r5, #156]
    addeq r0, r0, #1
    streqb r0, [r5, #156]
    ldreqb r0, [r5, #156]
    and r0, r0, #3
    strb r0, [r5, #156]
    ldrb r2, [r5, #156]
    ldr r0, [r5, #148]
    ldr r8, [r1, r2, lsl #2]
    add r6, r0, #32
    cmp r8, #0
    movlt r7, #1
    movge r7, #0
    mov r0, r8
    cmp r7, #0
    ldr r1, =0x6488
    rsbne r0, r8, #0
    bl FX_ModS32
    cmp r7, #0
    ldrne r1, =0x6488
    ldr r2, =0xa2f96525
    subne r0, r1, r0
    ldr r1, =0xffff
    cmp r8, #0
    mul r1, r0, r1
    smull r0, r3, r2, r1
    add r3, r1, r3
    movlt r9, #1
    movge r9, #0
    cmp r9, #0
    mov r3, r3, asr #14
    mov r0, r1, lsr #31
    add r3, r0, r3
    mov r0, r3, asr #4
    mov r0, r0, lsl #1
    add r1, r0, #1
    ldr r0, =FX_SinCosTable_
    mov r1, r1, lsl #1
    ldrsh r7, [r0, r1]
    rsbne r8, r8, #0
    ldr r1, =0x6488
    mov r0, r8
    bl FX_ModS32
    cmp r9, #0
    ldrne r1, =0x6488
    ldr r2, =0xa2f96525
    subne r0, r1, r0
    ldr r1, =0xffff
    mul r1, r0, r1
    smull r0, r3, r2, r1
    add r3, r1, r3
    mov r3, r3, asr #14
    mov r0, r1, lsr #31
    add r3, r0, r3
    mov r1, r3, asr #4
    ldr r0, =FX_SinCosTable_
    mov r1, r1, lsl #2
    ldrsh r1, [r0, r1]
    mov r0, r6
    mov r2, r7
    blx MTX_RotY43_
    ldr r1, [r5, #152]
    cmp r1, #0
    beq @L138
    ldr r0, [r5, #148]
    add r1, r1, #32
    add r0, r0, #32
    mov r2, #48
    bl MIi_CpuCopyFast
@L138:
    ldr r2, [r5, #168]
    cmp r2, #0
    beq @L220
    ldrb r1, [r5, #156]
    ldr r0, =s_unk_0212b654
    add r6, r2, #32
    ldr r8, [r0, r1, lsl #2]
    ldr r1, =0x6488
    cmp r8, #0
    movlt r7, #1
    movge r7, #0
    mov r0, r8
    cmp r7, #0
    rsbne r0, r8, #0
    bl FX_ModS32
    cmp r7, #0
    ldrne r1, =0x6488
    ldr r2, =0xa2f96525
    subne r0, r1, r0
    ldr r1, =0xffff
    cmp r8, #0
    mul r1, r0, r1
    smull r0, r3, r2, r1
    add r3, r1, r3
    movlt r9, #1
    movge r9, #0
    cmp r9, #0
    mov r3, r3, asr #14
    mov r0, r1, lsr #31
    add r3, r0, r3
    mov r0, r3, asr #4
    mov r0, r0, lsl #1
    add r1, r0, #1
    ldr r0, =FX_SinCosTable_
    mov r1, r1, lsl #1
    ldrsh r7, [r0, r1]
    rsbne r8, r8, #0
    ldr r1, =0x6488
    mov r0, r8
    bl FX_ModS32
    cmp r9, #0
    ldrne r1, =0x6488
    ldr r2, =0xa2f96525
    subne r0, r1, r0
    ldr r1, =0xffff
    mul r1, r0, r1
    smull r0, r3, r2, r1
    add r3, r1, r3
    mov r3, r3, asr #14
    mov r0, r1, lsr #31
    add r3, r0, r3
    mov r1, r3, asr #4
    ldr r0, =FX_SinCosTable_
    mov r1, r1, lsl #2
    ldrsh r1, [r0, r1]
    mov r0, r6
    mov r2, r7
    blx MTX_RotY43_
@L220:
    ldr r2, [r5, #172]
    cmp r2, #0
    beq @L308
    ldrb r1, [r5, #156]
    ldr r0, =s_unk_0212b654
    add r6, r2, #32
    ldr r8, [r0, r1, lsl #2]
    ldr r1, =0x6488
    cmp r8, #0
    movlt r7, #1
    movge r7, #0
    mov r0, r8
    cmp r7, #0
    rsbne r0, r8, #0
    bl FX_ModS32
    cmp r7, #0
    ldrne r1, =0x6488
    ldr r2, =0xa2f96525
    subne r0, r1, r0
    ldr r1, =0xffff
    cmp r8, #0
    mul r1, r0, r1
    smull r0, r3, r2, r1
    add r3, r1, r3
    movlt r9, #1
    movge r9, #0
    cmp r9, #0
    mov r3, r3, asr #14
    mov r0, r1, lsr #31
    add r3, r0, r3
    mov r0, r3, asr #4
    mov r0, r0, lsl #1
    add r1, r0, #1
    ldr r0, =FX_SinCosTable_
    mov r1, r1, lsl #1
    ldrsh r7, [r0, r1]
    rsbne r8, r8, #0
    ldr r1, =0x6488
    mov r0, r8
    bl FX_ModS32
    cmp r9, #0
    ldrne r1, =0x6488
    ldr r2, =0xa2f96525
    subne r0, r1, r0
    ldr r1, =0xffff
    mul r1, r0, r1
    smull r0, r3, r2, r1
    add r3, r1, r3
    mov r3, r3, asr #14
    mov r0, r1, lsr #31
    add r3, r0, r3
    mov r1, r3, asr #4
    ldr r0, =FX_SinCosTable_
    mov r1, r1, lsl #2
    ldrsh r1, [r0, r1]
    mov r0, r6
    mov r2, r7
    blx MTX_RotY43_
@L308:
    mov r6, #0
@L30c:
    add r0, r5, r6, lsl #2
    ldr r0, [r0, #176]
    cmp r0, #0
    beq @L324
    mov r1, r4
    bl func_ov002_02109394
@L324:
    add r6, r6, #1
    cmp r6, #4
    blt @L30c
    mov r0, r5
    bl func_ov002_02107ca4
