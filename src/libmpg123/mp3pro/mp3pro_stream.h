/*
 libmpg123 mp3PRO Copyright(c) Jukka Poikolainen & Poikosoft
*/
#ifndef POIKO_MP3PRO_STREAM_H
#define POIKO_MP3PRO_STREAM_H

#include "mp3pro_config.h"

#if MPG123_ENABLE_MP3PRO
#include "mp3pro_probe_core.h"
#include "mp3pro_render.h"
#include "mp3pro_lc_stereo.h"

// Compact seek history: deterministic noise phase and LC-Stereo gain after a frame.
// A missing/unsupported frame terminates the usable prefix; exact replay is
// retained as fallback. No PCM or external cache is shared between handles.
struct pro_seek_phase {
	uint16_t phase[2];
	uint32_t anchor;
	double lc_gain;
	int lc_mode;
};

struct mp3pro_stream {
	struct mp3pro_probe_state reservoir;
	struct pro_header header, rendered_header;
	struct pro_history history;
	struct pro_render *render;
	unsigned char packet[PRO_SEGMENT_MAX];
	unsigned int packet_size;
	int packet_malformed, packet_flush, sbr_flush_pending, sbr_off, sbr_error;
	int active, decided, info_frame, retained_vbri;
	int continuity;
	int rate, channels, lc_stereo, lc_mode;
	int scan_in_progress, scan_frames_only, fatal_error;
	int mode, fast_seek, fast_replay, seek_index_attempted;
	int simd_available, simd_tier;
	uint32_t seek_anchor;
	struct pro_seek_phase *seek_phase;
	size_t seek_phase_count, seek_phase_capacity;
	struct pro_header seek_header, seek_render_header;
	struct pro_history seek_history;
	uint16_t seek_phase_value[2];
	double seek_lc_gain;
	int seek_lc_mode, seek_phase_failed;
	struct pro_lc_stereo lc;
	float mono_in[576];
	double mono_out[1152];
	int64_t rendered, concealed;
	double pcm[2304];
	double last[2];
};

void INT123_mp3pro_reset(mpg123_handle *mh, int new_track);

int INT123_mp3pro_active(mpg123_handle *mh);

int INT123_mp3pro_render(mpg123_handle *mh);

void INT123_mp3pro_scan_begin(mpg123_handle *mh);

int64_t INT123_mp3pro_fast_start(mpg123_handle *mh, int64_t frame);

int64_t INT123_mp3pro_seek_forward(mpg123_handle *mh, int64_t current, int64_t target);
#endif
#endif
