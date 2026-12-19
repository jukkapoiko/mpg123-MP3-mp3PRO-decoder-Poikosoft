/*
 libmpg123 mp3PRO Copyright(c) Jukka Poikolainen & Poikosoft
*/
/*
 * Exact Float64 mp3PRO kernels. Included only by mp3pro_render.cpp.
 * No SIMD operation crosses independent sample/band accumulators; every
 * reduction preserves the scalar summation order. No FMA contraction.
 */
#ifndef POIKO_MP3PRO_RENDER_SIMD_H
#define POIKO_MP3PRO_RENDER_SIMD_H

#if PRO_SIMD_X86
#include <immintrin.h>
#if defined(_MSC_VER) && !defined(__clang__)
#define PRO_SSE2 __declspec(noinline)
#define PRO_AVX __declspec(noinline)
#define PRO_SSE2_INLINE __forceinline
#define PRO_AVX_INLINE __forceinline
#pragma fp_contract(off)
#else
#define PRO_SSE2 __attribute__((target("sse2,no-avx,no-fma"), noinline))
#define PRO_AVX __attribute__((target("avx,no-avx2,no-fma"), noinline))
#define PRO_SSE2_INLINE __attribute__((target("sse2,no-avx,no-fma"), always_inline)) inline
#define PRO_AVX_INLINE __attribute__((target("avx,no-avx2,no-fma"), always_inline)) inline
#endif
#endif

/* Static immutable bit-reversal swap pairs; no run-time shared tables. */
static const unsigned char swaps64[][2] = {
	{1,32}, {2,16}, {3,48}, {4,8}, {5,40}, {6,24}, {7,56}, {9,36},
	{10,20}, {11,52}, {13,44}, {14,28}, {15,60}, {17,34}, {19,50}, {21,42},
	{22,26}, {23,58}, {25,38}, {27,54}, {29,46}, {31,62}, {35,49}, {37,41},
	{39,57}, {43,53}, {47,61}, {55,59},
};
static const unsigned char swaps128[][2] = {
	{1,64}, {2,32}, {3,96}, {4,16}, {5,80}, {6,48}, {7,112}, {9,72},
	{10,40}, {11,104}, {12,24}, {13,88}, {14,56}, {15,120}, {17,68}, {18,36},
	{19,100}, {21,84}, {22,52}, {23,116}, {25,76}, {26,44}, {27,108}, {29,92},
	{30,60}, {31,124}, {33,66}, {35,98}, {37,82}, {38,50}, {39,114}, {41,74},
	{43,106}, {45,90}, {46,58}, {47,122}, {49,70}, {51,102}, {53,86}, {55,118},
	{57,78}, {59,110}, {61,94}, {63,126}, {67,97}, {69,81}, {71,113}, {75,105},
	{77,89}, {79,121}, {83,101}, {87,117}, {91,109}, {95,125}, {103,115}, {111,123},
};

static inline void fft_reorder(complex64 *x, int n) {
	const unsigned char (*pairs)[2] = n == 64 ? swaps64 : swaps128;
	const size_t count = n == 64 ? sizeof(swaps64)/sizeof(swaps64[0]) : sizeof(swaps128)/sizeof(swaps128[0]);
	for(size_t i = 0; i < count; ++i) {
		complex64 t = x[pairs[i][0]];
		x[pairs[i][0]] = x[pairs[i][1]];
		x[pairs[i][1]] = t;
	}
}

static void fft_scalar(const pro_render *r, complex64 *x, int n) {
	fft_reorder(x, n);
	for(int len = 2; len <= n; len *= 2) {
		const int half = len / 2;
		const complex64 *tw = r->twiddle + half - 1;
		for(int i = 0; i < n; i += len)
			for(int j = 0; j < half; ++j) {
				complex64 a = x[i+j], b = mul(x[i+j+half], tw[j]);
				x[i+j] = add(a, b);
				x[i+j+half] = sub(a, b);
			}
	}
}

static void window_analysis_scalar(const pro_render *r, const double *h, complex64 *x) {
	for(int n = 0; n < 64; ++n) {
		double v = 0;
		for(int j = 0; j < 5; ++j)
			v += h[n+64*j] * r->analysis_window[j][n];
		x[n] = scale(r->analysis_pre[n], v);
	}
}

