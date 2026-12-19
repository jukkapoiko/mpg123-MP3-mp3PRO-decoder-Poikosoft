/*
 libmpg123 mp3PRO Copyright(c) Jukka Poikolainen & Poikosoft
*/
// Float64 spectral band reconstruction and QMF filterbanks.
#include "mp3pro_render.h"

#if MPG123_ENABLE_MP3PRO
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "mp3pro_float_tables.h"
#include "mp3pro_simd_cpu.h"
#if defined(__clang__)
#pragma clang fp contract(off)
#elif defined(_MSC_VER)
#pragma fp_contract(off)
#endif

static const double pi = 3.1415926535897932384626433832795;

struct complex64 {
	double r, i;
};

static inline complex64 add(complex64 a, complex64 b) {
	return { a.r + b.r, a.i + b.i };
}

static inline complex64 sub(complex64 a, complex64 b) {
	return { a.r - b.r, a.i - b.i };
}

static inline complex64 mul(complex64 a, complex64 b) {
	return { a.r * b.r - a.i * b.i,
	         a.r * b.i + a.i * b.r };
}

static inline complex64 scale(complex64 a, double s) {
	return { a.r * s, a.i * s };
}

static inline complex64 conj64(complex64 a) {
	return { a.r, -a.i };
}

static inline double norm64(complex64 a) {
	return a.r * a.r + a.i * a.i;
}

static inline complex64 phase64(double p) {
	return { cos(p), sin(p) };
}

struct patch64 {
	int dst, src, count;
};

struct channel64 {
	double analysis[320], synthesis[1280];
	complex64 history[8][32], overlap[8][64], look[6][64];
	complex64 old_a0[64], old_a1[64];
	double old_gain[64], old_noise[64], bw;
	int noise, invf, previous, smoothing, carry, end, wave, off, look_valid;
	int patch_field, old_src[64];
};

// Modified by Jukka Poikolainen / Poikosoft | https://www.poikosoft.com
struct pro_render;
struct pro_simd_dispatch {
	void (*fft)(const pro_render *, complex64 *, int);
	void (*predictor)(complex64 [26][32], int, int, complex64 *, complex64 *);
	void (*analysis_window)(const pro_render *, const double *, complex64 *);
	void (*rotate)(const complex64 *, const complex64 *, complex64 *, int, int);
	void (*post)(const complex64 *, const complex64 *, double *);
	void (*synthesis_window)(const double *, double *, int);
	void (*energy)(const complex64 [24][64], double *, int, int, int, int);
	void (*gain)(const double *, const double *, const double *, double *, double *, int, int, int);
	void (*mix)(const complex64 *, complex64 *, const double *, const double *,
		const double *, const double *, int, int, int, int, double, int *);
};

struct pro_render {
	pro_header hdr;
	channel64 channel[2];
	patch64 patches[7];
	int np, limiter[17], nl, rebuild, old_kx;
	complex64 twiddle[128], analysis_pre[64], analysis_post[32], synthesis_pre[64], synthesis_post[128];
	pro_packet last_packet;
	pro_quantized last_quant;
	int have_last;
	pro_simd_dispatch simd;
	double analysis_window[5][64];
	double rising[6], falling[6];
};

#include "mp3pro_simd_dispatch.h"

// Analyze 32 normalized PCM samples into complex subbands at the core rate.
static void analysis_slot(const pro_render *r, channel64 *c, const float *in, int stride, complex64 out[32]) {
	memmove(c->analysis + 32, c->analysis, 288 * sizeof(double));
	for(int n = 0; n < 32; ++n)
		c->analysis[n] = (double)in[(31 - n) * stride] * 32768.0;

	complex64 x[64];
	r->simd.analysis_window(r, c->analysis, x);
	r->simd.fft(r, x, 64);
	r->simd.rotate(x, r->analysis_post, out, 32, 1);
}

// Synthesize 64 normalized PCM samples from the reconstructed subbands.
static void synthesis_slot(const pro_render *r, channel64 *c, const complex64 z[64], double *out, int stride) {
	complex64 x[128] = {};

	r->simd.rotate(z, r->synthesis_pre, x, 64, 0);
	r->simd.fft(r, x, 128);
	memmove(c->synthesis + 128, c->synthesis, 1152 * sizeof(double));
	r->simd.post(x, r->synthesis_post, c->synthesis);
	r->simd.synthesis_window(c->synthesis, out, stride);
}

