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
extern u8 D_00785630[][0x1000];
extern struct ThreadParam D_00788630[];

extern /*?*/ s32 D_007886C0[];
extern struct SemaParam D_007886D0[];
extern /*?*/ s32 D_00788720;
extern u8 D_00789720[1][0x1000];
extern struct ThreadParam D_0078A720[1];
extern s32 D_0078A750[1];
extern s32 D_0078A758[1];
extern TkCallback D_0078A760[1];
extern struct SemaParam D_0078A768[1];
extern s32 D_0078A780;
extern struct SemaParam D_0078A788;
extern s32 D_0078A7BC;
extern /*?*/ s32 D_0078A7A0[3];
extern s32 D_0078A7AC;
extern TkCallback D_0078A7B0[3];

void func_002D19F8(s32 arg0) {
    s32 i;

    for (i = 0; i < arg0; i++) {
        D_0078A7BC++;
    }
}

s32 func_002D1A30(void) { return D_0078A7BC; }

void func_002D1A40(s32 semaId) {
    s32 status;
    while (1) {
        WaitSema(semaId);
        if (func_002D8F48() & 0x800) {
            sceDevctl(D_00575B88, PDIOC_CLOSEALL, NULL, 0, NULL, 0);
        }

        while (sceDevctl(D_00575B90, HDIOC_DEV9OFF, NULL, 0, NULL, 0) < 0) {
            func_002D19F8(100000);
        }

        while (sceCdPowerOff(&status) == 0) {
            func_002D19F8(100000);
        }
    }
}

void func_002D1AF8(void* arg) { iSignalSema((s32)arg); }

void func_002D1B00(void) {
    struct ThreadParam thread;
    struct SemaParam sema;
    s32 semaId; // Pass the semaphore ID as the thread and callback argument

    sema.initCount = 0;
    sema.maxCount = 1;
    sema.option = 0;
    semaId = CreateSema(&sema);

    thread.stackSize = 0x1000;
    thread.gpReg = &D_005841F0;
    thread.entry = func_002D1A40;
    thread.stack = &D_00788720;
    thread.initPriority = 1;
    StartThread(CreateThread(&thread), (void*)semaId);

    if (func_002D8F48() & 0x400) {
        sceCdPOffCallback(func_002D1AF8, (void*)semaId);
    }
}

static inline s32 clampIndex(s32 index) {
    s32 i;

    if (index >= 0) {
        if (index > 2) {
            i = 2;
        } else {
            i = index;
        }
    } else {
        i = 0;
    }
    return i;
}

s32 func_002D1BA8(s32 index) {
    s32 i = clampIndex(index);
    return D_0078A7A0[i];
}

void func_002D1BD8(s32 index, TkCallback callback) {
    if (index < 3) {
        s32 i = clampIndex(index);
        D_0078A7B0[i] = callback;
    }
}

TkCallback func_002D1C18(s32 index) {
    s32 i = clampIndex(index);
    return D_0078A7B0[i];
}

void func_002D1C48(s32 index) { iSignalSema(D_007886C0[index]); }

void func_002D1C60(void) { SignalSema(D_0078A758[0]); }

TkCallback func_002D1C70(TkCallback callback) {
    TkCallback prev = D_0078A760[0];
    D_0078A760[0] = callback;
    return prev;
}

void func_002D1C80(void) { WaitSema(D_0078A758[0]); }

void func_002D1C90(void) { iSignalSema(D_0078A780); }

void func_002D1CA0(void) {
    struct SemaParam sema;

    ReferSemaStatus(D_0078A780, &sema);

    if (sema.numWaitThreads) {
        SignalSema(D_0078A780);
    }
}

s32 func_002D1CE0(void) { return D_0078A780; }

void func_002D1CF0(struct ThreadParam* thread) {
    TkCallback callback;

    while (1) {
        volatile s32 threadId = GetThreadId(); // unused
        WaitSema(D_007886C0[thread->option]);

        callback = D_0078A7B0[thread->option];
        if (callback == NULL) {
            continue;
        }

        callback();
    }
}

void func_002D1D60(s32 (*handler)(s32)) {
    if (D_0078A7AC != -1) {
        DisableIntc(2);
        RemoveIntcHandler(2, D_0078A7AC);
        D_0078A7AC = -1;
    }

    if (handler && D_0078A7AC == -1) {
        D_0078A7AC = AddIntcHandler(2, handler, -1);
        EnableIntc(2);
    }
}

void func_002D1DF8(void) { func_002D1D60(TkVBlankHandler); }

void func_002D1E08(void) { func_002D1D60(NULL); }

void func_002D1E10(void) {
    struct ThreadParam thread;
    ReferThreadStatus(GetThreadId(), &thread);
}

void func_002D1E38(struct ThreadParam* thread) {
    TkCallback callback;

    while (1) {
        WaitSema(D_0078A758[thread->option]);

        callback = D_0078A760[thread->option];
        if (callback == NULL) {
            continue;
        }

        callback();
    }
}

void func_002D1EA0(void) {
    s32 i;

    for (i = 0; i < 1; i++) {
        struct ThreadParam* thread;

        D_0078A768[i].initCount = 0;
        D_0078A768[i].maxCount = 0x10000;
        D_0078A768[i].option = i;
        D_0078A758[i] = CreateSema(&D_0078A768[i]);

        thread = &D_0078A720[i];
        thread->stack = D_00789720[i];
        thread->option = i;
        thread->entry = func_002D1E38;
        thread->stackSize = sizeof(D_00789720[i]);
        thread->gpReg = &D_005841F0;
        thread->initPriority = 0x21;
        D_0078A750[i] = CreateThread(thread);

        StartThread(D_0078A750[i], thread);
    }
}

void func_002D1FC0(void) {
    D_0078A788.maxCount = 0x10000;
    D_0078A788.initCount = 0;
    D_0078A788.option = 0;
    D_0078A780 = CreateSema(&D_0078A788);
}

void func_002D2000(void) {
    s32 i;
    s32 j;

    func_002D3C10();

    D_0078A7AC = -1;

    for (i = 0; i < 1; i++) {
        D_0078A760[i] = NULL;
    }

    func_002D1B00();

    for (j = 0; j < 3; j++) {
        struct ThreadParam* thread;

        D_007886D0[j].initCount = 0;
        D_007886D0[j].maxCount = 0x10000;
        D_007886D0[j].option = j;
        D_007886C0[j] = CreateSema(&D_007886D0[j]);

        thread = &D_00788630[j];
        thread->stack = D_00785630[j];
        thread->option = j;
        thread->entry = func_002D1CF0;
        thread->stackSize = sizeof(D_00785630[j]);
        thread->gpReg = &D_005841F0;
        thread->initPriority = 31;

        D_0078A7A0[j] = CreateThread(thread);
        StartThread(D_0078A7A0[j], thread);
    }

    func_002D1EA0();
    func_002D1FC0();
    func_002D3C40();
    func_002D1D60(TkVBlankHandler);
}

void func_002D2188(void) {
    s32 i;
    s32 j;

    func_002D3C10();

    for (i = 0; i < 3; i++) {
        s32 threadId = func_002D1BA8(i);
        TerminateThread(threadId);
        DeleteThread(threadId);
        DeleteSema(D_007886C0[i]);
    }

    DeleteSema(D_0078A780);

    for (j = 0; j < 1; j++) {
        DeleteSema(D_0078A758[j]);
        TerminateThread(D_0078A750[j]);
        DeleteThread(D_0078A750[j]);
    }

    func_002D3C40();
    func_002D1D60(NULL);
}