static void rotate_scalar(const complex64 *x, const complex64 *p, complex64 *out, int n, int twice) {
	if(twice)
		for(int k = 0; k < n; ++k)
			out[k] = scale(mul(x[k], p[k]), 2.0);
	else
		for(int k = 0; k < n; ++k)
			out[k] = mul(x[k], p[k]);
}

static void post_scalar(const complex64 *x, const complex64 *p, double *out) {
	for(int k = 0; k < 128; ++k)
		out[k] = mul(x[k], p[k]).r / 64;
}

static void window_synthesis_scalar(const double *h, double *out, int stride) {
	for(int m = 0; m < 64; ++m) {
		double v = 0;
		for(int j = 0; j < 5; ++j) {
			v += h[256*j+m] * pro_qmf_window[128*j+m];
			v += h[256*j+192+m] * pro_qmf_window[128*j+64+m];
		}
		out[m*stride] = v / 32768.0;
	}
}

static void bands_energy_scalar(const complex64 gen[24][64], double *C, int kx, int k2, int l, int u) {
	for(int k = kx; k < k2; ++k) {
		for(int t = l; t < u; ++t)
			C[k] += norm64(gen[t][k]);
		C[k] /= u-l;
	}
}

static void bands_gain_scalar(const double *E, const double *Q, const double *C,
	double *G, double *N, int kx, int k2, int trans) {
	for(int k = kx; k < k2; ++k) {
		N[k] = sqrt(E[k] * Q[k] / (1 + Q[k]));
		G[k] = sqrt(E[k] / ((1 + C[k]) * (trans ? 1 : 1 + Q[k])));
	}
}

/* Noise index advances in scalar band order, including on transient slots.
 * The interpolation and every product/add keep their original ordering. */
static void bands_mix_scalar(const complex64 *gen, complex64 *z, const double *G, const double *N,
	const double *old_gain, const double *old_noise, int kx, int k2, int trans,
	int smooth, double sm, int *phase) {
	for(int k = kx; k < k2; ++k) {
		double gain = G[k], noise = trans ? 0 : N[k];
		if(smooth) {
			gain += (old_gain[k] - gain) * sm;
			noise += (old_noise[k] - noise) * sm;
		}
		int ix = *phase = (*phase + 1) & 511;
		z[k] = add(scale(gen[k], gain), { noise * pro_noise_table[ix][0], noise * pro_noise_table[ix][1] });
	}
}

static inline void predictor_solve(complex64 p01, complex64 p02, complex64 p12, double p11, double p22, complex64 *a, complex64 *b) {
	double det = p11 * p22 - norm64(p12) / (1 + 1e-6);

	*a = {};
	*b = {};
	if (det > 0)
		*b = scale(sub(mul(p01, p12), scale(p02, p11)), 1 / det);
	if (p11 > 0)
		*a = scale(add(p01, mul(*b, conj64(p12))), -1 / p11);
	if (!isfinite(norm64(*a)) || !isfinite(norm64(*b)) || norm64(*a) >= 16 || norm64(*b) >= 16) {
		*a = {};
		*b = {};
	}
}

static void predictor_scalar(complex64 x[26][32], int k, int start, complex64 *a, complex64 *b) {
	complex64 p01 = {}, p02 = {}, p12 = {};
	double p11 = 0, p22 = 0;

	for (int t = start; t < 26; ++t) {
		complex64 x0 = x[t][k], x1 = x[t - 1][k], x2 = x[t - 2][k];

		p01 = add(p01, mul(x0, conj64(x1)));
		p02 = add(p02, mul(x0, conj64(x2)));
		p12 = add(p12, mul(x1, conj64(x2)));
		p11 += norm64(x1);
		p22 += norm64(x2);
	}

	predictor_solve(p01,p02,p12,p11,p22,a,b);
}

