; mpg123 project, LGPL 2.1; see COPYING and AUTHORS.
; Native MASM translation of src/libmpg123/synth_x86_64_accurate.S
OPTION CASEMAP:NONE

MPGCONST SEGMENT READONLY ALIGN(32) ALIAS(".rdata") 'CONST'
ALIGN 32
INT123_maxmin_s16 LABEL DWORD
    DD 1191181824
    DD 1191181824
    DD 1191181824
    DD 1191181824
    DD -956301312
    DD -956301312
    DD -956301312
    DD -956301312
MPGCONST ENDS
.code
ALIGN 16
PUBLIC INT123_synth_1to1_x86_64_accurate_asm
INT123_synth_1to1_x86_64_accurate_asm PROC FRAME
    mov          r10, rcx
    sub          rsp, 152
    .allocstack 152
    movaps       XMMWORD PTR [rsp], xmm6
    .savexmm128 xmm6, 0
    movaps       XMMWORD PTR [rsp + 16], xmm7
    .savexmm128 xmm7, 16
    movaps       XMMWORD PTR [rsp + 32], xmm8
    .savexmm128 xmm8, 32
    movaps       XMMWORD PTR [rsp + 48], xmm9
    .savexmm128 xmm9, 48
    movaps       XMMWORD PTR [rsp + 64], xmm10
    .savexmm128 xmm10, 64
    movaps       XMMWORD PTR [rsp + 80], xmm11
    .savexmm128 xmm11, 80
    movaps       XMMWORD PTR [rsp + 96], xmm13
    .savexmm128 xmm13, 96
    movaps       XMMWORD PTR [rsp + 112], xmm14
    .savexmm128 xmm14, 112
    movaps       XMMWORD PTR [rsp + 128], xmm15
    .savexmm128 xmm15, 128
    .endprolog
    lea          rax, [INT123_maxmin_s16]
    movaps       xmm15, XMMWORD PTR [rax]
    movaps       xmm14, XMMWORD PTR [rax + 16]
    xorps        xmm13, xmm13
    and          r9, 0Fh
    shl          r9, 2
    lea          r10, [r10 + 64]
    sub          r10, r9
    mov          ecx, 4
