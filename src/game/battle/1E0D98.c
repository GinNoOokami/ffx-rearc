#include "common.h"
#include "game/battle.h"
#include "mem.h"

static s32 sMemCheckTotal;   // bytes registered, rounded to 0x40 blocks
static u8* sMemCheckReserve; // Mem_Alloc "reserve" block

void MsMemCheckInit(void) {
    sMemCheckTotal = 0x40;
    sMemCheckReserve = NULL;
}

void MsMemCheckRegist(void* buffer, s32 size) {
    size += 0x10;
    sMemCheckTotal += ROUND_UP(size, 64);
}

void MsMemCheckSum(s32 max) {
    s32 rest = max - sMemCheckTotal - 0x10;

    if (rest > 0) {
        sMemCheckReserve = Mem_Alloc(ROUND_DOWN(rest, 64), 5, "reserve", -1);
    }
    if (max < sMemCheckTotal) {
        func_001CCAB8("mem_over");
    }
}

void MsMemCheckFree(void) {
    if (sMemCheckReserve != NULL) {
        Mem_Free(sMemCheckReserve, 5);
        sMemCheckReserve = NULL;
    }
}
