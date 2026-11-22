#include <sdk/libcdvd.h>

#include "common.h"

extern s32 ms_rand_seed_normal;
extern /*?*/ s32 D_00316DB8[];
extern /*?*/ u16 D_00316EC8[];
extern /*?*/ s32 D_0065F930[];

// MsRandClockSeed?
static s32 func_001ACC98(void) {
    sceCdCLOCK rtc;
    sceCdReadClock(&rtc);
    return (rtc.stat ^ rtc.second ^ rtc.minute ^ rtc.hour ^ rtc.pad ^ rtc.day ^ rtc.month ^ rtc.year) + 1;
}

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1ACC98", func_001ACCF8);

s32 rnd(void) {
    s32 seed = ms_rand_seed_normal * 0x5D588B65 + 0x3C35;
    ms_rand_seed_normal = (seed >> 16) + (seed << 16);
    return ms_rand_seed_normal & 0x7FFFFFFF;
}

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1ACC98", func_001ACDB8);

INCLUDE_ASM("asm/jp_intl/nonmatchings/game/battle/1ACC98", func_001ACDF0);

s32 brnd(s32 stream) {
    s32 seed = (D_0065F930[stream] * D_00316DB8[stream]) ^ D_00316EC8[stream];
    D_0065F930[stream] = (seed >> 16) + (seed << 16);
    return D_0065F930[stream] & 0x7FFFFFFF;
}
