#ifndef TKLIB_H
#define TKLIB_H

#include <sdk/libmc.h>

#include "common.h"

#define TK_SYNC() __asm__ volatile("sync" ::: "memory")
#define TK_SYNCP() __asm__ volatile("sync; sync.p" ::: "memory")

#define TK_VBLANK_THREAD_COUNT 3
#define TK_BG_THREAD_COUNT 1

typedef void (*TkCallback)(void);

typedef struct {
    /* 0x00 */ u8 pad0[0xB];
    /* 0x0B */ s8 unkB;
    /* 0x0C */ s8 unkC;
    /* 0x0D */ u8 padD[0x10 - 0xD];
    /* 0x10 */ s8 unk10;
} Unk00588A00;

// tklib.c

s32 TkGetTGS(void); // non-zero only in the demo build: memory card and HDD calls are skipped
Unk00588A00* func_001244D0(void);
void func_00125B40(void);

// 2D19F8.c
void TkBusyWait(s32 iterations);
s32 TkGetVBlankThreadId(s32 index);
void TkSetVBlankCallback(s32 index, TkCallback callback);
void TkSignalVBlankThread(s32 index);
void TkSignalBGThread(void);
TkCallback TkSetBGThreadCallback(TkCallback callback);
void TkWaitBGThread(void);
void TkSignalMainThreadIfWaiting(void);
s32 TkGetMainThreadSema(void);
void TkInitThreads(void);
void TkShutdownThreads(void);

// 2D3A08.c
void func_002D3A08(void);
void func_002D3A18(void);
s32 func_002D3A28(void);
void func_002D3A68(void);
s32 func_002D3A88(void);
s32 TkGetVBlankCount(void);
s32 TkVBlankHandler(s32);
void func_002D3BC0(s32, void (*callback)(void));
s32 func_002D3C10(void);
s32 func_002D3C40(void);
s32 TkWaitFrame(s32);
s32 TkGetFrameGsStatus(void);
s32 TkGetFrameVBlankCount(void);
s64 TkGetTotalVBlankCount(void);
void func_002D3DD8(void);
void func_002D3E68(void);
void func_002D3E78(void);
void func_002D3E80(void);
s32 func_002D3E88(s32);
void func_002D3EA0(void);

// 2D5820.c

/*?*/ void func_002D6068(/*?*/ s32);

// 2D8658.c
void TkMcSetDebugLock(s32 lock);
void TkMcSetLoadFilePos(s32 port, s32 pos);
s32 TkMcGetLoadFilePos(s32 port);
s32 TkMcSync(s32 mode, s32* outCmd, s32* outResult);
s32 TkMcSeek(s32 fd, s32 offset, s32 mode);
s32 TkMcWrite(s32 fd, void* buff, s32 size);
s32 TkMcRead(s32 fd, void* buff, s32 size);
s32 TkMcOpen(const char* name, s32 mode);
s32 TkMcMkdir(const char* name);
s32 TkMcGetDir(const char* name, u32 mode, s32 maxent, sceMcTblGetDir* table);
s32 TkMcFormat(void);
s32 TkMcClose(s32 fd);
void TkMcSetExecPort(s32 port);
s32 TkMcGetExecPort(void);
s32 TkMcGetInfo(s32 port, s32* type, s32* free, s32* format);
void TkInitMc(void);
void TkRemoveMc(void);
void TkMcDebugWrite(const char* name, const char* text, u32 len);
void func_002D8E28(char* path, const char* format, s32 slot);
void func_002D8E98(char* path, const char* format);

// 2D8E28.c
s32 func_002D8F48(void); // returns flags
s32 func_002D93E8(void);
s32 func_002D93F8(void); // isDevkit ?

// 2D9430.c
// Release the game runs as (one .data byte, set by script command C05D). Codes from the US alpha's
// per-release host paths (menu/<code>/...).
typedef enum {
    GAME_REGION_JP, // default (International's initial value)
    GAME_REGION_US,
    GAME_REGION_DE,
    GAME_REGION_FR,
    GAME_REGION_IT,
    GAME_REGION_ES,
    GAME_REGION_UK,
} GameRegion;

GameRegion GetGameRegion(void);
s32 func_002D94F8(void);
s32 func_002D9510(void);

#endif
