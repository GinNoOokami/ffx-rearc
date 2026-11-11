#include <sdk/eekernel.h>
#include <sdk/eeregs.h>
#include <sdk/sifdev.h>
#include <sdk/libcdvd.h>

#include "common.h"
#include "common/tklib.h"
#include "extern.h"

extern char D_00575B88[]; // "pfs:"
extern char D_00575B90[]; // "hdd:"

extern /*?*/ s32 D_005841F0;
extern u8 gTkVBlankThreadStacks[TK_VBLANK_THREAD_COUNT][0x1000];
extern struct ThreadParam gTkVBlankThreadParams[TK_VBLANK_THREAD_COUNT];

extern s32 gTkVBlankThreadSemas[TK_VBLANK_THREAD_COUNT];
extern struct SemaParam gTkVBlankThreadSemaParams[TK_VBLANK_THREAD_COUNT];
extern u8 gTkPowerOffThreadStack[0x1000];
extern u8 gTkBGThreadStacks[TK_BG_THREAD_COUNT][0x1000];
extern struct ThreadParam gTkBGThreadParams[TK_BG_THREAD_COUNT];
extern s32 gTkBGThreadIds[TK_BG_THREAD_COUNT];
extern s32 gTkBGThreadSemas[TK_BG_THREAD_COUNT];
extern TkCallback gTkBGThreadCallbacks[TK_BG_THREAD_COUNT];
extern struct SemaParam gTkBGThreadSemaParams[TK_BG_THREAD_COUNT];
extern s32 gTkMainThreadSema;
extern struct SemaParam gTkMainThreadSemaParams;
extern s32 gTkVBlankThreadIds[TK_VBLANK_THREAD_COUNT];
extern s32 gTkVBlankHandlerId;
extern TkCallback gTkVBlankCallbacks[TK_VBLANK_THREAD_COUNT];
extern s32 gTkBusyWaitCount;

void TkBusyWait(s32 iterations) {
    s32 i;

    for (i = 0; i < iterations; i++) {
        gTkBusyWaitCount++;
    }
}

s32 TkGetBusyWaitCount(void) { return gTkBusyWaitCount; }

void TkPowerOffThread(s32 semaId) {
    s32 status;
    while (1) {
        WaitSema(semaId);
        if (func_002D8F48() & 0x800) {
            sceDevctl(D_00575B88, PDIOC_CLOSEALL, NULL, 0, NULL, 0);
        }

        while (sceDevctl(D_00575B90, HDIOC_DEV9OFF, NULL, 0, NULL, 0) < 0) {
            TkBusyWait(100000);
        }

        while (sceCdPowerOff(&status) == 0) {
            TkBusyWait(100000);
        }
    }
}

void TkPowerOffCallback(void* semaId) { iSignalSema((s32)semaId); }

void TkInitPowerOffThread(void) {
    struct ThreadParam thread;
    struct SemaParam sema;
    s32 semaId; // Pass the semaphore ID as the thread and callback argument

    sema.initCount = 0;
    sema.maxCount = 1;
    sema.option = 0;
    semaId = CreateSema(&sema);

    thread.stackSize = sizeof(gTkPowerOffThreadStack);
    thread.gpReg = &D_005841F0;
    thread.entry = TkPowerOffThread;
    thread.stack = gTkPowerOffThreadStack;
    thread.initPriority = 1;
    StartThread(CreateThread(&thread), (void*)semaId);

    if (func_002D8F48() & 0x400) {
        sceCdPOffCallback(TkPowerOffCallback, (void*)semaId);
    }
}

static inline s32 clampVBlankThreadIndex(s32 index) {
    s32 i;

    if (index >= 0) {
        if (index >= TK_VBLANK_THREAD_COUNT) {
            i = TK_VBLANK_THREAD_COUNT - 1;
        } else {
            i = index;
        }
    } else {
        i = 0;
    }
    return i;
}

s32 TkGetVBlankThreadId(s32 index) {
    s32 i = clampVBlankThreadIndex(index);
    return gTkVBlankThreadIds[i];
}

void TkSetVBlankCallback(s32 index, TkCallback callback) {
    if (index < TK_VBLANK_THREAD_COUNT) {
        s32 i = clampVBlankThreadIndex(index);
        gTkVBlankCallbacks[i] = callback;
    }
}

TkCallback TkGetVBlankCallback(s32 index) {
    s32 i = clampVBlankThreadIndex(index);
    return gTkVBlankCallbacks[i];
}

void TkSignalVBlankThread(s32 index) { iSignalSema(gTkVBlankThreadSemas[index]); }

void TkSignalBGThread(void) { SignalSema(gTkBGThreadSemas[0]); }

TkCallback TkSetBGThreadCallback(TkCallback callback) {
    TkCallback prev = gTkBGThreadCallbacks[0];
    gTkBGThreadCallbacks[0] = callback;
    return prev;
}

