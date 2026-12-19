; mpg123 project, LGPL 2.1; see COPYING and AUTHORS.
; Native MASM translation of src/libmpg123/getcpuflags_x86_64.S
OPTION CASEMAP:NONE

.code
ALIGN 4
PUBLIC INT123_getcpuflags
INT123_getcpuflags PROC FRAME
    push         rbp
    .pushreg rbp
    mov          rbp, rsp
    push         rbx
    .pushreg rbx
    push         rdi
    .pushreg rdi
    .endprolog
    mov          rdi, rcx
    mov          DWORD PTR [rdi + 12], 0
    mov          DWORD PTR [rdi + 16], 0
    mov          eax, 080000000h
    cpuid
    cmp          eax, 080000001h
    jb           L_1_18
    mov          eax, 080000001h
    cpuid
    mov          DWORD PTR [rdi + 12], edx
L_1_18:
    mov          eax, 000000001h
    cpuid
    mov          DWORD PTR [rdi], eax
    mov          DWORD PTR [rdi + 4], ecx
    mov          DWORD PTR [rdi + 8], edx
    test         ecx, 004000000h
    jz           L_2_32
    test         ecx, 008000000h
    jz           L_2_32
    xor          ecx, ecx
    xgetbv
    mov          DWORD PTR [rdi + 16], eax
    mov          eax, DWORD PTR [rdi]
L_2_32:
    pop          rdi
    pop          rbx
    ; RSP already restored by preceding pops
    pop          rbp
    ret
INT123_getcpuflags ENDP
END
