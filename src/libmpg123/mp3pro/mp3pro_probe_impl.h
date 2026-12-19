/*
 libmpg123 mp3PRO Copyright(c) Jukka Poikolainen & Poikosoft
*/
/* Optional framing inspection API, independent of PCM decoding. */
int attribute_align_arg mpg123_mp3pro_probe_supported(void) {
	return MPG123_ENABLE_MP3PRO_PROBE ? 1 : 0;
}

int attribute_align_arg mpg123_mp3pro_probe_enable(mpg123_handle *mh, int enable) {
	if (!mh || (enable != 0 && enable != 1))
		return -1;
#if MPG123_ENABLE_MP3PRO_PROBE
	if (mh->mp3pro_probe_enabled != enable) {
		mp3pro_probe_reset(&mh->mp3pro_probe);
		mh->mp3pro_probe_enabled = enable;
	}
	return 0;
#else
	return enable ? - 1 : 0;
#endif
}

int attribute_align_arg mpg123_mp3pro_probe_detected(mpg123_handle *mh) {
	if (!mh)
		return -1;
#if MPG123_ENABLE_MP3PRO_PROBE
	if (mh->mp3pro_probe_enabled)
		return (int)mh->mp3pro_probe.detected;
#endif
	return 0;
}

int attribute_align_arg mpg123_mp3pro_probe_packet(mpg123_handle *mh, struct mpg123_mp3pro_packet *packet) {
	if (!mh || !packet)
		return -1;
	memset(packet, 0, sizeof(*packet));
#if MPG123_ENABLE_MP3PRO_PROBE
	if (mh->mp3pro_probe_enabled && mh->mp3pro_probe.packet_size) {
		packet->frame_offset = mh->mp3pro_probe.packet_offset;
		packet->sample_rate = mh->mp3pro_probe.rate;
		packet->channels = mh->mp3pro_probe.channels;
		packet->size = mh->mp3pro_probe.packet_size;
		memcpy(packet->data, mh->mp3pro_probe.packet, packet->size);
		return 1;
	}
#endif
	return 0;
}
