/*
 libmpg123 mp3PRO Copyright(c) Jukka Poikolainen & Poikosoft
*/
#ifndef POIKO_MP3PRO_PACKET_H
#define POIKO_MP3PRO_PACKET_H

#include <stddef.h>
#include <stdint.h>
#include "mp3pro_config.h"

#if MPG123_ENABLE_MP3PRO
#define PRO_SEGMENT_MAX 513
#ifdef __cplusplus
extern "C" {
#endif
struct pro_header {
	int valid, rate, channels, version, amp, start, stop, xover, wave, lc;
	int freq_scale, alter, noise_bands, limiter_bands, limiter_gains, interpol, smoothing;
	int nh, nl, nq, hi[65], lo[65], noise[65];
};

struct pro_grid {
	int cls, n, nq, pointer, border[5], res[4];
};

struct pro_wave_item {
	int scale, magnitude_bits, sample[18];
};

struct pro_wave_group {
	int band, mode, flag, count;
	struct pro_wave_item item[4];
};

struct pro_channel {
	struct pro_grid grid;
	int dt[4], dtn[2], invf, field2, field3;
	int env[4][64], noise[2][64]; /* differential codes, not absolute energy */
	int wave_count, extension_bytes;
	struct pro_wave_group wave[4];
};

struct pro_packet {
	struct pro_header header;
	int update, check7, coupled, frame_flag, lc_frame;
	struct pro_channel ch[2];
	size_t used_bits, remaining_bits;
};

// Construct the complete master frequency table.
int pro_master_table(const struct pro_header *h, int table[65]);

/* Stateful header only. Caller resets on seek, format change or discontinuity.
 * Return 1 parsed, 0 disabled, -1 malformed/unsupported, -2 missing header.
 * Output and header state are committed only after complete syntax parsing.
 * CRC is validated; extensions' semantics and PCM reconstruction are NOT validated. */
int pro_parse(int enabled, struct pro_header *state, const uint8_t *p, size_t n, int rate, int channels,
	struct pro_packet *out);

/* Optional reader continuity bit, initialized to 1 on a new stream. */
int pro_parse_continuity(int enabled, struct pro_header *state, const uint8_t *p, size_t n, int rate, int channels,
	struct pro_packet *out, int *continuity);
#ifdef __cplusplus
}
#endif
#endif
#endif
