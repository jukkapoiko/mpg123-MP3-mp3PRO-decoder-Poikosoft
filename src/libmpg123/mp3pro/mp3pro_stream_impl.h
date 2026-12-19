/*
 libmpg123 mp3PRO Copyright(c) Jukka Poikolainen & Poikosoft
*/
/* Optional native mp3PRO integration; core decoder ABI remains unchanged. */
#include "../mpg123lib_intern.h"
#include "mp3pro_config.h"
#include "mp3pro_simd_cpu.h"
#include "../../include/mpg123_mp3pro_simd.h"

#if MPG123_ENABLE_MP3PRO
#include "mp3pro_stream.h"

void INT123_mp3pro_reset(mpg123_handle *mh, int new_track) {
	struct mp3pro_stream *s = mh->mp3pro;

	if (!s)
		return;
	pro_render_close(s->render);
	s->render = NULL;
	memset(&s->reservoir, 0, sizeof(s->reservoir));
	s->reservoir.next_offset = -1;
	memset(&s->history, 0, sizeof(s->history));
	memset(&s->header, 0, sizeof(s->header));
	memset(&s->rendered_header, 0, sizeof(s->rendered_header));
	memset(s->last, 0, sizeof(s->last));
	memset(&s->lc, 0, sizeof(s->lc));
	s->lc_mode = 0;
	s->fatal_error = 0;
	s->fast_replay = 0;
	s->packet_size = 0;
	s->packet_malformed = s->packet_flush = 0;
	s->sbr_off = 1;
	s->continuity = 1;
	s->sbr_error = s->sbr_flush_pending = 0;
	s->info_frame = 0;
	if (new_track) {
		s->active = s->decided = s->rate = s->channels = s->lc_stereo = s->retained_vbri = 0;
		s->rendered = s->concealed = 0;
		s->scan_in_progress = s->scan_frames_only = 0;
		s->mode = MPG123_MP3PRO_NONE;
		s->seek_index_attempted = 0;
		free(s->seek_phase);
		s->seek_phase = NULL;
		s->seek_phase_count = s->seek_phase_capacity = 0;
	}
}

int INT123_mp3pro_active(mpg123_handle *mh) {
	return mh->mp3pro && mh->mp3pro->active;
}

void INT123_mp3pro_scan_begin(mpg123_handle *mh) {
	struct mp3pro_stream *s = mh->mp3pro;

	s->seek_phase_count = 0;
	s->seek_phase_failed = 0;
	s->seek_index_attempted = s->fast_seek;
	s->seek_anchor = 0;
	memset(&s->seek_header, 0, sizeof(s->seek_header));
	memset(&s->seek_render_header, 0, sizeof(s->seek_render_header));
	memset(&s->seek_history, 0, sizeof(s->seek_history));
	memset(s->seek_phase_value, 0, sizeof(s->seek_phase_value));
	s->seek_lc_gain = 0;
	s->seek_lc_mode = 0;
	memset(&s->reservoir, 0, sizeof(s->reservoir));
	s->reservoir.next_offset = -1;
	s->scan_in_progress = 1;
	s->scan_frames_only = !s->fast_seek;

	// The retained silent VBRI frame does not advance SBR noise or QMF state.
	// Index its physical frame position without parsing it as an SBR packet.
	if (s->fast_seek && s->retained_vbri) {
		if (!s->seek_phase) {
			s->seek_phase = (struct pro_seek_phase *)malloc(1024 * sizeof(*s->seek_phase));
			if (!s->seek_phase) {
				s->seek_phase_failed = 1;
				return;
			}
			s->seek_phase_capacity = 1024;
		}
		memset(s->seek_phase, 0, sizeof(*s->seek_phase));
		s->seek_phase_count = 1;
	}
}

int64_t INT123_mp3pro_fast_start(mpg123_handle *mh, int64_t frame) {
	struct mp3pro_stream *s = mh->mp3pro;

	if (!s || !s->fast_seek || s->scan_in_progress || frame <= 256 || (uint64_t)frame >= s->seek_phase_count)
		return 0;

	// Begin before a complete header with independent first envelope/noise
	// values. This guarantees a valid startup even for sparse header updates.
	uint32_t anchor = s->seek_phase[frame - 256].anchor;

	return anchor > 2 ? (int64_t)anchor - 2 : 0;
}

// Restore only deterministic phase state during bounded pre-roll. The normal
// filterbanks/predictors still process actual samples, and no global state is used.
static void fast_phase(mpg123_handle *mh) {
	struct mp3pro_stream *s = mh->mp3pro;

	if (!s->fast_replay || !s->render || mh->num < 0 || mh->num >= mh->firstframe || (uint64_t)mh->num >= s->seek_phase_count)
		return;
	pro_render_set_phase(s->render, s->seek_phase[mh->num].phase);
}