static int valid(const pro_header *h) {
	if (!h || !h->valid || h->lc || h->channels < 1 || h->channels > 2 || (h->rate != 16000 && h->rate != 22050 &&
		h->rate != 24000 && h->rate != 32000 && h->rate != 44100 && h->rate != 48000) || h->nh < 1 || h->nh > 48 || h->nl < 1 ||
		h->nl > 32 || h->nq < 1 || h->nq > 16 || h->limiter_bands < 0 || h->limiter_bands > 3 || h->limiter_gains < 0 ||
		h->limiter_gains > 3)
		return 0;

	int lo = h->hi[0], hi = h->hi[h->nh];

	if (lo < 1 || lo > 32 || hi > 64 || hi <= lo || h->lo[0] != lo || h->noise[0] != lo || h->lo[h->nl] != hi ||
		h->noise[h->nq] != hi)
		return 0;
	for (int i = 0; i < h->nh; ++i)
		if (h->hi[i] >= h->hi[i + 1])
			return 0;
	for (int i = 0; i < h->nl; ++i)
		if (h->lo[i] >= h->lo[i + 1])
			return 0;
	for (int i = 0; i < h->nq; ++i)
		if (h->noise[i] >= h->noise[i + 1])
			return 0;
	return 1;
}

static int closest(const int *m, int n, int v, int up) {
	if (v <= m[0])
		return m[0];
	if (v >= m[n])
		return m[n];

	int i = 0;

	while (i < n && m[i] < v)
		++i;
	return up || m[i] == v ? m[i] : m[i - 1];
}

// Construct spectral patches with even source-to-target offsets.
static int build_patches(const pro_header *h, patch64 *patch, int extended = 0) {
	int m[65], n = pro_master_table(h, m);

	if (n < 1 || n > 64)
		return 0;

	int kx = h->hi[0], k0 = extended ? kx : m[0], k2 = h->hi[h->nh];
	int source = 1 + kx - k0, target = kx, count = 0;

	if (k0 < 5)
		return 0;

	int goal = closest(m, n, (int)floor(2048000.0 / h->rate + 0.5), 1);

	for (int guard = 0; target < k2 && guard < 16; ++guard) {
		int bands = goal - target;

		if (bands >= k0 - source) {
			int d = (target - source) & ~1;

			bands = closest(m, n, k0 + d, 0) - target;
		}

		int d = (bands + target - k0 + 1) & ~1;

		if (bands > 0) {
			int src = target - d;

			if (count >= 7 || src < 0 || src + bands > k0 || target + bands > k2)
				return 0;
			patch[count++] = { target, src, bands };
			target += bands;
		}
		source = 1;
		if (goal - target < 3)
			goal = k2;
	}
	if (target != k2 || !count)
		return 0;
	if (count > 1 && patch[count - 1].count < 3)
		--count;
	return count <= 6 ? count : 0;
}

static int limiter_table(const pro_header *h, int *out) {
	static const double f[4] = { 1, 1.2, 2, 3 };
	int n = (int)floor(log2((double)h->hi[h->nh] / h->hi[0]) * f[h->limiter_bands] + 0.5);

	if (n < 1)
		n = 1;
	if (n > 12)
		n = 12;
	if (n > h->nl)
		n = h->nl;

	int prev = 0, len = 1;

	out[0] = h->lo[0];
	for (int i = 0; i < n; ++i) {
		prev += (h->nl - prev) / (n - i);
		if (h->lo[prev] > out[len - 1])
			out[len++] = h->lo[prev];
	}
	return len;
}

int pro_render_initial_supported(const pro_packet *p) {
	if (!p)
		return 0;

	pro_header h = p->header;
	patch64 patches[7];

	h.lc = 0;
	if (!valid(&h) || !build_patches(&h, patches))
		return 0;
	for (int c = 0; c < h.channels; ++c)
		if (p->ch[c].field3 == 1 && !build_patches(&h, patches, 1))
			return 0;
	return 1;
}

