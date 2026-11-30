section .text
bits 64
default rel
global asmvecdist

asmvecdist:
    mov r10, [rsp+40]
    mov r11, [rsp+48]

    L1:
        movsd xmm1, [rdx]
        movsd xmm2, [r8]
        movsd xmm3, [r9]
        movsd xmm4, [r10]
        
        vsubsd xmm2, xmm2, xmm1
        vsubsd xmm4, xmm4, xmm3
        
        vmulsd xmm2, xmm2, xmm2 
        vmulsd xmm4, xmm4, xmm4
        
        vaddsd xmm5, xmm2, xmm4
        
        sqrtsd xmm5, xmm5
        
        movsd [r11], xmm5
        
        add rdx, 8
        add r8, 8
        add r9, 8
        add r10, 8
        add r11, 8
        loop L1
    ret