static int finite_pcm(const float *pcm, size_t count) {
	size_t i;

	for (i = 0; i < count; ++i) {
		uint32_t v;

		memcpy(&v, pcm + i, 4);
		if ((v & 0x7fffffffu) >= 0x7f800000u)
			return 0;
	}
	return 1;
}

static int finite_pcm64(const double *pcm, size_t count) {
	for (size_t i = 0; i < count; ++i) {
		uint64_t v;

		memcpy(&v, pcm + i, sizeof(v));
		if ((v & UINT64_C(0x7fffffffffffffff)) >= UINT64_C(0x7ff0000000000000))
			return 0;
		// Also reject magnitudes that cannot be represented by the Float32 API.
		if ((v & UINT64_C(0x7fffffffffffffff)) > UINT64_C(0x47efffffe0000000))
			return 0;
	}
	return 1;
}

// Last-resort fallback when no usable QMF state exists. This interpolation
// preserves sample count, but cannot preserve the QMF delay.
static void conceal(struct mp3pro_stream *s, const float *in) {
	int i, c, n = s->channels;

	for (i = 0; i < 576; ++i)
		for (c = 0; c < n; ++c) {
			double x = in[i * n + c];

			s->pcm[(2 * i) * n + c] = 0.5 * s->last[c] + 0.5 * x;
			s->pcm[(2 * i + 1) * n + c] = x;
			s->last[c] = x;
		}
}

// Shared state machine for all native mp3PRO modes. Off frames do not
// commit reference values. Packet/history updates are transactional.
static int render_audio(mpg123_handle *mh, const float *in, double *out) {
	struct mp3pro_stream *s = mh->mp3pro;
	int ch = s->channels;
	struct pro_packet p;
	struct pro_quantized q;

	if (s->info_frame) {
		memset(out, 0, (size_t)1152 * ch * sizeof(double));
		return MPG123_OK;
	}
	if (!finite_pcm(in, 576 * ch))
		goto fallback;
	// An explicit three-byte flush marker is distinct from an absent packet.
	if (s->packet_flush && !s->sbr_off && s->render)
		goto flush;
	if (!s->packet_size && !s->packet_malformed)
		s->sbr_off = 1;
	if (s->packet_size) {
		struct pro_header h = s->header;
		struct pro_history history = s->history;

		if (pro_parse_continuity(1, &h, s->packet, s->packet_size, s->rate * 2, ch, &p, &s->continuity) == 1) {
			if (s->sbr_off && !p.update)
				goto off;
			if (p.update)
				s->sbr_off = 0;

			int independent = 1;

			for (int c = 0; c < ch; ++c)
				if (p.ch[c].dt[0])
					independent = 0;
			if (s->sbr_error && !independent)
				goto bad;
			if (pro_quantize(1, &history, &p, &q) != 1)
				goto bad;

			int mode = p.lc_frame ? p.header.lc : 0;

			if (s->lc_stereo)
				p.header.lc = p.lc_frame = 0;
			if (!s->render) {
				int memory_error = 0;

				s->render = pro_render_open_simd(&p.header, &memory_error, s->simd_tier);
				if (memory_error) {
					s->fatal_error = mh->err = MPG123_OUT_OF_MEM;
					return MPG123_ERR;
				}
			} else if (!pro_render_reconfigure(s->render, &p.header)) {
				s->sbr_off = 1;
				goto off;
			}
			if (s->render && pro_render_frame(1, s->render, &p, &q, in, 576 * ch, out, 1152 * ch) == 1 &&
				finite_pcm64(out, 1152 * ch)) {
				s->header = h;
				s->history = history;
				s->lc_mode = mode;
				s->rendered_header = p.header;
				s->sbr_off = s->sbr_error = s->sbr_flush_pending = 0;
				if (s->rendered < INT64_MAX)
					++s->rendered;
				return MPG123_OK;
			}
			s->sbr_off = 1;
			goto off;
		}
	}
	if (s->sbr_off)
		goto off;
bad:
	if (s->sbr_flush_pending)
		goto flush;
	// CRC/reader/value errors keep SBR active and step quantizer history.
	s->sbr_error = 1;
	if (s->concealed < INT64_MAX)
		++s->concealed;
	if (s->render && pro_quantize_conceal(&s->history, &p, &q) == 1) {
		if (s->lc_stereo)
			p.header.lc = 0;
		if (pro_render_frame(1, s->render, &p, &q, in, 576 * ch, out, 1152 * ch) == 1 && finite_pcm64(out, 1152 * ch))
			return MPG123_OK;
	}
	if (s->render && pro_render_conceal(s->render, in, 576 * ch, out, 1152 * ch) == 1 && finite_pcm64(out, 1152 * ch))
		return MPG123_OK;
	goto fallback;
flush:
	// After a flush marker, use the flush path until an independent packet arrives.
	s->sbr_flush_pending = 1;
	memset(&s->history, 0, sizeof(s->history));
	if (s->concealed < INT64_MAX)
		++s->concealed;
	if (s->render && pro_render_conceal(s->render, in, 576 * ch, out, 1152 * ch) == 1 && finite_pcm64(out, 1152 * ch))
		return MPG123_OK;
	goto fallback;
off:
	s->sbr_flush_pending = 0;
	if (s->concealed < INT64_MAX)
		++s->concealed;
	if (s->render && pro_render_off(s->render, in, 576 * ch, out, 1152 * ch) == 1 && finite_pcm64(out, 1152 * ch))
		return MPG123_OK;
fallback:
	pro_render_close(s->render);
	s->render = NULL;
	s->sbr_off = 1;
	if (finite_pcm(in, 576 * ch)) {
		conceal(s, in);
		if (out != s->pcm)
			memcpy(out, s->pcm, (size_t)1152 * ch * sizeof(double));
	} else
		memset(out, 0, (size_t)1152 * ch * sizeof(double));
	return MPG123_OK;
}

