/*
 libmpg123 mp3PRO Copyright(c) Jukka Poikolainen & Poikosoft
*/
#ifndef POIKO_MP3PRO_RENDER_H
#define POIKO_MP3PRO_RENDER_H

#include "mp3pro_quant.h"

#if MPG123_ENABLE_MP3PRO
#ifdef __cplusplus
extern "C" {
#endif
struct pro_render;

/* Float64 QMF reconstruction from decoded envelopes, noise and wave data.
 * LC-Stereo processing is performed separately after mono reconstruction. */
// Validate initial reconstruction geometry without allocating decoder state.
int pro_render_initial_supported(const struct pro_packet *p);

struct pro_render *pro_render_open(const struct pro_header *h, int *memory_error);

struct pro_render *pro_render_open_simd(const struct pro_header *h, int *memory_error, int tier);

void pro_render_close(struct pro_render *r);

int pro_render_reconfigure(struct pro_render *r, const struct pro_header *h);

void pro_render_set_phase(struct pro_render *r, const uint16_t phase[2]);

/* Input: 576 interleaved Float32 samples per channel.
 * Output: 1152 interleaved Float64 samples per channel.
 * Returns 1 on success, 0 when disabled, -1 on invalid input or state.
 * Concealment and off-frame processing retain the filterbank history. */
int pro_render_frame(int enabled, struct pro_render *r, const struct pro_packet *p, const struct pro_quantized *q,
	const float *in, int in_count, double *out, int out_count);

int pro_render_conceal(struct pro_render *r, const float *in, int in_count, double *out, int out_count);

int pro_render_off(struct pro_render *r, const float *in, int in_count, double *out, int out_count);
#ifdef __cplusplus
}
#endif
#endif
#endif
