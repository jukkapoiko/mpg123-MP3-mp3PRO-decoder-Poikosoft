/*
 libmpg123 mp3PRO Copyright(c) Jukka Poikolainen & Poikosoft
*/
#include "mp3pro_packet.h"

#if MPG123_ENABLE_MP3PRO
#include <math.h>
#include <string.h>
#include "mp3pro_codebooks.inc"

struct bits {
	const uint8_t *p;
	size_t pos, end;
	int bad;
};

// Modified by Jukka Poikolainen / Poikosoft | https://www.poikosoft.com
static int get(struct bits *b, unsigned n) {
	if (b->bad || n > 16 || b->pos > b->end || n > b->end - b->pos) {
		b->bad = 1;
		return 0;
	}
	if (!n)
		return 0;

	const unsigned offset = (unsigned)(b->pos & 7);
	const unsigned bits = offset + n;
	const uint8_t *p = b->p + b->pos / 8;
	unsigned v = p[0];

	if (bits > 8) {
		v = (v << 8) | p[1];
		if (bits > 16)
			v = (v << 8) | p[2];
	}
	b->pos += n;
	return (int)((v >> ((8 - bits) & 7)) & ((1u << n) - 1));
}

static int nearest(double x) {
	return (int)floor(x + 0.5);
}

static int ptrwidth(int n) {
	int b = 0;

	for (--n; n > 0; n >>= 1)
		++b;
	return b;
}

static void sort(int *a, int n) {
	for (int i = 1; i < n; ++i) {
		int v = a[i], j = i;

		while (j && a[j - 1] > v) {
			a[j] = a[j - 1];
			--j;
		}
		a[j] = v;
	}
}

static int logarithmic_widths(int *d, int a, int z, int n) {
	if (n < 1 || n > 64 || a < 1 || z <= a || z > 64)
		return 0;

	int prev = a;

	for (int i = 1; i <= n; ++i) {
		int k = nearest(a * pow((double)z / a, (double)i / n));

		d[i - 1] = k - prev;
		prev = k;
	}
	sort(d, n);
	return d[0] > 0;
}

static int count_bands(int a, int z, int bpo, double warp) {
	return 2 * nearest(bpo * log2((double)z / a) / (2 * warp));
}

static int bands(struct pro_header *h) {
	static const int offset[16] = { 0, 1, 2, 3, 4, 5, 6, 7, 9, 11, 13, 16, 20, 24, 28, 33 };
	// Frequency table minima follow the rate-dependent 14496-3 rule:
	// 3/6 kHz below 32 kHz output, 4/8 kHz at 32-48 kHz.
	const double start_min = h->rate < 32000 ? 384000.0 : 512000.0;
	int a = nearest(start_min / h->rate) + offset[h->start], z;
	int d[64], e[64], n = 0, m = 0, master[65];

	if (h->stop < 14) {
		int base = nearest(2 * start_min / h->rate);

		if (!logarithmic_widths(d, base, 64, 13))
			return 0;
		z = base;
		for (int i = 0; i < h->stop; ++i)
			z += d[i];
	} else
		z = a * (h->stop == 14 ? 2 : 3);
	if (z > 64)
		z = 64;
	if (a < 1 || a > 32 || z <= a)
		return 0;
	if (h->freq_scale) {
		int bpo = 14 - 2 * h->freq_scale;
		int split = (double)z / a > 2.2449 ? 2 * a : z;

		n = count_bands(a, split, bpo, 1.0);
		if (!logarithmic_widths(d, a, split, n))
			return 0;
		if (split < z) {
			m = count_bands(split, z, bpo, h->alter ? 1.3 : 1.0);
			if (!logarithmic_widths(e, split, z, m) || n + m > 64)
				return 0;
			if (d[n - 1] > e[0]) {
				int v = d[n - 1] - e[0], lim = (e[m - 1] - e[0]) / 2;

				if (v > lim)
					v = lim;
				e[0] += v;
				e[m - 1] -= v;
				sort(e, m);
			}
			memcpy(d + n, e, (size_t)m * sizeof(int));
			n += m;
		}
	} else {
		int step = 1 + h->alter, diff = z - a;

		n = h->alter ? 2 * nearest(diff / 4.0) : 2 * (diff / 2);
		if (n < 1 || n > 64)
			return 0;
		for (int i = 0; i < n; ++i)
			d[i] = step;

		int rem = diff - step * n;

		for (int i = 0; rem && i < n; ++i) {
			if (rem > 0) {
				++d[n - 1 - i];
				--rem;
			} else {
				--d[i];
				++rem;
			}
		}
		if (rem)
			return 0;
	}
	master[0] = a;
	for (int i = 0; i < n; ++i) {
		if (d[i] < 1)
			return 0;
		master[i + 1] = master[i] + d[i];
	}
	if (master[n] != z || h->xover >= n)
		return 0;
	h->nh = n - h->xover;
	for (int i = 0; i <= h->nh; ++i)
		h->hi[i] = master[i + h->xover];
	h->nl = (h->nh + 1) / 2;
	h->lo[0] = h->hi[0];
	for (int i = 1; i <= h->nl; ++i)
		h->lo[i] = h->hi[2 * i - (h->nh & 1)];
	h->nq = nearest(h->noise_bands * log2((double)z / h->hi[0]));
	if (h->nq < 1)
		h->nq = 1;
	if (h->nq > h->nl)
		return 0;

	int idx = 0;

	h->noise[0] = h->lo[0];
	for (int i = 0; i < h->nq; ++i) {
		idx += (h->nl - idx) / (h->nq - i);
		h->noise[i + 1] = h->lo[idx];
	}
	return 1;
}

