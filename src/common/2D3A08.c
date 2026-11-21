#include <sdk/eekernel.h>
#include <sdk/eeregs.h>

#include "common.h"
#include "common/2D19F8.h"
#include "common/2D2258.h"
#include "common/2D3A08.h"
#include "common/2D5820.h"
#include "extern.h"

void TkFlushAlarm(void);

extern volatile s32 gTkSyncVDisableCount;
extern volatile s32 gTkIntrStatus;
extern volatile s32 gTkSyncVCounter;
extern volatile s64 gTkTotalSyncVCounter;
extern volatile s32 gTkLastSyncVCounter;
extern s32 gTkSoundSyncVFlag;
extern s32 gTkSoundSyncVFlag2;
extern s32 gTkSoundSyncVFlag3;
extern volatile s32 gTkGsRegisterCSR;
extern volatile s32 gTkLatestGsRegisterCSR;
extern s32 D_0078AC38[];
extern s32 D_0078AC60[];

void TkClearSoundSyncVFlag(void) { gTkSoundSyncVFlag = 0; }

void TkSetSoundSyncVFlag(void) { gTkSoundSyncVFlag = 1; }

s32 TkGetSoundSyncVFlag(void) { return gTkSoundSyncVFlag; }

void TkClearSoundSyncVFlag2(void) { gTkSoundSyncVFlag2 = 0; }

void TkSetSoundSyncVFlag2(void) { gTkSoundSyncVFlag2 = 1; }

s32 TkGetSoundSyncVFlag2(void) { return gTkSoundSyncVFlag2; }

void TkClearSoundSyncVFlag3(void) { gTkSoundSyncVFlag3 = 0; }

void TkSetSoundSyncVFlag3(void) { gTkSoundSyncVFlag3 = 1; }

s32 TkGetSoundSyncVFlag3(void) { return gTkSoundSyncVFlag3; }

void TkIncSyncV(void) {
    gTkTotalSyncVCounter++;
    gTkSyncVCounter++;
}

s32 TkGetSyncVCounter(void) { return gTkSyncVCounter; }

void TkSystemSyncVCallback(void) {
    gTkLatestGsRegisterCSR = DGET_GS_CSR();
    TkSignalMainSema();
    func_002D34F8();
}

s32 TkExecSyncVCallback(s32 unused) {
    s32 enabled;
    s32 i;

    TK_SYNC();
    enabled = gTkIntrStatus;
    TkIncSyncV();

    if (enabled) {
        if (TkGetSyncVCallbackHandle(0) >= 0) {
            TkiSignalSema(0);
        }

        if (!gTkSyncVDisableCount) {
            for (i = 1; i < TK_SYNCV_CALLBACK_COUNT; i++) {
                if (TkGetSyncVCallbackHandle(i) >= 0) {
                    TkiSignalSema(i);
                }
            }
        }
    }
    ExitHandler();
}

s32 TkSetIntrStatus(s32 enabled) {
    TK_SYNCP();
    (void)gTkIntrStatus; // discarded read, original intent unknown
    gTkIntrStatus = enabled;
    TK_SYNCP();
    return gTkIntrStatus;
}

void TkSetSyncVCallback(s32 arg0, void (*callback)(void)) {
    TkSetIntrStatus(0);
    TkGetSyncVCallbackHandle(arg0);
    TkSetSyncVCallbackPtr(arg0, callback);
    TkSetIntrStatus(1);
}

s32 TkSyncVDI(void) {
    gTkSyncVDisableCount++;
    return TkSetIntrStatus(0);
}

s32 TkSyncVEI(void) {
    if (gTkSyncVDisableCount > 0) {
        gTkSyncVDisableCount--;
    } else {
        gTkSyncVDisableCount = 0;
    }
    return TkSetIntrStatus(1);
}

// Wait for the minimum accumulated SyncV count and then another SyncV, and run per-frame updates.
// Reset the counter to 1 and return the observed count minus one.
s32 TkSyncV(s32 minSyncV) {
    s32 isPositive = minSyncV > 0;
    s32 waitCount = isPositive ? minSyncV : 1;
    s32 targetCount;
    s32 count;

    // Sleep between checks until the counter reaches the minimum
    while ((count = gTkSyncVCounter) < waitCount) {
        WaitSema(TkGetMainSemaphoreID());
    }

    // Wait for a new SyncV after this sample
    targetCount = count;
    do {
        WaitSema(TkGetMainSemaphoreID());
        count = gTkSyncVCounter;
    } while (targetCount == count);

    // Exclude the SyncV carried into the next counting interval
    count--;

    // Preserve the GS CSR sampled by TkSystemSyncVCallback
    gTkGsRegisterCSR = gTkLatestGsRegisterCSR;

    TkFlushAlarm();

    // Temporarily suppress part of TkExecSyncVCallback while resetting its counter
    TkSyncVDI();
    gTkSyncVCounter = 1;
    TkSyncVEI();

    // Save the elapsed count for other readers
    gTkLastSyncVCounter = count;

    // Set the three per-frame flags and run the remaining update helper
    TkSetSoundSyncVFlag();
    TkSetSoundSyncVFlag2();
    TkSetSoundSyncVFlag3();

    func_002D5978();

    return count;
}

s32 TkGetGsRegisterCSR(void) { return gTkGsRegisterCSR; }

s32 TkGetLastSyncVCounter(void) { return gTkLastSyncVCounter; }

s64 TkGetTotalSyncVCounter(void) { return gTkTotalSyncVCounter; }

void TkInitSyncV(void) {
    gTkLastSyncVCounter = 0;
    gTkSyncVCounter = 0;
    gTkTotalSyncVCounter = 0;
    gTkIntrStatus = 0;
    gTkSyncVDisableCount = 0;

    TkSetSyncVCallback(0, TkSystemSyncVCallback);

    TkSetSoundSyncVFlag();
    TkSetSoundSyncVFlag2();
    TkSetSoundSyncVFlag3();
}

void func_002D3E38(s32 unused, u16 value, s32 index) {
    D_0078AC60[index] = value;
    D_0078AC38[index] = -1;
}

void TkClearAlarm(void) {}

void TkFlushAlarm(void) {}

void TkRestartSyncH(void) {}

void TkFlushSyncH(void) {}

s32 TkGetSyncH(s32 index) { return D_0078AC60[index]; }

void TkInitAlarm(void) {}