int pro_render_reconfigure(pro_render *r, const pro_header *h) {
	if (!r || !valid(h))
		return 0;

	const pro_header *o = &r->hdr;

	if (o->valid && (o->rate != h->rate || o->channels != h->channels))
		return 0;

	int rebuild = !o->valid || o->start != h->start || o->stop != h->stop || o->xover != h->xover ||
		o->freq_scale != h->freq_scale || o->alter != h->alter || o->noise_bands != h->noise_bands;

	if (rebuild) {
		patch64 tmp[7];
		int np = build_patches(h, tmp);

		if (!np)
			return 0;
		memcpy(r->patches, tmp, np * sizeof(*tmp));
		r->np = np;
		r->nl = limiter_table(h, r->limiter);
		r->old_kx = o->valid ? o->hi[0] : 32;
		r->rebuild = 1;
		for (int c = 0; c < h->channels; ++c) {
			r->channel[c].noise = 0;
			r->channel[c].smoothing = 0;
		}
	} else if (o->limiter_bands != h->limiter_bands) {
		r->nl = limiter_table(h, r->limiter);
	}
	r->hdr = *h;
	return 1;
}

pro_render *pro_render_open_simd(const pro_header *h, int *memory_error, int tier) {
	if (!memory_error)
		return NULL;
	*memory_error = 0;
	if (!valid(h))
		return NULL;

	pro_render *r = (pro_render *)calloc(1, sizeof(*r));

	if (!r) {
		*memory_error = 1;
		return NULL;
	}
	pro_bind_simd(r, tier);
	complex64 tw[128];
	for(int i = 0; i < 128; ++i) {
		tw[i] = phase64(2 * pi * i / 128);
		r->synthesis_post[i] = phase64(pi * i / 128);
	}
	// Contiguous twiddles per stage for independent SIMD butterflies.
	for(int len = 2; len <= 128; len *= 2)
		for(int j = 0; j < len/2; ++j)
			r->twiddle[len/2-1+j] = tw[j*(128/len)];
	for(int j = 0; j < 5; ++j)
		for(int n = 0; n < 64; ++n)
			r->analysis_window[j][n] = pro_qmf_window[2*(n+64*j)];
	for(int i = 0; i < 6; ++i) {
		r->rising[i] = .5 - .5 * cos(pi * (i + .5) / 6);
		r->falling[i] = .5 + .5 * cos(pi * (i + .5) / 6);
	}
	for (int i = 0; i < 64; ++i) {
		r->analysis_pre[i] = phase64(pi * i / 64);
		r->synthesis_pre[i] = phase64(-pi * (i + 0.5) * 255 / 128);
	}
	for (int i = 0; i < 32; ++i)
		r->analysis_post[i] = phase64(-pi * (i + 0.5) / 128);
	if (!pro_render_reconfigure(r, h)) {
		free(r);
		return NULL;
	}
	return r;
}

pro_render *pro_render_open(const pro_header *h, int *memory_error) {
	return pro_render_open_simd(h, memory_error, pro_simd_detect());
}

void pro_render_close(pro_render *r) {
	free(r);
}

void pro_render_set_phase(pro_render *r, const uint16_t p[2]) {
	if (r && p)
		for (int c = 0; c < r->hdr.channels; ++c)
			r->channel[c].noise = p[c] & 511;
}


static void chirp(const pro_render *r, channel64 *c, int mode, int np, double *bw) {
	static const int key[6] = { 0, 5000, 6000, 6500, 7000, 7500 };
	static const double row[6][6] = {
		{ 0, .35, .7, .85, .95, .1 },
		{ 0, .35, .55, .75, .85, .2 },
		{ 0, .35, .6, .75, .85, .2 },
		{ 0, .35, .7, .8, .9, .2 },
		{ 0, .35, .7, .8, .9, .1 },
		{ 0, .75, .7, .85, .95, .1 }
	};
	int hz = r->hdr.hi[0] * r->hdr.rate / 128, j = 0;

	while (j < 5 && hz >= key[j + 1])
		++j;

	double target = row[j][mode ? mode + 1 : c->invf == 1 ? 1 : 0];

	c->bw = target < c->bw ? .75 * target + .25 * c->bw : .90625 * target + .09375 * c->bw;
	if (c->bw < .015625)
		c->bw = 0;
	if (c->bw > .99609375)
		c->bw = .99609375;
	c->invf = mode;
	for (int i = 0; i < np; ++i) {
		bw[i] = c->bw + (i && c->bw ? row[j][5] : 0);
		if (bw[i] > .99609375)
			bw[i] = .99609375;
	}
}

static int mid_noise(const pro_grid *g) {
	if (!g->cls)
		return g->n / 2;
	if (g->cls == 2)
		return g->pointer <= 1 ? (g->pointer ? g->n - 1 : 1) : g->pointer - 1;
	return g->pointer <= 1 ? g->n - 1 : g->n + 1 - g->pointer;
}