// Recover the complete master table, including the bands below kx.
int pro_master_table(const struct pro_header *h, int table[65]) {
	if (!h || !table || !h->valid || h->nh < 1 || h->nh > 64 || h->xover < 0 || h->xover > 7)
		return 0;
	if (!h->xover) {
		memcpy(table, h->hi, (size_t)(h->nh + 1) * sizeof(int));
		return h->nh;
	}

	struct pro_header m = *h;

	m.xover = 0;
	m.noise_bands = 0;
	if (!bands(&m) || m.nh != h->nh + h->xover)
		return 0;
	for (int i = 0; i <= h->nh; ++i)
		if (m.hi[i + h->xover] != h->hi[i])
			return 0;
	memcpy(table, m.hi, (size_t)(m.nh + 1) * sizeof(int));
	return m.nh;
}

static int header(struct bits *b, struct pro_header *h, int rate, int ch) {
	memset(h, 0, sizeof(*h));
	h->rate = rate;
	h->channels = ch;
	h->version = get(b, 2);
	h->amp = get(b, 1);
	h->start = get(b, 4);
	h->stop = get(b, 4);
	h->xover = get(b, 3);
	get(b, 2);
	h->wave = get(b, 1);

	int ex1 = get(b, 1), ex2 = get(b, 1);

	if (ch == 1)
		h->lc = get(b, 2);
	h->freq_scale = 2;
	h->alter = 1;
	h->noise_bands = 2;
	h->limiter_bands = 2;
	h->limiter_gains = 2;
	h->interpol = 1;
	h->smoothing = 1;
	if (ex1) {
		h->freq_scale = get(b, 2);
		h->alter = get(b, 1);
		h->noise_bands = get(b, 2);
	}
	if (ex2) {
		h->limiter_bands = get(b, 2);
		h->limiter_gains = get(b, 2);
		h->interpol = get(b, 1);
		h->smoothing = get(b, 1);
		get(b, 1);
	}
	return !b->bad && h->version == 0 && (h->valid = bands(h));
}

static int grid(struct bits *b, struct pro_grid *g) {
	int a = 0, z = 9, l = 0, r = 0, dl[3] = { 0 }, dr[3] = { 0 };

	g->cls = get(b, 2);
	if (!g->cls) {
		g->n = 1 << get(b, 2);
		if (g->n > 4)
			return 0;

		int fr = get(b, 1);
		static const int t[3][5] = {{0, 9 }, { 0, 5, 9 }, { 0, 2, 5, 7, 9 } };

		memcpy(g->border, t[g->n == 1 ? 0 : g->n == 2 ? 1 : 2], sizeof(g->border));
		for (int i = 0; i < g->n; ++i)
			g->res[i] = fr;
	} else {
		if (g->cls & 2)
			a = get(b, 3);
		if (g->cls & 1)
			z += get(b, 3);
		if (g->cls & 2)
			l = get(b, 2);
		if (g->cls & 1)
			r = get(b, 2);
		g->n = l + r + 1;
		if (g->n > 4)
			return 0;
		for (int i = 0; i < l; ++i)
			dl[i] = 2 + 2 * get(b, 2);
		for (int i = 0; i < r; ++i)
			dr[i] = 2 + 2 * get(b, 2);
		g->pointer = get(b, ptrwidth(g->n + 1));
		if (g->pointer > g->n)
			return 0;
		for (int i = 0; i < g->n; ++i)
			g->res[g->cls == 1 ? g->n - 1 - i : i] = get(b, 1);
		g->border[0] = a;
		g->border[g->n] = z;
		for (int i = 0; i < l; ++i)
			g->border[i + 1] = g->border[i] + dl[i];
		for (int i = 0; i < r; ++i)
			g->border[g->n - i - 1] = g->border[g->n - i] - dr[i];
	}
	g->nq = g->n == 1 ? 1 : 2;
	if (g->border[0] > 3 || g->border[g->n] < 9 || g->border[g->n] > 12)
		return 0;
	for (int i = 0; i < g->n; ++i)
		if (g->border[i] < 0 || g->border[i] >= g->border[i + 1])
			return 0;
	return !b->bad;
}
#define CB(x) cb_##x, sizeof(cb_##x) / sizeof(cb_##x[0])
static int symbol(struct bits *b, const signed char(*t)[2], size_t n) {
	int node = 0;

	for (size_t i = 0; i < n && !b->bad; ++i) {
		if (node < 0 || (size_t)node >= n)
			break;
		node = t[node][get(b, 1)];
		if (node < 0)
			return node + 64;
	}
	b->bad = 1;
	return 0;
}

