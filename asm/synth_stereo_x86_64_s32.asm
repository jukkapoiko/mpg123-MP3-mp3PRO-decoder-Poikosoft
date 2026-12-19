; mpg123 project, LGPL 2.1; see COPYING and AUTHORS.
; Native MASM translation of src/libmpg123/synth_stereo_x86_64_s32.S
OPTION CASEMAP:NONE

MPGCONST SEGMENT READONLY ALIGN(32) ALIAS(".rdata") 'CONST'
ALIGN 32
INT123_scale_s32 LABEL DWORD
    DD 1199570944
    DD 1199570944
    DD 1199570944
    DD 1199570944
ALIGN 16
INT123_maxmin_s32 LABEL DWORD
    DD 1191182335
    DD 1191182335
    DD 1191182335
    DD 1191182335
    DD -956301312
    DD -956301312
    DD -956301312
    DD -956301312
MPGCONST ENDS
.code
ALIGN 16
PUBLIC INT123_synth_1to1_s32_s_x86_64_asm
INT123_synth_1to1_s32_s_x86_64_asm PROC FRAME
    mov          eax, DWORD PTR [rsp + 40]
    push         rsi
    .pushreg rsi
    push         rdi
    .pushreg rdi
    sub          rsp, 184
    .allocstack 184
    movaps       XMMWORD PTR [rsp + 16], xmm6
    .savexmm128 xmm6, 16
    movaps       XMMWORD PTR [rsp + 32], xmm7
    .savexmm128 xmm7, 32
    movaps       XMMWORD PTR [rsp + 48], xmm8
    .savexmm128 xmm8, 48
    movaps       XMMWORD PTR [rsp + 64], xmm9
    .savexmm128 xmm9, 64
    movaps       XMMWORD PTR [rsp + 80], xmm10
    .savexmm128 xmm10, 80
    movaps       XMMWORD PTR [rsp + 96], xmm11
    .savexmm128 xmm11, 96
    movaps       XMMWORD PTR [rsp + 112], xmm12
    .savexmm128 xmm12, 112
    movaps       XMMWORD PTR [rsp + 128], xmm13
    .savexmm128 xmm13, 128
    movaps       XMMWORD PTR [rsp + 144], xmm14
    .savexmm128 xmm14, 144
    movaps       XMMWORD PTR [rsp + 160], xmm15
    .savexmm128 xmm15, 160
    .endprolog
    shl          rax, 32
    shr          rax, 30
    mov          rsi, rcx
    mov          rdi, r9
    lea          rsi, [rsi + 64]
    sub          rsi, rax
    lea          r9, [INT123_scale_s32]
    lea          r10, [INT123_maxmin_s32]
    lea          r11, [r10 + 16]
    xorps        xmm0, xmm0
    movaps       XMMWORD PTR [rsp], xmm0
    mov          ecx, 4
ALIGN 16
L_1_48:
    movups       xmm8, XMMWORD PTR [rsi]
    movups       xmm1, XMMWORD PTR [rsi + 16]
    movups       xmm2, XMMWORD PTR [rsi + 32]
    movups       xmm3, XMMWORD PTR [rsi + 48]
    movups       xmm9, XMMWORD PTR [rsi + 128]
    movups       xmm5, XMMWORD PTR [rsi + 144]
    movups       xmm6, XMMWORD PTR [rsi + 160]
    movups       xmm7, XMMWORD PTR [rsi + 176]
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
    lea          rsi, [rsi + 256]
    lea          rdx, [rdx + 128]
    lea          r8, [r8 + 128]
    movups       xmm10, XMMWORD PTR [rsi]
    movups       xmm1, XMMWORD PTR [rsi + 16]
    movups       xmm2, XMMWORD PTR [rsi + 32]
    movups       xmm3, XMMWORD PTR [rsi + 48]
    movups       xmm11, XMMWORD PTR [rsi + 128]
    movups       xmm5, XMMWORD PTR [rsi + 144]
    movups       xmm6, XMMWORD PTR [rsi + 160]
    movups       xmm7, XMMWORD PTR [rsi + 176]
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
    lea          rsi, [rsi + 256]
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
    movaps       xmm2, xmm0
    movaps       xmm3, xmm0
    movaps       xmm5, xmm4
    movaps       xmm6, xmm4
    mulps        xmm0, XMMWORD PTR [r9]
    mulps        xmm4, XMMWORD PTR [r9]
    cmpps        xmm2, XMMWORD PTR [r10], 6
    cmpps        xmm3, XMMWORD PTR [r11], 1
    cmpps        xmm5, XMMWORD PTR [r10], 6
    cmpps        xmm6, XMMWORD PTR [r11], 1
    cvtps2dq     xmm0, xmm0
    cvtps2dq     xmm4, xmm4
    xorps        xmm0, xmm2
    xorps        xmm4, xmm5
    movaps       xmm1, xmm0
    unpcklps     xmm0, xmm4
    unpckhps     xmm1, xmm4
    movups       XMMWORD PTR [rdi], xmm0
    movups       XMMWORD PTR [rdi + 16], xmm1
    packssdw     xmm2, xmm5
    packssdw     xmm3, xmm6
    psrlw        xmm2, 15
    psrlw        xmm3, 15
    paddw        xmm2, xmm3
    paddw        xmm2, XMMWORD PTR [rsp]
    movaps       XMMWORD PTR [rsp], xmm2
    lea          rdi, [rdi + 32]
    dec          ecx
    jnz          L_1_48
    mov          ecx, 4