static int transient(const pro_grid *g) {
	if (g->cls == 2)
		return g->pointer > 1 ? g->pointer - 1 : -1;
	return (g->cls & 1) && g->pointer ? g->n + 1 - g->pointer : -1;
}

static int frame_valid(const pro_header *h, const pro_packet *p,
	const pro_quantized *q) {
	if (p->coupled && h->channels != 2)
		return 0;
	for (int c = 0; c < h->channels; ++c) {
		const pro_channel *s = &p->ch[c];
		const pro_grid *g = &s->grid;

		if (g->n < 1 || g->n > 4 || g->nq < 1 || g->nq > 2 ||
			g->cls < 0 || g->cls > 3 || g->pointer < 0 || g->pointer > g->n ||
			g->border[0] < 0 || g->border[0] > 3 ||
			g->border[g->n] < 9 || g->border[g->n] > 12 ||
			s->invf < 0 || s->invf > 3 || s->wave_count < 0 || s->wave_count > 4)
			return 0;
		if (g->nq == 2 && (mid_noise(g) < 1 || mid_noise(g) >= g->n))
			return 0;
		for (int e = 0; e < g->n; ++e) {
			if (g->border[e] >= g->border[e + 1] || g->res[e] < 0 || g->res[e] > 1)
				return 0;

			const int bands = g->res[e] ? h->nh : h->nl;

			for (int k = 0; k < bands; ++k)
				if (!(q->env[c][e][k] >= 0 && q->env[c][e][k] <= (h->amp ? 35 : 70)))
					return 0;
		}
		for (int e = 0; e < g->nq; ++e)
			for (int k = 0; k < h->nq; ++k)
				if (q->noise[c][e][k] < -256 || q->noise[c][e][k] > 256)
					return 0;
		for (int j = 0; j < s->wave_count; ++j) {
			const pro_wave_group *w = &s->wave[j];

			if (w->count < 1 || w->count > 4 || w->band < 0 || w->band > 64 - w->count ||
				w->mode < 1 || w->mode > 3 || w->flag < 0 || w->flag > 1)
				return 0;
			for (int k = 0; k < w->count; ++k)
				if (w->item[k].scale < 0 || w->item[k].scale > 31 ||
					w->item[k].magnitude_bits < 3 || w->item[k].magnitude_bits > 4)
					return 0;
		}
	}
	return 1;
}

static double energy(const pro_header *h, const pro_packet *p, const pro_quantized *q, int c, int e, int k) {
	double a = h->amp ? 1 : 2;
	double w = 64 * exp2(q->env[p->coupled ? 0 : c][e][k] / a);

	if (!p->coupled)
		return w;

	double b = exp2(q->env[1][e][k] / a - 12);

	return 2 * w * (c ? 1 : b) / (1 + b);
}

static double noise_ratio(const pro_packet *p, const pro_quantized *q, int c, int e, int k) {
	double v = q->noise[p->coupled ? 0 : c][e][k];

	if (!p->coupled) {
		if (v < 0)
			v = 0;
		if (v > 35)
			v = 35;
		return exp2(6 - v);
	}

	double b = q->noise[1][e][k];

	if (v < 0)
		v = 0;
	if (v > 35)
		v = 35;
	if (b < 0)
		b = 0;
	if (b > 35)
		b = 35;
	return exp2(5 - v) * (1 + exp2(c ? b - 12 : 12 - b));
}

