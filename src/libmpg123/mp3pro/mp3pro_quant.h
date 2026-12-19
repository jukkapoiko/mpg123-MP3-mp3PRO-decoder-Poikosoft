/*
 libmpg123 mp3PRO Copyright(c) Jukka Poikolainen & Poikosoft
*/
#ifndef POIKO_MP3PRO_QUANT_H
#define POIKO_MP3PRO_QUANT_H

#include "mp3pro_packet.h"

#if MPG123_ENABLE_MP3PRO
#ifdef __cplusplus
extern "C" {
#endif
struct pro_history {
	struct pro_header header;
	int env_valid[2], noise_valid[2];
	double env[2][64];
	int noise[2][64]; /* transmitted discrete noise codes */
	int have_frame, coupled, invf[2], field3[2], end[2], concealed;
};

struct pro_quantized {
	double env[2][4][64];
	int noise[2][2][64];
};

/* Resolve differential coding in the transmitted quantizer domain. No
 * waveform amplitude/energy normalization is implied. The caller owns
 * stream discontinuity handling; failed packets do not commit history. */
int pro_quantize(int enabled, struct pro_history *history, struct pro_packet *packet, struct pro_quantized *out);

int pro_quantize_conceal(struct pro_history *history, struct pro_packet *packet, struct pro_quantized *out);
#ifdef __cplusplus
}
#endif
#endif
#endif
