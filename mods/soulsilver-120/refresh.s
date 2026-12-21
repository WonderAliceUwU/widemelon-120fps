@ Pokemon SoulSilver (US), 120 fps: the end of load.s. r0 = 1 if the step may run without the extra VBlank
@ wait, r1 = gSystem.frameCounter, r12 = FLAG's address. Assembled at 0x023DFD40.
@ FLAG = how often the per-step values are halved: 2 when the emulator can refresh at 120 Hz (its
@ register 0x04FFFA80 reads 2, elsewhere the game stays at its own 30), and ask it for that rate.
refresh:
    ldr   r2, litReg
    cmp   r0, #0
    ldrne r3, [r2]
    cmpne r3, #2
    movne r0, #0
    cmp   r0, #0
    movne r0, #2
    moveq r3, #1
    movne r3, #2
    str   r3, [r2]
    strb  r0, [r12]
    orr   r0, r0, r1
    b     0x023DF1A8            @ ovpatch (overlay.s)
litReg: .word 0x04FFFA80
