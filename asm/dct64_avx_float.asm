; mpg123 project, LGPL 2.1; see COPYING and AUTHORS.
; Native MASM translation of src/libmpg123/dct64_avx_float.S
OPTION CASEMAP:NONE

MPGCONST SEGMENT READONLY ALIGN(32) ALIAS(".rdata") 'CONST'
ALIGN 32
costab_avx LABEL DWORD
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
PUBLIC INT123_dct64_real_avx
INT123_dct64_real_avx PROC FRAME
    push         rbp
    .pushreg rbp
    mov          rbp, rsp
    push         rdi
    .pushreg rdi
    push         rsi
    .pushreg rsi
    sub          rsp, 112
    .allocstack 112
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
    .endprolog
    mov          rdi, rcx
    mov          rsi, rdx
    mov          rdx, r8
    lea          rcx, [costab_avx]
    vmovups      ymm0, YMMWORD PTR [rdx]
    vmovups      ymm1, YMMWORD PTR [rdx + 32]
    vperm2f128   ymm2, ymm2, YMMWORD PTR [rdx + 64], 023h
    vperm2f128   ymm3, ymm3, YMMWORD PTR [rdx + 96], 023h
    vshufps      ymm2, ymm2, ymm2, 01Bh
    vshufps      ymm3, ymm3, ymm3, 01Bh
    vsubps       ymm6, ymm1, ymm2
    vsubps       ymm7, ymm0, ymm3
    vaddps       ymm4, ymm3, ymm0
    vaddps       ymm5, ymm2, ymm1
    vmulps       ymm7, ymm7, YMMWORD PTR [rcx]
    vmulps       ymm6, ymm6, YMMWORD PTR [rcx + 32]
    vmovaps      ymm8, YMMWORD PTR [rcx + 64]
    vshufps      ymm5, ymm5, ymm5, 01Bh
    vshufps      ymm6, ymm6, ymm6, 01Bh
    vperm2f128   ymm5, ymm5, ymm5, 001h
    vperm2f128   ymm6, ymm6, ymm6, 001h
    vsubps       ymm1, ymm4, ymm5
    vsubps       ymm3, ymm7, ymm6
    vaddps       ymm0, ymm4, ymm5
    vaddps       ymm2, ymm7, ymm6
    vmulps       ymm1, ymm8, ymm1
    vmulps       ymm3, ymm8, ymm3
    vmovaps      ymm8, YMMWORD PTR [rcx + 96]
    vperm2f128   ymm9, ymm8, ymm8, 000h
    vperm2f128   ymm4, ymm0, ymm1, 020h
    vperm2f128   ymm5, ymm0, ymm1, 031h
    vshufps      ymm5, ymm5, ymm5, 01Bh
    vperm2f128   ymm6, ymm2, ymm3, 020h
    vperm2f128   ymm7, ymm2, ymm3, 031h
    vshufps      ymm7, ymm7, ymm7, 01Bh
    vsubps       ymm1, ymm4, ymm5
    vsubps       ymm3, ymm6, ymm7
    vaddps       ymm0, ymm4, ymm5
    vaddps       ymm2, ymm6, ymm7
    vmulps       ymm1, ymm9, ymm1
    vmulps       ymm3, ymm9, ymm3
    vperm2f128   ymm8, ymm8, ymm8, 011h
    vmovddup     ymm9, ymm8
    vunpcklps    ymm4, ymm0, ymm1
    vunpckhps    ymm5, ymm0, ymm1
    vunpcklps    ymm6, ymm2, ymm3
    vunpckhps    ymm7, ymm2, ymm3
    vshufps      ymm4, ymm4, ymm4, 0D8h
    vshufps      ymm5, ymm5, ymm5, 072h
    vshufps      ymm6, ymm6, ymm6, 0D8h
    vshufps      ymm7, ymm7, ymm7, 072h
    vsubps       ymm1, ymm4, ymm5
    vsubps       ymm3, ymm6, ymm7
    vaddps       ymm0, ymm4, ymm5
    vaddps       ymm2, ymm6, ymm7
    vmulps       ymm1, ymm9, ymm1
    vmulps       ymm3, ymm9, ymm3
    vpermilps    ymm8, ymm8, 0AAh
    vshufps      ymm0, ymm0, ymm0, 0D8h
    vshufps      ymm1, ymm1, ymm1, 0D8h
    vshufps      ymm2, ymm2, ymm2, 0D8h
    vshufps      ymm3, ymm3, ymm3, 0D8h
    vunpcklps    ymm4, ymm0, ymm1
    vunpckhps    ymm5, ymm0, ymm1
    vunpcklps    ymm6, ymm2, ymm3
    vunpckhps    ymm7, ymm2, ymm3
    vsubps       ymm1, ymm4, ymm5
    vsubps       ymm3, ymm6, ymm7
    vaddps       ymm0, ymm4, ymm5
    vaddps       ymm2, ymm6, ymm7
    vmulps       ymm1, ymm8, ymm1
    vmulps       ymm3, ymm8, ymm3
    vxorps       ymm8, ymm8, ymm8
    vblendps     ymm5, ymm8, ymm1, 0AAh
    vblendps     ymm6, ymm8, ymm3, 0AAh
    vaddps       ymm0, ymm0, ymm5
    vaddps       ymm2, ymm2, ymm6
    vunpcklps    ymm4, ymm0, ymm1
    vunpckhps    ymm5, ymm0, ymm1
    vunpcklps    ymm6, ymm2, ymm3
    vunpckhps    ymm7, ymm2, ymm3
    vextractf128 xmm0, ymm4, 01h
    vextractf128 xmm1, ymm5, 01h
    vextractf128 xmm2, ymm6, 01h
    vextractf128 xmm3, ymm7, 01h
    vshufps      xmm9, xmm5, xmm5, 01Eh
    vshufps      xmm10, xmm1, xmm1, 01Eh
    vshufps      xmm11, xmm7, xmm7, 01Eh
    vshufps      xmm12, xmm3, xmm3, 01Eh
    vblendps     xmm9, xmm8, xmm9, 07h
    vblendps     xmm10, xmm8, xmm10, 07h
    vblendps     xmm11, xmm8, xmm11, 07h
    vblendps     xmm12, xmm8, xmm12, 07h
    vaddps       xmm5, xmm9, xmm5
    vaddps       xmm1, xmm10, xmm1
    vaddps       xmm7, xmm11, xmm7
    vaddps       xmm3, xmm12, xmm3
    prefetcht0   BYTE PTR [rdi + 1024]
    vshufps      xmm9, xmm0, xmm0, 01Eh
    vshufps      xmm10, xmm2, xmm2, 01Eh
    vaddps       xmm0, xmm0, xmm1
    vaddps       xmm2, xmm2, xmm3
    vblendps     xmm9, xmm8, xmm9, 07h
    vblendps     xmm10, xmm8, xmm10, 07h
    vaddps       xmm1, xmm9, xmm1
    vaddps       xmm3, xmm10, xmm3
    vzeroupper
    prefetcht0   BYTE PTR [rsi + 1024]
    add          rdi, 1024
    mov          rax, -128
    movss        DWORD PTR [rdi], xmm4
    movss        DWORD PTR [rdi + rax], xmm0
    movss        DWORD PTR [rdi + rax*2], xmm5
    movss        DWORD PTR [rdi + rax*2 - 128], xmm1
    lea          rdi, [rdi + rax*4]
    movhlps      xmm9, xmm4
    movhlps      xmm10, xmm0
    movhlps      xmm11, xmm5
    movhlps      xmm12, xmm1
    vmovss       DWORD PTR [rdi], xmm9
    vmovss       DWORD PTR [rdi + rax], xmm10
    vmovss       DWORD PTR [rdi + rax*2], xmm11
    vmovss       DWORD PTR [rdi + rax*2 - 128], xmm12
    lea          rdi, [rdi + rax*4]
    neg          rax
    shufps       xmm4, xmm4, 0B1h
    shufps       xmm0, xmm0, 0B1h
    shufps       xmm5, xmm5, 0B1h
    shufps       xmm1, xmm1, 0B1h
    movss        DWORD PTR [rdi], xmm4
    movss        DWORD PTR [rsi], xmm4
    lea          rsi, [rsi + rax]
    movss        DWORD PTR [rsi], xmm0
    movss        DWORD PTR [rsi + rax], xmm5
    movss        DWORD PTR [rsi + rax*2], xmm1
    lea          rsi, [rsi + rax*4]
    movhlps      xmm4, xmm4
    movhlps      xmm0, xmm0
    movhlps      xmm5, xmm5
    movhlps      xmm1, xmm1
    movss        DWORD PTR [rsi - 128], xmm4
    movss        DWORD PTR [rsi], xmm0
    movss        DWORD PTR [rsi + rax], xmm5
    movss        DWORD PTR [rsi + rax*2], xmm1
    lea          rdi, [rdi + rax*8 - 64]
    neg          rax
    vshufps      xmm0, xmm6, xmm6, 01Eh
    vblendps     xmm0, xmm8, xmm0, 07h
    addps        xmm6, xmm2
    addps        xmm2, xmm7
    addps        xmm7, xmm3
    addps        xmm3, xmm0
    movss        DWORD PTR [rdi], xmm6
    movss        DWORD PTR [rdi + rax], xmm2
    movss        DWORD PTR [rdi + rax*2], xmm7
    movss        DWORD PTR [rdi + rax*2 - 128], xmm3
    lea          rdi, [rdi + rax*4]
    movhlps      xmm0, xmm6
    movhlps      xmm1, xmm2
    movhlps      xmm4, xmm7
    movhlps      xmm5, xmm3
    movss        DWORD PTR [rdi], xmm0
    movss        DWORD PTR [rdi + rax], xmm1
    movss        DWORD PTR [rdi + rax*2], xmm4
    movss        DWORD PTR [rdi + rax*2 - 128], xmm5
    lea          rsi, [rsi + rax*4 + 64]
    neg          rax
    shufps       xmm6, xmm6, 0B1h
    shufps       xmm2, xmm2, 0B1h
    shufps       xmm7, xmm7, 0B1h
    shufps       xmm3, xmm3, 0B1h
    movss        DWORD PTR [rsi - 128], xmm6
    movss        DWORD PTR [rsi], xmm2
    movss        DWORD PTR [rsi + rax], xmm7
    movss        DWORD PTR [rsi + rax*2], xmm3
    lea          rsi, [rsi + rax*4]
    movhlps      xmm6, xmm6
    movhlps      xmm2, xmm2
    movhlps      xmm7, xmm7
    movhlps      xmm3, xmm3
    movss        DWORD PTR [rsi - 128], xmm6
    movss        DWORD PTR [rsi], xmm2
    movss        DWORD PTR [rsi + rax], xmm7
    movss        DWORD PTR [rsi + rax*2], xmm3
    movaps       xmm6, XMMWORD PTR [rsp]
    movaps       xmm7, XMMWORD PTR [rsp + 16]
    movaps       xmm8, XMMWORD PTR [rsp + 32]
    movaps       xmm9, XMMWORD PTR [rsp + 48]
    movaps       xmm10, XMMWORD PTR [rsp + 64]
    movaps       xmm11, XMMWORD PTR [rsp + 80]
    movaps       xmm12, XMMWORD PTR [rsp + 96]
    add          rsp, 112
    pop          rsi
    pop          rdi
    pop          rbp
    ret
INT123_dct64_real_avx ENDP
END