static void apply_wave(const pro_channel *p, channel64 *c, complex64 z[24][64], int end) {
	if (!p->wave_count) {
		c->wave = 0;
		return;
	}

	complex64 original[18][64];

	// Each group mixes against the reconstructed QMF signal, not another group.
	if (p->wave_count > 1)
		memcpy(original, z, sizeof(original));
	for (int j = 0; j < p->wave_count; ++j) {
		const pro_wave_group *g = &p->wave[j];
		int a = g->mode & 2 ? 0 : 9, b = g->mode & 1 ? 18 : 9;
		double w = c->wave ? 1 : 0;

		double level[4];
		complex64 phase[4];
		for(int i = 0; i < g->count; ++i) {
			const pro_wave_item *v = &g->item[i];
			double lev = exp2((v->scale + 21.5) / 3.0) * exp2(4 - v->magnitude_bits);
			if(v->scale >= 29)
				lev *= 1 - .02 * (v->scale - 28);
			level[i] = lev;
			phase[i] = phase64((g->band + i + .5) * 63 * pi / 128);
		}

		for (int t = a; t < b; ++t) {
			// The falling ramp covers the last nine slots of the selected range.
			w += g->flag && t >= b - 9 ? -.1 : .1;
			if (w < 0)
				w = 0;
			if (w > 1)
				w = 1;
			for (int i = 0; i < g->count; ++i) {
				int k = g->band + i;

				if (k >= end)
					continue;

				const pro_wave_item *v = &g->item[i];
				complex64 base = p->wave_count > 1 ? original[t][k] : z[t][k];
				z[t][k] = add(scale(base, 1 - w), scale(phase[i], w * level[i] * v->sample[t]));
			}
		}
	}
	c->wave = p->wave_count != 0;
}

/* A rising crossover exposes previously reconstructed bands as core bands.
 * Clear the uncommitted overlap in BOTH the synthesis and prediction inputs.
 * Slots covered by the preceding envelope are already adjusted and retained.
 * The two preceding LPC history slots are cleared only in the changed bands. */
static void reset_crossover_history(const channel64 *c, int old_kx, int kx,
	complex64 z[24][64], complex64 low[26][32]) {
	const int old = c->off ? 32 : old_kx;

	if (kx > old) {
		const size_t bytes = (size_t)(kx - old) * sizeof(complex64);

		for (int t = 2 * c->end; t < 6; ++t) {
			memset(z[t] + old, 0, bytes);
			memset(low[t + 2] + old, 0, bytes);
		}
	}

	const int first = old < kx ? old : kx;
	const int last = old > kx ? old : kx;

	if (first < last) {
		const size_t bytes = (size_t)(last - first) * sizeof(complex64);

		for (int t = 0; t < 2; ++t)
			memset(low[t] + first, 0, bytes);
	}
}

