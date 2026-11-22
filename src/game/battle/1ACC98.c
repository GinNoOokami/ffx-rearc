#include "common.h"

extern s32 ms_rand_seed_normal;

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1ACC98", func_001ACC98);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1ACC98", func_001ACCF8);

s32 rnd(void) {
    s32 seed = ms_rand_seed_normal * 0x5D588B65 + 0x3C35;
    ms_rand_seed_normal = (seed >> 16) + (seed << 16);
    return ms_rand_seed_normal & 0x7FFFFFFF;
}

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1ACC98", func_001ACDB8);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1ACC98", func_001ACDF0);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1ACC98", func_001ACE48);