#if PRO_SIMD_X86
static PRO_SSE2_INLINE __m128d cmul128(__m128d a, __m128d b) {
	__m128d p = _mm_mul_pd(_mm_unpacklo_pd(a,a), b);
	__m128d q = _mm_mul_pd(_mm_unpackhi_pd(a,a), _mm_shuffle_pd(b,b,1));
	__m128d d = _mm_sub_pd(p,q), s = _mm_add_pd(p,q);
	return _mm_unpacklo_pd(d, _mm_unpackhi_pd(s,s));
}

static PRO_AVX_INLINE __m256d cmul256(__m256d a, __m256d b) {
	__m256d p = _mm256_mul_pd(_mm256_movedup_pd(a), b);
	__m256d q = _mm256_mul_pd(_mm256_permute_pd(a,15), _mm256_permute_pd(b,5));
	return _mm256_addsub_pd(p,q);
}

/* LPC covariance: parallel complex products, sequential time accumulation. */
static PRO_AVX void predictor_avx(complex64 x[26][32], int k, int start, complex64 *a, complex64 *b) {
	__m256d p0102 = _mm256_setzero_pd();
	__m128d p12 = _mm_setzero_pd();
	const __m128d sign = _mm_set_pd(-0.0,0.0);
	double p11 = 0, p22 = 0;
	for(int t = start; t < 26; ++t) {
		__m128d x0 = _mm_loadu_pd(&x[t][k].r);
		__m128d x1 = _mm_loadu_pd(&x[t-1][k].r), x2 = _mm_loadu_pd(&x[t-2][k].r);
		__m128d y1 = _mm_xor_pd(x1,sign), y2 = _mm_xor_pd(x2,sign);
		__m256d xx = _mm256_insertf128_pd(_mm256_castpd128_pd256(x0),x0,1);
		__m256d yy = _mm256_insertf128_pd(_mm256_castpd128_pd256(y1),y2,1);
		p0102 = _mm256_add_pd(p0102,cmul256(xx,yy));
		// AVX-encoded 128-bit add/sub avoids transition penalties.
		__m128d pr = _mm_mul_pd(_mm_unpacklo_pd(x1,x1),y2);
		__m128d pi = _mm_mul_pd(_mm_unpackhi_pd(x1,x1),_mm_shuffle_pd(y2,y2,1));
		p12 = _mm_add_pd(p12,_mm_addsub_pd(pr,pi));
		p11 += norm64(x[t-1][k]);
		p22 += norm64(x[t-2][k]);
	}
	complex64 v01,v02,v12;
	_mm_storeu_pd(&v01.r,_mm256_castpd256_pd128(p0102));
	_mm_storeu_pd(&v02.r,_mm256_extractf128_pd(p0102,1));
	_mm_storeu_pd(&v12.r,p12);
	predictor_solve(v01,v02,v12,p11,p22,a,b);
}

static PRO_AVX void fft_avx(const pro_render *r, complex64 *x, int n) {
	fft_reorder(x,n);
	// The first stage has one butterfly per group. Keep its scalar arithmetic.
	for(int i = 0; i < n; i += 2) {
		complex64 a = x[i], b = mul(x[i+1], r->twiddle[0]);
		x[i] = add(a,b); x[i+1] = sub(a,b);
	}
	for(int len = 4; len <= n; len *= 2) {
		const int half = len/2;
		const complex64 *tw = r->twiddle + half-1;
		for(int i = 0; i < n; i += len)
			for(int j = 0; j < half; j += 2) {
				__m256d a = _mm256_loadu_pd(&x[i+j].r);
				__m256d b = cmul256(_mm256_loadu_pd(&x[i+j+half].r), _mm256_loadu_pd(&tw[j].r));
				_mm256_storeu_pd(&x[i+j].r, _mm256_add_pd(a,b));
				_mm256_storeu_pd(&x[i+j+half].r, _mm256_sub_pd(a,b));
			}
	}
}

