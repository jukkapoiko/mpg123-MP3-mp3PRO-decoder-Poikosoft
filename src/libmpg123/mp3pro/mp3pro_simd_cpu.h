/*
 libmpg123 mp3PRO Copyright(c) Jukka Poikolainen & Poikosoft
*/
#ifndef POIKO_MP3PRO_SIMD_CPU_H
#define POIKO_MP3PRO_SIMD_CPU_H

enum { PRO_SIMD_SCALAR, PRO_SIMD_SSE2, PRO_SIMD_AVX, PRO_SIMD_AVX_FMA3 };

#if (defined(_M_IX86) || defined(_M_X64) || defined(__i386__) || defined(__x86_64__)) && (defined(_MSC_VER) || defined(__GNUC__) || defined(__clang__))
#define PRO_SIMD_X86 1
#if defined(_MSC_VER)
#include <intrin.h>
#else
#include <cpuid.h>
#endif
#else
#define PRO_SIMD_X86 0
#endif

/* Only execute XGETBV after OSXSAVE has been established. AVX/FMA3
 * requires AVX and FMA, not AVX2. Each handle detects once on enable. */
static inline int pro_simd_detect(void) {
#if PRO_SIMD_X86
	unsigned int ecx, edx;
#if defined(_MSC_VER)
	int r[4];
	__cpuid(r, 0);
	if(r[0] < 1)
		return PRO_SIMD_SCALAR;
	__cpuid(r, 1);
	ecx = (unsigned int)r[2];
	edx = (unsigned int)r[3];
#else
	unsigned int eax, ebx;
	if(!__get_cpuid(1, &eax, &ebx, &ecx, &edx))
		return PRO_SIMD_SCALAR;
#endif
	if(!(edx & (1u << 26)))
		return PRO_SIMD_SCALAR;
	if((ecx & ((1u << 27) | (1u << 28))) == ((1u << 27) | (1u << 28))) {
		unsigned int xcr0;
#if defined(_MSC_VER)
		xcr0 = (unsigned int)_xgetbv(0);
#else
		unsigned int hi;
		__asm__ volatile ("xgetbv" : "=a"(xcr0), "=d"(hi) : "c"(0));
#endif
		if((xcr0 & 6u) == 6u)
			return ecx & (1u << 12) ? PRO_SIMD_AVX_FMA3 : PRO_SIMD_AVX;
	}
	return PRO_SIMD_SSE2;
#else
	return PRO_SIMD_SCALAR;
#endif
}
#endif
