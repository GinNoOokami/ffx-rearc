#ifndef GAME_BATTLE_H
#define GAME_BATTLE_H

#include <sdk/libvu0.h>

#include "common.h"

// Battle's inline copy of one quadword; Sony's sceVu0CopyVector does the same through $6
static inline void MsVu0CopyVector(sceVu0FVECTOR dst, sceVu0FVECTOR src) {
    __asm__ volatile("lq $8, 0x0(%1)\n"
                     "sq $8, 0x0(%0)\n"
                     :
                     : "r"(dst), "r"(src)
                     : "$8");
}

// battle camera (Switch Ms* names), not split yet
/*?*/ void func_001A55F0(); // Switch MsCameraInit (same call in TkInitScene)?
/*?*/ void func_001A9F98(/*?*/ s32, /*?*/ s32, /*?*/ s32, /*?*/ s32, /*?*/ s32, /*?*/ s32);

// 1ACC98.c
void MsRandMize(s32 arg0);
s32 rnd(void);
s32 brnd(s32 stream);

// 1ACEA8.c
/*?*/ s32 func_001ACEE8(char*); // getRegionCode?
/*?*/ void func_001AD0E8();

// battle core, not split yet
s32 func_001B4058();            // Switch MsGetChrTop?
void func_001CCA48(void*, s32); // Switch MsStructClear?
/*?*/ void func_001CEB60();     // Switch MsEtEffectReadInit?
void func_001CEC20(void);
void func_001D8038(void);                // Switch MsCalcCursorPos?
void func_001D83D0(void);                // Switch MsNumberDrawProcess?
/*?*/ void func_001DBAA8(s8, /*?*/ s32); // Switch MsMenuReadText?

#endif