// Wait on the BG thread semaphore; this does not wait for callback completion.
void TkWaitBGThread(void) { WaitSema(gTkBGThreadSemas[0]); }

void TkSignalMainThreadFromInterrupt(void) { iSignalSema(gTkMainThreadSema); }

void TkSignalMainThreadIfWaiting(void) {
    struct SemaParam sema;

    ReferSemaStatus(gTkMainThreadSema, &sema);

    if (sema.numWaitThreads) {
        SignalSema(gTkMainThreadSema);
    }
}

s32 TkGetMainThreadSema(void) { return gTkMainThreadSema; }

void TkVBlankThread(struct ThreadParam* thread) {
    TkCallback callback;

    while (1) {
        volatile s32 threadId = GetThreadId(); // unused
        WaitSema(gTkVBlankThreadSemas[thread->option]);

        callback = gTkVBlankCallbacks[thread->option];
        if (callback == NULL) {
            continue;
        }

        callback();
    }
}

void TkSetVBlankHandler(s32 (*handler)(s32)) {
    if (gTkVBlankHandlerId != -1) {
        DisableIntc(INTC_VBLANK_S);
        RemoveIntcHandler(INTC_VBLANK_S, gTkVBlankHandlerId);
        gTkVBlankHandlerId = -1;
    }

    if (handler && gTkVBlankHandlerId == -1) {
        gTkVBlankHandlerId = AddIntcHandler(INTC_VBLANK_S, handler, -1);
        EnableIntc(INTC_VBLANK_S);
    }
}

void TkInstallVBlankHandler(void) { TkSetVBlankHandler(TkVBlankHandler); }

void TkRemoveVBlankHandler(void) { TkSetVBlankHandler(NULL); }

// Alpha prints the current thread ID and priority; International retains only the query.
void TkPrintCurrentThread(void) {
    struct ThreadParam thread;
    ReferThreadStatus(GetThreadId(), &thread);
}

void TkBGThread(struct ThreadParam* thread) {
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

void TkInitBGThreads(void) {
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
        thread->entry = TkBGThread;
        thread->stackSize = sizeof(gTkBGThreadStacks[i]);
        thread->gpReg = &D_005841F0;
        thread->initPriority = 0x21;
        gTkBGThreadIds[i] = CreateThread(thread);

        StartThread(gTkBGThreadIds[i], thread);
    }
}

void TkInitMainThreadSema(void) {
    gTkMainThreadSemaParams.maxCount = 0x10000;
    gTkMainThreadSemaParams.initCount = 0;
    gTkMainThreadSemaParams.option = 0;
    gTkMainThreadSema = CreateSema(&gTkMainThreadSemaParams);
}

void TkInitThreads(void) {
    s32 i;
    s32 j;

    func_002D3C10();

    gTkVBlankHandlerId = -1;

    for (i = 0; i < TK_BG_THREAD_COUNT; i++) {
        gTkBGThreadCallbacks[i] = NULL;
    }

    TkInitPowerOffThread();

    for (j = 0; j < TK_VBLANK_THREAD_COUNT; j++) {
        struct ThreadParam* thread;

        gTkVBlankThreadSemaParams[j].initCount = 0;
        gTkVBlankThreadSemaParams[j].maxCount = 0x10000;
        gTkVBlankThreadSemaParams[j].option = j;
        gTkVBlankThreadSemas[j] = CreateSema(&gTkVBlankThreadSemaParams[j]);

        thread = &gTkVBlankThreadParams[j];
        thread->stack = gTkVBlankThreadStacks[j];
        thread->option = j;
        thread->entry = TkVBlankThread;
        thread->stackSize = sizeof(gTkVBlankThreadStacks[j]);
        thread->gpReg = &D_005841F0;
        thread->initPriority = 31;

        gTkVBlankThreadIds[j] = CreateThread(thread);
        StartThread(gTkVBlankThreadIds[j], thread);
    }

    TkInitBGThreads();
    TkInitMainThreadSema();
    func_002D3C40();
    TkSetVBlankHandler(TkVBlankHandler);
}

void TkShutdownThreads(void) {
    s32 i;
    s32 j;

    func_002D3C10();

    for (i = 0; i < TK_VBLANK_THREAD_COUNT; i++) {
        s32 threadId = TkGetVBlankThreadId(i);
        TerminateThread(threadId);
        DeleteThread(threadId);
        DeleteSema(gTkVBlankThreadSemas[i]);
    }

    DeleteSema(gTkMainThreadSema);

    for (j = 0; j < TK_BG_THREAD_COUNT; j++) {
        DeleteSema(gTkBGThreadSemas[j]);
        TerminateThread(gTkBGThreadIds[j]);
        DeleteThread(gTkBGThreadIds[j]);
    }

    func_002D3C40();
    TkSetVBlankHandler(NULL);
}
