/*
 libmpg123 mp3PRO Copyright(c) Jukka Poikolainen & Poikosoft
*/
#include "mp3pro_lc_stereo.h"

#if MPG123_ENABLE_MP3PRO

void pro_lc_stereo_apply(struct pro_lc_stereo *s, int rate, int mode, const double *mid, double *out) {
	// Constant-delay decorrelation, with low-pass and side shaping filters.
	const double b = rate == 32000 ? 0.037804723 : rate == 44100 ? 0.027712941 : 0.025517702;
	const double a = rate == 32000 ? -0.92439044 : rate == 44100 ? -0.94457400 : -0.94896460;
	const double g = rate == 32000 ? 0.41165161 : rate == 44100 ? 0.34075928 : 0.34472656;
	const double a1 = rate == 32000 ? -0.57443237 : rate == 44100 ? -0.60690308 : -0.61126709;
	const double a2 = rate == 32000 ? -0.050292969 : rate == 44100 ? -0.079437256 : -0.065307617;
	const unsigned int delay = (unsigned int)(0.007 * rate + 0.5);
	const double c0 = s->gain, c1 = pro_lc_gain_step(c0, s->prev_mode, mode, rate);
	const double s0 = sqrt(1 - c0 * c0), s1 = sqrt(1 - c1 * c1);

	for (int i = 0; i < 1152; ++i) {
		double x = mid[i];
		double lo = b * (x + s->prev_x) - a * s->prev_y;
		double h = x - lo;

		s->prev_x = x;
		s->prev_y = lo;
		s->delay[s->pos] = h;

		double d = g * s->delay[(s->pos - delay) & 511u] - a1 * s->side1 - a2 * s->side2;

		s->side2 = s->side1;
		s->side1 = d;
		s->pos = (s->pos + 1) & 511u;

		// Start interpolation at the previous frame endpoint.
		double t = (double)i / 1152;
		double c = c0 + (c1 - c0) * t;
		double m = lo + (s0 + (s1 - s0) * t) * h;

		out[2 * i] = m + c * d;
		out[2 * i + 1] = m - c * d;
	}
	s->gain = c1;
	s->prev_mode = mode;
}
#endif