static int delta(struct bits *b, int amp, int bal, int time, int noise) {
	if (noise && time)
		return bal ? symbol(b, CB(NoiseBalance11T)) : symbol(b, CB(NoiseLevel11T));
	if (amp || noise) {
		if (bal)
			return time ? symbol(b, CB(EnvBalance11T)) : symbol(b, CB(EnvBalance11F));
		return time ? symbol(b, CB(EnvLevel11T)) : symbol(b, CB(EnvLevel11F));
	}
	if (bal)
		return time ? symbol(b, CB(EnvBalance10T)) : symbol(b, CB(EnvBalance10F));
	return time ? symbol(b, CB(EnvLevel10T)) : symbol(b, CB(EnvLevel10F));
}

static void values(struct bits *b, const struct pro_header *h, struct pro_channel *c, int bal, int noise) {
	int n = noise ? c->grid.nq : c->grid.n;

	for (int j = 0; j < n; ++j) {
		int nb = noise ? h->nq : c->grid.res[j] ? h->nh : h->nl;
		int dt = noise ? c->dtn[j] : c->dt[j];
		int *v = noise ? c->noise[j] : c->env[j];

		for (int i = 0; i < nb; ++i) {
			int a = (!dt && !i) ? get(b, noise ? 5 : (h->amp ? 6 : 7) - bal) : delta(b, h->amp, bal, dt, noise);

			v[i] = a * (1 + bal);
		}
	}
}

static int waves(struct bits *b, struct pro_channel *c) {
	if (!get(b, 1))
		return !b->bad;
	c->wave_count = get(b, 2) + 1;
	for (int j = 0; j < c->wave_count; ++j) {
		struct pro_wave_group *g = &c->wave[j];

		g->band = get(b, 6);
		g->count = get(b, 2) + 1;
		g->mode = get(b, 2);
		g->flag = get(b, 1);
		if (!g->mode || g->band + g->count > 64)
			return 0;

		int a = (g->mode & 2) ? 0 : 9, z = (g->mode & 1) ? 18 : 9;

		for (int i = 0; i < g->count; ++i) {
			struct pro_wave_item *w = &g->item[i];

			w->magnitude_bits = get(b, 1) + 3;
			w->scale = get(b, 5);
			for (int k = a; k < z; ++k) {
				int v = get(b, w->magnitude_bits);

				if (v && get(b, 1))
					v = -v;
				w->sample[k] = v;
			}
		}
	}
	return !b->bad;
}

static void ext(struct bits *b, struct pro_channel *c) {
	if (get(b, 1)) {
		int n = get(b, 4);

		if (n == 15)
			n += get(b, 8);
		c->extension_bytes = n;
		while (n -- && !b->bad)
			get(b, 8);
	}
}

// CRC register is eight bits; the segment transmits its low seven bits.
static int pro_crc7(const uint8_t *p, size_t n, int channels, int update) {
	unsigned int crc = 0xff;
	size_t start = ((((p[0] & 15u) << 4) | (p[1] >> 4)) == 255) ? 28 : 20;
	size_t cover = (channels == 1 ? 60 : 108) + (update ? 32 : 0);

	if (n * 8 < start)
		return -1;
	if (cover > n * 8 - start)
		cover = n * 8 - start;

	for (size_t i = start; i < start + cover; ++i) {
		unsigned int bit = (p[i / 8] >> (7 - i % 8)) & 1;
		unsigned int feedback = ((crc >> 7) ^ bit) & 1;

		crc = ((crc << 1) & 255) ^ (feedback ? 0x45 : 0);
	}
	return crc & 127;
}

