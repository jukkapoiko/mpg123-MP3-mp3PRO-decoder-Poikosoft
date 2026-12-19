/*
 libmpg123 mp3PRO Copyright(c) Jukka Poikolainen & Poikosoft
*/
#ifndef POIKO_MP3PRO_LC_STEREO_H
#define POIKO_MP3PRO_LC_STEREO_H

#include "mp3pro_config.h"
#include <math.h>

#if MPG123_ENABLE_MP3PRO
#ifdef __cplusplus
extern "C" {
#endif
struct pro_lc_stereo {
	double delay[512];
	unsigned int pos;
	double gain, prev_x, prev_y, side1, side2;
	int prev_mode;
};

// Shared by the decoder and the private seek index. No signal history needed.
static inline double pro_lc_gain_step(double gain, int old_mode, int mode, int rate) {
	const double target = mode == 3 ? 0.70710677 : mode == 2 ? 0.4480625 : 0.0;
	const double old_target = old_mode == 3 ? 0.70710677 : old_mode == 2 ? 0.4480625 : 0.0;

	if (!mode)
		return 0;

	const double t = tan(0.05 * 3.14159265358979323846 * 1152.0 / rate);
	const double b = t / (1.0 + t), a = -(1.0 - t) / (1.0 + t);
	double c = b * (target + old_target) - a * gain;

	if (c < target)
		c += (target - c) * (1.0 - exp(-1152.0 / (0.07 * rate)));
	return c;
}

void pro_lc_stereo_apply(struct pro_lc_stereo *s, int rate, int mode, const double *mid, double *out);
#ifdef __cplusplus
}
#endif
#endif
#endif
