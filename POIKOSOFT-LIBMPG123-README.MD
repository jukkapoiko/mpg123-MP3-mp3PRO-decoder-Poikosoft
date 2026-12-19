# Poikosoft libmpg123

**Native mp3PRO decoding. Float64 reconstruction. Bit-Exact SIMD acceleration.**

Poikosoft libmpg123 extends the established open-source mpg123 MPEG audio decoding library with an integrated mp3PRO decoder, accurate gapless handling and optimized digital signal processing. Developed by Jukka Poikolainen at [Poikosoft](https://www.poikosoft.com), the project combines conventional MPEG audio compatibility with enhanced-bandwidth reconstruction, independent decoder instances and a straightforward C API.

## Native mp3PRO

mp3PRO combines a standard MPEG Layer III core with Spectral Band Replication (SBR). Poikosoft libmpg123 decodes the core and reconstructs the enhancement information internally, including Wave Coding and LC-Stereo. No separate SBR decoder SDK is needed at runtime.

- Mono, Stereo, LC-Stereo and Dual Mono reconstruction, including enhanced 32, 44.1 and 48 kHz output.
- Double-precision (Float64) QMF analysis/synthesis, SBR reconstruction and associated signal processing, with native Float32 PCM output.
- Supported lower MPEG-2.5 core rates also reconstruct at twice the core rate; lower-rate commercial stream coverage is less extensive.
- Native mp3PRO is compiled into the supplied library, but disabled per handle until explicitly enabled with `mpg123_mp3pro_enable(mh, 1)` before opening the input. The supplied public headers expose mode detection, fast seeking, statistics and optional SIMD policy. Ordinary MP3 decoding continues through the standard interface.

## Command-line decoder and builds

The `mpg123` command-line application automatically enables native mp3PRO
before opening the input. The public library's per-handle default remains
disabled for application compatibility. Use `--no-mp3pro` for core-only
decoding, or `--mp3pro` to explicitly enable native decoding again.

```sh
mpg123 -w decoded.wav input.mp3
mpg123 -e f32 -w enhanced-float.wav input.mp3
mpg123 --no-mp3pro -w core.wav input.mp3
```

The native mp3PRO output is Float32; ordinary CLI PCM output encoding is
negotiated separately (default signed 16-bit WAV/raw). Explicit `-e f32`
preserves native PCM exactly. Integer conversion uses libsyn123. Enhanced
decoding retains the library's existing seekable-file and native-format
limitations; not all streaming and forced-rate/channel options support it.

For Linux, install GCC including its C++17 frontend and GNU make. From
the source root:

```sh
mkdir build-release
cd build-release
../configure --enable-shared --enable-static
make -j4
make install
```

The CLI is under `src/mpg123` in the build tree. No separate SBR library
or backend build step is required. `make dist` produces the complete
redistribution source tarball. The original CMake port remains included.

On Windows, open `mpg123.sln` with the original library toolsets
(Win32 MSVC v143 and x64 Intel C++ Compiler 2025). The added `mpg123-cli`
project links the native static library and a local-file/waveOut frontend.
Windows executable/link verification requires the native toolchain.

## Precision and performance

The mp3PRO processing engine automatically selects the best supported scalar, SSE2, AVX or AVX/FMA3 tier. The Float64 optimized kernels preserve operation order where necessary for the tested PCM to remain bit-identical to scalar reconstruction. The AVX/FMA3 tier deliberately uses non-fused AVX arithmetic to preserve rounding.

| Fixture | Scalar optimization | SSE2 | AVX | AVX/FMA3 |
|---|---:|---:|---:|---:|
| Long stream | +15.8% | +24.6% | +49.2% | +62.4% |
| LC-Stereo | +16.6% | +24.2% | +53.6% | +43.1% |
| Conventional stereo | +15.6% | +22.8% | +60.2% | +62.9% |
| Mono | +18.9% | +25.6% | +47.3% | +58.4% |

Measured decoded-audio throughput gain versus the preceding scalar implementation on AMD EPYC x86-64, Linux/GCC, median of repeated single-CPU measurements. AVX and AVX/FMA3 share the same exact kernels; timing differences reflect measurement variation. Workload and platform affect actual performance, and these are not native Windows measurements.

## Accurate audio timing

- Standard LAME Info/Xing and iTunSMPB gapless metadata handling.
- Native mp3PRO VBRI support and Poikosoft VBRX metadata compatibility with LAME-X, including exact source sample counts and gapless reconstruction.
- Full-output-rate sample counts for enhanced decoding, including odd source lengths encoded in VBRX.
- Exact seeking and optional accelerated indexed seeking, while protecting previously validated metadata on rescans.

## Application integration

The existing mpg123 C API and Visual Studio solution are retained. For enhanced decoding, use a seekable input and negotiate native Float32 PCM at both the core and enhanced sample rates. The optional mp3PRO SIMD header gives advanced applications control over selection; the default is automatic. No additional application-side SBR processing is necessary.

| Document | Description |
|---|---|
| [POIKOSOFT-LIBMPG123-CHANGES.MD](POIKOSOFT-LIBMPG123-CHANGES.MD) | Technical changes, algorithms, compatibility and validation |
| [POIKOSOFT-LIBMPG123-MP3PRO-API.MD](POIKOSOFT-LIBMPG123-MP3PRO-API.MD) | Public API declarations, configuration, integration example and seeking semantics |

## Credits and licensing

Based on the [mpg123 Project](https://www.mpg123.org/), with acknowledgment to its authors and contributors. Poikosoft additions and modifications by **Jukka Poikolainen / Poikosoft**. Refer to the source distribution for all applicable licenses and notices, including third-party codec tables and implementation references.

https://www.poikosoft.com
