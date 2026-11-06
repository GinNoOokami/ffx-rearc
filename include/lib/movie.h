#ifndef MOVIE_H
#define MOVIE_H

#include <sdk/libcdvd.h>

#include "common.h"

typedef struct {
    /* 0x00000 */ u8 pad[0x5075D];
    /* 0x5075D */ s8 unk5075D;
} MovieCtx;

// moviefunc.ac
s32 func_0015A530(void);
void func_0015A6A8(MovieCtx* ctx);

// movie_cd.c
sceCdRMode* func_0015B320(void);
void func_0015B330(void);
s32 func_0015B348(MovieCtx* ctx);
s32 func_0015B3F8(s32 arg0);
s32 func_0015B830(void);

// movie_str.c
void func_0015C7E8(void);
void func_0015DD98(void);

#endif
