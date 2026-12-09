// 0x02081ff4 (func_02081ff4) from the ROM by windows/asm_func.py.
// Needs: NNS_G2dGetCellDataByIdx
    stmfd sp!, {r4, r5, r6, r7, r8, lr}
    mov r7, r0
    ldr r3, [r7, #76]
    mvn r0, #0
    ldrh r4, [r3, #70]
    mov r6, r1
    mov r5, r2
    cmp r4, r0
    ldmeqfd sp!, {r4, r5, r6, r7, r8, pc}
    ldr r0, [r7, #24]
    cmp r0, #0
    ldmeqfd sp!, {r4, r5, r6, r7, r8, pc}
    ldr r8, [r0, #24]
    mov r1, r4, lsl #16
    mov r0, r8
    mov r1, r1, lsr #16
    bl NNS_G2dGetCellDataByIdx
    ldr r2, [r8, #12]
    ldr r1, [r7, #28]
    mov r0, r4, lsl #16
    ldr r1, [r1, #20]
    ldr r3, [r2, #4]
    mov r0, r0, lsr #16
    add r2, r3, r0, lsl #3
    ldr r3, [r3, r0, lsl #3]
    ldr r0, [r1, #20]
    ldr r1, [r2, #4]
    add r0, r3, r0
    str r0, [r6]
    str r1, [r5]
    ldmfd sp!, {r4, r5, r6, r7, r8, pc}
