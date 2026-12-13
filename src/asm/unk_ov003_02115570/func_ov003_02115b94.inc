// 0x02115b94 (func_ov003_02115b94) from the ROM by windows/asm_func.py.
// Needs: data_020e54c4, data_020f35e0, _ZN12Unk_020f35e013func_0203dc64El, _ZN12Unk_02057d9013func_02057a10EP12Unk_020578d4, data_020fbf2c, func_0207a784, _ZN12Unk_02047bfcC1Ev, func_ov003_021159d8, func_ov003_021159b8, _Z13func_020baafcP12Unk_02047bfcRK14Unk_020069b8_TI12Unk_020f3600E, _ZN12Unk_02057d9013func_02057ba4EP12Unk_020578d4
    stmfd sp!, {r4, r5, r6, r7, lr}
    sub sp, sp, #4
    ldr r5, =data_020e54c4
    mov r4, r0
    ldr r0, [r5]
    mov r7, r1
    ldr r1, [r0]
    mov r6, r2
    ldr r1, [r1, #12]
    mov r5, r3
    blx r1
    ldr r3, [r7]
    cmp r3, #0
    beq @L6c
    ldr r2, [r3, #56]
    ldr r1, [r6]
    cmp r2, r1
    bne @L6c
    ldr r1, [r4, #52]
    cmp r1, r0
    bne @L6c
    mvn r1, #0
    cmp r5, r1
    moveq r0, #1
    streqb r0, [r3, #16]
    addeq sp, sp, #4
    ldmeqfd sp!, {r4, r5, r6, r7, pc}
@L6c:
    ldr r1, =data_020f35e0
    str r0, [r4, #52]
    ldr r1, [r1]
    add r0, sp, #0
    mov r2, #0
    bl _ZN12Unk_020f35e013func_0203dc64El
    ldr r1, [r7]
    cmp r1, #0
    beq @L98
    ldr r0, [sp]
    blx _ZN12Unk_02057d9013func_02057a10EP12Unk_020578d4
@L98:
    ldr r1, [r7, #4]
    cmp r1, #0
    beq @L130
    ldr r0, [sp]
    blx _ZN12Unk_02057d9013func_02057a10EP12Unk_020578d4
    ldr r1, [r7, #4]
    cmp r1, #0
    beq @L124
    cmp r1, #0
    beq @Lf8
    ldr r0, [r1]
    ldr r0, [r0, #-12]
    add r0, r1, r0
    ldr r1, [r0, #4]
    sub r1, r1, #1
    str r1, [r0, #4]
    ldr r1, [r0, #4]
    cmp r1, #0
    bne @Lf8
    cmp r0, #0
    beq @Lf8
    ldr r1, [r0]
    ldr r1, [r1, #4]
    blx r1
@Lf8:
    mov r0, #0
    str r0, [r7, #4]
    ldr r1, [r7, #4]
    cmp r1, #0
    beq @L124
    ldr r0, [r1]
    ldr r0, [r0, #-12]
    add r1, r1, r0
    ldr r0, [r1, #4]
    add r0, r0, #1
    str r0, [r1, #4]
@L124:
    mov r0, #0
    str r0, [r7, #8]
    str r0, [r7, #12]
@L130:
    ldr r0, [r7]
    ldr r4, [r7, #20]
    cmp r0, #0
    beq @L150
    ldr r0, [r0, #52]
    cmp r0, #4
    movlt r4, #3
    movge r4, #7
@L150:
    mvn r0, #0
    cmp r5, r0
    mov r1, #120
    ldr r0, =data_020fbf2c
    mov r2, r1
    movne r4, r5
    blx func_0207a784
    movs r5, r0
    beq @L17c
    blx _ZN12Unk_02047bfcC1Ev
    mov r5, r0
@L17c:
    ldr r1, [r7]
    cmp r1, r5
    beq @L1f0
    cmp r1, #0
    beq @L1c8
    ldr r0, [r1]
    ldr r0, [r0, #-12]
    add r0, r1, r0
    ldr r1, [r0, #4]
    sub r1, r1, #1
    str r1, [r0, #4]
    ldr r1, [r0, #4]
    cmp r1, #0
    bne @L1c8
    cmp r0, #0
    beq @L1c8
    ldr r1, [r0]
    ldr r1, [r1, #4]
    blx r1
@L1c8:
    str r5, [r7]
    ldr r1, [r7]
    cmp r1, #0
    beq @L1f0
    ldr r0, [r1]
    ldr r0, [r0, #-12]
    add r1, r1, r0
    ldr r0, [r1, #4]
    add r0, r0, #1
    str r0, [r1, #4]
@L1f0:
    ldr r0, [r7]
    mov r1, r6
    str r4, [r0, #52]
    ldr r0, [r7]
    bl func_ov003_021159d8
    ldr r0, [r7]
    mov r1, r6
    bl func_ov003_021159b8
    ldr r0, [r7]
    mov r1, r6
    bl _Z13func_020baafcP12Unk_02047bfcRK14Unk_020069b8_TI12Unk_020f3600E
    ldr r0, [sp]
    ldr r1, [r7]
    blx _ZN12Unk_02057d9013func_02057ba4EP12Unk_020578d4
    mov r0, #0
    str r0, [r7, #8]
    ldr r1, [sp]
    cmp r1, #0
    addeq sp, sp, #4
    ldmeqfd sp!, {r4, r5, r6, r7, pc}
    ldr r0, [r1]
    ldr r0, [r0, #-12]
    add r0, r1, r0
    ldr r1, [r0, #4]
    sub r1, r1, #1
    str r1, [r0, #4]
    ldr r1, [r0, #4]
    cmp r1, #0
    addne sp, sp, #4
    ldmnefd sp!, {r4, r5, r6, r7, pc}
    cmp r0, #0
    addeq sp, sp, #4
    ldmeqfd sp!, {r4, r5, r6, r7, pc}
    ldr r1, [r0]
    ldr r1, [r1, #4]
    blx r1
    add sp, sp, #4
    ldmfd sp!, {r4, r5, r6, r7, pc}
