#ifndef GAME_BATTLE_H
#define GAME_BATTLE_H

#include "common.h"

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
void func_001CEC20(void);

#endif
