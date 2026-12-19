/*
 libmpg123 mp3PRO Copyright(c) Jukka Poikolainen & Poikosoft
*/
/* Included by parse.c: private frame reader hooks. */
#if MPG123_ENABLE_MP3PRO
static int poiko_vbri(mpg123_handle *fr);

// A segment may extend into bytes referenced by the following MPEG frame.
// Its declared length and CRC delimit the payload, not the next backpointer.
static int pro_current_packet(const struct mp3pro_probe_state *s, unsigned char *dst) {
	if (!s->previous_valid || s->previous_end_distance > s->tail_size)
		return 0;

	unsigned int available = s->previous_end_distance;

	if (available < 3)
		return 0;

	const unsigned char *p = s->tail + s->tail_size - available;

	if ((p[0] & 0xc0) != 0xc0 || !!(p[0] & 0x10) != (s->channels == 1))
		return 0;

	unsigned int len = ((p[0] & 15u) << 4) | (p[1] >> 4), overhead = 2;

	// Explicit short flush markers are distinct from an absent segment.
	if (len < 2)
		return len == 1 && (p[1] & 8) ? -2 : 0;
	if (len == 255) {
		len += ((p[1] & 15u) << 4) | (p[2] >> 4);
		++overhead;
	}
	if (!(p[overhead - 1] & 8))
		return 0;

	unsigned int n = len + overhead;

	if (n > available || n > PRO_SEGMENT_MAX)
		return -1;
	memcpy(dst, p, n);
	return n;
}

static int pro_valid_initial(mpg123_handle *fr, const unsigned char *data, unsigned int size) {
	struct pro_header h = { 0 };
	struct pro_packet p;
	struct pro_history hist = { 0 };
	struct pro_quantized q;
	int rate = (int)freqs[fr->hdr.sampling_frequency] * 2, ch = fr->stereo;

	if (!size || !(data[0] & 0x20))
		return 0;
	if (pro_parse(1, &h, data, size, rate, ch, &p) != 1 || pro_quantize(1, &hist, &p, &q) != 1)
		return 0;
	if ((h.wave || h.xover || (rate == 48000 && h.lc)) && (!p.frame_flag || !pro_render_initial_supported(&p)))
		return 0;
	if (h.lc || p.lc_frame) {
		if (ch != 1 || !h.lc || !p.lc_frame || (rate != 32000 && rate != 44100 && rate != 48000))
			return 0;
		if (!(mpg123_format_support(fr, rate / 2, MPG123_ENC_FLOAT_32) & MPG123_STEREO) ||
			!(mpg123_format_support(fr, rate, MPG123_ENC_FLOAT_32) & MPG123_STEREO))
			return 0;
		return 2;
	}
	return 1;
}

/* Retain the validated VBRI info frame only for detected mp3PRO.
 * Peek at the first audio body. */
static int pro_vbri_check(mpg123_handle *fr, unsigned long head, int64_t framepos, int *audio_mode) {
	struct mp3pro_probe_state s = { 0 };
	unsigned long next = 0;
	unsigned char body[MAXFRAMESIZE], packet[PRO_SEGMENT_MAX];
	int64_t pos = fr->rd->tell(fr), end;
	int size = 0;
	int bytes, result = 0;

	s.next_offset = -1;
	mp3pro_probe_push(&s, fr->bsbuf, (size_t)fr->hdr.framesize, fr->hdr.error_protection ? 2 : 0,
		(unsigned int)freqs[fr->hdr.sampling_frequency], fr->stereo, framepos, pos);
	if (fr->rd->head_read(fr, &next) > 0 && head_check(next) && head_compatible(head, next) &&
		(bytes = poiko_frame_bytes(next) - 4) > 0 && bytes <= MAXFRAMESIZE &&
		fr->rd->fullread(fr, body, bytes) == bytes) {
		mp3pro_probe_push(&s, body, (size_t)bytes, HDR_CRC_VAL(next) ? 0 : 2,
			(unsigned int)freqs[fr->hdr.sampling_frequency], fr->stereo, pos, fr->rd->tell(fr));
		if ((size = pro_current_packet(&s, packet)) > 0)
			result = pro_valid_initial(fr, packet, size);
		if (result > 0)
			*audio_mode = ((next >> 6) & 3);
	}
	end = fr->rd->tell(fr);
	if (end < pos || (end != pos && fr->rd->back_bytes(fr, end - pos) < 0))
		return -1;
	return result;
}

