#include "common.h"
#include "game/battle.h"
#include "mem.h"

extern s32 D_00662AE0; // gMsMemCheckTotal? (bytes registered, rounded to 0x40 blocks)
extern u8* D_00662AE4; // gMsMemCheckReserve? (Mem_Alloc "reserve" block)

void MsMemCheckInit(void) {
    D_00662AE0 = 0x40;
    D_00662AE4 = NULL;
}

void MsMemCheckRegist(void* buffer, s32 size) {
    size += 0x10;
    D_00662AE0 += ROUND_UP(size, 64);
}

void MsMemCheckSum(s32 max) {
    s32 rest = max - D_00662AE0 - 0x10;

    if (rest > 0) {
        D_00662AE4 = Mem_Alloc(ROUND_DOWN(rest, 64), 5, "reserve", -1);
    }
    if (max < D_00662AE0) {
        func_001CCAB8("mem_over");
    }
}

void MsMemCheckFree(void) {
    if (D_00662AE4 != NULL) {
        Mem_Free(D_00662AE4, 5);
        D_00662AE4 = NULL;
    }
}
