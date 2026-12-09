// 020a17c0 (_ZN12Unk_020a58ac13func_020a17c0Ev) from the ROM by windows/asm_func.py.
// Needs: _ZN14Unk_020dec44_TI12Unk_020debe8E10s_instanceE, func_020a15f0, func_020a13e8, func_020a1550, func_020a0a74, _ZNSt13__vec_deleterI16Unk_0205d438_HitSaIS0_EE12erase_at_endEmN10Metrowerks8int2typeILi0EEE, _ZmlIlE16Unk_020738a0_VecT_RKS0_, _s32_div_f, _ZN16Unk_020738a0_VecC1ERKS_, _ZNK16Unk_020738a0_Vec3dotERKS_, func_020a21d0, func_020a2190, _dflt, _dadd, _dfix
    stmfd sp!, {r4, r5, r6, r7, r8, r9, r10, r11, lr}
    sub sp, sp, #188
    mov r11, sp
    mov r4, r0
    mov r2, #0
    str r2, [r4, #300]
    str r2, [r4, #304]
    str r2, [r4, #308]
    str r2, [r4, #288]
    str r2, [r4, #292]
    str r2, [r4, #296]
    str r2, [r4, #316]
    str r2, [r4, #320]
    str r2, [r4, #324]
    str r2, [r4, #312]
    str r2, [r4, #328]
    str r2, [r4, #332]
    ldr r0, =_ZN14Unk_020dec44_TI12Unk_020debe8E10s_instanceE
    str r2, [r4, #336]
    ldr r6, [r0]
    mov r1, #1
    mov r0, r6
    ldr r3, [r0]
    ldr r3, [r3, #36]
    blx r3
    ldrb r5, [r4, #260]
    mov r8, #0
    strb r8, [r4, #280]
    strb r8, [r4, #260]
    strb r8, [r4, #532]
    ldr r0, [r4, #584]
    cmp r0, #0
    ble @Lb0
    add r7, r4, #340
@L88:
    ldr r1, [r4, #580]
    mov r0, r4
    ldr r1, [r1, r8, lsl #2]
    mov r2, r7
    bl func_020a15f0
    ldr r0, [r4, #584]
    add r8, r8, #1
    cmp r8, r0
    add r7, r7, #12
    blt @L88
@Lb0:
    ldr r0, [r4, #772]
    mov r2, #2048
    ldr r3, [r0, #636]
    ldr r0, =0xae1
    mov r1, r3, asr #31
    mov r1, r1, lsl #11
    mov r7, r3, lsl #11
    adds r7, r7, r2
    orr r1, r1, r3, lsr #21
    adc r1, r1, #0
    mov r3, r7, lsr #12
    orr r3, r3, r1, lsl #20
    umull r8, r7, r3, r0
    mov r1, #0
    mla r7, r3, r1, r7
    mov r3, r3, asr #31
    adds r8, r8, r2
    mla r7, r3, r0, r7
    ldr r2, [r4, #156]
    adc r0, r7, #0
    mov r3, r8, lsr #12
    orr r3, r3, r0, lsl #20
    add r0, r3, r2
    str r1, [r11, #8]
    str r1, [r11, #16]
    str r0, [r11, #12]
    ldr r0, [r4, #892]
    add r2, r11, #8
    str r0, [r11, #20]
    ldr r0, [r4, #896]
    add r3, r11, #20
    str r0, [r11, #24]
    ldr r7, [r4, #900]
    mov r0, r4
    str r7, [r11, #28]
    ldr r7, [r4, #880]
    str r7, [r11, #32]
    ldr r7, [r4, #884]
    str r7, [r11, #36]
    ldr r7, [r4, #888]
    str r7, [r11, #40]
    ldr r7, [r4, #916]
    str r7, [r11, #44]
    ldr r7, [r4, #920]
    str r7, [r11, #48]
    ldr r7, [r4, #924]
    str r7, [r11, #52]
    ldr r7, [r4, #904]
    str r7, [r11, #56]
    ldr r7, [r4, #908]
    str r7, [r11, #60]
    ldr r7, [r4, #912]
    str r7, [r11, #64]
    bl func_020a13e8
    add r2, r11, #8
    mov r0, r4
    mov r1, #1
    add r3, r11, #32
    bl func_020a13e8
    mov r0, r4
    mov r1, #2
    add r2, r11, #8
    add r3, r11, #44
    bl func_020a13e8
    mov r0, r4
    mov r1, #3
    add r2, r11, #8
    add r3, r11, #56
    bl func_020a13e8
    ldr r0, [r4, #228]
    cmp r0, #0
    movge r0, #0
    strgeb r0, [r4, #1004]
    bge @L234
    mov r0, #1
    strb r0, [r4, #1004]
    ldr r1, [r4, #248]
    ldr r0, =_ZN14Unk_020dec44_TI12Unk_020debe8E10s_instanceE
    str r1, [r11, #68]
    ldr r1, [r4, #252]
    ldr r0, [r0]
    str r1, [r11, #72]
    ldr r1, [r4, #256]
    mov r3, #8192
    str r1, [r11, #76]
    ldr r2, [r4, #224]
    add r1, r11, #68
    str r2, [r11, #80]
    ldr r7, [r4, #228]
    add r2, r4, #484
    str r7, [r11, #84]
    ldr r7, [r4, #232]
    str r7, [r11, #88]
    str r3, [r11, #92]
    ldr r3, [r0]
    ldr r3, [r3, #40]
    blx r3
@L234:
    ldrb r0, [r4, #874]
    cmp r0, #0
    bne @L24c
    ldrb r0, [r4, #875]
    cmp r0, #0
    beq @L2b4
@L24c:
    mov r0, #1
    strb r0, [r4, #1016]
    ldr r1, [r4, #248]
    ldr r0, =_ZN14Unk_020dec44_TI12Unk_020debe8E10s_instanceE
    str r1, [r11, #96]
    ldr r1, [r4, #252]
    ldr r0, [r0]
    str r1, [r11, #100]
    ldr r2, [r4, #256]
    mov r1, #4096
    str r2, [r11, #104]
    ldr r7, [r4, #232]
    ldr r2, [r4, #224]
    ldr r3, [r4, #228]
    rsb r7, r7, #0
    rsb r2, r2, #0
    rsb r3, r3, #0
    str r2, [r11, #108]
    str r1, [r11, #120]
    str r7, [r11, #116]
    str r3, [r11, #112]
    ldr r3, [r0]
    add r1, r11, #96
    ldr r3, [r3, #40]
    add r2, r4, #496
    blx r3
@L2b4:
    mov r0, r6
    ldr r1, [r0]
    ldr r1, [r1, #44]
    blx r1
    ldr r0, [r4, #584]
    mov r8, #0
    mov r7, r8
    cmp r0, #0
    ble @L314
    add r6, r4, #340
@L2dc:
    ldr r1, [r4, #580]
    mov r0, r4
    ldr r1, [r1, r7, lsl #2]
    mov r2, r6
    bl func_020a1550
    add r1, r4, r7
    cmp r0, #0
    strb r0, [r1, #262]
    ldr r0, [r4, #584]
    add r7, r7, #1
    addne r8, r8, #1
    cmp r7, r0
    add r6, r6, #12
    blt @L2dc
@L314:
    cmp r8, #4
    moveq r0, #1
    movne r0, #0
    strb r0, [r4, #261]
    cmp r5, #0
    bne @L33c
    ldrb r0, [r4, #260]
    cmp r0, #0
    movne r0, #1
    bne @L340
@L33c:
    mov r0, #0
@L340:
    strb r0, [r4, #532]
    mov r1, #0
    strb r1, [r4, #780]
    add r2, r11, #20
    mov r0, r4
    str r1, [r4, #812]
    bl func_020a0a74
    add r2, r11, #32
    mov r0, r4
    mov r1, #1
    bl func_020a0a74
    add r2, r11, #44
    mov r0, r4
    mov r1, #2
    bl func_020a0a74
    add r2, r11, #56
    mov r0, r4
    mov r1, #3
    bl func_020a0a74
    ldrb r0, [r4, #1004]
    cmp r0, #0
    beq @L3e8
    ldr r0, [r4, #488]
    add r2, r11, #4
    cmp r0, #0
    ldrne r0, [r4, #484]
    sub r3, sp, #4
    ldrne r0, [r0, #12]
    addne r0, r0, #4096
    strne r0, [r4, #1008]
    moveq r0, #0
    streqb r0, [r4, #1004]
    ldr r1, [r4, #488]
    mov r0, #0
    strb r0, [r2]
    add r0, r4, #484
    mov sp, r3
    ldrb r2, [r2]
    strb r2, [r3]
    ldmia r3, {r2}
    add sp, r3, #4
    bl _ZNSt13__vec_deleterI16Unk_0205d438_HitSaIS0_EE12erase_at_endEmN10Metrowerks8int2typeILi0EEE
@L3e8:
    ldrb r0, [r4, #1016]
    cmp r0, #0
    beq @L528
    ldr r0, [r4, #500]
    cmp r0, #0
    beq @L4f4
    ldr r0, [r4, #564]
    ldr r5, [r4, #496]
    sub r0, r0, #4096
    cmp r0, #20480
    movgt r0, #20480
    cmp r0, #0
    movlt r0, #0
    mov r1, #20480
    bl FX_Div
    ldr r3, [r5, #28]
    ldr r2, [r5, #24]
    ldr r1, [r5, #20]
    mov r6, r0, asr #31
    rsb r3, r3, #0
    rsb r2, r2, #0
    rsb r1, r1, #0
    mov r6, r6, lsl #13
    str r1, [r11, #148]
    str r2, [r11, #152]
    str r3, [r11, #156]
    mov r2, r0, lsl #13
    mov r1, #2048
    adds r2, r2, r1
    orr r6, r6, r0, lsr #19
    ldr r1, [r5]
    adc r0, r6, #0
    mov r5, r2, lsr #12
    cmp r1, #0
    orr r5, r5, r0, lsl #20
    add r2, r11, #148
    rsblt r1, r1, #0
    add r0, r11, #124
    bl _ZmlIlE16Unk_020738a0_VecT_RKS0_
    ldr r2, [r11, #132]
    ldr r1, [r11, #128]
    smull r3, r7, r2, r5
    mov r6, #2048
    adds r9, r3, r6
    ldr r0, [r11, #124]
    smull r3, r8, r1, r5
    adc r2, r7, #0
    adds r1, r3, r6
    smull r7, r5, r0, r5
    adc r0, r8, #0
    adds r6, r7, r6
    mov r1, r1, lsr #12
    mov r3, r9, lsr #12
    adc r5, r5, #0
    mov r6, r6, lsr #12
    ldr r7, [r4, #552]
    orr r6, r6, r5, lsl #20
    add r5, r7, r6
    str r5, [r4, #552]
    ldr r5, [r4, #556]
    orr r1, r1, r0, lsl #20
    add r0, r5, r1
    str r0, [r4, #556]
    ldr r0, [r4, #560]
    orr r3, r3, r2, lsl #20
    add r0, r0, r3
    str r0, [r4, #560]
@L4f4:
    mov r0, #0
    strb r0, [r4, #1016]
    ldr r1, [r4, #500]
    add r2, r11, #5
    strb r0, [r2]
    sub r3, sp, #4
    add r0, r4, #496
    mov sp, r3
    ldrb r2, [r2]
    strb r2, [r3]
    ldmia r3, {r2}
    add sp, r3, #4
    bl _ZNSt13__vec_deleterI16Unk_0205d438_HitSaIS0_EE12erase_at_endEmN10Metrowerks8int2typeILi0EEE
@L528:
    ldr r1, [r4, #312]
    cmp r1, #0
    addle sp, r11, #188
    ldmlefd sp!, {r4, r5, r6, r7, r8, r9, r10, r11, pc}
    ldr r0, [r4, #316]
    bl _s32_div_f
    str r0, [r4, #316]
    ldr r0, [r4, #320]
    ldr r1, [r4, #312]
    bl _s32_div_f
    str r0, [r4, #320]
    ldr r0, [r4, #324]
    ldr r1, [r4, #312]
    bl _s32_div_f
    str r0, [r4, #324]
    ldr r0, [r4, #316]
    cmp r0, #0
    bne @L598
    ldr r0, [r4, #320]
    cmp r0, #0
    bne @L598
    ldr r0, [r4, #324]
    cmp r0, #0
    bne @L598
    add r0, r11, #160
    add r1, r4, #552
    blx _ZN16Unk_020738a0_VecC1ERKS_
    b @L5c4
@L598:
    add r0, r4, #316
    add r1, r4, #552
    blx _ZNK16Unk_020738a0_Vec3dotERKS_
    mov r2, r0
    add r0, r11, #172
    add r1, r4, #316
    bl func_020a21d0
    add r0, r11, #160
    add r2, r11, #172
    add r1, r4, #552
    bl func_020a2190
@L5c4:
    ldr r0, [r11, #160]
    str r0, [r4, #552]
    ldr r0, [r11, #164]
    str r0, [r4, #556]
    ldr r0, [r11, #168]
    str r0, [r4, #560]
    ldrb r0, [r4, #1017]
    cmp r0, #0
    addne sp, r11, #188
    ldmnefd sp!, {r4, r5, r6, r7, r8, r9, r10, r11, pc}
    ldr r0, [r4, #312]
    mov r0, r0, lsl #12
    bl _dflt
    mov r3, r1
    mov r2, r0
    ldr r1, =0x3fe00000
    mov r0, #0
    bl _dadd
    bl _dfix
    bl FX_Inv
    ldr r1, [r4, #296]
    mov r5, #2048
    smull r3, r2, r1, r0
    adds r3, r3, r5
    adc r1, r2, #0
    mov r3, r3, lsr #12
    orr r3, r3, r1, lsl #20
    ldr r2, [r4, #292]
    ldr r1, [r4, #552]
    smull r7, r6, r2, r0
    adds r2, r7, r5
    adc r6, r6, #0
    mov r2, r2, lsr #12
    orr r2, r2, r6, lsl #20
    ldr r6, [r4, #288]
    smull r7, r0, r6, r0
    adds r5, r7, r5
    adc r0, r0, #0
    mov r5, r5, lsr #12
    orr r5, r5, r0, lsl #20
    add r0, r1, r5
    str r0, [r4, #552]
    ldr r0, [r4, #556]
    add r0, r0, r2
    str r0, [r4, #556]
    ldr r0, [r4, #560]
    add r0, r0, r3
    str r0, [r4, #560]
    ldr r0, [r4, #312]
    mov r0, r0, lsl #12
    bl _dflt
    mov r2, r0
    mov r3, r1
    mov r0, #0
    ldr r1, =0x3fe00000
    bl _dadd
    bl _dfix
    bl FX_Inv
    ldr r1, [r4, #308]
    mov r6, #0
    smull r3, r2, r1, r0
    mov r5, #2048
    adds r3, r3, r5
    adc r1, r2, #0
    mov r3, r3, lsr #12
    orr r3, r3, r1, lsl #20
    ldr r2, [r4, #304]
    ldr r1, [r4, #612]
    smull r8, r7, r2, r0
    adds r2, r8, r5
    adc r7, r7, #0
    mov r2, r2, lsr #12
    orr r2, r2, r7, lsl #20
    ldr r7, [r4, #300]
    smull r8, r0, r7, r0
    adds r5, r8, r5
    adc r0, r0, #0
    mov r5, r5, lsr #12
    orr r5, r5, r0, lsl #20
    add r0, r1, r5
    str r0, [r4, #612]
    ldr r0, [r4, #616]
    add r0, r0, r2
    str r0, [r4, #616]
    ldr r0, [r4, #620]
    add r0, r0, r3
    str r0, [r4, #620]
    ldr r0, [r4, #288]
    str r0, [r11, #136]
    cmp r0, #0
    ldr r1, [r4, #292]
    str r1, [r11, #140]
    ldr r0, [r4, #296]
    str r0, [r11, #144]
    bne @L760
    cmp r1, #0
    bne @L760
    cmp r0, #0
    moveq r0, #4096
    streq r6, [r11, #136]
    streq r6, [r11, #140]
    streq r0, [r11, #144]
    beq @L76c
@L760:
    add r0, r11, #136
    mov r1, r0
    bl VEC_Normalize
@L76c:
    ldrb r0, [r4, #1018]
    cmp r0, #0
    beq @L844
    ldr r0, [r4, #816]
    cmp r0, #16
    bge @L844
    ldr r1, [r11, #140]
    ldr r0, =0xe3d
    cmp r1, r0
    ble @L844
    ldr r0, =0xfae
    cmp r1, r0
    bge @L844
    ldr r3, [r11, #136]
    mov r0, #61440
    ldr r7, [r11, #144]
    umull r1, ip, r3, r0
    mov r2, #0
    umull r6, r8, r7, r0
    str r1, [r11]
    mov r1, #2048
    adds r6, r6, r1
    mov r9, r6, lsr #12
    ldr r10, [r11, #140]
    mla r8, r7, r2, r8
    mov r6, r7, asr #31
    mla r8, r6, r0, r8
    umull r5, lr, r10, r0
    adc r6, r8, #0
    orr r9, r9, r6, lsl #20
    adds r5, r5, r1
    mla lr, r10, r2, lr
    mov r6, r10, asr #31
    mla lr, r6, r0, lr
    mla ip, r3, r2, ip
    ldr r6, [r11]
    adc r7, lr, #0
    adds r6, r6, r1
    mov r1, r3, asr #31
    mla ip, r1, r0, ip
    mov r5, r5, lsr #12
    adc r0, ip, #0
    mov r1, r6, lsr #12
    orr r1, r1, r0, lsl #20
    ldr r0, [r4, #552]
    orr r5, r5, r7, lsl #20
    add r0, r0, r1
    str r0, [r4, #552]
    ldr r0, [r4, #556]
    add r0, r0, r5
    str r0, [r4, #556]
    ldr r0, [r4, #560]
    add r0, r0, r9
    str r0, [r4, #560]
@L844:
    ldrb r1, [r4, #1018]
    ldr r0, [r11, #140]
    cmp r0, r1
    ldrlt r0, =0xe66
    ldrge r0, =0xf33
    cmp r0, #0
    beq @L970
    cmp r1, #0
    beq @L8c8
    ldr r1, [r4, #552]
    ldr r0, =0xef6
    mov r2, #0
    umull r6, r5, r1, r0
    mla r5, r1, r2, r5
    mov r3, r1, asr #31
    mov r1, #2048
    adds r6, r6, r1
    mla r5, r3, r0, r5
    adc r3, r5, #0
    mov r5, r6, lsr #12
    orr r5, r5, r3, lsl #20
    str r5, [r4, #552]
    ldr r3, [r4, #560]
    umull r6, r5, r3, r0
    adds r6, r6, r1
    mla r5, r3, r2, r5
    mov r1, r3, asr #31
    mla r5, r1, r0, r5
    adc r0, r5, #0
    mov r1, r6, lsr #12
    orr r1, r1, r0, lsl #20
    str r1, [r4, #560]
    b @L94c
@L8c8:
    ldr r1, [r4, #552]
    ldr r0, =0xef6
    mov r2, #0
    umull r6, r5, r1, r0
    mla r5, r1, r2, r5
    mov r3, r1, asr #31
    mov r1, #2048
    adds r6, r6, r1
    mla r5, r3, r0, r5
    adc r3, r5, #0
    mov r5, r6, lsr #12
    orr r5, r5, r3, lsl #20
    str r5, [r4, #552]
    ldr r3, [r4, #556]
    umull r6, r5, r3, r0
    adds r6, r6, r1
    mla r5, r3, r2, r5
    mov r3, r3, asr #31
    mla r5, r3, r0, r5
    adc r3, r5, #0
    mov r5, r6, lsr #12
    orr r5, r5, r3, lsl #20
    str r5, [r4, #556]
    ldr r3, [r4, #560]
    umull r6, r5, r3, r0
    adds r6, r6, r1
    mla r5, r3, r2, r5
    mov r1, r3, asr #31
    mla r5, r1, r0, r5
    adc r0, r5, #0
    mov r1, r6, lsr #12
    orr r1, r1, r0, lsl #20
    str r1, [r4, #560]
@L94c:
    ldr r0, [r4, #800]
    add sp, r11, #188
    sub r0, r0, #1024
    str r0, [r4, #800]
    ldr r0, [r4, #800]
    cmp r0, #0
    movlt r0, #0
    strlt r0, [r4, #800]
    ldmfd sp!, {r4, r5, r6, r7, r8, r9, r10, r11, pc}
@L970:
    ldr r2, [r4, #556]
    ldr r0, =0xacd
    mov r1, #0
    umull r5, r3, r2, r0
    mla r3, r2, r1, r3
    mov r2, r2, asr #31
    mov r1, #2048
    adds r1, r5, r1
    mla r3, r2, r0, r3
    adc r0, r3, #0
    mov r1, r1, lsr #12
    orr r1, r1, r0, lsl #20
    str r1, [r4, #556]
    add sp, r11, #188
    ldmfd sp!, {r4, r5, r6, r7, r8, r9, r10, r11, pc}
