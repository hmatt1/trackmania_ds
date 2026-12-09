// 0x020824a4 (func_020824a4) from the ROM by windows/asm_func.py.
// Needs: NNS_G2dSetCellAnimationCurrentFrame, func_02083018, _Znwm, NNS_G2dGetAnimSequenceByIdx, NNS_G2dInitCellAnimation, func_02082eec, func_020830b8, data_027e089c, data_027e08a0, func_02078244, MIi_CpuCopy16, NNS_G2dGetAnimCtrlCurrentElement, data_027e08b8, func_020845bc, data_020fc460, data_020fc860, data_027e0284, data_027e0288, data_027e08a8, data_027e08ac, data_027e08b0, data_027e028c, data_027e02ac, NNS_G2dTickCellAnimation
    stmfd sp!, {r4, r5, r6, r7, r8, r9, r10, r11, lr}
    sub sp, sp, #108
    mov r11, sp
    mov r4, r0
    ldr r2, [r4, #76]
    mvn r1, #0
    ldrh r0, [r2, #66]
    cmp r0, r1
    addeq sp, r11, #108
    str r0, [r11, #44]
    ldmeqfd sp!, {r4, r5, r6, r7, r8, r9, r10, r11, pc}
    ldr r0, [r4, #24]
    cmp r0, #0
    addeq sp, r11, #108
    ldmeqfd sp!, {r4, r5, r6, r7, r8, r9, r10, r11, pc}
    ldr r1, [r4, #20]
    cmp r1, #0
    addeq sp, r11, #108
    ldmeqfd sp!, {r4, r5, r6, r7, r8, r9, r10, r11, pc}
    ldrb r0, [r2, #78]
    ldr r6, [r1, #20]
    mov r0, r0, lsl #24
    movs r0, r0, lsr #31
    beq @L88
    ldr r0, [r4, #44]
    ldr r1, [r0, #48]
    cmp r1, #0
    beq @L78
    mov r1, #0
    bl NNS_G2dSetCellAnimationCurrentFrame
@L78:
    ldr r1, [r4, #76]
    ldrb r0, [r1, #78]
    bic r0, r0, #128
    strb r0, [r1, #78]
@L88:
    ldrh r1, [r4, #66]
    ldr r0, [r11, #44]
    cmp r0, r1
    beq @L28c
    ldrh r1, [r6]
    cmp r0, r1
    bgt @Lac
    cmp r0, #0
    bge @Le4
@Lac:
    ldr r3, [r4, #76]
    ldr r1, =0xffff
    ldrb r2, [r3, #78]
    mvn r0, #0
    orr r2, r2, #64
    strb r2, [r3, #78]
    strh r1, [r3, #66]
    strh r1, [r4, #66]
    ldr r1, [r4, #56]
    cmp r1, r0
    beq @L28c
    mov r0, r4
    bl func_02083018
    b @L28c
@Le4:
    ldr r1, [r4, #24]
    ldr r0, [r4, #44]
    ldr r5, [r1, #24]
    cmp r0, #0
    bne @L104
    mov r0, #88
    blx _Znwm
    str r0, [r4, #44]
@L104:
    ldr r0, [r11, #44]
    mov r1, r0, lsl #16
    mov r0, r6
    mov r1, r1, lsr #16
    bl NNS_G2dGetAnimSequenceByIdx
    mov r1, r0
    ldr r0, [r4, #44]
    mov r2, r5
    bl NNS_G2dInitCellAnimation
    ldr r1, [r4, #44]
    mov r0, r4
    ldr r1, [r1, #48]
    bl func_02082eec
    cmp r0, #1
    addeq sp, r11, #108
    ldmeqfd sp!, {r4, r5, r6, r7, r8, r9, r10, r11, pc}
    ldr r1, [r4, #76]
    mvn r0, #0
    ldrh r1, [r1, #70]
    cmp r1, r0
    beq @L170
    mov r0, r4
    bl func_02083018
    ldr r0, [r4, #76]
    ldr r1, =0xffff
    strh r1, [r0, #70]
    strh r1, [r4, #64]
@L170:
    ldr r1, [r4, #56]
    mvn r0, #0
    cmp r1, r0
    bne @L18c
    mov r0, r4
    mov r1, #0
    bl func_020830b8
@L18c:
    ldr r0, [r4, #44]
    mov r7, #0
    ldr r1, [r0, #28]
    ldr r2, [r4, #76]
    ldrh r1, [r1]
    mov r6, r7
    mov r5, r7
    str r1, [r11, #64]
    cmp r1, #0
    add r1, r2, #36
    str r1, [r11, #48]
    ble @L278
@L1bc:
    mov r1, r5, lsl #16
    mov r1, r1, lsr #16
    bl NNS_G2dSetCellAnimationCurrentFrame
    ldr r1, [r11, #48]
    ldr r0, [r4, #44]
    ldr r9, [r1]
    ldr r10, [r0, #48]
    ldr r2, [r1, #4]
    ldrsh r8, [r10, #8]
    ldrsh r3, [r10, #12]
    ldrsh r1, [r10, #10]
    ldrsh r10, [r10, #14]
    sub r3, r8, r3
    mul r3, r9, r3
    sub r1, r1, r10
    cmp r3, r7
    mul r1, r2, r1
    movgt r7, r3
    cmp r1, r6
    movgt r6, r1
    ldrb r1, [r4, #72]
    cmp r1, #0
    ldrne r2, =data_027e089c
    ldreq r2, =data_027e08a0
    ldr r1, [r2]
    cmp r1, #0
    bne @L268
    mov r1, #1
    str r1, [r2]
    ldrb r0, [r4, #75]
    bic r0, r0, #1
    orr r0, r0, #1
    strb r0, [r4, #75]
    ldr r0, [r4, #40]
    blx func_02078244
    ldr r1, [r4, #32]
    ldr r0, [r4, #40]
    ldr r2, [r1, #20]
    ldr r1, [r0, #264]
    ldr r0, [r2, #12]
    mov r2, #512
    bl MIi_CpuCopy16
    b @L278
@L268:
    ldr r1, [r11, #64]
    add r5, r5, #1
    cmp r5, r1
    blt @L1bc
@L278:
    ldr r0, [r4, #44]
    mov r1, #0
    bl NNS_G2dSetCellAnimationCurrentFrame
    ldr r0, [r11, #44]
    strh r0, [r4, #66]
@L28c:
    ldr r1, [r4, #44]
    mov r0, r4
    ldr r1, [r1, #48]
    bl func_02082eec
    cmp r0, #1
    bne @L2bc
    mov r0, r4
    bl func_02083018
    ldr r0, =0xffff
    add sp, r11, #108
    strh r0, [r4, #66]
    ldmfd sp!, {r4, r5, r6, r7, r8, r9, r10, r11, pc}
@L2bc:
    ldr r0, [r4, #24]
    ldr r5, [r0, #24]
    ldr r0, [r5, #12]
    cmp r0, #0
    movne r0, #1
    moveq r0, #0
    cmp r0, #0
    beq @L41c
    ldr r0, [r4, #44]
    bl NNS_G2dGetAnimCtrlCurrentElement
    mov r6, r0
    ldrh r0, [r6]
    ldrh r1, [r4, #68]
    cmp r0, r1
    beq @L41c
    ldr r2, [r5, #12]
    ldr r1, [r4, #28]
    ldr r3, [r2, #4]
    ldr r2, [r1, #20]
    ldrb r1, [r4, #72]
    add r5, r3, r0, lsl #3
    ldr r2, [r2, #20]
    ldr r0, [r3, r0, lsl #3]
    cmp r1, #0
    add r3, r2, r0
    movne r0, #106954752
    ldr r2, [r5, #4]
    ldr r1, [r4, #56]
    moveq r0, #104857600
    add r0, r1, r0
    str r0, [r11, #100]
    add r1, r11, #76
    str r3, [r11, #96]
    str r2, [r11, #104]
    mov r5, #0
    ldr r0, =data_027e08b8
    strb r5, [r1]
    ldr r2, [r0, #4]
    ldr r1, [r0, #8]
    cmp r2, r1
    bcs @L398
    add r5, r2, #1
    sub r2, r5, #1
    mov r1, #12
    mul r3, r2, r1
    ldr r2, [r0]
    ldr r1, [r11, #96]
    str r5, [r0, #4]
    str r1, [r2, r3]
    ldr r0, [r11, #100]
    add r1, r2, r3
    str r0, [r1, #4]
    ldr r0, [r11, #104]
    str r0, [r1, #8]
    b @L3c0
@L398:
    add r2, r11, #77
    sub r3, sp, #4
    strb r5, [r2]
    add r1, r11, #96
    mov sp, r3
    ldrb r2, [r2]
    strb r2, [r3]
    ldmia r3, {r2}
    add sp, r3, #4
    bl _ZNSt13__vec_deleterI14Unk_027e08b8_ESaIS0_EE13sub_push_backERKS0_N10Metrowerks8int2typeILi1EEE
@L3c0:
    ldrh r1, [r6]
    mvn r0, #0
    strh r1, [r4, #68]
    ldrh r1, [r4, #66]
    cmp r1, r0
    beq @L41c
    ldr r1, [r4, #44]
    ldr r0, [r4, #76]
    ldr r7, [r1, #48]
    add r6, r0, #36
    ldrsh r2, [r7, #8]
    ldrsh r1, [r7, #12]
    ldr r3, [r0, #36]
    ldrsh r5, [r7, #10]
    sub r1, r2, r1
    ldrsh r2, [r7, #14]
    mul r1, r3, r1
    ldr r3, [r6, #4]
    sub r2, r5, r2
    str r1, [r0, #56]
    mul r1, r3, r2
    ldr r0, [r4, #76]
    str r1, [r0, #60]
@L41c:
    ldr r2, [r4, #76]
    mov r0, #1
    str r0, [r11]
    ldrb r0, [r2, #78]
    mov r1, r0, lsl #26
    movs r1, r1, lsr #31
    bne @L448
    mov r0, r0, lsl #27
    movs r0, r0, lsr #31
    moveq r0, #0
    streq r0, [r11]
@L448:
    ldrb r0, [r4, #72]
    ldrb r1, [r2, #75]
    add r3, r2, #44
    cmp r0, #0
    str r1, [r11, #4]
    ldrne r1, =data_020fc460
    strne r1, [r11, #72]
    ldreq r1, =data_020fc860
    streq r1, [r11, #72]
    cmp r0, #0
    ldrne r1, =data_027e0284
    ldrne r5, [r1]
    ldreq r1, =data_027e0288
    ldreq r5, [r1]
    cmp r0, #0
    ldrne r1, =data_027e08a8
    ldrne r1, [r1]
    ldreq r1, =data_027e08ac
    ldreq r1, [r1]
    cmp r0, #0
    and r0, r1, #31
    str r0, [r11, #8]
    ldrne r0, =data_027e0284
    ldrne r1, [r0]
    addne r1, r1, #1
    strne r1, [r0]
    ldreq r0, =data_027e0288
    ldreq r1, [r0]
    addeq r1, r1, #1
    streq r1, [r0]
    mov r0, #1
    strh r0, [r4, #62]
    strh r5, [r4, #60]
    ldr r0, [r4, #76]
    cmp r5, #128
    ldrb r0, [r0, #77]
    strb r0, [r4, #73]
    bcs @L9f4
    ldrb r6, [r4, #72]
    ldr r1, =data_027e08b0
    ldr r0, [r4, #76]
    ldr r1, [r1, r6, lsl #2]
    ldr r6, [r3, #4]
    ldr r3, [r3]
    ldrb r0, [r0, #74]
    mov r7, r3, lsl #4
    mov r3, #0
    str r3, [r11, #24]
    mov r0, r0, asr #6
    and r0, r0, #3
    ldr r2, [r4, #44]
    mov r0, r0, lsl #26
    ldr r2, [r2, #48]
    mov r0, r0, lsr #16
    str r0, [r11, #32]
    ldr r0, [r11, #4]
    ldr r3, [r4, #56]
    add r1, r1, #5
    mov r1, r3, lsr r1
    str r1, [r11, #12]
    ldr r1, [r11, #24]
    mov r6, r6, lsl #4
    str r1, [r11, #28]
    mov r1, r6, asr #16
    str r1, [r11, #16]
    mov r1, r7, asr #16
    str r1, [r11, #20]
    cmp r0, #0
    ldr lr, [r2, #4]
    ldrh ip, [r2]
    beq @L658
    mov r0, #255
    mvn r9, #254
    cmp ip, #0
    str r0, [r11, #52]
    mov r10, r9
    mov r3, lr
    ble @L634
@L580:
    ldrh r8, [r3]
    ldrh r7, [r3, #2]
    add r3, r3, #6
    and r1, r8, #255
    mov r1, r1, lsl #16
    mov r2, r1, asr #16
    ands r1, r2, #128
    ldr r1, =0x1ff
    orrne r2, r2, #65280
    and r1, r7, r1
    mov r1, r1, lsl #16
    movne r2, r2, lsl #16
    mov r1, r1, asr #16
    movne r2, r2, asr #16
    ands r6, r1, #256
    str r6, [r11, #68]
    mov r6, r7, asr #14
    and r7, r8, #49152
    orrne r1, r1, #65024
    orr r6, r6, r7, asr #12
    movne r1, r1, lsl #16
    mov r7, r6, lsl #1
    ldr r6, [r11, #52]
    movne r1, r1, asr #16
    cmp r1, r6
    ldr r6, =data_027e028c
    strlt r1, [r11, #52]
    ldrsh r8, [r6, r7]
    ldr r6, =data_027e02ac
    add r1, r1, r8
    cmp r1, r10
    movgt r1, r1, lsl #16
    movgt r10, r1, asr #16
    ldrsh r6, [r6, r7]
    cmp r2, r0
    movlt r0, r2
    add r1, r2, r6
    cmp r1, r9
    movgt r1, r1, lsl #16
    movgt r9, r1, asr #16
    ldr r1, [r11, #24]
    add r1, r1, #1
    str r1, [r11, #24]
    cmp r1, ip
    blt @L580
@L634:
    ldr r1, [r11, #52]
    sub r2, r10, r1
    sub r1, r9, r0
    mov r0, r2, lsl #16
    mov r0, r0, asr #16
    str r0, [r11, #24]
    mov r0, r1, lsl #16
    mov r0, r0, asr #16
    str r0, [r11, #28]
@L658:
    ldr r0, [r11, #4]
    and r3, r0, #1
    and r9, r0, #2
    ldr r0, [r11, #16]
    sub r0, r0, #192
    rsb r0, r0, #0
    str r0, [r11, #56]
    ldr r0, [r11, #8]
    and r0, r0, #31
    mov r0, r0, lsl #9
    str r0, [r11, #60]
    b @L8e0
@L688:
    ldr r1, [r4, #76]
    ldrb r0, [r4, #72]
    ldrb r2, [r1, #77]
    ldrh r6, [lr, #4]
    ldr r7, =data_027e08b0
    ldr r1, =0x3ff
    ldr r0, [r7, r0, lsl #2]
    and r1, r6, r1
    add r2, r2, r6, asr #12
    mov r1, r1, asr r0
    mov r0, r2, lsl #12
    and r0, r0, #61440
    str r0, [r11, #36]
    mov r0, r1, lsl #16
    mov r0, r0, lsr #16
    ldrh r2, [lr]
    str r0, [r11, #40]
    ldrh r1, [lr, #2]
    and r0, r2, #255
    mov r0, r0, lsl #16
    mov r7, r0, asr #16
    ands r0, r7, #128
    ldr r0, =0x1ff
    and r0, r1, r0
    mov r0, r0, lsl #16
    mov r6, r0, asr #16
    orrne r0, r7, #65280
    movne r0, r0, lsl #16
    movne r7, r0, asr #16
    ands r0, r6, #256
    orrne r0, r6, #65024
    movne r0, r0, lsl #16
    movne r6, r0, asr #16
    ldr r0, [r11]
    cmp r0, #0
    bne @L780
    cmp r3, #0
    beq @L74c
    ldr r0, [r11, #24]
    mov r8, r1, asr #14
    sub r0, r0, r6
    and r6, r2, #49152
    orr r6, r8, r6, asr #12
    mov r8, r6, lsl #1
    ldr r6, =data_027e028c
    ldrsh r6, [r6, r8]
    sub r0, r0, r6
    mov r0, r0, lsl #16
    mov r6, r0, asr #16
@L74c:
    cmp r9, #0
    beq @L780
    ldr r0, [r11, #28]
    mov r8, r1, asr #14
    sub r0, r0, r7
    and r7, r2, #49152
    orr r7, r8, r7, asr #12
    mov r8, r7, lsl #1
    ldr r7, =data_027e02ac
    ldrsh r7, [r7, r8]
    sub r0, r0, r7
    mov r0, r0, lsl #16
    mov r7, r0, asr #16
@L780:
    ldr r0, [r11, #16]
    add r0, r0, r7
    mov r0, r0, lsl #16
    mov r0, r0, asr #16
    cmp r0, #192
    bgt @L7b8
    mov r8, r1, asr #14
    and r1, r2, #49152
    orr r1, r8, r1, asr #12
    mov r8, r1, lsl #1
    ldr r1, =data_027e02ac
    ldrsh r1, [r1, r8]
    adds r0, r0, r1
    bpl @L7c4
@L7b8:
    ldr r0, [r11, #56]
    mov r0, r0, lsl #16
    mov r7, r0, asr #16
@L7c4:
    ldr r1, [r11, #16]
    and r0, r2, #65024
    add r1, r1, r7
    and r1, r1, #255
    orr r1, r0, r1
    ldr r0, [r11, #20]
    ldr r7, [r11, #12]
    add r2, r0, r6
    ldr r0, =0x1ff
    ldr r6, [r11, #36]
    and r2, r2, r0
    ldr r0, [r11, #32]
    orr r0, r6, r0
    ldr r6, [r11, #40]
    add r7, r7, r6
    ldr r6, =0x3ff
    and r6, r7, r6
    orr r0, r0, r6
    ldr r6, [r11]
    mov r7, r5, lsl #3
    cmp r6, #0
    ldr r6, [r11, #72]
    strh r1, [r6, r7]
    ldrh r6, [lr, #2]
    ldr r1, [r11, #72]
    and r6, r6, #65024
    add r1, r1, r5, lsl #3
    orr r2, r6, r2
    strh r2, [r1, #2]
    strh r0, [r1, #4]
    beq @L860
    ldrh r0, [r1]
    orr r0, r0, #768
    strh r0, [r1]
    ldrh r2, [r1, #2]
    ldr r0, [r11, #60]
    orr r0, r2, r0
    strh r0, [r1, #2]
    b @L888
@L860:
    cmp r3, #0
    ldrneh r0, [r1, #2]
    eorne r0, r0, #4096
    strneh r0, [r1, #2]
    cmp r9, #0
    ldrne r0, [r11, #72]
    addne r1, r0, r5, lsl #3
    ldrneh r0, [r1, #2]
    eorne r0, r0, #8192
    strneh r0, [r1, #2]
@L888:
    sub r0, ip, #1
    mov r0, r0, lsl #16
    movs ip, r0, lsr #16
    beq @L8e0
    ldrb r0, [r4, #72]
    cmp r0, #0
    ldreq r0, =data_027e0288
    ldreq r0, [r0]
    addeq r1, r0, #1
    ldreq r0, =data_027e0288
    streq r1, [r0]
    beq @L8cc
    ldr r0, =data_027e0284
    ldr r0, [r0]
    add r1, r0, #1
    ldr r0, =data_027e0284
    str r1, [r0]
@L8cc:
    add r5, r5, #1
    add lr, lr, #6
    ldrh r0, [r4, #62]
    add r0, r0, #1
    strh r0, [r4, #62]
@L8e0:
    cmp ip, #0
    beq @L8f0
    cmp r5, #127
    bcc @L688
@L8f0:
    ldr r0, [r11]
    cmp r0, #0
    beq @L9f4
    ldr r1, [r4, #76]
    ldrb r0, [r4, #72]
    add r5, r1, #36
    ldrh r1, [r1, #52]
    cmp r0, #0
    ldrne r0, =data_020fc460
    mov r1, r1, asr #4
    mov r3, r1, lsl #1
    add r1, r3, #1
    ldr r2, =FX_SinCosTable_
    mov r3, r3, lsl #1
    ldrsh r3, [r2, r3]
    mov r1, r1, lsl #1
    ldrsh r2, [r2, r1]
    rsb r1, r3, #0
    str r3, [r11, #84]
    str r2, [r11, #80]
    str r2, [r11, #92]
    str r1, [r11, #88]
    ldreq r0, =data_020fc860
    ldr r1, [r5, #4]
    ldr r2, [r11, #8]
    cmp r1, #0
    add r6, r0, r2, lsl #5
    moveq r7, #0
    beq @L970
    mov r0, #4096
    bl FX_Div
    mov r7, r0
@L970:
    ldr r1, [r5]
    cmp r1, #0
    moveq r2, #0
    beq @L98c
    mov r0, #4096
    bl FX_Div
    mov r2, r0
@L98c:
    add r0, r11, #80
    mov r3, r7
    mov r1, r0
    bl MTX_ScaleApply22
    ldr r0, [r11, #80]
    mov r0, r0, asr #4
    strh r0, [r6, #6]
    ldr r0, [r11, #84]
    mov r0, r0, asr #4
    strh r0, [r6, #14]
    ldr r0, [r11, #88]
    mov r0, r0, asr #4
    strh r0, [r6, #22]
    ldr r0, [r11, #92]
    mov r0, r0, asr #4
    strh r0, [r6, #30]
    ldrb r0, [r4, #72]
    cmp r0, #0
    ldrne r0, =data_027e08a8
    ldrne r1, [r0]
    addne r1, r1, #1
    strne r1, [r0]
    ldreq r0, =data_027e08ac
    ldreq r1, [r0]
    addeq r1, r1, #1
    streq r1, [r0]
@L9f4:
    ldr r0, [r4, #44]
    mov r1, #4096
    bl NNS_G2dTickCellAnimation
    add sp, r11, #108
    ldmfd sp!, {r4, r5, r6, r7, r8, r9, r10, r11, pc}
