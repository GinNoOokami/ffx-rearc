#include <sdk/eekernel.h>
#include <sdk/eeregs.h>
#include <sdk/sifdev.h>
#include <sdk/libcdvd.h>

#include "common.h"
#include "common/2D19F8.h"
#include "common/2D3A08.h"
#include "common/2D8E28.h"

extern char D_00575B88[]; // "pfs:"
extern char D_00575B90[]; // "hdd:"

extern /*?*/ s32 D_005841F0;
extern u8 gTkSyncVCallbackStacks[TK_SYNCV_CALLBACK_COUNT][0x1000];
extern struct ThreadParam gTkSyncVCallbackParams[TK_SYNCV_CALLBACK_COUNT];

extern s32 gTkSyncVCallbackSemas[TK_SYNCV_CALLBACK_COUNT];
extern struct SemaParam gTkSyncVCallbackSemaParams[TK_SYNCV_CALLBACK_COUNT];
extern u8 gTkPowerOffThreadStack[0x1000];
extern u8 gTkBGThreadStacks[TK_BG_THREAD_COUNT][0x1000];
extern struct ThreadParam gTkBGThreadParams[TK_BG_THREAD_COUNT];
extern s32 gTkBGThreadIds[TK_BG_THREAD_COUNT];
extern s32 gTkBGThreadSemas[TK_BG_THREAD_COUNT];
extern TkCallback gTkBGThreadCallbacks[TK_BG_THREAD_COUNT];
extern struct SemaParam gTkBGThreadSemaParams[TK_BG_THREAD_COUNT];
extern s32 gTkMainSema;
extern struct SemaParam gTkMainSemaParams;
extern s32 gTkSyncVCallbackIds[TK_SYNCV_CALLBACK_COUNT];
extern s32 gTkSyncVHandlerId;
extern TkCallback gTkSyncVCallbacks[TK_SYNCV_CALLBACK_COUNT];
extern s32 gTkWaitFuncCount;

void TkWaitFunc(s32 iterations) {
    s32 i;

    for (i = 0; i < iterations; i++) {
        gTkWaitFuncCount++;
    }
}

s32 TkGetFunc(void) { return gTkWaitFuncCount; }

void PowerOffThread(s32 semaId) {
    s32 status;
    while (1) {
        WaitSema(semaId);
        if (TkGetSifStatus() & 0x800) {
            sceDevctl(D_00575B88, PDIOC_CLOSEALL, NULL, 0, NULL, 0);
        }

        while (sceDevctl(D_00575B90, HDIOC_DEV9OFF, NULL, 0, NULL, 0) < 0) {
            TkWaitFunc(100000);
        }

        while (sceCdPowerOff(&status) == 0) {
            TkWaitFunc(100000);
        }
    }
}

void PowerOffHandler(void* semaId) { iSignalSema((s32)semaId); }

static void TkInitPowerOffThread(void) {
    struct ThreadParam thread;
    struct SemaParam sema;
    s32 semaId; // Pass the semaphore ID as the thread and callback argument

    sema.initCount = 0;
    sema.maxCount = 1;
    sema.option = 0;
    semaId = CreateSema(&sema);

    thread.stackSize = sizeof(gTkPowerOffThreadStack);
    thread.gpReg = &D_005841F0;
    thread.entry = PowerOffThread;
    thread.stack = gTkPowerOffThreadStack;
    thread.initPriority = 1;
    StartThread(CreateThread(&thread), (void*)semaId);

    if (TkGetSifStatus() & 0x400) {
        sceCdPOffCallback(PowerOffHandler, (void*)semaId);
    }
}

static inline s32 clampSyncVCallbackIndex(s32 index) {
    s32 i;

    if (index >= 0) {
        if (index >= TK_SYNCV_CALLBACK_COUNT) {
            i = TK_SYNCV_CALLBACK_COUNT - 1;
        } else {
            i = index;
        }
    } else {
        i = 0;
    }
    return i;
}

s32 TkGetSyncVCallbackHandle(s32 index) {
    s32 i = clampSyncVCallbackIndex(index);
    return gTkSyncVCallbackIds[i];
}

void TkSetSyncVCallbackPtr(s32 index, TkCallback callback) {
    if (index < TK_SYNCV_CALLBACK_COUNT) {
        s32 i = clampSyncVCallbackIndex(index);
        gTkSyncVCallbacks[i] = callback;
    }
}

TkCallback TkGetSyncVCallbackPtr(s32 index) {
    s32 i = clampSyncVCallbackIndex(index);
    return gTkSyncVCallbacks[i];
}

void TkiSignalSema(s32 index) { iSignalSema(gTkSyncVCallbackSemas[index]); }

void TkSignalSemaBGThread(void) { SignalSema(gTkBGThreadSemas[0]); }

TkCallback TkRegistBGThreadFunc(TkCallback callback) {
    TkCallback prev = gTkBGThreadCallbacks[0];
    gTkBGThreadCallbacks[0] = callback;
    return prev;
}

// Wait on the BG thread semaphore; this does not wait for callback completion.
void TkWaitBGThreadFunc(void) { WaitSema(gTkBGThreadSemas[0]); }

void TkiSignalMainSema(void) { iSignalSema(gTkMainSema); }

