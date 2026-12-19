# Poikosoft libmpg123 — Native mp3PRO API

## Build and runtime configuration

The native mp3PRO decoder is integrated into the Poikosoft libmpg123 library. It is not part of the upstream mpg123 API. The supplied build configuration (`src/libmpg123/mp3pro/mp3pro_config.h`) unconditionally defines `MPG123_ENABLE_MP3PRO` as `1`; mp3PRO is therefore compiled into the library. It is **disabled by default for each decoder handle** and must be explicitly enabled before opening or reading a stream. No external AAC or SBR decoder is needed for native mp3PRO. The supplied command-line program enables it by default; this does not change the default for external API callers.

Use the matching headers from `src/include/` and the corresponding library. `mpg123.h` contains the main mp3PRO API. The optional SIMD policy API is declared separately in `mpg123_mp3pro_simd.h`. The separate packet-inspector build flag, `MPG123_ENABLE_MP3PRO_PROBE`, defaults to `0` and is not required for decoding.

## Public declarations

```c
int mpg123_mp3pro_supported(void);
int mpg123_mp3pro_enable(mpg123_handle *mh, int enable);
int mpg123_mp3pro_active(mpg123_handle *mh);
int mpg123_mp3pro_mode(mpg123_handle *mh);
int mpg123_mp3pro_fast_seek(mpg123_handle *mh, int enable);
int mpg123_mp3pro_stats(mpg123_handle *mh, int64_t *rendered,
                        int64_t *concealed);
```

These declarations are exported from the modified `mpg123.h`. Include the actual header instead of redeclaring them in application code.

| Function | Contract |
|---|---|
| `mpg123_mp3pro_supported` | Returns 1 if native decoding is compiled in, otherwise 0. No decoder handle is needed. |
| `mpg123_mp3pro_enable` | Nonzero enables native reconstruction on `mh`; zero disables it. Configure before opening/parsing audio. A request to change enabled state after stream parsing begins fails. The setting persists across normal close/open and stream reset. |
| `mpg123_mp3pro_active` | Returns whether native reconstruction is active for this input. Query after `mpg123_getformat()` or an initial read; support or enable alone does not establish that the stream contains usable mp3PRO. |
| `mpg123_mp3pro_mode` | Returns the detected enhanced-output mode, or `MPG123_MP3PRO_NONE` if not active. Query after format detection. |
| `mpg123_mp3pro_fast_seek` | Nonzero requests optional bounded-history indexed seeking; zero restores default exact replay. Call after enabling mp3PRO, before opening/parsing. |
| `mpg123_mp3pro_stats` | Returns cumulative reconstructed and concealed frame counts through optional `int64_t` output pointers. Counts include applicable seek replay, exclude the silent VBRI information frame, and are not counts of individual PCM samples. |