ALIGN 16
L_1_207:
    movups       xmm8, XMMWORD PTR [rsi]
    movups       xmm1, XMMWORD PTR [rsi + 16]
    movups       xmm2, XMMWORD PTR [rsi + 32]
    movups       xmm3, XMMWORD PTR [rsi + 48]
    movups       xmm9, XMMWORD PTR [rsi + 128]
    movups       xmm5, XMMWORD PTR [rsi + 144]
    movups       xmm6, XMMWORD PTR [rsi + 160]
    movups       xmm7, XMMWORD PTR [rsi + 176]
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
    lea          rsi, [rsi + 256]
    lea          rdx, [rdx - 128]
    lea          r8, [r8 - 128]
    movups       xmm10, XMMWORD PTR [rsi]
    movups       xmm1, XMMWORD PTR [rsi + 16]
    movups       xmm2, XMMWORD PTR [rsi + 32]
    movups       xmm3, XMMWORD PTR [rsi + 48]
    movups       xmm11, XMMWORD PTR [rsi + 128]
    movups       xmm5, XMMWORD PTR [rsi + 144]
    movups       xmm6, XMMWORD PTR [rsi + 160]
    movups       xmm7, XMMWORD PTR [rsi + 176]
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
    lea          rsi, [rsi + 256]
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
    movaps       xmm2, xmm0
    movaps       xmm3, xmm0
    movaps       xmm5, xmm4
    movaps       xmm6, xmm4
    mulps        xmm0, XMMWORD PTR [r9]
    mulps        xmm4, XMMWORD PTR [r9]
    cmpps        xmm2, XMMWORD PTR [r10], 6
    cmpps        xmm3, XMMWORD PTR [r11], 1
    cmpps        xmm5, XMMWORD PTR [r10], 6
    cmpps        xmm6, XMMWORD PTR [r11], 1
    cvtps2dq     xmm0, xmm0
    cvtps2dq     xmm4, xmm4
    xorps        xmm0, xmm2
    xorps        xmm4, xmm5
    movaps       xmm1, xmm0
    unpcklps     xmm0, xmm4
    unpckhps     xmm1, xmm4
    movups       XMMWORD PTR [rdi], xmm0
    movups       XMMWORD PTR [rdi + 16], xmm1
    packssdw     xmm2, xmm5
    packssdw     xmm3, xmm6
    psrlw        xmm2, 15
    psrlw        xmm3, 15
    paddw        xmm2, xmm3
    paddw        xmm2, XMMWORD PTR [rsp]
    movaps       XMMWORD PTR [rsp], xmm2
    lea          rdi, [rdi + 32]
    dec          ecx
    jnz          L_1_207
    movaps       xmm4, XMMWORD PTR [rsp]
    movhlps      xmm0, xmm4
    paddw        xmm0, xmm4
    pshuflw      xmm1, xmm0, 055h
    pshuflw      xmm2, xmm0, 0AAh
    pshuflw      xmm3, xmm0, 0FFh
    paddw        xmm0, xmm1
    paddw        xmm0, xmm2
    paddw        xmm0, xmm3
    movd         eax, xmm0
    and          eax, 0FFFFh
    movaps       xmm6, XMMWORD PTR [rsp + 16]
    movaps       xmm7, XMMWORD PTR [rsp + 32]
    movaps       xmm8, XMMWORD PTR [rsp + 48]
    movaps       xmm9, XMMWORD PTR [rsp + 64]
    movaps       xmm10, XMMWORD PTR [rsp + 80]
    movaps       xmm11, XMMWORD PTR [rsp + 96]
    movaps       xmm12, XMMWORD PTR [rsp + 112]
    movaps       xmm13, XMMWORD PTR [rsp + 128]
    movaps       xmm14, XMMWORD PTR [rsp + 144]
    movaps       xmm15, XMMWORD PTR [rsp + 160]
    add          rsp, 184
    pop          rdi
    pop          rsi
    ret
INT123_synth_1to1_s32_s_x86_64_asm ENDP
END
