#ifndef COMMON_2D19F8_H
#define COMMON_2D19F8_H

#include "common.h"

#define TK_SYNC() __asm__ volatile("sync" ::: "memory")
#define TK_SYNCP() __asm__ volatile("sync; sync.p" ::: "memory")

#define TK_SYNCV_CALLBACK_COUNT 3
#define TK_BG_THREAD_COUNT 1

typedef void (*TkCallback)(void);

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

#endif
