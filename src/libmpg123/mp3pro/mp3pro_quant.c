/*
 libmpg123 mp3PRO Copyright(c) Jukka Poikolainen & Poikosoft
*/
#include "mp3pro_quant.h"

#if MPG123_ENABLE_MP3PRO
#include <string.h>
#include <math.h>

int pro_quantize(int enabled, struct pro_history *history, struct pro_packet *packet, struct pro_quantized *out) {
	if (!enabled)
		return 0;
	if (!history || !packet || !out)
		return -1;

	const struct pro_header *h = &packet->header;

	if (!h->valid || h->channels < 1 || h->channels > 2 || h->nh < 1 || h->nh > 64 || h->nl < 1 || h->nl > 64 ||
		h->nq < 1 || h->nq > 64)
		return -1;

	struct pro_history next = *history;
	struct pro_quantized q;
	int lead[2] = { 0, 0 };

	memset(&q, 0, sizeof(q));
	// Retain noise references by index across frequency table changes.
	if (next.header.valid && (next.header.channels != h->channels || next.header.rate != h->rate))
		memset(&next, 0, sizeof(next));
	next.header = *h;
	for (int c = 0; c < h->channels; ++c) {
		const struct pro_channel *s = &packet->ch[c];

		if (s->grid.n < 1 || s->grid.n > 4 || s->grid.nq < 1 || s->grid.nq > 2 ||
			s->grid.border[0] < 0 || s->grid.border[0] > 3 || s->grid.border[s->grid.n] < 9 || s->grid.border[s->grid.n] > 12)
			return -1;

		int original = s->grid.border[0];

		lead[c] = original;

		double correction = 0;

		if (next.have_frame && original != next.end[c] - 9) {
			int expected = next.end[c] - 9;

			if (s->dt[0] && !next.concealed)
				return -1;

			int old_len = s->grid.border[1] - original, new_len = s->grid.border[1] - expected;

			if (new_len > 0 && old_len > 0) {
				lead[c] = expected;
				// Adjust the first envelope for the change in its duration.
				if (!(packet->coupled && c))
					correction = log2((double)old_len / new_len) * (h->amp ? 1 : 2);
			}
		}

		int max_env = (h->amp ? 35 : 70);

		for (int e = 0; e < s->grid.n; ++e) {
			int high = s->grid.res[e], nb = high ? h->nh : h->nl;

			if (high < 0 || high > 1 || (s->dt[e] && !next.env_valid[c]))
				return -2;

			double prev[64];

			memcpy(prev, next.env[c], sizeof(prev));
			for (int j = 0; j < nb; ++j) {
				int a = high ? j : 2 * j, z = a + (high ? 1 : 2);

				if (a < 0 || z > 64)
					return -1;

				double v = (double)s->env[e][j] + (s->dt[e] ? prev[a] : j ? q.env[c][e][j - 1] : 0);

				if (!e && correction) {
					// Preserve fractional envelope values throughout the history.
					double raise = (j + 1) * correction;

					v += s->dt[e] ? raise : correction;
				}
				if (v < 0 || v > max_env)
					return -1;
				q.env[c][e][j] = v;
				for (int k = a; k < z; ++k)
					next.env[c][k] = v;
			}
			next.env_valid[c] = 1;
		}
		for (int e = 0; e < s->grid.nq; ++e) {
			if (s->dtn[e] && !next.noise_valid[c])
				return -2;
			for (int j = 0; j < h->nq; ++j) {
				int64_t v = (int64_t)s->noise[e][j] + (s->dtn[e] ? next.noise[c][j] : j ? q.noise[c][e][j - 1] : 0);

				if (v < -256 || v > 256)
					return -1;
				q.noise[c][e][j] = next.noise[c][j] = (int)v;
			}
			next.noise_valid[c] = 1;
		}
		next.invf[c] = s->invf;
		if (h->wave)
			next.field3[c] = s->field3;
		next.end[c] = s->grid.border[s->grid.n];
	}
	next.have_frame = 1;
	next.coupled = packet->coupled;
	next.concealed = 0;
	for (int c = 0; c < h->channels; ++c) {
		packet->ch[c].grid.border[0] = lead[c];
		packet->ch[c].field3 = next.field3[c];
	}
	*history = next;
	*out = q;
	return 1;
}

int pro_quantize_conceal(struct pro_history *history, struct pro_packet *packet, struct pro_quantized *out) {
	if (!history || !history->have_frame || !packet || !out)
		return -1;

	const struct pro_header *h = &history->header;

	memset(packet, 0, sizeof(*packet));
	memset(out, 0, sizeof(*out));
	packet->header = *h;
	packet->coupled = history->coupled;
	for (int c = 0; c < h->channels; ++c) {
		struct pro_channel *p = &packet->ch[c];

		p->grid.n = p->grid.nq = 1;
		p->grid.res[0] = 1;
		p->grid.border[0] = history->end[c] - 9;
		p->grid.border[1] = 9;
		p->invf = history->invf[c];
		p->field3 = history->field3[c];
		for (int i = 0; i < h->nh; ++i) {
			double v = history->env[c][i];

			int a = h->amp ? 1 : 2;
			double target = history->coupled && c ? 12 * a : 0;
			double step = history->coupled && c ? 0.5 * a : 1;

			if (v > target)
				v = v - target > step ? v - step : target;
			else if (v < target)
				v = target - v > step ? v + step : target;
			if (v < 0)
				v = 0;

			int max_env = (h->amp ? 35 : 70);

			if (v > max_env)
				v = max_env;
			out->env[c][0][i] = history->env[c][i] = v;
		}
		for (int i = 0; i < h->nq; ++i)
			out->noise[c][0][i] = history->noise[c][i];
		history->end[c] = 9;
	}
	history->concealed = 1;
	return 1;
}
#endif
