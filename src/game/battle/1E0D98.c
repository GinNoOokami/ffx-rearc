#include "common.h"

extern s32 D_00662AE0;   // gMsMemCheckTotal? (bytes registered, rounded to 0x40 blocks)
extern void* D_00662AE4; // gMsMemCheckReserve? (Mem_Alloc "reserve" block)

void MsMemCheckInit(void) {
    D_00662AE0 = 0x40;
    D_00662AE4 = NULL;
}

void MsMemCheckRegist(void* buffer, s32 size) {
    size += 0x10;
    D_00662AE0 += ROUND_UP(size, 64);
}

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1E0D98", func_001E0DE8);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1E0D98", func_001E0E80);