static PRO_SSE2 void window_analysis_sse2(const pro_render *r, const double *h, complex64 *x) {
	for(int n = 0; n < 64; n += 2) {
		__m128d v = _mm_setzero_pd();
		for(int j = 0; j < 5; ++j)
			v = _mm_add_pd(v, _mm_mul_pd(_mm_loadu_pd(h+n+64*j), _mm_loadu_pd(r->analysis_window[j]+n)));
		_mm_storeu_pd(&x[n].r, _mm_mul_pd(_mm_loadu_pd(&r->analysis_pre[n].r), _mm_unpacklo_pd(v,v)));
		_mm_storeu_pd(&x[n+1].r, _mm_mul_pd(_mm_loadu_pd(&r->analysis_pre[n+1].r), _mm_unpackhi_pd(v,v)));
	}
}

static PRO_AVX void window_analysis_avx(const pro_render *r, const double *h, complex64 *x) {
	for(int n = 0; n < 64; n += 4) {
		__m256d v = _mm256_setzero_pd();
		for(int j = 0; j < 5; ++j)
			v = _mm256_add_pd(v, _mm256_mul_pd(_mm256_loadu_pd(h+n+64*j), _mm256_loadu_pd(r->analysis_window[j]+n)));
		__m256d lo = _mm256_unpacklo_pd(v,v), hi = _mm256_unpackhi_pd(v,v);
		_mm256_storeu_pd(&x[n].r, _mm256_mul_pd(_mm256_loadu_pd(&r->analysis_pre[n].r), _mm256_permute2f128_pd(lo,hi,0x20)));
		_mm256_storeu_pd(&x[n+2].r, _mm256_mul_pd(_mm256_loadu_pd(&r->analysis_pre[n+2].r), _mm256_permute2f128_pd(lo,hi,0x31)));
	}
}

static PRO_SSE2 void rotate_sse2(const complex64 *x, const complex64 *p, complex64 *out, int n, int twice) {
	if(twice) {
		__m128d two = _mm_set1_pd(2.0);
		for(int k = 0; k < n; ++k)
			_mm_storeu_pd(&out[k].r, _mm_mul_pd(cmul128(_mm_loadu_pd(&x[k].r),_mm_loadu_pd(&p[k].r)),two));
	} else
		for(int k = 0; k < n; ++k)
			_mm_storeu_pd(&out[k].r, cmul128(_mm_loadu_pd(&x[k].r),_mm_loadu_pd(&p[k].r)));
}

static PRO_AVX void rotate_avx(const complex64 *x, const complex64 *p, complex64 *out, int n, int twice) {
	if(twice) {
		__m256d two = _mm256_set1_pd(2.0);
		for(int k = 0; k < n; k += 2)
			_mm256_storeu_pd(&out[k].r, _mm256_mul_pd(cmul256(_mm256_loadu_pd(&x[k].r),_mm256_loadu_pd(&p[k].r)),two));
	} else
		for(int k = 0; k < n; k += 2)
			_mm256_storeu_pd(&out[k].r, cmul256(_mm256_loadu_pd(&x[k].r),_mm256_loadu_pd(&p[k].r)));
}

static PRO_SSE2 void post_sse2(const complex64 *x, const complex64 *p, double *out) {
	const __m128d factor = _mm_set1_pd(1.0/64);
	for(int k = 0; k < 128; k += 2) {
		__m128d a = _mm_mul_pd(_mm_loadu_pd(&x[k].r),_mm_loadu_pd(&p[k].r));
		__m128d b = _mm_mul_pd(_mm_loadu_pd(&x[k+1].r),_mm_loadu_pd(&p[k+1].r));
		__m128d v = _mm_sub_pd(_mm_unpacklo_pd(a,b),_mm_unpackhi_pd(a,b));
		_mm_storeu_pd(out+k,_mm_mul_pd(v,factor));
	}
}

static PRO_AVX void post_avx(const complex64 *x, const complex64 *p, double *out) {
	const __m256d factor = _mm256_set1_pd(1.0/64);
	for(int k = 0; k < 128; k += 4) {
		__m256d a = _mm256_mul_pd(_mm256_loadu_pd(&x[k].r),_mm256_loadu_pd(&p[k].r));
		__m256d b = _mm256_mul_pd(_mm256_loadu_pd(&x[k+2].r),_mm256_loadu_pd(&p[k+2].r));
		__m256d d = _mm256_unpacklo_pd(a,b), e = _mm256_unpackhi_pd(a,b);
		__m256d v = _mm256_sub_pd(d,e);
		__m128d lo = _mm256_castpd256_pd128(v), hi = _mm256_extractf128_pd(v,1);
		__m256d ordered = _mm256_insertf128_pd(_mm256_castpd128_pd256(_mm_unpacklo_pd(lo,hi)),_mm_unpackhi_pd(lo,hi),1);
		_mm256_storeu_pd(out+k,_mm256_mul_pd(ordered,factor));
	}
}