Configuration and stats calls return `MPG123_OK` on success; invalid configuration or allocation failure returns an error (the handle's detailed code can be queried with `mpg123_errcode()` / `mpg123_strerror()`). A null handle is rejected with `MPG123_BAD_HANDLE`. Enabling can return an allocation error; do not ignore it. The active/mode queries return their data values for valid handles, not the general success code.

### Channel mode enumeration

```c
enum mpg123_mp3pro_modes {
    MPG123_MP3PRO_NONE      = 0,
    MPG123_MP3PRO_MONO      = 1,
    MPG123_MP3PRO_STEREO    = 2,
    MPG123_MP3PRO_LC_STEREO = 3,
    MPG123_MP3PRO_DUAL_MONO = 4
};
```

These modes describe the reconstructed output rather than the MPEG core. In LC-Stereo, the encoded core can be mono while the enhanced audio output is stereo.

## Format negotiation and supported input

Native enhanced decoding requires seekable input, MPEG Layer III low-sampling-frequency core frames, and native `MPG123_ENC_FLOAT_32` PCM output. Internal SBR/QMF reconstruction uses Float64. Allow Float32 at the core and reconstructed rates and both mono/stereo channel counts; do not force mono, a different rate, downsampling or playback-speed changes, or disable frame read-ahead. For ordinary MP3, the normal libmpg123 decoding path remains available.

| MPEG core rate (Hz) | Enhanced rate (Hz) |
|---:|---:|
| 8,000 | 16,000 |
| 11,025 | 22,050 |
| 12,000 | 24,000 |
| 16,000 | 32,000 |
| 22,050 | 44,100 |
| 24,000 | 48,000 |

The lower MPEG-2.5 reconstruction rates were tested with constructed streams; independently encoded real-media coverage is more limited. LC-Stereo is supported at 32, 44.1 and 48 kHz; lower-rate LC is not independently qualified. A valid initial enhancement header is required for activation, and delayed activation is not universally supported. Nonseekable feed mode is not a supported native mp3PRO path. A stream that cannot activate enhancement may be decoded as ordinary core audio; use the actual negotiated format and `mpg123_mp3pro_active()` to distinguish the two.

## C/C++ integration example

This function returns an opened decoder handle and its actual PCM format. Call `mpg123_init()` before creating handles and `mpg123_exit()` after all have been destroyed, checking initialization success. It requires the corresponding Poikosoft library and a seekable input file.

```c
#include <stddef.h>
#include "mpg123.h"
#include "mpg123_mp3pro_simd.h"

static mpg123_handle *open_decoder(const char *path,
                                   long *rate, int *channels)
{
    int err = MPG123_OK;
    int enc = 0;
    const long *rates = NULL;
    size_t nrates = 0;
    mpg123_handle *mh = mpg123_new(NULL, &err);
    if (!mh) return NULL;

    if (!mpg123_mp3pro_supported() ||
        mpg123_mp3pro_enable(mh, 1) != MPG123_OK ||
        mpg123_format_none(mh) != MPG123_OK) goto fail;

    mpg123_rates(&rates, &nrates);
    for (size_t i = 0; i < nrates; ++i) {
        if (mpg123_format(mh, rates[i], MPG123_MONO | MPG123_STEREO,
                          MPG123_ENC_FLOAT_32) != MPG123_OK) goto fail;
    }

    /* Optional: auto is already selected when mp3PRO is enabled. */
    if (mpg123_mp3pro_set_vector_routines(mh, "auto") != MPG123_OK)
        goto fail;

    if (mpg123_open(mh, path) != MPG123_OK ||
        mpg123_getformat(mh, rate, channels, &enc) != MPG123_OK ||
        enc != MPG123_ENC_FLOAT_32) goto fail;

    return mh;
fail:
    mpg123_delete(mh);
    return NULL;
}
```

After opening, query `mpg123_mp3pro_active(mh)` and `mpg123_mp3pro_mode(mh)` if required for display or diagnostics. Use `mpg123_read()` or the existing standard decoding APIs and consume the returned byte count; it may be nonzero even on a status change or end-of-stream. Distinguish `MPG123_DONE`, `MPG123_NEW_FORMAT`, and errors, and re-query format on `MPG123_NEW_FORMAT`. A typical file decoder uses a 256 KiB output buffer and passes actual Float32 PCM to the application. Close and destroy each handle when done. For custom seekable file I/O, use `mpg123_reader64` and `mpg123_open_handle64` with correct 64-bit seek callbacks.

## Gapless decoding and seeking

- When enhanced reconstruction is active, `mpg123_getformat()` returns the full-rate PCM format and `mpg123_spf()` returns 1,152 output samples per MPEG frame. MPEG header information describes the carrier/core.
- `mpg123_length64()`, `mpg123_tell64()` and `mpg123_seek64()` use the output-rate sample timeline. For trusted VBRI/VBRX metadata, the library handles gapless offsets and exact source sample count, including odd lengths. Do not remove encoder delay/padding again from already trimmed PCM. Raw tag delay/padding values may be expressed in core units.
- Exact replay is the default. To enable fast seeking, call `mpg123_mp3pro_fast_seek(mh, 1)` after enabling native decoding and before opening a file. Fast seeking returns the requested sample position, but reconstructed SBR history may differ from sequential decoding. Unsupported index conditions may use exact replay instead.
- Ordinary LAME Info/Xing and iTunSMPB gapless handling remains separate. VBRI without usable gapless metadata does not imply an exact source duration. The normal gapless and ignore-stream-length flags are respected.

## SIMD policy

Declared in `mpg123_mp3pro_simd.h`:

```c
int mpg123_mp3pro_set_vector_routines(mpg123_handle *mh, const char *name);
const char *mpg123_mp3pro_get_vector_routines(mpg123_handle *mh);
```

| Name | Policy |
|---|---|
| `auto` | Highest CPU/OS-supported tier, selected by default upon enabling mp3PRO |
| `none` or `scalar` | Scalar Float64 kernels |
| `sse2` | SSE2-capable profile with scalar fallbacks |
| `avx` | AVX Float64 kernels |
| `avx/fma3` | FMA3-capable profile using exact non-fused AVX kernels |

The setter is optional and must be called after native mp3PRO is enabled and before parsing a stream. Unsupported requests and unknown names return `MPG123_ERR` without changing the existing selection. The getter returns a string describing the actual selected tier, or `NULL` if mp3PRO is not enabled. The AVX/FMA3 tier does not require AVX2. AVX selection checks both CPU capability and OS register-state support. The scalar path is used on non-x86 builds; ordinary MPEG decoding retains its independently selected backend.

## Instance ownership and failure handling

Each decoder handle owns its native stream state, histories, allocation resources and dispatch selection. Use one handle per independent decoding session; do not access the same handle concurrently. No application-side SBR processing is required. Optional index allocation failure may be handled by the internal fallback; mandatory allocation failures must be checked and reported. Inspect `mpg123_mp3pro_stats()` to monitor reconstruction and concealment, rather than assuming every decoded frame contained valid enhancement data.

See [technical changes](POIKOSOFT-LIBMPG123-CHANGES.MD) and the [project introduction](POIKOSOFT-LIBMPG123-README.MD).