int INT123_mp3pro_render(mpg123_handle *mh) {
	struct mp3pro_stream *s = mh->mp3pro;
	int ch = s->channels, nc = s->lc_stereo ? 2 : ch;
	size_t bytes = (size_t)1152 * nc * sizeof(float);
	const float *in = (const float *)mh->buffer.data;

	if (s->fatal_error) {
		mh->err = s->fatal_error;
		mh->buffer.fill = 0;
		return MPG123_ERR;
	}
	if (ch < 1 || ch > 2 || mh->buffer.size < bytes || mh->buffer.fill != bytes / 2) {
		mh->buffer.fill = 0;
		mh->err = MPG123_BAD_DECODER_SETUP;
		return MPG123_ERR;
	}
	if (s->lc_stereo) {
		for (int i = 0; i < 576; ++i)
			s->mono_in[i] = in[2 * i];
		in = s->mono_in;
	}
	if (render_audio(mh, in, s->lc_stereo ? s->mono_out : s->pcm) != MPG123_OK) {
		mh->buffer.fill = 0;
		return MPG123_ERR;
	}
	fast_phase(mh);
	for (int c = 0; c < ch; ++c)
		s->last[c] = in[575 * ch + c];
	if (s->lc_stereo) {
		if (s->fast_replay && mh->num == mh->ignoreframe && mh->num > 0 && (uint64_t)mh->num <= s->seek_phase_count) {
			s->lc.gain = s->seek_phase[mh->num - 1].lc_gain;
			s->lc.prev_mode = s->seek_phase[mh->num - 1].lc_mode;
		}
		pro_lc_stereo_apply(&s->lc, s->rate * 2, s->lc_mode, s->mono_out, s->pcm);
	}
	if (!finite_pcm64(s->pcm, (size_t)1152 * nc)) {
		memset(s->pcm, 0, (size_t)1152 * nc * sizeof(double));
		memset(&s->lc, 0, sizeof(s->lc));
	}

	// Single Float32 rounding at the public PCM output boundary.
	float *dst = (float *)mh->buffer.data;

	for (int i = 0; i < 1152 * nc; ++i)
		dst[i] = (float)s->pcm[i];
	mh->buffer.fill = bytes;
	return MPG123_OK;
}

// Discard decoded PCM from the live decoder on forward seeks. Unlike jumping
// to an indexed frame, this preserves differential, QMF and stereo history.
// Backward seeks still replay from the beginning for sample accuracy.
int64_t INT123_mp3pro_seek_forward(mpg123_handle *mh, int64_t current, int64_t target) {
	unsigned char discard[16384];
	const size_t frame_bytes = (size_t)mh->af.channels * sizeof(float);
	int format_changes = 0;

	while (current < target) {
		int64_t remaining = target - current;
		size_t samples = remaining > (int64_t)(sizeof(discard) / frame_bytes) ?
			sizeof(discard) / frame_bytes : (size_t)remaining;
		size_t done = 0;
		int ret = mpg123_read(mh, discard, samples * frame_bytes, &done);

		if (done % frame_bytes || done > samples * frame_bytes)
			return MPG123_ERR;
		current += (int64_t)(done / frame_bytes);
		if (ret == MPG123_NEW_FORMAT && ++format_changes <= 1)
			continue;
		if (ret == MPG123_DONE)
			return current;
		if (ret != MPG123_OK || !done)
			return MPG123_ERR;
	}

	return current;
}
#endif

int attribute_align_arg mpg123_mp3pro_supported(void) {
	return MPG123_ENABLE_MP3PRO ? 1 : 0;
}