ALIGN 16
L_1_36:
    movups       xmm8, XMMWORD PTR [r10]
    movups       xmm1, XMMWORD PTR [r10 + 16]
    movups       xmm2, XMMWORD PTR [r10 + 32]
    movups       xmm3, XMMWORD PTR [r10 + 48]
    movups       xmm9, XMMWORD PTR [r10 + 128]
    movups       xmm5, XMMWORD PTR [r10 + 144]
    movups       xmm6, XMMWORD PTR [r10 + 160]
    movups       xmm7, XMMWORD PTR [r10 + 176]
    mulps        xmm8, XMMWORD PTR [rdx]
    mulps        xmm1, XMMWORD PTR [rdx + 16]
    mulps        xmm2, XMMWORD PTR [rdx + 32]
    mulps        xmm3, XMMWORD PTR [rdx + 48]
    mulps        xmm9, XMMWORD PTR [rdx + 64]
    mulps        xmm5, XMMWORD PTR [rdx + 80]
    mulps        xmm6, XMMWORD PTR [rdx + 96]
    mulps        xmm7, XMMWORD PTR [rdx + 112]
    addps        xmm8, xmm1
    addps        xmm3, xmm2
    addps        xmm9, xmm5
    addps        xmm6, xmm7
    addps        xmm8, xmm3
    addps        xmm9, xmm6
    lea          r10, [r10 + 256]
    lea          rdx, [rdx + 128]
    movups       xmm10, XMMWORD PTR [r10]
    movups       xmm1, XMMWORD PTR [r10 + 16]
    movups       xmm2, XMMWORD PTR [r10 + 32]
    movups       xmm3, XMMWORD PTR [r10 + 48]
    movups       xmm11, XMMWORD PTR [r10 + 128]
    movups       xmm5, XMMWORD PTR [r10 + 144]
    movups       xmm6, XMMWORD PTR [r10 + 160]
    movups       xmm7, XMMWORD PTR [r10 + 176]
    mulps        xmm10, XMMWORD PTR [rdx]
    mulps        xmm1, XMMWORD PTR [rdx + 16]
    mulps        xmm2, XMMWORD PTR [rdx + 32]
    mulps        xmm3, XMMWORD PTR [rdx + 48]
    mulps        xmm11, XMMWORD PTR [rdx + 64]
    mulps        xmm5, XMMWORD PTR [rdx + 80]
    mulps        xmm6, XMMWORD PTR [rdx + 96]
    mulps        xmm7, XMMWORD PTR [rdx + 112]
    addps        xmm10, xmm1
    addps        xmm3, xmm2
    addps        xmm11, xmm5
    addps        xmm6, xmm7
    addps        xmm10, xmm3
    addps        xmm11, xmm6
    lea          r10, [r10 + 256]
    lea          rdx, [rdx + 128]
    movaps       xmm0, xmm8
    movaps       xmm1, xmm10
    unpcklps     xmm8, xmm9
    unpcklps     xmm10, xmm11
    unpckhps     xmm0, xmm9
    unpckhps     xmm1, xmm11
    movaps       xmm2, xmm8
    movaps       xmm3, xmm0
    movlhps      xmm8, xmm10
    movhlps      xmm10, xmm2
    movlhps      xmm0, xmm1
    movhlps      xmm1, xmm3
    subps        xmm8, xmm10
    subps        xmm0, xmm1
    addps        xmm0, xmm8
    movups       xmm3, XMMWORD PTR [r8]
    movaps       xmm1, xmm0
    movaps       xmm2, xmm0
    cmpps        xmm1, xmm15, 6
    cmpps        xmm2, xmm14, 1
    cvtps2dq     xmm0, xmm0
    packssdw     xmm0, xmm0
    movhlps      xmm4, xmm3
    pshuflw      xmm3, xmm3, 0DDh
    pshuflw      xmm4, xmm4, 0DDh
    psrlq        xmm3, 32
    psllq        xmm4, 32
    por          xmm3, xmm4
    punpcklwd    xmm0, xmm3
    movups       XMMWORD PTR [r8], xmm0
    psrld        xmm1, 31
    psrld        xmm2, 31
    paddd        xmm1, xmm2
    paddd        xmm13, xmm1
    lea          r8, [r8 + 16]
    dec          ecx
    jnz          L_1_36
    mov          ecx, 4
