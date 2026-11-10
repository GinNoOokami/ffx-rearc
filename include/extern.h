#ifndef EXTERN_H
#define EXTERN_H

/* Declarations for code whose source file isn't split yet, grouped by area. Move each group to its
 * owner's header once that file exists. */

#include "common.h"
#include "lib/libmscd.h"
#include "lib/sa_task.h"
#include "lib/sasa.h"

/* SDK: kernel */
void FlushCache(s32);

/* main program */
/*?*/ void func_00103828();
void* func_001038F8();
void func_0010E338(void);
s32 func_00116068(void);
void func_00119028(s32);
void func_00119038(s32);
char* func_0011A330(s32);
s32 func_0011A470();
const char* func_0011A480(void); // returns "sugimoto"
void func_0011A538(s32* out);
void func_0011A5A0(s32, s32);
u16 func_0011FD70(u16 code);

// 0x126108-0x157778: not split yet, before moviefunc.ac (event script VM and native functions)
s32 func_0013AD80(s32, s32);
s32 func_0013CEB8(s32, s32); // pops an int argument from the argument stack (arg 2); arg 1 only goes to the error call

// 0x15A540-0x15B320: not split yet, before movie_cd.c after moviefunc.ac
/*?*/ void func_0015AEF0(void*, void*, MovieCtx*); /* extern */

// 0x160988-0x1625F8: not split yet, between movie_str.c and libmscd.c
void func_00160B88(void);

/* HDD install: hddcopy.c */
s32 func_00165EB8(void);
void func_00165ED8(void);
s32 func_00165F30(s32);
void func_00165F88(void);
s8 func_00166370(void);
s32 func_00166380(void);
void func_00166438(void);
void func_00166650(s32, void*, s32, s32);
void func_00166798(char*, void*, s32, s32);
void func_00166878(void);
/*?*/ void func_00167C58(/*?*/ s32);
s32 func_00167F58(ExFile*);

/* 0x170BA4-0x171628: hand-written, before sa_task.c */
/* Hand-written: moves are `addu rd,$0,rs` (compiled code here uses `daddu rd,rs,$0`), it calls
 * through $1 (gcc never allocates `at`), has no frame, and switches sp to a caller-supplied buffer.
 * Saves ra/sp/s0 at stack[0..2], runs fn(arg) with sp = stack + size - 0x10, then restores them;
 * v0 from fn passes through. */
void SPAD_CALL(void* stack, u32 size, void* fn, void* arg); // calls a function on the given stack
/* Hand-written (`addu rd,$0,rs` moves, $1 as scratch, no frame). Patches printf to jump to fn:
 * copies printf's first two instructions to func_001715A0, which then jumps to printf+8 (so it
 * acts as the original printf), and overwrites printf's first two with `j fn; nop`.
 * The caller must flush the caches afterwards. */
void sa_printf_set(void* fn); // redirects printf to fn
s32 func_001715A0(const char* fmt, ...);

/* other game code */
/*?*/ void func_00173A50(/*?*/ s32);
/*?*/ void func_00173A70(/*?*/ s32);
u32 func_00173A98();
void func_00179058(s32, const char*, const char*, ...);
/*?*/ void func_001A9F98(/*?*/ s32, /*?*/ s32, /*?*/ s32, /*?*/ s32, /*?*/ s32, /*?*/ s32);
/*?*/ s32 func_001ACEE8(char*); // getRegionCode?

/* battle code */
/*?*/ void func_001AD0E8();

s32 func_001BD228(void);
// Flags word D_0031CE5C, read and written one bit at a time (bit 16 by func_001BD228).
typedef struct {
    u32 unk0_0 : 7;
    u32 unk0_7 : 1;
} Unk0031CE5C;
Unk0031CE5C* func_001BF2B8(void); // returns &D_0031CE5C
/*?*/ void func_0020D2A0();
s32 func_0020D378(void);
void func_00254500(MovieCtx*);
/*?*/ void func_00254650(void*, s32, /*?*/ s32, MovieCtx*);

// 0x292DD8-0x2D19F8: (op) effect operations and op_md model drawing
/*?*/ void func_002B2DF8(s32);
/*?*/ s32 func_002B3518(/*?*/ s32);
void func_002B3650(s32);

/* 0x2D1C60- */
s32 func_002D1C60(void);
void func_002D1C70(void (*)());
// TK frame wait: blocks until at least max(n, 1) VBlanks (INTC 2 handler func_002D3B08 counts
// them in D_0078AC00) have passed since the last call, then resets the count and runs the
// per-frame TK updates.
void func_002D3C80(s32);
void func_002D5BE8(s32);
s32 func_002D6170(s32);
s32 func_002D6418(void);
s32 func_002D6478(void);
void func_002D8E20(const char* ch, const char* str, u32 len);
s32 func_002D93E8(void);
s32 func_002D93F8(void); // isDevkit ?
s32 func_002D94F8();

// 0x0206C538: outside the ELF image (past the 32 MB of retail RAM)
s32 func_206C538(s32);
void func_206DB30(void);
void func_2070000(s32);
void func_20727C8(void);

// data
extern s8 D_00565DF4;

// devkit only data
extern s32 D_02004A28;
extern s32 D_02004A24;
extern s32 D_02004A2C;
/*?*/ void func_202CEF8(const char*, const char*);
extern s32 D_02004A1C;
extern s32 D_02004A20;

#endif
