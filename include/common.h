#ifndef COMMON_H
#define COMMON_H

#include <stddef.h>

#include "include_asm.h"

#define ALIGN(x, a) (((x) + (a) - 1) & ~((a) - 1))
#define ALIGN_16(x) (ALIGN(x, 16))
#define ALIGN_32(x) (ALIGN(x, 32))
#define ALIGN_64(x) (ALIGN(x, 64))

#define ROUND_UP(val, x) (((val) + ((x) - 1)) / (x) * (x))
#define ROUND_DOWN(val, x) ((val) / (x) * (x))

#define CD_SECTOR_SIZE 2048

/* Signed integers */
typedef signed char s8;
typedef short s16;
typedef int s32;
typedef long s64;
typedef int s128 __attribute__((mode(TI))); /* 128-bit (EE registers, lq/sq) */

/* Unsigned integers */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long u64;
typedef unsigned int u128 __attribute__((mode(TI)));

/* Floating point */
typedef float f32;
typedef double f64;

// Store the return address held in ra before another call overwrites it.
// t7 is the temporary pointer register used by this capture sequence.
static inline void GetReturnAddress(s32* address) {
    __asm__("move $15, %0\n\tsw $31, 0($15)" : : "r"(address) : "t7", "memory");
}

static inline void dbgBreak(void) { asm("break 0\n\t"); }

#define OVERLAY_MEM_ADDR ((u8*)0x01B00000)

#endif
