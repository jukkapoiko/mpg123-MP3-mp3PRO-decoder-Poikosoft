/* Native Windows configuration for mpg123 1.34.1. */
#ifndef MPG123_WINDOWS_CONFIG_H
#define MPG123_WINDOWS_CONFIG_H
#define ACCURATE_ROUNDING 1
#define ASMALIGN_BALIGN 1
#define FRAME_INDEX 1
#define GAPLESS 1
#define HAVE_ATOLL 1
#define HAVE__SETMODE 1
#define HAVE_INTTYPES_H 1
#define HAVE_LOCALE_H 1
#define HAVE_SETLOCALE 1
#define HAVE_SIGNAL_H 1
#define HAVE_STRERROR 1
#define HAVE_STRTOK_S 1
#define HAVE_SYS_STAT_H 1
#define HAVE_SYS_TYPES_H 1
#define HAVE_WINDOWS_H 1
#define IEEE_FLOAT 1
#define INDEX_SIZE 1000
#define PACKAGE_NAME "mpg123"
#define PACKAGE_VERSION "1.34.1"
#define PKGLIBDIR "lib/mpg123"
#define SIZEOF_OFF_T 4
#define USE_NEW_HUFFTABLE 1
#define WANT_WIN32_UNICODE 1
#define WANT_WIN32_FIFO 1
#define strcasecmp _stricmp
#define strncasecmp _strnicmp
#ifdef MPG123_CLI_NATIVE
#define DEFAULT_OUTPUT_MODULE "win32"
#define FIFO 1
#else
#define DEFAULT_OUTPUT_MODULE ""
#endif
#define LT_MODULE_EXT ".dll"
#if defined(_MSC_VER) && !defined(__ASSEMBLER__)
#pragma comment(lib, "Shlwapi.lib")
#endif
#endif