static void pro_seek_record(mpg123_handle *fr) {
	struct mp3pro_stream *s = fr->mp3pro;
	struct pro_packet p;
	struct pro_quantized q;
	struct pro_header old = s->seek_header;
	int64_t frame = fr->num + 1;

	if (!s->scan_in_progress || !s->fast_seek || s->seek_phase_failed)
		return;
	if (frame < 0 || (uint64_t)frame != s->seek_phase_count || !s->packet_size ||
		pro_parse(1, &s->seek_header, s->packet, s->packet_size, s->rate * 2, s->channels, &p) != 1 ||
		!p.frame_flag || p.header.wave) {
		s->seek_phase_failed = 1;
		return;
	}
	old.lc = p.header.lc;
	if (old.valid && memcmp(&old, &p.header, sizeof(old))) {
		s->seek_phase_failed = 1;
		return;
	}
	for (int c = 0; c < s->channels; ++c) {
		if (s->seek_history.have_frame && p.ch[c].grid.border[0] != s->seek_history.end[c] - 9) {
			s->seek_phase_failed = 1;
			return;
		}
	}
	if (pro_quantize(1, &s->seek_history, &p, &q) != 1) {
		s->seek_phase_failed = 1;
		return;
	}

	// Wave-enabled streams use exact replay because patch selection can persist
	// across headers. An independent non-wave packet is a safe restart anchor.
	if (p.update) {
		int independent = 1;

		for (int c = 0; c < s->channels; ++c)
			if (p.ch[c].dt[0] || p.ch[c].dtn[0] || p.ch[c].grid.border[0])
				independent = 0;
		if (independent)
			s->seek_anchor = (uint32_t)frame;
	}

	int mode = p.lc_frame ? p.header.lc : 0;

	if (s->lc_stereo)
		p.header.lc = 0;
	if (memcmp(&s->seek_render_header, &p.header, sizeof(p.header))) {
		s->seek_render_header = p.header;
		memset(s->seek_phase_value, 0, sizeof(s->seek_phase_value));
	}
	for (int c = 0; c < s->channels; ++c) {
		const struct pro_grid *g = &p.ch[c].grid;
		int slots = 2 * (g->border[g->n] - g->border[0]);
		int bands = p.header.hi[p.header.nh] - p.header.hi[0];
		int noise = ((s->seek_phase_value[c] & 511) + slots * bands) & 511;
		int harm = ((s->seek_phase_value[c] >> 9) + slots) & 3;

		s->seek_phase_value[c] = (uint16_t)(noise | (harm << 9));
	}
	if (s->lc_stereo) {
		s->seek_lc_gain = pro_lc_gain_step(s->seek_lc_gain, s->seek_lc_mode, mode, s->rate * 2);
		s->seek_lc_mode = mode;
	}

	if (s->seek_phase_count == s->seek_phase_capacity) {
		// Bounded memory; if allocation fails, retain exact replay.
		size_t capacity = s->seek_phase_capacity ? s->seek_phase_capacity * 2 : 1024;

		if (capacity > 1048576) {
			s->seek_phase_failed = 1;
			return;
		}

		void *ptr = realloc(s->seek_phase, capacity * sizeof(*s->seek_phase));

		if (!ptr) {
			s->seek_phase_failed = 1;
			return;
		}
		s->seek_phase = (struct pro_seek_phase *)ptr;
		s->seek_phase_capacity = capacity;
	}

	struct pro_seek_phase *v = s->seek_phase + s->seek_phase_count++;

	memcpy(v->phase, s->seek_phase_value, sizeof(v->phase));
	v->anchor = s->seek_anchor;
	v->lc_gain = s->seek_lc_gain;
	v->lc_mode = s->seek_lc_mode;
}

/* A leading Xing/LAME tag with a plausible frame count describes the MPEG core timeline.
 * If its end padding is less than the normal core decoder delay, one
 * zero-spectrum frame is required to drain the existing core and QMF state.
 * Use the same physical-end and declared-frame-count safeguards as the
 * existing iTunes drain. Never synthesize a tail for an untagged stream. */
static void pro_schedule_lame_drain(mpg123_handle *fr, unsigned long head, int64_t framepos) {
#ifdef GAPLESS
	int64_t n = fr->track_frames;
	int64_t end = fr->poiko_audio_end >= 0 ? fr->poiko_audio_end : fr->rdat.filelen;
	int minbytes = poiko_frame_bytes((head & ~(HDR_BITRATE | HDR_PADDING)) | (1UL << 12));

	if (fr->num >= 0 || !(fr->p.flags & MPG123_GAPLESS) ||
		fr->p.flags & MPG123_IGNORE_STREAMLENGTH || fr->poiko_tail_num >= 0 ||
		fr->enc_delay < 0 || fr->enc_padding < 0 || fr->enc_padding >= GAPLESS_DELAY ||
		n <= 0 || fr->gapless_frames != n || fr->spf != 576 ||
		n >= INT64_MAX / fr->spf - 1 || minbytes <= 0 || end <= framepos ||
		n > (end - framepos) / minbytes || n * fr->spf <= fr->enc_delay + fr->enc_padding)
		return;
	fr->poiko_tail_at = end;
	fr->poiko_tail_num = n;
	fr->poiko_tail_head = head | HDR_CRC;
	fr->track_frames = n + 1;
	INT123_frame_gapless_init(fr, n + 1, fr->enc_delay, fr->enc_padding + fr->spf);
#else
	(void)fr;
	(void)head;
	(void)framepos;
#endif
}

