#ifndef EXTERN_H
#define EXTERN_H

/* Declarations for code whose source file isn't split yet, grouped by area. Move each group to its
 * owner's header once that file exists. */

#include <sdk/libvu0.h>

#include "common.h"
#include "lib/sasa.h"

/* main program */
s32 func_00116068(void);
void func_00119028(s32);
void func_00119038(s32);
char* func_0011A330(s32);
char* func_0011A470(void);       // Switch Sg_GetUserName?
const char* func_0011A480(void); // returns "sugimoto"
void func_0011A538(s32* out);
void func_0011A5A0(s32, s32);
void func_00121C18(s32); // Switch Sg_IdSetEffectTableIndex?

/* other game code */
// Switch yiSetDrawMask?
void func_001736D0(s32 mask);
// Switch yiGetDrawMask?
s32 func_001736E8(void);
/*?*/ void func_00173A50(/*?*/ s32);
/*?*/ void func_00173A70(/*?*/ s32);
u32 func_00173A98();
void func_00174560(sceVu0FVECTOR); // Switch yiGetBattleCenter?
void func_00179058(s32, const char*, const char*, ...);

// 0x1EF7D8- UI layer
/*?*/ void func_00202228(/*?*/ u32);
void func_00209738(void); // Switch TOInit (same call in TkInit)?
/*?*/ void func_0020A738();
// Switch TORemove (same call in TkRemove; empty here)?
void func_0020A798(void);
/*?*/ void func_0020AD98();
/*?*/ void func_0020D2A0();
s32 func_0020D378(void);
void func_00214AC8(void); // Switch TOClearBtlWindow?
void func_00241F70(void); // Switch TkMenuLoadIcon (same call in TkInit)?

void func_00254500(MovieCtx*);
/*?*/ void func_00254650(void*, s32, /*?*/ s32, MovieCtx*);
void func_002659E8(void); // Switch eiAbmSetLang?
void func_00265A90(void); // Switch eiAbmLoad (same call in TkInit)?

// 0x292DD8-0x2D19F8: (op) effect operations and op_md model drawing
/*?*/ void func_002B2DF8(s32);
/*?*/ s32 func_002B3518(/*?*/ s32);
void func_002B3650(s32);

#endif