void TkSignalMainSema(void) {
    struct SemaParam sema;

    ReferSemaStatus(gTkMainSema, &sema);

    if (sema.numWaitThreads) {
        SignalSema(gTkMainSema);
    }
}

s32 TkGetMainSemaphoreID(void) { return gTkMainSema; }

void TkSyncVCallback(struct ThreadParam* thread) {
    TkCallback callback;

    while (1) {
        volatile s32 threadId = GetThreadId(); // unused
        WaitSema(gTkSyncVCallbackSemas[thread->option]);

        callback = gTkSyncVCallbacks[thread->option];
        if (callback == NULL) {
            continue;
        }

        callback();
    }
}

static void TkSetSyncVHandler(s32 (*handler)(s32)) {
    if (gTkSyncVHandlerId != -1) {
        DisableIntc(INTC_VBLANK_S);
        RemoveIntcHandler(INTC_VBLANK_S, gTkSyncVHandlerId);
        gTkSyncVHandlerId = -1;
    }

    if (handler && gTkSyncVHandlerId == -1) {
        gTkSyncVHandlerId = AddIntcHandler(INTC_VBLANK_S, handler, -1);
        EnableIntc(INTC_VBLANK_S);
    }
}

void TkRestartSyncVCallback(void) { TkSetSyncVHandler(TkExecSyncVCallback); }

void TkStopSyncVCallback(void) { TkSetSyncVHandler(NULL); }

// Alpha prints the current thread ID and priority; International retains only the query.
void TkPrintThreadPrior(void) {
    struct ThreadParam thread;
    ReferThreadStatus(GetThreadId(), &thread);
}

void TkExecBGThread(struct ThreadParam* thread) {
    TkCallback callback;

    while (1) {
        WaitSema(gTkBGThreadSemas[thread->option]);

        callback = gTkBGThreadCallbacks[thread->option];
        if (callback == NULL) {
            continue;
        }

        callback();
    }
}

static void TkInitBGThread(void) {
    s32 i;

    for (i = 0; i < TK_BG_THREAD_COUNT; i++) {
        struct ThreadParam* thread;

        gTkBGThreadSemaParams[i].initCount = 0;
        gTkBGThreadSemaParams[i].maxCount = 0x10000;
        gTkBGThreadSemaParams[i].option = i;
        gTkBGThreadSemas[i] = CreateSema(&gTkBGThreadSemaParams[i]);

        thread = &gTkBGThreadParams[i];
        thread->stack = gTkBGThreadStacks[i];
        thread->option = i;
        thread->entry = TkExecBGThread;
        thread->stackSize = sizeof(gTkBGThreadStacks[i]);
        thread->gpReg = &D_005841F0;
        thread->initPriority = 0x21;
        gTkBGThreadIds[i] = CreateThread(thread);

        StartThread(gTkBGThreadIds[i], thread);
    }
}

static void TkInitMainSema(void) {
    gTkMainSemaParams.maxCount = 0x10000;
    gTkMainSemaParams.initCount = 0;
    gTkMainSemaParams.option = 0;
    gTkMainSema = CreateSema(&gTkMainSemaParams);
}

void TkInitAllSyncVCallback(void) {
    s32 i;
    s32 j;

    TkSyncVDI();

    gTkSyncVHandlerId = -1;

    for (i = 0; i < TK_BG_THREAD_COUNT; i++) {
        gTkBGThreadCallbacks[i] = NULL;
    }

    TkInitPowerOffThread();

    for (j = 0; j < TK_SYNCV_CALLBACK_COUNT; j++) {
        struct ThreadParam* thread;

        gTkSyncVCallbackSemaParams[j].initCount = 0;
        gTkSyncVCallbackSemaParams[j].maxCount = 0x10000;
        gTkSyncVCallbackSemaParams[j].option = j;
        gTkSyncVCallbackSemas[j] = CreateSema(&gTkSyncVCallbackSemaParams[j]);

        thread = &gTkSyncVCallbackParams[j];
        thread->stack = gTkSyncVCallbackStacks[j];
        thread->option = j;
        thread->entry = TkSyncVCallback;
        thread->stackSize = sizeof(gTkSyncVCallbackStacks[j]);
        thread->gpReg = &D_005841F0;
        thread->initPriority = 31;

        gTkSyncVCallbackIds[j] = CreateThread(thread);
        StartThread(gTkSyncVCallbackIds[j], thread);
    }

    TkInitBGThread();
    TkInitMainSema();
    TkSyncVEI();
    TkSetSyncVHandler(TkExecSyncVCallback);
}

void TkRemoveAllSyncVCallback(void) {
    s32 i;
    s32 j;

    TkSyncVDI();

    for (i = 0; i < TK_SYNCV_CALLBACK_COUNT; i++) {
        s32 threadId = TkGetSyncVCallbackHandle(i);
        TerminateThread(threadId);
        DeleteThread(threadId);
        DeleteSema(gTkSyncVCallbackSemas[i]);
    }

    DeleteSema(gTkMainSema);

    for (j = 0; j < TK_BG_THREAD_COUNT; j++) {
        DeleteSema(gTkBGThreadSemas[j]);
        TerminateThread(gTkBGThreadIds[j]);
        DeleteThread(gTkBGThreadIds[j]);
    }

    TkSyncVEI();
    TkSetSyncVHandler(NULL);
}
