#ifndef GAME_CHR_H
#define GAME_CHR_H

#include "common.h"

// Character code (models, animation; src/chr/), 0x1000C0-0x115E70; not split yet.
s32 func_00100420(void* model, s32);     // Switch Ch_ModelPurgePacket?
void func_00100530(void* model);         // Switch Ch_ModelCreatePacket?
void func_00101D08(s32 data, s32);       // Switch ChN_DataDispose?
void func_00103208(void* model);         // Switch Ch_Dispose?
/*?*/ void func_00103828();              // Switch Ch_GetRot (Switch order)?
void* func_001038F8();                   // Switch Ch_ClothGetParaEdit (Switch order)?
void func_00104EF0(s32 mgrp, s8);        // Switch ChN_DisposeSystemMGRP?
void func_0010E338(void);                // Switch Ch_ClutSetGray (Switch order)?
s32 func_001106F8(void* chr, s32 on);    // sets/clears flag 0x1 in chr+0x18C, returns the old bit
s32 func_00110718(void* chr, s32 on);    // same, flag 0x2
s32 func_00110738(void* chr, s32 on);    // same, flag 0x10
f32 func_00110920(void* chr, f32 value); // returns the old chr+0x4F0; value <= 0 restores the default
void func_00117898(void* chr, s32 on);
void func_001178E0(void* chr);
void func_00117D58(void* chr, s32 arg1); // forwards chr+0x70C and arg1 to func_00160C78

#endif
