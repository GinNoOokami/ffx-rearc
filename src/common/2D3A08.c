#include <sdk/eekernel.h>
#include <sdk/eeregs.h>

#include "common.h"
#include "common/tklib.h"
#include "extern.h"

void func_002D3E70(void);

extern volatile s32 D_0078ABE0;
extern volatile s32 gTkVBlankDispatchEnabled;
extern volatile s32 gTkVBlankCount;
extern volatile s64 gTkTotalVBlankCount;
extern volatile s32 gTkFrameVBlankCount;
extern s32 D_0078AC24;
extern s32 D_0078AC28;
extern s32 D_0078AC2C;
extern volatile s32 gTkFrameGsStatus;
extern volatile s32 gTkLatestGsStatus;
extern s32 D_0078AC38[];
extern s32 D_0078AC60[];

void func_002D3A08(void) { D_0078AC24 = 0; }

void func_002D3A18(void) { D_0078AC24 = 1; }

s32 func_002D3A28(void) { return D_0078AC24; }

void func_002D3A38(void) { D_0078AC28 = 0; }

void func_002D3A48(void) { D_0078AC28 = 1; }

s32 func_002D3A58(void) { return D_0078AC28; }

void func_002D3A68(void) { D_0078AC2C = 0; }

void func_002D3A78(void) { D_0078AC2C = 1; }

s32 func_002D3A88(void) { return D_0078AC2C; }

void TkCountVBlank(void) {
    gTkTotalVBlankCount++;
    gTkVBlankCount++;
}

s32 TkGetVBlankCount(void) { return gTkVBlankCount; }

void func_002D3AD0(void) {
    gTkLatestGsStatus = DGET_GS_CSR();
    TkSignalMainThreadIfWaiting();
    func_002D34F8();
}

// The alpha's TkInitThreads installs this as "SyncV Callback".
s32 TkVBlankHandler(s32 unused) {
    s32 enabled;
    s32 i;

    TK_SYNC();
    enabled = gTkVBlankDispatchEnabled;
    TkCountVBlank();

    if (enabled) {
        if (TkGetVBlankThreadId(0) >= 0) {
            TkSignalVBlankThread(0);
        }

        if (!D_0078ABE0) {
            for (i = 1; i < TK_VBLANK_THREAD_COUNT; i++) {
                if (TkGetVBlankThreadId(i) >= 0) {
                    TkSignalVBlankThread(i);
                }
            }
        }
    }
    ExitHandler();
}

s32 TkSetVBlankDispatchEnabled(s32 enabled) {
    TK_SYNCP();
    (void)gTkVBlankDispatchEnabled; // discarded read, original intent unknown
    gTkVBlankDispatchEnabled = enabled;
    TK_SYNCP();
    return gTkVBlankDispatchEnabled;
}

void func_002D3BC0(s32 arg0, void (*callback)(void)) {
    TkSetVBlankDispatchEnabled(0);
    TkGetVBlankThreadId(arg0);
    TkSetVBlankCallback(arg0, callback);
    TkSetVBlankDispatchEnabled(1);
}

s32 func_002D3C10(void) {
    D_0078ABE0++;
    return TkSetVBlankDispatchEnabled(0);
}

s32 func_002D3C40(void) {
    if (D_0078ABE0 > 0) {
        D_0078ABE0--;
    } else {
        D_0078ABE0 = 0;
    }
    return TkSetVBlankDispatchEnabled(1);
}

// Wait for the minimum accumulated VBlank count and then another VBlank, and run per-frame updates.
// Reset the counter to 1 and return the observed count minus one.
s32 TkWaitFrame(s32 minVBlanks) {
    s32 isPositive = minVBlanks > 0;
    s32 waitCount = isPositive ? minVBlanks : 1;
    s32 targetCount;
    s32 count;

    // Sleep between checks until the counter reaches the minimum
    while ((count = gTkVBlankCount) < waitCount) {
        WaitSema(TkGetMainThreadSema());
    }

    // Wait for a new VBlank after this sample
    targetCount = count;
    do {
        WaitSema(TkGetMainThreadSema());
        count = gTkVBlankCount;
    } while (targetCount == count);

    // Exclude the VBlank carried into the next counting interval
    count--;

    // Preserve the graphics status sampled by func_002D3AD0
    gTkFrameGsStatus = gTkLatestGsStatus;

    func_002D3E70();

    // Temporarily suppress part of the VBlank handler while resetting its counter
    func_002D3C10();
    gTkVBlankCount = 1;
    func_002D3C40();

    // Save the elapsed count for other readers
    gTkFrameVBlankCount = count;

    // Set the three per-frame flags and run the remaining update helper
    func_002D3A18();
    func_002D3A48();
    func_002D3A78();

    func_002D5978();

    return count;
}

s32 TkGetFrameGsStatus(void) { return gTkFrameGsStatus; }

s32 TkGetFrameVBlankCount(void) { return gTkFrameVBlankCount; }

s64 TkGetTotalVBlankCount(void) { return gTkTotalVBlankCount; }

void func_002D3DD8(void) {
    gTkFrameVBlankCount = 0;
    gTkVBlankCount = 0;
    gTkTotalVBlankCount = 0;
    gTkVBlankDispatchEnabled = 0;
    D_0078ABE0 = 0;

    func_002D3BC0(0, func_002D3AD0);

    func_002D3A18();
    func_002D3A48();
    func_002D3A78();
}

void func_002D3E38(s32 unused, u16 value, s32 index) {
    D_0078AC60[index] = value;
    D_0078AC38[index] = -1;
}

void func_002D3E68(void) {}

void func_002D3E70(void) {}

void func_002D3E78(void) {}

void func_002D3E80(void) {}

s32 func_002D3E88(s32 index) { return D_0078AC60[index]; }

void func_002D3EA0(void) {}
