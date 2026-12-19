; mpg123 project, LGPL 2.1; see COPYING and AUTHORS.
; Native MASM translation of src/libmpg123/dct64_x86_64_float.S
OPTION CASEMAP:NONE

MPGCONST SEGMENT READONLY ALIGN(32) ALIAS(".rdata") 'CONST'
ALIGN 32
INT123_costab_x86_64 LABEL DWORD
    DD 1056974725
    DD 1057056395
    DD 1057223771
    DD 1057485416
    DD 1057855544
    DD 1058356026
    DD 1059019886
    DD 1059897405
    DD 1061067246
    DD 1062657950
    DD 1064892987
    DD 1066774581
    DD 1069414683
    DD 1073984175
    DD 1079645762
    DD 1092815430
    DD 1057005197
    DD 1057342072
    DD 1058087743
    DD 1059427869
    DD 1061799040
    DD 1065862217
    DD 1071413542
    DD 1084439708
    DD 1057128951
    DD 1058664893
    DD 1063675095
    DD 1076102863
    DD 1057655764
    DD 1067924853
    DD 1060439283
    DD 0
MPGCONST ENDS
.code
ALIGN 16
PUBLIC INT123_dct64_real_x86_64
INT123_dct64_real_x86_64 PROC FRAME
    mov          r9, rcx
    sub          rsp, 168
    .allocstack 168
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
    lea          rcx, [INT123_costab_x86_64]
    movups       xmm15, XMMWORD PTR [r8]
    movups       xmm14, XMMWORD PTR [r8 + 16]
    movups       xmm0, XMMWORD PTR [r8 + 112]
    movups       xmm1, XMMWORD PTR [r8 + 96]
    shufps       xmm0, xmm0, 01Bh
    shufps       xmm1, xmm1, 01Bh
    movaps       xmm8, xmm15
    movaps       xmm9, xmm14
    addps        xmm8, xmm0
    addps        xmm9, xmm1
    subps        xmm15, xmm0
    subps        xmm14, xmm1
    movups       xmm13, XMMWORD PTR [r8 + 32]
    movups       xmm12, XMMWORD PTR [r8 + 48]
    movups       xmm0, XMMWORD PTR [r8 + 80]
    movups       xmm1, XMMWORD PTR [r8 + 64]
    shufps       xmm0, xmm0, 01Bh
    shufps       xmm1, xmm1, 01Bh
    movaps       xmm10, xmm13
    movaps       xmm11, xmm12
    addps        xmm10, xmm0
    addps        xmm11, xmm1
    subps        xmm13, xmm0
    subps        xmm12, xmm1
    movaps       xmm0, XMMWORD PTR [rcx]
    movaps       xmm1, XMMWORD PTR [rcx + 16]
    movaps       xmm2, XMMWORD PTR [rcx + 32]
    movaps       xmm3, XMMWORD PTR [rcx + 48]
    mulps        xmm15, xmm0
    mulps        xmm14, xmm1
    mulps        xmm13, xmm2
    mulps        xmm12, xmm3
    movaps       xmm0, XMMWORD PTR [rcx + 64]
    movaps       xmm1, XMMWORD PTR [rcx + 80]
    pshufd       xmm2, xmm11, 01Bh
    pshufd       xmm3, xmm10, 01Bh
    shufps       xmm13, xmm13, 01Bh
    shufps       xmm12, xmm12, 01Bh
    movaps       xmm11, xmm8
    movaps       xmm10, xmm9
    movaps       xmm4, xmm14
    movaps       xmm5, xmm15
    subps        xmm11, xmm2
    subps        xmm10, xmm3
    subps        xmm14, xmm13
    subps        xmm15, xmm12
    addps        xmm8, xmm2
    addps        xmm9, xmm3
    addps        xmm12, xmm5
    addps        xmm13, xmm4
    mulps        xmm11, xmm0
    mulps        xmm10, xmm1
    mulps        xmm14, xmm1
    mulps        xmm15, xmm0
    movaps       xmm0, XMMWORD PTR [rcx + 96]
    pshufd       xmm1, xmm9, 01Bh
    pshufd       xmm2, xmm13, 01Bh
    shufps       xmm10, xmm10, 01Bh
    shufps       xmm14, xmm14, 01Bh
    movaps       xmm9, xmm8
    movaps       xmm13, xmm12
    movaps       xmm3, xmm11
    movaps       xmm4, xmm15
    subps        xmm9, xmm1
    subps        xmm13, xmm2
    subps        xmm11, xmm10
    subps        xmm15, xmm14
    addps        xmm8, xmm1
    addps        xmm12, xmm2
    addps        xmm10, xmm3
    addps        xmm14, xmm4
    mulps        xmm9, xmm0
    mulps        xmm13, xmm0
    mulps        xmm11, xmm0
    mulps        xmm15, xmm0
    movaps       xmm0, XMMWORD PTR [rcx + 112]
    movaps       xmm1, xmm0
    movlhps      xmm1, xmm1
    movaps       xmm2, xmm8
    movaps       xmm3, xmm9
    shufps       xmm2, xmm10, 044h
    shufps       xmm9, xmm11, 0BBh
    shufps       xmm8, xmm10, 0BBh
    shufps       xmm3, xmm11, 044h
    movaps       xmm4, xmm2
    movaps       xmm5, xmm3
    subps        xmm2, xmm8
    subps        xmm3, xmm9
    addps        xmm8, xmm4
    addps        xmm9, xmm5
    mulps        xmm2, xmm1
    mulps        xmm3, xmm1
    movaps       xmm10, xmm8
    movaps       xmm11, xmm9
    shufps       xmm8, xmm2, 014h
    shufps       xmm10, xmm2, 0BEh
    shufps       xmm9, xmm3, 014h
    shufps       xmm11, xmm3, 0BEh
    movaps       xmm2, xmm12
    movaps       xmm3, xmm13
    shufps       xmm2, xmm14, 044h
    shufps       xmm13, xmm15, 0BBh
    shufps       xmm12, xmm14, 0BBh
    shufps       xmm3, xmm15, 044h
    movaps       xmm4, xmm2
    movaps       xmm5, xmm3
    subps        xmm2, xmm12
    subps        xmm3, xmm13
    addps        xmm12, xmm4
    addps        xmm13, xmm5
    mulps        xmm2, xmm1
    mulps        xmm3, xmm1
    movaps       xmm14, xmm12
    movaps       xmm15, xmm13
    shufps       xmm12, xmm2, 014h
    shufps       xmm14, xmm2, 0BEh
    shufps       xmm13, xmm3, 014h
    shufps       xmm15, xmm3, 0BEh
    shufps       xmm0, xmm0, 0AAh
    pcmpeqd      xmm1, xmm1
    pslld        xmm1, 31
    psllq        xmm1, 32
    xorps        xmm0, xmm1
    movaps       xmm1, xmm8
    movaps       xmm2, xmm10
    unpcklps     xmm8, xmm9
    unpckhps     xmm1, xmm9
    unpcklps     xmm10, xmm11
    unpckhps     xmm2, xmm11
    movaps       xmm3, xmm8
    movaps       xmm4, xmm10
    unpcklps     xmm8, xmm1
    unpckhps     xmm3, xmm1
    unpcklps     xmm10, xmm2
    unpckhps     xmm4, xmm2
    movaps       xmm1, xmm8
    movaps       xmm2, xmm10
    subps        xmm1, xmm3
    subps        xmm2, xmm4
    addps        xmm8, xmm3
    addps        xmm10, xmm4
    mulps        xmm1, xmm0
    mulps        xmm2, xmm0
    movaps       xmm9, xmm8
    movaps       xmm11, xmm10
    unpcklps     xmm8, xmm1
    unpckhps     xmm9, xmm1
    unpcklps     xmm10, xmm2
    unpckhps     xmm11, xmm2
    movaps       xmm1, xmm12
    movaps       xmm2, xmm14
    unpcklps     xmm12, xmm13
    unpckhps     xmm1, xmm13
    unpcklps     xmm14, xmm15
    unpckhps     xmm2, xmm15
    movaps       xmm3, xmm12
    movaps       xmm4, xmm14
    unpcklps     xmm12, xmm1
    unpckhps     xmm3, xmm1
    unpcklps     xmm14, xmm2
    unpckhps     xmm4, xmm2
    movaps       xmm1, xmm12
    movaps       xmm2, xmm14
    subps        xmm1, xmm3
    subps        xmm2, xmm4
    addps        xmm12, xmm3
    addps        xmm14, xmm4
    mulps        xmm1, xmm0
    mulps        xmm2, xmm0
    movaps       xmm13, xmm12
    movaps       xmm15, xmm14
    unpcklps     xmm12, xmm1
    unpckhps     xmm13, xmm1
    unpcklps     xmm14, xmm2
    unpckhps     xmm15, xmm2
    xorps        xmm0, xmm0
    xorps        xmm1, xmm1
    shufpd       xmm0, xmm8, 02h
    shufpd       xmm1, xmm9, 02h
    psrlq        xmm0, 32
    psrlq        xmm1, 32
    addps        xmm8, xmm0
    addps        xmm9, xmm1
    xorps        xmm0, xmm0
    xorps        xmm1, xmm1
    shufpd       xmm0, xmm10, 02h
    shufpd       xmm1, xmm11, 02h
    psrlq        xmm0, 32
    psrlq        xmm1, 32
    addps        xmm10, xmm0
    addps        xmm11, xmm1
    xorps        xmm0, xmm0
    xorps        xmm1, xmm1
    shufpd       xmm0, xmm12, 02h
    shufpd       xmm1, xmm13, 02h
    psrlq        xmm0, 32
    psrlq        xmm1, 32
    addps        xmm12, xmm0
    addps        xmm13, xmm1
    xorps        xmm0, xmm0
    xorps        xmm1, xmm1
    shufpd       xmm0, xmm14, 02h
    shufpd       xmm1, xmm15, 02h
    psrlq        xmm0, 32
    psrlq        xmm1, 32
    addps        xmm14, xmm0
    addps        xmm15, xmm1
    pshufd       xmm0, xmm9, 078h
    pshufd       xmm1, xmm11, 078h
    pshufd       xmm2, xmm13, 078h
    pshufd       xmm3, xmm15, 078h
    psrldq       xmm0, 4
    psrldq       xmm1, 4
    psrldq       xmm2, 4
    psrldq       xmm3, 4
    addps        xmm9, xmm0
    addps        xmm11, xmm1
    addps        xmm13, xmm2
    addps        xmm15, xmm3
    pshufd       xmm0, xmm10, 078h
    pshufd       xmm1, xmm14, 078h
    psrldq       xmm0, 4
    psrldq       xmm1, 4
    addps        xmm10, xmm11
    addps        xmm14, xmm15
    addps        xmm11, xmm0
    addps        xmm15, xmm1
    movss        DWORD PTR [r9 + 1024], xmm8
    movss        DWORD PTR [r9 + 896], xmm10
    movss        DWORD PTR [r9 + 768], xmm9
    movss        DWORD PTR [r9 + 640], xmm11
    movhlps      xmm0, xmm8
    movhlps      xmm1, xmm10
    movhlps      xmm2, xmm9
    movhlps      xmm3, xmm11
    movss        DWORD PTR [r9 + 512], xmm0
    movss        DWORD PTR [r9 + 384], xmm1
    movss        DWORD PTR [r9 + 256], xmm2
    movss        DWORD PTR [r9 + 128], xmm3
    pshuflw      xmm4, xmm8, 0EEh
    pshuflw      xmm5, xmm10, 0EEh
    pshuflw      xmm6, xmm9, 0EEh
    pshuflw      xmm7, xmm11, 0EEh
    movss        DWORD PTR [r9], xmm4
    movss        DWORD PTR [rdx], xmm4
    movss        DWORD PTR [rdx + 128], xmm5
    movss        DWORD PTR [rdx + 256], xmm6
    movss        DWORD PTR [rdx + 384], xmm7
    pshuflw      xmm0, xmm0, 0EEh
    pshuflw      xmm1, xmm1, 0EEh
    pshuflw      xmm2, xmm2, 0EEh
    pshuflw      xmm3, xmm3, 0EEh
    movss        DWORD PTR [rdx + 512], xmm0
    movss        DWORD PTR [rdx + 640], xmm1
    movss        DWORD PTR [rdx + 768], xmm2
    movss        DWORD PTR [rdx + 896], xmm3
    pshufd       xmm0, xmm12, 078h
    movaps       xmm1, xmm13
    psrldq       xmm0, 4
    addps        xmm12, xmm14
    addps        xmm13, xmm15
    addps        xmm14, xmm1
    addps        xmm15, xmm0
    movss        DWORD PTR [r9 + 960], xmm12
    movss        DWORD PTR [r9 + 832], xmm14
    movss        DWORD PTR [r9 + 704], xmm13
    movss        DWORD PTR [r9 + 576], xmm15
    movhlps      xmm0, xmm12
    movhlps      xmm1, xmm14
    movhlps      xmm2, xmm13
    movhlps      xmm3, xmm15
    movss        DWORD PTR [r9 + 448], xmm0
    movss        DWORD PTR [r9 + 320], xmm1
    movss        DWORD PTR [r9 + 192], xmm2
    movss        DWORD PTR [r9 + 64], xmm3
    pshuflw      xmm4, xmm12, 0EEh
    pshuflw      xmm5, xmm14, 0EEh
    pshuflw      xmm6, xmm13, 0EEh
    pshuflw      xmm7, xmm15, 0EEh
    movss        DWORD PTR [rdx + 64], xmm4
    movss        DWORD PTR [rdx + 192], xmm5
    movss        DWORD PTR [rdx + 320], xmm6
    movss        DWORD PTR [rdx + 448], xmm7
    pshuflw      xmm0, xmm0, 0EEh
    pshuflw      xmm1, xmm1, 0EEh
    pshuflw      xmm2, xmm2, 0EEh
    pshuflw      xmm3, xmm3, 0EEh
    movss        DWORD PTR [rdx + 576], xmm0
    movss        DWORD PTR [rdx + 704], xmm1
    movss        DWORD PTR [rdx + 832], xmm2
    movss        DWORD PTR [rdx + 960], xmm3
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
    add          rsp, 168
    ret
INT123_dct64_real_x86_64 ENDP
END
