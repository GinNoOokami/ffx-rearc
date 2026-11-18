#ifndef COMMON_2D3A08_H
#define COMMON_2D3A08_H

#include "common.h"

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

#endif
