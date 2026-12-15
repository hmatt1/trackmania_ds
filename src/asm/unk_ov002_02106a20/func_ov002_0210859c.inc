// 0x0210859c (func_ov002_0210859c) from the ROM by windows/asm_func.py, without its prologue and final epilogue: the compiler makes
// them around the asm block (the frame from the u32 frame[4] the block names).
// Needs: data_020f35e0, _ZN12Unk_020f35e013func_0203dc64El, _ZN12Unk_02057d9013func_02057a10EP12Unk_020578d4, data_020ffc58, data_020e54c4, data_ov002_0212b674, data_020f56f4, func_0207a784, _ZN10elVisual3dC1Ev, _ZN12Unk_020d073413func_020cff7cEP10elVisual3d14Unk_020069b8_TI12Unk_020f35f0E, data_ov002_0212b650, data_ov002_0212b654, func_ov002_02107ca4, _ZN12Unk_02057d9013func_02057ba4EP12Unk_020578d4, _ZN14Unk_020069b8_TI12Unk_020f35f0EC1EPKc, _ZN14Unk_020069b8_TI12Unk_020f35f0E7releaseEv, MIi_CpuCopyFast
    ldr r2, =data_020f35e0
    mov r9, r1
    ldr r1, [r2]
    mov r10, r0
    add r0, sp, #4
    mov r2, #1
    bl _ZN12Unk_020f35e013func_0203dc64El
    ldr r5, [sp, #frame+4]
    cmp r5, #0
    beq @L6c
    ldr r1, [sp, #4]
    ldr r0, [r1]
    ldr r0, [r0, #-12]
    add r0, r1, r0
    ldr r1, [r0, #4]
    sub r1, r1, #1
    str r1, [r0, #4]
    ldr r1, [r0, #4]
    cmp r1, #0
    bne @L6c
    cmp r0, #0
    beq @L6c
    ldr r1, [r0]
    ldr r1, [r1, #4]
    blx r1
@L6c:
    ldr r1, [r10, #148]
    cmp r1, #0
    beq @Lf8
    mov r0, r5
    blx _ZN12Unk_02057d9013func_02057a10EP12Unk_020578d4
    ldr r1, [r10, #148]
    cmp r1, #0
    beq @Lf8
    cmp r1, #0
    beq @Lcc
    ldr r0, [r1]
    ldr r0, [r0, #-12]
    add r0, r1, r0
    ldr r1, [r0, #4]
    sub r1, r1, #1
    str r1, [r0, #4]
    ldr r1, [r0, #4]
    cmp r1, #0
    bne @Lcc
    cmp r0, #0
    beq @Lcc
    ldr r1, [r0]
    ldr r1, [r1, #4]
    blx r1
@Lcc:
    mov r0, #0
    str r0, [r10, #148]
    ldr r1, [r10, #148]
    cmp r1, #0
    beq @Lf8
    ldr r0, [r1]
    ldr r0, [r0, #-12]
    add r1, r1, r0
    ldr r0, [r1, #4]
    add r0, r0, #1
    str r0, [r1, #4]
@Lf8:
    ldr r1, [r10, #152]
    cmp r1, #0
    beq @L184
    mov r0, r5
    blx _ZN12Unk_02057d9013func_02057a10EP12Unk_020578d4
    ldr r1, [r10, #152]
    cmp r1, #0
    beq @L184
    cmp r1, #0
    beq @L158
    ldr r0, [r1]
    ldr r0, [r0, #-12]
    add r0, r1, r0
    ldr r1, [r0, #4]
    sub r1, r1, #1
    str r1, [r0, #4]
    ldr r1, [r0, #4]
    cmp r1, #0
    bne @L158
    cmp r0, #0
    beq @L158
    ldr r1, [r0]
    ldr r1, [r1, #4]
    blx r1
@L158:
    mov r0, #0
    str r0, [r10, #152]
    ldr r1, [r10, #152]
    cmp r1, #0
    beq @L184
    ldr r0, [r1]
    ldr r0, [r0, #-12]
    add r1, r1, r0
    ldr r0, [r1, #4]
    add r0, r0, #1
    str r0, [r1, #4]
@L184:
    ldr r0, =data_020ffc58
    ldr r1, =data_020e54c4
    ldr r0, [r0]
    ldr r2, =s_unk_0212b674
    ldr r3, [r0, #32]
    mov r0, #6
    mla r6, r3, r0, r2
    ldr r4, [r1]
    mov r0, #1
    strb r0, [r10, #92]
    mov r3, #0
    mov r0, r3
@L1b4:
    ldrb r1, [r6]
    ldr r2, [r10]
    add r3, r3, #1
    cmp r2, r1
    streqb r0, [r10, #92]
    cmp r3, #6
    add r6, r6, #1
    blt @L1b4
    mov r1, #144
    ldr r0, =data_020f56f4
    mov r2, r1
    ldrb r7, [r10, #92]
    blx func_0207a784
    movs r6, r0
    beq @L1f8
    blx _ZN10elVisual3dC1Ev
    mov r6, r0
@L1f8:
    ldr r1, [r10, #148]
    cmp r1, r6
    beq @L26c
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
    str r6, [r10, #148]
    ldr r1, [r10, #148]
    cmp r1, #0
    beq @L26c
    ldr r0, [r1]
    ldr r0, [r0, #-12]
    add r1, r1, r0
    ldr r0, [r1, #4]
    add r0, r0, #1
    str r0, [r1, #4]
@L26c:
    ldr r0, [r10, #148]
    mov r1, r9
    bl _ZN12Unk_020d073413func_020cff7cEP10elVisual3d14Unk_020069b8_TI12Unk_020f35f0E
    ldr r0, =s_unk_0212b650
    ldr r1, [r10, #148]
    ldrb r2, [r0]
    mov r8, #0
    and r0, r7, #1
    strb r2, [r1, #8]
    ldr r2, [r10, #148]
    ldr r1, =s_unk_0212b654
    strb r8, [r2, #16]
    ldr r3, [r10, #148]
    ldrb r2, [r3, #134]
    bic r2, r2, #32
    orr r0, r2, r0, lsl #5
    strb r0, [r3, #134]
    ldrb r2, [r10, #156]
    ldr r0, [r10, #148]
    ldr r6, [r1, r2, lsl #2]
    add r0, r0, #32
    str r0, [sp]
    cmp r6, #0
    movlt r8, #1
    mov r0, r6
    cmp r8, #0
    ldr r1, =0x6488
    rsbne r0, r6, #0
    bl FX_ModS32
    cmp r8, #0
    ldrne r1, =0x6488
    ldr r2, =0xa2f96525
    subne r0, r1, r0
    ldr r1, =0xffff
    cmp r6, #0
    mul r1, r0, r1
    smull r0, r3, r2, r1
    add r3, r1, r3
    movlt r8, #1
    movge r8, #0
    cmp r8, #0
    mov r3, r3, asr #14
    mov r0, r1, lsr #31
    add r3, r0, r3
    mov r0, r3, asr #4
    mov r0, r0, lsl #1
    add r1, r0, #1
    ldr r0, =FX_SinCosTable_
    mov r1, r1, lsl #1
    ldrsh r11, [r0, r1]
    rsbne r6, r6, #0
    ldr r1, =0x6488
    mov r0, r6
    bl FX_ModS32
    cmp r8, #0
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
    ldr r0, [sp]
    mov r2, r11
    blx MTX_RotY43_
    mov r0, r10
    bl func_ov002_02107ca4
    ldr r1, [r10, #148]
    mov r0, r5
    blx _ZN12Unk_02057d9013func_02057ba4EP12Unk_020578d4
    mov r0, r4
    ldr r3, [r0]
    mov r1, r9
    ldr r3, [r3, #132]
    mov r2, #0
    blx r3
    mov r0, r4
    ldr r2, [r0]
    ldr r1, [r10, #148]
    ldr r2, [r2, #320]
    blx r2
    ldrb r0, [r10, #160]
    cmp r0, #0
    beq @L54c
    mov r1, #144
    ldr r0, =data_020f56f4
    mov r2, r1
    blx func_0207a784
    movs r6, r0
    beq @L3f8
    blx _ZN10elVisual3dC1Ev
    mov r6, r0
@L3f8:
    ldr r1, [r10, #152]
    cmp r1, r6
    beq @L46c
    cmp r1, #0
    beq @L444
    ldr r0, [r1]
    ldr r0, [r0, #-12]
    add r0, r1, r0
    ldr r1, [r0, #4]
    sub r1, r1, #1
    str r1, [r0, #4]
    ldr r1, [r0, #4]
    cmp r1, #0
    bne @L444
    cmp r0, #0
    beq @L444
    ldr r1, [r0]
    ldr r1, [r1, #4]
    blx r1
@L444:
    str r6, [r10, #152]
    ldr r1, [r10, #152]
    cmp r1, #0
    beq @L46c
    ldr r0, [r1]
    ldr r0, [r0, #-12]
    add r1, r1, r0
    ldr r0, [r1, #4]
    add r0, r0, #1
    str r0, [r1, #4]
@L46c:
    ldr r0, [r10, #20]
    mov r0, r0, lsl #31
    movs r0, r0, lsr #31
    addeq r1, r10, #21
    ldrne r1, [r10, #28]
    add r0, sp, #8
    blx _ZN14Unk_020069b8_TI12Unk_020f35f0EC1EPKc
    ldr r0, [r10, #152]
    add r1, sp, #8
    bl _ZN12Unk_020d073413func_020cff7cEP10elVisual3d14Unk_020069b8_TI12Unk_020f35f0E
    add r0, sp, #8
    blx _ZN14Unk_020069b8_TI12Unk_020f35f0E7releaseEv
    ldr r0, =s_unk_0212b650
    ldr r1, [r10, #152]
    ldrb r0, [r0, #1]
    mov r2, #48
    strb r0, [r1, #8]
    ldr r0, [r10, #148]
    ldr r1, [r10, #152]
    add r0, r0, #32
    add r1, r1, #32
    bl MIi_CpuCopyFast
    ldr r2, [r10, #152]
    mov r3, #1
    strb r3, [r2, #16]
    ldr r3, [r10, #152]
    and r1, r7, #1
    ldrb r2, [r3, #134]
    mov r0, r5
    bic r2, r2, #32
    orr r1, r2, r1, lsl #5
    strb r1, [r3, #134]
    ldr r1, [r10, #152]
    blx _ZN12Unk_02057d9013func_02057ba4EP12Unk_020578d4
    ldr r0, [r10, #20]
    mov r0, r0, lsl #31
    movs r0, r0, lsr #31
    addeq r1, r10, #21
    ldrne r1, [r10, #28]
    add r0, sp, #12
    blx _ZN14Unk_020069b8_TI12Unk_020f35f0EC1EPKc
    mov r0, r4
    ldr r3, [r0]
    add r1, sp, #12
    ldr r3, [r3, #132]
    mov r2, #0
    blx r3
    add r0, sp, #12
    blx _ZN14Unk_020069b8_TI12Unk_020f35f0E7releaseEv
    mov r0, r4
    ldr r2, [r0]
    ldr r1, [r10, #152]
    ldr r2, [r2, #320]
    blx r2
    add sp, sp, #20
    ldmfd sp!, {r4, r5, r6, r7, r8, r9, r10, r11, pc}
@L54c:
    ldr r0, [r10, #148]
    mov r1, #1
    strb r1, [r0, #16]