static int pro_prepare_frame(mpg123_handle *fr, unsigned long head, int64_t framepos, int synthetic) {
	struct mp3pro_stream *s = fr->mp3pro;
	int nb, rate, ch;

	if (!s || (s->decided && !s->active))
		return 0;
	s->packet_size = 0;
	s->packet_malformed = s->packet_flush = 0;
	s->info_frame = 0;
	// An explicitly scheduled gapless drain feeds the existing core overlap
	// through the QMF bank with no new SBR packet (off state). It is not a
	// format change and must not reset the renderer or reservoir.
	if (synthetic && s->active) {
		if (s->scan_in_progress)
			s->seek_phase_failed = 1;
		return 0;
	}
	// A frame-count/index scan needs no SBR payload or lookahead.
	if (s->active && s->scan_frames_only)
		return 0;
	rate = (int)freqs[fr->hdr.sampling_frequency];
	ch = fr->stereo;
	if (synthetic || fr->hdr.lay != 3 || !fr->hdr.lsf || !(fr->rdat.flags & READER_SEEKABLE) ||
		fr->p.flags & (MPG123_NO_READAHEAD | MPG123_FORCE_MONO) || fr->p.force_rate || fr->p.down_sample ||
		fr->p.doublespeed || fr->p.halfspeed ||
		!(mpg123_format_support(fr, rate, MPG123_ENC_FLOAT_32) & (ch == 1 ? MPG123_MONO : MPG123_STEREO)) ||
		!(mpg123_format_support(fr, rate * 2, MPG123_ENC_FLOAT_32) & (ch == 1 ? MPG123_MONO : MPG123_STEREO))) {
		if (s->active)
			return -1;
		s->decided = 1;
		return 0;
	}
	if (s->active && (s->rate != rate || s->channels != ch))
		return -1;
	if (s->active && s->reservoir.next_offset >= 0 && s->reservoir.next_offset != framepos)
		INT123_mp3pro_reset(fr, 0);
	mp3pro_probe_push(&s->reservoir, fr->bsbuf, (size_t)fr->hdr.framesize, fr->hdr.error_protection ? 2 : 0,
		(unsigned int)rate, ch, framepos, fr->rd->tell(fr));
	if (fr->num < 0 && !(fr->p.flags & MPG123_IGNORE_INFOFRAME) && poiko_vbri(fr)) {
		int audio_mode = 0;

		nb = pro_vbri_check(fr, head, framepos, &audio_mode);
		if (nb < 0)
			return -1;
		if (nb) {
			const unsigned char *b = fr->bsbuf;
			uint32_t nbytes = ((uint32_t)b[42] << 24) | ((uint32_t)b[43] << 16) | ((uint32_t)b[44] << 8) | b[45];
			uint32_t frames = ((uint32_t)b[46] << 24) | ((uint32_t)b[47] << 16) | ((uint32_t)b[48] << 8) | b[49];
			int64_t end = fr->poiko_audio_end >= 0 ? fr->poiko_audio_end : fr->rdat.filelen;

			s->active = s->decided = s->info_frame = s->retained_vbri = 1;
			s->mode = nb == 2 ? MPG123_MP3PRO_LC_STEREO : ch == 1 ? MPG123_MP3PRO_MONO : audio_mode == 2 ? MPG123_MP3PRO_DUAL_MONO : MPG123_MP3PRO_STEREO;
			s->lc_stereo = nb == 2;
			s->rate = rate;
			s->channels = ch;
			fr->new_format = 1;
			// VBRI counts physical frames, including this retained silent frame.
			/* Modified by Jukka Poikolainen / Poikosoft | https://www.poikosoft.com */
			if (!(fr->p.flags & MPG123_IGNORE_STREAMLENGTH) && frames && end >= framepos && end - framepos == nbytes && (uint64_t)frames * 4 <= nbytes)
				fr->track_frames = frames;
			return 0;
		}
		/* Allow normal VBRI skipping, then retry detection on first audio frame. */
		return 0;
	}

	int packet_size = pro_current_packet(&s->reservoir, s->packet);

	s->packet_malformed = packet_size == -1;
	s->packet_flush = packet_size == -2;
	s->packet_size = packet_size > 0 ? (unsigned int)packet_size : 0;
	if (!s->decided) {
		int detected = pro_valid_initial(fr, s->packet, s->packet_size);

		s->active = detected != 0;
		s->lc_stereo = detected == 2;
		s->decided = 1;
		if (s->active) {
			s->rate = rate;
			s->channels = ch;
			fr->new_format = 1;
			pro_schedule_lame_drain(fr, head, framepos);
		}
	}
	if (s->active && fr->num < 0)
		s->mode = s->lc_stereo ? MPG123_MP3PRO_LC_STEREO : ch == 1 ? MPG123_MP3PRO_MONO : fr->hdr.mode == 2 ? MPG123_MP3PRO_DUAL_MONO : MPG123_MP3PRO_STEREO;
	if (s->active)
		pro_seek_record(fr);
	return 0;
}
#endif
