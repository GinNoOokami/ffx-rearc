#ifndef TKLIB_H
#define TKLIB_H

#include <sdk/libmc.h>

#include "common.h"

#define TK_SYNC() __asm__ volatile("sync" ::: "memory")
#define TK_SYNCP() __asm__ volatile("sync; sync.p" ::: "memory")

#define TK_SYNCV_CALLBACK_COUNT 3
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
void TkWaitFunc(s32 iterations);
s32 TkGetSyncVCallbackHandle(s32 index);
void TkSetSyncVCallbackPtr(s32 index, TkCallback callback);
void TkiSignalSema(s32 index);
void TkSignalSemaBGThread(void);
TkCallback TkRegistBGThreadFunc(TkCallback callback);
void TkWaitBGThreadFunc(void);
void TkSignalMainSema(void);
s32 TkGetMainSemaphoreID(void);
void TkInitAllSyncVCallback(void);
void TkRemoveAllSyncVCallback(void);

// 2D2258.c
s32 TkGetControlerBindAnalogIndex(s32 port, s32 slot, s32 code);
s32 TkGetControlerBind(s32 port, s32 slot, u16 bindMask);
s32 TkGetControlerActuatorNumber(s32 port, s32 slot);
void TkSetControlerActuatorLow(s32 port, s32 slot, u8 level);
void TkSetControlerActuatorHigh(s32 port, s32 slot, u8 level);
u16 TkGetControlerHist(s32 port, s32 slot, s32 n);
u16 TkGetControlerReptHist(s32 port, s32 slot, s32 n);
u16 TkGetControlerRept2Hist(s32 port, s32 slot, s32 n);
u16 TkGetControlerTrigHist(s32 port, s32 slot, s32 n);
u16 TkGetControlerTrigRHist(s32 port, s32 slot, s32 n);
u8 TkGetControlerAnalogHist(s32 port, s32 slot, s32 index, s32 n);
u8 TkGetControlerAnalog(s32 port, s32 slot, s32 index);

// 2D3A08.c
void TkClearSoundSyncVFlag(void);
void TkSetSoundSyncVFlag(void);
s32 TkGetSoundSyncVFlag(void);
void TkClearSoundSyncVFlag3(void);
s32 TkGetSoundSyncVFlag3(void);
s32 TkGetSyncVCounter(void);
s32 TkExecSyncVCallback(s32);
void TkSetSyncVCallback(s32, void (*callback)(void));
s32 TkSyncVDI(void);
s32 TkSyncVEI(void);
s32 TkSyncV(s32);
s32 TkGetGsRegisterCSR(void);
s32 TkGetLastSyncVCounter(void);
s64 TkGetTotalSyncVCounter(void);
void TkInitSyncV(void);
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
void TkMcCreateFilename(char* path, const char* format, s32 slot);
void TkMcCreateDirnameMask(char* path, const char* format);

// 2D8E28.c
extern s8 ffx_hddmode;
s32 TkGetSifStatus(void);
s32 FFXGetHddEnable(void);
void TkSg_IOPInit(void);

// 2D93C0.c
s32 TkIsDebug(void);
s32 FFXIsPC(void);
s32 FFXIsDebug(void);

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

GameRegion FFXGetLang(void);
s32 FFXGetVideoMode(void);
s32 FFXGetAsiaMode(void);

#endif
