; mpg123 project, LGPL 2.1; see COPYING and AUTHORS.
; Native MASM translation of src/libmpg123/dct36_x86_64.S
OPTION CASEMAP:NONE

MPGCONST SEGMENT READONLY ALIGN(32) ALIAS(".rdata") 'CONST'
ALIGN 16
dct36_x86_64_COS9 LABEL DWORD
    DD 03F5DB3D7h
    DD 03F5DB3D7h
    DD 03F000000h
    DD 03F000000h
    DD 03F7C1C5Ch
    DD 03F7C1C5Ch
    DD 03F708FB2h
    DD 03F708FB2h
    DD 03F248DBBh
    DD 03F248DBBh
    DD 03E31D0D4h
    DD 03E31D0D4h
    DD 03EAF1D44h
    DD 03EAF1D44h
    DD 03F441B7Dh
    DD 03F441B7Dh
ALIGN 16
dct36_x86_64_tfcos36 LABEL DWORD
    DD 03F007D2Bh
    DD 03F0483EEh
    DD 03F0D3B7Dh
    DD 03F1C4257h
    DD 040B79454h
    DD 03FF746EAh
    DD 03F976FD9h
    DD 03F5F2944h
    DD 03F3504F3h
ALIGN 16
dct36_x86_64_mask LABEL DWORD
    DD 0,0FFFFFFFFh,0,0FFFFFFFFh
ALIGN 16
dct36_x86_64_sign LABEL DWORD
    DD 080000000h,080000000h,080000000h,080000000h
