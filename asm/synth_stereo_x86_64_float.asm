; mpg123 project, LGPL 2.1; see COPYING and AUTHORS.
; Native MASM translation of src/libmpg123/synth_stereo_x86_64_float.S
OPTION CASEMAP:NONE

MPGCONST SEGMENT READONLY ALIGN(32) ALIAS(".rdata") 'CONST'
ALIGN 32
INT123_scale_x86_64 LABEL DWORD
    DD 939524096
    DD 939524096
    DD 939524096
    DD 939524096
MPGCONST ENDS
.code
ALIGN 16
PUBLIC INT123_synth_1to1_real_s_x86_64_asm
INT123_synth_1to1_real_s_x86_64_asm PROC FRAME
    mov          eax, DWORD PTR [rsp + 40]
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
    lea          r11, [INT123_scale_x86_64]
    shl          rax, 32
    shr          rax, 30
    mov          r10, rcx
    lea          r10, [r10 + 64]
    sub          r10, rax
    mov          ecx, 4
ALIGN 16
L_1_31:
    movups       xmm8, XMMWORD PTR [r10]
    movups       xmm1, XMMWORD PTR [r10 + 16]
    movups       xmm2, XMMWORD PTR [r10 + 32]
    movups       xmm3, XMMWORD PTR [r10 + 48]
    movups       xmm9, XMMWORD PTR [r10 + 128]
    movups       xmm5, XMMWORD PTR [r10 + 144]
    movups       xmm6, XMMWORD PTR [r10 + 160]
    movups       xmm7, XMMWORD PTR [r10 + 176]
    movaps       xmm0, xmm8
    movaps       xmm4, xmm1
    movaps       xmm10, xmm2
    movaps       xmm11, xmm3
    movaps       xmm12, xmm9
    movaps       xmm13, xmm5
    movaps       xmm14, xmm6
    movaps       xmm15, xmm7
    mulps        xmm8, XMMWORD PTR [rdx]
    mulps        xmm1, XMMWORD PTR [rdx + 16]
    mulps        xmm2, XMMWORD PTR [rdx + 32]
    mulps        xmm3, XMMWORD PTR [rdx + 48]
    mulps        xmm9, XMMWORD PTR [rdx + 64]
    mulps        xmm5, XMMWORD PTR [rdx + 80]
    mulps        xmm6, XMMWORD PTR [rdx + 96]
    mulps        xmm7, XMMWORD PTR [rdx + 112]
    mulps        xmm0, XMMWORD PTR [r8]
    mulps        xmm4, XMMWORD PTR [r8 + 16]
    mulps        xmm10, XMMWORD PTR [r8 + 32]
    mulps        xmm11, XMMWORD PTR [r8 + 48]
    mulps        xmm12, XMMWORD PTR [r8 + 64]
    mulps        xmm13, XMMWORD PTR [r8 + 80]
    mulps        xmm14, XMMWORD PTR [r8 + 96]
    mulps        xmm15, XMMWORD PTR [r8 + 112]
    addps        xmm8, xmm1
    addps        xmm3, xmm2
    addps        xmm0, xmm4
    addps        xmm10, xmm11
    addps        xmm9, xmm5
    addps        xmm6, xmm7
    addps        xmm12, xmm13
    addps        xmm14, xmm15
    addps        xmm8, xmm3
    addps        xmm9, xmm6
    addps        xmm0, xmm10
    addps        xmm14, xmm12
    movaps       xmm12, xmm0
    movaps       xmm13, xmm14
    lea          r10, [r10 + 256]
    lea          rdx, [rdx + 128]
    lea          r8, [r8 + 128]
    movups       xmm10, XMMWORD PTR [r10]
    movups       xmm1, XMMWORD PTR [r10 + 16]
    movups       xmm2, XMMWORD PTR [r10 + 32]
    movups       xmm3, XMMWORD PTR [r10 + 48]
    movups       xmm11, XMMWORD PTR [r10 + 128]
    movups       xmm5, XMMWORD PTR [r10 + 144]
    movups       xmm6, XMMWORD PTR [r10 + 160]
    movups       xmm7, XMMWORD PTR [r10 + 176]
    movaps       xmm0, xmm10
    movaps       xmm4, xmm1
    movaps       xmm14, xmm2
    movaps       xmm15, xmm3
    mulps        xmm10, XMMWORD PTR [rdx]
    mulps        xmm1, XMMWORD PTR [rdx + 16]
    mulps        xmm2, XMMWORD PTR [rdx + 32]
    mulps        xmm3, XMMWORD PTR [rdx + 48]
    mulps        xmm0, XMMWORD PTR [r8]
    mulps        xmm4, XMMWORD PTR [r8 + 16]
    mulps        xmm14, XMMWORD PTR [r8 + 32]
    mulps        xmm15, XMMWORD PTR [r8 + 48]
    addps        xmm10, xmm1
    addps        xmm3, xmm2
    addps        xmm0, xmm4
    addps        xmm14, xmm15
    movaps       xmm1, xmm11
    movaps       xmm2, xmm5
    movaps       xmm4, xmm6
    movaps       xmm15, xmm7
    mulps        xmm11, XMMWORD PTR [rdx + 64]
    mulps        xmm5, XMMWORD PTR [rdx + 80]
    mulps        xmm6, XMMWORD PTR [rdx + 96]
    mulps        xmm7, XMMWORD PTR [rdx + 112]
    mulps        xmm1, XMMWORD PTR [r8 + 64]
    mulps        xmm2, XMMWORD PTR [r8 + 80]
    mulps        xmm4, XMMWORD PTR [r8 + 96]
    mulps        xmm15, XMMWORD PTR [r8 + 112]
    addps        xmm11, xmm5
    addps        xmm6, xmm7
    addps        xmm1, xmm2
    addps        xmm4, xmm15
    addps        xmm10, xmm3
    addps        xmm11, xmm6
    addps        xmm14, xmm0
    addps        xmm1, xmm4
    movaps       xmm15, xmm1
    lea          r10, [r10 + 256]
    lea          rdx, [rdx + 128]
    lea          r8, [r8 + 128]
    movaps       xmm0, xmm8
    movaps       xmm1, xmm10
    movaps       xmm4, xmm12
    movaps       xmm5, xmm14
    unpcklps     xmm8, xmm9
    unpcklps     xmm10, xmm11
    unpckhps     xmm0, xmm9
    unpckhps     xmm1, xmm11
    unpcklps     xmm12, xmm13
    unpcklps     xmm14, xmm15
    unpckhps     xmm4, xmm13
    unpckhps     xmm5, xmm15
    movaps       xmm2, xmm8
    movaps       xmm3, xmm0
    movaps       xmm6, xmm12
    movaps       xmm7, xmm4
    movlhps      xmm8, xmm10
    movhlps      xmm10, xmm2
    movlhps      xmm0, xmm1
    movhlps      xmm1, xmm3
    movlhps      xmm12, xmm14
    movhlps      xmm14, xmm6
    movlhps      xmm4, xmm5
    movhlps      xmm5, xmm7
    subps        xmm8, xmm10
    subps        xmm0, xmm1
    subps        xmm12, xmm14
    subps        xmm4, xmm5
    addps        xmm0, xmm8
    addps        xmm4, xmm12
    mulps        xmm0, XMMWORD PTR [r11]
    mulps        xmm4, XMMWORD PTR [r11]
    movaps       xmm1, xmm0
    unpcklps     xmm0, xmm4
    unpckhps     xmm1, xmm4
    movups       XMMWORD PTR [r9], xmm0
    movups       XMMWORD PTR [r9 + 16], xmm1
    lea          r9, [r9 + 32]
    dec          ecx
    jnz          L_1_31
    mov          ecx, 4
