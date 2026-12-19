/* Native Visual Studio link/dispatch/decode smoke test. LGPL-2.1. */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include "mpg123.h"

static int decode(const char *path, const char *decoder, int encoding, const char *output)
{
    mpg123_handle *mh;
    int err = MPG123_OK, rc, status = 1, channels, actual_encoding;
    long rate;
    const long *rates;
    size_t nrates, i, done;
    unsigned char pcm[65536];
    uint64_t bytes = 0, hash = UINT64_C(14695981039346656037);
    FILE *fp = NULL;

    mh = mpg123_new(decoder, &err);
    if (!mh) {
        fprintf(stderr, "mpg123_new: %s\n", mpg123_plain_strerror(err));
        return 1;
    }
    if (mpg123_format_none(mh) != MPG123_OK) goto fail;
    mpg123_rates(&rates, &nrates);
    for (i = 0; i < nrates; ++i)
        if (mpg123_format(mh, rates[i], MPG123_MONO | MPG123_STEREO, encoding) != MPG123_OK) goto fail;
    if (mpg123_open64(mh, path) != MPG123_OK) goto fail;
    if (output && !(fp = fopen(output, "wb"))) {
        perror(output);
        goto cleanup;
    }
    for (;;) {
        done = 0;
        rc = mpg123_read(mh, pcm, sizeof(pcm), &done);
        if (rc == MPG123_NEW_FORMAT) {
            if (mpg123_getformat(mh, &rate, &channels, &actual_encoding) != MPG123_OK) goto fail;
            printf("Decoder: %s; %ld Hz; %d channel(s); encoding 0x%x\n", mpg123_current_decoder(mh), rate, channels, actual_encoding);
        }
        if (fp && fwrite(pcm, 1, done, fp) != done) { perror(output); goto cleanup; }
        for (i = 0; i < done; ++i) { hash ^= pcm[i]; hash *= UINT64_C(1099511628211); }
        bytes += done;
        if (rc == MPG123_DONE) break;
        if (rc != MPG123_OK && rc != MPG123_NEW_FORMAT) goto fail;
        if (rc == MPG123_OK && !done) { fprintf(stderr, "No decode progress\n"); goto cleanup; }
    }
    if (!bytes) { fprintf(stderr, "No PCM decoded\n"); goto cleanup; }
    printf("PCM bytes: %llu; FNV-1a64: %016llx\n", (unsigned long long)bytes, (unsigned long long)hash);
    status = 0;
    goto cleanup;
fail:
    fprintf(stderr, "Decode error: %s\n", mpg123_strerror(mh));
cleanup:
    if (fp && fclose(fp)) status = 1;
    mpg123_delete(mh);
    return status;
}

int main(int argc, char **argv)
{
    const char **p;
    mpg123_handle *mh;
    int err, rc = 0, encoding = MPG123_ENC_FLOAT_32;
    if (mpg123_init() != MPG123_OK) return 1;
    printf("Compiled decoders:");
    for (p = mpg123_decoders(); p && *p; ++p) printf(" %s", *p);
    printf("\nSupported decoders:");
    for (p = mpg123_supported_decoders(); p && *p; ++p) printf(" %s", *p);
    printf("\n");
    mh = mpg123_new(NULL, &err);
    if (!mh) { mpg123_exit(); return 1; }
    printf("Automatic decoder: %s\n", mpg123_current_decoder(mh));
    mpg123_delete(mh);
    if (argc > 3) {
        if (!strcmp(argv[3], "s16")) encoding = MPG123_ENC_SIGNED_16;
        else if (!strcmp(argv[3], "s24")) encoding = MPG123_ENC_SIGNED_24;
        else if (!strcmp(argv[3], "s32")) encoding = MPG123_ENC_SIGNED_32;
        else if (strcmp(argv[3], "f32")) { fprintf(stderr, "Unknown format\n"); mpg123_exit(); return 2; }
    }
    if (argc > 1) rc = decode(argv[1], argc > 2 && strcmp(argv[2], "auto") ? argv[2] : NULL, encoding, argc > 4 ? argv[4] : NULL);
    else printf("Usage: mpg123-smoke input.mp3 [auto|generic|generic_dither|x86-64|AVX] [f32|s16|s24|s32] [output.raw]\n");
    mpg123_exit();
    return rc;
}
