#ifndef SASA_H
#define SASA_H

#include "common.h"

// Functions the lib files call across files (and game code calls into). Struct types stay in their
// area headers (lib/movie.h, lib/libmscd.h, ...).

// Typedefs
typedef struct MovieCtx MovieCtx;
typedef struct SaTask SaTask;
typedef struct TaskSlot TaskSlot;

// moviefunc.ac

// movie_err: called with an expression or message string, a file name and a line number
// ("fd >= 0", "read_debug.c", 0x14D; "PcFileTblSet  DVD MODE ONLY", "libmscd.c", 0x20C)
void movie_err(const char* expr, const char* file, s32 line);
void movie_stop_prog(void);
void sa_cd_callback_init(s32);

// 0x15A540-0x15B320: not split yet, between moviefunc_ac.c and movie_cd.c

/*?*/ void func_0015A630(MovieCtx*);               /* extern */
/*?*/ void func_0015AEF0(void*, void*, MovieCtx*); /* extern */

// movie_cd.c

s32 func_0015BB88(MovieCtx*); /* extern */

// 0x15BBD8-0x15C588: not split yet, between movie_cd.c and movie_str.c

// movie_str.c

void func_0015C588(s32);
s32 func_0015C598(s8*, s8*, MovieCtx*, s32);
s32 func_0015C6F8(s32, s32, s32, s32, MovieCtx*, s32);
s32 func_0015C948(MovieCtx*);
s32 func_0015C990(MovieCtx*);
void func_0015CAC0();
/*?*/ void func_0015D570(MovieCtx*, /*?*/ s32);
void func_0015FC00();
void func_0015FC88();
void func_00160098();
void func_001608B0(void);
void func_00160958(void);

// 0x160988-0x160C18: not split yet, between movie_str.c and tex_anim.c
void func_00160B88(void); // prints "SYNC WAIT !!!" (via func_00160988) when func_0020D378() is non-zero

// libmscd.c

s32 read_err_disp_main(void);
void FileReadMain(void);
void CdStandbySet(s32);
void file_offset_get(const char** paths);
void printf_cut(void);

// 0x170BA4-0x171628: hand-written, before sa_task.c
// Hand-written: moves are `addu rd,$0,rs` (compiled code here uses `daddu rd,rs,$0`), it calls
// through $1 (gcc never allocates `at`), has no frame, and switches sp to a caller-supplied buffer.
// Saves ra/sp/s0 at stack[0..2], runs fn(arg) with sp = stack + size - 0x10, then restores them;
// v0 from fn passes through.
void SPAD_CALL(void* stack, u32 size, void* fn, void* arg); // calls a function on the given stack
// Hand-written (`addu rd,$0,rs` moves, $1 as scratch, no frame). Patches printf to jump to fn:
// copies printf's first two instructions to func_001715A0, which then jumps to printf+8 (so it
// acts as the original printf), and overwrites printf's first two with `j fn; nop`.
// The caller must flush the caches afterwards.
void sa_printf_set(void* fn); // redirects printf to fn
s32 func_001715A0(const char* fmt, ...);

// sa_task.c

s32 TaskBuffSize(s32 n);
SaTask* TaskBuffInit(s32 n, void* buff, s32 owned);
void task_wait(s32);

#endif
