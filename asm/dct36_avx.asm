; mpg123 project, LGPL 2.1; see COPYING and AUTHORS.
; Native MASM translation of src/libmpg123/dct36_avx.S
OPTION CASEMAP:NONE

MPGCONST SEGMENT READONLY ALIGN(32) ALIAS(".rdata") 'CONST'
ALIGN 16
dct36_avx_COS9 LABEL DWORD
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
dct36_avx_tfcos36 LABEL DWORD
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
dct36_avx_sign LABEL DWORD
    DD 080000000h,080000000h,080000000h,080000000h
MPGCONST ENDS
.code
ALIGN 16
PUBLIC INT123_dct36_avx
INT123_dct36_avx PROC FRAME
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
    lea          rax, [dct36_avx_COS9]
    lea          r11, [dct36_avx_tfcos36]
    xorps        xmm4, xmm4
    movups       xmm0, XMMWORD PTR [rcx]
    movups       xmm1, XMMWORD PTR [rcx + 16]
    movups       xmm2, XMMWORD PTR [rcx + 32]
    movups       xmm3, XMMWORD PTR [rcx + 48]
    movlps       xmm4, QWORD PTR [rcx + 64]
    vshufps      xmm5, xmm0, xmm0, 093h
    vshufps      xmm6, xmm1, xmm1, 093h
    vshufps      xmm7, xmm2, xmm2, 093h
    vshufps      xmm8, xmm3, xmm3, 093h
    vshufps      xmm9, xmm4, xmm4, 0E1h
    movss        xmm9, xmm8
    addps        xmm4, xmm9
    movss        xmm8, xmm7
    addps        xmm3, xmm8
    movss        xmm7, xmm6
    addps        xmm2, xmm7
    movss        xmm6, xmm5
    addps        xmm1, xmm6
    xorps        xmm6, xmm6
    movss        xmm5, xmm6
    addps        xmm0, xmm5
    vblendps     xmm7, xmm3, xmm6, 05h
    vshufps      xmm4, xmm3, xmm4, 04Eh
    addps        xmm4, xmm7
    vblendps     xmm7, xmm2, xmm6, 05h
    vshufps      xmm3, xmm2, xmm3, 04Eh
    addps        xmm3, xmm7
    vblendps     xmm7, xmm1, xmm6, 05h
    vshufps      xmm2, xmm1, xmm2, 04Eh
    addps        xmm2, xmm7
    vblendps     xmm7, xmm0, xmm6, 05h
    vshufps      xmm1, xmm0, xmm1, 04Eh
    addps        xmm1, xmm7
    vmovlhps     xmm0, xmm6, xmm0
    vblendps     xmm5, xmm2, xmm3, 0Ch
    blendps      xmm3, xmm4, 0Ch
    blendps      xmm4, xmm2, 0Ch
    movaps       xmm2, xmm5
    movaps       xmm15, XMMWORD PTR [rax]
    movaps       xmm6, XMMWORD PTR [rax + 16]
    movaps       xmm7, XMMWORD PTR [rax + 32]
    movaps       xmm8, XMMWORD PTR [rax + 48]
    vmulps       xmm5, xmm15, xmm2
    addps        xmm5, xmm0
    vmulps       xmm9, xmm6, xmm1
    vmulps       xmm12, xmm7, xmm3
    vmulps       xmm13, xmm8, xmm4
    addps        xmm9, xmm5
    addps        xmm12, xmm13
    addps        xmm12, xmm9
    vsubps       xmm13, xmm1, xmm3
    vshufps      xmm14, xmm0, xmm2, 0E0h
    vsubps       xmm14, xmm0, xmm14
    subps        xmm13, xmm4
    mulps        xmm13, xmm15
    addps        xmm13, xmm14
    vmulps       xmm9, xmm7, xmm1
    vmulps       xmm15, xmm8, xmm3
    vmulps       xmm14, xmm6, xmm4
    subps        xmm9, xmm5
    subps        xmm14, xmm15
    addps        xmm14, xmm9
    mulps        xmm8, xmm1
    mulps        xmm6, xmm3
    mulps        xmm7, xmm4
    subps        xmm8, xmm5
    subps        xmm6, xmm7
    vaddps       xmm15, xmm8, xmm6
    movss        xmm5, DWORD PTR [r11 + 32]
    subps        xmm0, xmm1
    subps        xmm4, xmm2
    addps        xmm0, xmm3
    addps        xmm0, xmm4
    shufps       xmm0, xmm0, 0AFh
    vmulss       xmm11, xmm0, xmm5
    vunpckhps    xmm5, xmm12, xmm13
    vunpcklps    xmm12, xmm12, xmm13
    vunpckhps    xmm6, xmm14, xmm15
    vunpcklps    xmm14, xmm14, xmm15
    xorps        xmm6, XMMWORD PTR [dct36_avx_sign]
    vmovlhps     xmm0, xmm12, xmm14
    movhlps      xmm14, xmm12
    vmovlhps     xmm1, xmm5, xmm6
    vmovhlps     xmm15, xmm6, xmm5
    movaps       xmm6, XMMWORD PTR [r11]
    movaps       xmm7, XMMWORD PTR [r11 + 16]
    vsubps       xmm10, xmm15, xmm14
    addps        xmm15, xmm14
    vsubps       xmm14, xmm1, xmm0
    addps        xmm0, xmm1
    vmulps       xmm1, xmm15, xmm6
    mulps        xmm7, xmm10
    movups       xmm2, XMMWORD PTR [r9 + 108]
    movups       xmm3, XMMWORD PTR [r9 + 92]
    shufps       xmm3, xmm3, 01Bh
    movups       xmm4, XMMWORD PTR [r9 + 36]
    movups       xmm5, XMMWORD PTR [r9 + 20]
    shufps       xmm5, xmm5, 01Bh
    vsubps       xmm6, xmm0, xmm1
    addps        xmm0, xmm1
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
    movss        xmm2, DWORD PTR [r9 + 124]
    movss        xmm3, DWORD PTR [r9 + 88]
    movss        xmm4, DWORD PTR [r9 + 52]
    movss        xmm5, DWORD PTR [r9 + 16]
    movss        xmm6, xmm0
    addss        xmm0, xmm11
    subss        xmm6, xmm11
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
    vsubps       xmm6, xmm0, xmm1
    addps        xmm0, xmm1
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
INT123_dct36_avx ENDP
END
