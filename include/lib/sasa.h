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

// 0x05A540-0x05B320: not split yet, between moviefunc_ac.c and movie_cd.c

/*?*/ void func_0015A630(MovieCtx*); /* extern */

// movie_cd.c

s32 func_0015BB88(MovieCtx*); /* extern */

// 0x05BBD8-0x05C588: not split yet, between movie_cd.c and movie_str.c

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

// libmscd.c

s32 read_err_disp_main(void);
void FileReadMain(void);
void CdStandbySet(s32);
void file_offset_get(const char** paths);
void printf_cut(void);

// sa_task.c

s32 TaskBuffSize(s32 n);
SaTask* TaskBuffInit(s32 n, void* buff, s32 owned);
void task_wait(s32);

#endif
