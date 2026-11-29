; assembly part using x86-64
section .text
global asmfunc

asmfunc:
	MOV R10, [RSP+40]
    MOV R11, [RSP+48]
L1: 
    MOVSS XMM0, [RDX] ; x1
    MOVSS XMM1, [R8]; x2
    MOVSS XMM2, [R9]; y1
    MOVSS XMM3, [R10]; y2
    
    SUBSS XMM1, XMM0
    SUBSS XMM3, XMM2
    
    MULSS XMM1, XMM1
    MULSS XMM3, XMM3
    
    ADDSS XMM1, XMM3
    
    SQRTSS XMM4, XMM1
    
    MOVSS [R11], XMM4
    
    ADD RDX, 4
    ADD R8, 4
    ADD R9, 4
    ADD R10, 4
    ADD R11, 4
    LOOP L1

    ret