import re, subprocess, pathlib, tempfile, shutil, atexit
root=pathlib.Path(__file__).resolve().parents[2]
work=pathlib.Path(tempfile.mkdtemp(prefix='mpg123-masm-verify-'))
atexit.register(shutil.rmtree,work,ignore_errors=True)
# Convert final MASM source to equivalent GNU Intel syntax for independent assembly and runtime verification.
# Retain the actual prologue/epilogue edits; emit SEH directives for COFF output.
for p in sorted((root/'asm').glob('*.asm')):
    raw=p.read_text(); constants=re.findall(r'^(\w+) LABEL DWORD$',raw,re.M)
    symbol=re.search(r'^PUBLIC (\w+)$',raw,re.M)[1]
    for coff in (True,False):
        out=['.intel_syntax noprefix']
        for line in raw.splitlines():
            x=line.split(';')[0].strip()
            if not x or x.startswith('OPTION ') or x=='END' or x=='MPGCONST ENDS': continue
            if x.startswith('MPGCONST SEGMENT'): x='.section .rdata,"dr"' if coff else '.section .rodata'
            elif x=='.code': x='.text'
            elif x.startswith('ALIGN '): x='.balign '+x[6:]
            elif x.endswith(' LABEL DWORD'): x=x.split()[0]+':'
            elif x.startswith('PUBLIC '): x='.globl '+x[7:]
            elif x.endswith(' PROC FRAME'): x=(f'.seh_proc {symbol}\n' if coff else '')+symbol+':'
            elif x.endswith(' ENDP'): x='.seh_endproc' if coff else ''
            elif x.startswith('.pushreg '): x='.seh_pushreg '+x[9:] if coff else ''
            elif x.startswith('.allocstack '): x='.seh_stackalloc '+x[12:] if coff else ''
            elif x.startswith('.savexmm128 '): x='.seh_savexmm '+x[12:] if coff else ''
            elif x=='.endprolog': x='.seh_endprologue' if coff else ''
            elif x.startswith('DD '): x='.long '+x[3:]
            else:
                for c in constants: x=re.sub(r'\[([^\]]*\b'+c+r'\b[^\]]*)\]',r'[rip + \1]',x)
            x=re.sub(r'\b([0-9][0-9A-Fa-f]*)h\b',r'0x\1',x)
            if not coff: x=re.sub(r'\b'+symbol+r'\b','new_'+symbol,x)
            if x: out.append(x)
        if not coff: out.append('.section .note.GNU-stack,"",@progbits')
        src=work/(p.stem+('.coff.s' if coff else '.elf.s'));src.write_text('\n'.join(out)+'\n')
        obj=work/(p.stem+('.obj' if coff else '.o'))
        subprocess.run(['clang',*(['-target','x86_64-pc-windows-msvc'] if coff else []),'-c',str(src),'-o',str(obj)],check=True)
    # Original Windows ABI assembly in an ELF container so it can be called from Linux.
    orig=root/'src/libmpg123'/(p.stem+'.S')
    src=work/(p.stem+'.orig.s')
    original=subprocess.check_output(['clang','-target','x86_64-pc-windows-msvc','-E','-P','-x','assembler-with-cpp','-I'+str(root/'windows'),'-I'+str(root/'src'),'-DOPT_MULTI','-DOPT_X86_64','-DOPT_AVX','-DOPT_GENERIC','-DOPT_GENERIC_DITHER',str(orig)],text=True)
    src.write_text(original+'\n.section .note.GNU-stack,"",@progbits\n')
    subprocess.run(['clang','-c',str(src),'-o',str(work/(p.stem+'.orig.o'))],check=True)
    print(p.name,'final Intel translation assembled with COFF unwind metadata and ELF')

subprocess.run(['gcc','-O2','-Wall','-Wextra','-o',str(work/'equivalence'),str(root/'windows/tests/asm_equivalence.c'),*[str(p) for p in sorted(work.glob('*.o'))]],check=True)
subprocess.run([str(work/'equivalence')],check=True)
