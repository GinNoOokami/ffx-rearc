#ifndef TKLIB_H
#define TKLIB_H

#include "common.h"

#define TK_SYNC() __asm__ volatile("sync" ::: "memory")
#define TK_SYNCP() __asm__ volatile("sync; sync.p" ::: "memory")

typedef void (*TkCallback)(void);

typedef struct {
    /* 0x00 */ u8 pad0[0xB];
    /* 0x0B */ s8 unkB;
    /* 0x0C */ s8 unkC;
    /* 0x0D */ u8 padD[0x10 - 0xD];
    /* 0x10 */ s8 unk10;
} Unk00588A00;

// tklib.c
Unk00588A00* func_001244D0(void);
void func_00125B40(void);

// 2D19F8.c
s32 func_002D1BA8(s32);
/*?*/ void func_002D1BD8(s32, void (*callback)(void));
/*?*/ void func_002D1C48(s32);
void func_002D1C60(void);
TkCallback func_002D1C70(TkCallback);
/*?*/ void func_002D1CA0();
s32 func_002D1CE0();

// 2D3A08.c
void func_002D3A08(void);
void func_002D3A18(void);
s32 func_002D3A28(void);
void func_002D3A68(void);
s32 func_002D3A88(void);
s32 TkGetVBlankCount(void);
void TkVBlankHandler(void);
void func_002D3BC0(s32, void (*callback)(void));
s32 func_002D3C10(void);
s32 func_002D3C40(void);
// TK frame wait: blocks until at least max(n, 1) VBlanks (INTC 2 handler TkVBlankHandler counts
// them in gTkVBlankCount) have passed since the last call, then resets the count and runs the
// per-frame TK updates.
s32 TkWaitFrame(s32);
s32 TkGetFrameGsStatus(void);
s32 TkGetFrameVBlankCount(void);
s64 TkGetTotalVBlankCount(void);
void func_002D3DD8(void);
void func_002D3E68(void);
void func_002D3E78(void);
void func_002D3E80(void);
s32 func_002D3E88(s32);
void func_002D3EA0(void);

// 2D8658.c
void func_002D8E20(const char* ch, const char* str, u32 len);

// 2D8E28.c

s32 func_002D8F48(); // returns flags
s32 func_002D93E8(void);
s32 func_002D93F8(void); // isDevkit ?

// 2D9430.c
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

GameRegion GetGameRegion(void);
s32 func_002D94F8();

#endif