int attribute_align_arg mpg123_mp3pro_enable(mpg123_handle *mh, int enable) {
	if (!mh)
		return MPG123_BAD_HANDLE;
#if MPG123_ENABLE_MP3PRO
	if (!!mh->mp3pro == !!enable)
		return MPG123_OK;
	if (mh->num >= 0 || mh->firsthead) {
		mh->err = MPG123_BAD_PARAM;
		return MPG123_ERR;
	}
	if (enable) {
		mh->mp3pro = (struct mp3pro_stream *)calloc(1, sizeof(*mh->mp3pro));
		if (!mh->mp3pro) {
			mh->err = MPG123_OUT_OF_MEM;
			return MPG123_ERR;
		}
		mh->mp3pro->simd_available = pro_simd_detect();
		mh->mp3pro->simd_tier = mh->mp3pro->simd_available;
		mh->mp3pro->reservoir.next_offset = -1;
		mh->mp3pro->continuity = 1;
	} else {
		INT123_mp3pro_reset(mh, 1);
		free(mh->mp3pro);
		mh->mp3pro = NULL;
	}
	return MPG123_OK;
#else
	if (!enable)
		return MPG123_OK;
	mh->err = MPG123_BAD_PARAM;
	return MPG123_ERR;
#endif
}

int attribute_align_arg mpg123_mp3pro_active(mpg123_handle *mh) {
	if (!mh)
		return MPG123_BAD_HANDLE;
#if MPG123_ENABLE_MP3PRO
	return INT123_mp3pro_active(mh);
#else
	return 0;
#endif
}

int attribute_align_arg mpg123_mp3pro_mode(mpg123_handle *mh) {
	if (!mh)
		return MPG123_BAD_HANDLE;
#if MPG123_ENABLE_MP3PRO
	if (INT123_mp3pro_active(mh))
		return mh->mp3pro->mode;
#endif
	return MPG123_MP3PRO_NONE;
}

int attribute_align_arg mpg123_mp3pro_fast_seek(mpg123_handle *mh, int enable) {
	if (!mh)
		return MPG123_BAD_HANDLE;
#if MPG123_ENABLE_MP3PRO
	if (mh->mp3pro) {
		if (mh->mp3pro->fast_seek == !!enable)
			return MPG123_OK;
		if (mh->num >= 0 || mh->firsthead) {
			mh->err = MPG123_BAD_PARAM;
			return MPG123_ERR;
		}
		mh->mp3pro->fast_seek = !!enable;
		return MPG123_OK;
	}
#endif
	if (!enable)
		return MPG123_OK;
	mh->err = MPG123_BAD_PARAM;
	return MPG123_ERR;
}

int attribute_align_arg mpg123_mp3pro_stats(mpg123_handle *mh, int64_t *rendered, int64_t *concealed) {
	if (!mh)
		return MPG123_BAD_HANDLE;
	if (rendered)
		*rendered = 0;
	if (concealed)
		*concealed = 0;
#if MPG123_ENABLE_MP3PRO
	if (mh->mp3pro) {
		if (rendered)
			*rendered = mh->mp3pro->rendered;
		if (concealed)
			*concealed = mh->mp3pro->concealed;
	}
#endif
	return MPG123_OK;
}


/* Added by Jukka Poikolainen / Poikosoft | https://www.poikosoft.com */
int attribute_align_arg mpg123_mp3pro_set_vector_routines(mpg123_handle *mh, const char *name) {
	if(!mh)
		return MPG123_BAD_HANDLE;
#if MPG123_ENABLE_MP3PRO
	if(mh->mp3pro && name && mh->num < 0 && !mh->firsthead) {
		struct mp3pro_stream *s = mh->mp3pro;
		int tier = -1;

		if(!strcmp(name, "auto"))
			tier = s->simd_available;
		else if(!strcmp(name, "none") || !strcmp(name, "scalar"))
			tier = PRO_SIMD_SCALAR;
		else if(!strcmp(name, "sse2"))
			tier = PRO_SIMD_SSE2;
		else if(!strcmp(name, "avx"))
			tier = PRO_SIMD_AVX;
		else if(!strcmp(name, "avx/fma3"))
			tier = PRO_SIMD_AVX_FMA3;

		if(tier >= 0 && tier <= s->simd_available) {
			s->simd_tier = tier;
			return MPG123_OK;
		}
	}
#endif
	mh->err = MPG123_BAD_PARAM;
	return MPG123_ERR;
}

const char *attribute_align_arg mpg123_mp3pro_get_vector_routines(mpg123_handle *mh) {
#if MPG123_ENABLE_MP3PRO
	if(mh && mh->mp3pro) {
		switch(mh->mp3pro->simd_tier) {
		case PRO_SIMD_SCALAR: return "none";
		case PRO_SIMD_SSE2: return "sse2";
		case PRO_SIMD_AVX: return "avx";
		case PRO_SIMD_AVX_FMA3: return "avx/fma3";
		}
	}
#endif
	return NULL;
}
