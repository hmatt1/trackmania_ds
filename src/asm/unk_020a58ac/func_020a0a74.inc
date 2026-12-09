// 020a0a74 (func_020a0a74) from the ROM by windows/asm_func.py.
// Needs: data_020ffca4, _Znwm, _ZN12Unk_020a79acC1Ev, func_020a7614, _ZNSt13__vec_deleterI16Unk_0205d438_HitSaIS0_EE12erase_at_endEmN10Metrowerks8int2typeILi0EEE
    stmfd sp!, {r4, r5, r6, r7, r8, r9, r10, r11, lr}
    sub sp, sp, #164
    mov r11, sp
    mov r8, r0
    ldrb r0, [r8, #874]
    mov r4, r2
    cmp r0, #0
    addne sp, r11, #164
    ldmnefd sp!, {r4, r5, r6, r7, r8, r9, r10, r11, pc}
    ldr r0, [r8, #1012]
    cmp r0, #6
    addgt sp, r11, #164
    ldmgtfd sp!, {r4, r5, r6, r7, r8, r9, r10, r11, pc}
    mov r0, #12
    mul r0, r1, r0
    str r0, [r11, #64]
    add r0, r8, r0
    ldr r0, [r0, #440]
    cmp r0, #0
    addeq sp, r11, #164
    ldmeqfd sp!, {r4, r5, r6, r7, r8, r9, r10, r11, pc}
    ldr r0, [r11, #64]
    add r3, r8, #436
    ldr r7, [r3, r0]
    ldr r1, [r4]
    add r0, r11, #136
    str r1, [r11, #136]
    ldr r1, [r4, #4]
    mov r2, r0
    str r1, [r11, #140]
    ldr r5, [r4, #8]
    add r1, r8, #212
    str r5, [r11, #144]
    ldr r5, [r11, #64]
    add r3, r3, r5
    str r3, [r11, #8]
    bl MTX_MultVec43
    ldr r1, [r4]
    add r0, r11, #148
    str r1, [r11, #148]
    ldr r1, [r4, #4]
    mov r2, r0
    str r1, [r11, #152]
    ldr r3, [r4, #8]
    add r1, r8, #664
    str r3, [r11, #156]
    ldr r6, [r11, #136]
    ldr r5, [r11, #140]
    ldr r4, [r11, #144]
    bl MTX_MultVec43
    ldr r1, [r11, #148]
    ldr r0, [r11, #152]
    sub r9, r6, r1
    sub r0, r5, r0
    ldr r1, [r11, #156]
    str r0, [r11, #12]
    mov r0, #68
    sub r10, r4, r1
    bl FX_Inv
    smull r3, r2, r9, r0
    ldr r9, [r11, #12]
    smull r1, ip, r10, r0
    smull r0, r10, r9, r0
    str r10, [r11, #68]
    ldr r10, [r8, #256]
    ldr r9, [r8, #252]
    sub r4, r4, r10
    str r4, [r11, #4]
    sub r4, r5, r9
    ldr r5, [r7, #24]
    ldr r9, [r8, #248]
    str r5, [r11, #16]
    sub r5, r6, r9
    str r5, [r11]
    ldr r5, [r11, #16]
    mov r5, r5, asr #31
    str r5, [r11, #20]
    ldr r5, [r7, #20]
    str r5, [r11, #32]
    ldr r5, [r7, #28]
    str r5, [r11, #24]
    ldr r5, [r11, #32]
    mov r5, r5, asr #31
    str r5, [r11, #36]
    ldr r5, [r11, #24]
    mov r5, r5, asr #31
    str r5, [r11, #28]
    mov r5, #0
    str r5, [r11, #80]
    mov r5, #2048
    adds r6, r1, r5
    adc r1, ip, #0
    mov r6, r6, lsr #12
    orr r6, r6, r1, lsl #20
    adds r1, r3, r5
    adc r2, r2, #0
    mov r1, r1, lsr #12
    orr r1, r1, r2, lsl #20
    adds r2, r0, r5
    ldr r0, [r11, #68]
    mov r2, r2, lsr #12
    adc r0, r0, #0
    orr r2, r2, r0, lsl #20
    ldr r0, [r11, #16]
    smull r9, r3, r2, r0
    ldr r0, [r11, #32]
    ldr r2, [r8, #136]
    smlal r9, r3, r1, r0
    ldr r0, [r11, #24]
    add r2, r2, #4096
    smlal r9, r3, r6, r0
    adds r0, r9, r5
    adc r1, r3, #0
    mov r0, r0, lsr #12
    orrs r0, r0, r1, lsl #20
    ldr r1, [r11, #4]
    ldrpl r0, [r11, #80]
    rsb r5, r2, #0
    smull r2, r0, r5, r0
    str r0, [r11, #76]
    mov r1, r1, asr #31
    str r1, [r11, #60]
    mov r1, r4, asr #31
    str r1, [r11, #52]
    ldr r1, [r11]
    ldr r0, [r11, #24]
    str r2, [r11, #72]
    umull r5, r2, r4, r0
    ldr r0, [r11, #28]
    mov r1, r1, asr #31
    mla r2, r4, r0, r2
    str r1, [r11, #44]
    ldr r6, [r11, #52]
    ldr r0, [r11, #24]
    mov r3, #2048
    mla r2, r6, r0, r2
    ldr r6, [r11, #4]
    ldr r0, [r11, #16]
    ldr r1, =0x1ffe
    umull r9, r0, r6, r0
    subs r5, r5, r9
    mov r9, r6
    ldr r6, [r11, #20]
    mla r0, r9, r6, r0
    ldr r9, [r11, #60]
    ldr r6, [r11, #16]
    mla r0, r9, r6, r0
    sbc r0, r2, r0
    adds r5, r5, r3
    adc r2, r0, #0
    mov r0, r5, lsr #12
    orr r0, r0, r2, lsl #20
    ldr r9, [r11, #4]
    ldr r2, [r11, #32]
    umull r6, r5, r9, r2
    ldr r2, [r11, #36]
    mla r5, r9, r2, r5
    ldr r9, [r11, #60]
    ldr r2, [r11, #32]
    mla r5, r9, r2, r5
    ldr r9, [r11]
    ldr r2, [r11, #24]
    umull r10, r2, r9, r2
    subs r6, r6, r10
    mov r10, r9
    ldr r9, [r11, #28]
    mla r2, r10, r9, r2
    ldr r10, [r11, #44]
    ldr r9, [r11, #24]
    mla r2, r10, r9, r2
    sbc r2, r5, r2
    adds r5, r6, r3
    adc r2, r2, #0
    mov r9, r5, lsr #12
    orr r9, r9, r2, lsl #20
    smull r6, r5, r9, r9
    smlal r6, r5, r0, r0
    ldr r2, [r11]
    ldr r0, [r11, #16]
    mov r9, r2
    umull r0, ip, r2, r0
    ldr r2, [r11, #20]
    mla ip, r9, r2, ip
    ldr r2, [r11, #16]
    mov r9, r10
    mla ip, r9, r2, ip
    ldr r2, [r11, #32]
    umull r2, r9, r4, r2
    subs lr, r0, r2
    ldr r0, [r11, #36]
    ldr r2, [r11, #52]
    mla r9, r4, r0, r9
    ldr r0, [r11, #32]
    mla r9, r2, r0, r9
    sbc r0, ip, r9
    adds r2, lr, r3
    adc r0, r0, #0
    mov r2, r2, lsr #12
    orr r2, r2, r0, lsl #20
    ldr r0, [r11, #72]
    smlal r6, r5, r2, r2
    adds r9, r0, r3
    ldr r0, [r11, #76]
    adc r2, r0, #0
    adds r0, r6, r3
    mov r6, r9, lsr #12
    orr r6, r6, r2, lsl #20
    adc r2, r5, #0
    mov r0, r0, lsr #12
    orr r0, r0, r2, lsl #20
    bl FX_Div
    mov r5, r0
    mov r0, #40960
    bl FX_Inv
    adds r1, r0, r5
    moveq r0, #0
    beq @L36c
    mov r0, r6
    bl FX_Div
@L36c:
    ldr r1, [r7, #24]
    ldr r2, [r7, #28]
    add r1, r1, #4096
    smull r9, r6, r1, r0
    smull r5, r3, r2, r0
    ldr r1, [r7, #20]
    mov r2, #0
    smull r10, r0, r1, r0
    mov r1, #2048
    adds r10, r10, r1
    adc r0, r0, #0
    mov r10, r10, lsr #12
    orr r10, r10, r0, lsl #20
    str r10, [r11, #88]
    adds r0, r9, r1
    adc r6, r6, #0
    mov r0, r0, lsr #12
    orr r0, r0, r6, lsl #20
    adds r5, r5, r1
    adc r3, r3, #0
    mov r5, r5, lsr #12
    orr r5, r5, r3, lsl #20
    str r5, [r11, #96]
    str r0, [r11, #92]
    ldr r3, [r7, #24]
    smull r5, r3, r0, r3
    adds r1, r5, r1
    adc r0, r3, #0
    mov r1, r1, lsr #12
    orr r1, r1, r0, lsl #20
    str r1, [r11, #92]
    ldr r0, [r8, #820]
    cmp r0, #8
    ble @L674
    ldr r0, [r11]
    str r4, [r11, #104]
    str r0, [r11, #100]
    ldr r0, [r11, #4]
    str r0, [r11, #108]
    ldr r0, [r11]
    cmp r0, #0
    bne @L438
    cmp r4, #0
    bne @L438
    ldr r0, [r11, #4]
    cmp r0, #0
    moveq r0, #4096
    streq r2, [r11, #100]
    streq r2, [r11, #104]
    streq r0, [r11, #108]
    beq @L444
@L438:
    add r0, r11, #100
    mov r1, r0
    bl VEC_Normalize
@L444:
    ldr r0, [r11, #104]
    ldr r10, =0x333
    rsb r6, r0, #0
    mov r1, #0
    umull r5, r3, r6, r10
    ldr r2, [r11, #100]
    ldr r0, [r11, #108]
    rsb ip, r2, #0
    rsb r9, r0, #0
    mov r0, #2048
    mla r3, r6, r1, r3
    mov r2, r6, asr #31
    mla r3, r2, r10, r3
    adds r5, r5, r0
    str r6, [r11, #104]
    adc r2, r3, #0
    mov r6, r5, lsr #12
    orr r6, r6, r2, lsl #20
    str ip, [r11, #100]
    str r9, [r11, #108]
    str r6, [r11, #104]
    ldr r3, [r7, #28]
    ldr r2, [r7, #24]
    smull r5, r3, r6, r3
    smull r2, lr, r9, r2
    subs r2, r5, r2
    sbc r3, r3, lr
    adds r5, r2, r0
    adc r2, r3, #0
    mov r3, r5, lsr #12
    orr r3, r3, r2, lsl #20
    str r3, [r11, #112]
    ldr r2, [r7, #20]
    ldr r5, [r7, #28]
    smull r3, r2, r9, r2
    smull r9, r5, ip, r5
    subs r3, r3, r9
    sbc r2, r2, r5
    adds r3, r3, r0
    adc r2, r2, #0
    mov r3, r3, lsr #12
    orr r3, r3, r2, lsl #20
    str r3, [r11, #116]
    ldr r2, [r7, #24]
    ldr r5, [r7, #20]
    smull r3, r2, ip, r2
    smull r9, r5, r6, r5
    subs r3, r3, r9
    sbc r2, r2, r5
    adds r3, r3, r0
    adc r0, r2, #0
    mov r2, r3, lsr #12
    orr r2, r2, r0, lsl #20
    str r2, [r11, #120]
    ldr r0, [r7]
    mov lr, #245760
    rsb r0, r0, #12288
    add r0, r0, r0, lsr #31
    movs r10, r0, asr #1
    movmi r10, r1
    mov r1, #0
    umull ip, r9, r10, lr
    mla r9, r10, r1, r9
    mov r6, r10, asr #31
    mov r0, #2048
    mla r9, r6, lr, r9
    adds r10, ip, r0
    adc r6, r9, #0
    mov r9, r10, lsr #12
    ldr r5, [r11, #112]
    orr r9, r9, r6, lsl #20
    smull r10, r6, r5, r9
    adds r10, r10, r0
    adc r5, r6, #0
    mov r6, r10, lsr #12
    orr r6, r6, r5, lsl #20
    ldr r3, [r11, #116]
    str r6, [r11, #112]
    smull r6, r5, r3, r9
    ldr r2, [r11, #120]
    adds r6, r6, r0
    smull r9, r3, r2, r9
    adc r2, r5, #0
    mov r5, r6, lsr #12
    orr r5, r5, r2, lsl #20
    str r5, [r11, #116]
    adds r5, r9, r0
    adc r2, r3, #0
    mov r3, r5, lsr #12
    orr r3, r3, r2, lsl #20
    str r3, [r11, #120]
    ldr r5, [r7, #24]
    ldr r2, =0x19a
    mov r3, r5, asr #31
    umull r6, r2, r5, r2
    mla r2, r5, r1, r2
    ldr r1, =0x19a
    mla r2, r3, r1, r2
    adds r1, r6, r0
    adc r0, r2, #0
    mov r2, r1, lsr #12
    orrs r2, r2, r0, lsl #20
    ldr r1, [r11, #112]
    rsbmi r2, r2, #0
    ldr r0, [r11, #120]
    smull r5, r3, r1, r2
    smull r2, r1, r0, r2
    mov r0, #2048
    adds r5, r5, r0
    adc r3, r3, #0
    adds r2, r2, r0
    mov r0, r5, lsr #12
    orr r0, r0, r3, lsl #20
    str r0, [r11, #112]
    adc r0, r1, #0
    mov r1, r2, lsr #12
    orr r1, r1, r0, lsl #20
    str r1, [r11, #120]
    ldrb r0, [r8, #1019]
    ldr r1, [r11, #112]
    cmp r0, #0
    ldreq r0, [r11, #116]
    rsbeq r0, r0, #0
    streq r0, [r11, #116]
    ldr r2, [r8, #300]
    add r0, r11, #112
    add r1, r2, r1
    str r1, [r8, #300]
    ldr r2, [r8, #304]
    ldr r1, [r11, #116]
    add r1, r2, r1
    str r1, [r8, #304]
    ldr r2, [r8, #308]
    ldr r1, [r11, #120]
    add r1, r2, r1
    str r1, [r8, #308]
    bl VEC_Mag
    ldr r1, [r8, #812]
    add r0, r1, r0
    str r0, [r8, #812]
@L674:
    mov r0, #4096
    mov r1, #40960
    bl FX_Div
    ldr r1, [r11, #96]
    ldr r5, [r11, #92]
    smull r9, r2, r1, r0
    smull r3, r1, r5, r0
    mov r5, #2048
    adds r10, r9, r5
    adc r9, r2, #0
    mov r2, r10, lsr #12
    orr r2, r2, r9, lsl #20
    adds r9, r3, r5
    adc r3, r1, #0
    mov r1, r9, lsr #12
    ldr r9, [r11, #88]
    orr r1, r1, r3, lsl #20
    smull r10, r0, r9, r0
    adds r9, r10, r5
    ldr ip, [r8, #288]
    adc r0, r0, #0
    mov r9, r9, lsr #12
    orr r9, r9, r0, lsl #20
    add r0, ip, r9
    str r0, [r8, #288]
    ldr ip, [r8, #292]
    ldr r0, [r11]
    mov r3, #3072
    umull lr, r9, r0, r3
    add r0, ip, r1
    str r0, [r8, #292]
    ldr r0, [r11]
    mov r6, #0
    mla r9, r0, r6, r9
    ldr r0, [r11, #44]
    adds r1, lr, r5
    mla r9, r0, r3, r9
    adc r0, r9, #0
    mov r9, r1, lsr #12
    umull r10, r1, r4, r3
    orr r9, r9, r0, lsl #20
    ldr r0, [r8, #296]
    mla r1, r4, r6, r1
    add r0, r0, r2
    str r0, [r8, #296]
    ldr r0, [r11, #52]
    ldr r4, [r7, #8]
    adds r2, r10, r5
    mla r1, r0, r3, r1
    adc r0, r1, #0
    str r4, [r8, #328]
    mov r2, r2, lsr #12
    ldr r1, [r11, #4]
    orr r2, r2, r0, lsl #20
    umull r10, r0, r1, r3
    ldr r4, [r11, #4]
    adds r1, r10, r5
    mla r0, r4, r6, r0
    ldr r4, [r11, #60]
    mov r1, r1, lsr #12
    mla r0, r4, r3, r0
    adc r0, r0, #0
    orr r1, r1, r0, lsl #20
    ldr r0, [r7, #12]
    str r0, [r8, #332]
    ldr r0, [r7, #16]
    str r0, [r8, #336]
    ldr r3, [r7, #20]
    subs r0, r3, r9
    str r3, [r11, #124]
    ldr r3, [r7, #24]
    sub r2, r3, r2
    str r3, [r11, #128]
    ldr r3, [r7, #28]
    str r0, [r11, #124]
    sub r0, r3, r1
    str r3, [r11, #132]
    str r2, [r11, #128]
    str r0, [r11, #132]
    bne @L7d4
    cmp r2, #0
    bne @L7d4
    cmp r0, #0
    moveq r0, #4096
    streq r6, [r11, #124]
    streq r6, [r11, #128]
    streq r0, [r11, #132]
    beq @L7e0
@L7d4:
    add r0, r11, #124
    mov r1, r0
    bl VEC_Normalize
@L7e0:
    mov r2, #0
    str r2, [r11, #128]
    ldr r1, [r7]
    mov r0, #17408
    umull r5, r4, r1, r0
    mla r4, r1, r2, r4
    mov r1, r1, asr #31
    mov r3, #2048
    adds r5, r5, r3
    mla r4, r1, r0, r4
    adc r0, r4, #0
    mov r1, r5, lsr #12
    orr r1, r1, r0, lsl #20
    ldr r0, [r11, #124]
    ldr r4, [r11, #132]
    smull r6, r5, r0, r1
    adds r0, r6, r3
    adc r5, r5, #0
    mov r0, r0, lsr #12
    orr r0, r0, r5, lsl #20
    str r0, [r11, #124]
    smull r6, r5, r2, r1
    smull r2, r1, r4, r1
    adds r6, r6, r3
    adc r4, r5, #0
    adds r2, r2, r3
    mov r3, r6, lsr #12
    orr r3, r3, r4, lsl #20
    str r3, [r11, #128]
    adc r1, r1, #0
    mov r2, r2, lsr #12
    orr r2, r2, r1, lsl #20
    str r2, [r11, #132]
    ldr r2, [r8, #268]
    ldr r1, =data_020ffca4
    add r0, r2, r0
    str r0, [r8, #268]
    ldr r2, [r8, #272]
    ldr r0, [r11, #128]
    add r0, r2, r0
    str r0, [r8, #272]
    ldr r2, [r8, #276]
    ldr r0, [r11, #132]
    add r0, r2, r0
    str r0, [r8, #276]
    ldr r2, [r8, #316]
    ldr r0, [r7, #20]
    add r0, r2, r0
    str r0, [r8, #316]
    ldr r2, [r8, #320]
    ldr r0, [r7, #24]
    add r0, r2, r0
    str r0, [r8, #320]
    ldr r2, [r8, #324]
    ldr r0, [r7, #28]
    add r0, r2, r0
    str r0, [r8, #324]
    ldr r0, [r8, #312]
    add r0, r0, #1
    str r0, [r8, #312]
    ldr r0, [r1]
    cmp r0, #0
    bne @L8f8
    mov r0, #72
    blx _Znwm
    cmp r0, #0
    beq @L8f0
    bl _ZN12Unk_020a79acC1Ev
@L8f0:
    ldr r1, =data_020ffca4
    str r0, [r1]
@L8f8:
    ldr r0, =data_020ffca4
    ldr r1, [r8, #768]
    ldr r0, [r0]
    bl func_020a7614
    ldr r0, [r11, #64]
    add r2, r11, #84
    add r0, r8, r0
    ldr r1, [r0, #440]
    mov r0, #0
    strb r0, [r2]
    sub r3, sp, #4
    ldr r0, [r11, #8]
    mov sp, r3
    ldrb r2, [r2]
    strb r2, [r3]
    ldmia r3, {r2}
    add sp, r3, #4
    bl _ZNSt13__vec_deleterI16Unk_0205d438_HitSaIS0_EE12erase_at_endEmN10Metrowerks8int2typeILi0EEE
    mov r1, #1
    add r0, r11, #88
    strb r1, [r8, #780]
    bl VEC_Mag
    ldr r1, [r8, #812]
    add r0, r1, r0
    str r0, [r8, #812]
    add sp, r11, #164
    ldmfd sp!, {r4, r5, r6, r7, r8, r9, r10, r11, pc}