int pro_parse_continuity(int enabled, struct pro_header *state, const uint8_t *p, size_t n, int rate, int channels,
	struct pro_packet *out, int *continuity) {
	if (!enabled)
		return 0;
	if (!state || !out || !p || n < 3 || n > PRO_SEGMENT_MAX || (channels != 1 && channels != 2) ||
		(rate != 16000 && rate != 22050 && rate != 24000 && rate != 32000 && rate != 44100 && rate != 48000))
		return -1;

	struct bits b = { p, 0, n * 8, 0 };
	struct pro_packet f;

	memset(&f, 0, sizeof(f));
	if (get(&b, 2) != 3)
		return -1;
	f.update = get(&b, 1);
	if (get(&b, 1) != (channels == 1))
		return -1;

	int len = get(&b, 8), overhead = 2;

	if (len == 255) {
		len += get(&b, 8);
		++overhead;
	}
	if (b.bad || len < 2 || len + overhead != (int)n)
		return -1;
	if (!get(&b, 1))
		return -1;
	f.check7 = get(&b, 7);
	if (f.check7 != pro_crc7(p, n, channels, f.update))
		return -1;
	if (f.update) {
		if (!header(&b, &f.header, rate, channels))
			return -1;
	} else {
		if (!state->valid || state->channels != channels || state->rate != rate)
			return -2;
		if (state->nh < 1 || state->nh > 64 || state->nl < 1 || state->nl > 64 || state->nq < 1 || state->nq > 64)
			return -1;
		f.header = *state;
	}
	f.frame_flag = get(&b, 1);
	// The continuity bit is reader state, not envelope/header state. A CRC-valid
	// transition is an error on both edges; keep the new bit even when the
	// subsequent channel syntax fails. CRC failures leave it untouched.
	if (continuity && !b.bad) {
		int previous = *continuity;

		*continuity = f.frame_flag;
		if (previous != f.frame_flag)
			return -1;
	}
	if (channels == 1)
		f.lc_frame = get(&b, 1);
	else
		f.coupled = get(&b, 1);
	for (int i = 0; i < channels; ++i) {
		if (i && f.coupled)
			f.ch[i].grid = f.ch[0].grid;
		else if (!grid(&b, &f.ch[i].grid))
			return -1;
	}
	for (int i = 0; i < channels; ++i) {
		struct pro_channel *c = &f.ch[i];
		int count = 0;

		for (int j = 0; j < c->grid.n; ++j)
			count += c->grid.res[j] ? f.header.nh : f.header.nl;
		if (count > 192)
			return -1;
		for (int j = 0; j < c->grid.n; ++j)
			c->dt[j] = get(&b, 1);
		for (int j = 0; j < c->grid.nq; ++j)
			c->dtn[j] = get(&b, 1);
	}

	int unique = f.coupled ? 1 : channels;

	for (int i = 0; i < unique; ++i)
		f.ch[i].invf = get(&b, 2);
	for (int i = 0; i < unique; ++i)
		f.ch[i].field2 = get(&b, 2);
	if (f.header.wave)
		for (int i = 0; i < unique; ++i)
			f.ch[i].field3 = get(&b, 3);
	if (f.coupled) {
		f.ch[1].invf = f.ch[0].invf;
		f.ch[1].field2 = f.ch[0].field2;
		f.ch[1].field3 = f.ch[0].field3;
	}
	if (f.coupled) {
		for (int i = 0; i < 2; ++i) {
			values(&b, &f.header, &f.ch[i], i, 0);
			values(&b, &f.header, &f.ch[i], i, 1);
		}
	} else
		for (int noise = 0; noise < 2; ++noise)
			for (int i = 0; i < channels; ++i)
				values(&b, &f.header, &f.ch[i], 0, noise);
	for (int i = 0; i < channels; ++i)
		if (!waves(&b, &f.ch[i]))
			return -1;
	for (int i = 0; i < unique; ++i)
		ext(&b, &f.ch[i]);
	if (b.bad)
		return -1;
	f.used_bits = b.pos;
	f.remaining_bits = b.end - b.pos;
	/* Do not accept a partial interpretation as a decoded frame. Observed
     * ordinary frames may have one whole zero stuffing byte. */
	if (f.remaining_bits > 8 || get(&b, (unsigned)f.remaining_bits) != 0)
		return -1;
	*out = f;
	*state = f.header;
	return 1;
}

int pro_parse(int enabled, struct pro_header *state, const uint8_t *p, size_t n, int rate, int channels,
	struct pro_packet *out) {
	return pro_parse_continuity(enabled, state, p, n, rate, channels, out, NULL);
}
#endif