ALIGN 16
L_1_124:
    movups       xmm8, XMMWORD PTR [r10]
    movups       xmm1, XMMWORD PTR [r10 + 16]
    movups       xmm2, XMMWORD PTR [r10 + 32]
    movups       xmm3, XMMWORD PTR [r10 + 48]
    movups       xmm9, XMMWORD PTR [r10 + 128]
    movups       xmm5, XMMWORD PTR [r10 + 144]
    movups       xmm6, XMMWORD PTR [r10 + 160]
    movups       xmm7, XMMWORD PTR [r10 + 176]
    mulps        xmm8, XMMWORD PTR [rdx]
    mulps        xmm1, XMMWORD PTR [rdx + 16]
    mulps        xmm2, XMMWORD PTR [rdx + 32]
    mulps        xmm3, XMMWORD PTR [rdx + 48]
    mulps        xmm9, XMMWORD PTR [rdx - 64]
    mulps        xmm5, XMMWORD PTR [rdx - 48]
    mulps        xmm6, XMMWORD PTR [rdx - 32]
    mulps        xmm7, XMMWORD PTR [rdx - 16]
    addps        xmm8, xmm1
    addps        xmm3, xmm2
    addps        xmm9, xmm5
    addps        xmm6, xmm7
    addps        xmm8, xmm3
    addps        xmm9, xmm6
    lea          r10, [r10 + 256]
    lea          rdx, [rdx - 128]
    movups       xmm10, XMMWORD PTR [r10]
    movups       xmm1, XMMWORD PTR [r10 + 16]
    movups       xmm2, XMMWORD PTR [r10 + 32]
    movups       xmm3, XMMWORD PTR [r10 + 48]
    movups       xmm11, XMMWORD PTR [r10 + 128]
    movups       xmm5, XMMWORD PTR [r10 + 144]
    movups       xmm6, XMMWORD PTR [r10 + 160]
    movups       xmm7, XMMWORD PTR [r10 + 176]
    mulps        xmm10, XMMWORD PTR [rdx]
    mulps        xmm1, XMMWORD PTR [rdx + 16]
    mulps        xmm2, XMMWORD PTR [rdx + 32]
    mulps        xmm3, XMMWORD PTR [rdx + 48]
    mulps        xmm11, XMMWORD PTR [rdx - 64]
    mulps        xmm5, XMMWORD PTR [rdx - 48]
    mulps        xmm6, XMMWORD PTR [rdx - 32]
    mulps        xmm7, XMMWORD PTR [rdx - 16]
    addps        xmm10, xmm1
    addps        xmm3, xmm2
    addps        xmm11, xmm5
    addps        xmm6, xmm7
    addps        xmm10, xmm3
    addps        xmm11, xmm6
    lea          r10, [r10 + 256]
    lea          rdx, [rdx - 128]
    movaps       xmm0, xmm8
    movaps       xmm1, xmm10
    unpcklps     xmm8, xmm9
    unpcklps     xmm10, xmm11
    unpckhps     xmm0, xmm9
    unpckhps     xmm1, xmm11
    movaps       xmm2, xmm8
    movaps       xmm3, xmm0
    movlhps      xmm8, xmm10
    movhlps      xmm10, xmm2
    movlhps      xmm0, xmm1
    movhlps      xmm1, xmm3
    addps        xmm8, xmm10
    addps        xmm0, xmm1
    addps        xmm0, xmm8
    movups       xmm3, XMMWORD PTR [r8]
    movaps       xmm1, xmm0
    movaps       xmm2, xmm0
    cmpps        xmm1, xmm15, 6
    cmpps        xmm2, xmm14, 1
    cvtps2dq     xmm0, xmm0
    packssdw     xmm0, xmm0
    movhlps      xmm4, xmm3
    pshuflw      xmm3, xmm3, 0DDh
    pshuflw      xmm4, xmm4, 0DDh
    psrlq        xmm3, 32
    psllq        xmm4, 32
    por          xmm3, xmm4
    punpcklwd    xmm0, xmm3
    movups       XMMWORD PTR [r8], xmm0
    psrld        xmm1, 31
    psrld        xmm2, 31
    paddd        xmm1, xmm2
    paddd        xmm13, xmm1
    lea          r8, [r8 + 16]
    dec          ecx
    jnz          L_1_124
    pshuflw      xmm0, xmm13, 0EEh
    movhlps      xmm1, xmm13
    pshuflw      xmm2, xmm1, 0EEh
    paddd        xmm13, xmm0
    paddd        xmm13, xmm1
    paddd        xmm13, xmm2
    movd         eax, xmm13
    movaps       xmm6, XMMWORD PTR [rsp]
    movaps       xmm7, XMMWORD PTR [rsp + 16]
    movaps       xmm8, XMMWORD PTR [rsp + 32]
    movaps       xmm9, XMMWORD PTR [rsp + 48]
    movaps       xmm10, XMMWORD PTR [rsp + 64]
    movaps       xmm11, XMMWORD PTR [rsp + 80]
    movaps       xmm13, XMMWORD PTR [rsp + 96]
    movaps       xmm14, XMMWORD PTR [rsp + 112]
    movaps       xmm15, XMMWORD PTR [rsp + 128]
    add          rsp, 152
    ret
INT123_synth_1to1_x86_64_accurate_asm ENDP
END
