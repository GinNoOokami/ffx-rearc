#ifndef COMMON_2D9430_H
#define COMMON_2D9430_H

#include "common.h"

// Release the game runs as (one .data byte, set by script command C05D). Codes from the US alpha's
// per-release host paths (menu/<code>/...).
typedef enum {
    GAME_REGION_JP, // default (International's initial value)
    GAME_REGION_US,
    GAME_REGION_DE,
    GAME_REGION_FR,
    GAME_REGION_IT,
    GAME_REGION_ES,
    GAME_REGION_UK,
} GameRegion;

// Dev build, run from a host PC (0 here): loads IOP modules from host0: and skips the disc setup
// (disc file offsets, sound info reads); keeps printf on and lets FFXSetDebug enable debug mode.
extern const s8 ffx_pcmode;

s32 FFXGetLang(void);
s32 FFXGetVideoMode(void);
s32 FFXGetAsiaMode(void);

#endif
