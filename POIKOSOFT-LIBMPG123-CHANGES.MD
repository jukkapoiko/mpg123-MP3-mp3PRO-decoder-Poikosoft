# Poikosoft libmpg123 — Major technical changes

Poikosoft / Jukka Poikolainen — https://www.poikosoft.com

Changes relative to upstream mpg123, grouped by function. The original source license and applicable third-party notices remain in effect.

## MPEG audio and metadata

- Extended recognition and handling of VBRI, LAME Info/Xing and iTunSMPB metadata. Native LAME delay/padding takes priority over iTunSMPB when both are usable.
- Corrected gapless metadata initialization and sample accounting when Info/Xing frames are encountered again during rescans or seeking. Preserve validated length, encoder delay, padding and ABR classification; optional index allocation failure or explicit index disabling no longer reinitializes this state.
- Added Poikosoft VBRX support in mp3PRO VBRI metadata, with validated exact original output sample count (including odd lengths), delay, padding and seek-table consistency. Treat invalid or absent private metadata as unavailable rather than applying unverified trimming. Standard MPEG metadata and core decoding remain supported.
- Handle recognized external tags and stream boundaries without including non-audio data in audio length estimates; retain the decoder's normal stream scan and resynchronization behavior.

## Native mp3PRO reconstruction

- Integrated native parsing and reconstruction of mp3PRO ancillary information in libmpg123 without a separate external SBR decoder. Standard MP3 decoding remains available on the same library interface.
- Added half-rate SBR reconstruction for supported MPEG-2 and MPEG-2.5 Layer III core rates, doubling the core sample rate. Mono, Stereo, LC-Stereo and Dual Mono output modes. LC-Stereo reconstructs two-channel output from a mono core, including full-rate 48 kHz.
- Float64 QMF/SBR processing with FFT-based transforms, frequency-table generation, envelope/noise dequantization, frequency patching, LPC prediction and chirp, band-energy adjustment, noise/sinusoidal mixing, Wave Coding, limiter-band processing and synthesis. Native PCM output is Float32.
- Added LC-Stereo gain/decorrelation processing, interpolation and wave/spectral source mapping; preserve predictor and envelope references across frames, rebuild overlapping frequency regions and handle crossover transitions.
- Native decoder is compiled into the supplied build; runtime activation remains opt-in per handle. Public detection, mode, seek and statistics functions are declared in `mpg123.h`.

## Exact and accelerated seeking

- Reinitialize the MPEG decoder on each new track, including when reusing an existing handle after a Xing/Info or VBRI metadata frame. This prevents a successful seek or format query followed by a failed PCM read on the reopened stream.
- Full-rate PCM positions and length are reported through the standard API for active enhanced streams; samples per MPEG frame reflect enhanced output.
- Exact backward replay/forward advancement to restore reconstruction history; optional indexed bounded-history fast seeking for faster random access, with exact replay fallback when indexing is unavailable or insufficient.
- Preserve gapless timing and output length across scanning, decoding and seeking, including streams with VBRI/VBRX metadata. Fast-seek sample position is exact but its reconstruction history is not guaranteed identical to sequential decode.

## Error recovery and instance ownership

- Validate extension packet CRC, continuity, supported syntax, bounds and channel/grid configuration before committing reconstruction state. Use frame concealment and independent-envelope recovery where appropriate, maintaining output time and filterbank history.
- Handle missing or damaged enhancement data with core fallback or concealment according to stream state; reject incompatible reconfiguration rather than reporting incorrect successful PCM.
- Per-handle native reconstruction state, including history, coefficient tables, scratch memory, seek information and CPU dispatch. No shared mutable extension caches, locks, atomics or thread-local state introduced. Mandatory allocation failures propagate as decoder errors; optional indexing can fall back.

## Float64 SIMD and exact optimization

- Automatic per-handle scalar/SSE2/AVX/AVX-FMA3 selection, with optional explicit SIMD policy in `mpg123_mp3pro_simd.h`. Check CPU and OS state before selecting AVX; retain scalar fallback. Ordinary MPEG decoding uses its separate upstream backend.
- Accelerated 64/128-point FFT, LPC covariance, analysis and synthesis windows, complex rotations, band-energy calculations, gain/noise square roots, and spectral mixing. Use scalar FFT/LPC for the SSE2 tier where measured faster. AVX/FMA3 deliberately reuses non-fused AVX kernels to maintain exact rounding.
- Precompute FFT bit reversal, twiddles, window layouts, envelope fade and wave invariants; replace bit-at-a-time packet field extraction with bounded field extraction. No new per-frame heap allocation.
- Preserve scalar Float64 operation/reduction ordering for exact PCM equivalence, and retain the Visual Studio solution with renderer-specific SIMD build options.

## Redistribution and command line

- Enable mp3PRO by default in the command-line application; retain the explicit core-only option. Preserve the library per-handle default.
- Select native Float32 synthesis for active mp3PRO even with mixed format capabilities, and convert at the CLI output boundary when required. Ordinary MP3 synthesis is unchanged.
- Build the mp3PRO backend directly using the normal GNU make/Autotools build. Retain the native Visual Studio project and include the command-line target.