static int render(pro_render *r, const pro_packet *p, const pro_quantized *q,
	const float *in, int ni, double *out, int no, int off) {
	if (!r || !in || !out)
		return -1;

	const pro_header *h = &r->hdr;
	int nc = h->channels, kx = h->hi[0], k2 = h->hi[h->nh];

	if (ni != 576 * nc || no < 1152 * nc || (!off && (!p || !q || !frame_valid(h, p, q))))
		return -1;
	for (int i = 0; i < ni; ++i)
		if (!isfinite(in[i]) || fabs(in[i]) > 8)
			return -1;

	// Validate both channels before advancing any filter history. Field 1
	// permits the HF predictor to use the core bands up to the crossover.
	patch64 extended[7];
	int extended_count = 0;

	if (!off && (p->ch[0].field3 == 1 || (nc == 2 && p->ch[1].field3 == 1))) {
		extended_count = build_patches(h, extended, 1);
		if (!extended_count)
			return -1;
	}

	for (int ci = 0; ci < nc; ++ci) {
		channel64 *c = &r->channel[ci];
		complex64 x[26][32], zz[26][64] = {};

		memcpy(x, c->history, sizeof(c->history));
		memcpy(zz, c->overlap, sizeof(c->overlap));
		// 8 history slots plus 18 new slots. z[0] starts six slots before
		// the newly analyzed data, with two additional LPC history slots.
		for (int t = 0; t < 18; ++t) {
			analysis_slot(r, c, in + t * 32 * nc + ci, nc, x[t + 8]);
			memcpy(zz[t + 8], x[t + 8], 32 * sizeof(complex64));
		}

		complex64 (*z)[64] = zz + 2;

		if (off) {
			// Preserve a previously committed envelope tail; pass the core
			// on the remaining slots, including the saved falling predictor.
			for (int t = 2 * c->end; t < 18; ++t) {
				memcpy(z[t], x[t + 2], 32 * sizeof(complex64));
				memset(z[t] + 32, 0, 32 * sizeof(complex64));
			}
			if (c->look_valid && !c->end)
				for (int t = 0; t < 6; ++t)
					for (int k = kx; k < 32; ++k)
						z[t][k] = c->look[t][k];
			c->off = 1;
			c->look_valid = 0;
			c->end = 0;
			c->wave = 0;
		} else {
			const pro_channel *s = &p->ch[ci];
			const pro_grid *g = &s->grid;
			int start = 2 * g->border[0], end = 2 * g->border[g->n], tra = transient(g);
			complex64 low[26][32];

			memcpy(low, x, sizeof(low));
			if (r->rebuild)
				reset_crossover_history(c, r->old_kx, kx, z, low);

			// Compute each source band's LPC coefficients once, then apply
			// patch-dependent chirp and six-slot predictor interpolation.
			complex64 a[32] = {}, b[32] = {}, gen[24][64] = {};
			int computed[32] = {}, new_src[64] = {};
			double bw[7] = {};

			const patch64 *patches = s->field3 == 1 ? extended : r->patches;
			int np = s->field3 == 1 ? extended_count : r->np;
			int patch_changed = r->rebuild || c->patch_field != (s->field3 == 1);

			memset(c->look, 0, sizeof(c->look));
			chirp(r, c, s->invf, np, bw);
			for (int j = 0; j < np; ++j)
				for (int k = 0; k < patches[j].count; ++k) {
					int src = patches[j].src + k, dst = patches[j].dst + k;

					new_src[dst] = src + 1;

					if (!computed[src]) {
						r->simd.predictor(low, src, start ? 4 : 2, &a[src], &b[src]);
						computed[src] = 1;
					}

					complex64 aa = scale(a[src], bw[j]), bb = scale(b[src], bw[j] * bw[j]);

					for (int t = start; t < 24; ++t) {
						complex64 base = low[t + 2][src];
						complex64 pred = add(mul(aa, low[t + 1][src]), mul(bb, low[t][src]));
						int i = t - start;
						double w = i < 6 ? r->rising[i] : 1;

						if (i < 6) {
							if (c->previous && !(c->off && start == 0)) {
								// Retain the previous spectral source during a patch-mode transition.
								int old_src = patch_changed ? c->old_src[dst] - 1 : src;
								complex64 old = {};

								if (old_src >= 0) {
									old = add(mul(c->old_a0[dst], low[t + 1][old_src]), mul(c->old_a1[dst], low[t][old_src]));
									if (patch_changed)
										base = low[t + 2][old_src];
								} else
									base = {};
								pred = add(scale(old, 1 - w), scale(pred, w));
							} else
								pred = scale(pred, w);
						}
						if (c->off && start == 0 && i < 6)
							base = dst < 32 ? x[t + 2][dst] : complex64{};
						gen[t][dst] = add(base, pred);
						if (t >= 18 && end == 18 && dst < 32) {
							double falling = r->falling[t - 18];

							c->look[t - 18][dst] = add(low[t + 2][src], scale(add(mul(aa, low[t + 1][src]), mul(bb, low[t][src])), falling));
						}
					}
					c->old_a0[dst] = aa;
					c->old_a1[dst] = bb;
				}
			c->look_valid = end == 18;
			c->patch_field = s->field3 == 1;
			memcpy(c->old_src, new_src, sizeof(new_src));

			// Estimate envelope energy, limit gains, then apply deterministic
			// noise and smoothing in the transmitted frequency-band layout.
			static const double caps[4] = { .7079457843841379, 1, 1.4125375446227544, 1e10 };
			static const double sm[4] = { .66666669, .36516383, .14699434, .0318305 };

			for (int e = 0; e < g->n; ++e) {
				int l = 2 * g->border[e], u = 2 * g->border[e + 1], nb = g->res[e] ? h->nh : h->nl;
				const int *tab = g->res[e] ? h->hi : h->lo;
				// Target energy, noise ratio, current energy, gain and noise amplitude.
				double E[64] = {}, Q[64] = {}, C[64] = {}, G[64] = {}, N[64] = {};
				int ne = g->nq == 2 && g->border[e] >= g->border[mid_noise(g)] ? 1 : 0;

				for (int k = 0; k < nb; ++k) {
					double v = energy(h, p, q, ci, e, k);

					for (int m = tab[k]; m < tab[k + 1]; ++m)
						E[m] = v;
				}
				for (int k = 0; k < h->nq; ++k) {
					double v = noise_ratio(p, q, ci, ne, k);

					for (int m = h->noise[k]; m < h->noise[k + 1]; ++m)
						Q[m] = v;
				}
				r->simd.energy(gen, C, kx, k2, l, u);
				if (!h->interpol)
					for (int k = 0; k < nb; ++k) {
						double sum = 0;

						for (int m = tab[k]; m < tab[k + 1]; ++m)
							sum += C[m];
						sum /= tab[k + 1] - tab[k];
						for (int m = tab[k]; m < tab[k + 1]; ++m)
							C[m] = sum;
					}

				int trans = e == tra || (e == 0 && c->carry);

				r->simd.gain(E, Q, C, G, N, kx, k2, trans);
				for (int j = 0; j < r->nl - 1; ++j) {
					int a0 = r->limiter[j], a1 = r->limiter[j + 1];
					double se = 0, sc = 0;

					for (int k = a0; k < a1; ++k) {
						se += E[k];
						sc += C[k];
					}

					double lim = caps[h->limiter_gains] * sqrt((se + 1e-12) / (sc + 1e-12));

					if (lim > 1e5)
						lim = 1e5;
					for (int k = a0; k < a1; ++k)
						if (G[k] > lim)
							G[k] = lim;
				}
				for(int t = l; t < u; ++t) {
					int i = t - l;
					int smooth = !h->smoothing && !trans && c->smoothing && i < 4;
					r->simd.mix(gen[t], z[t], G, N, c->old_gain, c->old_noise,
						kx, k2, trans, smooth, smooth ? sm[i] : 0, &c->noise);
					memset(z[t] + k2, 0, (64 - k2) * sizeof(complex64));
				}
				memcpy(c->old_gain, G, sizeof(G));
				memcpy(c->old_noise, N, sizeof(N));
				c->smoothing = 1;
			}
			apply_wave(s, c, z, k2);
			for (int t = 0; t < 18; ++t)
				memset(z[t] + k2, 0, (64 - k2) * sizeof(complex64));
			c->carry = tra == g->n;
			c->end = g->border[g->n] - 9;
			c->previous = 1;
			c->off = 0;
		}
		// Synthesize the committed 18 slots and carry the rest forward.
		for (int t = 0; t < 18; ++t)
			synthesis_slot(r, c, z[t], out + t * 64 * nc + ci, nc);
		memcpy(c->history, x + 18, sizeof(c->history));
		memcpy(c->overlap, zz + 18, sizeof(c->overlap));
	}
	r->rebuild = 0;
	return 1;
}