static PRO_SSE2 void window_synthesis_sse2(const double *h, double *out, int stride) {
	const __m128d factor = _mm_set1_pd(1.0/32768);
	for(int m = 0; m < 64; m += 2) {
		__m128d v = _mm_setzero_pd();
		for(int j = 0; j < 5; ++j) {
			v = _mm_add_pd(v, _mm_mul_pd(_mm_loadu_pd(h+256*j+m),_mm_loadu_pd(pro_qmf_window+128*j+m)));
			v = _mm_add_pd(v, _mm_mul_pd(_mm_loadu_pd(h+256*j+192+m),_mm_loadu_pd(pro_qmf_window+128*j+64+m)));
		}
		v = _mm_mul_pd(v,factor);
		if(stride == 1) _mm_storeu_pd(out+m,v);
		else {
			_mm_store_sd(out+m*stride,v);
			_mm_storeh_pd(out+(m+1)*stride,v);
		}
	}
}

static PRO_AVX void window_synthesis_avx(const double *h, double *out, int stride) {
	const __m256d factor = _mm256_set1_pd(1.0/32768);
	for(int m = 0; m < 64; m += 4) {
		__m256d v = _mm256_setzero_pd();
		for(int j = 0; j < 5; ++j) {
			v = _mm256_add_pd(v, _mm256_mul_pd(_mm256_loadu_pd(h+256*j+m),_mm256_loadu_pd(pro_qmf_window+128*j+m)));
			v = _mm256_add_pd(v, _mm256_mul_pd(_mm256_loadu_pd(h+256*j+192+m),_mm256_loadu_pd(pro_qmf_window+128*j+64+m)));
		}
		v = _mm256_mul_pd(v,factor);
		if(stride == 1) _mm256_storeu_pd(out+m,v);
		else {
			__m128d lo = _mm256_castpd256_pd128(v), hi = _mm256_extractf128_pd(v,1);
			_mm_store_sd(out+m*stride,lo); _mm_storeh_pd(out+(m+1)*stride,lo);
			_mm_store_sd(out+(m+2)*stride,hi); _mm_storeh_pd(out+(m+3)*stride,hi);
		}
	}
}

static PRO_SSE2 void bands_energy_sse2(const complex64 gen[24][64], double *C, int kx, int k2, int l, int u) {
	int k = kx;
	const __m128d div = _mm_set1_pd((double)(u-l));
	for(; k+2 <= k2; k += 2) {
		__m128d sum = _mm_setzero_pd();
		for(int t = l; t < u; ++t) {
			__m128d a = _mm_loadu_pd(&gen[t][k].r), b = _mm_loadu_pd(&gen[t][k+1].r);
			a = _mm_mul_pd(a,a); b = _mm_mul_pd(b,b);
			sum = _mm_add_pd(sum, _mm_add_pd(_mm_unpacklo_pd(a,b),_mm_unpackhi_pd(a,b)));
		}
		_mm_storeu_pd(C+k,_mm_div_pd(sum,div));
	}
	bands_energy_scalar(gen,C,k,k2,l,u);
}

