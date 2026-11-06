#ifndef SASA_H
#define SASA_H

#include "common.h"

// Functions the lib files call across files (and game code calls into). Struct types stay in their
// area headers (lib/movie.h, lib/libmscd.h, ...).

// moviefunc.ac

// movie_err: called with an expression or message string, a file name and a line number
// ("fd >= 0", "read_debug.c", 0x14D; "PcFileTblSet  DVD MODE ONLY", "libmscd.c", 0x20C)
void movie_err(const char* expr, const char* file, s32 line);

// movie_str.c

void func_001608B0(void);

#endif
