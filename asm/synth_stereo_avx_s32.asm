; mpg123 project, LGPL 2.1; see COPYING and AUTHORS.
; Native MASM translation of src/libmpg123/synth_stereo_avx_s32.S
OPTION CASEMAP:NONE

MPGCONST SEGMENT READONLY ALIGN(32) ALIAS(".rdata") 'CONST'
ALIGN 32
maxmin_avx LABEL DWORD
    DD 1191182335
    DD 1191182335
    DD 1191182335
    DD 1191182335
    DD 1191182335
    DD 1191182335
    DD 1191182335
    DD 1191182335
    DD -956301312
    DD -956301312
    DD -956301312
    DD -956301312
    DD -956301312
    DD -956301312
    DD -956301312
    DD -956301312
scale_avx LABEL DWORD
    DD 1199570944
MPGCONST ENDS
.code
ALIGN 16
PUBLIC INT123_synth_1to1_s32_s_avx_asm
INT123_synth_1to1_s32_s_avx_asm PROC FRAME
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
    mov          eax, DWORD PTR [rbp + 48]
    vbroadcastss ymm14, DWORD PTR [scale_avx]
    shl          eax, 2
    mov          r10, rcx
    add          r10, 64
    sub          r10, rax
    mov          rax, 128
    mov          ecx, 4
    vpxor        xmm15, xmm15, xmm15
ALIGN 16
L_1_48:
    vmovups      ymm8, YMMWORD PTR [r10]
    vmovups      ymm9, YMMWORD PTR [r10 + 32]
    vmovups      ymm10, YMMWORD PTR [r10 + rax]
    vmovups      ymm11, YMMWORD PTR [r10 + rax + 32]
    vmulps       ymm0, ymm8, YMMWORD PTR [rdx]
    vmulps       ymm1, ymm9, YMMWORD PTR [rdx + 32]
    vmulps       ymm2, ymm8, YMMWORD PTR [r8]
    vmulps       ymm3, ymm9, YMMWORD PTR [r8 + 32]
    vmulps       ymm4, ymm10, YMMWORD PTR [rdx + 64]
    vmulps       ymm5, ymm11, YMMWORD PTR [rdx + 96]
    vmulps       ymm6, ymm10, YMMWORD PTR [r8 + 64]
    vmulps       ymm7, ymm11, YMMWORD PTR [r8 + 96]
    vaddps       ymm8, ymm0, ymm1
    vaddps       ymm0, ymm2, ymm3
    vaddps       ymm9, ymm4, ymm5
    vaddps       ymm1, ymm6, ymm7
    lea          r10, [r10 + rax*2]
    add          rdx, rax
    add          r8, rax
    vmovups      ymm10, YMMWORD PTR [r10]
    vmovups      ymm11, YMMWORD PTR [r10 + 32]
    vmovups      ymm12, YMMWORD PTR [r10 + rax]
    vmovups      ymm13, YMMWORD PTR [r10 + rax + 32]
    vmulps       ymm2, ymm10, YMMWORD PTR [rdx]
    vmulps       ymm3, ymm11, YMMWORD PTR [rdx + 32]
    vmulps       ymm4, ymm10, YMMWORD PTR [r8]
    vmulps       ymm5, ymm11, YMMWORD PTR [r8 + 32]
    vmulps       ymm6, ymm12, YMMWORD PTR [rdx + 64]
    vmulps       ymm10, ymm13, YMMWORD PTR [rdx + 96]
    vmulps       ymm7, ymm12, YMMWORD PTR [r8 + 64]
    vmulps       ymm11, ymm13, YMMWORD PTR [r8 + 96]
    vaddps       ymm2, ymm2, ymm3
    vaddps       ymm3, ymm4, ymm5
    vaddps       ymm4, ymm10, ymm6
    vaddps       ymm5, ymm11, ymm7
    lea          r10, [r10 + rax*2]
    add          rdx, rax
    add          r8, rax
    vunpcklps    ymm6, ymm8, ymm0
    vunpckhps    ymm0, ymm8, ymm0
    vunpcklps    ymm7, ymm9, ymm1
    vunpckhps    ymm1, ymm9, ymm1
    vaddps       ymm0, ymm0, ymm6
    vaddps       ymm1, ymm1, ymm7
    vunpcklps    ymm6, ymm2, ymm3
    vunpckhps    ymm2, ymm2, ymm3
    vunpcklps    ymm7, ymm4, ymm5
    vunpckhps    ymm3, ymm4, ymm5
    vaddps       ymm2, ymm2, ymm6
    vaddps       ymm3, ymm3, ymm7
    vunpcklpd    ymm4, ymm0, ymm1
    vunpckhpd    ymm0, ymm0, ymm1
    vunpcklpd    ymm5, ymm2, ymm3
    vunpckhpd    ymm1, ymm2, ymm3
    vsubps       ymm0, ymm4, ymm0
    vsubps       ymm1, ymm5, ymm1
    vperm2f128   ymm2, ymm0, ymm1, 020h
    vperm2f128   ymm3, ymm0, ymm1, 031h
    vaddps       ymm0, ymm2, ymm3
    vcmpps       ymm1, ymm0, YMMWORD PTR [maxmin_avx], 6
    vcmpps       ymm2, ymm0, YMMWORD PTR [32+maxmin_avx], 1
    vmulps       ymm0, ymm0, ymm14
    vextractf128 xmm3, ymm1, 01h
    vextractf128 xmm4, ymm2, 01h
    vpackssdw    xmm5, xmm1, xmm2
    vpackssdw    xmm3, xmm3, xmm4
    vcvtps2dq    ymm0, ymm0
    vpaddw       xmm5, xmm5, xmm3
    vpaddw       xmm15, xmm15, xmm5
    vxorps       ymm0, ymm0, ymm1
    vmovups      YMMWORD PTR [r9], ymm0
    add          r9, 32
    dec          ecx
    jnz          L_1_48
    mov          ecx, 4