static PRO_AVX void bands_energy_avx(const complex64 gen[24][64], double *C, int kx, int k2, int l, int u) {
	int k = kx;
	const __m256d div = _mm256_set1_pd((double)(u-l));
	for(; k+4 <= k2; k += 4) {
		__m256d sum = _mm256_setzero_pd();
		for(int t = l; t < u; ++t) {
			__m256d a = _mm256_loadu_pd(&gen[t][k].r), b = _mm256_loadu_pd(&gen[t][k+2].r);
			a = _mm256_mul_pd(a,a); b = _mm256_mul_pd(b,b);
			// Lane layout 0,2,1,3; sum each band in the original time order.
			sum = _mm256_add_pd(sum,_mm256_hadd_pd(a,b));
		}
		sum = _mm256_div_pd(sum,div);
		__m128d lo = _mm256_castpd256_pd128(sum), hi = _mm256_extractf128_pd(sum,1);
		_mm_storeu_pd(C+k,_mm_unpacklo_pd(lo,hi)); _mm_storeu_pd(C+k+2,_mm_unpackhi_pd(lo,hi));
	}
	bands_energy_scalar(gen,C,k,k2,l,u);
}

static PRO_SSE2 void bands_gain_sse2(const double *E, const double *Q, const double *C,
	double *G, double *N, int kx, int k2, int trans) {
	int k = kx;
	const __m128d one = _mm_set1_pd(1.0);
	for(; k+2 <= k2; k += 2) {
		__m128d e = _mm_loadu_pd(E+k), q = _mm_loadu_pd(Q+k), c = _mm_loadu_pd(C+k), qp = _mm_add_pd(one,q);
		_mm_storeu_pd(N+k,_mm_sqrt_pd(_mm_div_pd(_mm_mul_pd(e,q),qp)));
		_mm_storeu_pd(G+k,_mm_sqrt_pd(_mm_div_pd(e,_mm_mul_pd(_mm_add_pd(one,c),trans?one:qp))));
	}
	bands_gain_scalar(E,Q,C,G,N,k,k2,trans);
}

static PRO_AVX void bands_gain_avx(const double *E, const double *Q, const double *C,
	double *G, double *N, int kx, int k2, int trans) {
	int k = kx;
	const __m256d one = _mm256_set1_pd(1.0);
	for(; k+4 <= k2; k += 4) {
		__m256d e = _mm256_loadu_pd(E+k), q = _mm256_loadu_pd(Q+k), c = _mm256_loadu_pd(C+k), qp = _mm256_add_pd(one,q);
		_mm256_storeu_pd(N+k,_mm256_sqrt_pd(_mm256_div_pd(_mm256_mul_pd(e,q),qp)));
		_mm256_storeu_pd(G+k,_mm256_sqrt_pd(_mm256_div_pd(e,_mm256_mul_pd(_mm256_add_pd(one,c),trans?one:qp))));
	}
	bands_gain_scalar(E,Q,C,G,N,k,k2,trans);
}

static PRO_SSE2 void bands_mix_sse2(const complex64 *gen, complex64 *z, const double *G, const double *N,
	const double *old_gain, const double *old_noise, int kx, int k2, int trans,
	int smooth, double sm, int *phase) {
	int k = kx;
	int ix = *phase;
	const __m128d smoothv = _mm_set1_pd(sm);
	for(; k+2 <= k2; k += 2) {
		__m128d g = _mm_loadu_pd(G+k), n = trans ? _mm_setzero_pd() : _mm_loadu_pd(N+k);
		if(smooth) {
			g = _mm_add_pd(g,_mm_mul_pd(_mm_sub_pd(_mm_loadu_pd(old_gain+k),g),smoothv));
			n = _mm_add_pd(n,_mm_mul_pd(_mm_sub_pd(_mm_loadu_pd(old_noise+k),n),smoothv));
		}
		int i0 = (ix+1)&511, i1 = (ix+2)&511;
		_mm_storeu_pd(&z[k].r,_mm_add_pd(_mm_mul_pd(_mm_loadu_pd(&gen[k].r),_mm_unpacklo_pd(g,g)),
			_mm_mul_pd(_mm_unpacklo_pd(n,n),_mm_loadu_pd(pro_noise_table[i0]))));
		_mm_storeu_pd(&z[k+1].r,_mm_add_pd(_mm_mul_pd(_mm_loadu_pd(&gen[k+1].r),_mm_unpackhi_pd(g,g)),
			_mm_mul_pd(_mm_unpackhi_pd(n,n),_mm_loadu_pd(pro_noise_table[i1]))));
		ix = i1;
	}
	*phase = ix;
	bands_mix_scalar(gen,z,G,N,old_gain,old_noise,k,k2,trans,smooth,sm,phase);
}

