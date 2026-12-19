/*
 libmpg123 mp3PRO Copyright(c) Jukka Poikolainen & Poikosoft
*/
/* MPEG-2 and MPEG-2.5 Layer III ancillary framing extraction.
 * Standalone C implementation, shared by parser and offline regression test. */
#ifndef MPG123_MP3PRO_PROBE_CORE_H
#define MPG123_MP3PRO_PROBE_CORE_H

#include <stdint.h>
#include <stddef.h>
#define MP3PRO_PROBE_TAIL 3712 /* complete physical body plus maximum MPEG-2 backpointer */
#define MP3PRO_PROBE_PACKET 257
struct mp3pro_probe_state {
	unsigned char tail[MP3PRO_PROBE_TAIL];
	unsigned char packet[MP3PRO_PROBE_PACKET];
	unsigned int tail_size, packet_size, previous_end_distance;
	unsigned int rate, channels, run, detected;
	int previous_valid;
	int64_t previous_offset, next_offset, packet_offset;
};
#endif

#ifdef MP3PRO_PROBE_IMPLEMENTATION
#ifndef MP3PRO_PROBE_IMPLEMENTATION_DONE
#define MP3PRO_PROBE_IMPLEMENTATION_DONE
#include <string.h>

static void mp3pro_probe_reset(struct mp3pro_probe_state *s) {
	memset(s, 0, sizeof(*s));
	s->next_offset = -1;
}

/* Side info in MPEG-2 LSF Layer III: 8-bit backreference, 1 or 2 private
 * bits, 63 bits per channel, beginning with 12-bit part2_3_length. */
static unsigned int mp3pro_probe_bits(const unsigned char *p, unsigned int bit, unsigned int n) {
	unsigned int v = 0;

	while (n--) {
		v = (v << 1) | ((p[bit >> 3] >> (7 - (bit & 7))) & 1u);
		++bit;
	}
	return v;
}

/* Feed a complete physical MPEG-2 or MPEG-2.5 Layer III body, including optional CRC,
 * before the normal MPEG reservoir code can overwrite any bytes. A match
 * becomes available only when the following frame supplies its backreference.
 * Return 1 for an observed framing match, 0 otherwise. No CRC/syntax claim. */
static int mp3pro_probe_push(struct mp3pro_probe_state *s, const unsigned char *body, size_t body_size,
	unsigned int crc_bytes, unsigned int rate, unsigned int channels, int64_t offset,
	int64_t next_offset) {
	const unsigned char *side, *main_data, *p;
	size_t side_size, main_size, keep;
	unsigned int back, bits, end_bytes, start, size, ch;
	int match = 0, current_valid;

	if (offset < 0 || next_offset <= offset || !body || body_size > 3456 || (crc_bytes != 0 && crc_bytes != 2) ||
		(channels != 1 && channels != 2) || (rate != 8000 && rate != 11025 && rate != 12000 && rate != 16000 && rate != 22050 &&
			rate != 24000)) {
		mp3pro_probe_reset(s);
		return 0;
	}
	side_size = channels == 1 ? 9 : 17;
	if (body_size < side_size + crc_bytes) {
		mp3pro_probe_reset(s);
		return 0;
	}
	if (s->next_offset != offset || s->channels != channels || s->rate != rate)
		mp3pro_probe_reset(s);
	s->packet_size = 0;
	s->rate = rate;
	s->channels = channels;
	side = body + crc_bytes;
	main_data = side + side_size;
	main_size = body_size - crc_bytes - side_size;
	back = side[0];
	bits = 0;
	for (ch = 0; ch < channels; ++ch)
		bits += mp3pro_probe_bits(side, 8 + channels + 63 * ch, 12);
	end_bytes = (bits + 7) / 8;
	current_valid = back <= s->tail_size && end_bytes <= main_size + back;

	/* The previous logical payload ends at tail_size - previous distance;
 	 * this frame begins at tail_size - back. All candidate bytes are in the
 	 * tail of earlier physical frames. The optional inspector retains its original packet ABI. */
	if (current_valid && s->previous_valid && s->previous_end_distance <= s->tail_size &&
		s->previous_end_distance >= back) {
		size = s->previous_end_distance - back;
		start = s->tail_size - s->previous_end_distance;
		if (size >= 2 && size <= MP3PRO_PROBE_PACKET) {
			p = s->tail + start;
			if ((p[0] & 0xC0) == 0xC0 && !!(p[0] & 0x10) == (channels == 1) &&
				(((p[0] & 15u) << 4) | (p[1] >> 4)) + 2 == size) {
				memcpy(s->packet, p, size);
				s->packet_size = size;
				s->packet_offset = s->previous_offset;
				match = 1;
			}
		}
	}
	if (match) {
		if (s->run < 3)
			++s->run;
		if (s->run == 3)
			s->detected = 1;
	} else
		s->run = 0;

	s->previous_valid = current_valid;
	if (current_valid) {
		s->previous_end_distance = (unsigned int)main_size + back - end_bytes;
		if (s->previous_end_distance > MP3PRO_PROBE_TAIL)
			s->previous_valid = 0;
	}
	s->previous_offset = offset;
	s->next_offset = next_offset;
	if (main_size >= MP3PRO_PROBE_TAIL) {
		memcpy(s->tail, main_data + main_size - MP3PRO_PROBE_TAIL, MP3PRO_PROBE_TAIL);
		s->tail_size = MP3PRO_PROBE_TAIL;
	} else {
		keep = s->tail_size;
		if (keep > MP3PRO_PROBE_TAIL - main_size)
			keep = MP3PRO_PROBE_TAIL - main_size;
		memmove(s->tail, s->tail + s->tail_size - keep, keep);
		memcpy(s->tail + keep, main_data, main_size);
		s->tail_size = (unsigned int)(keep + main_size);
	}
	return match;
}
#endif
#endif
