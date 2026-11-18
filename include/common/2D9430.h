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

GameRegion FFXGetLang(void);
s32 FFXGetVideoMode(void);
s32 FFXGetAsiaMode(void);

#endif
