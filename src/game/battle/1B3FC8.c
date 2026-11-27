#include "common.h"
#include "game/battle.h"

typedef struct {
    /* 0x0 */ u8 unk0[0x50];
} UnkStub; // size:0x50

extern UnkMon* D_00662070;
extern UnkMon* D_00662074;
extern UnkStub* D_00662078;

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B3FC8);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B3FE8);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B4058);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B4068);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B40A8);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B4140);

void* MsGetChr(s32 index) {
    index &= 0xFF;
    if (index < 0x1F) {
        return &D_00662070[index];
    }

    if (index < 0x5D) {
        return &D_00662078[index - 0x1F];
    }

    return &D_00661420;
}

UnkMon* MsGetMon(s32 index) {
    index &= 0xFF;
    return &D_00662074[index];
}

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B41C8);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B4218);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B4350);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B4400);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1B3FC8", func_001B4450);