static PRO_AVX void bands_mix_avx(const complex64 *gen, complex64 *z, const double *G, const double *N,
	const double *old_gain, const double *old_noise, int kx, int k2, int trans,
	int smooth, double sm, int *phase) {
	int k = kx, ix = *phase;
	const __m256d smoothv = _mm256_set1_pd(sm);
	for(; k+4 <= k2; k += 4) {
		__m256d g = _mm256_loadu_pd(G+k), n = trans ? _mm256_setzero_pd() : _mm256_loadu_pd(N+k);
		if(smooth) {
			g = _mm256_add_pd(g,_mm256_mul_pd(_mm256_sub_pd(_mm256_loadu_pd(old_gain+k),g),smoothv));
			n = _mm256_add_pd(n,_mm256_mul_pd(_mm256_sub_pd(_mm256_loadu_pd(old_noise+k),n),smoothv));
		}
		__m256d gl = _mm256_unpacklo_pd(g,g), gh = _mm256_unpackhi_pd(g,g);
		__m256d nl = _mm256_unpacklo_pd(n,n), nh = _mm256_unpackhi_pd(n,n);
		__m256d g0 = _mm256_permute2f128_pd(gl,gh,0x20), g1 = _mm256_permute2f128_pd(gl,gh,0x31);
		__m256d n0 = _mm256_permute2f128_pd(nl,nh,0x20), n1 = _mm256_permute2f128_pd(nl,nh,0x31);
		int i0 = (ix+1)&511, i1 = (ix+2)&511, i2 = (ix+3)&511, i3 = (ix+4)&511;
		__m256d v0 = _mm256_insertf128_pd(_mm256_castpd128_pd256(_mm_loadu_pd(pro_noise_table[i0])),_mm_loadu_pd(pro_noise_table[i1]),1);
		__m256d v1 = _mm256_insertf128_pd(_mm256_castpd128_pd256(_mm_loadu_pd(pro_noise_table[i2])),_mm_loadu_pd(pro_noise_table[i3]),1);
		_mm256_storeu_pd(&z[k].r,_mm256_add_pd(_mm256_mul_pd(_mm256_loadu_pd(&gen[k].r),g0),_mm256_mul_pd(n0,v0)));
		_mm256_storeu_pd(&z[k+2].r,_mm256_add_pd(_mm256_mul_pd(_mm256_loadu_pd(&gen[k+2].r),g1),_mm256_mul_pd(n1,v1)));
		ix = i3;
	}
	*phase = ix;
	bands_mix_scalar(gen,z,G,N,old_gain,old_noise,k,k2,trans,smooth,sm,phase);
}
#endif

static void pro_bind_simd(pro_render *r, int tier) {
	static const pro_simd_dispatch profiles[] = {
		{ fft_scalar, predictor_scalar, window_analysis_scalar, rotate_scalar, post_scalar, window_synthesis_scalar,
		  bands_energy_scalar, bands_gain_scalar, bands_mix_scalar },
#if PRO_SIMD_X86
		// Scalar FFT and LPC are faster than explicit SSE2 on the measured host.
		{ fft_scalar, predictor_scalar, window_analysis_sse2, rotate_sse2, post_sse2, window_synthesis_sse2,
		  bands_energy_sse2, bands_gain_sse2, bands_mix_sse2 },
		{ fft_avx, predictor_avx, window_analysis_avx, rotate_avx, post_avx, window_synthesis_avx,
		  bands_energy_avx, bands_gain_avx, bands_mix_avx },
		// Native FMA could change the last bit. Reuse measured non-fused kernels.
		{ fft_avx, predictor_avx, window_analysis_avx, rotate_avx, post_avx, window_synthesis_avx,
		  bands_energy_avx, bands_gain_avx, bands_mix_avx },
#endif
	};
	if((unsigned int)tier >= sizeof(profiles)/sizeof(profiles[0]))
		tier = PRO_SIMD_SCALAR;
	r->simd = profiles[tier];
}
#endif
