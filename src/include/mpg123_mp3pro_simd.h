/*
 * Added by Jukka Poikolainen / Poikosoft | https://www.poikosoft.com
 * Optional per-handle native mp3PRO SIMD policy API. Static library API.
 */
 
/*
  mp3PRO Copyright(c) Jukka Poikolainen & Poikosoft https://www.poikosoft.com
*/
#ifndef MPG123_MP3PRO_SIMD_H
#define MPG123_MP3PRO_SIMD_H
#include "mpg123.h"
#ifdef __cplusplus
extern "C" {
#endif

/* Call after mpg123_mp3pro_enable(mh,1), before opening the stream.
 * "auto" (default), "none" (or "scalar"), "sse2", "avx", "avx/fma3".
 * Unsupported explicit requests return MPG123_ERR without changing policy.
 * This only changes native mp3PRO extension routines, never the MP3 core.
 * The FMA3 profile can reuse non-fused AVX routines for exact PCM.
 */
MPG123_EXPORT int mpg123_mp3pro_set_vector_routines(mpg123_handle *mh, const char *name);
/* Return the selected profile name, or NULL if native mp3PRO is not enabled. */
MPG123_EXPORT const char *mpg123_mp3pro_get_vector_routines(mpg123_handle *mh);

#ifdef __cplusplus
}
#endif
#endif
