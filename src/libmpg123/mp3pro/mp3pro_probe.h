/*
 libmpg123 mp3PRO Copyright(c) Jukka Poikolainen & Poikosoft
*/
/* Optional mp3PRO framing inspection API; does not decode SBR audio. */
#ifndef MPG123_MP3PRO_PROBE_H
#define MPG123_MP3PRO_PROBE_H

#include <stddef.h>
#include <stdint.h>
#include "mpg123.h"
#ifdef __cplusplus
extern "C" {
#endif

/* Build all libmpg123 translation units with MPG123_ENABLE_MP3PRO_PROBE=1
 * to include the inspector. Default is 0. Static library API. */
#ifndef MPG123_ENABLE_MP3PRO_PROBE
#define MPG123_ENABLE_MP3PRO_PROBE 0
#endif

#define MPG123_MP3PRO_MAX_PACKET 257
struct mpg123_mp3pro_packet {
	int64_t frame_offset; /* physical header of preceding logical audio frame */
	unsigned int sample_rate; /* core rate, not SBR rate */
	unsigned int channels;
	unsigned int size; /* includes the two observed framing bytes */
	unsigned char data[MPG123_MP3PRO_MAX_PACKET];
};

/* 1 if compiled in, 0 otherwise. */
int mpg123_mp3pro_probe_supported(void);

/* 0 on success; -1 if unavailable/invalid. Off by default per handle.
 * Enable before opening/reading. Persists across open/close; toggling clears
 * observations. Does not change the decoded PCM or output format. */
int mpg123_mp3pro_probe_enable(mpg123_handle *mh, int enable);

/* 1 = at least three consecutive framing matches in current segment;
 * 0 = insufficient evidence/off; -1 = invalid handle. NOT CRC validation. */
int mpg123_mp3pro_probe_detected(mpg123_handle *mh);

/* Copy latest candidate packet (associated with the preceding frame),
 * 1 = copied, 0 = none/off, -1 = invalid arguments. Not a queue; may be
 * overwritten by reading/scanning another frame. No final-frame inference. */
int mpg123_mp3pro_probe_packet(mpg123_handle *mh, struct mpg123_mp3pro_packet *packet);
#ifdef __cplusplus
}
#endif
#endif