int pro_render_frame(int enabled, pro_render *r, const pro_packet *p, const pro_quantized *q, const float *in, int ni, double *out, int no) {
	if (!enabled)
		return 0;
	if (!r || !p || !q || memcmp(&p->header, &r->hdr, sizeof(r->hdr)) || p->lc_frame)
		return -1;

	int ret = render(r, p, q, in, ni, out, no, 0);

	if (ret == 1) {
		r->last_packet = *p;
		r->last_quant = *q;
		r->have_last = 1;
	}
	return ret;
}

int pro_render_off(pro_render *r, const float *in, int ni, double *out, int no) {
	return render(r, NULL, NULL, in, ni, out, no, 1);
}

int pro_render_conceal(pro_render *r, const float *in, int ni, double *out, int no) {
	if (!r || !r->have_last)
		return -1;

	pro_packet p = r->last_packet;
	pro_quantized q = {};

	if (memcmp(&p.header, &r->hdr, sizeof(r->hdr)))
		return -1;
	for (int c = 0; c < r->hdr.channels; ++c) {
		pro_channel *ch = &p.ch[c];
		int last = ch->grid.n - 1, nlast = ch->grid.nq - 1, high = ch->grid.res[last];
		int a = r->hdr.amp ? 1 : 2;
		double target = p.coupled && c ? 12 * a : 0, step = p.coupled && c ? .5 * a : a;

		for (int k = 0; k < r->hdr.nh; ++k) {
			double v = r->last_quant.env[c][last][high ? k : k / 2];

			v += v > target ? -step : step;
			if (v < 0)
				v = 0;
			if (v > 35 * a)
				v = 35 * a;
			q.env[c][0][k] = v;
		}
		memcpy(q.noise[c][0], r->last_quant.noise[c][nlast], sizeof(q.noise[c][0]));
		ch->wave_count = 0;
		ch->grid.res[0] = 1;
		ch->grid.n = ch->grid.nq = 1;
		ch->grid.cls = ch->grid.pointer = 0;
		ch->grid.border[0] = r->channel[c].end;
		ch->grid.border[1] = 9;
	}

	int ret = render(r, &p, &q, in, ni, out, no, 0);

	if (ret == 1) {
		r->last_packet = p;
		r->last_quant = q;
	}
	return ret;
}
#endif