MPGCONST ENDS
.code
ALIGN 16
PUBLIC INT123_dct36_x86_64
INT123_dct36_x86_64 PROC FRAME
    push         rbp
    .pushreg rbp
    mov          rbp, rsp
    sub          rsp, 160
    .allocstack 160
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
    movaps       XMMWORD PTR [rsp + 96], xmm12
    .savexmm128 xmm12, 96
    movaps       XMMWORD PTR [rsp + 112], xmm13
    .savexmm128 xmm13, 112
    movaps       XMMWORD PTR [rsp + 128], xmm14
    .savexmm128 xmm14, 128
    movaps       XMMWORD PTR [rsp + 144], xmm15
    .savexmm128 xmm15, 144
    .endprolog
    mov          r10, QWORD PTR [rbp + 48]
    lea          rax, [dct36_x86_64_COS9]
    lea          r11, [dct36_x86_64_tfcos36]
    xorps        xmm5, xmm5
    movups       xmm1, XMMWORD PTR [rcx]
    movups       xmm2, XMMWORD PTR [rcx + 16]
    movups       xmm3, XMMWORD PTR [rcx + 32]
    movups       xmm4, XMMWORD PTR [rcx + 48]
    movlps       xmm5, QWORD PTR [rcx + 64]
    xorps        xmm6, xmm6
    movaps       xmm7, xmm1
    shufps       xmm7, xmm7, 093h
    movaps       xmm8, xmm2
    shufps       xmm8, xmm8, 093h
    movaps       xmm9, xmm3
    shufps       xmm9, xmm9, 093h
    movaps       xmm10, xmm4
    shufps       xmm10, xmm10, 093h
    movaps       xmm11, xmm5
    shufps       xmm11, xmm11, 0E1h
    movss        xmm11, xmm10
    addps        xmm5, xmm11
    movss        xmm10, xmm9
    addps        xmm4, xmm10
    movss        xmm9, xmm8
    addps        xmm3, xmm9
    movss        xmm8, xmm7
    addps        xmm2, xmm8
    movss        xmm7, xmm6
    addps        xmm1, xmm7
    movaps       xmm0, XMMWORD PTR [dct36_x86_64_mask]
    movaps       xmm6, xmm4
    shufps       xmm4, xmm5, 04Eh
    movaps       xmm7, xmm3
    shufps       xmm3, xmm6, 04Eh
    andps        xmm6, xmm0
    addps        xmm4, xmm6
    movaps       xmm6, xmm2
    shufps       xmm2, xmm7, 04Eh
    andps        xmm7, xmm0
    addps        xmm3, xmm7
    movaps       xmm7, xmm1
    shufps       xmm1, xmm6, 04Eh
    andps        xmm6, xmm0
    addps        xmm2, xmm6
    movaps       xmm6, xmm7
    andps        xmm7, xmm0
    xorps        xmm0, xmm0
    addps        xmm1, xmm7
    movlhps      xmm0, xmm6
    movaps       xmm5, xmm2
    shufps       xmm5, xmm3, 0E4h
    shufps       xmm3, xmm4, 0E4h
    shufps       xmm4, xmm2, 0E4h
    movaps       xmm2, xmm5
    movaps       xmm15, XMMWORD PTR [rax]
    movaps       xmm6, XMMWORD PTR [rax + 16]
    movaps       xmm7, XMMWORD PTR [rax + 32]
    movaps       xmm8, XMMWORD PTR [rax + 48]
    mulps        xmm5, xmm15
    addps        xmm5, xmm0
    movaps       xmm9, xmm6
    movaps       xmm12, xmm7
    movaps       xmm13, xmm8
    mulps        xmm9, xmm1
    mulps        xmm12, xmm3
    mulps        xmm13, xmm4
    addps        xmm9, xmm5
    addps        xmm12, xmm13
    addps        xmm12, xmm9
    movaps       xmm13, xmm1
    subps        xmm13, xmm3
    movaps       xmm10, xmm0
    shufps       xmm10, xmm2, 0E0h
    movaps       xmm14, xmm0
    subps        xmm14, xmm10
    subps        xmm13, xmm4
    mulps        xmm13, xmm15
    addps        xmm13, xmm14
    movaps       xmm9, xmm7
    movaps       xmm15, xmm8
    movaps       xmm14, xmm6
    mulps        xmm9, xmm1
    mulps        xmm15, xmm3
    mulps        xmm14, xmm4
    subps        xmm9, xmm5
    subps        xmm14, xmm15
    addps        xmm14, xmm9
    mulps        xmm8, xmm1
    mulps        xmm6, xmm3
    mulps        xmm7, xmm4
    subps        xmm8, xmm5
    subps        xmm6, xmm7
    addps        xmm8, xmm6
    movaps       xmm15, xmm8
    movss        xmm5, DWORD PTR [r11 + 32]
    subps        xmm0, xmm1
    subps        xmm4, xmm2
    addps        xmm0, xmm3
    addps        xmm0, xmm4
    shufps       xmm0, xmm0, 0AFh
    mulss        xmm0, xmm5
    movaps       xmm11, xmm0
    movaps       xmm5, xmm12
    unpckhps     xmm5, xmm13
    unpcklps     xmm12, xmm13
    movaps       xmm6, xmm14
    unpckhps     xmm6, xmm15
    unpcklps     xmm14, xmm15
    xorps        xmm6, XMMWORD PTR [dct36_x86_64_sign]
    movaps       xmm0, xmm12
    movlhps      xmm12, xmm14
    movhlps      xmm14, xmm0
    movaps       xmm0, xmm5
    movlhps      xmm0, xmm6
    movhlps      xmm6, xmm5
    movaps       xmm15, xmm6
    movaps       xmm6, XMMWORD PTR [r11]
    movaps       xmm7, XMMWORD PTR [r11 + 16]
    movaps       xmm10, xmm15
    addps        xmm15, xmm14
    subps        xmm10, xmm14
    movaps       xmm14, xmm0
    addps        xmm0, xmm12
    subps        xmm14, xmm12
    mulps        xmm15, xmm6
    mulps        xmm7, xmm10
    movaps       xmm1, xmm15
    movups       xmm2, XMMWORD PTR [r9 + 108]
    movups       xmm3, XMMWORD PTR [r9 + 92]
    shufps       xmm3, xmm3, 01Bh
    movups       xmm4, XMMWORD PTR [r9 + 36]
    movups       xmm5, XMMWORD PTR [r9 + 20]
    shufps       xmm5, xmm5, 01Bh
    movaps       xmm6, xmm0
    addps        xmm0, xmm1
    subps        xmm6, xmm1
    mulps        xmm2, xmm0
    mulps        xmm0, xmm3
    mulps        xmm4, xmm6
    mulps        xmm6, xmm5
    movups       xmm1, XMMWORD PTR [rdx + 36]
    movups       xmm3, XMMWORD PTR [rdx + 20]
    shufps       xmm6, xmm6, 01Bh
    addps        xmm1, xmm4
    addps        xmm3, xmm6
    shufps       xmm0, xmm0, 01Bh
    movups       XMMWORD PTR [r8 + 36], xmm2
    movups       XMMWORD PTR [r8 + 20], xmm0
    movss        DWORD PTR [r10 + 32*36], xmm1
    movss        DWORD PTR [r10 + 32*20], xmm3
    movhlps      xmm2, xmm1
    movhlps      xmm4, xmm3
    movss        DWORD PTR [r10 + 32*44], xmm2
    movss        DWORD PTR [r10 + 32*28], xmm4
    shufps       xmm1, xmm1, 0B1h
    shufps       xmm3, xmm3, 0B1h
    movss        DWORD PTR [r10 + 32*40], xmm1
    movss        DWORD PTR [r10 + 32*24], xmm3
    movhlps      xmm2, xmm1
    movhlps      xmm4, xmm3
    movss        DWORD PTR [r10 + 32*48], xmm2
    movss        DWORD PTR [r10 + 32*32], xmm4
    movhlps      xmm0, xmm11
    movaps       xmm1, xmm11
    movss        xmm2, DWORD PTR [r9 + 124]
    movss        xmm3, DWORD PTR [r9 + 88]
    movss        xmm4, DWORD PTR [r9 + 52]
    movss        xmm5, DWORD PTR [r9 + 16]
    movss        xmm6, xmm0
    addss        xmm0, xmm1
    subss        xmm6, xmm1
    mulss        xmm2, xmm0
    mulss        xmm0, xmm3
    mulss        xmm4, xmm6
    mulss        xmm6, xmm5
    addss        xmm4, DWORD PTR [rdx + 52]
    addss        xmm6, DWORD PTR [rdx + 16]
    movss        DWORD PTR [r8 + 52], xmm2
    movss        DWORD PTR [r8 + 16], xmm0
    movss        DWORD PTR [r10 + 32*52], xmm4
    movss        DWORD PTR [r10 + 32*16], xmm6
    movaps       xmm0, xmm14
    movaps       xmm1, xmm7
    movups       xmm2, XMMWORD PTR [r9 + 128]
    movups       xmm3, XMMWORD PTR [r9 + 72]
    shufps       xmm2, xmm2, 01Bh
    movlps       xmm4, QWORD PTR [r9 + 56]
    movhps       xmm4, QWORD PTR [r9 + 64]
    movups       xmm5, XMMWORD PTR [r9]
    shufps       xmm4, xmm4, 01Bh
    movaps       xmm6, xmm0
    addps        xmm0, xmm1
    subps        xmm6, xmm1
    mulps        xmm2, xmm0
    mulps        xmm0, xmm3
    mulps        xmm4, xmm6
    mulps        xmm6, xmm5
    movlps       xmm1, QWORD PTR [rdx + 56]
    movhps       xmm1, QWORD PTR [rdx + 64]
    movups       xmm3, XMMWORD PTR [rdx]
    shufps       xmm4, xmm4, 01Bh
    addps        xmm3, xmm6
    addps        xmm1, xmm4
    shufps       xmm2, xmm2, 01Bh
    movups       XMMWORD PTR [r8], xmm0
    movlps       QWORD PTR [r8 + 56], xmm2
    movhps       QWORD PTR [r8 + 64], xmm2
    movss        DWORD PTR [r10 + 32*56], xmm1
    movss        DWORD PTR [r10], xmm3
    movhlps      xmm2, xmm1
    movhlps      xmm4, xmm3
    movss        DWORD PTR [r10 + 32*64], xmm2
    movss        DWORD PTR [r10 + 32*8], xmm4
    shufps       xmm1, xmm1, 0B1h
    shufps       xmm3, xmm3, 0B1h
    movss        DWORD PTR [r10 + 32*60], xmm1
    movss        DWORD PTR [r10 + 32*4], xmm3
    movhlps      xmm2, xmm1
    movhlps      xmm4, xmm3
    movss        DWORD PTR [r10 + 32*68], xmm2
    movss        DWORD PTR [r10 + 32*12], xmm4
    movaps       xmm6, XMMWORD PTR [rsp]
    movaps       xmm7, XMMWORD PTR [rsp + 16]
    movaps       xmm8, XMMWORD PTR [rsp + 32]
    movaps       xmm9, XMMWORD PTR [rsp + 48]
    movaps       xmm10, XMMWORD PTR [rsp + 64]
    movaps       xmm11, XMMWORD PTR [rsp + 80]
    movaps       xmm12, XMMWORD PTR [rsp + 96]
    movaps       xmm13, XMMWORD PTR [rsp + 112]
    movaps       xmm14, XMMWORD PTR [rsp + 128]
    movaps       xmm15, XMMWORD PTR [rsp + 144]
    add          rsp, 160
    pop          rbp
    ret
INT123_dct36_x86_64 ENDP
END
