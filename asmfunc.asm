;assembly part using x86-64

section .text
bits 64
default rel    ;to handle address relocation

global asmain

asmain:
    xorps   xmm0, xmm0            ; sum = 0.0f
    xor     rax, rax              ; i = 0
    test    rcx, rcx
    jle     .done                 ; n <= 0 -> skip loop
.loop:
    movss   xmm1, [rdx + rax*4]   ; xmm1 = A[i]
    mulss   xmm1, [r8  + rax*4]   ; xmm1 = A[i] * B[i]
    addss   xmm0, xmm1            ; sum += xmm1
    inc     rax
    cmp     rax, rcx
    jl      .loop
.done:
    movss   [r9], xmm0            ; *sdot = sum
    ret