ALIGN 16
L_1_125:
    vmovups      ymm8, YMMWORD PTR [r10]
    vmovups      ymm9, YMMWORD PTR [r10 + 32]
    vmovups      ymm10, YMMWORD PTR [r10 + rax]
    vmovups      ymm11, YMMWORD PTR [r10 + rax + 32]
    vmulps       ymm0, ymm8, YMMWORD PTR [rdx]
    vmulps       ymm1, ymm9, YMMWORD PTR [rdx + 32]
    vmulps       ymm2, ymm8, YMMWORD PTR [r8]
    vmulps       ymm3, ymm9, YMMWORD PTR [r8 + 32]
    vmulps       ymm4, ymm10, YMMWORD PTR [rdx - 64]
    vmulps       ymm5, ymm11, YMMWORD PTR [rdx - 32]
    vmulps       ymm6, ymm10, YMMWORD PTR [r8 - 64]
    vmulps       ymm7, ymm11, YMMWORD PTR [r8 - 32]
    vaddps       ymm8, ymm0, ymm1
    vaddps       ymm0, ymm2, ymm3
    vaddps       ymm9, ymm4, ymm5
    vaddps       ymm1, ymm6, ymm7
    lea          r10, [r10 + rax*2]
    sub          rdx, rax
    sub          r8, rax
    vmovups      ymm10, YMMWORD PTR [r10]
    vmovups      ymm11, YMMWORD PTR [r10 + 32]
    vmovups      ymm12, YMMWORD PTR [r10 + rax]
    vmovups      ymm13, YMMWORD PTR [r10 + rax + 32]
    vmulps       ymm2, ymm10, YMMWORD PTR [rdx]
    vmulps       ymm3, ymm11, YMMWORD PTR [rdx + 32]
    vmulps       ymm4, ymm10, YMMWORD PTR [r8]
    vmulps       ymm5, ymm11, YMMWORD PTR [r8 + 32]
    vmulps       ymm6, ymm12, YMMWORD PTR [rdx - 64]
    vmulps       ymm10, ymm13, YMMWORD PTR [rdx - 32]
    vmulps       ymm7, ymm12, YMMWORD PTR [r8 - 64]
    vmulps       ymm11, ymm13, YMMWORD PTR [r8 - 32]
    vaddps       ymm2, ymm2, ymm3
    vaddps       ymm3, ymm4, ymm5
    vaddps       ymm4, ymm10, ymm6
    vaddps       ymm5, ymm11, ymm7
    lea          r10, [r10 + rax*2]
    sub          rdx, rax
    sub          r8, rax
    vunpcklps    ymm6, ymm8, ymm0
    vunpckhps    ymm0, ymm8, ymm0
    vunpcklps    ymm7, ymm9, ymm1
    vunpckhps    ymm1, ymm9, ymm1
    vaddps       ymm0, ymm0, ymm6
    vaddps       ymm1, ymm1, ymm7
    vunpcklps    ymm6, ymm2, ymm3
    vunpckhps    ymm2, ymm2, ymm3
    vunpcklps    ymm7, ymm4, ymm5
    vunpckhps    ymm3, ymm4, ymm5
    vaddps       ymm2, ymm2, ymm6
    vaddps       ymm3, ymm3, ymm7
    vunpcklpd    ymm4, ymm0, ymm1
    vunpckhpd    ymm0, ymm0, ymm1
    vunpcklpd    ymm5, ymm2, ymm3
    vunpckhpd    ymm1, ymm2, ymm3
    vaddps       ymm0, ymm4, ymm0
    vaddps       ymm1, ymm5, ymm1
    vperm2f128   ymm2, ymm0, ymm1, 020h
    vperm2f128   ymm3, ymm0, ymm1, 031h
    vaddps       ymm0, ymm2, ymm3
    vcmpps       ymm1, ymm0, YMMWORD PTR [maxmin_avx], 6
    vcmpps       ymm2, ymm0, YMMWORD PTR [32+maxmin_avx], 1
    vmulps       ymm0, ymm0, ymm14
    vextractf128 xmm3, ymm1, 01h
    vextractf128 xmm4, ymm2, 01h
    vpackssdw    xmm5, xmm1, xmm2
    vpackssdw    xmm3, xmm3, xmm4
    vcvtps2dq    ymm0, ymm0
    vpaddw       xmm5, xmm5, xmm3
    vpaddw       xmm15, xmm15, xmm5
    vxorps       ymm0, ymm0, ymm1
    vmovups      YMMWORD PTR [r9], ymm0
    add          r9, 32
    dec          ecx
    jnz          L_1_125
    vzeroupper
    pxor         xmm1, xmm1
    psubw        xmm1, xmm15
    pshufd       xmm0, xmm1, 04Eh
    paddw        xmm0, xmm1
    pshuflw      xmm1, xmm0, 04Eh
    paddw        xmm0, xmm1
    pshuflw      xmm1, xmm0, 011h
    paddw        xmm0, xmm1
    movd         eax, xmm0
    and          eax, 07Fh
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
INT123_synth_1to1_s32_s_avx_asm ENDP
END