ALIGN 16
L_1_171:
    movups       xmm8, XMMWORD PTR [r10]
    movups       xmm1, XMMWORD PTR [r10 + 16]
    movups       xmm2, XMMWORD PTR [r10 + 32]
    movups       xmm3, XMMWORD PTR [r10 + 48]
    movups       xmm9, XMMWORD PTR [r10 + 128]
    movups       xmm5, XMMWORD PTR [r10 + 144]
    movups       xmm6, XMMWORD PTR [r10 + 160]
    movups       xmm7, XMMWORD PTR [r10 + 176]
    movaps       xmm0, xmm8
    movaps       xmm4, xmm1
    movaps       xmm10, xmm2
    movaps       xmm11, xmm3
    movaps       xmm12, xmm9
    movaps       xmm13, xmm5
    movaps       xmm14, xmm6
    movaps       xmm15, xmm7
    mulps        xmm8, XMMWORD PTR [rdx]
    mulps        xmm1, XMMWORD PTR [rdx + 16]
    mulps        xmm2, XMMWORD PTR [rdx + 32]
    mulps        xmm3, XMMWORD PTR [rdx + 48]
    mulps        xmm9, XMMWORD PTR [rdx - 64]
    mulps        xmm5, XMMWORD PTR [rdx - 48]
    mulps        xmm6, XMMWORD PTR [rdx - 32]
    mulps        xmm7, XMMWORD PTR [rdx - 16]
    mulps        xmm0, XMMWORD PTR [r8]
    mulps        xmm4, XMMWORD PTR [r8 + 16]
    mulps        xmm10, XMMWORD PTR [r8 + 32]
    mulps        xmm11, XMMWORD PTR [r8 + 48]
    mulps        xmm12, XMMWORD PTR [r8 - 64]
    mulps        xmm13, XMMWORD PTR [r8 - 48]
    mulps        xmm14, XMMWORD PTR [r8 - 32]
    mulps        xmm15, XMMWORD PTR [r8 - 16]
    addps        xmm8, xmm1
    addps        xmm3, xmm2
    addps        xmm0, xmm4
    addps        xmm10, xmm11
    addps        xmm9, xmm5
    addps        xmm6, xmm7
    addps        xmm12, xmm13
    addps        xmm14, xmm15
    addps        xmm8, xmm3
    addps        xmm9, xmm6
    addps        xmm0, xmm10
    addps        xmm14, xmm12
    movaps       xmm12, xmm0
    movaps       xmm13, xmm14
    lea          r10, [r10 + 256]
    lea          rdx, [rdx - 128]
    lea          r8, [r8 - 128]
    movups       xmm10, XMMWORD PTR [r10]
    movups       xmm1, XMMWORD PTR [r10 + 16]
    movups       xmm2, XMMWORD PTR [r10 + 32]
    movups       xmm3, XMMWORD PTR [r10 + 48]
    movups       xmm11, XMMWORD PTR [r10 + 128]
    movups       xmm5, XMMWORD PTR [r10 + 144]
    movups       xmm6, XMMWORD PTR [r10 + 160]
    movups       xmm7, XMMWORD PTR [r10 + 176]
    movaps       xmm0, xmm10
    movaps       xmm4, xmm1
    movaps       xmm14, xmm2
    movaps       xmm15, xmm3
    mulps        xmm10, XMMWORD PTR [rdx]
    mulps        xmm1, XMMWORD PTR [rdx + 16]
    mulps        xmm2, XMMWORD PTR [rdx + 32]
    mulps        xmm3, XMMWORD PTR [rdx + 48]
    mulps        xmm0, XMMWORD PTR [r8]
    mulps        xmm4, XMMWORD PTR [r8 + 16]
    mulps        xmm14, XMMWORD PTR [r8 + 32]
    mulps        xmm15, XMMWORD PTR [r8 + 48]
    addps        xmm10, xmm1
    addps        xmm3, xmm2
    addps        xmm0, xmm4
    addps        xmm14, xmm15
    movaps       xmm1, xmm11
    movaps       xmm2, xmm5
    movaps       xmm4, xmm6
    movaps       xmm15, xmm7
    mulps        xmm11, XMMWORD PTR [rdx - 64]
    mulps        xmm5, XMMWORD PTR [rdx - 48]
    mulps        xmm6, XMMWORD PTR [rdx - 32]
    mulps        xmm7, XMMWORD PTR [rdx - 16]
    mulps        xmm1, XMMWORD PTR [r8 - 64]
    mulps        xmm2, XMMWORD PTR [r8 - 48]
    mulps        xmm4, XMMWORD PTR [r8 - 32]
    mulps        xmm15, XMMWORD PTR [r8 - 16]
    addps        xmm11, xmm5
    addps        xmm6, xmm7
    addps        xmm1, xmm2
    addps        xmm4, xmm15
    addps        xmm10, xmm3
    addps        xmm11, xmm6
    addps        xmm14, xmm0
    addps        xmm1, xmm4
    movaps       xmm15, xmm1
    lea          r10, [r10 + 256]
    lea          rdx, [rdx - 128]
    lea          r8, [r8 - 128]
    movaps       xmm0, xmm8
    movaps       xmm1, xmm10
    movaps       xmm4, xmm12
    movaps       xmm5, xmm14
    unpcklps     xmm8, xmm9
    unpcklps     xmm10, xmm11
    unpckhps     xmm0, xmm9
    unpckhps     xmm1, xmm11
    unpcklps     xmm12, xmm13
    unpcklps     xmm14, xmm15
    unpckhps     xmm4, xmm13
    unpckhps     xmm5, xmm15
    movaps       xmm2, xmm8
    movaps       xmm3, xmm0
    movaps       xmm6, xmm12
    movaps       xmm7, xmm4
    movlhps      xmm8, xmm10
    movhlps      xmm10, xmm2
    movlhps      xmm0, xmm1
    movhlps      xmm1, xmm3
    movlhps      xmm12, xmm14
    movhlps      xmm14, xmm6
    movlhps      xmm4, xmm5
    movhlps      xmm5, xmm7
    addps        xmm8, xmm10
    addps        xmm0, xmm1
    addps        xmm12, xmm14
    addps        xmm4, xmm5
    addps        xmm0, xmm8
    addps        xmm4, xmm12
    mulps        xmm0, XMMWORD PTR [r11]
    mulps        xmm4, XMMWORD PTR [r11]
    movaps       xmm1, xmm0
    unpcklps     xmm0, xmm4
    unpckhps     xmm1, xmm4
    movups       XMMWORD PTR [r9], xmm0
    movups       XMMWORD PTR [r9 + 16], xmm1
    lea          r9, [r9 + 32]
    dec          ecx
    jnz          L_1_171
    xor          eax, eax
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
INT123_synth_1to1_real_s_x86_64_asm ENDP
END
