#include <sdk/libcdvd.h>

#include "common.h"
#include "game/battle.h"

#define MS_RAND_STREAM_MAX 68

extern s32 ms_rand_seed_normal;
extern s32 ms_rand_seed_timer;
extern /*?*/ s32 D_00316DB8[];
extern /*?*/ u16 D_00316EC8[];
extern /*?*/ s32 D_0065F930[];

// MsRandClockSeed?
static s32 func_001ACC98(void) {
    sceCdCLOCK rtc;
    sceCdReadClock(&rtc);
    return (rtc.stat ^ rtc.second ^ rtc.minute ^ rtc.hour ^ rtc.pad ^ rtc.day ^ rtc.month ^ rtc.year) + 1;
}

void MsRandMize(s32 arg0) {
    s32 seed;
    s32 i;

    seed = func_001ACC98() * (arg0 + 1);
    ms_rand_seed_normal = (seed * 0x420C56D7) + 0x2E0A;
    ms_rand_seed_timer = (seed * 0x599E67E6) + 0x301D;
    rnd();

    for (i = 0; i < MS_RAND_STREAM_MAX; i++) {
        D_0065F930[i] = rnd();
    }
}

s32 rnd(void) {
    s32 seed = ms_rand_seed_normal * 0x5D588B65 + 0x3C35;
    ms_rand_seed_normal = (seed >> 16) + (seed << 16);
    return ms_rand_seed_normal & 0x7FFFFFFF;
}

f32 frnd(void) {
    union {
        s32 i;
        f32 f;
    } u;

    u.i = (rnd() & 0x7FFFFF) | 0x3F800000;
    return u.f;
}

s32 rndt(void) {
    // no prototype in scope for TkGetTotalSyncVCounter
    s32 seed = ms_rand_seed_timer * 0x6C078965 + TkGetTotalSyncVCounter() + 0x4F07;
    ms_rand_seed_timer = (seed >> 16) + (seed << 16);
    return ms_rand_seed_timer & 0x7FFFFFFF;
}

s32 brnd(s32 stream) {
    s32 seed = (D_0065F930[stream] * D_00316DB8[stream]) ^ D_00316EC8[stream];
    D_0065F930[stream] = (seed >> 16) + (seed << 16);
    return D_0065F930[stream] & 0x7FFFFFFF;
}
